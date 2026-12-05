#!/usr/bin/env python3
"""Index every battle of the recorded routes (tools/traces/battles.tsv).

  battle_index.py route NAME WORKDIR [--jobs N]   replay one route of routes.tsv and write WORKDIR/NAME.json
  battle_index.py tsv WORKDIR... > battles.tsv    turn the JSON files into the table

`route` runs the original ROM through mgba_run three ways:
  1. --watch of eGameState (0x02001B80, 32 bytes: the subsystem byte and CurBattleDataPtr at +0x1C) at every
     game frame, with a save state every STEP frames: gives each battle's start (subsystem 0x0C), end,
     settings pointer and the frame the battle-init phase (subsystem 0x08) began;
  2. --watch of eBattleFolder (0x0203CDB0, 60 bytes) at every game frame: gives the folder frame;
  3. per battle, from the nearest saved state, --watch-writes of CurBattleDataPtr over a few game frames
     before the init phase (widened until a write is found): gives the trigger frame and the writer pc.
     The pointer is zeroed (--poke-at) just before the window so that a write of the same value as the
     previous battle's is seen too (--watch-writes reports changes of the bytes only).
Heavy routes (beastsp sections) belong on the spare box; see the header of battles.tsv.
"""
import argparse
import bisect
import concurrent.futures as cf
import glob
import json
import os
import re
import shlex
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
STEP = 20000
GSTATE, GSTATE_LEN = 0x02001B80, 32
PTR_OFF = 0x1C
FOLDER, FOLDER_LEN = 0x0203CDB0, 60
BATTLE = 0x0C
INIT = 0x08
# functions of bn6f whose writes of CurBattleDataPtr are overworld random encounters
RANDOM_FUNCS = {"battle_tryEncounter_80AA4C0", "chooseRandomEncounterMaybe_80aa5e4", "pickBattleSettingsEntry_80AA5F4"}
# virus families by AI index (symbols/db/off_81090D0.yaml)
FAMILY = {1: "Mettaur", 2: "Piranha", 3: "HeadyA", 4: "Swordy", 5: "KillrEye", 6: "Quaker", 7: "Catack",
          8: "Champy", 9: "WindBox", 10: "Trumpy", 11: "OldStov", 12: "HntdCndl", 13: "Kettle", 14: "Puffy",
          15: "StarFish", 16: "ErthDrgn", 17: "ScarCrow", 18: "PulsBulb", 19: "BigHat", 20: "BombCorn",
          21: "Shrubby", 22: "HonyBmbr", 23: "Gunner", 24: "FgtrPlne", 25: "DarkMech", 26: "SnakeArm",
          27: "Armadill", 28: "Cragger", 29: "Nghtmare", 30: "Mettaur?", 31: "Tuby"}
ENEMY_TABLE = 0x182C4        # 3 bytes per enemy id: version, actor type, AI index (GetVerActorTyAndAIIdx_80182B4)


def env():
    out = subprocess.run(["bash", "-c", f'ROOT={shlex.quote(ROOT)}; . "$ROOT/tools/common.sh"; '
                          'echo "$MGBA_RUN|$ORIG_ROM|$ORIG_ELF|$GBA_BIOS|$GAME_FRAME_ADDR|$TRACES"'],
                         capture_output=True, text=True, check=True).stdout.strip().split("|")
    return dict(zip(["mgba", "rom", "elf", "bios", "addr", "traces"], out))


def poke_args(E, trace):
    out = subprocess.run(["bash", "-c", f'ROOT={shlex.quote(ROOT)}; . "$ROOT/tools/common.sh"; '
                          f'poke_args {shlex.quote(E["rom"])} {shlex.quote(trace)}'],
                         capture_output=True, text=True, check=True).stdout.split()
    return out


def merge_pokes(args, extra_g, spec, pc):
    """args from poke_args plus one more poke at game frame extra_g, kept in game-frame order."""
    head, pokes, i = [], [], 0
    while i < len(args):
        if args[i] == "--poke-at":
            pokes.append(args[i:i + 4])
            i += 4
        else:
            head.append(args[i])
            i += 1
    if pokes:
        pc = pokes[0][1]
    pokes.append(["--poke-at", pc, str(extra_g), spec])
    pokes.sort(key=lambda p: int(p[2]))     # stable: the route's own pokes keep their order within a frame
    return head + [a for p in pokes for a in p]


def routes(E):
    out = {}
    for line in open(os.path.join(E["traces"], "routes.tsv")):
        f = line.rstrip("\n").split("\t")
        if line.startswith("#") or len(f) < 2 or f[0] == "name":
            continue
        out[f[0]] = int(f[1])
    return out


def base_args(E, route, frames):
    trace = os.path.join(E["traces"], route + ".trace")
    return [E["mgba"], E["rom"], "--frames", str(max(2 * frames, 200000) + 200000), "--game-frame-addr", E["addr"],
            "--quiet", "--bios", E["bios"], "--input", trace], trace


def functions(E):
    """(sorted start addresses, [(end, name)]) of the ELF's FUNC symbols."""
    rs = subprocess.run(["arm-none-eabi-readelf", "-sW", E["elf"]], capture_output=True, text=True, check=True).stdout
    funcs = []
    for l in rs.splitlines():
        f = l.split()
        if len(f) >= 8 and f[3] == "FUNC":
            a = int(f[1], 16) & ~1
            funcs.append((a, a + int(f[2]), f[7]))
    funcs.sort()
    return [f[0] for f in funcs], funcs


def await_pc(fs):
    """Address of main_awaitFrame, where mgba_run applies the pokes (tools/common.sh poke_args)."""
    for a, _, name in fs[1]:
        if name == "main_awaitFrame":
            return f"0x{a:x}"
    sys.exit("main_awaitFrame not found")


def func_at(fs, addr):
    starts, funcs = fs
    i = bisect.bisect_right(starts, addr) - 1
    if i >= 0 and funcs[i][0] <= addr < max(funcs[i][1], funcs[i][0] + 2):
        return funcs[i][2]
    return ""


def parse_watch(text, nbytes):
    """[(game, bytes)] from mgba_run --watch lines, only where the bytes changed."""
    out, prev = [], None
    for m in re.finditer(r"^watch game=(\d+) hw=\d+((?: [0-9a-f]{2}){%d})$" % nbytes, text, re.M):
        b = bytes.fromhex(m[2].replace(" ", ""))
        if b != prev:
            out.append((int(m[1]), b))
            prev = b
    return out


def scan(E, route, frames, work):
    sdir = os.path.join(work, route + ".states")
    os.makedirs(sdir, exist_ok=True)
    for f in glob.glob(sdir + "/*"):
        os.remove(f)
    base, trace = base_args(E, route, frames)
    pa = poke_args(E, trace)
    common = base + ["--until-game-frame", str(frames)] + pa
    p1 = subprocess.Popen(common + ["--watch", str(GSTATE), str(GSTATE_LEN), "--save-state-every", str(STEP),
                                    os.path.join(sdir, route)], stdout=subprocess.PIPE, text=True)
    p2 = subprocess.Popen(common + ["--watch", str(FOLDER), str(FOLDER_LEN)], stdout=subprocess.PIPE, text=True)
    t2 = p2.communicate()[0]
    t1 = p1.communicate()[0]
    if p1.returncode or p2.returncode:
        sys.exit(f"{route}: mgba_run failed ({p1.returncode}, {p2.returncode})")
    gs = parse_watch(t1, GSTATE_LEN)
    fo = parse_watch(t2, FOLDER_LEN)
    return gs, fo, base, trace, pa


def battles_from(gs):
    """Battles from the eGameState changes [(game, 32 bytes)]: start, end, settings, init-phase start."""
    out = []
    prev_sub = None
    for i, (g, b) in enumerate(gs):
        sub = b[0]
        if sub == BATTLE and prev_sub != BATTLE:
            ptr = int.from_bytes(b[PTR_OFF:PTR_OFF + 4], "little")
            b8 = g
            j = i - 1
            if j >= 0 and gs[j][1][0] == INIT:
                b8 = gs[j][0]
            out.append({"start": g, "init": b8, "settings": ptr, "end": None})
        elif sub != BATTLE and prev_sub == BATTLE and out and out[-1]["end"] is None:
            out[-1]["end"] = g
        prev_sub = sub
    return out


def states_of(work, route):
    r = {}
    for f in glob.glob(os.path.join(work, route + ".states", "*.state")):
        r[int(re.search(r"_(\d+)\.state$", f)[1])] = f
    return r


def find_writer(E, route, work, base, trace, pa, frames, battle, prev_end, fs):
    """Trigger frame, writer pc and lr of the write of battle['settings'] to CurBattleDataPtr."""
    states = states_of(work, route)
    keys = sorted(states)
    exp = battle["settings"]
    b8 = battle["init"]
    lows = [b8 - 4, b8 - 40, b8 - 400, max(prev_end + 1, b8 - 4000)]
    seen = set()
    for w0 in lows:
        w0 = max(w0, 3)
        if w0 in seen:
            continue
        seen.add(w0)
        cands = [k for k in keys if k <= w0 - 3]
        resume = []
        if cands:
            resume = ["--load-state", states[cands[-1]], "--resume-game-frame", str(cands[-1])]
        args = merge_pokes(pa, w0 - 2, f"0x{GSTATE + PTR_OFF:x}=0/4", await_pc(fs))
        cmd = base + ["--until-game-frame", str(b8 + 1)] + resume + args + \
            ["--watch-writes", hex(GSTATE + PTR_OFF), "4", str(w0), str(b8)]
        txt = subprocess.run(cmd, capture_output=True, text=True).stdout
        groups = {}      # (game, hw, pc) -> [lr, writes]: one store instruction (or one copy step)
        for m in re.finditer(r"^watch game=(\d+) hw=(\d+) pc=([0-9a-f]+) lr=([0-9a-f]+) cpsr=\S+ addr=([0-9a-f]+) "
                             r"([0-9a-f]{2})->([0-9a-f]{2})", txt, re.M):
            g = groups.setdefault((int(m[1]), int(m[2]), int(m[3], 16)), [int(m[4], 16), []])
            g[1].append((int(m[5], 16) - (GSTATE + PTR_OFF), int(m[7], 16)))
        cur = bytearray(4)
        hit = last = None
        for (g, _, pc), (lr, ws) in groups.items():
            for i, v in ws:
                cur[i] = v
            val = int.from_bytes(cur, "little")
            if val == exp:
                hit = (g, pc, lr, val)
            if val:
                last = (g, pc, lr, val)
        hit = hit or last    # the route's own pokes (a formation chosen by vidsync) may overwrite it later
        if hit:
            g, pc, lr, val = hit
            fn = func_at(fs, pc) if 0x08000000 <= pc < 0x0A000000 else ""
            lrfn = func_at(fs, lr & ~1)
            return {"trigger": g, "pc": pc, "lr": lr, "fn": fn, "lrfn": lrfn, "window": [w0, b8], "game_value": val}
    return {"trigger": None, "pc": None, "lr": None, "fn": "", "lrfn": "", "window": [lows[-1], b8]}


def enemies(rom, ptr):
    """(text, boss, record fields) for a settings record at ptr."""
    if not 0x08000000 <= ptr < 0x08000000 + len(rom) - 16:
        return "?", 0, {}
    r = rom[ptr - 0x08000000:ptr - 0x08000000 + 16]
    rec = {"battlefield": r[0], "music": r[2], "type": r[3], "background": r[4], "battle_number": r[5]}
    arr = int.from_bytes(r[12:16], "little")
    if not 0x08000000 <= arr < 0x08000000 + len(rom) - 4:
        return "?", 0, rec
    navi_actor = rom[ENEMY_TABLE + 0x191 * 3 + 1]
    parts, boss = [], 0
    o = arr - 0x08000000
    while o + 4 <= len(rom) and rom[o] & 0xF0 != 0xF0:
        e = rom[o:o + 4]
        o += 4
        if e[0] & 0xF0 != 0x10:
            continue
        eid = e[2] + ((e[3] & 0xF) << 8)
        ent = rom[ENEMY_TABLE + eid * 3:ENEMY_TABLE + eid * 3 + 3]
        ver, actor, ai = ent if len(ent) == 3 else (0, 0, 0)
        if actor == navi_actor or 0x100 <= eid < 0x1A0:
            name = f"Navi_ai{ai:#x}"
            boss = 1
        else:
            name = FAMILY.get(ai, f"ai{ai:#x}")
            if ver:
                name += f"_v{ver}"
        parts.append(f"{eid:#05x}:{name}@{e[1] & 7},{e[1] >> 4}{'' if e[0] & 1 else ':ally'}")
        if ent and actor == navi_actor:
            pass
    return ";".join(parts), boss, rec


def cmd_route(args):
    E = env()
    rts = routes(E)
    frames = rts[args.name]
    os.makedirs(args.workdir, exist_ok=True)
    gs, fo, base, trace, pa = scan(E, args.name, frames, args.workdir)
    bl = battles_from(gs)
    fs = functions(E)
    prev_ends = [0] + [(b["end"] or 0) for b in bl[:-1]]
    with cf.ThreadPoolExecutor(args.jobs) as ex:
        futs = [ex.submit(find_writer, E, args.name, args.workdir, base, trace, pa, frames, b, pe, fs)
                for b, pe in zip(bl, prev_ends)]
        for b, f in zip(bl, futs):
            b.update(f.result())
    # folder frame: the first change of eBattleFolder to a non-empty pile after the trigger, before the end (the
    # pile is cleared at the start of a battle and shuffled in about 65 frames later)
    for k, b in enumerate(bl):
        lo = (b["trigger"] if b["trigger"] is not None else b["init"] - 1)
        hi = b["end"] if b["end"] is not None else frames + 1
        ff = [g - 1 for g, v in fo if lo <= g - 1 <= hi and any(v)]   # the clear at battle start does not count
        b["folder"] = ff[0] if ff else None
    json.dump({"route": args.name, "frames": frames, "battles": bl}, open(os.path.join(args.workdir, args.name + ".json"), "w"),
              indent=1)
    print(f"{args.name}: {len(bl)} battles, {sum(b['trigger'] is None for b in bl)} without a writer")


def classify(b):
    fn = b["fn"] or b["lrfn"]
    if b["trigger"] is None:
        return ""
    return "random" if fn in RANDOM_FUNCS else "script"


def cmd_refix(args):
    """Redo the writer search of the battles of WORKDIR/NAME.json that have none (needs the saved states)."""
    E = env()
    frames = routes(E)[args.name]
    path = os.path.join(args.workdir, args.name + ".json")
    j = json.load(open(path))
    base, trace = base_args(E, args.name, frames)
    pa = poke_args(E, trace)
    fs = functions(E)
    bl = j["battles"]
    todo = [(k, b) for k, b in enumerate(bl) if b["trigger"] is None]
    with cf.ThreadPoolExecutor(args.jobs) as ex:
        futs = [ex.submit(find_writer, E, args.name, args.workdir, base, trace, pa, frames, b,
                          (bl[k - 1]["end"] or 0) if k else 0, fs) for k, b in todo]
        for (k, b), f in zip(todo, futs):
            b.update(f.result())
    json.dump(j, open(path, "w"), indent=1)
    print(f"{args.name}: {len(todo)} redone, {sum(b['trigger'] is None for b in bl)} still without a writer")


def route_pokes(E, route):
    """[(landed game frame, value)] of the route's own writes of CurBattleDataPtr (its .poke file)."""
    out = []
    path = os.path.join(E["traces"], route + ".poke")
    if os.path.exists(path):
        for line in open(path):
            m = re.match(r"^(\d+)(?::(\d+))? .*?0x2001b9c=(0x[0-9a-fA-F]+)/4", line)
            if m:
                out.append((int(m[2] or m[1]), int(m[3], 16)))
    return out


def cmd_tsv(args):
    E = env()
    rom = open(E["rom"], "rb").read()
    order = list(routes(E))
    fs = functions(E)
    awaitpc = await_pc(fs)
    data = {}
    for d in args.workdirs:
        for f in glob.glob(os.path.join(d, "*.json")):
            j = json.load(open(f))
            data[j["route"]] = j
    out = ["route\ttrigger_frame\tsettings\twriter_pc\tsource\tbattle_start_frame\tfolder_frame\tbattle_end_frame\tboss\tenemies"
           "\twriter_fn\twriter_lr\tbattle_type\tnote"]
    for r in order:
        if r not in data or r.startswith("beastsp") and r == "beastsp":
            continue
        pokes = route_pokes(E, r)
        for b in data[r]["battles"]:
            en, boss, rec = enemies(rom, b["settings"])
            trig, pc, src, note = b["trigger"], b["pc"], classify(b), []
            fn = b["fn"] or (b["lrfn"] + "(via lr)" if b["lrfn"] else "")
            lr = b["lr"]
            gv = b.get("game_value")
            near = [g for g, v in pokes if v == b["settings"] and b["init"] - 4000 <= g <= b["start"]]
            if trig is None:
                if not near:
                    note.append("no writer found")
                else:
                    trig, pc, src, fn = near[-1], int(awaitpc, 16), "poke", "route .poke (written at main_awaitFrame)"
            elif gv is not None and gv != b["settings"]:
                note.append(f"game wrote {gv:#010x}; the route .poke then set {b['settings']:#010x}"
                            + (f" at frame {near[-1]}" if near else ""))
            elif near and near[-1] >= trig:
                note.append(f"route .poke rewrote it at frame {near[-1]}")
            out.append("\t".join([
                r, "" if trig is None else str(trig), f"{b['settings']:#010x}",
                "" if pc is None else f"{pc:#010x}", src, str(b["start"]),
                "" if b["folder"] is None else str(b["folder"]), "" if b["end"] is None else str(b["end"]),
                f"boss={boss}", en, fn, "" if lr is None or src == "poke" else f"{lr:#010x}",
                str(rec.get("type", "")), "; ".join(note)]))
    sys.stdout.write("\n".join(out) + "\n")


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("route")
    r.add_argument("name")
    r.add_argument("workdir")
    r.add_argument("--jobs", type=int, default=4)
    f = sub.add_parser("refix")
    f.add_argument("name")
    f.add_argument("workdir")
    f.add_argument("--jobs", type=int, default=4)
    t = sub.add_parser("tsv")
    t.add_argument("workdirs", nargs="+")
    a = ap.parse_args()
    {"route": cmd_route, "refix": cmd_refix, "tsv": cmd_tsv}[a.cmd](a)


if __name__ == "__main__":
    main()
