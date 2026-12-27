#!/usr/bin/env python3
"""Which outcomes of a function's conditional branches no input can reach, proved from its machine code.

  tools/dead_branches.py NAME...          the proved ones (0xADDR block, `next 0xADDR` / `jump 0xADDR` outcome)
  tools/dead_branches.py --check          every function: none of the proved ones may be reached by a stored call (build-snapshots-fill)

The rule: walk every path of the code with what is known of each register, an exact value or a range and values it is not. A branch
is followed both ways unless its flags are known. `mov r1, #2; beq`, a second `cmp r1, #0` behind the first one's `beq`, `blt` after `cmp` of a
halfword with 0 are decided this way. Everything not known counts as any value: entry registers, every load from RAM (also a second load of the same
address: an interrupt may write it), and what an unknown callee leaves. A callee at a fixed address is walked the same way, so a constant it always
returns is known. A loop that goes round too often is walked once more with nothing known. When a jump cannot be followed, nothing is claimed.
Assumed: a store that does not go through sp does not hit the saved registers of a function that never takes the address of its stack.
"""
from __future__ import annotations

import functools
import sys

M32 = 0xFFFFFFFF
ANY = (0, M32, -(1 << 31), (1 << 31) - 1, frozenset())        # unsigned from, to, signed from, to, values it is not
ROUNDS = 40                                                    # visits of one branch before the walk forgets what it knows
LOOPS = 6000                                                   # visits before it forgets the constants too (a counter)
MOST = 40000                                                   # blocks walked for one function
EXITS = 6


class Unknown(Exception):
    """A jump that cannot be followed."""


def signed(v: int) -> int:
    return v - (1 << 32) if v >> 31 else v


def span(lo: int, hi: int, no: frozenset = frozenset()) -> tuple:
    """What is known of a value between LO and HI (unsigned)."""
    if lo < 0 or hi > M32:
        return ANY
    return (lo, hi, signed(lo), signed(hi), no) if lo >> 31 == hi >> 31 else (lo, hi, -(1 << 31), (1 << 31) - 1, no)


class State:
    __slots__ = ("r", "stack", "know", "res", "c", "v", "local")

    def __init__(self, r, stack, know, res, c, v, local):
        self.r, self.stack, self.know, self.res, self.c, self.v, self.local = r, stack, know, res, c, v, local

    def copy(self) -> State:
        return State(list(self.r), dict(self.stack), dict(self.know), self.res, self.c, self.v, self.local)

    def of(self, k) -> tuple:
        return span(k, k) if type(k) is int else self.know.get(k, ANY)


count = 0


def fresh(s: State, what: tuple = ANY) -> tuple:
    """A new value of which only WHAT is known."""
    global count
    count += 1
    k = ("f", count)
    if what != ANY:
        s.know[k] = what
    return k


def calc(s: State, op: str, a, b):
    """The value `a op b`: the same operands give the same value."""
    import call_paths
    if type(a) is int and type(b) is int:
        return call_paths.OPS[op](a, b)
    if op in ("and", "or") and a == b or b == 0 and type(b) is int and op in ("add", "sub", "or", "xor", "lsl", "lsr", "asr"):
        return a
    if op == "sub" and a == b:
        return 0
    x, y = s.of(a), s.of(b)
    if op == "lsr" and type(a) is tuple and a[0] == "lsl" and a[2] == b and s.of(a[1])[1] < 1 << 32 - b:
        return a[1]
    if op == "sx" and x[1] < 1 << b - 1:
        return a
    k = (op, a, b)
    if k in s.know or len(str(k)) > 200:
        return k if k in s.know else fresh(s)
    got = ANY
    if op == "and":
        got = span(0, min(x[1], y[1]))
    elif op in ("or", "xor"):
        got = span(max(x[0], y[0]) if op == "or" else 0, (1 << max(x[1].bit_length(), y[1].bit_length())) - 1)
    elif op == "add":
        got = span(x[0] + y[0], x[1] + y[1])
    elif op == "sub":
        got = span(x[0] - y[1], x[1] - y[0])
    elif op == "mul":
        got = span(x[0] * y[0], x[1] * y[1])
    elif op == "lsl" and type(b) is int and b < 32:
        got = span(x[0] << b, x[1] << b)
    elif op == "lsr" and type(b) is int:
        got = span(x[0] >> b, x[1] >> b) if b < 32 else span(0, 0)
    elif op == "asr" and type(b) is int and x[1] < 1 << 31:
        got = span(x[0] >> min(b, 31), x[1] >> min(b, 31))
    s.know[k] = got
    return k


def equal(s: State, a, b) -> set[bool]:
    if a == b:
        return {True}
    x, y = s.of(a), s.of(b)
    if x[1] < y[0] or y[1] < x[0] or x[3] < y[2] or y[3] < x[2] or type(b) is int and b in x[4] or type(a) is int and a in y[4]:
        return {False}
    return {True} if x[0] == x[1] == y[0] == y[1] else {True, False}


def below(x: tuple, y: tuple, sign: bool) -> set[bool]:
    """Can `x < y` be true, can it be false?"""
    a, b, c, d = (x[2], x[3], y[2], y[3]) if sign else (x[0], x[1], y[0], y[1])
    return ({True} if a < d else set()) | ({False} if b >= c else set())


def overflow(s: State, f) -> set[bool]:
    if type(f) is not tuple:
        return {True, False} if f is None else {bool(f)}
    x, y = s.of(f[1]), s.of(f[2])
    lo, hi = (x[2] - y[3], x[3] - y[2]) if f[0] == "sub" else (x[2] + y[2], x[3] + y[3])
    return {False} if lo >= -(1 << 31) and hi < 1 << 31 else {True, False}


def carry(s: State, f) -> set[bool]:
    if type(f) is not tuple:
        return {True, False} if f is None else {bool(f)}
    x, y = s.of(f[1]), s.of(f[2])
    if f[0] == "sub":
        return {True} if f[1] == f[2] else {not t for t in below(x, y, False)}
    return {False} if x[1] + y[1] <= M32 else {True} if x[0] + y[0] > M32 else {True, False}


def ways(s: State, cc: int) -> set[bool]:
    """The outcomes condition CC can have."""
    k, both = cc >> 1, {True, False}
    pair = s.res if type(s.res) is tuple and s.res[0] == "cmp" else None      # (cmp, a, b): the flags of a - b
    if pair:
        zero = equal(s, pair[1], pair[2])
        a, b = s.of(pair[1]), s.of(pair[2])
        minus = {x >> 31 == 1 for x in ((pair[1] - pair[2]) & M32,)} if type(pair[1]) is int and type(pair[2]) is int else \
            {False} if a[2] - b[3] >= 0 and a[3] - b[2] < 1 << 31 else both
    elif s.res is None:
        zero = minus = both
    else:
        zero = equal(s, s.res, 0)
        x = s.of(s.res)
        minus = {t for t in both if (x[2] < 0 if t else x[3] >= 0)}
    if k == 0:
        got = zero
    elif k == 1:
        got = carry(s, s.c)
    elif k == 2:
        got = minus
    elif k == 3:
        got = overflow(s, s.v)
    elif pair and s.c == s.v == ("sub", *pair[1:]):
        less = below(s.of(pair[1]), s.of(pair[2]), k != 4) if pair[1] != pair[2] else {False}
        if k == 5:
            got = {not t for t in less}
        else:                                                  # hi, gt: neither below nor equal
            got = {not t for t in below(s.of(pair[2]), s.of(pair[1]), k != 4)} if pair[1] != pair[2] else {True}
            got = {not t for t in got}
            got = {t for t in got if not t or False in zero}
    elif k == 4:
        c = carry(s, s.c)
        got = {a and not z for a in c for z in zero}
    else:
        ge = {n == v for n in minus for v in overflow(s, s.v)}
        got = ge if k == 5 else {g and not z for g in ge for z in zero}
    return {t != bool(cc & 1) for t in got}


def learn(s: State, cc: int, taken: bool) -> None:
    """What the outcome of a comparison with a constant says about the value."""
    yes = taken != bool(cc & 1)
    k = cc >> 1
    if type(s.res) is tuple and s.res[0] == "cmp":
        _c, a, b = s.res
        if type(b) is not int:
            return
        if k > 0 and (s.c != ("sub", a, b) or s.v != s.c):
            return
    elif k == 0:
        a, b = s.res, 0
    else:
        return
    if type(a) is int or a is None:
        return
    lo, hi, slo, shi, no = s.of(a)
    if k == 0:
        s.know[a] = span(b, b) if yes else span(lo + (lo == b), hi - (hi == b), no | {b}) if lo >> 31 == hi >> 31 else (lo + (lo == b), hi - (hi == b), slo, shi, no | {b})
        return
    if k == 1:
        lo, hi = (max(lo, b), hi) if yes else (lo, min(hi, b - 1))
    elif k == 4:
        lo, hi = (max(lo, b + 1), hi) if yes else (lo, min(hi, b))
    elif k in (5, 6):
        n = signed(b) + (k == 6)
        slo, shi = (max(slo, n), shi) if yes else (slo, min(shi, n - 1))
        if slo >= 0:
            lo, hi = max(lo, slo), min(hi, shi)
    if lo >> 31 == hi >> 31 and lo <= hi:
        slo, shi = max(slo, signed(lo)), min(shi, signed(hi))
    s.know[a] = (lo, hi, slo, shi, no)


def forget(s: State, all_of_it: bool) -> tuple[State, tuple]:
    """S with nothing known but the saved registers (and, unless ALL_OF_IT, the constants), and a name for it."""
    keep = lambda k: type(k) is tuple and k[0] == "in" or not all_of_it and type(k) is int         # noqa: E731
    r = [k if keep(k) or n == 13 else None for n, k in enumerate(s.r)]
    stack = {a: k for a, k in s.stack.items() if keep(k)}
    name = (tuple(r), tuple(sorted(stack.items())), s.local)
    out = State(r, stack, {}, None, None, None, s.local)
    out.r = [fresh(out) if k is None else k for k in r]
    return out, name


@functools.cache
def callee(entry: int, deep: int) -> tuple | None:
    """What a call of ENTRY leaves: the registers it changes and, per way out, what is known of r0 and the flags; None: anything."""
    if deep <= 0 or not 0x08000000 <= entry < 0x08800000:
        return None
    try:
        _seen, exits = walk(entry, deep - 1)
    except Unknown:
        return None
    changed = {n for s in exits for n in range(13) if s.r[n] != ("in", n)}
    if any(s.r[13] != 0 for s in exits):
        return None
    outs = []
    for s in exits:
        same = s.res == s.r[0]
        zero = None if s.res is None else frozenset(ways(s, 0))
        res = s.of(s.res) if s.res is not None and not (type(s.res) is tuple and s.res[0] == "cmp") else ANY
        outs.append((s.of(s.r[0]) if s.r[0] != ("in", 0) else None, res, zero, same))
    outs = list(dict.fromkeys(outs))
    if len(outs) > EXITS:
        zero = frozenset().union(*(o[2] if o[2] is not None else {True, False} for o in outs))
        outs = [(ANY, ANY, zero, False)]
    return frozenset(changed), tuple(outs)


def after_call(s: State, target: int | None, deep: int) -> list[State]:
    """The states behind a call."""
    known = callee(target, deep) if target is not None else None
    if known is None:
        t = s.copy()
        for n in range(13):
            t.r[n] = fresh(t)
        t.r[14] = fresh(t)
        t.res = t.c = t.v = None
        if t.local:
            t.stack = {}
        return [t]
    out = []
    for r0, res, zero, same in known[1]:
        t = s.copy()
        for n in (*known[0], 14):
            t.r[n] = fresh(t)
        if 0 in known[0] and r0 is not None:
            t.r[0] = r0[0] if r0[0] == r0[1] else fresh(t, r0)
        t.c = t.v = None
        if same and r0 is not None:
            t.res = t.r[0]
        else:
            t.res = fresh(t, res)
            if zero == {True}:
                t.res = 0
            elif zero == {False}:
                lo, hi, slo, shi, no = res
                t.know[t.res] = (max(lo, 1), max(hi, 1), slo, shi, no | {0})
        if t.local:
            t.stack = {}
        out.append(t)
    return out


def walk(entry: int, deep: int) -> tuple[set, list[State]]:
    """Everything reached from ENTRY: instruction addresses, (`next` or `jump`, branch), and the states at the ways out."""
    import synth_calls
    rom = synth_calls.rom_bytes()

    def half(a: int) -> int:
        if not 0x08000000 <= a < 0x08000000 + len(rom) - 2:
            raise Unknown
        return rom[a - 0x08000000] | rom[a - 0x07FFFFFF] << 8

    def fixed(a, b, n: int) -> int | None:
        """What a load of N bytes from A + B gives when that is a known place in ROM."""
        if type(a) is not int or type(b) is not int or not n or (a + b) % n or not 0x08000000 <= a + b < 0x08000000 + len(rom) - n:
            return None
        return int.from_bytes(rom[a + b - 0x08000000:a + b - 0x08000000 + n], "little")

    first = State([("in", n) for n in range(13)] + [0, ("in", 14), 0], {}, {}, None, None, None, False)
    todo, seen, exits, visits, blank = [(entry, first)], set(), [], {}, set()
    blocks = 0
    while todo:
        pc, s = todo.pop()
        blocks += 1
        if blocks > MOST:
            raise Unknown
        while True:
            seen.add(pc)
            w, here = half(pc), pc
            pc += 2
            r, top, d, m = s.r, w >> 13, w & 7, w >> 3 & 7
            jump = None

            def compare(a, b):
                s.res = ("cmp", a, b) if not (type(a) is int and type(b) is int) else a - b & M32
                s.c = s.v = ("sub", a, b)
                return calc(s, "sub", a, b)

            def plus(a, b):
                x = calc(s, "add", a, b)
                s.res, s.c, s.v = x, ("add", a, b), ("add", a, b)
                return x

            def shift(op, a, b):
                if b != 0:
                    s.c = None
                s.res = calc(s, op, a, b)
                return s.res

            if top == 0:
                op = w >> 11 & 3
                if op < 3:
                    n = w >> 6 & 31
                    r[d] = shift(("lsl", "lsr", "asr")[op], r[m], n if n or not op else 32)
                else:
                    b = w >> 6 & 7
                    b = b if w & 0x400 else r[b]
                    r[d] = compare(r[m], b) if w & 0x200 else plus(r[m], b)
            elif top == 1:
                d, b, op = w >> 8 & 7, w & 0xFF, w >> 11 & 3
                if op == 0:
                    r[d] = s.res = b
                elif op == 1:
                    compare(r[d], b)
                else:
                    r[d] = plus(r[d], b) if op == 2 else compare(r[d], b)
            elif w >> 10 == 0b010000:
                op, a, b = w >> 6 & 15, r[d], r[m]
                if op in (2, 3, 4, 7):
                    s.c = None
                    r[d] = s.res = calc(s, {2: "lsl", 3: "lsr", 4: "asr", 7: "ror"}[op], a, b) if type(b) is int else fresh(s)
                elif op in (5, 6):
                    r[d] = s.res = fresh(s)
                    s.c = s.v = None
                elif op == 9:
                    r[d] = compare(0, b)
                elif op == 10:
                    compare(a, b)
                elif op == 11:
                    plus(a, b)
                elif op in (14, 15):
                    x = calc(s, "xor", b, M32)
                    r[d] = s.res = x if op == 15 else calc(s, "and", a, x)
                else:
                    if op == 13:
                        s.c = None
                    s.res = calc(s, {0: "and", 1: "xor", 8: "and", 12: "or", 13: "mul"}[op], a, b)
                    if op != 8:
                        r[d] = s.res
            elif w >> 10 == 0b010001:
                op, d, m = w >> 8 & 3, d | w >> 4 & 8, w >> 3 & 15
                r[15] = here + 4
                if 13 in (d, m) and op < 3:
                    if m != 13 or d in (13, 15) or op != 2:
                        raise Unknown
                    s.local = True
                    r[d] = fresh(s)
                elif op == 0:
                    r[d] = calc(s, "add", r[d], r[m])
                elif op == 1:
                    compare(r[d], r[m])
                elif op == 2:
                    r[d] = r[m]
                if op == 3 or op != 1 and d == 15:
                    jump = r[m] if op == 3 else r[15]
                    if jump != ("in", 14):
                        back = r[14]
                        if op == 3 and type(back) is int and back & 1 and back & ~1 == here + 2 or op != 3 and back == here + 2:
                            known = jump & ~1 if type(jump) is int and (jump & 1 or op != 3) else None
                            todo += [(here + 2, t) for t in after_call(s, known, deep)]
                            break
                        if type(jump) is not int or op == 3 and not jump & 1:
                            raise Unknown
            elif w >> 11 == 0b01001:
                a = (here + 4 & ~3) + (w & 0xFF) * 4
                r[w >> 8 & 7] = half(a) | half(a + 2) << 16
            elif w >> 12 == 0b0101:
                op = w >> 9 & 7
                base, off = r[m], r[w >> 6 & 7]
                if op >= 3 and (x := fixed(base, off, {4: 4, 5: 2, 6: 1}.get(op, 0))) is not None:
                    r[d] = x
                elif op >= 3:
                    r[d] = fresh(s, {5: span(0, 0xFFFF), 6: span(0, 0xFF), 3: (0, M32, -0x80, 0x7F, frozenset()), 7: (0, M32, -0x8000, 0x7FFF, frozenset())}.get(op, ANY))
            elif top == 3 or w >> 12 == 0b1000:
                n = 2 if top == 4 else 1 if w & 0x1000 else 4
                if w & 0x800 and (x := fixed(r[m], (w >> 6 & 31) * n, n)) is not None:
                    r[d] = x
                elif w & 0x800:
                    r[d] = fresh(s, span(0, 0xFFFF) if top == 4 else span(0, 0xFF) if w & 0x1000 else ANY)
            elif w >> 12 == 0b1001:
                a = r[13] + (w & 0xFF) * 4
                if w & 0x800:
                    r[w >> 8 & 7] = s.stack[a] if a in s.stack and not s.local else fresh(s)
                else:
                    s.stack[a] = r[w >> 8 & 7]
            elif w >> 12 == 0b1010:
                if w & 0x800:
                    s.local = True
                r[w >> 8 & 7] = fresh(s) if w & 0x800 else (here + 4 & ~3) + (w & 0xFF) * 4
            elif w >> 8 == 0xB0:
                r[13] += (w & 0x7F) * (-4 if w & 0x80 else 4)
            elif w >> 12 == 0b1011 and w >> 9 & 3 == 2:
                regs = [n for n in range(8) if w >> n & 1]
                if w & 0x800:
                    for n in regs + ([15] if w & 0x100 else []):
                        # the saved registers of a function with locals too: see the assumption above
                        k = s.stack.get(r[13])
                        k = k if k is not None and (not s.local or type(k) is tuple and k[0] == "in") else fresh(s)
                        r[13] += 4
                        if n == 15:
                            jump = k
                            if jump != ("in", 14):
                                raise Unknown
                        else:
                            r[n] = k
                else:
                    regs += [14] if w & 0x100 else []
                    r[13] -= 4 * len(regs)
                    for n, x in enumerate(regs):
                        s.stack[r[13] + 4 * n] = r[x]
            elif w >> 12 == 0b1100:
                b, regs = w >> 8 & 7, [n for n in range(8) if w >> n & 1]
                base = r[b]
                for n in regs if w & 0x800 else ():
                    r[n] = fresh(s)
                if not (w & 0x800 and b in regs):
                    r[b] = calc(s, "add", base, 4 * len(regs))
            elif w >> 8 == 0xDF:
                for n in (0, 1, 2, 3):
                    r[n] = fresh(s)
                s.res = s.c = s.v = None
            elif w >> 12 == 0b1101:
                cc = w >> 8 & 15
                if cc > 13:
                    raise Unknown
                visits[here] = visits.get(here, 0) + 1
                to = here + 4 + ((w & 0xFF) - ((w & 0x80) << 1)) * 2
                can = ways(s, cc)
                if visits[here] > ROUNDS:
                    s, name = forget(s, visits[here] > LOOPS)
                    can = {t for t in can if (here, name, t) not in blank}
                    blank |= {(here, name, t) for t in can}
                for taken in can:
                    seen.add(("jump" if taken and to != here + 2 else "next", here))
                    t = s.copy()
                    learn(t, cc, taken)
                    todo.append((to if taken else here + 2, t))
                break
            elif w >> 11 == 0b11100:
                to = here + 4 + ((w & 0x7FF) - ((w & 0x400) << 1)) * 2
                if to <= here:                                 # a loop without a condition at its end
                    visits[here] = visits.get(here, 0) + 1
                    if visits[here] > ROUNDS:
                        s, name = forget(s, visits[here] > LOOPS)
                        if (here, name) in blank:
                            break
                        blank.add((here, name))
                pc = to
            elif w >> 11 == 0b11110:
                x = half(pc)
                if x >> 11 != 0b11111:
                    raise Unknown
                to = here + 4 + (((w & 0x7FF) - ((w & 0x400) << 1)) << 12) + (x & 0x7FF) * 2
                seen.add(pc)
                todo += [(here + 4, t) for t in after_call(s, to, deep)]
                break
            else:
                raise Unknown
            if jump is not None:
                if jump == ("in", 14):
                    exits.append(s)
                    break
                pc = jump & ~1
    return seen, exits


@functools.cache
def reachable(entry: int) -> frozenset | None:
    """The addresses and branch outcomes some input may reach; None when the walk could not follow the code."""
    try:
        return frozenset(walk(entry, 3)[0])
    except (Unknown, RecursionError):
        return None


def dead(t: dict, want: frozenset) -> frozenset:
    """Of the goals WANT of a target of synth_calls: those that are proved unreachable."""
    entry = t.get("addr", 0)
    got = reachable(entry) if 0x08000000 <= entry < 0x08800000 else None
    return frozenset() if got is None else want - got


def main() -> None:
    import json

    import synth_calls
    targets = synth_calls._all_targets()
    names = sys.argv[1:]
    if names[:1] != ["--check"]:
        for n in names:
            if n not in targets:
                print(n, "no lifted unit")
                continue
            t = targets[n]
            gone = dead(t, synth_calls.all_goals(t))
            print(n, "not followed" if reachable(t["addr"]) is None else " ".join(sorted(hex(g) if isinstance(g, int) else f"{g[0]} {g[1]:#x}" for g in gone)) or "nothing proved")
        return
    last = {}
    with open(synth_calls.ROOT / (sys.argv[2] if len(sys.argv) > 2 else "build-snapshots-fill/results.jsonl")) as f:
        for line in f:
            r = json.loads(line)
            last[r["name"]] = r
    followed = proved = functions = wrong = 0
    for n, r in last.items():
        t = targets.get(n)
        if t is None or r.get("why") or len(r.get("missing", ())) >= 20 or r["blocks"] != len(synth_calls.all_goals(t)):
            continue
        followed += reachable(t["addr"]) is not None
        gone = {hex(g) if isinstance(g, int) else f"{g[0]} {g[1]:#x}" for g in dead(t, synth_calls.all_goals(t))}
        functions += bool(gone)
        proved += len(gone)
        if gone - set(r["missing"]):
            wrong += 1
            print("WRONG", n, sorted(gone - set(r["missing"])))
    print(f"{len(last)} functions with a record, {followed} followed; {proved} blocks and outcomes of {functions} functions proved unreachable; {wrong} functions where a stored call reaches one")


if __name__ == "__main__":
    main()
