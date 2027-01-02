#!/usr/bin/env python3
"""Find readable functions that may leave changed a register the original leaves unchanged.

  tools/abi/preserves.py [PATH...]                JSON report on stdout, summary on stderr
  tools/abi/preserves.py --check ...              also exit 1 when there is a violation
  tools/abi/preserves.py --tsv FILE ...           also write the violations as TSV
  tools/abi/preserves.py --function NAME ...      only NAME (and what it needs)
  tools/abi/preserves.py --files a.c b.c ...      only the functions defined in these files
  tools/abi/preserves.py --test                   the fixtures in tools/abi/tests/preserves

A readable `Next F(void)` replaces the original F, so on return it may leave changed only what
the original may leave changed: the registers and flags the original writes and does not
restore, (outputs + "clobbers (unused by callers)") - preserved in the lifted header of F
(cport/src/lifted/*.c; tools/lifter/lift.py works them out from bn6f's assembly: may-write
and the push/pop save-restore). Everything else, a register the original pushes and pops
(r4-r11, kind `preserved`) or never writes (any of r0-r12, lr, the flags nz/c/v: kind
`unwritten`), and sp (kind `sp`), must come back with its entry value. Writing it anyway is
the bug of commit db481a6e (battle_releaseObject_80D9532 returned an object in r5, which its
original pushes and pops; a caller then freed the wrong object). Both directions are the same
check: a register the C "returns" that the original does not set is one it leaves changed.

How the C side is read: each readable entry is interpreted over its token stream (comments
blanked) with an abstract value per guest register, flag, sp, local variable and sp-relative
stack slot: the entry value of a register, sp + k, a constant, or "changed" (with where).
Paths are followed through if/else, loops (to a fixpoint), switch, break/continue and goto,
so a value saved at entry and written back on every path (`u32 s = R5; ... R5 = s;`,
`SP -= 4; ST32(SP, R4); ... R4 = LD32(SP); SP += 4;`) counts as restored. Changes come from
  - writes: `Rn = ...`, `Rn op= ...`, `Rn++`, `cpu.nz/c/v = ...`, `SET_FLAGS_*`, `SP`, `LR`,
    `&Rn` handed to a function;
  - GUEST_CALL(G): what G may leave changed. A lifted G: its original's set (as above, lr
    left out: GUEST_CALL keeps LR), narrowed by following G's instructions (tools/abi/
    asm_sim.py: shared epilogues in other functions, jump tables read from bn6f's data, a
    constant r0-r3 the caller passes that picks the handler, indirect calls the lifter could not
    resolve). A readable G: what its C leaves changed, within its original's set (G's own
    excess is reported at G, not again at every caller);
  - indirect calls (GUEST_CALL_ADDR, dispatch, run of a non-constant): a constant target as
    above; otherwise the union over the targets the routes observed at the original's
    indirect call sites (build-abi/graph.json), or every register when none were observed;
  - swi_call: r0-r3; a direct call of a Next function: as GUEST_CALL, plus lr;
  - helpers (any function defined in the scanned C): inlined with the caller's state and their
    arguments, so register-form helpers and save/restore helpers are followed exactly; past a
    depth of {depth} or in recursion, everything the helper may write, transitively.
The report's `stale` section is another check on the same reading of the C: a register the C reads as its
caller left it where the original had set it itself (tools/abi/stale_regs.py says how).
Two passes: every function with the headers' sets (fast), then the ones that pass reports
again with the instructions followed; the second can only remove hits, never add one.
Approximations: no path correlation (two `if (c)` with the same c are independent), memory
other than sp-relative slots is not tracked (a store through a pointer never hits a saved
slot), a local's array elements and struct fields are unknown. Every hit is checked by hand
against the original's assembly; a false positive is fixed in this analysis, not waived.
"""
from __future__ import annotations

import argparse
import bisect
import functools
import glob
import json
import os
import re
import sys
from dataclasses import asdict, dataclass

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import leftovers  # noqa: E402  # pyright: ignore[reportImplicitRelativeImport]
import lint  # noqa: E402  # pyright: ignore[reportImplicitRelativeImport]
import stale_regs  # noqa: E402  # pyright: ignore[reportImplicitRelativeImport]

ROOT = lint.ROOT
DEFAULT_PATHS = lint.DEFAULT_PATHS
INCLUDE = os.path.join(ROOT, "cport/include")
TESTS = os.path.join(ROOT, "tools/abi/tests/preserves")
MAX_DEPTH = 12                # helpers inlined this deep; deeper: their whole write set
__doc__ = (__doc__ or "").replace("{depth}", str(MAX_DEPTH))

REGS = [f"r{n}" for n in range(13)]
FLAGS = ["nz", "c", "v"]
LOCS = REGS + ["sp", "lr"] + FLAGS          # what a function may leave changed
ALL_REGS = frozenset(REGS + FLAGS)          # an unknown callee
TOKEN_RE = leftovers.TOKEN_RE
REG_TOKEN = re.compile(r"^R(1[0-2]|[0-9])$")
NUM_RE = re.compile(r"^(0[xX][0-9a-fA-F]+|\d+)[uUlL]*$")
ASSIGN_OPS = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="}
BINARY = {"||": 4, "&&": 5, "|": 6, "^": 7, "&": 8, "==": 9, "!=": 9, "<": 10, ">": 10, "<=": 10, ">=": 10,
          "<<": 11, ">>": 11, "+": 12, "-": 12, "*": 13, "/": 13, "%": 13}
BASE_TYPES = {"u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "vu8", "vu16", "vu32", "int", "unsigned",
              "signed", "char", "short", "long", "void", "bool", "_Bool", "float", "double", "const", "volatile",
              "static", "register", "struct", "union", "enum", "uintptr_t", "intptr_t", "size_t", "uint8_t",
              "uint16_t", "uint32_t", "int8_t", "int16_t", "int32_t", "Next", "GuestFn", "inline", "IWRAM_CODE",
              "IWRAM_HELPER", "IWRAM_THUMB", "COLD_PATH"}
WIDE_CASTS = {"u32", "s32", "int", "unsigned", "uintptr_t", "intptr_t", "uint32_t", "int32_t", "signed", "long"}
FLAG_SETTERS = {"SET_FLAGS_NZ": ("nz",), "SET_FLAGS_CMP": ("nz", "c", "v"), "SET_FLAGS_ADD": ("nz", "c", "v")}
NO_EFFECT_CALLS = {"LD8", "LD16", "LD32", "LDS8", "LDS16", "ZERO_FLAG", "NEGATIVE_FLAG", "CARRY_FLAG",
                   "OVERFLOW_FLAG", "GUEST_PTR", "sizeof", "offsetof", "dispatch_lookup", "dispatch_fast"}


class Unreachable(Exception):
    """The path ends inside an expression (a helper that never returns)."""


class ParseError(Exception):
    pass


# ── values ──────────────────────────────────────────────────────────────
# (kind, payload, origins): E = the entry value of register payload, S = entry sp + payload,
# K = the constant payload, T = unknown. Origins: where a register got a value that is not its
# entry value, (file, line, what), at most MAX_ORIGINS of them.
MAX_ORIGINS = 3
Origin = tuple[str, int, str]
Value = tuple[str, object, frozenset]
NONE: frozenset = frozenset()
TOP: Value = ("T", None, NONE)


def entry_value(loc: str) -> Value:
    return ("S", 0, NONE) if loc == "sp" else ("E", loc, NONE)


def is_entry(loc: str, v: Value) -> bool:
    return (v[0], v[1]) == (("S", 0) if loc == "sp" else ("E", loc))


def cap(origins: frozenset) -> frozenset:
    return origins if len(origins) <= MAX_ORIGINS else frozenset(sorted(origins)[:MAX_ORIGINS])


def join_value(a: Value | None, b: Value | None) -> Value:
    if a is None or b is None:
        v = a or b
        return ("T", None, v[2]) if v else TOP
    if a == b:
        return a
    if a[0] == b[0] and a[1] == b[1]:
        return (a[0], a[1], cap(a[2] | b[2]))
    if a[0] == "R" and b[0] == "R":           # records: field by field
        fa, fb = dict(a[1]), dict(b[1])
        fields = tuple(sorted((f, join_value(fa.get(f), fb.get(f)) if fa.get(f) != fb.get(f) else fa[f])
                              for f in fa.keys() | fb.keys()))
        return ("R", fields, NONE)
    return ("T", None, cap(a[2] | b[2]))


def record(fields: dict[str, Value]) -> Value:
    return ("R", tuple(sorted(fields.items())), NONE)


def field_of(v: Value, f: str) -> Value:
    if v[0] == "R":
        return dict(v[1]).get(f, TOP)
    return TOP


State = dict


def join(a: State | None, b: State | None) -> State | None:
    if a is None:
        return b
    if b is None or a is b:
        return a
    out = {}
    for k in a.keys() | b.keys():
        x, y = a.get(k), b.get(k)
        out[k] = x if x == y else join_value(x, y)
    return out


def join_all(states) -> State | None:
    out = None
    for s in states:
        out = join(out, s)
    return out


def arith(op: str, a: Value, b: Value) -> Value:
    """a OP b where both are known enough (sp + k, constants); otherwise unknown."""
    if a[0] == "K" and b[0] == "K":
        x, y = a[1], b[1]
        try:
            r = {"+": lambda: x + y, "-": lambda: x - y, "*": lambda: x * y, "&": lambda: x & y,
                 "|": lambda: x | y, "^": lambda: x ^ y, "<<": lambda: x << y if y < 64 else 0,
                 ">>": lambda: x >> y, "/": lambda: x // y if y else None, "%": lambda: x % y if y else None,
                 }.get(op, lambda: None)()
        except Exception:
            r = None
        return ("K", r & 0xFFFFFFFF, NONE) if r is not None else TOP
    if op == "+" and a[0] == "S" and b[0] == "K":
        return ("S", _s32(a[1] + b[1]), NONE)
    if op == "+" and a[0] == "K" and b[0] == "S":
        return ("S", _s32(a[1] + b[1]), NONE)
    if op == "-" and a[0] == "S" and b[0] == "K":
        return ("S", _s32(a[1] - b[1]), NONE)
    if op == "&" and a[0] == "S" and b[0] == "K" and b[1] & 0xFFFFFFFC == 0xFFFFFFFC and a[1] % 4 == 0:
        return ("S", a[1], NONE)        # sp is word aligned at entry
    return TOP


def _s32(x: int) -> int:
    x &= 0xFFFFFFFF
    return x - (1 << 32) if x & 0x80000000 else x


# ── the original's side ─────────────────────────────────────────────────

@dataclass(frozen=True)
class Orig:
    """One original entry: what it may leave changed, what it restores."""
    name: str
    unit: leftovers.Contract
    free: frozenset          # written and not restored
    preserved: frozenset     # written but restored on every path (push/pop)
    may_unwind: bool         # may return somewhere else or with a caller's frame popped


class Originals:
    """What each original function may leave changed: per entry from build-abi/graph.json
    (may_write - preserved, by address, so renames since the export do not matter), else
    from its unit's lifted header ((outputs + clobbers) - preserved)."""

    def __init__(self, contracts: leftovers.Contracts, graph: str | None):
        self.c = contracts
        self.by_start = {u.start: u for u in contracts.units}
        self.starts = sorted(self.by_start)
        self.addr_of: dict[str, int] = {u.unit: u.start for u in contracts.units}
        if os.path.exists(leftovers.LIFTED_H):
            for m in leftovers.PROTO_RE.finditer(open(leftovers.LIFTED_H).read()):
                self.addr_of.setdefault(m[1], int(m[2], 16))
        self.entry: dict[int, dict] = {}
        self.observed: dict[int, list[str]] = {}            # indirect call site -> targets the routes saw
        self.indirect: dict[int, frozenset | None] = {}      # unit start -> what its indirect calls may change
        self._words: dict[str, list[str]] | None = None
        self.graph_names: dict[str, int] = {}               # graph.json's names (as of its export) -> address
        self._cache: dict[str, Orig | None] = {}
        self._models: dict[str, StackModel | None] = {}
        self._sim = None
        self.use_sim = True                                  # follow the instructions (asm_sim)?
        self._refined: dict[tuple, tuple[frozenset, StackModel | None]] = {}
        if graph and os.path.exists(graph):
            g = json.load(open(graph))
            self.entry = {int(e["addr"], 16): e for e in g["entries"].values()}
            self.graph_names = {n: int(e["addr"], 16) for n, e in g["entries"].items()}
            for s in g["sites"]:
                if s.get("kind") in ("indirect", "jump"):
                    self.observed[int(s["addr"], 16)] = list(s.get("observed") or [])

    def _make(self, name: str, u: leftovers.Contract, addr: int) -> Orig:
        e = self.entry.get(addr)
        if e is not None:
            pres = frozenset(e["preserved"]) & frozenset(e["may_write"])
            free = frozenset(e["may_write"]) - pres
            unwind = bool(e.get("may_unwind"))
        else:
            pres = frozenset(u.preserved)
            free = frozenset((u.outputs | u.clobbers) - u.preserved)
            unwind = self._pops_frame(u, addr)
        free = frozenset(r for r in free if r in LOCS)
        return Orig(name, u, free, pres, unwind)

    def _pops_frame(self, u: leftovers.Contract, addr: int) -> bool:
        """An entry the graph lacks (one the lifter found after the export: loc_810C7F4, the tail of sub_810C7B6):
        does its own code return with sp moved, off a frame that whoever jumps there has pushed?"""
        try:
            m = stack_model(u, addr, lambda _callee: [*range(13), 14])
        except (TypeError, ValueError, IndexError, KeyError):
            return False
        return m is not None and m.sp_delta != 0

    def of(self, name: str | None) -> Orig | None:
        if name is None:
            return None
        if name not in self._cache:
            u = self.c.of(name)
            addr = self.addr_of.get(name, u.start if u else 0)
            self._cache[name] = self._make(name, u, addr) if u is not None else None
        return self._cache[name]

    def at_addr(self, addr: int) -> Orig | None:
        """The entry at ADDR, or (a jump into the middle of a function) its unit: what the code
        from there writes is part of what the whole unit writes."""
        u = self.within(addr)
        if u is None:
            return None
        key = f"@{addr & ~1:08X}"
        if key not in self._cache:
            self._cache[key] = self._make(u.unit if u.start == addr & ~1 else key, u,
                                          addr & ~1 if (addr & ~1) in self.entry else u.start)
        return self._cache[key]

    def entry_addr(self, name: str) -> int | None:
        if name.startswith("@"):
            return int(name[1:], 16)
        o = self.of(name)
        return self.addr_of.get(name, o.unit.start if o else None)

    def sim(self):
        if self._sim is None:
            import asm_sim
            self._sim = asm_sim.AsmSim(self)
        return self._sim

    def refined(self, name: str, consts: dict[int, int] | None = None) -> tuple[frozenset, StackModel | None]:
        """What the original NAME may leave changed, from its instructions (asm_sim: shared
        epilogues, jump tables, constant arguments CONSTS that pick the handler), within what its
        header allows; and how it returns when it moves sp or pops registers from its caller's
        frame (None otherwise). The header's set when the instructions are not followed."""
        o = self.of(name)
        if o is None:
            return ALL_REGS, None
        key = (name, tuple(sorted((consts or {}).items())))
        if key in self._refined:
            return self._refined[key]
        import asm_sim
        free, model = o.free, None
        addr = self.entry_addr(name)
        if addr is not None:
            args = tuple(asm_sim.K(consts[n]) if consts and n in consts else None for n in range(13))
            e = self.sim().effect(addr | 1, args)
            if e is not None:
                init = [args[n] if args[n] is not None else ("E", n) for n in range(13)]
                changed = {f"r{n}" for n in range(13) if e.regs[n] != init[n]}
                free = frozenset(r for r in o.free if r not in REGS or r in changed)
                if e.sp_delta or any(v is not None and v[0] == "IN" for v in e.regs):
                    model = StackModel(e.sp_delta, tuple(v if v is not None and v[0] in ("E", "IN") else None
                                                         for v in e.regs))
        self._refined[key] = (free, model)
        return free, model

    def model(self, name: str | None) -> StackModel | None:
        """How the original entry NAME returns, when it may pop its caller's frame (may_unwind)."""
        o = self.of(name)
        if o is None or not o.may_unwind:
            return None
        if self.use_sim:
            m = self.refined(name)[1] if name else None
            if m is not None:
                return m
        key = "#" + o.name
        if key not in self._models:
            def effects(callee: str | None) -> list[int]:
                c = self.of(callee) if callee else None
                regs = set(c.free if c is not None else ALL_REGS)
                return sorted({int(r[1:]) for r in regs if r in REGS} | {14})
            if (name or "").startswith("@"):
                addr = int(name[1:], 16)
            else:
                addr = self.addr_of.get(name or "", o.unit.start) if o.name == name else o.unit.start
            try:
                self._models[key] = stack_model(o.unit, addr, effects)
            except (TypeError, ValueError, IndexError):
                self._models[key] = None
        if self._models[key] is None and not self.use_sim and name:
            return self.refined(name)[1]         # the first pass too follows what pops our frame
        return self._models[key]

    def within(self, addr: int) -> leftovers.Contract | None:
        k = bisect.bisect_right(self.starts, addr & ~1) - 1
        u = self.by_start[self.starts[k]] if k >= 0 else None
        return u if u is not None and u.start <= (addr & ~1) < u.end else None

    def words(self) -> dict[str, list[str]]:
        """bn6f's data labels followed by `.word` lines: label -> the words (jump tables)."""
        if self._words is None:
            self._words = {}
            for path in glob.glob(os.path.join(ROOT, "bn6f/asm/*.s")) + glob.glob(os.path.join(ROOT, "bn6f/data/*.s")):
                lines = open(path, errors="replace").read().split("\n")
                for i, line in enumerate(lines):
                    m = re.match(r"^(\w+):", line)
                    if not m or i + 1 >= len(lines) or ".word" not in lines[i + 1]:
                        continue
                    w: list[str] = []
                    for x in lines[i + 1:i + 400]:
                        mm = re.match(r"\s*\.word\s+(.*?)\s*(//.*)?$", x)
                        if not mm:
                            break
                        w += [y.strip() for y in mm[1].split(",")]
                    self._words[m[1]] = w
        return self._words

    def table_targets(self, insns: list[tuple[int, str]], k: int) -> list[Orig] | None:
        """The functions `bx rX` at insns[k] may reach when rX was loaded from a jump table
        (`ldr rT, off_X // =TABLE ... ldr rX, [rT, rS]`): every function word of TABLE."""
        reg = insns[k][1].split()[1] if len(insns[k][1].split()) > 1 else ""
        base = None
        for j in range(k - 1, max(-1, k - 10), -1):
            m = re.match(rf"^ldr {reg}, \[(r\d+), ?(r\d+|#\w+)\]", insns[j][1])
            if m and base is None:
                base = m[1]
                continue
            if base is not None:
                m2 = re.match(rf"^ldr {base}, \w+ // =(\w+)", insns[j][1])
                if m2:
                    out = []
                    for w in self.words().get(m2[1], []):
                        o = self.of(re.sub(r"\s*\+\s*1$", "", w))
                        if o is not None:
                            out.append(o)
                    return out or None
        return None

    def indirect_set(self, o: Orig | None) -> frozenset:
        """What the indirect calls of O's unit may change: per call site, the union over the
        targets the routes observed and the functions of the jump table it loads from; every
        register when a site has neither (or the unit has no indirect call site)."""
        if o is None:
            return ALL_REGS
        u = o.unit
        if u.start not in self.indirect:
            path, a, b = u.source
            insns = [(int(m[1], 16), m[2].strip()) for m in
                     INSN_LINE.finditer(leftovers._read(path)[a:b if b >= 0 else None])] if path else []
            out: frozenset | None = frozenset()
            sites = 0
            for k, (addr, ins) in enumerate(insns):
                if not re.match(r"^bx r(\d|1[0-2])\b", ins):
                    continue
                sites += 1
                targets = [x for x in (self.at_addr(self.graph_names[n]) for n in self.observed.get(addr, [])
                                       if n in self.graph_names) if x is not None]
                targets += self.table_targets(insns, k) or []
                if not targets:
                    out = None
                    break
                out = out.union(*(t.free for t in targets))
            self.indirect[u.start] = out if sites else None
        s = self.indirect[u.start]
        return ALL_REGS if s is None else s - {"lr", "sp"}


# ── the original's stack: entries that pop their caller's frame ─────────

INSN_LINE = re.compile(r"/\* ([0-9A-F]{8}): (.*?) \*/")
GOTO_RE = re.compile(r"goto L_([0-9A-F]{8})")
REGLIST_RE = re.compile(r"\{([^}]*)\}")
COND_B = re.compile(r"^b(eq|ne|cs|cc|hs|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)$")
NO_WRITE = re.compile(r"^(cmp|cmn|tst|teq|str|strb|strh|b|bl|nop|svc|swi)$")
StackVal = tuple                 # ("E", n): register n's entry value; ("IN", k): the word at entry sp + k


def reg_num(name: str) -> int | None:
    name = name.strip().lower()
    alias = {"sp": 13, "lr": 14, "pc": 15, "ip": 12, "fp": 11, "sb": 9, "sl": 10}
    if name in alias:
        return alias[name]
    m = re.match(r"^r(\d+)$", name)
    return int(m[1]) if m else None


def reg_list(text: str) -> list[int] | None:
    out: list[int] = []
    for part in text.split(","):
        if "-" in part:
            a, b = (reg_num(x) for x in part.split("-"))
            if a is None or b is None:
                return None
            out += range(a, b + 1)
        else:
            n = reg_num(part)
            if n is None:
                return None
            out.append(n)
    return sorted(out)


@dataclass(frozen=True)
class StackModel:
    """How an original entry returns, from its Thumb code: the sp change and where each register
    r0-r12 comes from (its entry value, a word of the caller's frame, or unknown)."""
    sp_delta: int
    regs: tuple                  # 13 StackVal or None


def _fail(why: list | None, what: str) -> None:
    if why is not None:
        why.append(what)
    return None


def stack_model(unit: leftovers.Contract, entry: int, effects, why: list | None = None) -> StackModel | None:
    """Follow the original's instructions from ENTRY (from the lifted C's per-instruction comments;
    branches from its `goto L_x`), tracking sp, stack slots and register moves. None when the
    code does something this does not follow (ARM code, sp from a register, a branch out)."""
    cur = "start"
    path, a, b = unit.source
    if not path:
        return _fail(why, cur)
    text = leftovers._read(path)[a:b if b >= 0 else None]
    if "THUMB" not in leftovers._read(path)[max(0, a - 400):a]:
        return _fail(why, cur)
    insns: list[tuple[int, str, list[int]]] = []
    found = list(INSN_LINE.finditer(text))
    for k, m in enumerate(found):
        body = text[m.end():found[k + 1].start() if k + 1 < len(found) else len(text)]
        insns.append((int(m[1], 16), m[2].split("//")[0].strip(), [int(x, 16) for x in GOTO_RE.findall(body)]))
    index = {addr: k for k, (addr, _, _) in enumerate(insns)}
    if entry not in index:
        return _fail(why, cur)
    init = (0, tuple(("E", n) for n in range(15)), ())
    seen: dict[int, tuple] = {}
    work = [(index[entry], init)]
    rets: list[tuple] = []
    steps = 0
    while work:
        steps += 1
        if steps > 5000:
            return _fail(why, cur)
        k, state = work.pop()
        if seen.get(k) == state:
            continue
        if k in seen:                            # a loop that changes the state: give up
            if seen[k][0] != state[0]:
                return _fail(why, cur)
            old = seen[k]
            state = (state[0], tuple(x if x == y else None for x, y in zip(state[1], old[1])),
                     tuple(sorted(set(state[2]) & set(old[2]))))
            if state == old:
                continue
        seen[k] = state
        sp, regs, slots_t = state
        regs = list(regs)
        slots = dict(slots_t)
        addr, ins, gotos = insns[k]
        cur = ins
        op, _, args = ins.partition(" ")
        op = op.lower()
        ops = [x.strip() for x in re.split(r",(?![^{]*\})(?![^\[]*\])", args)] if args else []
        nexts = [k + 1]
        ret = False
        if op == "push" or (op in ("stmfd", "stmdb") and ops and ops[0] == "sp!"):
            lst = reg_list(REGLIST_RE.search(args)[1]) if REGLIST_RE.search(args) else None
            if lst is None:
                return _fail(why, cur)
            sp -= 4 * len(lst)
            for n, r in enumerate(lst):
                slots[sp + 4 * n] = regs[r]
        elif op == "pop" or (op in ("ldmfd", "ldmia") and ops and ops[0] == "sp!"):
            lst = reg_list(REGLIST_RE.search(args)[1]) if REGLIST_RE.search(args) else None
            if lst is None:
                return _fail(why, cur)
            for n, r in enumerate(lst):
                off = sp + 4 * n
                v = slots.get(off, ("IN", off) if off >= 0 else None)
                if r < 15:
                    regs[r] = v
            sp += 4 * len(lst)
            if 15 in lst:
                ret = True
        elif op in ("add", "sub") and ops and ops[0] == "sp":
            imm = re.match(r"^#(-?(?:0x[0-9a-fA-F]+|\d+))$", ops[-1])
            if not imm or (len(ops) == 3 and ops[1] != "sp"):
                return _fail(why, cur)
            sp += (1 if op == "add" else -1) * int(imm[1], 0)
            for off in [o for o in slots if o < sp]:
                del slots[off]
        elif op == "ldr" and len(ops) == 2 and re.match(r"^\[sp(?:,\s*#(0x[0-9a-fA-F]+|\d+))?\]$", ops[1]):
            m = re.match(r"^\[sp(?:,\s*#(0x[0-9a-fA-F]+|\d+))?\]$", ops[1])
            off = sp + (int(m[1], 0) if m[1] else 0)
            r = reg_num(ops[0])
            if r is None or r >= 13:
                return _fail(why, cur)
            regs[r] = slots.get(off, ("IN", off) if off >= 0 else None)
        elif op == "str" and len(ops) == 2 and re.match(r"^\[sp(?:,\s*#(0x[0-9a-fA-F]+|\d+))?\]$", ops[1]):
            m = re.match(r"^\[sp(?:,\s*#(0x[0-9a-fA-F]+|\d+))?\]$", ops[1])
            r = reg_num(ops[0])
            if r is None:
                return _fail(why, cur)
            slots[sp + (int(m[1], 0) if m[1] else 0)] = regs[r]
        elif op == "movflag":                    # bn6f macro: mov r0, #flag >> 8; mov r1, #flag & 0xFF
            regs[0] = regs[1] = None
        elif op == "mov" and len(ops) == 2 and ops[0] == "lr" and ops[1] == "pc":
            regs[14] = None
        elif op == "mov" and len(ops) == 2 and ops[0] == "pc" and ops[1] == "lr":
            ret = True
        elif op == "bx":
            r = reg_num(ops[0]) if ops else None
            if r == 14 or (r is not None and r < 15 and regs[r] is not None
                           and (regs[r] == ("E", 14) or regs[r][0] == "IN")):
                ret = True                       # bx lr, or `pop {r0}; bx r0` with the saved lr
            elif k > 0 and insns[k - 1][1].replace(" ", "") == "movlr,pc":
                for n in effects(None):          # an indirect call
                    regs[n] = None
            else:
                return _fail(why, cur)
        elif op == "bl":
            for n in effects(ops[0] if ops else None):
                regs[n] = None
        elif op == "b":
            if not gotos:
                return _fail(why, cur)                      # a tail branch out of the unit
            nexts = []
        elif COND_B.match(op):
            pass
        elif op in ("mov", "movs") and len(ops) == 2 and reg_num(ops[1]) is not None:
            d, r = reg_num(ops[0]), reg_num(ops[1])
            if d is None or d == 13 or r == 13:
                return _fail(why, cur)
            if d == 15:
                return _fail(why, cur)
            regs[d] = regs[r]
        elif NO_WRITE.match(op) or op.startswith(("str", "cmp", "tst")):
            pass
        elif op in ("ldmia", "stmia"):
            base = ops[0].rstrip("!") if ops else ""
            n = reg_num(base)
            if n == 13 or n is None:
                return _fail(why, cur)
            if op == "ldmia":
                lst = reg_list(REGLIST_RE.search(args)[1]) if REGLIST_RE.search(args) else None
                if lst is None or 15 in lst or 13 in lst:
                    return _fail(why, cur)
                for r in lst:
                    regs[r] = None
            if ops[0].endswith("!"):
                regs[n] = None
        else:
            d = reg_num(ops[0]) if ops else None
            if d is None or d >= 13:
                return _fail(why, cur)                      # writes sp or pc some other way
            if any(reg_num(x) == 13 for x in ops[1:]) and op not in ("add",):
                return _fail(why, cur)
            regs[d] = None
        if ret:
            rets.append((sp, tuple(regs[:13])))
            continue
        for g in gotos:
            if g not in index:
                return _fail(why, cur)
            work.append((index[g], (sp, tuple(regs), tuple(sorted(slots.items())))))
        for n in nexts:
            if n >= len(insns):
                return _fail(why, cur)
            work.append((n, (sp, tuple(regs), tuple(sorted(slots.items())))))
    if not rets:
        return _fail(why, cur)
    deltas = {r[0] for r in rets}
    if len(deltas) != 1:
        return _fail(why, cur)
    regs_out = tuple(rets[0][1][n] if all(r[1][n] == rets[0][1][n] for r in rets) else None for n in range(13))
    return StackModel(deltas.pop(), regs_out)


# ── the readable side: parsing ──────────────────────────────────────────

@dataclass
class FuncDef:
    name: str
    file: str              # path relative to ROOT
    static: bool
    is_next: bool
    params: list[str]
    toks: list[str]
    lines: list[int]
    match: dict[int, int]
    ast: object = None


def tokenize(text: str, first_line: int) -> tuple[list[str], list[int], dict[int, int]]:
    toks: list[str] = []
    lines: list[int] = []
    line, pos = first_line, 0
    for m in TOKEN_RE.finditer(text):
        line += text.count("\n", pos, m.start())
        pos = m.start()
        toks.append(m.group())
        lines.append(line)
    match: dict[int, int] = {}
    stack: list[int] = []
    for i, t in enumerate(toks):
        if t in "({[" and len(t) == 1:
            stack.append(i)
        elif t in ")}]" and len(t) == 1 and stack:
            j = stack.pop()
            match[i], match[j] = j, i
    return toks, lines, match


def params_of(header: str) -> list[str]:
    """Parameter names of a function header `... name(T a, U *b)`."""
    h = header.strip()
    close = h.rfind(")")
    depth = 0
    for k in range(close, -1, -1):
        depth += {")": 1, "(": -1}.get(h[k], 0)
        if depth == 0:
            break
    inner = h[k + 1:close].strip()
    if inner in ("", "void"):
        return []
    out = []
    for p in inner.split(","):
        ids = re.findall(r"[A-Za-z_]\w*", re.sub(r"\[.*?\]", "", p))
        out.append(ids[-1] if ids else "?")
    return out


class Source:
    """The scanned C: functions by name, object-like macros, typedef names."""

    def __init__(self, paths: list[str]):
        self.funcs: dict[str, list[FuncDef]] = {}
        self.macros: dict[str, list[str]] = {}
        self.file_macros: dict[str, dict[str, list[str]]] = {}
        self.types: set[str] = set(BASE_TYPES)
        self.fields: dict[str, list[str]] = {}       # struct type -> its field names, in order (headers)
        self.file_fields: dict[str, dict[str, list[str]]] = {}     # the same, per C file
        for h in glob.glob(os.path.join(INCLUDE, "**/*.h"), recursive=True):
            self._read_header(h)
        files: list[str] = []
        for p in paths:
            files += sorted(glob.glob(os.path.join(p, "**/*.c"), recursive=True)) if os.path.isdir(p) else [p]
        self.files = files
        for path in files:
            raw = open(path).read()
            if os.path.basename(path) == "abi_thunks.c" or lint.GENERATED_RE.search("\n".join(raw.split("\n")[:3])):
                continue
            self._read_c(path, raw)

    def _read_header(self, path: str) -> None:
        text = open(path).read()
        if os.path.basename(path) in ("bn6f_syms.h", "bn6f_equates.h"):
            for m in re.finditer(r"^#define\s+(\w+)\s+(0x[0-9A-Fa-f]+|\d+)u?\s*$", text, re.M):
                self.macros[m[1]] = [str(int(m[2], 0))]
            return
        code, _ = lint.strip(text)
        self._types_from(code)
        for m in re.finditer(r"^[ \t]*#define[ \t]+(\w+)[ \t]+(?:\\\n[ \t]*)?([^\n\\]+)$", code, re.M):
            self.macros.setdefault(m[1], TOKEN_RE.findall(m[2]))

    def _types_from(self, code: str, macros: dict[str, list[str]] | None = None,
                    fields: dict[str, list[str]] | None = None) -> None:
        for m in re.finditer(r"\benum\s*\w*\s*\{([^{}]*)\}", code):
            n = 0
            for item in m[1].split(","):
                parts = item.split("=", 1)
                name = parts[0].strip()
                if not re.match(r"^[A-Za-z_]\w*$", name):
                    continue
                if len(parts) == 2:
                    toks = TOKEN_RE.findall(parts[1])
                    if len(toks) == 1 and NUM_RE.match(toks[0]):
                        n = int(re.sub(r"[uUlL]+$", "", toks[0]), 0)
                    else:
                        (macros if macros is not None else self.macros).setdefault(name, toks)
                        n = None
                        continue
                if n is not None:
                    (macros if macros is not None else self.macros).setdefault(name, [str(n)])
                    n += 1
        for m in re.finditer(r"\b(?:typedef\s+)?struct\s*(\w*)\s*\{([^{}]*)\}\s*(\w*)\s*;", code):
            names = []
            for decl in m[2].split(";"):
                for part in decl.split(","):
                    ids = re.findall(r"[A-Za-z_]\w*", re.sub(r"\[.*?\]|:\s*\d+", "", part))
                    if ids:
                        names.append(ids[-1])
            for n in (m[1], m[3]):
                if n:
                    (fields if fields is not None else self.fields).setdefault(n, names)
        for m in re.finditer(r"\btypedef\b[^;{]*?(?:\{|\b(\w+)\s*;)", code):
            if m[1]:
                self.types.add(m[1])
        for m in re.finditer(r"\}\s*(\w+)\s*;", code):
            self.types.add(m[1])
        for m in re.finditer(r"\btypedef\b[^;]*?\(\s*\*\s*(\w+)\s*\)", code):
            self.types.add(m[1])

    def _read_c(self, path: str, raw: str) -> None:
        rel = os.path.relpath(path, ROOT)
        code, _ = lint.strip(raw)
        local: dict[str, list[str]] = {}
        self.file_fields[rel] = {}
        self._types_from(code, local, self.file_fields[rel])
        for m in re.finditer(r"^[ \t]*#define[ \t]+(\w+)[ \t]+(?:\\\n[ \t]*)?([^\n\\]+)$", code, re.M):
            local[m[1]] = TOKEN_RE.findall(m[2])
        self.file_macros[rel] = local
        braces = lint.blank_preprocessor(code)
        # the top-level functions (lint.scan_file's split, without its per-category hits)
        depth, top_end, open_at = 0, 0, 0
        for m in re.finditer(r"[{};]", braces):
            ch, k = m.group(), m.start()
            if ch == "{":
                if depth == 0:
                    open_at = k
                depth += 1
            elif ch == "}":
                depth -= 1
                if depth == 0:
                    header = braces[top_end:open_at]
                    hdr = lint.header_function(header)
                    if hdr:
                        name, ret, static = hdr
                        toks, lines, match = tokenize(braces[open_at:k + 1], raw.count("\n", 0, open_at) + 1)
                        fd = FuncDef(name, rel, static, bool(re.search(r"\bNext\b", ret)), params_of(header),
                                     toks, lines, match)
                        self.funcs.setdefault(name, []).append(fd)
                    top_end = k + 1
            elif depth == 0:
                top_end = k + 1

    def lookup(self, name: str, file: str) -> FuncDef | None:
        """NAME as seen from FILE: its own static first, then a non-static one."""
        defs = self.funcs.get(name)
        if not defs:
            return None
        for d in defs:
            if d.file == file:
                return d
        for d in defs:
            if not d.static:
                return d
        return None

    def fields_of(self, type_name: str, file: str) -> list[str] | None:
        ff = self.file_fields.get(file, {})
        return ff[type_name] if type_name in ff else self.fields.get(type_name)

    def macro(self, name: str, file: str) -> list[str] | None:
        fm = self.file_macros.get(file, {})
        return fm[name] if name in fm else self.macros.get(name)


# statement AST: tuples (kind, ...); expression ranges are (a, b) token index pairs, b exclusive
class Parser:
    def __init__(self, fd: FuncDef, types: set[str]):
        self.t = fd.toks
        self.m = fd.match
        self.types = types
        self.defaults: list[bool] = []

    def block(self, i: int) -> tuple:
        end = self.m[i]
        out = []
        i += 1
        while i < end:
            s, i = self.stmt(i)
            out.append(s)
        return ("block", out)

    def stmt_end(self, i: int) -> int:
        """Index of the `;` ending the simple statement at i."""
        t = self.t
        while i < len(t):
            if t[i] in ("(", "[", "{") and i in self.m:
                i = self.m[i] + 1
                continue
            if t[i] == ";":
                return i
            i += 1
        raise ParseError("no ;")

    def stmt(self, i: int) -> tuple[tuple, int]:
        t, m = self.t, self.m
        tok = t[i]
        nxt = t[i + 1] if i + 1 < len(t) else ""
        if tok == "{":
            return self.block(i), m[i] + 1
        if tok == ";":
            return ("empty",), i + 1
        if tok == "if" and nxt == "(":
            close = m[i + 1]
            then, j = self.stmt(close + 1)
            other = None
            if j < len(t) and t[j] == "else":
                other, j = self.stmt(j + 1)
            return ("if", (i + 2, close), then, other, i), j
        if tok == "while" and nxt == "(":
            close = m[i + 1]
            body, j = self.stmt(close + 1)
            return ("while", (i + 2, close), body, i), j
        if tok == "do":
            body, j = self.stmt(i + 1)
            if t[j] != "while" or t[j + 1] != "(":
                raise ParseError("do without while")
            close = m[j + 1]
            return ("do", body, (j + 2, close), i), close + 2
        if tok == "for" and nxt == "(":
            close = m[i + 1]
            semis = []
            k, depth = i + 2, 0
            while k < close:
                if t[k] in "([{" and len(t[k]) == 1:
                    depth += 1
                elif t[k] in ")]}" and len(t[k]) == 1:
                    depth -= 1
                elif t[k] == ";" and depth == 0:
                    semis.append(k)
                k += 1
            if len(semis) != 2:
                raise ParseError("for")
            init = self.simple(i + 2, semis[0]) if semis[0] > i + 2 else ("empty",)
            body, j = self.stmt(close + 1)
            return ("for", init, (semis[0] + 1, semis[1]), (semis[1] + 1, close), body, i), j
        if tok == "switch" and nxt == "(":
            close = m[i + 1]
            self.defaults.append(False)
            body, j = self.stmt(close + 1)
            has_default = self.defaults.pop()
            return ("switch", (i + 2, close), body, has_default, i), j
        if tok == "case":
            k, depth = i + 1, 0
            while not (t[k] == ":" and depth == 0):
                depth += {"?": 1}.get(t[k], 0) - (1 if t[k] == ":" else 0)
                k += 1
            return ("case", i), k + 1
        if tok == "default" and nxt == ":":
            if self.defaults:
                self.defaults[-1] = True
            return ("case", i), i + 2
        if tok == "return":
            end = self.stmt_end(i)
            return ("return", (i + 1, end), i), end + 1
        if tok in ("break", "continue"):
            return (tok, i), i + 2
        if tok == "goto":
            return ("goto", t[i + 1], i), i + 3
        if re.match(r"^[A-Za-z_]\w*$", tok) and nxt == ":" and tok not in ("default", "case"):
            return ("label", tok, i), i + 2
        if tok in ("RETURN_TO_CALLER", "RETURN_TO", "RETURN_POP_FRAME") and nxt == "(":
            end = self.stmt_end(i)
            if tok == "RETURN_POP_FRAME":
                return ("pop_exit", (i + 2, m[i + 1]), i), end + 1
            return ("exit", (i + 2, m[i + 1]) if tok == "RETURN_TO" else (0, 0), i), end + 1
        end = self.stmt_end(i)
        return self.simple(i, end), end + 1

    def is_decl(self, a: int, b: int) -> bool:
        t = self.t
        if a >= b:
            return False
        if t[a] in self.types:
            return True
        ident = re.compile(r"^[A-Za-z_]\w*$")
        if a + 1 < b and ident.match(t[a]) and ident.match(t[a + 1]):
            return True
        if a + 3 < b + 1 and ident.match(t[a]) and t[a + 1] == "*" and a + 2 < b and ident.match(t[a + 2]) \
                and (a + 3 >= b or t[a + 3] in ("=", ";", ",", "[")):
            return True
        return False

    def simple(self, a: int, b: int) -> tuple:
        if self.is_decl(a, b):
            return ("decl", (a, b), a)
        return ("expr", (a, b), a)


# ── the readable side: interpretation ───────────────────────────────────

@dataclass
class Exit:
    state: dict
    value: Value


class Frame:
    """One run of one function body (the root entry, or a helper inlined into it)."""

    def __init__(self, an: "Analyzer", fd: FuncDef, depth: int, via: str, chain: tuple[str, ...]):
        self.an = an
        self.fd = fd
        self.depth = depth
        self.via = via
        self.chain = chain
        self.t = fd.toks
        self.m = fd.match
        self.exits: list[Exit] = []
        self.labels: dict[str, State] = {}
        self.brk: list[list[State]] = []
        self.cont: list[list[State]] = []
        self.switch_in: list[State] = []
        self.st: State = {}
        self.last: Value = TOP                  # the value of the last expression eval_range read

    def used(self, v: Value, i: int) -> None:
        """A computation, a memory access or a condition around token i consumes V. When V is still the
        entry value of a register, the C relies on the register its caller left there (Stale)."""
        if v[0] == "E" and self.an.stale is not None and v[1] in REGS:
            self.an.stale.use(self, v, i)

    def lk(self, name: str) -> str:
        """The state key of this frame's local NAME (frames of inlined helpers have their own)."""
        return f"${self.depth}:{name}"

    # origins
    def origin(self, i: int, what: str) -> frozenset:
        return frozenset({(self.fd.file, self.fd.lines[min(i, len(self.fd.lines) - 1)], what + self.via)})

    def write(self, loc: str | None, v: Value, i: int, what: str | None = None) -> None:
        if loc is None:
            return
        if loc.startswith("$") and "." in loc:     # a field (or constant index) of a local record
            base, f = loc.split(".", 1)
            old = self.st.get(base, TOP)
            fields = dict(old[1]) if old[0] == "R" else {}
            fields[f] = v
            self.st[base] = record(fields)
            return
        if loc in LOCS:
            if is_entry(loc, v):
                v = (v[0], v[1], NONE)
            else:
                v = (v[0], v[1], self.origin(i, what or self.text(i)))
        self.st[loc] = v

    def text(self, i: int) -> str:
        """The source statement around token i, shortened."""
        line = self.fd.lines[i]
        k = i
        while k > 0 and self.fd.lines[k - 1] == line:
            k -= 1
        out = []
        while k < len(self.t) and self.fd.lines[k] == line and len(out) < 14:
            out.append(self.t[k])
            k += 1
        s = " ".join(out)
        s = re.sub(r" ([,;)\]]) ?", r"\1 ", s).replace("( ", "(").replace(" (", "(").strip()
        return s[:80]

    # ── statements ──
    def run(self, init: State) -> list[Exit]:
        ast = self.fd.ast
        for _ in range(12):                     # gotos: until the labels' states settle
            before = {k: v for k, v in self.labels.items()}
            self.st = dict(init)
            out = self.exec(ast, dict(init))
            if out is not None:                 # falling off the end
                self.exits.append(Exit(out, TOP))
            if before == self.labels:
                break
        return self.exits

    def exec(self, node, st: State | None) -> State | None:
        kind = node[0]
        if kind == "label":
            st = join(st, self.labels.get(node[1]))
            return st
        if kind == "case":
            return join(st, self.switch_in[-1]) if self.switch_in else st
        if st is None:
            if kind == "block":                 # labels and cases inside may make it reachable
                for s in node[1]:
                    st = self.exec(s, st)
                return st
            if kind in ("if", "while", "for", "do", "switch"):
                if not self._has_label(node):
                    return None
            else:
                return None
        if kind == "block":
            for s in node[1]:
                st = self.exec(s, st)
            return st
        if kind == "empty":
            return st
        if kind in ("expr", "decl"):
            return self.eval_stmt(node, st)
        if kind == "if":
            _, cond, then, other, _i = node
            if st is not None:
                st = self.eval_range(cond, st)
                self.used(self.last, cond[0])
            const = self.const_cond(cond)
            a = self.exec(then, dict(st) if st is not None and const is not False else None)
            b = self.exec(other, dict(st) if st is not None and const is not True else None) if other else \
                (st if const is not True else None)
            return join(a, b)
        if kind == "while":
            return self.loop(st, cond=node[1], body=node[2])
        if kind == "for":
            _, init, cond, step, body, _i = node
            if st is not None:
                st = self.exec(init, st)
            return self.loop(st, cond=cond if cond[0] < cond[1] else None, body=body, step=step)
        if kind == "do":
            return self.loop(st, cond=node[2], body=node[1], do=True)
        if kind == "switch":
            _, cond, body, has_default, _i = node
            if st is not None:
                st = self.eval_range(cond, st)
                self.used(self.last, cond[0])
            self.switch_in.append(st)
            self.brk.append([])
            out = self.exec(body, None)
            breaks = self.brk.pop()
            self.switch_in.pop()
            out = join_all([out, *breaks])
            return out if has_default else join(out, st)
        if kind == "break":
            if self.brk:
                self.brk[-1].append(st)
            return None
        if kind == "continue":
            if self.cont:
                self.cont[-1].append(st)
            return None
        if kind == "goto":
            self.labels[node[1]] = join(self.labels.get(node[1]), st)
            return None
        if kind == "return":
            self.do_return(node[1], st)
            return None
        if kind == "exit":
            a, b = node[1]
            if a < b:
                st = self.eval_range((a, b), st)
            if st is not None:
                self.exits.append(Exit(st, TOP))
            return None
        if kind == "pop_exit":
            self.exits.append(Exit(self.pop_frame(node[1], st, node[2]), TOP))
            return None
        raise ParseError(kind)

    def pop_frame(self, mask: tuple[int, int], st: State, i: int) -> State:
        """RETURN_POP_FRAME(MASK) (game.h): `pop {MASK,pc}` of the frame a caller pushed. Each register of the mask
        comes back from its stack slot and sp moves past them and the return address."""
        text = " ".join(self.t[mask[0]:mask[1]])
        if not re.fullmatch(r"(?:0[xX][0-9a-fA-F]+[uU]?|\d+[uU]?|<<|[|()\s])+", text):
            raise ParseError("RETURN_POP_FRAME: the mask is not a constant")
        regs = eval(re.sub(r"(?<=[0-9a-fA-F])[uU]\b", "", text), {"__builtins__": {}})   # digits, << | ( ) only
        self.st = dict(st)
        sp, off = self.st["sp"], 0
        for n in range(13):
            if regs >> n & 1:
                v = self.st.get(f"@{sp[1] + off}", TOP) if sp[0] == "S" else TOP
                self.write(f"r{n}", v, i, f"pops r{n} from the caller's frame")
                off += 4
        self.write("sp", ("S", sp[1] + off + 4, NONE) if sp[0] == "S" else TOP, i, "pops the caller's frame")
        return self.st

    def _has_label(self, node) -> bool:
        if isinstance(node, tuple):
            if node and node[0] in ("label", "case"):
                return node[0] == "label"
            return any(self._has_label(x) for x in node if isinstance(x, (tuple, list)))
        if isinstance(node, list):
            return any(self._has_label(x) for x in node)
        return False

    def const_cond(self, cond: tuple[int, int] | None) -> bool | None:
        if cond is None:
            return True
        a, b = cond
        toks = self.t[a:b]
        if len(toks) == 1 and NUM_RE.match(toks[0]):
            return int(re.sub(r"[uUlL]+$", "", toks[0]), 0) != 0
        if toks in (["true"], ["TRUE"]):
            return True
        if toks in (["false"], ["FALSE"]):
            return False
        return None

    def loop(self, st: State | None, cond, body, step=None, do: bool = False) -> State | None:
        const = self.const_cond(cond) if cond is not None else True
        entry = st
        head = st
        exits: list[State] = []
        breaks: list[State] = []
        for _ in range(40):
            exits, breaks = [], []
            s = head
            if not do and s is not None and cond is not None:
                s = self.eval_range(cond, s)
                self.used(self.last, cond[0])
            if not do and const is not True and s is not None:
                exits.append(s)
            if not do and const is False:
                break
            self.brk.append([])
            self.cont.append([])
            out = self.exec(body, dict(s) if s is not None else None)
            breaks = self.brk.pop()
            conts = self.cont.pop()
            back = join_all([out, *conts])
            if do:
                if back is not None and cond is not None:
                    back = self.eval_range(cond, back)
                    self.used(self.last, cond[0])
                if const is not True and back is not None:
                    exits.append(back)
                if const is False:
                    break
            elif step is not None and back is not None and step[0] < step[1]:
                back = self.eval_range(step, back)
            new_head = join(entry, back)
            if new_head == head:
                break
            head = new_head
        return join_all([*exits, *breaks])

    def do_return(self, rng: tuple[int, int], st: State) -> None:
        a, b = rng
        self.st = st
        value = TOP
        if a < b:
            try:
                value, _ = self.expr(a, b)
            except Unreachable:
                return
            except (ParseError, IndexError, KeyError):
                self.fallback(a, b)
        self.exits.append(Exit(self.st, value))

    def eval_stmt(self, node, st: State) -> State | None:
        a, b = node[1]
        self.st = st
        try:
            if node[0] == "decl":
                self.decl(a, b)
            else:
                self.expr(a, b)
        except Unreachable:
            return None
        except (ParseError, IndexError, KeyError) as e:
            self.an.fallbacks.append((self.fd.file, self.fd.lines[a], repr(e)))
            self.st = st
            self.fallback(a, b)
        return self.st

    def eval_range(self, rng, st: State) -> State | None:
        a, b = rng
        self.st = st
        self.last = TOP
        try:
            self.last, _ = self.expr(a, b)
        except Unreachable:
            return None
        except (ParseError, IndexError, KeyError) as e:
            self.an.fallbacks.append((self.fd.file, self.fd.lines[a], repr(e)))
            self.st = st
            self.fallback(a, b)
        return self.st

    def decl(self, a: int, b: int) -> None:
        t = self.t
        # split declarators at depth-0 commas
        parts, depth, start = [], 0, a
        for k in range(a, b):
            if t[k] in ("(", "[", "{"):
                depth += 1
            elif t[k] in (")", "]", "}"):
                depth -= 1
            elif t[k] == "," and depth == 0:
                parts.append((start, k))
                start = k + 1
        parts.append((start, b))
        for n, (p, q) in enumerate(parts):
            eq = next((k for k in range(p, q) if t[k] == "=" and self._depth0(p, k)), None)
            dend = eq if eq is not None else q
            name = None
            for k in range(p, dend):
                if t[k] == "(" and k + 2 < dend and t[k + 1] == "*" and re.match(r"^\w+$", t[k + 2]):
                    name = t[k + 2]
                    break
            if name is None:
                depth = 0
                for k in range(p, dend):
                    if t[k] in ("[", "("):
                        depth += 1
                    elif t[k] in ("]", ")"):
                        depth -= 1
                    elif depth == 0 and re.match(r"^[A-Za-z_]\w*$", t[k]):
                        name = t[k]             # the last name: `u32 s8 = R8` declares s8
            is_array = any(t[k] == "[" for k in range(p, dend))
            if eq is None:
                if name:
                    self.st[self.lk(name)] = record({}) if is_array else TOP
                continue
            if t[eq + 1] == "{":
                types = [x for x in t[p:dend] if self.an.src.fields_of(x, self.fd.file) is not None]
                v = self.initializer(eq + 1, types[-1] if types else "")
                if is_array:                         # elements by index
                    v = record({f"[{f[1:]}]" if f.startswith("#") else f: x for f, x in v[1]})
            else:
                v, _ = self.expr(eq + 1, q, 2)
                if is_array:
                    v = record({})
            if name:
                self.st[self.lk(name)] = v

    def _depth0(self, a: int, k: int) -> bool:
        depth = 0
        for j in range(a, k):
            if self.t[j] in ("(", "[", "{"):
                depth += 1
            elif self.t[j] in (")", "]", "}"):
                depth -= 1
        return depth == 0

    # ── expressions ──
    def expr(self, a: int, b: int, minprec: int = 0) -> tuple[Value, str | None]:
        v, loc, i = self.parse(a, b, minprec)
        if i != b:
            raise ParseError(f"trailing tokens at {self.fd.lines[i]}: {self.t[i]!r}")
        return v, loc

    def parse(self, i: int, end: int, minprec: int) -> tuple[Value, str | None, int]:
        t = self.t
        v, loc, i = self.unary(i, end)
        while i < end:
            op = t[i]
            if op == ",":
                if minprec > 1:
                    break
                v, loc, i = self.parse(i + 1, end, 2)
                continue
            if op in ASSIGN_OPS:
                if minprec > 2:
                    break
                rhs, _, i = self.parse(i + 1, end, 2)
                if op != "=":
                    self.used(v, i - 1)
                    self.used(rhs, i - 1)
                new = rhs if op == "=" else arith(op[:-1], v, rhs)
                self.write(loc, new, i - 1)
                v, loc = new, None
                continue
            if op == "?":
                if minprec > 3:
                    break
                self.used(v, i)
                before = dict(self.st)
                av, _, j = self.parse(i + 1, end, 0)
                if j >= end or t[j] != ":":
                    raise ParseError("?:")
                sa = self.st
                self.st = before
                bv, _, i = self.parse(j + 1, end, 3)
                self.st = join(sa, self.st)
                v, loc = join_value(av, bv) if av != bv else av, None
                continue
            prec = BINARY.get(op)
            if prec is None or prec < minprec:
                break
            if op in ("&&", "||"):
                self.used(v, i)
                before = dict(self.st)
                v, _, i = self.parse(i + 1, end, prec + 1)
                self.used(v, i - 1)
                self.st = join(before, self.st)
                v, loc = TOP, None
                continue
            k = i
            rhs, _, i = self.parse(i + 1, end, prec + 1)
            self.used(v, k)
            self.used(rhs, k)
            v, loc = arith(op, v, rhs), None
        return v, loc, i

    def is_cast(self, i: int) -> bool:
        """Token i is `(` of a cast or compound literal."""
        close = self.m.get(i)
        if close is None or close == i + 1:
            return False
        inner = self.t[i + 1:close]
        if not all(re.match(r"^[A-Za-z_]\w*$", x) or x == "*" for x in inner):
            return False
        return inner[0] in self.an.src.types

    def unary(self, i: int, end: int) -> tuple[Value, str | None, int]:
        t = self.t
        if i >= end:
            raise ParseError("empty expression")
        tok = t[i]
        if tok == "(":
            close = self.m[i]
            if self.is_cast(i):
                types = t[i + 1:close]
                if close + 1 < end and t[close + 1] == "{":        # compound literal
                    v = self.initializer(close + 1, types[-1] if types else "")
                    return self.postfix(v, None, self.m[close + 1] + 1, end)
                v, _, j = self.unary(close + 1, end)
                wide = "*" in types or any(x in WIDE_CASTS for x in types)
                if not wide and types != ["void"]:
                    self.used(v, i)
                return (v if wide else (v if v[0] == "K" and v[1] < 0x100 else TOP)), None, j
            v, loc = self.expr(i + 1, close)
            return self.postfix(v, loc, close + 1, end)
        if tok in ("-", "+", "~", "!"):
            v, _, j = self.unary(i + 1, end)
            self.used(v, i)
            if v[0] == "K":
                x = v[1]
                r = {"-": -x, "+": x, "~": ~x, "!": int(not x)}[tok] & 0xFFFFFFFF
                return ("K", r, NONE), None, j
            return TOP, None, j
        if tok == "*":
            v, _, j = self.unary(i + 1, end)
            if v[0] == "P":                       # through a pointer to a register or local
                target = self.pointee(v[1], 0)
                return self.read(target), target, j
            self.used(v, i)
            return TOP, None, j
        if tok == "&":
            _, loc, j = self.unary(i + 1, end)
            if loc is not None:                   # a pointer to it: followed into inlined helpers
                return ("P", loc, NONE), None, j
            return TOP, None, j
        if tok in ("++", "--"):
            v, loc, j = self.unary(i + 1, end)
            self.used(v, i)
            new = arith("+" if tok == "++" else "-", v, ("K", 1, NONE))
            self.write(loc, new, i)
            return new, None, j
        if tok == "sizeof":
            if i + 1 < end and t[i + 1] == "(":
                return TOP, None, self.m[i + 1] + 1
            _, _, j = self.unary(i + 1, end)
            return TOP, None, j
        if tok in ('"', "'"):                      # a string or character literal (blanked)
            j = i + 1
            while j < end and t[j] != tok:
                j += 1
            return self.postfix(TOP, None, j + 1, end)
        if NUM_RE.match(tok):
            return self.postfix(("K", int(re.sub(r"[uUlL]+$", "", tok), 0) & 0xFFFFFFFF, NONE), None, i + 1, end)
        if not re.match(r"^[A-Za-z_]\w*$", tok):
            raise ParseError(f"unexpected {tok!r}")
        nxt = t[i + 1] if i + 1 < end else ""
        if nxt == "(":
            return self.call(tok, i, end)
        if REG_TOKEN.match(tok):
            loc = tok.lower()
            return self.postfix(self.st[loc], loc, i + 1, end)
        if tok in ("SP", "LR"):
            loc = tok.lower()
            return self.postfix(self.st[loc], loc, i + 1, end)
        if tok == "cpu" and nxt == ".":
            field = t[i + 2]
            if field in FLAGS:
                return self.postfix(self.st[field], field, i + 3, end)
            if field == "r" and t[i + 3] == "[":
                close = self.m[i + 3]
                k, _ = self.expr(i + 4, close)
                if k[0] == "K" and 0 <= k[1] <= 14:
                    loc = {13: "sp", 14: "lr"}.get(k[1], f"r{k[1]}")
                    return self.postfix(self.st[loc], loc, close + 1, end)
                for r in REGS + ["sp", "lr"]:
                    if t[close + 1:close + 2] and t[close + 1] in ASSIGN_OPS | {"++", "--"}:
                        self.write(r, TOP, i)
                return self.postfix(TOP, None, close + 1, end)
            return self.postfix(TOP, None, i + 3, end)
        macro = self.an.src.macro(tok, self.fd.file)
        if macro is not None and self.lk(tok) not in self.st:
            return self.postfix(self.an.const(tok, macro), None, i + 1, end)
        if tok in ("true", "TRUE"):
            return ("K", 1, NONE), None, i + 1
        if tok in ("false", "FALSE", "NULL"):
            return ("K", 0, NONE), None, i + 1
        loc = self.lk(tok)
        return self.postfix(self.st.get(loc, TOP), loc, i + 1, end)

    def read(self, loc: str) -> Value:
        if loc.startswith("$") and "." in loc:
            base, f = loc.split(".", 1)
            return field_of(self.st.get(base, TOP), f)
        return self.st.get(loc, TOP)

    def pointee(self, target: str, k: int) -> str:
        """What `p[k]` names when p points at TARGET: an element of a local array or struct, or
        TARGET itself (k == 0)."""
        if self.read(target)[0] == "R" or k:
            return f"{target}.[{k}]"
        return target

    def initializer(self, open_: int, type_name: str) -> Value:
        """`{ a, b }` or `{ .f = a }` of struct TYPE_NAME: a record of the values."""
        close = self.m[open_]
        names = self.an.src.fields_of(type_name, self.fd.file) or []
        fields: dict[str, Value] = {}
        for n, (a, b) in enumerate(self.split_args(open_, close)):
            if a >= b:
                continue
            if self.t[a] == "." and b > a + 2 and self.t[a + 2] == "=":
                f, a = self.t[a + 1], a + 3
            else:
                f = names[n] if n < len(names) else f"#{n}"
            if self.t[a] == "{":
                self.fallback(a + 1, self.m[a], assign=False)
                fields[f] = TOP
            else:
                fields[f], _ = self.expr(a, b, 2)
        return record(fields)

    def postfix(self, v: Value, loc: str | None, i: int, end: int) -> tuple[Value, str | None, int]:
        t = self.t
        while i < end:
            tok = t[i]
            if tok == "[":
                close = self.m[i]
                k, _ = self.expr(i + 1, close)
                self.used(v, i)
                self.used(k, i)
                if v[0] == "P" and k[0] == "K":
                    loc = self.pointee(v[1], k[1])
                    v = self.read(loc)
                elif loc is not None and loc.startswith("$") and k[0] == "K" and v[0] in ("R", "T"):
                    # an array of its own; any other value is a pointer (`p[2] = 0` leaves P as it was)
                    f = f"[{k[1]}]"
                    v, loc = field_of(v, f), f"{loc}.{f}"
                else:
                    v, loc = TOP, None
                i = close + 1
            elif tok == ".":
                f = t[i + 1]
                if loc is not None and loc.startswith("$"):
                    v, loc = field_of(v, f), f"{loc}.{f}"
                else:
                    v, loc = field_of(v, f), None
                i += 2
            elif tok == "->":
                if v[0] == "P" and v[1].startswith("$"):
                    loc = f"{v[1]}.{t[i + 1]}"
                    v = self.read(loc)
                else:
                    self.used(v, i)
                    v, loc = TOP, None
                i += 2
            elif tok in ("++", "--"):
                self.used(v, i)
                self.write(loc, arith("+" if tok == "++" else "-", v, ("K", 1, NONE)), i)
                loc, i = None, i + 1
            elif tok == "(":                       # a call through a C function pointer
                close = self.m[i]
                self.args(i, close)
                v, loc, i = TOP, None, close + 1
            else:
                break
        return v, loc, i

    def args(self, open_: int, close: int) -> list[tuple[Value, str | None]]:
        t = self.t
        out = []
        if close == open_ + 1:
            return out
        k, depth, start = open_ + 1, 0, open_ + 1
        while k <= close:
            if k == close or (t[k] == "," and depth == 0):
                v, loc, j = self.parse(start, k, 2)
                if j != k:
                    raise ParseError("argument")
                out.append((v, loc))
                start = k + 1
            elif t[k] in ("(", "[", "{"):
                depth += 1
            elif t[k] in (")", "]", "}"):
                depth -= 1
            k += 1
        return out

    def call(self, name: str, i: int, end: int) -> tuple[Value, str | None, int]:
        t = self.t
        open_ = i + 1
        close = self.m[open_]
        an = self.an
        if name == "GUEST_CALL":
            target = t[open_ + 1] if close == open_ + 2 else None
            self.calls(target, i)
            fd = an.inlined_entry(target, guest=True)
            if fd is not None:                       # it pops our frame: follow its C
                lr = self.st["lr"]
                self.inline(fd, [], i)
                self.st["lr"] = lr
            elif not self.apply_model(target, i, f"GUEST_CALL({target})"):
                self.apply(an.call_effect(target, self.chain[0], guest=True, consts=self.consts()), i,
                           f"GUEST_CALL({target})")
            return self.postfix(TOP, None, close + 1, end)
        if name in ("GUEST_CALL_ADDR", "dispatch", "run", "jump_to"):
            target = None
            if name == "run" and close == open_ + 2:
                target = t[open_ + 1]
            else:
                (v, _), = self.args(open_, close)
                self.used(v, i)
                if v[0] == "K":
                    target = an.name_at(v[1])
            self.calls(target, i)
            what = f"{name}({' '.join(t[open_ + 1:close])[:40]})"
            fd = an.inlined_entry(target, guest=name == "GUEST_CALL_ADDR") if target else None
            if fd is not None:                       # it pops our frame: follow its C, as for GUEST_CALL
                lr = self.st["lr"]
                self.inline(fd, [], i)
                self.st["lr"] = lr
            elif target is None or target in an.entries or not self.apply_model(target, i, what):
                eff = an.call_effect(target, self.chain[0], guest=(name == "GUEST_CALL_ADDR"),
                                     indirect=target is None, consts=self.consts())
                self.apply(eff, i, what)
            if name != "GUEST_CALL_ADDR":
                self.st["lr"] = ("T", None, self.origin(i, f"{name} may change lr"))
            return self.postfix(TOP, None, close + 1, end)
        if name == "G" and len(self.split_args(open_, close)) == 2:
            # G(T, addr) is a cast of a 32-bit guest address to T * (cport/include/bn6f_structs.h): the value is addr's
            v, _ = self.expr(*self.split_args(open_, close)[1])
            return self.postfix(v, None, close + 1, end)
        if name in ("GUEST_PTR", "offsetof", "sizeof"):
            parts = self.split_args(open_, close)
            if name == "GUEST_PTR" and len(parts) == 2:
                self.expr(*parts[1])
            return self.postfix(TOP, None, close + 1, end)
        if name == "swi_call":
            self.args(open_, close)
            self.apply(frozenset({"r0", "r1", "r2", "r3"}), i, "swi_call")
            return self.postfix(TOP, None, close + 1, end)
        if name in FLAG_SETTERS:
            self.args(open_, close)
            self.apply(frozenset(FLAG_SETTERS[name]), i, name)
            return self.postfix(TOP, None, close + 1, end)
        if name in ("cpu_set_cpsr", "cpu_switch_mode"):
            self.args(open_, close)
            self.apply(frozenset(FLAGS), i, name)
            return self.postfix(TOP, None, close + 1, end)
        if name in ("LD32", "LD16", "LD8", "LDS16", "LDS8"):
            (a, _), = self.args(open_, close)
            self.used(a, i)
            v = TOP
            if a[0] == "S" and name == "LD32":
                v = self.st.get(f"@{a[1]}", TOP)
            return self.postfix(v, None, close + 1, end)
        if name in ("ST32", "ST16", "ST8"):
            (a, _), (v, _) = self.args(open_, close)
            self.used(a, i)
            if a[0] == "S":
                self.st[f"@{a[1]}"] = v if name == "ST32" else TOP
            else:
                self.used(v, i)
            return self.postfix(TOP, None, close + 1, end)
        if name in NO_EFFECT_CALLS:
            self.args(open_, close)
            return self.postfix(TOP, None, close + 1, end)
        if self.lk(name) in self.st:                # a local function pointer
            self.args(open_, close)
            return self.postfix(TOP, None, close + 1, end)
        argv = self.args(open_, close)
        self.arrays_to_pointers(open_, close, argv)
        if an.orig.of(name) is not None:
            self.calls(name, i)
        if name in an.entries:
            # a readable entry called directly (`return G();`): its C runs on our registers and
            # stack, so it is followed like a helper
            fd = an.inlined_entry(name, guest=False)
            if fd is None:
                self.escape(argv, i, name)
                self.apply(an.call_effect(name, self.chain[0], guest=False), i, f"{name}()")
                return self.postfix(TOP, None, close + 1, end)
        else:
            fd = an.src.lookup(name, self.fd.file)
        if fd is not None:
            return self.postfix(self.inline(fd, argv, i), None, close + 1, end)
        self.escape(argv, i, name)
        if an.orig.of(name) is not None:            # a lifted function called directly
            self.apply(an.call_effect(name, self.chain[0], guest=False), i, f"{name}()")
            return self.postfix(TOP, None, close + 1, end)
        return self.postfix(TOP, None, close + 1, end)

    def calls(self, name: str | None, i: int) -> None:
        """A guest call of NAME here: the registers it reads must hold what the original put there."""
        if self.an.stale is not None and name is not None:
            self.an.stale.call(self, name, i)

    def arrays_to_pointers(self, open_: int, close: int, argv: list) -> None:
        """An argument naming a local array is passed as a pointer to it (arrays are records
        whose fields are [k], or the empty record of an array declared without a value)."""
        for n, (a, b) in enumerate(self.split_args(open_, close)):
            if n >= len(argv) or b != a + 1:
                continue
            v, loc = argv[n]
            if loc is not None and loc.startswith("$") and v[0] == "R" and \
                    (not v[1] or any(f.startswith("[") for f, _ in v[1])):
                argv[n] = (("P", loc, NONE), loc)

    def escape(self, argv: list, i: int, name: str) -> None:
        """Pointers handed to a function this does not follow: what they point at may change."""
        for v, _ in argv:
            self.used(v, i)
            if v[0] == "P":
                self.write(v[1], TOP, i, f"&{v[1].upper() if v[1] in REGS else v[1]} handed to {name}()")

    def split_args(self, open_: int, close: int) -> list[tuple[int, int]]:
        t = self.t
        out, depth, start = [], 0, open_ + 1
        for k in range(open_ + 1, close + 1):
            if k == close or (t[k] == "," and depth == 0):
                out.append((start, k))
                start = k + 1
            elif t[k] in ("(", "[", "{"):
                depth += 1
            elif t[k] in (")", "]", "}"):
                depth -= 1
        return out

    def consts(self) -> dict[int, int]:
        """The registers r0-r12 that hold a known constant here."""
        out = {}
        for n in range(13):
            v = self.st.get(f"r{n}")
            if v is not None and v[0] == "K":
                out[n] = v[1]
        return out

    def apply_model(self, name: str | None, i: int, what: str) -> bool:
        """A lifted callee that pops our frame (its original's stack model): sp moves by its
        delta, and registers it pops from our frame come back from our stack slots."""
        an = self.an
        m = an.orig.model(name)
        sp = self.st["sp"]
        if m is None or sp[0] != "S" or (m.sp_delta == 0 and not any(v and v[0] == "IN" for v in m.regs)):
            return False
        o = an.orig.of(name)
        old = dict(self.st)
        for n in range(13):
            v = m.regs[n]
            loc = f"r{n}"
            if v is None:
                self.st[loc] = ("T", None, self.origin(i, f"{what} may change {loc}"))
            elif v[0] == "IN":
                self.write(loc, old.get(f"@{sp[1] + v[1]}", TOP), i, f"{what} pops {loc} from our frame")
            elif v[1] != n:
                self.write(loc, old.get(f"r{v[1]}", TOP), i, f"{what} moves r{v[1]} to {loc}")
        for f in FLAGS:
            if o is not None and f in o.free:
                self.st[f] = ("T", None, self.origin(i, f"{what} may change {f}"))
        self.write("sp", ("S", sp[1] + m.sp_delta, NONE), i, f"{what} returns with sp moved by {m.sp_delta}")
        return True

    def apply(self, locs: frozenset, i: int, what: str) -> None:
        for loc in sorted(locs):
            self.st[loc] = ("T", None, self.origin(i, f"{what} may change {loc}"))
        if "sp" in locs:
            for k in [k for k in self.st if k.startswith("@")]:
                self.st[k] = TOP
        if self.an.stale is not None and (m := re.match(r"(?:GUEST_CALL|run)\((\w+)\)", what)):
            for loc in REGS[4:]:              # untouched by this call: remember which (Stale.use)
                if self.st[loc][0] == "E":
                    self.st[loc] = (*self.st[loc][:2], frozenset({("after", int(loc[1:]), m[1])}))

    def inline(self, fd: FuncDef, argv: list[tuple[Value, str | None]], i: int) -> Value:
        an = self.an
        via = f" (in {fd.name}, called at {self.fd.file}:{self.fd.lines[i]}{self.via})"
        if self.depth >= MAX_DEPTH or fd.name in self.chain or an.parse(fd) is None:
            locs = an.write_set(fd)
            for loc in sorted(locs):
                self.st[loc] = ("T", None, self.origin(i, f"{fd.name}() may change {loc}"))
            if "sp" in locs:
                for k in [k for k in self.st if k.startswith("@")]:
                    self.st[k] = TOP
            return TOP
        sub = Frame(an, fd, self.depth + 1, via, self.chain + (fd.name,))
        init = dict(self.st)                        # our locals stay: pointers may reach them
        for n, p in enumerate(fd.params):
            init[sub.lk(p)] = argv[n][0] if n < len(argv) else TOP
        exits = sub.run(init)
        if not exits:
            raise Unreachable()
        out = join_all(e.state for e in exits)
        assert out is not None
        mine = f"${sub.depth}:"
        self.st = {k: v for k, v in out.items() if not k.startswith(mine)}
        value = exits[0].value
        for e in exits[1:]:
            value = join_value(value, e.value) if value != e.value else value
        return value

    def fallback(self, a: int, b: int, assign: bool = True) -> None:
        """A statement the expression reader does not follow: every register it may write
        becomes unknown, every call applies its effect, the stack slots are forgotten."""
        t = self.t
        an = self.an
        for k in range(a, b):
            tok = t[k]
            nxt = t[k + 1] if k + 1 < b else ""
            loc = None
            if REG_TOKEN.match(tok):
                loc = tok.lower()
            elif tok in ("SP", "LR"):
                loc = tok.lower()
            elif tok == "cpu" and nxt == "." and k + 2 < b and t[k + 2] in FLAGS:
                loc = t[k + 2]
                nxt = t[k + 3] if k + 3 < b else ""
            if loc is not None and (nxt in ASSIGN_OPS or nxt in ("++", "--")
                                    or (k > a and t[k - 1] in ("++", "--", "&"))):
                self.st[loc] = ("T", None, self.origin(k, self.text(k)))
            if nxt == "(" and re.match(r"^[A-Za-z_]\w*$", tok):
                if tok == "GUEST_CALL":
                    self.apply(an.call_effect(t[k + 2], self.chain[0], guest=True), k, f"GUEST_CALL({t[k + 2]})")
                elif tok in ("GUEST_CALL_ADDR", "dispatch", "run", "jump_to"):
                    self.apply(an.call_effect(None, self.chain[0], guest=True, indirect=True), k, tok)
                elif tok == "swi_call":
                    self.apply(frozenset({"r0", "r1", "r2", "r3"}), k, tok)
                elif tok in FLAG_SETTERS:
                    self.apply(frozenset(FLAG_SETTERS[tok]), k, tok)
                elif an.orig.of(tok) is not None:
                    self.apply(an.call_effect(tok, self.chain[0], guest=False), k, f"{tok}()")
                else:
                    fd = an.src.lookup(tok, self.fd.file)
                    if fd is not None:
                        locs = an.write_set(fd)
                        for loc2 in sorted(locs):
                            self.st[loc2] = ("T", None, self.origin(k, f"{tok}() may change {loc2}"))
        for key in [key for key in self.st if key.startswith("@")]:
            self.st[key] = TOP
        if assign:
            for k in range(a, b - 1):
                if re.match(r"^[A-Za-z_]\w*$", t[k]) and t[k + 1] in ASSIGN_OPS:
                    self.st[self.lk(t[k])] = TOP
                if t[k] == "&" and re.match(r"^[A-Za-z_]\w*$", t[k + 1]):
                    self.st[self.lk(t[k + 1])] = TOP


# ── the analysis ────────────────────────────────────────────────────────

@dataclass
class Violation:
    file: str
    line: int
    function: str
    reg: str
    kind: str              # preserved | unwritten | sp
    why: str
    origins: list[tuple[str, int, str]]
    defined_in: str = ""   # the file of the function itself (the origin may be in a helper elsewhere)


class Analyzer:
    def __init__(self, src: Source, orig: Originals):
        self.src = src
        self.orig = orig
        self.fallbacks: list[tuple[str, int, str]] = []
        self.regs = frozenset(REGS)
        self.stale: "stale_regs.Stale | None" = None        # also look for reads of registers the C never set
        self._changed: dict[str, dict[str, frozenset] | None] = {}
        self._write_sets: dict[int, frozenset] = {}
        self._consts: dict[tuple, Value] = {}
        # readable entries: Next functions of the scanned C that replace an original entry
        self.entries: dict[str, Orig] = {}
        for name, defs in src.funcs.items():
            for d in defs:
                o = orig.of(name)
                if d.is_next and d.params == [] and not d.static and o is not None:
                    self.entries[name] = o
        self.readable_at: dict[int, str] = {}
        for name in self.entries:
            if name in orig.addr_of:
                self.readable_at.setdefault(orig.addr_of[name], name)

    def name_at(self, addr: int) -> str | None:
        """The function at a constant code address: a readable entry, or the original's entry
        (or unit, for a jump into the middle of one)."""
        if (addr & ~1) in self.readable_at:
            return self.readable_at[addr & ~1]
        o = self.orig.at_addr(addr)
        if o is None:
            return None
        self.orig._cache.setdefault(o.name, o)
        return o.name

    def inlined_entry(self, name: str | None, guest: bool) -> FuncDef | None:
        """The C of readable entry NAME when a call follows it instead of using its summary: when
        it returns with another sp (it pops its caller's frame, as menu_moveCursor_811FA36 does
        for the two entries that build it), so the caller's saved registers come back from it."""
        if name is None or name not in self.entries:
            return None
        changed = self.changed(name)
        if changed is None or "sp" not in changed:
            return None
        fd = self.src.lookup(name, "")
        return fd if fd is not None and self.parse(fd) is not None else None

    def const(self, name: str, toks: list[str]) -> Value:
        key = (name, tuple(toks))                    # a macro's name is per file: two files may define it differently
        if key in self._consts:
            return self._consts[key]
        self._consts[key] = TOP                      # recursion guard
        v = TOP
        try:
            fd = FuncDef(name, "", True, False, [], toks, [0] * len(toks), tokenize(" ".join(toks), 0)[2])
            fr = Frame(self, fd, MAX_DEPTH, "", (name,))
            fr.st = {k: entry_value(k) for k in LOCS}
            v, _ = fr.expr(0, len(toks))
            if v[0] not in ("K",):
                v = TOP
        except Exception:
            v = TOP
        self._consts[key] = v
        return v

    def parse(self, fd: FuncDef):
        if fd.ast is None:
            try:
                fd.ast = Parser(fd, self.src.types).block(0)
            except (ParseError, IndexError, KeyError) as e:
                self.fallbacks.append((fd.file, fd.lines[0] if fd.lines else 0, f"parse: {e!r}"))
                fd.ast = False
        return fd.ast or None

    def call_effect(self, name: str | None, root: str, guest: bool, indirect: bool = False,
                    consts: dict[int, int] | None = None) -> frozenset:
        """What a call of NAME may leave changed (GUEST: through GUEST_CALL, which keeps LR;
        CONSTS: the registers the caller sets to a known constant)."""
        if indirect or name is None:
            eff = self.orig.indirect_set(self.entries.get(root))
            return eff if guest else eff | {"lr"}
        o = self.orig.of(name)
        if o is None:
            fd = self.src.lookup(name, "")
            eff = self.write_set(fd) if fd is not None else self.orig.indirect_set(self.entries.get(root))
        elif name in self.entries:
            eff = o.free
            changed = self.changed(name)
            if changed is not None:
                eff = eff & frozenset(changed)
        elif self.orig.use_sim:
            eff = self.orig.refined(name, consts)[0]
        else:
            eff = o.free
        return eff - {"lr"} if guest else eff

    def changed(self, name: str) -> dict[str, frozenset] | None:
        """What the readable entry NAME's C may leave changed (loc -> origins); None while it is
        being worked out (recursion)."""
        if name in self._changed:
            return self._changed[name]
        self._changed[name] = None
        out: dict[str, frozenset] = {}
        fd = self.src.lookup(name, "")
        if fd is not None and self.parse(fd) is not None:
            fr = Frame(self, fd, 0, "", (name,))
            init = {k: entry_value(k) for k in LOCS}
            for e in fr.run(init):
                if self.stale is not None:
                    self.stale.leave(fr, e.state)
                for loc in LOCS:
                    v = e.state.get(loc, TOP)
                    if not is_entry(loc, v):
                        out[loc] = cap(out.get(loc, NONE) | (v[2] or frozenset({(fd.file, 0, "?")})))
        elif fd is not None:
            out = {loc: frozenset({(fd.file, fd.lines[0] if fd.lines else 0, "not parsed")})
                   for loc in self.write_set(fd)}
        self._changed[name] = out
        return out

    def write_set(self, fd: FuncDef, seen: frozenset = frozenset()) -> frozenset:
        """Everything FD may write, transitively (for recursion and depth limits)."""
        key = id(fd)
        if key in self._write_sets:
            return self._write_sets[key]
        if key in seen:
            return frozenset()
        t = fd.toks
        out: set[str] = set()
        for k, tok in enumerate(t):
            nxt = t[k + 1] if k + 1 < len(t) else ""
            loc = None
            if REG_TOKEN.match(tok):
                loc = tok.lower()
            elif tok in ("SP", "LR"):
                loc = tok.lower()
            elif tok == "cpu" and nxt == "." and k + 2 < len(t) and t[k + 2] in FLAGS:
                loc = t[k + 2]
                nxt = t[k + 3] if k + 3 < len(t) else ""
            if loc is not None and (nxt in ASSIGN_OPS or nxt in ("++", "--") or (k and t[k - 1] in ("++", "--", "&"))):
                out.add(loc)
            if nxt == "(" and re.match(r"^[A-Za-z_]\w*$", tok):
                if tok == "GUEST_CALL" and k + 2 < len(t):
                    o = self.orig.of(t[k + 2])
                    out |= (o.free if o else ALL_REGS) - {"lr"}
                elif tok in ("GUEST_CALL_ADDR", "dispatch", "run", "jump_to"):
                    out |= ALL_REGS
                elif tok == "swi_call":
                    out |= {"r0", "r1", "r2", "r3"}
                elif tok in FLAG_SETTERS:
                    out |= set(FLAG_SETTERS[tok])
                elif self.orig.of(tok) is not None and tok != fd.name:
                    out |= self.orig.of(tok).free
                else:
                    sub = self.src.lookup(tok, fd.file)
                    if sub is not None and sub is not fd:
                        out |= self.write_set(sub, seen | {key})
        res = frozenset(out)
        if not seen:
            self._write_sets[key] = res
        return res

    def check(self, name: str) -> list[Violation]:
        o = self.entries.get(name)
        fd = self.src.lookup(name, "")
        if o is None or fd is None:
            return []
        changed = self.changed(name) or {}
        out = []
        unwinds = False
        if o.may_unwind and "sp" in changed:     # it pops its caller's frame, as its original does?
            m = self.orig.model(name)
            unwinds = m is None or m.sp_delta != 0
        for loc in LOCS:
            if loc not in changed or loc in o.free or (loc == "sp" and unwinds):
                continue
            # a tail that pops its caller's frame gives the caller's registers back from it, as the original's own pop
            # does (locret_804CDD2: `pop {r4-r7,pc}`); any other change of such a register still counts
            if unwinds and loc in o.preserved and changed[loc] \
                    and all(f"pops {loc} from the caller's frame" in x[2] for x in changed[loc]):
                continue
            kind = "sp" if loc == "sp" else ("preserved" if loc in o.preserved else "unwritten")
            why = {"preserved": f"the original pushes and pops {loc}",
                   "unwritten": f"the original never writes {loc}",
                   "sp": "the original returns with sp as it found it"}[kind]
            origins = sorted(changed[loc], key=lambda o: (o[0] != fd.file, o[1]))
            first = origins[0] if origins else (fd.file, fd.lines[0], "?")
            out.append(Violation(first[0], first[1], name, loc, kind, why, origins, fd.file))
        return out


def load(paths: list[str], graph: str | None = leftovers.DEFAULT_GRAPH,
         contracts: leftovers.Contracts | None = None) -> Analyzer:
    contracts = contracts or leftovers.load_contracts(graph=graph)
    return Analyzer(Source(paths), Originals(contracts, graph))


def scan_both(an: Analyzer, only: set[str] | None = None, files: set[str] | None = None) \
        -> tuple[list[Violation], list[stale_regs.StaleRead]]:
    """The violations of every readable entry (ONLY: of these names; FILES: of the entries defined
    in files with these base names; what they call is still worked out wherever it is), and its
    stale reads (stale_regs.py), found on the way."""
    roots = []
    for name in sorted(an.entries):
        if only is not None and name not in only:
            continue
        if files is not None:
            fd = an.src.lookup(name, "")
            if fd is None or os.path.basename(fd.file) not in files:
                continue
        roots.append(name)
    # Two passes: with the lifted headers' sets first (fast), then, for the functions that pass
    # finds something in, again with what the originals' instructions show (asm_sim; slower).
    # The headers' sets hold the instructions' sets, so the first pass misses nothing.
    an.orig.use_sim = False
    an.stale = stale_regs.Stale(an)
    suspects = [name for name in roots if an.check(name)]
    stale = stale_regs.result(an, an.stale, only, files)
    an.stale = None
    an.orig.use_sim = True
    an._changed.clear()
    out: list[Violation] = []
    for name in suspects:
        out += an.check(name)
    return out, stale


def scan(an: Analyzer, only: set[str] | None = None, files: set[str] | None = None) -> list[Violation]:
    return scan_both(an, only, files)[0]


# ── tests ───────────────────────────────────────────────────────────────

CONTRACT_RE = re.compile(r"/\* contract (\w+): outputs: ([^;]*); clobbers: ([^;]*); preserved: ([^*]*)\*/")
EXPECT_RE = re.compile(r"/\* expect (\w+): ([^*]*)\*/")


def run_tests() -> int:
    """Each fixture in tools/abi/tests/preserves/*.c declares its functions' contracts
    (`/* contract F: outputs: ...; clobbers: ...; preserved: ... */`, or `real` to take the lifted
    header's) and what must be reported (`/* expect F: r5 sp */`, `-` for nothing)."""
    real = leftovers.load_contracts()
    failed = 0
    for path in sorted(glob.glob(os.path.join(TESTS, "*.c"))):
        text = open(path).read()
        units = []
        by_entry = dict(real.by_entry)
        for k, m in enumerate(CONTRACT_RE.finditer(text)):
            u = leftovers.Contract(m[1], 0x09000000 + 0x100 * k, 0x09000000 + 0x100 * k + 0x80, set(),
                                   leftovers.names(m[2]), leftovers.names(m[3]), leftovers.names(m[4]))
            units.append(u)
            by_entry[m[1]] = u
        contracts = leftovers.Contracts(real.units + units, by_entry)
        an = Analyzer(Source([path]), Originals(contracts, leftovers.DEFAULT_GRAPH))
        got: dict[str, set[str]] = {}
        for v in scan(an):
            got.setdefault(v.function, set()).add(v.reg)
        for m in EXPECT_RE.finditer(text):
            want = leftovers.names(m[2])
            have = got.get(m[1], set())
            ok = want == have
            failed += not ok
            print(f"{'ok  ' if ok else 'FAIL'} {os.path.relpath(path, ROOT)} {m[1]}: expected "
                  f"{' '.join(sorted(want)) or '-'}, got {' '.join(sorted(have)) or '-'}", file=sys.stderr)
            if not ok:
                for v in scan(an, {m[1]}):
                    for o in v.origins:
                        print(f"       {v.reg}: {o[0]}:{o[1]} {o[2]}", file=sys.stderr)
        if an.fallbacks:
            print(f"     ({len(an.fallbacks)} statements read conservatively: {an.fallbacks[:2]})", file=sys.stderr)
    print(f"preserves tests: {'FAILED' if failed else 'all passed'}", file=sys.stderr)
    return 1 if failed else 0


# ── main ────────────────────────────────────────────────────────────────

def write_tsv(path: str, vs: list[Violation]) -> None:
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    old: dict[tuple[str, str], str] = {}
    if os.path.exists(path):                   # keep the hand check column of rows still reported
        for line in open(path).read().splitlines()[1:]:
            cells = line.split("\t")
            if len(cells) >= 6:
                old[(cells[0], cells[2])] = cells[5]
    with open(path, "w") as fh:
        fh.write("function\tfile:line\tregister\tkind\twhy\tconfirmed against the asm\n")
        for v in vs:
            via = "; ".join(f"{o[0]}:{o[1]} {o[2]}" for o in v.origins)
            fh.write(f"{v.function}\t{v.file}:{v.line}\t{v.reg}\t{v.kind}\t{v.why}; changed by: {via}\t"
                     f"{old.get((v.function, v.reg), 'not yet')}\n")


def main() -> int:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("paths", nargs="*", default=DEFAULT_PATHS, help=".c files or directories")
    ap.add_argument("--graph", default=leftovers.DEFAULT_GRAPH, help="lift.py --export-abi output")
    ap.add_argument("--check", action="store_true", help="exit 1 when there is a violation")
    ap.add_argument("--quiet", action="store_true", help="no summary on stderr")
    ap.add_argument("--tsv", help="also write the violations here (keeps a row's hand-check column)")
    ap.add_argument("--function", action="append", help="only these readable functions")
    ap.add_argument("--files", nargs="+", metavar="NAME.c",
                    help="only the readable functions defined in these files (base names; the commit gate's way)")
    ap.add_argument("--test", action="store_true", help="run the fixtures in tools/abi/tests/preserves")
    args = ap.parse_args()
    if args.test:
        return run_tests()
    contracts = leftovers.load_contracts(graph=args.graph)
    if not contracts.units:
        print(f"no lifted function headers in {leftovers.LIFTED_DIR}: lift first", file=sys.stderr)
        return 2
    an = load(args.paths, args.graph, contracts)
    vs, stale = scan_both(an, set(args.function) if args.function else None, set(args.files) if args.files else None)
    report = {"functions": len(an.entries),
              "violations": [asdict(v) for v in vs],
              "stale": [{**asdict(r), "message": stale_regs.message(r)} for r in stale],
              "fallbacks": len(an.fallbacks)}
    json.dump(report, sys.stdout, indent=1)
    print()
    if args.tsv:
        write_tsv(args.tsv, vs)
    if not args.quiet:
        for v in vs:
            print(f"{v.file}:{v.line} {v.function}: may leave {v.reg} changed ({v.why})", file=sys.stderr)
        for r in stale:
            print(f"{r.file}:{r.line} {r.function}: {stale_regs.message(r)}", file=sys.stderr)
        print(f"preserves: {len(stale)} stale reads; {len(vs)} violations in {len({v.function for v in vs})} of {report['functions']} "
              f"readable functions; {len(an.fallbacks)} statements read conservatively", file=sys.stderr)
    return 1 if args.check and (vs or stale) else 0


if __name__ == "__main__":
    sys.exit(main())
