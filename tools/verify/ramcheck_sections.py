#!/usr/bin/env python3
"""ramcheck_sections.py run|analyze  (needs mgba_run, the original ROM and the BIOS: run it on the build host;
dumps go to $RAMCHECK_DIR, default ~/ramcheck)

Does each soft-reset section of beastsp (tools/traces/beastsp.resets.toml) end in the same GAME state as
the unsplit route at the same route frame?  Compares EWRAM and IWRAM (and pal/oam for reference) of the
original ROM:

  run      replays the unsplit route once (ref/, dumps at the route frames below) and every section
           (sec/, dumps at the section frames = route frame - shift) in parallel, detached.
  analyze  per section: differing bytes at the compare frame (the press that ends it, minus 3), split into
           (a) stale: the unsplit run's byte is the same at the section's start (route R + 3) as at the
               compare frame, and the section's own byte is the same at its start as at the compare frame
               (nothing in the section's playthrough wrote it; the cold boot's/earlier run's value stays)
           (b) real: everything else
           with bn6f symbols for the real ranges, plus key game state (main mode, frame counter, event
           flags, zenny, map).
Dumps: ~/ramcheck/{ref,sec/<section>}/d_<frame>.{ewram,iwram,pal,oam}.bin (mgba_run --dump-mem-at-when).
"""
import os, re, subprocess, sys, bisect, glob, struct, tomllib

HOME = os.path.expanduser("~")
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WORK = os.environ.get("RAMCHECK_DIR", os.path.join(HOME, "ramcheck"))
TOML = os.path.join(REPO, "tools/traces/beastsp.resets.toml")
PRESSES = [312621, 994953, 1000263, 1079124, 1088172, 1498706, 1515960, 1571036, 1811035, 1816273]
MID = {"beastsp_r2": 650000, "beastsp_r6": 1300000, "beastsp_r9": 1700000}
ROUTE_END_CMP = 1854990
REGS = [("ewram", 0x02000000), ("iwram", 0x03000000), ("pal", 0x05000000), ("oam", 0x07000000)]


def sections():
    """[(name, resume, shift, start_press_or_None, end_compare_route_frame)]"""
    out = []
    secs = tomllib.load(open(TOML, "rb"))["section"]
    for i, s in enumerate(secs):
        if i == 0:
            out.append((s["name"], 0, 0, None, PRESSES[0] - 3))
        else:
            resume = s["resume"]
            shift = resume - resume % 65536
            end = PRESSES[i] - 3 if i < len(PRESSES) else ROUTE_END_CMP
            out.append((s["name"], resume, shift, PRESSES[i - 1], end))
    return out


def frames_for(sec):
    """route frames to dump for a section: compare, start (R+3), mid"""
    name, resume, shift, R, end = sec
    f = [end]
    if R is not None:
        f.append(R + 3)
    if name in MID:
        f.append(MID[name])
    return f


SHELL = r'''#!/bin/bash
cd %(repo)s; export ROOT=%(repo)s
export PATH=$HOME/arm13/usr/bin:$PATH
source tools/common.sh
T=tools/traces/%(trace)s.trace
"$MGBA_RUN" "$ORIG_ROM" --frames 3710000 --game-frame-addr "$GAME_FRAME_ADDR" --quiet --bios "$GBA_BIOS" --input "$T" \
  --until-game-frame %(until)d --dump-mem-at-when %(at)s %(prefix)s $(poke_args "$ORIG_ROM" "$T") > %(log)s 2>&1
echo exit=$? >> %(log)s
'''


def launch(name, trace, until, at, d):
    os.makedirs(d, exist_ok=True)
    sh = os.path.join(d, f"run_{name}.sh")
    open(sh, "w").write(SHELL % dict(repo=REPO, trace=trace, until=until, at=",".join(map(str, sorted(at))),
                                       prefix=os.path.join(d, "d"), log=os.path.join(d, f"log_{name}.txt")))
    os.chmod(sh, 0o755)
    p = subprocess.Popen(["setsid", "nohup", sh], stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                         stderr=subprocess.DEVNULL)
    print(name, "pid", p.pid)


def cmd_run():
    allroute = set()
    for sec in sections():
        allroute.update(frames_for(sec))
    # the unsplit reference: every compare and start frame (24 dumps, mgba_run takes up to 64)
    ref = sorted(allroute)
    if "noref" not in sys.argv:   # (the unsplit replay takes ~30 min; "run noref" starts only the sections)
        launch("ref", "beastsp", max(ref) + 1, ref, os.path.join(WORK, "ref"))
    for name, resume, shift, R, end in sections():
        at = [f - shift for f in frames_for((name, resume, shift, R, end)) if f - shift > 0]
        launch(name, name, max(at) + 1, at, os.path.join(WORK, "sec", name))


# ---- analysis -------------------------------------------------------------------------------------------
def load_syms():
    syms = []
    for l in open(os.path.join(REPO, "bn6f/bn6f.map")):
        m = re.match(r"\s+0x([0-9a-f]{8})\s+([A-Za-z_]\w*)\s*$", l)
        if m:
            a = int(m.group(1), 16)
            if 0x02000000 <= a < 0x04000000:
                syms.append((a, m.group(2)))
    syms.sort()
    return syms


def sym(syms, addr):
    k = bisect.bisect_right([a for a, _ in syms], addr) - 1
    return f"{syms[k][1]}+{addr - syms[k][0]:#x}" if k >= 0 else "?"


def rd(d, f, reg):
    p = os.path.join(d, f"d_{f}.{reg}.bin")
    return open(p, "rb").read() if os.path.exists(p) else None


def ranges(idx, gap=8):
    out = []
    for i in idx:
        if out and i - out[-1][1] <= gap:
            out[-1][1] = i
        else:
            out.append([i, i])
    return out


def rd_ref(f, reg):
    for d in (os.path.join(WORK, "ref"),):
        b = rd(d, f, reg)
        if b is not None:
            return b
    raise FileNotFoundError(f"unsplit dump {f}.{reg}")


def u(b, a, n, base=0x02000000):
    return int.from_bytes(b[a - base:a - base + n], "little")


def cmd_analyze():
    syms = load_syms()
    print("section | route frame | EWRAM total/real | IWRAM total/real | pal | oam | mode s/u | counter s/u")
    detail = []
    for name, resume, shift, R, end in sections():
        cmps = [("end", end)] + ([("mid", MID[name])] if name in MID else [])
        for label, F in cmps:
            row = {}
            for reg, base in REGS:
                s = rd(os.path.join(WORK, "sec", name), F - shift, reg)
                r = rd_ref(F, reg)
                if s is None:
                    row[reg] = None
                    continue
                diff = [i for i in range(len(s)) if s[i] != r[i]]
                if R is not None:
                    s0 = rd(os.path.join(WORK, "sec", name), R + 3 - shift, reg)
                    r0 = rd_ref(R + 3, reg)
                    stale = [i for i in diff if r0[i] == r[i] and s0[i] == s[i]]
                else:
                    stale = diff
                ss = set(stale)
                real = [i for i in diff if i not in ss]
                row[reg] = (len(diff), len(real), real, stale, base)
            se, re_ = rd(os.path.join(WORK, "sec", name), F - shift, "ewram"), rd_ref(F, "ewram")
            mode = (se[0x0200A480 - 0x02000000], re_[0x0200A480 - 0x02000000])
            ctr = (u(se, 0x0200A210, 2), u(re_, 0x0200A210, 2))
            f = lambda k: "-" if row[k] is None else f"{row[k][0]}/{row[k][1]}"
            print(f"{name} {label} | {F} | {f('ewram')} | {f('iwram')} | {f('pal')} | {f('oam')} | "
                  f"{mode[0]:#x}/{mode[1]:#x} | {ctr[0]}/{ctr[1]} (route mod 65536 = {F % 65536})")
            detail.append((name, label, F, row, se, re_))
    for name, label, F, row, se, re_ in detail:
        print(f"\n== {name} {label} route frame {F}")
        for reg in ("ewram", "iwram"):
            if row[reg] is None:
                continue
            tot, nreal, real, stale, base = row[reg]
            print(f" {reg}: {tot} differ, {tot - nreal} stale, {nreal} real")
            for lo, hi in ranges(real)[:25]:
                print(f"   real {base + lo:#010x}-{base + hi:#010x} ({hi - lo + 1}b span) {sym(syms, base + lo)}")
        # key state (EWRAM; section value / unsplit value)
        names = {k: v for v, k in syms}
        for n, sz in [("eGameState_MapId", 2), ("eGameState_GameProgress", 1), ("eGameState_ProtectedZenny", 4),
                      ("eGameState_ProtectedBugfrags", 4), ("eGameState_ZennyChecksumMirror", 4)]:
            if n in names:
                print(f"   {n}: sec {u(se, names[n], sz):#x} unsplit {u(re_, names[n], sz):#x}")
        e0 = names.get("eEventFlags")
        if e0:
            a, b = se[e0 - 0x02000000:e0 - 0x02000000 + 0x5A8], re_[e0 - 0x02000000:e0 - 0x02000000 + 0x5A8]
            print(f"   eEventFlags (0x5A8 bytes) differing: {sum(x != y for x, y in zip(a, b))}")


if __name__ == "__main__":
    {"run": cmd_run, "analyze": cmd_analyze}[sys.argv[1]]()
