"""What an original bn6f function may leave changed, worked out from its Thumb instructions.

The lifted headers (and build-abi/graph.json) say what each original may write, unit by unit. They
are wider than the code in three ways that matter to tools/abi/preserves.py:

1. A function that ends in another function's epilogue (`b loc_801E6B2` into a sibling that pops
   the registers this one pushed) is a unit of its own, so its pushed registers look clobbered.
2. A dispatcher (`ldr r0, [r6]; mov lr, pc; bx r0` over a jump table) is charged with every
   handler, even when its caller's argument selects only one of them.
3. An indirect call the lifter cannot resolve is charged with every register.

This follows the instructions themselves (the lifted C's per-instruction comments, which carry
each instruction's address) across function boundaries: branches into other functions are
followed, `bl` callees are followed in turn (with the values their caller passes), jump tables
are read from bn6f's `.word` data, and constants (literal pools, `mov #imm`, shifts, adds) are
tracked so a constant argument picks its table entry and decides the branches it feeds. What it
cannot follow (ARM code, sp from a register, a target it cannot resolve and no route observed) it
leaves to the headers, so the result is never wider than them and never narrower than the code.

Values (per register): ("E", n) entry value of register n; ("IN", k) the word at entry sp + k;
("K", frozenset) one of these constants; ("T", a) somewhere in the bn6f table that holds address a,
from a on (a pointer stepped through a jump table a number of times this does not know); None
unknown.
"""
from __future__ import annotations

import bisect
import functools
import os
import re
from dataclasses import dataclass

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
LIFTED_SYMS = "cport/include/bn6f_syms.h"
MAX_SET = 64                  # constant sets wider than this become unknown
VISITS = 1                    # exact states followed per instruction before joining ...
VISITS_DET = 64               # ... or, on a path with no branch this could not decide, this many
STEPS = 6000                  # instructions followed per function
ARG_REGS = 4                  # constants are passed on in r0-r3 only (each other register's
                              # constants would make another variant of most functions to follow)
MAX_NEST = 24                 # callees followed this deep; deeper: their headers

REGLIST_RE = re.compile(r"\{([^}]*)\}")
SP_MEM = re.compile(r"^\[sp(?:,\s*#(0x[0-9a-fA-F]+|\d+))?\]$")
COND = {"eq", "ne", "cs", "hs", "cc", "lo", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le"}
NUM = re.compile(r"^#?(-?(?:0x[0-9a-fA-F]+|\d+))$")
ADDR_SUFFIX = re.compile(r"_([0-9A-Fa-f]{7,8})$")


class Fail(Exception):
    """Code this does not follow."""


@dataclass(frozen=True)
class Effect:
    """How an original returns: its sp change, where r0-r12 come from (a Value each, in the
    entry's terms), and the flags it leaves (n, z, c, v; None unknown)."""
    sp_delta: int
    regs: tuple


@functools.lru_cache(maxsize=None)
def reg_num(name: str) -> int | None:
    name = name.strip().lower()
    alias = {"sp": 13, "lr": 14, "pc": 15, "ip": 12, "fp": 11, "sb": 9, "sl": 10}
    if name in alias:
        return alias[name]
    m = re.match(r"^r(\d+)$", name)
    return int(m[1]) if m else None


def reg_list(text: str) -> list[int]:
    out: list[int] = []
    for part in text.split(","):
        if "-" in part:
            a, b = (reg_num(x) for x in part.split("-"))
            if a is None or b is None:
                raise Fail(f"register list {text}")
            out += range(a, b + 1)
        else:
            n = reg_num(part)
            if n is None:
                raise Fail(f"register list {text}")
            out.append(n)
    return sorted(out)


def K(*cs: int) -> tuple:
    return ("K", frozenset(c & 0xFFFFFFFF for c in cs))


def kset(v) -> frozenset | None:
    return v[1] if v is not None and v[0] == "K" else None


def single(v) -> int | None:
    s = kset(v)
    return next(iter(s)) if s is not None and len(s) == 1 else None


def join(a, b, tables=None):
    """The least value covering A and B. TABLES (address -> (label, index) of every table word):
    constants that outgrow MAX_SET from a table word on become that table from there (the
    pointer is taken to stay in its table, as an index this does not know is)."""
    if a == b:
        return a
    if a is None or b is None or a[0] not in ("K", "T") or b[0] not in ("K", "T"):
        return None
    if a[0] == "K" and b[0] == "K" and len(a[1] | b[1]) <= MAX_SET:
        return ("K", a[1] | b[1])
    if tables is None:
        return None
    vals = set(a[1] if a[0] == "K" else {a[1]}) | set(b[1] if b[0] == "K" else {b[1]})
    if min(vals) not in tables:
        return None
    return ("T", min(vals))                       # stepped on from a table's word: still in it


def kmap(f, *vs):
    """F over the constant sets VS (every combination), or None."""
    sets = [kset(v) for v in vs]
    if any(s is None for s in sets):
        return None
    res: set[int] = set()
    combos = [()]
    for s in sets:
        combos = [c + (x,) for c in combos for x in s]
        if len(combos) > MAX_SET:
            return None
    for c in combos:
        try:
            res.add(f(*c) & 0xFFFFFFFF)
        except (ZeroDivisionError, ValueError, OverflowError):
            return None
    return ("K", frozenset(res)) if len(res) <= MAX_SET else None


class AsmSim:
    def __init__(self, orig):
        """ORIG: preserves.Originals (headers, names, jump-table words, observed targets)."""
        from leftovers import _read
        self.orig = orig
        self.insn: dict[int, str] = {}
        self.thumb: dict[int, bool] = {}
        for u in orig.c.units:
            path, a, b = u.source
            if not path:
                continue
            whole = _read(path)
            thumb = "THUMB" in whole[max(0, a - 400):a]
            for m in INSN_LINE.finditer(whole[a:b if b >= 0 else None]):
                addr = int(m[1], 16)
                self.insn.setdefault(addr, m[2].strip())
                self.thumb.setdefault(addr, thumb)
        self.addrs = sorted(self.insn)
        self.syms: dict[str, int] = {}
        path = os.path.join(ROOT, LIFTED_SYMS)
        if os.path.exists(path):
            for m in re.finditer(r"^#define A_(\w+) (0x[0-9A-Fa-f]+)u?$", open(path).read(), re.M):
                self.syms[m[1]] = int(m[2], 16)
        self._word_at: dict[int, tuple[str, int]] | None = None
        self.memo: dict[tuple, Effect | None] = {}
        self.parsed: dict[int, tuple] = {}
        self._lits: dict[str, tuple | None] = {}
        self.active: set[tuple] = set()
        self.stack: list[int] = []               # the entries being followed
        self.sensitive: set[int] = set()          # entries whose effect a constant argument may narrow
        self.nest = 0

    # ── names, data ──

    def addr(self, name: str) -> int | None:
        name = name.strip()
        if name in self.syms:
            return self.syms[name]
        a = self.orig.addr_of.get(name)
        if a is None:
            a = self.orig.graph_names.get(name)
        if a is None:
            m = ADDR_SUFFIX.search(name)
            a = int(m[1], 16) if m else None
        return a

    def literal(self, text: str):
        """The value `X`, `X+1`, `0x10`, `X + 4` of a literal pool comment `// =X`."""
        if text not in self._lits:
            self._lits[text] = self._literal(text.strip())
        return self._lits[text]

    def _literal(self, text: str):
        m = NUM.match(text)
        if m:
            return K(int(m[1], 0))
        m = re.match(r"^(\w+)\s*(?:([+-])\s*(0x[0-9a-fA-F]+|\d+))?$", text)
        if m:
            a = self.addr(m[1])
            if a is None:
                return None
            off = int(m[3], 0) if m[3] else 0
            return K(a + off if m[2] != "-" else a - off)
        return None

    def word_at(self) -> dict[int, tuple[str, int]]:
        """Address of every `.word` of a labelled bn6f table -> (label, index)."""
        if self._word_at is None:
            self._word_at = {}
            for label, words in self.orig.words().items():
                a = self.addr(label)
                if a is None:
                    continue
                for i in range(len(words)):
                    self._word_at.setdefault(a + 4 * i, (label, i))
        return self._word_at

    def load_word(self, base, index):
        """The word at BASE + INDEX when that is a known table word; INDEX None: any word of the
        table from BASE on (a jump table indexed by a value this does not know)."""
        wa = self.word_at()
        if base is not None and base[0] == "T":
            bases, index = frozenset({base[1]}), None
        else:
            bases = kset(base)
        if bases is None:
            return None
        out: set[int] = set()
        if index is None:
            for b in bases:
                if b not in wa:
                    return None
                label, i = wa[b]
                for w in self.orig.words()[label][i:]:
                    v = self.literal(w)
                    if kset(v) is None:
                        return None
                    out |= v[1]
        else:
            idx = kset(index)
            if idx is None:
                return None
            for b in bases:
                for i in idx:
                    a = (b + i) & 0xFFFFFFFF
                    if a not in wa:
                        return None
                    label, n = wa[a]
                    v = self.literal(self.orig.words()[label][n])
                    if kset(v) is None:
                        return None
                    out |= v[1]
        return ("K", frozenset(out)) if out and len(out) <= MAX_SET else None

    # ── the effect of a function ──

    def effect(self, entry: int, args: tuple = ()) -> Effect | None:
        """How the Thumb function at ENTRY returns when entered with ARGS (13 values or None for
        r0-r12: constants its caller passes; None: its own entry value). None: not followed.
        The arguments (r0-r3) are used only by an entry that dispatches (an indirect call it reaches
        picks among several targets); for the others they cannot narrow anything that matters
        here, and following every call site's constants again would cost too much."""
        args = tuple(args) + (None,) * (13 - len(args))
        args = tuple(a if a is not None and a[0] == "K" else None for a in args)
        plain = (None,) * 13
        if args != plain:                         # only argument registers it reads before writing
            ins = self.inputs(entry & ~1)
            args = tuple(a if n < ARG_REGS and f"r{n}" in ins else None for n, a in enumerate(args))
        if args != plain:
            base = self.effect(entry, plain)
            if base is None or (entry & ~1) not in self.sensitive:
                return base
        res = self._effect(entry, args)
        if (entry & ~1) in self.sensitive:
            self.sensitive.update(self.stack)
        return res

    def inputs(self, entry: int) -> frozenset:
        """The registers the original at ENTRY reads before writing (graph.json, else its header)."""
        e = self.orig.entry.get(entry)
        if e is not None:
            return frozenset(e["inputs"])
        u = self.orig.within(entry)
        return frozenset(u.inputs) if u is not None else frozenset(f"r{n}" for n in range(13))

    def _effect(self, entry: int, args: tuple) -> Effect | None:
        key = (entry & ~1, args)
        if key in self.memo:
            return self.memo[key]
        if key in self.active or self.nest >= MAX_NEST:
            return None
        self.active.add(key)
        self.nest += 1
        self.stack.append(entry & ~1)
        try:
            res = self._run(entry & ~1, args)
        except Fail:
            res = None
        finally:
            self.active.discard(key)
            self.nest -= 1
            self.stack.pop()
        self.memo[key] = res
        return res

    def header(self, addr: int) -> Effect | None:
        """A callee this does not follow, from its header: what it may write becomes unknown.
        None when it may also move sp (its frame model is not known)."""
        o = self.orig.at_addr(addr)
        if o is None:
            return None
        if o.may_unwind:
            m = self.orig.model(o.name)
            if m is None:
                return None
            return Effect(m.sp_delta, tuple(v for v in m.regs))
        regs = tuple(None if f"r{n}" in o.free else ("E", n) for n in range(13))
        return Effect(0, regs)

    def callee(self, targets, site: int, regs: list) -> Effect | None:
        """The joined effect of calling any of TARGETS (a constant set, or None: the targets the
        routes observed at SITE)."""
        addrs = kset(targets)
        if addrs is None or len(addrs) > 1:
            self.sensitive.update(self.stack)
        if addrs is None:
            names = self.orig.observed.get(site) or []
            addrs = frozenset(self.orig.graph_names[n] | 1 for n in names if n in self.orig.graph_names)
            if not addrs:
                return None
        out: Effect | None = None
        for a in sorted(addrs):
            e = None
            if a & 1 and (a & ~1) in self.thumb and self.thumb[a & ~1]:
                e = self.effect(a, tuple(regs[:13]))
            if e is None:
                e = self.header(a)
            if e is None:
                return None
            if out is None:
                out = e
            else:
                if out.sp_delta != e.sp_delta:
                    return None
                out = Effect(out.sp_delta, tuple(join(x, y) for x, y in zip(out.regs, e.regs)))
        return out

    def _run(self, entry: int, args: tuple) -> Effect:
        if entry not in self.insn or not self.thumb.get(entry):
            raise Fail("not lifted Thumb code")
        init_regs = tuple(args[n] if n < 13 and args[n] is not None else ("E", n) for n in range(15))
        init = (0, init_regs, (), (None, None, None, None))
        seen: dict[int, list] = {}
        joined: dict[int, tuple] = {}
        work = [(entry, init, True)]
        rets: list[tuple] = []
        steps = 0
        while work:
            addr, state, det = work.pop()
            steps += 1
            if steps > STEPS:
                raise Fail("too long")
            lst = seen.setdefault(addr, [])
            if state in lst:
                continue
            if len(lst) >= (VISITS_DET if det else VISITS):
                old = joined.get(addr)
                if old is not None:
                    if old[0] != state[0]:
                        raise Fail("sp differs at a join")
                    j = self._join(old, state)
                    if j == old:
                        continue
                    state = j
                joined[addr] = state
            else:
                lst.append(state)
            nexts = self._step(addr, state, rets)
            det = det and len(nexts) <= 1
            for a, st in nexts:
                work.append((a, st, det))
        if not rets:
            raise Fail("no return")
        if len({r[0] for r in rets}) != 1:
            raise Fail("returns with different sp")
        regs = rets[0][1]
        for r in rets[1:]:
            regs = tuple(join(x, y) for x, y in zip(regs, r[1]))
        return Effect(rets[0][0], regs[:13])

    def _join(self, a: tuple, b: tuple) -> tuple:
        wa = self.word_at()
        regs = a[1] if a[1] == b[1] else tuple(x if x == y else join(x, y, wa) for x, y in zip(a[1], b[1]))
        if a[2] == b[2]:
            slots = a[2]
        else:
            sb = dict(b[2])
            slots = tuple((k, v if v == sb[k] else join(v, sb[k], wa)) for k, v in a[2] if k in sb)
        flags = a[3] if a[3] == b[3] else tuple(x if x == y else None for x, y in zip(a[3], b[3]))
        return (a[0], regs, slots, flags)

    def next_addr(self, addr: int) -> int:
        k = bisect.bisect_right(self.addrs, addr)
        if k >= len(self.addrs):
            raise Fail("runs off the code")
        return self.addrs[k]

    def target(self, text: str) -> int:
        a = self.addr(text.split()[0]) if text.split() else None
        if a is None or (a & ~1) not in self.insn:
            raise Fail(f"branch target {text}")
        return a & ~1

    def _step(self, addr: int, state: tuple, rets: list):
        sp, regs_t, slots_t, flags_t = state
        regs = list(regs_t)
        slots = dict(slots_t)
        n_, z_, c_, v_ = flags_t
        p = self.parsed.get(addr)
        if p is None:
            text = self.insn[addr]
            lit = None
            if "// =" in text:
                text, _, lit = text.partition("// =")
            text = text.split("//")[0].strip()
            op, _, rest = text.partition(" ")
            op = op.lower()
            ops = [x.strip() for x in re.split(r",(?![^{]*\})(?![^\[]*\])", rest)] if rest.strip() else []
            p = self.parsed[addr] = (text, lit, op, rest, ops)
        text, lit, op, rest, ops = p
        nexts: list[int] = []
        fall = True
        flags_unknown = False

        def get(x: str):
            x = x.strip()
            m = NUM.match(x)
            if m and x.startswith("#"):
                return K(int(m[1], 0))
            if x.startswith("#"):
                return None
            r = reg_num(x)
            if r is None or r >= 13:
                return None
            return regs[r]

        def setreg(r: int | None, v) -> None:
            if r is None or r == 15:
                raise Fail(f"writes pc: {text}")
            if r == 13:
                raise Fail(f"writes sp: {text}")
            regs[r] = v

        def nz_from(v) -> None:
            nonlocal n_, z_
            s = single(v)
            n_, z_ = (None, None) if s is None else (bool(s & 0x80000000), s == 0)

        def ret() -> None:
            rets.append((sp, tuple(regs[:13])))

        def apply(e: Effect | None) -> None:
            nonlocal sp, n_, z_, c_, v_
            if e is None:
                raise Fail(f"callee not followed: {text}")
            old = list(regs)
            for n in range(13):
                v = e.regs[n]
                if v is None or v[0] == "K":
                    regs[n] = v
                elif v[0] == "E":
                    regs[n] = old[v[1]] if v[1] < 15 else None
                elif v[0] == "IN":
                    regs[n] = slots.get(sp + v[1])
                else:
                    regs[n] = None
            regs[14] = None
            if e.sp_delta:
                for off in [o for o in slots if o < sp + e.sp_delta]:
                    del slots[off]
            sp += e.sp_delta
            n_ = z_ = c_ = v_ = None

        cond = None
        base_op = op
        if op.startswith("b") and op[1:] in COND:
            cond, base_op = op[1:], "bcond"

        if base_op == "push" or (op in ("stmfd", "stmdb") and ops and ops[0] == "sp!"):
            lst = reg_list(REGLIST_RE.search(rest)[1])
            sp -= 4 * len(lst)
            for n, r in enumerate(lst):
                slots[sp + 4 * n] = regs[r] if r < 15 else None
        elif base_op == "pop" or (op in ("ldmfd", "ldmia") and ops and ops[0] == "sp!"):
            lst = reg_list(REGLIST_RE.search(rest)[1])
            vals = [slots.get(sp + 4 * n, ("IN", sp + 4 * n) if sp + 4 * n >= 0 else None) for n in range(len(lst))]
            sp += 4 * len(lst)
            for off in [o for o in slots if o < sp]:
                del slots[off]
            for r, v in zip(lst, vals):
                if r < 15:
                    regs[r] = v
            if 15 in lst:
                ret()
                fall = False
        elif op in ("add", "sub") and ops and ops[0] == "sp":
            imm = NUM.match(ops[-1])
            if not imm or not ops[-1].startswith("#") or (len(ops) == 3 and ops[1] != "sp"):
                raise Fail(text)
            sp += (1 if op == "add" else -1) * int(imm[1], 0)
            for off in [o for o in slots if o < sp]:
                del slots[off]
        elif op in ("ldr", "str") and len(ops) == 2 and SP_MEM.match(ops[1]):
            m = SP_MEM.match(ops[1])
            off = sp + (int(m[1], 0) if m[1] else 0)
            r = reg_num(ops[0])
            if op == "ldr":
                setreg(r, slots.get(off, ("IN", off) if off >= 0 else None))
            else:
                slots[off] = regs[r] if r is not None and r < 15 else None
        elif op.startswith("str") or op in ("stmia", "stm"):
            if op in ("stmia", "stm") and ops and ops[0].endswith("!"):
                b = reg_num(ops[0].rstrip("!"))
                if b == 13:
                    raise Fail(text)
                setreg(b, None)
        elif op == "ldr" and lit is not None:
            setreg(reg_num(ops[0]), self.literal(lit))
        elif op == "ldr" and len(ops) == 2 and ops[1].startswith("["):
            parts = [p.strip() for p in ops[1].strip("[]").split(",")]
            if reg_num(parts[0]) == 13:
                raise Fail(text)
            base = get(parts[0])
            index = K(0) if len(parts) == 1 else get(parts[1])
            if len(parts) == 2 and parts[1].startswith("#") and index is None:
                v = None                         # a symbolic field offset: a struct field
            else:
                v = self.load_word(base, index)
            setreg(reg_num(ops[0]), v)
        elif op.startswith("ldr"):               # ldrb/ldrh/ldrsb/ldrsh, ldr from a label
            setreg(reg_num(ops[0]), None)
        elif op in ("ldmia", "ldm"):
            b = reg_num(ops[0].rstrip("!"))
            lst = reg_list(REGLIST_RE.search(rest)[1])
            if b == 13 or 15 in lst or 13 in lst:
                raise Fail(text)
            for r in lst:
                setreg(r, None)
            if ops[0].endswith("!"):
                setreg(b, None)
        elif op == "movflag":
            regs[0] = regs[1] = None
            flags_unknown = True
        elif op in ("mov", "movs") and len(ops) == 2 and ops[0] == "lr" and ops[1] == "pc":
            regs[14] = ("RET", addr)             # the return address of an indirect call
        elif op == "mov" and len(ops) == 2 and ops[0] == "pc":
            if ops[1] == "lr":
                ret()
                fall = False
            else:
                raise Fail(text)
        elif op in ("mov", "movs") and len(ops) == 2:
            d = reg_num(ops[0])
            if ops[1].startswith("#"):
                v = get(ops[1])
                setreg(d, v)
                nz_from(v)
            else:
                s = reg_num(ops[1])
                if s is None or d == 13:
                    raise Fail(text)
                if s == 13:                      # a pointer to the stack (what is stored through
                    setreg(d, None)              # it is not followed, as with `add rX, sp, #k`)
                    s = 15
                v = regs[s] if s < 15 else None
                if s == 15:
                    v = None
                setreg(d, v)
                if d < 8 and s < 8:              # Thumb `mov lo, lo` is `adds rd, rs, #0`
                    nz_from(v)
                    c_, v_ = False, False
        elif op == "bx":
            r = reg_num(ops[0])
            val = regs[r] if r is not None and r < 15 else None
            prev = self.insn.get(addr - 2, "")
            if r == 14 or (val is not None and val[0] in ("E", "IN") and (val[0] == "IN" or val[1] == 14)):
                ret()
            elif regs[14] == ("RET", addr - 2) and prev.replace(" ", "").startswith("movlr,pc"):
                apply(self.callee(val, addr, regs))
                nexts.append(self.next_addr(addr))
            else:                                # a tail jump: what it reaches returns for us
                apply(self.callee(val, addr, regs))
                ret()
            fall = False
        elif op == "bl":
            a = self.addr(ops[0]) if ops else None
            if a is None:
                raise Fail(text)
            regs[14] = None
            apply(self.callee(K(a | 1), addr, regs))
        elif op == "b":
            nexts.append(self.target(rest))
            fall = False
        elif base_op == "bcond":
            t = self.target(rest)
            taken = self._cond(cond, n_, z_, c_, v_)
            if taken is None:
                nexts.append(t)
            elif taken:
                nexts.append(t)
                fall = False
        elif op in ("cmp", "cmn", "tst"):
            a, b = get(ops[0]), get(ops[1])
            x, y = single(a), single(b)
            if x is None or y is None:
                flags_unknown = True
            elif op == "tst":
                nz_from(K(x & y))
            else:
                y = y if op == "cmp" else (-y) & 0xFFFFFFFF
                n_, z_, c_, v_ = self._sub_flags(x, y)
        elif op in ("lsl", "lsr", "asr", "ror"):
            d = reg_num(ops[0])
            src, amt = (ops[1], ops[2]) if len(ops) == 3 else (ops[0], ops[1])
            x, s = single(get(src)), single(get(amt))
            if x is None or s is None or op == "ror":
                setreg(d, kmap(lambda p: p, get(src)) if s == 0 else None)
                flags_unknown = True
            else:
                s &= 0xFF
                if op == "lsl":
                    r = (x << s) & 0xFFFFFFFF if s < 32 else 0
                    c = c_ if s == 0 else (bool((x >> (32 - s)) & 1) if s <= 32 else False)
                elif op == "lsr":
                    if s == 0 and amt.startswith("#"):
                        s = 32                   # lsr #0 encodes lsr #32
                    r = x >> s if s < 32 else 0
                    c = c_ if s == 0 else (bool((x >> (s - 1)) & 1) if s <= 32 else False)
                else:
                    if s == 0 and amt.startswith("#"):
                        s = 32
                    sx = x - (1 << 32) if x & 0x80000000 else x
                    r = (sx >> min(s, 31)) & 0xFFFFFFFF
                    c = c_ if s == 0 else bool((sx >> (min(s, 32) - 1)) & 1)
                setreg(d, K(r))
                nz_from(K(r))
                c_ = c
        elif op in ("add", "sub", "adds", "subs", "adc", "sbc"):
            d = reg_num(ops[0])
            a, b = (ops[1], ops[2]) if len(ops) == 3 else (ops[0], ops[1])
            if reg_num(a) in (13, 15) or reg_num(b) in (13, 15):
                setreg(d, None)                  # an address on the stack or near pc
                flags_unknown = d is not None and d < 8 and len(ops) == 3
            else:
                va, vb = get(a), get(b)
                if va is not None and va[0] == "T" and kset(vb) is not None and op.startswith("add"):
                    r = va                       # still somewhere in the table
                elif op.startswith("add"):
                    r = kmap(lambda p, q: p + q, va, vb)
                elif op.startswith("sub"):
                    r = kmap(lambda p, q: p - q, va, vb)
                else:
                    r = None
                hi = (d is not None and d >= 8) or (reg_num(b) is not None and reg_num(b) >= 8)
                setreg(d, r)
                if not hi:
                    x, y = single(va), single(vb)
                    if x is None or y is None or op in ("adc", "sbc"):
                        flags_unknown = True
                    elif op.startswith("add"):
                        n_, z_, c_, v_ = self._sub_flags(x, (-y) & 0xFFFFFFFF, add=y)
                    else:
                        n_, z_, c_, v_ = self._sub_flags(x, y)
        elif op in ("and", "orr", "eor", "bic", "mvn", "neg", "mul", "ands", "orrs", "muls"):
            d = reg_num(ops[0])
            a, b = (ops[0], ops[1]) if len(ops) >= 2 else (ops[0], ops[0])
            va, vb = get(a), get(b)
            f = {"and": lambda p, q: p & q, "orr": lambda p, q: p | q, "eor": lambda p, q: p ^ q,
                 "bic": lambda p, q: p & ~q, "mul": lambda p, q: p * q}.get(op.rstrip("s"))
            if op == "mvn":
                r = kmap(lambda q: ~q, vb)
            elif op == "neg":
                r = kmap(lambda q: -q, vb)
            else:
                r = kmap(f, va, vb) if f else None
            setreg(d, r)
            if op == "neg" and single(vb) is not None:
                n_, z_, c_, v_ = self._sub_flags(0, single(vb))
            elif op in ("mul", "muls", "neg"):
                nz_from(r)
                c_ = None
                if op == "neg":
                    v_ = None
            else:
                nz_from(r)
        elif op in ("svc", "swi"):
            for r in range(4):
                regs[r] = None
            flags_unknown = True
        elif op == "nop":
            pass
        else:
            raise Fail(f"not followed: {text}")
        if flags_unknown:
            n_ = z_ = c_ = v_ = None
        if fall:
            nexts.append(self.next_addr(addr))
        st = (sp, tuple(regs), tuple(sorted(slots.items())), (n_, z_, c_, v_))
        return [(a, st) for a in nexts]

    @staticmethod
    def _sub_flags(x: int, y: int, add: int | None = None):
        """Flags of x - y (or of x + ADD when ADD is given; y is then -ADD)."""
        if add is not None:
            r = x + add
            res = r & 0xFFFFFFFF
            c = r > 0xFFFFFFFF
            sx = x - (1 << 32) if x & 0x80000000 else x
            sa = add - (1 << 32) if add & 0x80000000 else add
            v = not (-(1 << 31) <= sx + sa < (1 << 31))
        else:
            res = (x - y) & 0xFFFFFFFF
            c = x >= y
            sx = x - (1 << 32) if x & 0x80000000 else x
            sy = y - (1 << 32) if y & 0x80000000 else y
            v = not (-(1 << 31) <= sx - sy < (1 << 31))
        return bool(res & 0x80000000), res == 0, c, v

    @staticmethod
    def _cond(cond: str, n, z, c, v):
        need = {"eq": (z,), "ne": (z,), "cs": (c,), "hs": (c,), "cc": (c,), "lo": (c,), "mi": (n,),
                "pl": (n,), "vs": (v,), "vc": (v,), "hi": (c, z), "ls": (c, z), "ge": (n, v),
                "lt": (n, v), "gt": (z, n, v), "le": (z, n, v)}[cond]
        if any(x is None for x in need):
            return None
        return {"eq": z, "ne": not z, "cs": c, "hs": c, "cc": not c, "lo": not c, "mi": n, "pl": not n,
                "vs": v, "vc": not v, "hi": c and not z, "ls": (not c) or z, "ge": n == v, "lt": n != v,
                "gt": (not z) and n == v, "le": z or n != v}[cond]


INSN_LINE = re.compile(r"/\* ([0-9A-F]{8}): (.*?) \*/")
