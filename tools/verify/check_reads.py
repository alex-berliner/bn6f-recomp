#!/usr/bin/env python3
"""tools/contract_outputs.py held against the ORIGINAL game while it plays the routes (tools/read_check.h does the watching).

  tools/verify/check_reads.py [--routes a,b] [-j N] [--against REV] [--out DIR] [--judge-only]

(a) Every branch through a register that runs goes where the analysis says that instruction may go: a table's functions
    (itargets, NAMED_TABLES), the function of a literal pool (_direct()), or a function whose address is taken, entered at its
    start or at a label whose address is taken (_closed()); a return goes behind a call. A function that _callers() counts as
    never called does not run.
(b) After a function returns, no instruction reads one of its outputs that the analysis calls unread, before a write. The
    outputs that REV's version of contract_outputs.py still called read are counted on their own: they are what a change of
    the rules has to prove.
A copy into a call queue (contract_outputs.QUEUES) is no such read: the queued function's own reads are what counts.
Exit status 1 with a counterexample. Results of a route are kept in DIR (default build/reads) while rules and ROM stay.
--recorded KEY judges the results of DIR/KEY by today's rules, when those watch no output that KEY's did not."""
from __future__ import annotations

import argparse
import bisect
import collections
import concurrent.futures as cf
import hashlib
import importlib.util
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import contract_outputs as co  # noqa: E402
import data_types  # noqa: E402
import gamepaths  # noqa: E402

CHECK = Path(gamepaths.MGBA_RUN).parent / "mgba_check"
BRANCH = re.compile(r"^\s*([0-9a-f]+):\s+(?:[0-9a-f]{4,8} ?)+\s+(\w+)(?:\s+(.*?))?\s*(?:[;@].*)?$")


def unread(module, analysis) -> dict[str, set[str]]:
    """Function -> its lifted outputs that no caller reads, as MODULE's ANALYSIS has it."""
    out = {}
    for n, c in module.contracts().items():
        live = analysis.caller_live(n)
        out[n] = set() if live is None else {x for x in c["outputs"] - c["preserved"] if x in co.BIT and not live & co.BIT[x]}
    return out


def version(rev: str):
    """contract_outputs.py as it was at REV, working on this tree."""
    text = subprocess.run(["git", "show", f"{rev}:tools/contract_outputs.py"], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    with tempfile.TemporaryDirectory() as d:
        (Path(d) / "contract_outputs_old.py").write_text(text)
        spec = importlib.util.spec_from_file_location("contract_outputs_old", f"{d}/contract_outputs_old.py")
        m = importlib.util.module_from_spec(spec)
        sys.modules[spec.name] = m
        spec.loader.exec_module(m)
    m.ROOT = str(ROOT)
    return m


def routes() -> list[tuple[str, int, int]]:
    """(name, first game frame to watch, last), the longest first."""
    out = []
    for line in (Path(gamepaths.TRACES) / "routes.tsv").read_text().splitlines():
        f = line.split("\t")
        if not line.startswith("#") and len(f) >= 3 and f[1].isdigit():
            out.append((f[0], int(f[3]) if len(f) > 3 and f[3] else 0, int(f[1])))
    return sorted(out, key=lambda r: r[1] - r[2])


def play(name: str, first: int, last: int, rules: Path, out: Path) -> str:
    trace = Path(gamepaths.TRACES) / f"{name}.trace"
    res = out / f"{name}.txt"
    if res.exists():
        return ""
    args = subprocess.run(["bash", "-c", f'ROOT="{ROOT}"; . "$ROOT/tools/common.sh"; poke_args "$ORIG_ROM" "{trace}"'],
                          capture_output=True, text=True)
    if args.returncode < 0 or args.stderr:                  # (its last test may leave 1)
        return f"{name}: poke_args: {args.stderr.strip()[-300:]}"
    poke = args.stdout.split()
    tmp = res.with_suffix(".part")
    r = subprocess.run(["nice", str(CHECK), str(gamepaths.ORIG_ROM), "--quiet", "--bios", str(gamepaths.GBA_BIOS), "--input", str(trace.resolve()),
                        "--game-frame-addr", str(gamepaths.GAME_FRAME_ADDR), "--frames", str(max(200000, last * 2)),
                        "--until-game-frame", str(last), "--read-check", str(rules), str(tmp), str(first), str(last), *poke],
                       capture_output=True, text=True, timeout=14000)
    if r.returncode or not tmp.exists():
        return f"{name}: exit {r.returncode}: {r.stderr.strip()[-300:]}"
    with open(tmp, "a") as f:
        f.write("".join(f"# {x}\n" for x in r.stdout.splitlines()[-2:]))
    tmp.replace(res)
    return ""


class Places:
    """Addresses of the program's functions, labels and indirect branches."""

    def __init__(self, p) -> None:
        elf, _ = data_types.elf_symbols()
        self.addr = {n: elf[n] & ~1 for n in p.fns if n in elf}
        self.elf = elf
        self.starts = sorted((a, n) for n, a in self.addr.items())
        self.keys = [a for a, _ in self.starts]
        self.problems = []
        text = subprocess.run(["arm-none-eabi-objdump", "-d", "-z", str(gamepaths.ORIG_ELF)], capture_output=True, text=True, check=True).stdout
        code = collections.defaultdict(list)
        for line in text.splitlines():
            m = BRANCH.match(line)
            if m and self.indirect(m[2], m[3] or ""):
                a = int(m[1], 16)
                code[self.function(a)].append((a, self.text(m[2], m[3] or "")))
        self.site = {}
        for n, f in p.fns.items():
            mine = [i for i, x in enumerate(f.ins) if self.indirect(x.op, x.args)]
            rom = code.get(n, [])                # more in the ROM: code or data without a name behind the function
            if [self.text(f.ins[i].op, f.ins[i].args) for i in mine] != [t for _, t in rom[:len(mine)]]:
                self.problems.append(f"{n}: {len(mine)} indirect branches in the assembly, {len(rom)} others in the ROM")
                continue
            self.site.update(zip((x for x, _ in rom), ((n, i) for i in mine)))

    @staticmethod
    def text(op: str, args: str) -> str:
        a = re.sub(r"\s", "", args.split("//")[0])
        a = "pop" if op.startswith(("pop", "ldm")) else a.replace("r15", "pc").replace("sl", "r10").replace("fp", "r11").replace("ip", "r12").replace("r14", "lr")
        return f"{'pop' if a == 'pop' else re.sub('s$', '', op)} {a}"

    @staticmethod
    def indirect(op: str, args: str) -> bool:
        a = args.split("//")[0].replace(" ", "").replace("r15", "pc")
        return op in ("bx", "blx") and not re.match(r"[0-9a-f]+<", a) or op in ("mov", "add", "movs", "subs", "ldr") and a.startswith("pc,") \
            or (op.startswith("pop") or op.startswith("ldm")) and "pc" in a

    def function(self, a: int) -> str | None:
        i = bisect.bisect_right(self.keys, a) - 1
        return self.starts[i][1] if i >= 0 else None


def at_name(places: Places, x: int) -> str | None:
    at = places.site.get(x)
    return at[0] if at else None


def judge(a, places: Places, total: dict) -> tuple[collections.Counter, list[str]]:
    """Check (a): (what was seen, the counterexamples)."""
    p, seen, bad = a.p, collections.Counter(), []
    rom = data_types.rom()
    direct = {(n, i): t for n, i, t in a.direct}
    opened = set(a.open_sites)
    by_addr = {v: k for k, v in places.addr.items()}
    inner = {}
    for f, idx in a.inner.items():
        for lab, i in p.fns[f].labels.items():
            if i in idx and lab in places.elf:
                inner[places.elf[lab] & ~1] = (f, i)

    def half(x: int) -> int:
        o = x - 0x08000000
        return int.from_bytes(rom[o:o + 2], "little") if 0 <= o < len(rom) - 1 else -1

    def behind_call(t: int) -> bool:
        x = t & ~1
        if x < 0x4000:
            return True                                     # the BIOS (interrupts)
        if 0x03005B00 <= x < 0x03005B00 + 0x1ED4:
            x = x - 0x03005B00 + (places.elf["IWRAMRoutinesROMLocation"] & ~1)
        # `bl`, or `bx rN` with the LR set before it; `adr lr; bx r0` of the interrupt dispatcher is ARM code
        return half(x - 2) >> 11 == 31 or half(x - 2) >> 7 == 0x8E or places.function(t & ~1) in p.arm

    # code that runs from a copy in IWRAM: the mixer, and the wireless adapter's interrupt handler
    copies = ((0x03005700, 0x400, places.elf["SoundMainRAM"] & ~1), (0x030004D4, 0x960, places.elf["IntrSIO32"] & ~1))

    def home(x: int) -> int:
        return next((x - at + src for at, size, src in copies if at <= x < at + size), x)

    for (s, t), n in total["edge"].items():
        s, t = home(s), home(t)
        # the save code copies short routines to the stack and calls them there (sub_814D8F0 and
        # save_runCompareRoutineFromStack_814D9C4 load copyBytesForward_814D8CC and copy_compareToFirstMismatch): each is address-taken
        if 0x03007000 <= t < 0x03008000 and at_name(places, s) == "rfu_dispatchCallFromCallback_814DA6C" or \
                0x03007000 <= s < 0x03008000 and behind_call(t):
            seen["copy on the stack"] += 1
            continue
        at = places.site.get(s)
        f = by_addr.get(t & ~1)
        name, entry = (f, 0) if f else inner.get(t & ~1, (None, 0))
        where = f"{at[0] if at else '?'} {s:#010x} -> {t:#010x} {name or places.function(t & ~1)}, {n} times"
        if at is None and half(s) == 0x46F7 and behind_call(t):
            seen["return"] += 1                             # `mov pc, lr` that the source writes as a `.word`
            continue
        if at is None:
            bad.append(f"no such branch in the assembly: {where}")
            continue
        fn = p.funcs[at[0]]
        kind = fn.steps[at[1]].kind
        if fn.arm:
            ok = name in a.taken if name else True
            seen["ARM code"] += 1
        elif at in direct:
            ok = f == direct[at]
            seen["literal pool"] += 1
        elif kind == "ret":
            ok = f is None and (behind_call(t) or places.function(t & ~1) in p.arm)
            seen["return"] += 1
        elif at in a.itargets:
            ok = (name, entry) in a.ientries[at]
            seen["table"] += 1
        elif kind == "switch":
            ok = t & ~1 in {places.elf[lab] & ~1 for lab, i in p.fns[at[0]].labels.items() if i in fn.steps[at[1]].locals and lab in places.elf}
            seen["switch"] += 1
        elif at in opened:
            ok = (name in a.taken or f is not None) and (name in a.why or at in a.isites.get(name, ()) and a._may_reach(at[0], name, entry)) or \
                kind == "opaque" and f is None and (behind_call(t) or places.function(t & ~1) == at[0])   # returns, `bx pc`
            seen["any address taken"] += 1
        else:
            ok = name is None and places.function(t & ~1) == at[0] or name in a.why
            seen["not followed (everything is live)"] += 1
        if not ok:
            bad.append(f"{kind}: {where}")
    for x, (n, _, _) in total["func"].items():
        f = by_addr.get(x & ~1)
        if f and a.why.get(f) == ["no call site found"] and a.open_sites:
            bad.append(f"runs, but nothing is said to call it: {f}, {n} times")
        elif f in a.dead:
            bad.append(f"runs, but is said to be dead: {f}, {n} times")
    return seen, bad


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--routes")
    ap.add_argument("-j", type=int, default=6)
    ap.add_argument("--against", default="4086a5609^")
    ap.add_argument("--out", default=str(ROOT / "build" / "reads"))
    ap.add_argument("--judge-only", action="store_true")
    ap.add_argument("--recorded", help="judge the results in this folder of DIR, played with rules that watched at least today's outputs")
    o = ap.parse_args()
    subprocess.run(["make", "-s", "-C", str(ROOT / "tools"), "mgba_check"], check=True)
    a = co.analysis()
    new = unread(co, a)
    m = version(o.against)
    old = unread(m, m.Analysis(m.Program()))
    places = Places(a.p)
    entry = {n: places.elf[n] & ~1 | (n not in a.p.arm) for n in new if n in places.elf}
    text = "".join(f"{entry[n]:08x} {sum(1 << co.NAMES.index(x) for x in new[n]):x}\n" for n in sorted(entry))
    key = hashlib.sha1(text.encode() + CHECK.read_bytes() + Path(gamepaths.ORIG_ROM).read_bytes()).hexdigest()[:12]
    out = Path(o.out) / key
    out.mkdir(parents=True, exist_ok=True)
    rules = out / "rules.txt"
    rules.write_text(text)
    if o.recorded:
        def masks(f: Path) -> dict[str, int]:
            return {w[0]: int(w[1], 16) for w in map(str.split, f.read_text().splitlines())}
        was, now = masks(Path(o.out) / o.recorded / "rules.txt"), masks(rules)
        lacks = [x for x, v in now.items() if v & ~was.get(x, 0)]
        if lacks:
            raise SystemExit(f"{o.recorded} did not watch today's outputs of {len(lacks)} functions")
        out, o.judge_only = Path(o.out) / o.recorded, True
    want = [r for r in routes() if not o.routes or r[0] in o.routes.split(",")]
    if not o.judge_only:
        with cf.ThreadPoolExecutor(o.j) as ex:
            for err in ex.map(lambda r: play(*r, rules, out), want):
                if err:
                    print(err)
    total = {"edge": collections.Counter(), "func": {}, "read": collections.Counter(), "total": collections.Counter()}
    done = 0
    for name, first, last in want:
        f = out / f"{name}.txt"
        if not f.exists():
            continue
        done += 1
        for line in f.read_text().splitlines():
            w = line.split()
            if w[0] == "edge":
                total["edge"][int(w[1], 16), int(w[2], 16)] += int(w[3])
            elif w[0] == "func":
                n, r, mask = total["func"].get(int(w[1], 16), (0, 0, 0))
                total["func"][int(w[1], 16)] = (n + int(w[2]), r + int(w[3]), mask | int(w[4], 16))
            elif w[0] == "read":
                total["read"][int(w[1], 16), int(w[2]), int(w[3], 16), int(w[4])] += int(w[5])
            elif w[0] == "total":
                total["total"].update({k: int(v) for k, v in zip(w[1::2], w[2::2])})
    by_entry = {v: n for n, v in entry.items()}
    print(f"{done} of {len(want)} routes; " + ", ".join(f"{v:,} {k}" for k, v in total["total"].items()))
    for x in places.problems:
        print("not mapped:", x)
    seen, bad = judge(a, places, total)
    print("(a) indirect branches, distinct (site, target): " + ", ".join(f"{v} {k}" for k, v in seen.most_common()))
    print(f"    counterexamples: {len(bad)}")
    for x in sorted(bad)[:60]:
        print("   ", x)
    dropped = {(n, x) for n in new for x in new[n] - old.get(n, set())}
    held = {(by_entry[x], co.NAMES[r]) for x, (_, _, mask) in total["func"].items() for r in range(16) if mask >> r & 1}
    held = {(n, x) for n, x in held if x in new[n]}
    print(f"(b) unread outputs: {sum(map(len, new.values()))} in {sum(1 for v in new.values() if v)} functions, {len(held)} of them watched after a return")
    print(f"    newly unread against {o.against}: {len(dropped)} in {len({n for n, _ in dropped})} functions, "
          f"{len(dropped & held)} in {len({n for n, _ in dropped & held})} functions watched")
    reads = collections.defaultdict(list)
    kept = set()                # stored for a queued call, which the analysis gives its own reads (contract_outputs.QUEUES)
    for (x, r, pc, same), n in total["read"].items():
        if co.NAMES[r] in new[by_entry[x]] and places.function(pc) in co.QUEUES and co.NAMES[r] in co.QUEUES[places.function(pc)][1]:
            kept.add((by_entry[x], co.NAMES[r]))
        elif co.NAMES[r] in new[by_entry[x]]:
            reads[by_entry[x], co.NAMES[r]].append((pc, same, n))
    fresh = {k for k in reads if k in dropped}
    print(f"    copied into a call queue, not counted: {len(kept)}")
    print(f"    counterexamples: {len(fresh)} newly unread, {len(reads) - len(fresh)} others")
    for k in sorted(reads, key=lambda k: (k not in fresh, k))[:80]:
        print("   ", "NEW" if k in fresh else "old", *k, "; ".join(f"read at {pc:#010x} {places.function(pc)}, {n} times" + (", value as at entry" if same else "")
                                                                      for pc, same, n in reads[k][:3]))
    return 1 if bad or reads or done < len(want) else 0


if __name__ == "__main__":
    sys.exit(main())
