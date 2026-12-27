#!/usr/bin/env python3
"""Entry states that take a chosen branch, for tools/synth_calls.py fill: follow one call, keep every value as an expression, solve.

follow() runs the original's THUMB code from an entry state. Each value that comes from an entry register or from memory the
call found is an expression over it (E); what a conditional branch tests, in the function and in every callee, is one too. solve() turns the
expression round: which byte of memory or which register has to hold what for the branch to go the other way, with the branches before
it on the path unchanged. That covers what guessing values one at a time does not:
  a callee's answer      an event flag bit, a random number (its state word), a field two pointers away
  two values together    the second is set for the branch, the first is repaired when that breaks an earlier branch
  a table in ROM         the index, or the pointer into the table, moves to an entry that holds the wanted value
  a jump table           the index of a block that no call enters
Nothing here is trusted: a state counts only after the original ran it in the emulator (synth_calls.trace). So BIOS calls and ARM code may be
approximate: Div is computed, the others return at once.
"""
from __future__ import annotations

import time
from collections.abc import Callable, Iterator

M32 = 0xFFFFFFFF
DEPTH = 160                 # a deeper expression (a checksum over a block) becomes the number it is
STEPS = 60000
Asg = dict                  # what to change: byte address -> value, "r3" -> value


class E:
    """A value that depends on the entry state. op(a, b); v is what it was in the call that was followed."""
    __slots__ = ("op", "a", "b", "v", "d", "n", "old")

    def __init__(self, op: str, a, b, v: int, n: int = 0, old=None):
        self.op, self.a, self.b, self.v, self.n, self.old = op, a, b, v, n, old
        self.d = 1 + max(a.d if type(a) is E else 0, b.d if type(b) is E else 0, old.d if type(old) is E else 0)


def val(x) -> int:
    return x if type(x) is int else x.v


def signed(v: int) -> int:
    return v - (1 << 32) if v >> 31 else v


def _shift(kind: str, a: int, n: int) -> int:
    if kind == "lsl":
        return a << n & M32 if n < 32 else 0
    if kind == "lsr":
        return a >> n if n < 32 else 0
    if kind == "asr":
        return signed(a) >> min(n, 31) & M32
    n &= 31
    return (a >> n | a << 32 - n) & M32


OPS: dict[str, Callable[[int, int], int]] = {
    "add": lambda a, b: a + b & M32, "sub": lambda a, b: a - b & M32, "and": lambda a, b: a & b, "or": lambda a, b: a | b,
    "xor": lambda a, b: a ^ b, "mul": lambda a, b: a * b & M32,
    "lsl": lambda a, b: _shift("lsl", a, b & 0xFF), "lsr": lambda a, b: _shift("lsr", a, b & 0xFF),
    "asr": lambda a, b: _shift("asr", a, b & 0xFF), "ror": lambda a, b: _shift("ror", a, b & 0xFF),
    "join": lambda a, b: a | b << 8 & M32,
    "sx": lambda a, b: a - (1 << b) & M32 if a >> b - 1 & 1 else a,
    "div": lambda a, b: int(abs(signed(a)) // abs(signed(b)) * (1 if (signed(a) < 0) == (signed(b) < 0) else -1)) & M32 if b else 0,
    "mod": lambda a, b: (abs(signed(a)) % abs(signed(b)) * (-1 if signed(a) < 0 else 1)) & M32 if b else 0,
}


def op(kind: str, a, b):
    v = OPS[kind](val(a), val(b))
    if type(a) is int and type(b) is int:
        return v
    if kind == "and" and (a == 0 if type(a) is int else b == 0 if type(b) is int else False):
        return 0
    if b.__class__ is int and b == 0 and kind in ("add", "sub", "or", "xor", "lsl", "lsr", "asr"):
        return a
    e = E(kind, a, b, v)
    return e if e.d < DEPTH else v


def join(low, high):
    """LOW, a byte, with HIGH above it."""
    v = val(low) | val(high) << 8 & M32
    if type(low) is int and type(high) is int:
        return v
    e = E("join", low, high, v)
    return e if e.d < DEPTH else v


class Memory:
    """The entry state's memory as synth_calls stores it, and the ROM."""

    def __init__(self, mem: bytes, rom: bytes, offset: Callable[[int], int | None]):
        self.mem, self.rom, self.offset = mem, rom, offset
        self.until = float("inf")                              # time.monotonic() at which solving stops

    def byte(self, a: int) -> int:
        if 0x08000000 <= a < 0x08000000 + len(self.rom):
            return self.rom[a - 0x08000000]
        off = self.offset(a)
        return self.mem[off] if off is not None and off < len(self.mem) else 0

    def read(self, a: int, n: int, asg: Asg | None = None) -> int:
        if asg:
            return sum((asg[a + k] if a + k in asg else self.byte(a + k)) << 8 * k for k in range(n))
        if 0x08000000 <= a < 0x08000000 + len(self.rom) - n:
            return int.from_bytes(self.rom[a - 0x08000000:a - 0x08000000 + n], "little")
        off = self.offset(a)
        return int.from_bytes(self.mem[off:off + n], "little") if off is not None else 0

    def ram(self, a: int) -> bool:
        return self.offset(a) is not None


# A condition: (cc, result, carry, overflow). carry and overflow are ("sub"|"add", a, b), ("bit", x, n) or an int.
Cond = tuple


class Event:
    """A conditional branch (cond) or a computed jump (cond None, target the expression) the call came to."""
    __slots__ = ("pc", "cond", "target", "taken")

    def __init__(self, pc: int, cond: Cond | None, target, taken: bool):
        self.pc, self.cond, self.target, self.taken = pc, cond, target, taken

    def symbolic(self) -> bool:
        if self.cond is None:
            return type(self.target) is E
        return any(type(x) is E for x in _parts(self.cond))


def _parts(cond: Cond) -> list:
    """The values COND is about, whichever of its flags the condition code reads."""
    cc, res, carry, over = cond
    out = [res] if cc not in (2, 3) else []
    if cc in (2, 3, 8, 9) and type(carry) is tuple:
        out += carry[1:]
    if cc in (6, 7) or cc >= 10:
        out += over[1:] if type(over) is tuple else []
    return out


class Eval:
    """Values under changes ASG of the entry state."""

    def __init__(self, memory: Memory, asg: Asg):
        self.m, self.asg, self.memo = memory, asg, {}

    def __call__(self, x) -> int:
        if type(x) is int:
            return x
        k = id(x)
        if k in self.memo:
            return self.memo[k]
        if x.op == "r":
            v = self.asg.get(x.a, x.v)
        elif x.op == "ld":
            a = self(x.a)
            v = self(x.old) if x.old is not None and a == val(x.a) else self.m.read(a, x.n, self.asg)
        else:
            v = OPS[x.op](self(x.a), self(x.b))
        self.memo[k] = v
        return v

    def flag(self, f, over: bool = False) -> int:
        if type(f) is int:
            return f
        a, b = self(f[1]), self(f[2])
        if f[0] == "bit":
            return a >> b & 1
        if not over:
            return int(a >= b) if f[0] == "sub" else int(a + b > M32)
        r = a - b if f[0] == "sub" else a + b
        return (a ^ r) >> 31 & ((a ^ b if f[0] == "sub" else b ^ r) >> 31) & 1

    def cond(self, c: Cond) -> bool:
        cc, res, carry, over = c
        k = cc >> 1
        r = self(res) if k != 1 else 0
        if k == 0:
            t = r == 0
        elif k == 1:
            t = bool(self.flag(carry))
        elif k == 2:
            t = bool(r >> 31)
        elif k == 3:
            t = bool(self.flag(over, True))
        elif k == 4:
            t = bool(self.flag(carry)) and r != 0
        elif k == 5:
            t = r >> 31 == self.flag(over, True)
        else:
            t = r != 0 and r >> 31 == self.flag(over, True)
        return t != bool(cc & 1)


def follow(hdr: list[int], mem: bytes, rom: bytes, offset: Callable[[int], int | None], stop: int, steps: int = STEPS) -> tuple[list[Event], bool]:
    """The conditional branches and computed jumps of the call from this entry state until it returns to STOP; False when it did not get there."""
    m = Memory(mem, rom, offset)
    now = bytearray(mem)
    wrote: dict[int, tuple] = {}                              # byte address -> (value, where the store began, its size)
    R: list = [E("r", f"r{k}", 0, hdr[2 + k]) if k != 10 else hdr[12] for k in range(13)] + [hdr[15], hdr[16], hdr[17]]
    res: object = 0 if hdr[18] >> 30 & 1 else hdr[18] & 0x80000000 | 1
    C: object = hdr[18] >> 29 & 1
    V: object = hdr[18] >> 28 & 1
    events: list[Event] = []

    def load(addr, n: int):
        a = val(addr) & ~(n - 1)
        if type(addr) is E and a != addr.v:
            addr = a
        w = wrote.get(a)
        old = None
        if w is not None and w[1:] == (a, n):
            old = w[0]
        elif any(a + k in wrote for k in range(n)):            # put together from other stores (a word copied byte by byte)
            old = 0
            for k in range(n - 1, -1, -1):
                if a + k in wrote:
                    x, base, size = wrote[a + k]
                    part = op("and", op("lsr", x, 8 * (a + k - base)), 0xFF) if size > 1 else x
                else:
                    part = E("ld", a + k, 0, m.read(a + k, 1), 1) if m.ram(a + k) else m.read(a + k, 1)
                old = join(part, old)
        if type(addr) is int:
            if old is not None:
                return old
            return E("ld", a, 0, m.read(a, n), n) if m.ram(a) else m.read(a, n)
        e = E("ld", addr, 0, val(old) if old is not None else m.read(a, n), n, old)
        return e if e.d < DEPTH else e.v

    def store(addr, x, n: int) -> None:
        a = val(addr) & ~(n - 1)
        off = offset(a)
        if off is None or off + n > len(now):
            return
        x = op("and", x, (1 << 8 * n) - 1) if n < 4 else x
        now[off:off + n] = val(x).to_bytes(n, "little")
        for k in range(n):
            wrote[a + k] = (x, a, n)

    def compare(a, b):
        nonlocal res, C, V
        res, C, V = op("sub", a, b), ("sub", a, b), ("sub", a, b)
        return res

    def plus(a, b):
        nonlocal res, C, V
        res, C, V = op("add", a, b), ("add", a, b), ("add", a, b)
        return res

    def shift(kind: str, a, n: int):
        nonlocal res, C
        if n:
            at = {"lsl": 32 - n, "lsr": n - 1, "asr": min(n, 32) - 1, "ror": (n - 1) & 31}[kind]
            C = ("bit", a, at) if 0 <= at < 32 else 0
        res = op(kind, a, n)
        return res

    pc = hdr[17] & ~1
    for _ in range(steps):
        if pc == stop & ~1:
            return events, True
        if 0x08000000 <= pc < 0x08000000 + len(rom) - 2:
            w = rom[pc - 0x08000000] | rom[pc - 0x07FFFFFF] << 8
        elif (off := offset(pc)) is not None:
            w = now[off] | now[off + 1] << 8
        else:
            return events, False
        here, pc = pc, pc + 2
        top, d, s = w >> 13, w & 7, w >> 3 & 7
        jump = None                                            # a computed jump: the new pc
        if top == 0:
            kind = w >> 11 & 3
            if kind < 3:
                n = w >> 6 & 31
                if n == 0 and kind:
                    n = 32
                R[d] = shift(("lsl", "lsr", "asr")[kind], R[s], n)
            else:
                b = w >> 6 & 7
                b = b if w & 0x400 else R[b]
                R[d] = compare(R[s], b) if w & 0x200 else plus(R[s], b)
        elif top == 1:
            d, k = w >> 8 & 7, w & 0xFF
            kind = w >> 11 & 3
            if kind == 0:
                R[d] = res = k
            elif kind == 1:
                compare(R[d], k)
            else:
                R[d] = plus(R[d], k) if kind == 2 else compare(R[d], k)
        elif w >> 10 == 0b010000:
            k, a, b = w >> 6 & 15, R[d], R[s]
            if k in (2, 3, 4, 7):
                R[d] = shift({2: "lsl", 3: "lsr", 4: "asr", 7: "ror"}[k], op("or", a, 0), val(b) & 0xFF) if type(b) is int else op({2: "lsl", 3: "lsr", 4: "asr", 7: "ror"}[k], a, op("and", b, 0xFF))
                res = R[d]
            elif k in (5, 6):                                  # adc, sbc: the carry as it was
                c = Eval(m, {}).flag(C)
                R[d] = res = op("add", op("add", a, b), c) if k == 5 else op("sub", op("sub", a, b), 1 - c)
                x, y = val(a), val(b)
                C = int(x + y + c > M32) if k == 5 else int(x >= y + 1 - c)
            elif k == 9:
                R[d] = compare(0, b)
            elif k == 10:
                compare(a, b)
            elif k == 11:
                plus(a, b)
            elif k == 15:
                R[d] = res = op("xor", b, M32)
            elif k == 14:
                R[d] = res = op("and", a, op("xor", b, M32))
            else:
                res = op({0: "and", 1: "xor", 8: "and", 12: "or", 13: "mul"}[k], a, b)
                if k != 8:
                    R[d] = res
        elif w >> 10 == 0b010001:
            k, d, s = w >> 8 & 3, d | w >> 4 & 8, w >> 3 & 15
            R[15] = here + 4
            if k == 0:
                x = op("add", R[d], R[s])
                R[d] = x
                jump = x if d == 15 else None
            elif k == 1:
                compare(R[d], R[s])
            elif k == 2:
                R[d] = R[s]
                jump = R[s] if d == 15 else None
            else:
                jump = R[s]
                if not val(jump) & 1:                          # ARM code: as if it returned at once
                    if s == 14:
                        return events, False
                    jump = R[14]
            if jump is not None and k != 3:
                jump = op("or", jump, 1)
        elif w >> 11 == 0b01001:
            R[w >> 8 & 7] = load((here + 4 & ~3) + (w & 0xFF) * 4, 4)
        elif w >> 12 == 0b0101:
            a, k = op("add", R[s], R[w >> 6 & 7]), w >> 9 & 7
            if k < 3:
                store(a, R[d], (4, 2, 1)[k])
            elif k in (3, 7):
                R[d] = op("sx", load(a, 1 if k == 3 else 2), 8 if k == 3 else 16)
            else:
                R[d] = load(a, {4: 4, 5: 2, 6: 1}[k])
        elif top == 3 or w >> 12 == 0b1000:
            n = 2 if top == 4 else 1 if w & 0x1000 else 4
            a = op("add", R[s], (w >> 6 & 31) * n)
            if w & 0x800:
                R[d] = load(a, n)
            else:
                store(a, R[d], n)
        elif w >> 12 == 0b1001:
            a = R[13] + (w & 0xFF) * 4
            if w & 0x800:
                R[w >> 8 & 7] = load(a, 4)
            else:
                store(a, R[w >> 8 & 7], 4)
        elif w >> 12 == 0b1010:
            R[w >> 8 & 7] = (R[13] if w & 0x800 else here + 4 & ~3) + (w & 0xFF) * 4
        elif w >> 8 == 0xB0:
            R[13] += (w & 0x7F) * (-4 if w & 0x80 else 4)
        elif w >> 12 == 0b1011:
            regs = [r for r in range(8) if w >> r & 1]
            if w & 0x800:
                for r in regs + ([15] if w & 0x100 else []):
                    x = load(R[13], 4)
                    R[13] += 4
                    if r == 15:
                        jump = op("or", x, 1)
                    else:
                        R[r] = x
            else:
                regs += [14] if w & 0x100 else []
                R[13] -= 4 * len(regs)
                for k, r in enumerate(regs):
                    store(R[13] + 4 * k, R[r], 4)
        elif w >> 12 == 0b1100:
            b = w >> 8 & 7
            regs = [r for r in range(8) if w >> r & 1]
            base = R[b]
            for k, r in enumerate(regs):
                if w & 0x800:
                    R[r] = load(op("add", base, 4 * k), 4)
                else:
                    store(op("add", base, 4 * k), R[r], 4)
            if not (w & 0x800 and b in regs):
                R[b] = op("add", base, 4 * len(regs))
        elif w >> 8 == 0xDF:
            if w & 0xFF == 6 and val(R[1]):
                a, b = R[0], R[1]
                R[0], R[1] = op("div", a, b), op("mod", a, b)
                R[3] = op("sub", op("xor", R[0], s_ := op("asr", R[0], 31)), s_)
        elif w >> 12 == 0b1101:
            cond = (w >> 8 & 15, res, C, V)
            taken = Eval(m, {}).cond(cond)
            events.append(Event(here, cond, None, taken))
            if taken:
                pc = here + 4 + ((w & 0xFF) - ((w & 0x80) << 1)) * 2
        elif w >> 11 == 0b11100:
            pc = here + 4 + ((w & 0x7FF) - ((w & 0x400) << 1)) * 2
        elif w >> 11 == 0b11110:
            R[14] = here + 4 + (((w & 0x7FF) - ((w & 0x400) << 1)) << 12)
        elif w >> 11 == 0b11111:
            pc, R[14] = R[14] + (w & 0x7FF) * 2 & M32, pc | 1
        else:
            return events, False
        if jump is not None:
            if type(jump) is E:
                events.append(Event(here, None, jump, True))
            pc = val(jump) & ~1
    return events, False


# ── turning an expression round ───────────────────────────────────────────────────────────────────────────

def invert(e, want: int, ev: Eval, room: int = 8) -> Iterator[Asg]:
    """Changes of the entry state that could make E equal WANT (the caller checks them)."""
    want &= M32
    if time.monotonic() > ev.m.until:
        return
    if type(e) is int:
        if e == want:
            yield {}
        return
    if ev(e) == want:
        yield {}
        return
    if e.op == "r":
        yield {e.a: want}
        return
    if e.op == "ld":
        if want >> 8 * e.n:
            return
        a, m = ev(e.a), ev.m
        if e.old is not None and a == val(e.a):
            yield from invert(e.old, want, ev, room)
        elif m.ram(a):
            yield {a + k: want >> 8 * k & 0xFF for k in range(e.n)}
        if type(e.a) is E and room > 1:                        # another entry of the table
            for d in _places(m, a, e.n, want, ev.asg):
                yield from invert(e.a, d, ev, room // 2)
        return
    a, b, k = e.a, e.b, e.op
    if k == "join":
        for _n, low in zip(range(3), invert(a, want & 0xFF, ev, room)):
            for _m, high in zip(range(3), invert(b, want >> 8, ev, room)):
                yield {**low, **high}
        return
    x, y = ev(a), ev(b)
    if type(a) is E:
        if k in ("add", "sub", "xor"):
            yield from invert(a, {"add": want - y, "sub": want + y, "xor": want ^ y}[k], ev, room)
        elif k == "and":
            if not want & ~y:
                yield from invert(a, x & ~y | want, ev, room)
        elif k == "or":
            if not y & ~want:
                yield from invert(a, want & ~y, ev, room)
                yield from invert(a, want, ev, room)
        elif k == "lsl":
            if y < 32 and not want & (1 << y) - 1:
                yield from invert(a, want >> y | (x >> 32 - y << 32 - y if y else 0), ev, room)
                yield from invert(a, want >> y, ev, room)
        elif k in ("lsr", "asr"):
            if y < 32:
                yield from invert(a, want << y & M32 | x & (1 << y) - 1, ev, room)
                yield from invert(a, want << y & M32, ev, room)
        elif k == "ror":
            yield from invert(a, _shift("ror", want, 32 - (y & 31)), ev, room)
        elif k == "sx":
            yield from invert(a, want & (1 << e.b) - 1, ev, room)
        elif k == "mul" and y and want % y == 0:
            yield from invert(a, want // y, ev, room)
        elif k == "div" and y:
            yield from invert(a, want * y, ev, room)
        elif k == "mod" and want < y:
            yield from invert(a, x - x % y + want, ev, room)
            yield from invert(a, want, ev, room)
    if type(b) is E:
        if k in ("add", "sub", "xor"):
            yield from invert(b, {"add": want - x, "sub": x - want, "xor": want ^ x}[k], ev, room)
        elif k == "and":
            if not want & ~x:
                yield from invert(b, y & ~x | want, ev, room)
        elif k == "or":
            if not x & ~want:
                yield from invert(b, want & ~x, ev, room)
        elif k == "mul" and x and want % x == 0:
            yield from invert(b, want // x, ev, room)
        elif k in ("lsl", "lsr"):
            for n in range(32):
                if OPS[k](x, n) == want:
                    yield from invert(b, n, ev, room // 2)
                    break


def _places(m: Memory, a: int, n: int, want: int, asg: Asg) -> list[int]:
    """Addresses near A that hold WANT, the nearest first: some a whole number of 16, 12 and 4 bytes away (a field of another entry), some just anywhere."""
    out: list[int] = []
    for step, most in ((16, 2), (12, 2), (4, 2), (n, 2)):
        found = 0
        for d in range(1, 400):
            for x in (a + d * step, a - d * step):
                if found < most and x not in out and (m.ram(x) or 0x08000000 <= x < 0x08800000) and m.read(x, n, asg) == want:
                    out.append(x)
                    found += 1
            if found >= most:
                break
    return out


BITS = [1 << k for k in range(32)]


def flips(ev: Eval, cond: Cond, want: bool) -> Iterator[Asg]:
    """Changes that make COND come out as WANT."""
    cc, res, carry, over = cond
    seen: set = set()

    def fresh(got: Iterator[Asg]) -> Iterator[Asg]:
        for g in got:
            key = tuple(sorted(g.items(), key=str))
            if g and key not in seen:
                seen.add(key)
                if Eval(ev.m, {**ev.asg, **g}).cond(cond) == want:
                    yield g

    pair = next((f for f in (over, carry) if type(f) is tuple and f[0] != "bit" and cc not in (0, 1, 4, 5)), None)
    if type(carry) is tuple and carry[0] == "bit" and cc in (2, 3, 8, 9):
        yield from fresh(invert(carry[1], ev(carry[1]) ^ 1 << carry[2], ev))
    if pair:
        for one, other, sign in ((pair[1], pair[2], 1), (pair[2], pair[1], -1)):
            o = ev(other) if pair[0] == "sub" else -ev(other)
            for t in (o, o + sign, o - sign, o + 2 * sign, 0, 1, o + 16 * sign, o - 16 * sign, 0xFF, 0x7FFF, 0xFFFF, 0x7FFFFFFF, 0x80000000, M32):
                yield from fresh(invert(one, t, ev))
    for t in (0, 1, M32, 0xFF, ev(res) ^ 1, *BITS):
        yield from fresh(invert(res, t, ev))


def leaves(x, out: set, seen: set) -> None:
    """The bytes and registers of the entry state that X reads."""
    if type(x) is int or id(x) in seen:
        return
    seen.add(id(x))
    if x.op == "r":
        out.add(x.a)
    elif x.op == "ld":
        leaves(x.a, out, seen)
        if x.old is not None:
            leaves(x.old, out, seen)
        else:
            out.update(range(val(x.a), val(x.a) + x.n))
    else:
        leaves(x.a, out, seen)
        leaves(x.b, out, seen)


def reads(e: Event) -> set:
    out: set = set()
    seen: set = set()
    for x in _parts(e.cond) if e.cond is not None else [e.target]:
        leaves(x, out, seen)
    return out


def units(x, out: dict, seen: set) -> None:
    """What X reads of the entry state as it was loaded: a register, or (address, size)."""
    if type(x) is int or id(x) in seen:
        return
    seen.add(id(x))
    if x.op == "r":
        out[x.a] = None
    elif x.op == "ld":
        units(x.a, out, seen)
        if x.old is not None:
            units(x.old, out, seen)
        elif type(x.a) is int:
            out[(x.a, x.n)] = None
    else:
        units(x.a, out, seen)
        units(x.b, out, seen)


def counted(m: Memory, e: Event, want: bool) -> Iterator[Asg]:
    """The branch tests an entry of a table (a chip's attribute bits): each small number as the index, a few of those that lead there."""
    found: dict = {}
    seen: set = set()
    for x in _parts(e.cond):
        units(x, found, seen)
    for u in list(found)[:8]:
        here = 0
        for n in range(512 if type(u) is str or u[1] > 1 else 256):
            g = {u: n} if type(u) is str else {u[0] + k: n >> 8 * k & 0xFF for k in range(u[1])}
            if Eval(m, g).cond(e.cond) == want:
                yield g
                here += 1
                if here >= 3:
                    break


def scan(m: Memory, e: Event, want: bool, rng) -> Iterator[Asg]:
    """When turning round fails (a random number is mixed bits): other values of the few bytes the branch reads."""
    where = sorted(reads(e), key=str)
    if not where or len(where) > 12:
        return
    found = 0
    for n in range(1200):
        some = where if n % 3 else [rng.choice(where)]
        g = {w: rng.randrange(1 << 32) if type(w) is str else rng.randrange(256) for w in some}
        if Eval(m, g).cond(e.cond) == want:
            yield g
            found += 1
            if found >= 4:
                return


class Path:
    """One followed call, and the changes of its entry state that send it elsewhere."""

    def __init__(self, state: tuple[list[int], bytes], rom: bytes, offset: Callable[[int], int | None], stop: int, rng, until: float = float("inf")):
        self.hdr, self.mem = state
        self.m, self.rng, self.offset = Memory(self.mem, rom, offset), rng, offset
        self.m.until = until
        self.events, self.returned = follow(self.hdr, self.mem, rom, offset, stop)
        self._reads: dict[int, set] = {}

    def before(self, at: int) -> list[Event]:
        """The branches up to event AT that depend on the entry state."""
        return [e for e in self.events[:at] if e.cond is not None and e.symbolic()]

    def touched(self, e: Event) -> set:
        if id(e) not in self._reads:
            self._reads[id(e)] = reads(e)
        return self._reads[id(e)]

    def broken(self, asg: Asg, earlier: list[Event]) -> Event | None:
        """The first earlier branch that goes another way under ASG."""
        ev = Eval(self.m, asg)
        keys = set(asg)
        return next((e for e in earlier if self.touched(e) & keys and ev.cond(e.cond) != e.taken), None)

    def solve(self, at: int, goal: int | None = None, most: int = 4) -> list[Asg]:
        """Changes for which event AT goes the other way (a branch) or to GOAL (a computed jump): first those that keep every earlier branch."""
        e, earlier = self.events[at], self.before(at)
        whole, partly = [], []
        first: Iterator[Asg] = invert(e.target, goal | 1, Eval(self.m, {})) if e.cond is None else flips(Eval(self.m, {}), e.cond, not e.taken)
        tried = 0
        for g in first:
            tried += 1
            if tried > 60 or len(whole) >= most:
                break
            raw = dict(g)
            if self.repair(g, e, goal, earlier, 4):
                whole.append(g)
            if raw != g or not whole:                          # an earlier branch may go another way and still lead here
                partly.append(raw)
        if not whole and e.cond is not None:
            for g in (*counted(self.m, e, not e.taken), *scan(self.m, e, not e.taken, self.rng)):
                (whole if self.repair(g, e, goal, earlier, 2) else partly).append(g)
        return whole[:most] + partly[:most]

    def repair(self, g: Asg, e: Event, goal: int | None, earlier: list[Event], room: int) -> bool:
        """Change G (in place) until every earlier branch goes as before and E still as wanted."""
        fixed: set = set(g)
        for _ in range(room):
            if time.monotonic() > self.m.until:
                return False
            b = self.broken(g, earlier)
            if b is None:
                return True
            for more in flips(Eval(self.m, g), b.cond, b.taken):
                if not set(more) & fixed or self.holds({**g, **more}, e, goal):
                    g.update(more)
                    fixed |= set(more)
                    break
            else:
                return False
        return self.broken(g, earlier) is None

    def holds(self, asg: Asg, e: Event, goal: int | None) -> bool:
        ev = Eval(self.m, asg)
        return ev.cond(e.cond) != e.taken if e.cond is not None else ev(e.target) | 1 == (goal or 0) | 1

    def state(self, asg: Asg) -> tuple[list[int], bytearray]:
        hdr, mem = list(self.hdr), bytearray(self.mem)
        for k, v in asg.items():
            if type(k) is str:
                hdr[2 + int(k[1:])] = v
            elif (off := self.offset(k)) is not None and off < len(mem):
                mem[off] = v
        return hdr, mem


def goal_events(path: Path, missing: set, blocks: set[int]) -> list[tuple[int, int | None]]:
    """The events of PATH where a goal is missing: (event, block to jump to or None), the last visits first."""
    out: list[tuple[int, int | None]] = []
    count: dict[int, int] = {}
    for k in range(len(path.events) - 1, -1, -1):
        e = path.events[k]
        if e.cond is None:
            if e.target.v & ~1 in blocks:                      # a jump table of the function itself
                out += [(k, b) for b in sorted(x for x in missing if type(x) is int)]
        elif ("next" if e.taken else "jump", e.pc) in missing and count.get(e.pc, 0) < 24:
            count[e.pc] = count.get(e.pc, 0) + 1
            out.append((k, None))
    return out

