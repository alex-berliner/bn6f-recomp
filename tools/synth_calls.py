#!/usr/bin/env python3
"""Synthetic calls for functions no route runs, so that the function test (tools/convert/farm.py) can check them.

  tools/synth_calls.py plan OUT.json [--names FILE]    per target: its blocks and where its entry states come from
  tools/synth_calls.py run PLAN.json --snaps DIR --out DIR [-j J] [--names FILE] [--rounds K]
  tools/synth_calls.py report DIR                      usable calls and block coverage (DIR/results.jsonl)
  tools/synth_calls.py check DIR [-j J]                the lifted C against the original on the kept calls (the CPU
                                                       oracle, tools/verify/oracle.py): DIR/check.json
  tools/synth_calls.py entries DIR --snaps SNAPS [--names FILE] [-j J]   the other entry points of a unit: states of
                                                       calls that run into the label, taken at the label
  tools/synth_calls.py install DIR [NAME...]           copy the kept calls to build-snapshots/NAME/snap_synth_N.bin

A never-run function gets entry states made from real ones; the original game's code then runs it in the emulator
(mgba_run --call-snaps --call-trace), which says whether the call is one the game could make:
  sibling   the captured calls of other functions in the same ROM pointer table: the dispatcher hands every entry of
            its table the same registers, so only the PC changes
  caller    a captured call of a function that calls the target: same memory and object registers, PC at the target
  nested    the state in which another synthetic call entered the target (mgba_run --call-capture): the arguments
            are the ones its real caller computes
  neighbour a captured call of the nearest functions of the same source file that take the same registers; only when
            there is no other seed (`run --neighbours`): the weakest guess, marked in the results
Then a small fuzzer changes what the function itself loads (and its scalar input registers) to constants from its own
code, to reach the blocks the seeds do not. A call counts only when the original returns to its caller, makes no
misaligned or open-bus load and no store outside RAM and video memory, and no input register points into the free
stack. Per function the calls that reach every block reached are kept, up to KEEP.

Synthetic calls are named snap_synth_*.bin: a pass on them says that the C does what the original does on states made
from real ones, not that the game ever makes that call. No model.
"""
from __future__ import annotations

import argparse
import concurrent.futures as futures
import glob
import json
import os
import random
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import gamepaths  # noqa: E402

KEEP = 12
SEEDS = 24                 # entry states a function starts from
BATCH = 24                 # fuzz inputs per round
MAGIC = 0x53364E42
RETURN_TO = 0x080000C0     # the ROM header: never executed by the game (as tools/verify/oracle.py)
FREE_STACK = 0x03007500
REGIONS = ((0x02000000, 0x40000), (0x03000000, 0x8000), (0x04000000, 0x400), (0x05000000, 0x400),
           (0x06000000, 0x18000), (0x07000000, 0x400), (0x0E000000, 0x8000))
NEIGHBOURS = os.environ.get("SYNTH_NEIGHBOURS") == "1"      # run --neighbours sets it for the workers
GENERIC = (0, 1, 2, 3, 4, 8, 0xFF, 0x80, 0x100, 0xFFFF, 0x10000)
MAX_STEPS = 200000

UNIT = re.compile(r"^Next (\w+)\(void\) \{\s*$")
SHARED = re.compile(r"^static Next U_([0-9A-F]{8})\(u32 \w+\) \{\s*$")          # the body of a unit with several entries
ENTRY = re.compile(r"^Next (\w+)\(void\) \{ return U_([0-9A-F]{8})\((0x[0-9A-Fa-f]+)\); \}")
INSN = re.compile(r"^\s*/\* ([0-9A-F]{8}): (.*?) \*/\s*$")
LABEL = re.compile(r"^L_([0-9A-F]{8}):;")
COND = re.compile(r"^b(eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)\b")
CALL = re.compile(r"^bl\s+(\w+)")
JUMP = re.compile(r"^b(?!l\s|x\s)\w*\s+(\w+)")
CONST = re.compile(r"\b(0x[0-9A-Fa-f]+|\d+)\b")


# ── the plan (static) ─────────────────────────────────────────────────────────────────────────────────────

def lifted_bodies() -> dict[str, dict]:
    """NAME -> {insns, blocks (leader addresses), dict (constants compared with or assigned), calls}."""
    out = {}
    for path in sorted(glob.glob(str(ROOT / "cport/src/lifted/*.c"))):
        cur, name, after = None, "", False
        for line in open(path):
            if cur is None:
                if (m := ENTRY.match(line)) and int(m[2], 16) == int(m[3], 16) and m[2] in out:
                    out[m[1].removeprefix("L_")] = out.pop(m[2])     # the unit goes by its first entry
                    continue
                if m := UNIT.match(line) or SHARED.match(line):
                    name = m[1].removeprefix("L_")
                    cur, after = {"insns": [], "leaders": set(), "dict": set(), "calls": [], "jumps": []}, True
                continue
            if line.rstrip("\n") == "}":
                addrs = {a for a in cur["insns"]}
                if addrs and name not in out:
                    out[name] = {"insns": sorted(addrs), "blocks": sorted(cur["leaders"] & addrs),
                                 "dict": sorted(cur["dict"]), "calls": cur["calls"], "jumps": cur["jumps"]}
                cur = None
                continue
            if m := LABEL.match(line):
                cur["leaders"].add(int(m[1], 16))
            elif m := INSN.match(line):
                a = int(m[1], 16)
                cur["insns"].append(a)
                if after:
                    cur["leaders"].add(a)
                    after = False
                after = bool(COND.match(m[2]))
                if c := CALL.match(m[2]):
                    cur["calls"].append(c[1])
                if c := JUMP.match(m[2]):
                    cur["jumps"].append(c[1])
                if re.match(r"(cmp|mov|tst|sub|add|bic|orr|and|ldr r\d+, \w+ // =)", m[2]):
                    for v in CONST.findall(m[2].split(",", 1)[-1]):
                        v = int(v, 0) & 0xFFFFFFFF
                        cur["dict"] |= {v, v + 1 & 0xFFFFFFFF, max(v - 1, 0)}
    return out


def pointer_runs(starts: dict[int, str]) -> list[list[str]]:
    """The ROM's runs of two or more consecutive words that are THUMB addresses of units (jump tables)."""
    rom = open(gamepaths.ORIG_ROM, "rb").read()
    words = struct.unpack(f"<{len(rom) // 4}I", rom[:len(rom) // 4 * 4])
    runs, cur = [], []
    for w in words:
        n = starts.get(w - 1) if w & 1 else None
        if n:
            cur.append(n)
            continue
        if len(cur) > 1:
            runs.append(cur)
        cur = []
    return runs


def plan(out: str, names: list[str] | None) -> None:
    import funcindex
    import scheduler
    import north_star
    import claude_convert as cc
    units = funcindex.lifted_units(funcindex.LIFTED_DIR)
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    skip = north_star.dead_code() | north_star.out_of_scope()
    executed = scheduler.executed()
    store = Path(os.environ.get("SYNTH_STORE", ROOT / "build-snapshots"))
    have = set(os.listdir(store)) - cc.synthetic()          # captured calls only
    # a function the routes run counts too when no call of it could be captured (an interrupt lands in every one: the
    # link functions; or it is only ever entered in the middle)
    targets = [n for n in units if n not in readable and n not in skip and (n not in executed or n not in have)]
    bodies = lifted_bodies()
    starts = {u.lo: n for n, u in units.items()}
    tables: dict[str, list[list[str]]] = defaultdict(list)
    for run in pointer_runs(starts):
        for n in set(run):
            tables[n].append(run)
    callers: dict[str, list[str]] = defaultdict(list)
    for n, b in bodies.items():
        for c in b["calls"]:
            if n not in callers[c]:
                callers[c].append(n)
    by_source: dict[str, list[str]] = defaultdict(list)
    for n in sorted(units, key=lambda n: units[n].lo):
        if n in have:
            by_source[(units[n].asm or "?").split(":")[0]].append(n)

    everywhere = [n for ns in by_source.values() for n in ns]

    def neighbours(t: str) -> list[str]:
        saved = {"r4", "r5", "r6", "r7", "r8", "r9"}
        need = saved & set(units[t].contract.inputs)
        near_by = sorted(by_source[(units[t].asm or "?").split(":")[0]], key=lambda n: abs(units[n].lo - units[t].lo))
        fits = [n for n in near_by if need <= set(units[n].contract.inputs)][:8]
        # none in the file keeps the same registers, or nothing in it was ever captured: the closest code that was
        return fits or near_by[:4] + [n for n in sorted(everywhere, key=lambda n: abs(units[n].lo - units[t].lo))[:8] if n not in near_by[:4]]

    want = set(names) if names else None
    live = set(targets)
    result = {}
    for t in targets:
        b = bodies.get(t)
        if not b or (want and t not in want):
            continue
        sib: list[str] = []
        near: list[str] = []                 # never-run entries of the same table: seeds once they have calls
        for run in tables.get(t, []):
            at = run.index(t)
            for n in sorted(set(run), key=lambda x: abs(run.index(x) - at)):
                if n in have and n != t and n not in sib:
                    sib.append(n)
                elif n != t and n in live and n not in near:
                    near.append(n)
        call = [c for c in callers.get(t, []) if c in have]
        u = units[t]
        result[t] = {"addr": u.lo, "hi": u.hi, "inputs": [r for r in u.contract.inputs if re.fullmatch(r"r\d+", r)],
                     "blocks": b["blocks"], "dict": b["dict"][:400], "sibling": sib[:8], "caller": call[:6],
                     "near": near[:12], "neighbour": neighbours(t), "callers": [c for c in callers.get(t, []) if c in live][:12], "extra": bool(cc.extra_entries(t))}
    json.dump({"targets": result, "executed": sorted(executed)}, open(out, "w"))
    kinds = Counter("sibling" if r["sibling"] else "caller" if r["caller"] else "nested only" for r in result.values())
    print(f"{len(result)} targets of {len(targets)} never-run units; first seeds: {dict(kinds)}")


# ── running states on the original ────────────────────────────────────────────────────────────────────────

def load(path: str) -> tuple[list[int], bytearray]:
    data = open(path, "rb").read()
    return list(struct.unpack("<19I", data[:76])), bytearray(data[76:])


def save(path: str, hdr: list[int], mem: bytes) -> None:
    with open(path, "wb") as f:
        f.write(struct.pack("<19I", *hdr))
        f.write(mem)


def offset(addr: int) -> int | None:
    off = 0
    for base, size in REGIONS:
        if base <= addr < base + size:
            return off + addr - base
        off += size
    return None


def calls(path: str) -> list[str]:
    if not os.path.isdir(path):
        return []
    return sorted(os.path.join(path, f) for f in os.listdir(path)
                  if f.startswith("snap_") and f.endswith(".bin") and not f.endswith(".exit.bin")
                  and not f.startswith("snap_synth_"))


def synthetic(path: str) -> list[str]:
    return sorted(glob.glob(os.path.join(path, "snap_synth_*.bin")))


NULL_FIELD = 0x200         # a field of a null pointer is below this


def null_only(d: str, k: int, bad: str) -> bool:
    """Did state K's call read and write outside RAM only through a null object pointer? The AI code does so in captured
    calls too (object fields of a child that is not there): the GBA answers the load with the BIOS word and drops the
    store, and the function test does the same (cpu.h g_flat_low_stores)."""
    bus = os.path.join(d, f"snap_{k}.bus")
    notes = [l for l in open(bus).read().split("\n") if l and not l.endswith("in all")] if os.path.exists(bus) else []
    count, at = bad.split()[1:3]
    return (count == "0" or int(at, 16) < NULL_FIELD) and all(
        (m := re.search(r"Bad BIOS Load\d+: 0x([0-9A-Fa-f]+)", l)) and int(m[1], 16) < NULL_FIELD for l in notes)


def trace(states: list, entry: int, work: str, funcs: str, nested: str, most: int = 3, steps: int = MAX_STEPS,
          null: bool = False) -> dict[int, dict]:
    """Run the original from every state: K -> {pcs, loads, steps} of the calls the game could make. NULL: keep also the
    calls that only go wrong through a null object pointer."""
    d = os.path.join(work, "in")
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    for k, (hdr, mem) in enumerate(states):
        save(os.path.join(d, f"snap_{k}.bin"), hdr, mem)
    def original(folder: str, limit: float) -> bool:
        try:
            subprocess.run([gamepaths.MGBA_RUN, gamepaths.ORIG_ROM, "--quiet", "--frames", "1", "--bios",
                            gamepaths.GBA_BIOS, "--call-trace", "--call-capture", funcs, nested, str(most),
                            "--call-snaps", folder, str(steps)], capture_output=True, timeout=limit)
            return True
        except subprocess.TimeoutExpired:
            return False
    if not original(d, 20):        # one state hangs inside an emulator step (a halted CPU): each on its own
        for k in range(len(states)):
            alone = os.path.join(work, "alone")
            shutil.rmtree(alone, ignore_errors=True)
            os.makedirs(alone)
            os.rename(os.path.join(d, f"snap_{k}.bin"), os.path.join(alone, f"snap_{k}.bin"))
            original(alone, 2)
            for f in os.listdir(alone):
                os.replace(os.path.join(alone, f), os.path.join(d, f))
    out = {}
    for k, (hdr, _) in enumerate(states):
        cov = os.path.join(d, f"snap_{k}.cov")
        if not os.path.exists(cov) or not null and os.path.exists(os.path.join(d, f"snap_{k}.bus")):
            continue
        if any(FREE_STACK <= hdr[2 + r] < hdr[15] for r in range(13)):
            continue
        lines = open(cov).read().split("\n")
        if len(lines) < 4 or (not null_only(d, k, lines[2]) if null else lines[2].split()[1] != "0"):
            continue
        loads = [tuple(int(x, 16) if i != 1 else int(x) for i, x in enumerate(l.split(":"))) for l in lines[1].split()[1:]]
        out[k] = {"pcs": {int(x, 16) for x in lines[0].split()[1:]}, "loads": loads, "steps": int(lines[3].split()[1])}
    return out


def pointer(v: int) -> bool:
    return 0x02000000 <= v < 0x0A000000


def entry_state(hdr: list[int], mem: bytearray, addr: int) -> tuple[list[int], bytearray]:
    h = list(hdr)
    h[17] = addr
    h[16] = RETURN_TO | 1
    h[18] = (h[18] & 0xF0000000) | 0xBF       # THUMB, system mode, interrupts off
    return h, mem


def one(name: str, t: dict, snaps: str, nested_in: str, out: str, funcs: str, nested_out: str, rounds: int) -> dict:
    rng = random.Random(name)
    work = tempfile.mkdtemp(dir=os.environ.get("SYNTH_TMP", "/dev/shm"), prefix="synth-")
    mine = os.path.join(work, "nested")
    os.makedirs(mine)
    try:
        states, kinds = [], []
        for path in calls(os.path.join(nested_in, name))[:SEEDS // 2]:
            states.append(entry_state(*load(path), t["addr"]))
            kinds.append("nested")
        for kind in ("sibling", "caller") + (("neighbour",) if NEIGHBOURS else ()):
            files = [calls(os.path.join(snaps, s)) for s in t[kind]]
            picked = [f[i] for i in range(6) for f in files if i < len(f)]
            for path in picked[:max(0, SEEDS - len(states))]:
                states.append(entry_state(*load(path), t["addr"]))
                kinds.append(kind)
        for kind, group in (("sibling", t["near"]), ("caller", t["callers"])):     # synthetic calls of an earlier step
            files = [synthetic(os.path.join(out, "calls", s)) for s in group]
            picked = [f[i] for i in range(3) for f in files if i < len(f)]
            for path in picked[:max(0, SEEDS - len(states))]:
                states.append(entry_state(*load(path), t["addr"]))
                kinds.append("synthetic " + kind)
        rec = {"name": name, "blocks": len(t["blocks"]), "seeds": len(states)}
        if not states:
            return {**rec, "kept": 0, "covered": 0, "why": "no seed state"}
        leaders, runs = set(t["blocks"]), []
        for k, r in trace(states, t["addr"], work, funcs, mine).items():
            runs.append((states[k], r, frozenset(r["pcs"] & leaders), kinds[k]))
        if not runs:          # it unpacks graphics (the BIOS's own steps count), or it meets a null object
            few = [i for i in range(len(states)) if i % max(1, len(states) // 6) == 0][:6]
            for k, r in trace([states[i] for i in few], t["addr"], work, funcs, mine, steps=20 * MAX_STEPS, null=True).items():
                runs.append((states[few[k]], r, frozenset(r["pcs"] & leaders), kinds[few[k]]))
        rec["seeds_ok"] = len(runs)
        rec["seed_kinds"] = dict(Counter(r[3] for r in runs))
        base = runs or [(s, {"loads": []}, frozenset(), k) for s, k in zip(states, kinds)]
        dictionary = sorted(set(t["dict"]) | set(GENERIC))
        scalars = [int(r[1:]) for r in t["inputs"] if r not in ("r10",)]
        covered = set().union(*(r[2] for r in runs)) if runs else set()
        tried = 0
        for _ in range(rounds):
            if covered >= leaders:
                break
            cands, origin = [], []
            for _ in range(BATCH):
                (hdr, mem), run, _, kind = rng.choice(base[-40:])
                hdr, mem = list(hdr), bytearray(mem)
                roll = rng.random()
                regs = [r for r in scalars if not pointer(hdr[2 + r])]
                if regs and roll < 0.45:
                    for r in rng.sample(regs, min(len(regs), rng.choice((1, 1, 2)))):
                        hdr[2 + r] = rng.choice(dictionary)
                loads = [l for l in run["loads"] if not pointer(l[2])]
                own = [l for l in loads if l[3]] or loads
                if own and (roll > 0.3 or not regs):
                    for a, size, _v, _o in rng.sample(own, min(len(own), rng.choice((1, 1, 2, 3)))):
                        off = offset(a)
                        if off is not None:
                            mem[off:off + size] = (rng.choice(dictionary) & (1 << 8 * size) - 1).to_bytes(size, "little")
                cands.append((hdr, mem))
                origin.append(kind)
            tried += len(cands)
            for k, r in trace(cands, t["addr"], work, funcs, mine).items():
                got = frozenset(r["pcs"] & leaders)
                if got - covered or not runs:
                    entry = (cands[k], r, got, "fuzzed " + origin[k].removeprefix("fuzzed "))
                    if not runs:
                        base = []
                    runs.append(entry)
                    base.append(entry)
                    covered |= got
        # keep: unchanged seeds first, then whatever adds a block
        keep, have = [], set()
        for r in sorted(runs, key=lambda r: (r[3].startswith("fuzzed"), -len(r[2]))):
            if r[2] - have:
                keep.append(r)
                have |= r[2]
        for r in runs:
            if len(keep) >= KEEP:
                break
            if not any(r is k for k in keep):
                keep.append(r)
        if keep:
            d = os.path.join(out, "calls", name)
            shutil.rmtree(d, ignore_errors=True)
            os.makedirs(d)
            for k, (state, *_rest) in enumerate(keep):
                save(os.path.join(d, f"snap_synth_{k}.bin"), *state)
        for f in os.listdir(mine):                      # entries of other never-run functions met on the way
            shutil.move(os.path.join(mine, f), os.path.join(nested_out, f"{f[:-4]}.{os.getpid()}.{name[-24:]}.bin"))
        return {**rec, "kept": len(keep), "covered": len(have), "tried": tried,
                "kept_kinds": dict(Counter(k[3] for k in keep)),
                "missing": [hex(a) for a in sorted(leaders - have)][:20],
                **({} if keep else {"why": "no state returned cleanly"})}
    finally:
        shutil.rmtree(work, ignore_errors=True)


def _one(args: tuple) -> dict:
    try:
        return one(*args)
    except Exception as e:   # noqa: BLE001  one function's failure is a record, not the end of the run
        return {"name": args[0], "blocks": len(args[1]["blocks"]), "kept": 0, "covered": 0, "why": f"error: {e!r}"[:300]}


def run(a: argparse.Namespace) -> None:
    global NEIGHBOURS
    if a.neighbours:                       # for forked workers (the module's value) and spawned ones (its environment)
        NEIGHBOURS, os.environ["SYNTH_NEIGHBOURS"] = True, "1"
    targets = json.load(open(a.plan))["targets"]
    want = set(open(a.names).read().split()) if a.names else set(targets)
    out = os.path.abspath(a.out)
    nested, inbox = os.path.join(out, "nested"), os.path.join(out, "inbox")
    for d in (nested, inbox, os.path.join(out, "calls")):
        os.makedirs(d, exist_ok=True)
    by_addr = {t["addr"]: n for n, t in targets.items()}
    funcs = os.path.join(out, "funcs.txt")
    open(funcs, "w").write("".join(f"{t['addr']:x}\n" for t in targets.values()))
    results: dict[str, dict] = {}
    path = os.path.join(out, "results.jsonl")
    if os.path.exists(path):
        for l in open(path):
            r = json.loads(l)
            results[r["name"]] = r
    todo = [n for n in targets if n in want and n not in results and (targets[n]["sibling"] or targets[n]["caller"]
                                                                     or calls(os.path.join(nested, n)))]
    if a.neighbours:                       # a later run over the same --out: what the first one could not seed
        todo = [n for n in targets if n in want and not results.get(n, {}).get("kept") and targets[n]["neighbour"]]
    for step in range(a.steps):
        if not todo:
            break
        with futures.ProcessPoolExecutor(a.jobs) as ex, open(path, "a") as log:
            work = [(n, targets[n], a.snaps, nested, out, funcs, inbox, a.rounds) for n in todo]
            for r in ex.map(_one, work, chunksize=2):
                old = results.get(r["name"])
                r["step"] = step
                if old and (old["covered"], old["kept"]) > (r["covered"], r["kept"]):
                    continue
                results[r["name"]] = r
                log.write(json.dumps(r) + "\n")
                log.flush()
        fresh = Counter()
        for f in sorted(os.listdir(inbox)):
            n = by_addr[int(f.split("_")[1], 16)]
            d = os.path.join(nested, n)
            os.makedirs(d, exist_ok=True)
            if len(os.listdir(d)) < 24:
                shutil.move(os.path.join(inbox, f), os.path.join(d, f))
                fresh[n] += 1
            else:
                os.remove(os.path.join(inbox, f))
        done = {n for n, r in results.items() if r["kept"] and r["covered"] == r["blocks"]}
        print(f"step {step}: ran {len(todo)}; usable so far {sum(r['kept'] > 0 for r in results.values())}; "
              f"nested entries for {len(fresh)}", flush=True)
        ran = set(todo)
        gained = {n for n in ran if results[n]["kept"] and results[n]["step"] == step}
        todo = [n for n in targets if n in want and n not in done and
                (n in fresh or not results.get(n, {}).get("kept") and gained & {*targets[n]["near"], *targets[n]["callers"]})]
    report(out)


def entry_calls(unit: str, info: dict, snaps: str, out: str) -> dict:
    """For one unit: its labels -> states at the label. Each known call of the unit, and of every function that jumps
    to the label, is run on the original; the machine state is saved where the PC reaches the label (the frame its
    final pop takes off is on the stack), and kept when that call then returns cleanly."""
    work = tempfile.mkdtemp(dir=os.environ.get("SYNTH_TMP", "/dev/shm"), prefix="synth-")
    kept: Counter = Counter()
    try:
        funcs = os.path.join(work, "funcs.txt")
        open(funcs, "w").write("".join(f"{a:x}\n" for a in info["labels"].values()))
        at = {a: n for n, a in info["labels"].items()}
        for src, addr in info["from"].items():
            for folder in (os.path.join(snaps, src), os.path.join(out, "calls", src)):
                for path in (calls(folder) + synthetic(folder))[:40]:
                    if all(kept[n] >= KEEP for n in info["labels"]):
                        break
                    mine = os.path.join(work, "nested")
                    shutil.rmtree(mine, ignore_errors=True)
                    os.makedirs(mine)
                    if not trace([entry_state(*load(path), addr)], addr, work, funcs, mine, 1):
                        continue
                    for f in os.listdir(mine):
                        name = at[int(f.split("_")[1], 16)]
                        if kept[name] < KEEP:
                            d = os.path.join(out, "calls", name)
                            os.makedirs(d, exist_ok=True)
                            hdr, mem = load(os.path.join(mine, f))
                            hdr[17] = info["labels"][name]
                            save(os.path.join(d, f"snap_synth_{kept[name]}.bin"), hdr, mem)
                            kept[name] += 1
        # a second head (`f: mov r2, #0; b body; g: mov r2, #1; body:`) that no call runs into: the unit's own call
        # states with the PC at the label, when that returns to the caller with sp where it was (no frame is missing)
        heads = []
        for name, addr in info["labels"].items():
            for src in info["from"]:
                for path in (calls(os.path.join(snaps, src)) + synthetic(os.path.join(snaps, src)) if not kept[name] else [])[:KEEP]:
                    state = entry_state(*load(path), addr)
                    if trace([state], addr, work, funcs, os.path.join(work, "nested"), 1):
                        d = os.path.join(out, "calls", name)
                        os.makedirs(d, exist_ok=True)
                        save(os.path.join(d, f"snap_synth_{len(os.listdir(d))}.bin"), *state)
                        heads.append(name)
        for n in heads:
            kept[n] += 1
        return {"unit": unit, "kept": {n: kept[n] for n in info["labels"]}, "from": list(info["from"]),
                "heads": sorted(set(heads))}
    except Exception as e:   # noqa: BLE001  one unit's failure is a record
        return {"unit": unit, "kept": {n: kept[n] for n in info["labels"]}, "why": repr(e)[:200]}
    finally:
        shutil.rmtree(work, ignore_errors=True)


def entries(a: argparse.Namespace) -> None:
    import funcindex
    import claude_convert as cc
    out = os.path.abspath(a.out)
    os.makedirs(os.path.join(out, "calls"), exist_ok=True)
    units, bodies = funcindex.lifted_units(funcindex.LIFTED_DIR), lifted_bodies()
    plan_file = os.path.join(out, "entries_plan.json")
    if os.path.exists(plan_file):          # made where the converter runs; the runs need only the emulator
        work = json.load(open(plan_file))
    else:
        header = (ROOT / "cport/include/lifted.h").read_text()
        addr = {m[1]: int(m[2], 16) for m in re.finditer(r"^Next (\w+)\(void\); /\* ([0-9A-F]{8})", header, re.M)}
        work = {}
        for n in open(a.names).read().split():
            labels = [e for e in cc.extra_entries(n) if not (Path(a.snaps) / e).is_dir()]
            jump = [f for f, b in bodies.items() if f != n and set(b["jumps"]) & set(labels) and f in units]
            if labels:
                work[n] = {"labels": {e: addr[e] for e in labels}, "from": {f: units[f].lo for f in [n, *jump]}}
        json.dump(work, open(plan_file, "w"), indent=0)
        if a.plan_only:
            print(f"{len(work)} units, {sum(len(w['labels']) for w in work.values())} entry points without calls")
            return
    with futures.ProcessPoolExecutor(a.jobs) as ex:
        res = list(ex.map(entry_calls, work, work.values(), [a.snaps] * len(work), [out] * len(work)))
    json.dump(res, open(os.path.join(out, "entries.json"), "w"), indent=0)
    full = [r["unit"] for r in res if all(r["kept"].values())]
    print(f"{len(full)} of {len(res)} units have calls at every entry; "
          f"{sum(v > 0 for r in res for v in r['kept'].values())} of {sum(len(r['kept']) for r in res)} entry points")


def report(out: str) -> None:
    res = {}
    for l in open(os.path.join(out, "results.jsonl")):
        r = json.loads(l)
        res[r["name"]] = r
    ok = [r for r in res.values() if r["kept"]]
    blocks, cov = sum(r["blocks"] for r in ok), sum(r["covered"] for r in ok)
    print(f"{len(res)} functions tried, {len(ok)} with usable calls ({100 * len(ok) / max(1, len(res)):.0f}%); "
          f"blocks covered in those {cov} of {blocks} ({100 * cov / max(1, blocks):.0f}%), "
          f"{sum(r['covered'] == r['blocks'] for r in ok)} functions fully; calls kept {sum(r['kept'] for r in ok)}")
    print("kept calls by origin:", dict(sum((Counter(r.get("kept_kinds", {})) for r in ok), Counter())))
    print("without:", Counter(r.get("why", "?")[:60] for r in res.values() if not r["kept"]).most_common(6))


def _check(args: tuple) -> tuple[str, dict]:
    """The lifted function on the host against the original on mGBA, from each kept call (memory, registers, flags)."""
    import oracle
    name, out, unit, io, contract, difftest = args
    with tempfile.TemporaryDirectory(dir=os.environ.get("SYNTH_TMP", "/dev/shm"), prefix="synth-") as d:
        for path in synthetic(os.path.join(out, "calls", name)):
            hdr, mem = load(path)
            base = 0x40000 + 0x8000                      # as oracle.write_states: the I/O mGBA's --call-snaps shows
            for off in (0x200, 0x202, 0x208):
                mem[base + off:base + off + 2] = b"\0\0"
            mem[base + 0x58:base + 0x400] = io
            for lo, hi in ((0x10, 0x48), (0x4C, 0x50), (0x54, 0x58)):
                mem[base + lo:base + hi] = bytes(hi - lo)
            save(os.path.join(d, f"snap_{name}_{path.rsplit('_', 1)[1][:-4]}.bin"), hdr, mem)
        oracle.run_original(d)
        r = oracle.compare(d, [unit], None, contract, difftest)[name]
        if not r["ok"] and not r["fail"]:      # it unpacks graphics (more steps), or it meets a null object pointer
            oracle.run_original(d, 20 * MAX_STEPS)
            os.environ["ORACLE_LOW"] = "1"
            r = oracle.compare(d, [unit], None, contract, difftest)[name]
            del os.environ["ORACLE_LOW"]
        # what a BIOS call leaves in r0-r3 differs from the host's (tools/verify/oracle_triage.md); the function test
        # runs both sides on the host, so such a call is as good as a matching one
        bios = [e for e in r["explained"] if "differs the same way" in e and ": REG: " in e
                and all(re.match(r"r[0-3] lifted", x) for x in e.split(": REG: ", 1)[1].split("; "))]
        return name, {**{k: r[k] for k in ("ok", "fail", "ood", "why")}, "bios": len(bios)}


def check(out: str, jobs: int) -> None:
    sys.path.insert(0, str(ROOT / "tools" / "verify"))
    import oracle
    names = sorted(os.listdir(os.path.join(out, "calls")))
    units = {u[0]: u for u in oracle.units()}
    contract = os.path.join(out, "contract.txt")
    oracle.write_contract(contract, [units[n] for n in names if n in units])
    io = oracle.io_template(load(synthetic(os.path.join(out, "calls", names[0]))[0]))
    difftest = str(ROOT / "cport/build-wf-host/difftest")
    with futures.ProcessPoolExecutor(jobs) as ex:
        res = dict(ex.map(_check, [(n, out, units[n], io, contract, difftest) for n in names if n in units], chunksize=4))
    json.dump(res, open(os.path.join(out, "check.json"), "w"), indent=0)
    print(f"{len(res)} functions checked: {sum(r['ok'] > 0 and not r['fail'] for r in res.values())} match the original on "
          f"every compared call, {sum(r['fail'] > 0 for r in res.values())} differ, "
          f"{sum(not r['ok'] and not r['fail'] for r in res.values())} compared nothing; calls ok "
          f"{sum(r['ok'] for r in res.values())}, differ {sum(r['fail'] for r in res.values())}, out of domain "
          f"{sum(r['ood'] for r in res.values())}")


def install(out: str, names: list[str], store: Path) -> None:
    n = 0
    path = os.path.join(out, "check.json")
    checked = json.load(open(path)) if os.path.exists(path) else {}
    for name in names or sorted(os.listdir(os.path.join(out, "calls"))):
        dst = store / name
        if dst.exists() and calls(str(dst)):
            continue                                     # real calls are better: never mixed
        if name in checked and (checked[name]["fail"] or not checked[name]["ok"] and not checked[name].get("bios")):
            continue                                     # the lifted C cannot run them, or differs from the original
        dst.mkdir(exist_ok=True)
        for f in os.listdir(os.path.join(out, "calls", name)):
            shutil.copyfile(os.path.join(out, "calls", name, f), dst / f)
        n += 1
    print(f"{n} functions have synthetic calls in {store}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("plan")
    p.add_argument("out")
    p.add_argument("--names")
    p = sub.add_parser("run")
    p.add_argument("plan")
    p.add_argument("--snaps", required=True)
    p.add_argument("--out", required=True)
    p.add_argument("-j", "--jobs", type=int, default=5)
    p.add_argument("--names")
    p.add_argument("--rounds", type=int, default=6)
    p.add_argument("--neighbours", action="store_true")
    p.add_argument("--steps", type=int, default=12, help="passes: later ones take the nested entries of earlier ones")
    p = sub.add_parser("entries")
    p.add_argument("out")
    p.add_argument("--snaps", required=True)
    p.add_argument("--names")
    p.add_argument("--plan-only", action="store_true")
    p.add_argument("-j", "--jobs", type=int, default=5)
    p = sub.add_parser("report")
    p.add_argument("out")
    p = sub.add_parser("check")
    p.add_argument("out")
    p.add_argument("-j", "--jobs", type=int, default=5)
    p = sub.add_parser("install")
    p.add_argument("out")
    p.add_argument("names", nargs="*")
    p.add_argument("--store", type=Path, default=ROOT / "build-snapshots")
    a = ap.parse_args()
    if a.cmd == "plan":
        plan(a.out, open(a.names).read().split() if a.names else None)
    elif a.cmd == "run":
        run(a)
    elif a.cmd == "check":
        check(a.out, a.jobs)
    elif a.cmd == "entries":
        entries(a)
    elif a.cmd == "report":
        report(a.out)
    else:
        install(a.out, a.names, a.store)


if __name__ == "__main__":
    main()
