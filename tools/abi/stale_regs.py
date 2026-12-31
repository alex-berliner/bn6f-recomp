#!/usr/bin/env python3
"""Find readable functions that read a register the original set itself and the C never did.

  tools/abi/stale_regs.py [--function NAME ...] [--files a.c ...]    the reads, one per line
  tools/abi/stale_regs.py --test                                     the fixtures in tools/abi/tests/stale
  tools/abi/preserves.py                                             has them in its report (the gate's way)

The bug of sound_setM4AControl_814EE2C (fixed in c67cb7547): the original keeps the driver's address in r4,
which it loads itself, over `bl SampleFreqSet`, and stores the unlock word through it afterwards. The C kept
the address in a local and took "the callee's r4" from the call's result struct for the store. The callee
only preserves r4, so the C got whatever r4 its own caller had left: a stray write, and no sound at all.

tools/abi/preserves.py interprets every readable function and knows which values are still "the entry value
of rN". This looks at where such a value is consumed (computed with, used as an address, stored, tested,
handed to a guest call that reads the register, or returned in another register) and asks the original:

  not an input   the function's contract (lifted header) has no rN input: the original never reads the rN
                 its caller left, so it had set rN itself before the read the C copies.
  overwritten    rN is an input, but at every call of the callee G after (or at) which the C reads it, the
                 original has already put something else in rN (tools/abi/asm_sim.py followed with a join
                 that keeps "may still be the entry value").

A read of a register the original also reads from its caller is right and not reported. Approximate in one
direction: where paths join with different values the C value is unknown and is not reported. REVIEWED lists the
functions checked by hand where the original's value cannot be followed; a function that changes stays listed, so
look again when you convert it anew.

Why the function test (tools/convert/farm.py, cport/host/difftest.c) passes such code: it runs the C from the
original's recorded registers, where the caller often holds the same value in that register; in the port the
caller may be typed C that does not. For the sound function the two recorded calls that reach the store were
left out as "out of domain": SampleFreqSet waits for a scanline, which never comes on the host.
"""
from __future__ import annotations

import argparse
import glob
import json
import os
import re
import sys
from dataclasses import asdict, dataclass

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import asm_sim  # noqa: E402  # pyright: ignore[reportImplicitRelativeImport]
import leftovers  # noqa: E402  # pyright: ignore[reportImplicitRelativeImport]


# how many registers from r0 on each BIOS call reads (3 for the ones not listed)
BIOS_ARGS = {0: 0, 1: 1, 2: 0, 3: 0, 4: 2, 5: 0, 6: 2, 7: 2, 8: 1, 9: 1, 0xA: 2, 0xD: 0, 0x19: 1,
             **dict.fromkeys(range(0x11, 0x19), 2)}


REGS = tuple(f"r{n}" for n in range(13))
SAVED = {"r4", "r5", "r6", "r7", "r8", "r9", "r11"}   # r10 is the toolkit, everywhere


TESTS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tests", "stale")
REVIEWED = {
    "sandwormAttack_80DEDE0": "r4 and r6 are its spawn arguments, kept in its stack frame through r7 and loaded back",
    "drawCodedChipRow_8047664": "a bug of the original, fixed (docs/ORIGINAL_BUGS.md 9): the C reads the menu its caller has in r5",
    "ow_eventInitSceneOnMenuDone_812BFAC": "r5 is the scene, kept in r7 over HandleLibraryMenu and moved back",
}


@dataclass(frozen=True)
class StaleRead:
    file: str
    line: int
    function: str
    reg: str
    kind: str              # not an input | overwritten
    how: str               # read | passed to G in rN | returned in rN
    after: str             # the callee the C read it back from, "" when from the function's start
    text: str
    defined_in: str = ""


class MayEntry(asm_sim.AsmSim):
    """AsmSim whose joins keep "may still be the entry value", recording it per instruction."""

    def __init__(self, orig):
        super().__init__(orig)
        self.rec: dict[int, int] | None = None
        self.reads: set[int] = set()
        self.open_ = False
        self.unknown: set[int] = set()           # entries that reach code this does not follow
        self.real: dict[int, frozenset[int]] = {}
        self.cache: dict[int, dict[int, int] | None] = {}
        self.exit: dict[int, tuple] = {}          # what each register may hold when the entry returns

    def _join(self, a: tuple, b: tuple) -> tuple:
        def j(x, y, n=None):
            if x == y:
                return x
            for v in (x, y):
                if v is not None and v[0] == "E":
                    return v
            return None
        slots = dict(a[2])
        for k, v in b[2]:
            slots[k] = j(slots[k], v) if k in slots else v
        return (a[0], tuple(j(x, y) for x, y in zip(a[1], b[1])), tuple(sorted(slots.items())),
                tuple(x if x == y else None for x, y in zip(a[3], b[3])))

    def _step(self, addr: int, state: tuple, rets: list):
        if self.nest == 0 and self.rec is not None:
            m = 0
            for n in range(13):
                if state[1][n] == ("E", n):
                    m |= 1 << n
            self.rec[addr] = self.rec.get(addr, 0) | m
            self.reads |= self.consumed(addr, state)
        return super()._step(addr, state, rets)

    def consumed(self, addr: int, state: tuple) -> set[int]:
        """The registers whose entry values the instruction at ADDR works with. Copies (mov, push, a stack
        slot) are not reads: the value is followed to where it is used."""
        text = self.insn[addr].split("//")[0].strip()
        op, _, rest = text.partition(" ")
        if op in ("push", "pop", "mov", "movs", "movflag", "b", "nop") or (op in ("ldr", "str") and "[sp" in rest):
            return set()
        regs: list[str] = []
        targets: frozenset[int] | tuple = ()
        if op == "bl":
            a = self.addr(rest.split()[0]) if rest.split() else None
            targets = () if a is None else (a,)
            self.open_ |= a is None
        elif op == "bx":
            v = state[1][asm_sim.reg_num(rest) or 0]
            if v is None or v[0] not in ("E", "IN"):    # not a return: an indirect call
                k = asm_sim.kset(v)                     # the functions of a jump table
                targets = k or ()
                self.open_ |= k is None
        elif op in ("swi", "svc"):
            m = re.search(r"(0x[0-9a-fA-F]+|\d+)", rest)
            regs = [f"r{n}" for n in range(BIOS_ARGS.get(int(m[1], 0) if m else -1, 3))]
        else:
            regs = re.findall(r"\br(?:1[0-2]|\d)\b", rest)
            for x, y in re.findall(r"\br(\d+)-r(\d+)", rest):
                regs += [f"r{n}" for n in range(int(x), int(y) + 1)]
            if op.startswith("ldm"):
                regs = regs[:1]
            elif op.startswith("ldr") or op in ("neg", "mvn") or (rest.count(",") >= 2 and not op.startswith(("st", "cmp", "cmn", "tst"))):
                regs = regs[1:]                 # the first one is only written
        for a in targets:
            regs += [f"r{n}" for n in self.inputs_of(a & ~1)]
            self.open_ |= (a & ~1) in self.unknown
        return {v[1] for v in (state[1][int(r[1:])] for r in regs) if v is not None and v[0] == "E" and v[1] < 13}

    def inputs_of(self, entry: int) -> frozenset[int]:
        """The registers the original at ENTRY really works with as its caller left them: narrower than the
        header's inputs, which count some saves and restores. Code this cannot follow (an indirect call) adds
        nothing, and the entry is then in `unknown`."""
        if entry not in self.real:
            self.real[entry] = frozenset()       # recursion: what the rest of the cycle reads
            keep = (self.rec, self.reads, self.nest, self.open_)
            self.rec, self.reads, self.nest, self.open_ = {}, set(), 0, False
            try:
                self.exit[entry] = self._run(entry, (None,) * 13).regs
                self.cache[entry] = self.rec
                self.real[entry] = frozenset(self.reads)
            except (asm_sim.Fail, RecursionError):
                self.cache[entry] = None
                self.real[entry] = frozenset(self.reads)     # as far as it went
                self.open_ = True
            if self.open_:
                self.unknown.add(entry)
            self.rec, self.reads, self.nest, self.open_ = keep
        return self.real[entry]

    def header(self, addr: int):
        """A callee not followed: every register may come back as it went in."""
        e = super().header(addr)
        if e is None:
            return None
        return asm_sim.Effect(e.sp_delta, tuple(v if v is not None else ("E", n) for n, v in enumerate(e.regs)))

    def at(self, entry: int) -> dict[int, int] | None:
        """Address -> mask of the registers that may still hold their entry value there; None when the
        function cannot be followed."""
        self.inputs_of(entry)
        return self.cache[entry]

    def call_masks(self, entry: int, callee: str) -> tuple[int, int] | None:
        """(registers that may hold the entry value at some call of CALLEE, the same after it)."""
        rec = self.at(entry)
        want = self.addr(callee) if not callee.startswith("@") else int(callee[1:], 16)
        if rec is None or want is None:
            return None
        before = after = 0
        found = False
        for a, m in rec.items():
            t = self.insn[a].split("//")[0].split()
            if len(t) == 2 and t[0] == "bl" and self.addr(t[1]) == want:
                found = True
                before |= m
                after |= rec.get(self.next_addr(a), 0)
        if not found:                            # through a table, or a branch: any place it can leave from
            for a, m in rec.items():
                if re.match(r"(bx r(?!14)|b |b\w\w )", self.insn[a]):
                    before |= m
                    after = ~0
                    found = True
        return (before, after) if found else None


def statement_start(toks: list[str], i: int) -> int:
    """The first token of the statement around token I, or of its part of `R3 = a, R1 = b;`, wherever its lines break."""
    depth, comma = 0, None
    for k in range(min(i, len(toks) - 1) - 1, -1, -1):
        t = toks[k]
        if t in (")", "]"):
            depth += 1
        elif t in ("(", "["):
            if depth:
                depth -= 1
            else:
                comma = None          # that comma was between the arguments of a call around I
        elif t == "," and not depth:
            comma = k if comma is None else comma
        elif t in (";", "{", "}") and not depth:
            return k + 1 if comma is None else comma + 1
    return 0 if comma is None else comma + 1


class Stale:
    """The hooks preserves.Frame calls (used, calls) while it interprets a function."""

    def __init__(self, an):
        self.an = an
        self.found: dict[tuple, StaleRead] = {}
        self._sim: MayEntry | None = None
        self._own: dict[str, frozenset[str]] = {}

    @property
    def sim(self) -> MayEntry:
        if self._sim is None:
            self._sim = MayEntry(self.an.orig)
        return self._sim

    def own(self, name: str) -> frozenset[str]:
        """The registers the original's own instructions set (a pop aside). One that only a callee changes is not a
        value of this function's: what the C hands on is what the callee left, or did not. Read from the text, before
        anything is followed: most values the C reads are in registers their function never sets."""
        if name not in self._own:
            o = self.an.entries.get(name)
            out: set[str] = set()
            path, a, b = o.unit.source if o is not None else ("", 0, 0)
            for text in leftovers.INSN_RE.findall(leftovers._read(path)[a:b if b >= 0 else None]) if path else ():
                op, _, rest = text.split("//")[0].strip().partition(" ")
                if op.startswith("ldm"):
                    m = re.search(r"\{([^}]*)\}", rest)
                    out |= {f"r{n}" for n in asm_sim.reg_list(m[1])} if m else set()
                elif not op.startswith(("push", "pop", "st", "b", "cmp", "cmn", "tst", "svc", "swi")):
                    m = re.match(r"\s*(r1[0-2]|r\d)\b", rest)
                    out |= {m[1]} if m else set()
            self._own[name] = frozenset(out)
        return self._own[name]

    def inputs(self, name: str) -> set[str] | None:
        a = self.an.orig.entry_addr(name) if name in self.an.entries else None
        if a is None:
            return None
        real = {f"r{n}" for n in self.sim.inputs_of(a)}
        return real | self.an.entries[name].unit.inputs if a in self.sim.unknown else real

    def add(self, fr, i: int, reg: str, kind: str, how: str, after: str) -> None:
        root = fr.chain[0]
        fd = self.an.src.lookup(root, "")
        r = StaleRead(fr.fd.file, fr.fd.lines[min(i, len(fr.fd.lines) - 1)], root, reg, kind, how, after,
                      fr.text(min(i, len(fr.fd.lines) - 1)), fd.file if fd else "")
        self.found.setdefault((r.function, r.reg, r.file, r.line, r.how), r)

    def masks(self, root: str, callee: str) -> tuple[int, int] | None:
        a = self.an.orig.entry_addr(root)
        return self.sim.call_masks(a, callee) if a is not None else None

    def use(self, fr, v, i: int) -> None:
        reg = v[1]
        root = fr.chain[0]
        if reg == "r10" or reg not in self.own(root):     # r10: the toolkit, everywhere
            return
        first = statement_start(fr.fd.toks, i)
        if fr.fd.toks[first:first + 2] == [reg.upper(), "="]:
            return                    # `R2 = (out & keep) | (R2 & ~keep)`: writes it, or leaves it alone
        ins = self.inputs(root)
        if ins is None:
            return
        after = sorted(o[2] for o in v[2] if o[0] == "after")
        if reg not in ins:
            self.add(fr, i, reg, "not an input", "read", ",".join(after))
        elif after:
            n = int(reg[1:])
            if any(o[0] == "after" and o[1] != n for o in v[2]):
                return                # held in another register over the call
            ms = [self.masks(root, g) for g in after]
            if all(m is not None and not m[1] >> n & 1 for m in ms):
                self.add(fr, i, reg, "overwritten", "read", ",".join(after))

    def leave(self, fr, state: dict) -> None:
        """The function returns with STATE: a register it returns may not hold what its caller left in another one,
        unless the original reads that one."""
        root = fr.chain[0]
        o = self.an.entries.get(root)
        for loc in REGS:
            v = state.get(loc)
            if v is None or v[0] != "E" or v[1] == loc or v[1] not in SAVED or o is None or loc not in o.unit.outputs \
                    or v[1] not in self.own(root):
                continue
            ins = self.inputs(root)
            left = self.sim.exit.get(self.an.orig.entry_addr(root) or 0)
            if left is None or left[int(loc[1:])] == ("E", int(v[1][1:])):
                continue              # the original leaves it there, too (`pop {r1}; mov r8, r1`)
            if ins is not None and v[1] not in ins:
                self.add(fr, len(fr.fd.lines) - 1, v[1], "not an input", f"returned in {loc}", "")

    def call(self, fr, name: str, i: int) -> None:
        root = fr.chain[0]
        held = {reg: v[1] for reg in REGS if (v := fr.st.get(reg)) is not None and v[0] == "E" and v[1] in SAVED
                and v[1] in self.own(root)}            # r0-r3 left over: leftovers.py
        a = self.an.orig.entry_addr(name) if held and name != "L_" + root else None    # L_: its own lifted original
        if a is None or self.an.orig.of(name) is None or (ins := self.inputs(root)) is None:
            return
        for reg in sorted(held.keys() & {f"r{n}" for n in self.sim.inputs_of(a)}):
            m = self.masks(root, name)
            if m is not None and m[0] >> int(reg[1:]) & 1:
                continue              # the original passes on what its caller left there, too
            if held[reg] not in ins:
                self.add(fr, i, held[reg], "not an input", f"passed to {name} in {reg}", "")
            elif held[reg] == reg and m is not None:
                self.add(fr, i, reg, "overwritten", f"passed to {name} in {reg}", "")


def message(r: StaleRead) -> str:
    """One line on what is wrong and what to do."""
    what = r.how if r.how != "read" else "read" + (f" back after {r.after}" if r.after else "")
    return (f"{r.reg} is {what}, but the C never set it: it holds what the caller of {r.function} left there, while "
            f"the original has put its own value in {r.reg}. Use that value (a local, or a wrapper argument)")


def result(an, stale: Stale, only: set[str] | None = None, files: set[str] | None = None) -> list[StaleRead]:
    """What STALE found, of the entries ONLY and of the files FILES (base names), without the REVIEWED ones."""
    return sorted((r for r in stale.found.values() if r.function not in REVIEWED
                   and (only is None or r.function in only)
                   and (files is None or os.path.basename(r.defined_in) in files)),
                  key=lambda r: (r.file, r.line, r.reg))


def run_tests() -> int:
    """Each fixture in tools/abi/tests/stale/*.c holds functions under their real names and what must be found:
    `/* expect NAME: r4 */`, `-` for nothing."""
    import preserves
    real, failed = leftovers.load_contracts(), 0
    for path in sorted(glob.glob(os.path.join(TESTS, "*.c"))):
        an = preserves.Analyzer(preserves.Source([path]), preserves.Originals(real, leftovers.DEFAULT_GRAPH))
        _, found = preserves.scan_both(an)
        for m in preserves.EXPECT_RE.finditer(open(path).read()):
            want, have = leftovers.names(m[2]), {r.reg for r in found if r.function == m[1]}
            failed += want != have
            print(f"{'ok  ' if want == have else 'FAIL'} {os.path.basename(path)} {m[1]}: expected "
                  f"{' '.join(sorted(want)) or '-'}, got {' '.join(sorted(have)) or '-'}", file=sys.stderr)
    print(f"stale tests: {'FAILED' if failed else 'all passed'}", file=sys.stderr)
    return 1 if failed else 0


def main() -> int:
    import preserves
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("paths", nargs="*", default=preserves.DEFAULT_PATHS)
    ap.add_argument("--function", action="append")
    ap.add_argument("--files", nargs="+")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--test", action="store_true", help="run the fixtures in tools/abi/tests/stale")
    a = ap.parse_args()
    if a.test:
        return run_tests()
    an = preserves.load(a.paths)
    _, rs = preserves.scan_both(an, set(a.function) if a.function else None, set(a.files) if a.files else None)
    if a.json:
        json.dump([asdict(r) for r in rs], sys.stdout, indent=1)
        return 0
    for r in rs:
        print("\t".join([f"{os.path.basename(r.file)}:{r.line}", r.function, r.reg, r.kind, r.how, r.after, r.text]))
    print(f"{len(rs)} stale reads in {len({r.function for r in rs})} of {len(an.entries)} functions", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
