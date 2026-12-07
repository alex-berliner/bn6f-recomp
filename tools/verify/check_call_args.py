#!/usr/bin/env python3
"""Sweep for "a call_* wrapper argument is not the value the asm has in that register at the call".

Bug class of c20d9d18: beast_transformation_ai_step called
`call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x2C, alliance)`; the wrapper's second parameter is
r5 and the callee reads `[r5+oBattleObject_Alliance]`, but at the asm call site r5 is still the battle
object, not its alliance byte.

Asm side: each Thumb function is run forward with symbolic register values (and sp-relative stack slots,
so push/pop and spills round-trip; lr too, so `pop {r0}; bx r0` is a return): a constant (`mov #imm`,
`ldr =X`, a pool word, movflag), an entry register of the function, a memory load `[base+off]` of some
width, the value a call left (`ret(CALLEE).rN`), or add/sub/shift/mask/mul of those (sums and shifts are
normalised, so `x + x`, `lsl x, #1` and `2 * x` compare equal). Values that differ on two paths into a block
are unknown. A branch into another function's code, or falling off the end, continues there. At every
`bl X`, tail `b X` and `mov lr, pc; bx rN` whose target resolves to a known address, the state is recorded
as a call site of X; a `mov lr, pc; bx rN` whose rN was loaded from a jump table (`[table + index]`) is a
call site of every function in that table. What a call does to the registers is summarised from the callee's own asm the same
way: the registers that are not their entry value at some return (`writes`) and the registers it reads
while they still hold their entry value, through its callees (`reads`; a store or a `mov` copy counts as
a read, push does not). A callee of the function that the C has no wrapper for (reimplemented inline) is
run too, from the caller's state at that call (depth 2), so its call sites are in the caller's terms.

C side: every `call_W(...)` whose wrapper body is `RN = rN; ... GUEST_CALL(X)` (registers from the
parameter names, plus constants the wrapper body stores itself), and every direct `GUEST_CALL(X)` in a
function body (registers: the ones X reads). Each argument is evaluated symbolically in the same terms:
literals and bn6f_syms.h / bn6f_equates.h / file-local #define and enum names are constants, LD8/LD16/LD32/
LDS8/LDS16 are loads, `x.rN` of `x = call_W2(...)` is ret(callee of W2).rN (or, when the callee leaves rN
alone, the value the wrapper put there), a local is the assignment that reaches the use (textual: the last
one in an enclosing block, joined with conditional ones after it), a parameter of a static helper is the
argument at the helper's call sites (each call chain up to the `Next` adapters is a separate context; a
helper only referenced from a function-pointer table is rooted at the asm table entry, with unknown
parameters). The global registers RN are tracked through calls: a wrapper call sets its parameter
registers and then the ones its callee writes, a GUEST_CALL the ones its callee writes, any other call
(helpers, functions in other files) makes them unknown; RN at the start of a `Next` adapter is the entry
register, at the start of a helper it is the caller's RN at the call; after a call of a helper in the same
file it is the helper's RN at its returns (all equal, or unknown), and a typed helper's result is its
`return` expression evaluated the same way. Assignments also count in their compound forms (`x += e`,
`x++`, `&x` passed somewhere is an unknown write). Reaching is textual but knows: an assignment in another
`case` arm, in the `if` arm of a braceless if/else, in a `return` statement or in a block that returns
does not reach; an assignment later in an enclosing loop makes the value unknown. Narrow C types are
modelled (`(u8)`/`(u16)` masks, `(s8)`/`(s16)`/LDS8/LDS16 and `ldrsb`/`ldrsh` sign-extend, locals and
parameters declared u8/u16/s8/s16 are narrowed) and `>>` is asr on a signed operand, lsr otherwise.

Each C call is matched to the call site of the same callee, among the asm functions of its context roots,
that agrees on the most registers (ties: the one in the same order). Reported per register:
  MISMATCH  both sides resolved and different (constant vs constant, or load / entry / result shapes)
Unresolved registers (either side unknown) are counted, not reported (`--unresolved` lists them,
`--reasons` counts them by why the C value is unknown). C calls
with no asm call site of that callee in reach are "unchecked" (`--unchecked` lists them). `reads=no` means
the callee never reads that register: latent at most. False positives are expected (memory written
between two loads of the same field, braceless if/else, equivalent arithmetic the normaliser does not
know); the verdicts are manual (docs/reviews/call-args-sweep.md).

usage: tools/verify/check_call_args.py [ASM_DIR] [--unchecked] [--unresolved] [--reasons] [--verbose]
"""
from __future__ import annotations

import glob
import os
import re
import sys
from typing import Union

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))   # tools/
import funcindex  # noqa: E402
import asmparse  # noqa: E402
import check_live_regs as clr  # noqa: E402

M32 = 0xFFFFFFFF
TRACK = [f"r{i}" for i in range(13)]
COND = clr.COND
CALL_CLOBBER = ("r0", "r1", "r2", "r3", "r12")

# A value: ("c", n) constant, ("e", "rN") entry register, ("m", width, addr) load, ("ret", callee, "rN"),
# ("+", a, b) / ("op", name, a, b), ("sp", off) a stack address, ("sym", name) an unresolved name. None = unknown.
Val = Union[tuple, None]


# ── constants (bn6f names) ─────────────────────────────────────────────────────────────────────

CONSTS: dict[str, int] = {}
ADDR_NAMES: dict[int, str] = {}


def load_consts() -> None:
    inc = os.path.join(funcindex.ROOT, "cport", "include")
    for h in ("bn6f_equates.h", "bn6f_syms.h"):
        path = os.path.join(inc, h)
        if not os.path.exists(path):
            continue
        with open(path, encoding="utf-8", errors="replace") as fh:
            for m in re.finditer(r"^#define\s+(\w+)\s+\(?(-?0x[0-9A-Fa-f]+|-?\d+)[uU]?\)?\s*$", fh.read(), re.M):
                v = int(m.group(2), 0) & M32
                CONSTS[m.group(1)] = v
                if m.group(1).startswith("A_"):
                    CONSTS.setdefault(m.group(1)[2:], v)
                    ADDR_NAMES.setdefault(v & ~1, m.group(1)[2:])


SAFE = re.compile(r"^[0-9a-fA-FxX+\-*/<>&|~() ]*$")


def eval_const(text: str, extra: dict[str, int] | None = None) -> int | None:
    t = text.strip().lstrip("#").strip()
    if not t:
        return None

    def sub(m: re.Match[str]) -> str:
        n = m.group(0)
        if re.fullmatch(r"0[xX][0-9a-fA-F]+|\d+", n):
            return n
        if extra and n in extra:
            return str(extra[n])
        if n in CONSTS:
            return str(CONSTS[n])
        raise KeyError(n)
    try:
        t2 = re.sub(r"\b0[xX][0-9a-fA-F]+[uU]?\b|\b\d+[uU]?\b|\b[A-Za-z_]\w*\b",
                    lambda m: sub(re.match(r"0[xX][0-9a-fA-F]+|\d+|\w+", m.group(0))), t)  # type: ignore[arg-type]
    except KeyError:
        return None
    if not SAFE.match(t2):
        return None
    try:
        return int(eval(t2.replace("/", "//"), {"__builtins__": {}}, {})) & M32  # noqa: S307 (digits/operators only)
    except Exception:
        return None


# ── value algebra ─────────────────────────────────────────────────────────────────────────────

def C(n: int) -> Val:
    return ("c", n & M32)


def terms(v: tuple) -> list[tuple]:
    return list(v[1:]) if v[0] == "+" else [v]


def add(a: Val, b: Val) -> Val:
    """a + b as a flat sum: non-constant terms sorted, one constant last; x + x = x << 1."""
    if a is None or b is None:
        return None
    if a[0] == "sp" or b[0] == "sp":
        sp_, other = (a, b) if a[0] == "sp" else (b, a)
        return ("sp", (sp_[1] + other[1]) & M32) if other[0] == "c" else None
    k = 0
    ts: list[tuple] = []
    for t in terms(a) + terms(b):
        if t[0] == "c":
            k += t[1]
        else:
            ts.append(t)
    k &= M32
    # collect coefficients per base: x, mul(c, x), neg(x) -> c*x  (shifts are mul by a power of two)
    coef: dict[tuple, int] = {}
    order: list[tuple] = []
    for t in ts:
        c = 1
        if t[0] == "op" and t[1] == "neg":
            c, t = -1, t[2]
            if t[0] == "op" and t[1] == "mul" and t[2][0] == "c":
                c, t = -t[2][1], t[3]
        elif t[0] == "op" and t[1] == "mul" and t[2][0] == "c":
            c, t = t[2][1], t[3]
        if t not in coef:
            order.append(t)
            coef[t] = 0
        coef[t] = (coef[t] + c) & M32
    out: list[tuple] = []
    for t in order:
        c = coef[t]
        if c == 0:
            continue
        if c == 1:
            out.append(t)
        elif c == M32:
            out.append(("op", "neg", t, None))
        else:
            out.append(("op", "mul", C(c), t))
    out.sort(key=repr)
    if not out:
        return C(k)
    if k:
        out.append(C(k))
    if len(out) == 1:
        return out[0]
    return ("+",) + tuple(out)


def neg(a: Val) -> Val:
    if a is None:
        return None
    if a[0] == "c":
        return C(-a[1])
    if a[0] == "+":
        acc: Val = C(0)
        for t in a[1:]:
            acc = add(acc, neg(t))
        return acc
    if a[0] == "op" and a[1] == "neg":
        return a[2]
    if a[0] == "op" and a[1] == "mul" and a[2][0] == "c":
        return op("mul", C(-a[2][1]), a[3])
    return ("op", "neg", a, None)


def op(name: str, a: Val, b: Val) -> Val:
    if a is None or b is None:
        return None
    if a[0] == "c" and b[0] == "c":
        x, y = a[1], b[1]
        sx = x - (1 << 32) if x & 0x80000000 else x
        f = {"lsl": lambda: x << (y & 0xFF) if y < 32 else 0, "lsr": lambda: x >> y if y < 32 else 0,
             "asr": lambda: sx >> min(y, 31), "and": lambda: x & y, "orr": lambda: x | y, "eor": lambda: x ^ y,
             "bic": lambda: x & ~y, "mul": lambda: x * y,
             "sext": lambda: ((x & ((1 << y) - 1)) ^ (1 << (y - 1))) - (1 << (y - 1)) if 0 < y < 32 else x}
        if name in f:
            return C(f[name]())
    if name == "sext":                          # sign-extend the low B bits
        if b[1] >= 32:
            return a
        if a[0] == "m" and a[1] == str(b[1]):
            return ("m", f"s{b[1]}", a[2])
        if a[0] == "m" and a[1] == f"s{b[1]}":
            return a
        return ("op", "sext", a, b)
    if name in ("lsl", "lsr", "asr") and b == ("c", 0):
        return a
    if name == "asr" and b[0] == "c" and 0 < b[1] < 32 and a[0] == "op" and a[1] == "mul" and a[2] == C(1 << b[1]):
        return op("sext", a[3], C(32 - b[1]))                  # lsl #k; asr #k = sign-extend
    if name == "lsl" and b[0] == "c" and b[1] < 32:
        return op("mul", C(1 << b[1]), a)
    if name == "lsr" and b[0] == "c" and b[1] < 32 and a[0] == "op" and a[1] == "mul" and a[2][0] == "c" \
            and a[2][1] and a[2][1] & (a[2][1] - 1) == 0 and a[2][1].bit_length() - 1 >= b[1]:
        sa = a[2][1].bit_length() - 1                          # lsl #a; lsr #b (a >= b) = mask, then lsl #(a-b)
        return op("mul", C(1 << (sa - b[1])), op("and", a[3], C((1 << (32 - sa)) - 1)))
    if name == "and" and b[0] == "c" and a[0] == "m":
        a, b = b, a
    if name == "and" and a[0] == "c" and b[0] == "m" and b[1].startswith("s") and not a[1] >> int(b[1][1:]):
        b = ("m", b[1][1:], b[2])                              # masked to the load width: sign bits gone
    if name == "and" and a[0] == "c" and b[0] == "m" and b[1].isdigit() \
            and (a[1] & ((1 << int(b[1])) - 1)) == (1 << int(b[1])) - 1:
        return b                                               # mask wider than the load
    if name == "and" and a[0] == "c" and b[0] == "m" and b[1].isdigit() and int(b[1]) < 32 and a[1] >> int(b[1]):
        return op("and", C(a[1] & ((1 << int(b[1])) - 1)), b)  # bits above the load are 0 anyway
    if name == "bic" and b[0] == "c":
        return op("and", a, C(~b[1]))
    if name in ("and", "orr", "eor", "mul"):
        a, b = sorted((a, b), key=repr)
        if a[0] != "c" and b[0] == "c":
            a, b = b, a
        if a[0] == "c":                        # constant first
            k = a[1]
            if name in ("orr", "eor") and k == 0 or name == "and" and k == M32 or name == "mul" and k == 1:
                return b
            if name == "mul" and k and k & (k - 1) == 0 and b[0] == "op" and b[1] in ("lsr", "asr") \
                    and b[3] == C(k.bit_length() - 1):
                return op("and", b[2], C(~(k - 1)))             # lsr #k; lsl #k = clear the low bits
            if name == "mul" and b[0] == "op" and b[1] == "mul" and b[2][0] == "c":
                return op("mul", C(k * b[2][1]), b[3])
            if name == "mul" and b[0] == "+":
                acc: Val = C(0)
                for t in b[1:]:
                    acc = add(acc, op("mul", C(k), t))
                return acc
            if name == "and" and k == 0 or name == "mul" and k == 0:
                return C(0)
            if b[0] == "op" and b[1] == name and b[2][0] == "c" and name in ("and", "orr", "eor"):
                f2 = {"and": lambda x, y: x & y, "orr": lambda x, y: x | y, "eor": lambda x, y: x ^ y}[name]
                return op(name, C(f2(k, b[2][1])), b[3])
    return ("op", name, a, b)


def load(width: str, addr: Val) -> Val:
    if addr is None:
        return None
    return ("m", width, addr)


def show(v: Val) -> str:
    if v is None:
        return "?"
    k = v[0]
    if k == "c":
        n = v[1]
        name = ADDR_NAMES.get(n & ~1) if n >= 0x02000000 else None
        return f"{n:#x}" + (f"({name})" if name else "")
    if k == "e":
        return f"entry {v[1]}"
    if k == "m":
        return f"[{show(v[2])}].{ {'8': 'b', '16': 'h', '32': 'w'}.get(v[1], v[1]) }"
    if k == "ret":
        return f"ret({v[1]}).{v[2]}"
    if k == "+":
        return "+".join(show(t) for t in v[1:])
    if k == "op":
        return f"{v[1]}({show(v[2])}{', ' + show(v[3]) if v[3] is not None else ''})"
    if k == "sp":
        return f"sp+{v[1]:#x}"
    if k == "sym":
        return v[1]
    return repr(v)


# ── asm side ──────────────────────────────────────────────────────────────────────────────────

WORDS: dict[str, str] = {}
TABLES: dict[str, list[str]] = {}      # label -> every .word after it (jump tables)
ARM: set[str] = set()


def scan_asm_extra(asm_dir: str) -> None:
    """Pool words (`label:` then `.word X`) and the ARM-mode functions."""
    for path in sorted(glob.glob(os.path.join(asm_dir, "*.s"))):
        last: str | None = None
        arm_pending = False
        with open(path, encoding="utf-8", errors="replace") as fh:
            for raw in fh:
                line = raw.split("//")[0].strip()
                if not line:
                    continue
                if re.match(r"arm_func_start\b", line):
                    arm_pending = True
                    continue
                if re.match(r"thumb_(?:func|local)_start\b", line):
                    arm_pending = False
                    continue
                m = re.match(r"^(\w+):\s*(.*)$", line)
                if m:
                    last = m.group(1)
                    if arm_pending:
                        ARM.add(last)
                        arm_pending = False
                    line = m.group(2).strip()
                    if not line:
                        continue
                w = re.match(r"\.word\s+(.+)$", line)
                if w and last is not None:
                    WORDS.setdefault(last, w.group(1).split(",")[0].strip())
                    TABLES.setdefault(last, []).extend(x.strip() for x in w.group(1).split(","))
                    continue
                last = None


def resolve_name(text: str) -> Val:
    t = text.strip()
    v = eval_const(t)
    if v is not None:
        return C(v)
    m = re.fullmatch(r"(\w+)\s*\+\s*1", t)          # thumb function pointer
    if m and m.group(1) in CONSTS:
        return C(CONSTS[m.group(1)] + 1)
    m = re.fullmatch(r"(?:byte|word|hword|dword|off|unk|sub|loc|ptr|ewram|iwram)_([0-9A-Fa-f]{7,8})", t)
    if m:
        return C(int(m.group(1), 16))
    if re.fullmatch(r"\w+", t):
        return ("sym", t)
    return None


def operands(args: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in args:
        if ch in "[{":
            depth += 1
        elif ch in "]}":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


parse_asm = asmparse.parse_asm


class State:
    __slots__ = ("r", "sp", "slots")

    def __init__(self, r: dict[str, Val], sp: int | None, slots: dict[int, Val]) -> None:
        self.r, self.sp, self.slots = r, sp, slots

    def copy(self) -> State:
        return State(dict(self.r), self.sp, dict(self.slots))

    def key(self) -> tuple:
        return (tuple(sorted(self.r.items(), key=lambda kv: kv[0])), self.sp, tuple(sorted(self.slots.items())))


def join(a: State, b: State) -> State:
    r = {k: (a.r.get(k) if a.r.get(k) == b.r.get(k) else None) for k in set(a.r) | set(b.r)}
    sp = a.sp if a.sp == b.sp else None
    slots = {k: v for k, v in a.slots.items() if sp is not None and b.slots.get(k) == v}
    return State(r, sp, slots)


def entry_state() -> State:
    st = State({r: ("e", r) for r in TRACK}, 0, {})
    st.r["lr"] = ("e", "lr")
    return st


def reg_or_none(s: State, name: str) -> Val:
    if name == "sp":
        return ("sp", s.sp & M32) if s.sp is not None else None
    return s.r.get(name)


def mem_addr(s: State, text: str) -> tuple[Val, str | None, int | None]:
    """[rb,#off] / [rb,rm] / [rb] -> (address value, base reg, const offset)."""
    inner = text.strip()[1:-1] if text.strip().startswith("[") else text
    parts = [p.strip() for p in inner.split(",")]
    base = parts[0]
    bv = reg_or_none(s, base)
    if len(parts) == 1:
        return bv, base, 0
    if parts[1].startswith("#"):
        k = eval_const(parts[1])
        if k is None:
            return None, base, None
        return add(bv, C(k)), base, k
    return add(bv, reg_or_none(s, parts[1])), base, None


LOADW = {"ldr": "32", "ldrh": "16", "ldrb": "8", "ldrsb": "s8", "ldrsh": "s16"}


def step(s: State, i: clr.Ins) -> None:
    """Apply one non-branch, non-call instruction to S (in place)."""
    o, a = i.op, i.args
    ops = operands(a)

    def setr(r: str, v: Val) -> None:
        if r in TRACK or r == "lr":
            s.r[r] = v
        elif r == "sp":
            if v is not None and v[0] == "sp":
                s.sp = v[1] if v[1] < 0x80000000 else v[1] - (1 << 32)
            else:
                s.sp = None

    def val(t: str) -> Val:
        t = t.strip()
        if t.startswith("#"):
            k = eval_const(t)
            return C(k) if k is not None else None
        return reg_or_none(s, t)

    if o == "movflag":
        k = eval_const(a)
        s.r["r0"] = C(k >> 8) if k is not None else None
        s.r["r1"] = C(k & 0xFF) if k is not None else None
        return
    if o == "push":
        regs = clr.reglist(a) + (["lr"] if "lr" in a else [])
        if s.sp is None:
            return
        s.sp -= 4 * len(regs)
        for n, r in enumerate(regs):
            s.slots[s.sp + 4 * n] = s.r.get(r)
        return
    if o == "pop":
        regs = clr.reglist(a) + (["pc"] if "pc" in a else [])
        for n, r in enumerate(regs):
            if r in TRACK or r == "lr":
                s.r[r] = s.slots.get(s.sp + 4 * n) if s.sp is not None else None
        if s.sp is not None:
            s.sp += 4 * len(regs)
        return
    if o in ("cmp", "cmn", "tst", "nop") or o.startswith("str") and o not in ("stmia",):
        if o.startswith("str") and len(ops) >= 2 and s.sp is not None:
            addr, base, k = mem_addr(s, ops[1])
            if addr is not None and addr[0] == "sp" and o == "str":
                off = addr[1] if addr[1] < 0x80000000 else addr[1] - (1 << 32)
                s.slots[off] = reg_or_none(s, ops[0])
            elif addr is not None and addr[0] == "sp":
                s.slots.pop(addr[1], None)
        return
    if o in ("stmia", "ldmia"):
        base = ops[0].replace("!", "").strip()
        regs = clr.reglist(a)
        bv = reg_or_none(s, base)
        if o == "ldmia":
            for n, r in enumerate(regs):
                s.r[r] = load("32", add(bv, C(4 * n)))
        if base in TRACK and base not in regs:
            s.r[base] = add(bv, C(4 * len(regs)))
        return
    if o == "svc":
        for r in ("r0", "r1", "r2", "r3"):
            s.r[r] = None
        return
    if not ops:
        return
    rd = ops[0]
    if rd not in TRACK and rd not in ("sp", "lr"):
        return
    if o in LOADW:
        src = ops[1] if len(ops) > 1 else ""
        if src.startswith("="):
            setr(rd, resolve_name(src[1:]))
        elif src.startswith("["):
            addr, base, k = mem_addr(s, src)
            if addr is not None and addr[0] == "sp":
                off = addr[1] if addr[1] < 0x80000000 else addr[1] - (1 << 32)
                setr(rd, s.slots.get(off) if o == "ldr" else None)
            else:
                setr(rd, load(LOADW[o], addr))
        elif re.fullmatch(r"\w+", src):
            w = WORDS.get(src)
            setr(rd, resolve_name(w) if w is not None else None)
        else:
            setr(rd, None)
        return
    if o == "mov":
        setr(rd, val(ops[1]) if len(ops) > 1 else None)
        return
    if o == "mvn":
        v = val(ops[1])
        setr(rd, C(~v[1]) if v is not None and v[0] == "c" else (("op", "mvn", v, None) if v else None))
        return
    if o == "neg":
        setr(rd, neg(val(ops[1])))
        return
    if o == "adr":
        setr(rd, resolve_name(ops[1]))
        return
    if o in ("add", "sub"):
        if len(ops) == 2:
            x, y = reg_or_none(s, rd), val(ops[1])
        else:
            x, y = val(ops[1]), val(ops[2])
        if ops[-1] == "pc" or (len(ops) > 1 and ops[1] == "pc"):
            setr(rd, None)
            return
        setr(rd, add(x, y) if o == "add" else add(x, neg(y)))
        return
    if o in ("lsl", "lsr", "asr", "ror", "and", "orr", "eor", "bic", "mul", "adc", "sbc"):
        if len(ops) == 2:
            x, y = reg_or_none(s, rd), val(ops[1])
        else:
            x, y = val(ops[1]), val(ops[2])
        setr(rd, op(o, x, y) if o not in ("adc", "sbc", "ror") else None)
        return
    setr(rd, None)


class Site:
    __slots__ = ("callee", "state", "ins", "where")

    def __init__(self, callee: str, state: State, ins: clr.Ins, where: str) -> None:
        self.callee, self.state, self.ins, self.where = callee, state, ins, where


WRITES_MEMO: dict[str, frozenset[str]] = {}
WRITING: set[str] = set()
READ_SINK: list[set[str] | None] = [None]
READS_MEMO: dict[str, frozenset[str]] = {}
READING: set[str] = set()


def reads_of(fns: dict[str, clr.Fn], units: dict, name: str) -> frozenset[str]:
    """r0-r12 the function reads while they still hold its entry value (on some path; through its callees,
    tail calls and the code of other functions it branches into). `push` is not a read; a store is."""
    if name in READS_MEMO:
        return READS_MEMO[name]
    fn = fns.get(name)
    if fn is None or name in READING or name in ARM:
        return frozenset()
    READING.add(name)
    sink: set[str] = set()
    READ_SINK.append(sink)
    try:
        run_fn(fns, units, fn, entry_state())
    finally:
        READ_SINK.pop()
        READING.discard(name)
    READS_MEMO[name] = frozenset(r for r in sink if r in TRACK)
    return READS_MEMO[name]



def callee_writes(fns: dict[str, clr.Fn], units: dict, name: str) -> frozenset[str]:
    """Registers the callee may leave changed: r0-r3/r12 always, plus every r4-r11 that is not its entry
    value at some return of a symbolic run of its asm (callees inside it summarised the same way;
    recursion and unknown functions assume only r0-r3/r12)."""
    if name in WRITES_MEMO:
        return WRITES_MEMO[name]
    fn = fns.get(name)
    if fn is None or name in WRITING or name in ARM:
        return frozenset(CALL_CLOBBER)
    WRITING.add(name)
    exits: list[State] = []
    READ_SINK.append(None)
    try:
        run_fn(fns, units, fn, entry_state(), exits)
    finally:
        WRITING.discard(name)
        READ_SINK.pop()
    w: set[str] = set() if exits else set(CALL_CLOBBER)
    for x in exits:
        w |= {r for r in TRACK if x.r.get(r) != ("e", r)}
    WRITES_MEMO[name] = frozenset(w)
    return WRITES_MEMO[name]


GLABEL: dict[str, tuple[str, int]] = {}      # every code label -> (function, instruction index)
NEXT_FN: dict[str, str] = {}                 # function -> the one after it in the same file
FOREIGN: set[tuple[str, int]] = set()


def index_labels(fns: dict[str, clr.Fn]) -> None:
    prev: clr.Fn | None = None
    for name, fn in fns.items():
        for lab, idx in fn.labels.items():
            GLABEL.setdefault(lab, (name, idx))
        if prev is not None and prev.ins and fn.ins and prev.ins[-1].file == fn.ins[0].file:
            NEXT_FN[prev.name] = name
        prev = fn


def run_foreign(fns: dict[str, clr.Fn], units: dict, target: tuple[str, int], s: State,
                exits: list[State] | None, extra: list[Site]) -> None:
    """Continue the run in another function's code (a branch to its label, or falling off the end)."""
    if target in FOREIGN or len(FOREIGN) > 4 or target[0] not in fns:
        if exits is not None:
            exits.append(State({r: None for r in TRACK}, None, {}))
        return
    FOREIGN.add(target)
    try:
        extra.extend(run_fn(fns, units, fns[target[0]], s.copy(), exits, target[1]))
    finally:
        FOREIGN.discard(target)


LABEL_AT: dict[int, str] = {}     # address -> table label (from the A_ names and `off_8xxxxxx` style names)


def table_targets(tv: Val) -> list[str]:
    """The functions a jump-table load `[table + index]` can call: TABLE's `.word X+1` entries."""
    if tv is None or tv[0] != "m" or tv[1] != "32":
        return []
    addr = tv[2]
    if addr is None:
        return []
    base = [t[1] for t in terms(addr) if t[0] == "c"]
    if len(base) != 1 or len(terms(addr)) < 2:
        return []
    lab = LABEL_AT.get(base[0]) or ADDR_NAMES.get(base[0])
    out = []
    for w in TABLES.get(lab or "", []):
        m = re.fullmatch(r"(\w+)\s*\+\s*1", w)
        if m:
            out.append(m.group(1))
    return list(dict.fromkeys(out))


def run_fn(fns: dict[str, clr.Fn], units: dict, fn: clr.Fn, init: State,
           exits: list[State] | None = None, start: int = 0) -> list[Site]:
    """Forward symbolic run of FN from INIT (at instruction START); the call sites it reaches, with the
    state at each (including code of other functions it branches or falls into)."""
    n = len(fn.ins)
    extra: list[Site] = []
    leaders: set[int] = {0, start}
    for k, i in enumerate(fn.ins):
        if i.op == "b" or i.op in COND or i.op in ("bx",) or (i.op == "pop" and "pc" in i.args):
            leaders.add(k + 1)
            if i.op != "bx" and i.op != "pop":
                t = fn.labels.get(i.args.split()[0] if i.args else "")
                if t is not None:
                    leaders.add(t)
    entry: dict[int, State] = {start: init}
    work = [start]
    sites: dict[int, Site] = {}
    visits: dict[int, int] = {}
    while work:
        b = work.pop()
        if b >= n:
            continue
        visits[b] = visits.get(b, 0) + 1
        if visits[b] > 50:
            continue
        s = entry[b].copy()
        k = b
        succ: list[int] = []
        while k < n:
            i = fn.ins[k]
            o = i.op
            sink = READ_SINK[-1]
            if o == "bl":
                callee = i.args.split()[0]
                if sink is not None:
                    sink.update(r for r in reads_of(fns, units, callee) if s.r.get(r) == ("e", r))
                sites[k] = Site(callee, s.copy(), i, f"{i.file}:{i.line}")
                for r in callee_writes(fns, units, callee):
                    s.r[r] = ("ret", callee, r) if r in TRACK else None
                s.r["lr"] = None
                k += 1
                if k in leaders:
                    succ.append(k)
                    break
                continue
            if o == "bx":
                tr = i.args.split()[0]
                if sink is not None and s.r.get(tr) == ("e", tr):
                    sink.add(tr)
                prev = fn.ins[k - 1] if k > 0 else None
                if prev is not None and prev.op == "mov" and re.fullmatch(r"lr,\s*pc", prev.args.strip()):
                    tv = s.r.get(tr)
                    if tv is not None and tv[0] == "c" and (tv[1] & ~1) in ADDR_NAMES:
                        callee = ADDR_NAMES[tv[1] & ~1]
                        sites[k] = Site(callee, s.copy(), i, f"{i.file}:{i.line}")
                        for r in callee_writes(fns, units, callee):
                            s.r[r] = ("ret", callee, r)
                    elif READ_SINK[-1] is None and exits is None:
                        for callee in table_targets(tv):        # `ldr rN, [table, idx]; bx rN`: every entry
                            extra.append(Site(callee, s.copy(), i, f"{i.file}:{i.line}"))
                    for r in CALL_CLOBBER:
                        s.r[r] = None
                    k += 1
                    succ.append(k)
                    break
                if exits is not None:                  # return (or a jump through a register: unknown)
                    if tr != "lr" and s.r.get(tr) != ("e", "lr"):
                        s.r = {r: None for r in TRACK}
                    exits.append(s.copy())
                break
            if o == "pop" and "pc" in i.args:
                if exits is not None:
                    step(s, clr.Ins("pop", i.args, i.line, i.file))
                    exits.append(s.copy())
                break
            if o == "mov" and re.match(r"pc\s*,", i.args):
                if exits is not None:
                    src = i.args.split(",")[1].strip()
                    if src != "lr" and s.r.get(src) != ("e", "lr"):
                        s.r = {r: None for r in TRACK}
                    exits.append(s.copy())
                break
            if o == "b" or o in COND:
                lab = i.args.split()[0] if i.args else ""
                t = fn.labels.get(lab)
                if t is not None:
                    succ.append(t)
                elif lab in fns:                       # tail call
                    if sink is not None:
                        sink.update(r for r in reads_of(fns, units, lab) if s.r.get(r) == ("e", r))
                    sites[k] = Site(lab, s.copy(), i, f"{i.file}:{i.line}")
                    if exits is not None:
                        x = s.copy()
                        for r in callee_writes(fns, units, lab):
                            x.r[r] = None
                        exits.append(x)
                elif lab in GLABEL:                    # into another function's code
                    run_foreign(fns, units, GLABEL[lab], s, exits, extra)
                if o in COND:
                    succ.append(k + 1)
                break
            if sink is not None:
                sink.update(r for r in clr.effects(i)[0] if s.r.get(r) == ("e", r))
            step(s, i)
            k += 1
            if k in leaders:
                succ.append(k)
                break
        else:                                          # fell off the end into the next function
            if fn.name in NEXT_FN:
                run_foreign(fns, units, (NEXT_FN[fn.name], 0), s, exits, extra)
        for t in succ:
            if t >= n:
                continue
            if t not in entry:
                entry[t] = s.copy()
                work.append(t)
            else:
                j = join(entry[t], s)
                if j.key() != entry[t].key():
                    entry[t] = j
                    work.append(t)
    return [sites[k] for k in sorted(sites)] + extra


# ── C side ────────────────────────────────────────────────────────────────────────────────────

PURE: set[str] = set()       # header macros / inline helpers that never run guest code


def load_pure() -> None:
    inc = os.path.join(funcindex.ROOT, "cport", "include")
    for path in glob.glob(os.path.join(inc, "*.h")):
        with open(path, encoding="utf-8", errors="replace") as fh:
            t = fh.read()
        for m in re.finditer(r"^#define\s+(\w+)\(([^\n]*)", t, re.M):
            if not re.search(r"\brun\(|dispatch|GUEST_CALL|SAVE|NEXT\(|swi_call|return", m.group(2)):
                PURE.add(m.group(1))
        for m in re.finditer(r"^static\s+inline\s+[\w\s\*]*?\b(\w+)\s*\(", t, re.M):
            PURE.add(m.group(1))
    PURE.update({"LD8", "LD16", "LD32", "LDS8", "LDS16", "ST8", "ST16", "ST32"})
    PURE.difference_update({"GUEST_CALL", "GUEST_CALL_ADDR", "CALL", "CALL_A", "CALLX", "CALL_DIRECT", "CALL_LEAF",
                            "SWI", "TAIL", "JUMP", "RETURN_TO_CALLER"})


FUNC_DEF = re.compile(r"^(?:(?:static|inline|IWRAM_\w+|ARM_CODE|const|NOINLINE|__attribute__\(\(\w+\)\))\s+)*"
                      r"([A-Za-z_][\w\s\*]*?)\b(\w+)\s*\(([^;{}]*?)\)\s*\{", re.M)
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "do", "else"}


def blank_comments(text: str) -> str:
    def rep(m: re.Match[str]) -> str:
        return re.sub(r"[^\n]", " ", m.group(0))
    return re.sub(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])'", rep, text, flags=re.S)


def match_brace(text: str, open_idx: int) -> int:
    depth = 0
    for k in range(open_idx, len(text)):
        if text[k] == "{":
            depth += 1
        elif text[k] == "}":
            depth -= 1
            if depth == 0:
                return k
    return len(text)


class CFunc:
    def __init__(self, name: str, params: list[str], body: str, start: int, line: int, is_next: bool,
                 sig: str = "") -> None:
        self.name, self.params, self.body, self.start, self.line, self.is_next = name, params, body, start, line, is_next
        self.sig = sig


class Wrapper:
    def __init__(self, name: str, callee: str, regs: list[str], fixed: dict[str, str]) -> None:
        self.name, self.callee, self.regs, self.fixed = name, callee, regs, fixed


class CFile:
    def __init__(self, path: str) -> None:
        self.path = path
        with open(path, encoding="utf-8", errors="replace") as fh:
            self.raw = fh.read()
        self.text = blank_comments(self.raw)
        self.funcs: dict[str, CFunc] = {}
        self.wrappers: dict[str, Wrapper] = {}
        self.local_consts: dict[str, int] = {}
        for m in re.finditer(r"^#define\s+(\w+)\s+\(?(0x[0-9A-Fa-f]+|\d+)[uU]?\)?\s*$", self.text, re.M):
            self.local_consts[m.group(1)] = int(m.group(2), 0) & M32
        for _ in range(2):
            for m in re.finditer(r"^#define\s+(\w+)\s+([^\n]+)$", self.text, re.M):
                if m.group(1) not in self.local_consts:
                    v = eval_const(m.group(2).strip(), self.local_consts)
                    if v is not None:
                        self.local_consts[m.group(1)] = v
        for m in re.finditer(r"\benum\s*\w*\s*\{([^}]*)\}", self.text):
            nxt = 0
            for part in m.group(1).split(","):
                part = part.strip()
                if not part:
                    continue
                mm = re.fullmatch(r"(\w+)\s*(?:=\s*(.+))?", part, re.S)
                if not mm:
                    break
                if mm.group(2) is not None:
                    v = eval_const(mm.group(2), self.local_consts)
                    if v is None:
                        break
                    nxt = v
                self.local_consts[mm.group(1)] = nxt
                nxt += 1
        for m in re.finditer(r"^\s*(?:static\s+)?(?:const\s+)?(?:u32|s32|u16|u8|int)\s+(?:const\s+)?(\w+)\s*=\s*"
                             r"(0x[0-9A-Fa-f]+|\d+)[uU]?\s*;", self.text, re.M):
            if m.group(0)[0] not in " \t":
                self.local_consts[m.group(1)] = int(m.group(2), 0) & M32
        for m in FUNC_DEF.finditer(self.text):
            name = m.group(2)
            if name in KEYWORDS:
                continue
            ob = m.end() - 1
            cb = match_brace(self.text, ob)
            body = self.text[ob + 1:cb]
            params = []
            for p in m.group(3).split(","):
                p = p.strip()
                pm = re.search(r"(\w+)\s*(?:\[\s*\w*\s*\])?$", p)
                if p and p != "void" and pm:
                    params.append(pm.group(1))
            g = re.search(r"\bGUEST_CALL\((\w+)\)", body)
            if "inline" in m.group(0) and g and name.startswith("call_"):
                fixed = {}
                for a in re.finditer(r"\bR(\d+)\s*=\s*([^;]+);", body[:g.start()]):
                    rv = a.group(2).strip()
                    if not re.fullmatch(r"r%s" % a.group(1), rv):
                        fixed[f"r{a.group(1)}"] = rv
                self.wrappers[name] = Wrapper(name, g.group(1), [p for p in params if re.fullmatch(r"r\d+", p)], fixed)
                continue
            is_next = m.group(1).strip().split()[-1] == "Next" and not params
            self.funcs[name] = CFunc(name, params, body, ob + 1, self.text.count("\n", 0, ob + 1) + 1, is_next,
                                     m.group(3))
        self._callers: dict[str, list[tuple[CFunc, int]]] | None = None

    def callers(self, name: str) -> list[tuple[CFunc, int]]:
        """(function, index into its body of the '(') for each call of NAME in the file."""
        if self._callers is None:
            self._callers = {}
            pat = re.compile(r"\b(\w+)\s*\(")
            for f in self.funcs.values():
                for m in pat.finditer(f.body):
                    if m.group(1) in self.funcs:
                        self._callers.setdefault(m.group(1), []).append((f, m.end() - 1))
        return self._callers.get(name, [])

    def line_of(self, f: CFunc, idx: int) -> int:
        return f.line + f.body.count("\n", 0, idx)


Env = Union[dict, None]     # param name -> (arg text, caller CFunc, caller env, position)


def narrow(ty: str, v: Val) -> Val:
    """A value converted to the C type TY (u8/u16 mask, s8/s16 sign-extend)."""
    return {"u8": lambda: op("and", C(0xFF), v), "u16": lambda: op("and", C(0xFFFF), v),
            "s8": lambda: op("sext", v, C(8)), "s16": lambda: op("sext", v, C(16))}[ty]()


def atomic(e: str) -> bool:
    """True when E has no top-level binary operator (a cast in front of it applies to all of it)."""
    return "?" not in e and all(len(split_top(e, g)) == 1
                                for g in (("|",), ("^",), ("&",), ("<<", ">>"), ("+", "-"), ("*",)))


def strip_parens(e: str) -> str:
    e = e.strip()
    while True:
        m = re.match(r"^\(\s*(?:const\s+)?(?:u32|s32|int|unsigned|uintptr_t|bool|"
                     r"u32\s*\*|u16\s*\*|u8\s*\*|void\s*\*)\s*\)\s*", e)
        if m:
            rest = e[m.end():].strip()
            if not atomic(rest):
                return e                       # `(s32)x >> 1`: the cast belongs to the first operand only
            e = rest
            continue
        if e.startswith("(") and match_paren(e, 0) == len(e) - 1:
            e = e[1:-1].strip()
            continue
        return e


def match_paren(e: str, k: int) -> int:
    depth = 0
    for j in range(k, len(e)):
        if e[j] == "(":
            depth += 1
        elif e[j] == ")":
            depth -= 1
            if depth == 0:
                return j
    return -1


def split_top(e: str, ops: tuple[str, ...]) -> list[tuple[str, str]]:
    """Split E at top-level binary operators in OPS (left-assoc): [(op, operand), ...] (first op '')."""
    out, depth, cur, k, last = [], 0, "", 0, ""
    while k < len(e):
        ch = e[k]
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if depth == 0:
            hit = None
            for o in ops:
                if e.startswith(o, k):
                    prev = cur.rstrip()
                    if o in ("+", "-") and (not prev or prev[-1] in "+-*/&|^<>=(?:!~,"):
                        continue        # unary
                    if o in ("+", "-") and e.startswith(o * 2, k):
                        continue
                    if o == "<<" or o == ">>":
                        pass
                    if o == "&" and (e.startswith("&&", k) or (not prev)):
                        continue
                    if o == "|" and e.startswith("||", k):
                        continue
                    hit = o
                    break
            if hit:
                out.append((last, cur))
                last, cur = hit, ""
                k += len(hit)
                continue
        cur += ch
        k += 1
    out.append((last, cur))
    return out


MAX_DEPTH = 120


class CEval:
    def __init__(self, cf: CFile, writes) -> None:
        self.cf = cf
        self.writes = writes
        self._effects: dict[int, list[tuple[int, dict[str, str]]]] = {}
        self.why: list[str] | None = None
        self._memo: dict[tuple, tuple[Val, str]] = {}
        self._keep: list = []

    def result(self, wname: str, argtext: str, reg: str, f: CFunc, env: Env, depth: int, pos: int | None) -> Val:
        """The wrapper result field REG: ret(callee).REG if the callee may write REG, else the value REG had
        before the call (the wrapper argument for REG, or unknown)."""
        w = self.cf.wrappers[wname]
        if reg in self.writes(w.callee):
            return ("ret", w.callee, reg)
        args = clr.split_args(argtext, 0)
        if reg in w.regs and w.regs.index(reg) < len(args):
            return self.ev(args[w.regs.index(reg)], f, env, depth + 1, pos)
        if reg in w.fixed:
            return self.ev(w.fixed[reg], f, env, depth + 1, pos)
        return self.ev(f"R{reg[1:]}", f, env, depth + 1, pos)   # left alone: the global register before the call

    def const_name(self, n: str) -> int | None:
        if n in self.cf.local_consts:
            return self.cf.local_consts[n]
        return CONSTS.get(n)

    def call_effects(self, f: CFunc) -> list[tuple[int, dict[str, str]]]:
        """For each call in F that may change the global registers: (index, {"rN": rhs}) where rhs is the
        argument text the wrapper stores, "\0ret:CALLEE:rN" for a register the callee writes, or "\0unk"
        (key "*") for a call whose effect is not modelled (helpers, other C functions, indirect calls)."""
        key = id(f)
        if key in self._effects:
            return self._effects[key]
        out: list[tuple[int, dict[str, str]]] = []
        for m in re.finditer(r"\b(\w+)\s*\(", f.body):
            name = m.group(1)
            if name in KEYWORDS or name in PURE:
                continue
            idx = m.start()
            CALL_SPAN[(id(f.body), idx)] = match_paren(f.body, m.end() - 1)
            if name == "GUEST_CALL":
                cal = re.match(r"\s*(\w+)", f.body[m.end():])
                callee = cal.group(1) if cal else ""
                out.append((idx, {r: f"\0ret:{callee}:{r}" for r in self.writes(callee)}))
                continue
            w = self.cf.wrappers.get(name)
            if w is not None:
                args = clr.split_args(f.body, m.end() - 1)
                eff = {r: a for r, a in zip(w.regs, args)}
                eff.update(w.fixed)
                eff.update({r: f"\0ret:{w.callee}:{r}" for r in self.writes(w.callee)})
                out.append((idx, eff))
                continue
            if re.match(r"[A-Z0-9_]+$", name) and name not in ("GUEST_CALL_ADDR", "CALL", "CALL_A", "CALLX",
                                                                "CALL_DIRECT", "CALL_LEAF", "SWI", "TAIL", "JUMP"):
                continue                          # other upper-case macros: no guest calls
            if name in self.cf.funcs and not self.cf.funcs[name].is_next:
                out.append((idx, {"*": f"\0helper:{name}:*:{idx}"}))
                continue
            out.append((idx, {"*": f"\0unk:{name}"}))
        self._effects[key] = out
        return out

    def assigns(self, f: CFunc, name: str) -> list[tuple[int, str]] | None:
        """[(index, rhs)] of the assignments to NAME in F: `NAME = e`, `NAME op= e` (rhs `(NAME) op (e)`,
        NAME then being the value before), `NAME++`/`--`, and `&NAME` (an opaque write at that point). NAME
        may be a regex fragment (struct fields). For a global register RN, calls are assignments too
        (call_effects)."""
        b = f.body
        out: list[tuple[int, str]] = []
        for m in re.finditer(r"(?<![\w.>])%s\s*=(?!=)" % name, b):
            out.append((m.start(), split_comma(b[m.end():b.find(";", m.end())])))
        for m in re.finditer(r"(?<![\w.>])%s\s*(<<|>>|[-+*/%%&|^])=" % name, b):
            out.append((m.start(), f"({m.group(0)[:m.start(1) - m.start()].strip()}) {m.group(1)} "
                                   f"({split_comma(b[m.end():b.find(';', m.end())])})"))
        for m in re.finditer(r"(?:(\+\+|--)\s*(?<![\w.>])%s\b|(?<![\w.>])%s\s*(\+\+|--))" % (name, name), b):
            opx = m.group(1) or m.group(2)
            var = re.sub(r"\+\+|--", "", m.group(0)).strip()
            out.append((m.start(), f"({var}) {'+' if opx == '++' else '-'} 1"))
        for m in re.finditer(r"&\s*%s\b" % name, b):
            k = m.start() - 1
            while k >= 0 and b[k].isspace():
                k -= 1
            if k >= 0 and (b[k].isalnum() or b[k] in "_)]&"):
                continue                       # `x & name`, `&&`: not address-of
            if b[m.end():m.end() + 1] in ("[", ".") or b[m.end():m.end() + 2] == "->":
                continue
            out.append((m.start(), "\0addr"))
        if re.fullmatch(r"R\d+", name):
            r = "r" + name[1:]
            for idx, eff in self.call_effects(f):
                if r in eff:
                    out.append((idx, eff[r]))
                elif "*" in eff:
                    out.append((idx, eff["*"].replace(":*:", f":{r}:")))
        return sorted(out)

    def helper_env_text(self, e: str, open_idx: int, f: CFunc, env: Env, pos: int | None, h: CFunc) -> Env:
        """Like helper_env, for a call written inside the expression text E (arguments taken from E)."""
        args = clr.split_args(e, open_idx)
        p0 = pos if pos is not None else len(f.body)
        henv: dict = {p: (args[k], f, env, p0) for k, p in enumerate(h.params) if k < len(args)}
        henv["\0caller"] = (f, env, p0)
        return henv

    def helper_exits(self, h: CFunc) -> list[int]:
        """Body positions where helper H returns: each `return` statement and the end."""
        return [m.start() for m in re.finditer(r"\breturn\b", h.body)] + [len(h.body)]

    def helper_env(self, f: CFunc, env: Env, idx: int, h: CFunc) -> Env:
        """The context of a call of helper H at F.body[IDX:] (its parameters bound to the arguments)."""
        op_ = f.body.find("(", idx)
        args = clr.split_args(f.body, op_)
        henv: dict = {p: (args[k], f, env, idx) for k, p in enumerate(h.params) if k < len(args)}
        henv["\0caller"] = (f, env, idx)
        return henv

    def ev(self, e: str, f: CFunc, env: Env, depth: int = 0, pos: int | None = None) -> Val:
        """The symbolic value of C expression E evaluated in F at body index POS (memoised per context)."""
        key = (e, id(f), id(env), pos)
        hit = self._memo.get(key)
        if hit is not None:
            if hit[0] is None and self.why is not None:
                self.why.append(hit[1])
            return hit[0]
        self._memo[key] = (None, "cyclic evaluation")
        self._keep.append(env)                          # keeps id(env) unique while the memo lives
        outer, self.why = self.why, []
        v = self._ev(e, f, env, depth, pos)
        mine, self.why = self.why, outer
        if self.why is not None and v is None:
            self.why.extend(mine[:1] or ["C: unknown"])
        self._memo[key] = (v, mine[0] if mine else "C: unknown")
        return v

    def _ev(self, e: str, f: CFunc, env: Env, depth: int = 0, pos: int | None = None) -> Val:
        if depth > MAX_DEPTH:
            return self.no(f"evaluation too deep (more than {MAX_DEPTH} steps)")
        if e.startswith("\0"):
            if e.startswith("\0ret:"):
                _, callee, reg = e.split(":")
                return ("ret", callee, reg)
            if e.startswith("\0helper:"):          # RN after a call of a helper in this file
                _, hname, reg, sidx = e.split(":")
                h = self.cf.funcs[hname]
                henv = self.helper_env(f, env, int(sidx), h)
                vals = {self.ident(f"R{reg[1:]}", h, henv, depth + 1, p) for p in self.helper_exits(h)}
                return vals.pop() if len(vals) == 1 else self.no("several values at the helper's returns")
            if e == "\0addr":
                return self.no("variable whose address is passed")
            return self.no("R after an unmodelled call (C function in another file)")
        e = strip_parens(e)
        if not e:
            return self.no("empty expression")
        mc = re.match(r"^\(\s*(u8|s8|u16|s16)\s*\)\s*", e)
        if mc and atomic(e[mc.end():]):                 # a narrowing cast of the whole operand
            return narrow(mc.group(1), self.ev(e[mc.end():], f, env, depth + 1, pos))
        m = re.fullmatch(r"(0[xX][0-9a-fA-F]+|\d+)[uUlL]*", e)
        if m:
            return C(int(m.group(1), 0))
        if e.startswith("-"):
            v = self.ev(e[1:], f, env, depth + 1, pos)
            return neg(v)
        if e.startswith("~"):
            v = self.ev(e[1:], f, env, depth + 1, pos)
            return C(~v[1]) if v is not None and v[0] == "c" else None
        # binary operators, lowest precedence first
        if "?" in e:
            return self.no("ternary")
        for group, mk in ((("|",), "orr"), (("^",), "eor"), (("&",), "and"), (("<<", ">>"), "sh"),
                          (("+", "-"), "add"), (("*",), "mul")):
            parts = split_top(e, group)
            if len(parts) > 1:
                acc = self.ev(parts[0][1], f, env, depth + 1, pos)
                for o, t in parts[1:]:
                    v = self.ev(t, f, env, depth + 1, pos)
                    if o == "+":
                        acc = add(acc, v)
                    elif o == "-":
                        acc = add(acc, neg(v))
                    elif o == "<<":
                        acc = op("lsl", acc, v)
                    elif o == ">>":
                        acc = op("asr" if self.signed(parts[0][1], f) else "lsr", acc, v)
                    else:
                        acc = op(mk, acc, v)
                return acc
        if re.search(r"[<>=!]=|&&|\|\||[<>]", e):
            return self.no("comparison")
        m = re.fullmatch(r"(LD8|LD16|LD32|LDS8|LDS16)\s*\((.*)\)", e, re.S)
        if m and match_paren(e, e.index("(")) == len(e) - 1:
            w = {"LD8": "8", "LD16": "16", "LD32": "32", "LDS8": "s8", "LDS16": "s16"}[m.group(1)]
            return load(w, self.ev(m.group(2), f, env, depth + 1, pos))
        m = re.fullmatch(r"(call_\w+)\s*\((.*)\)\s*\.\s*(r\d+)", e, re.S)
        if m and m.group(1) in self.cf.wrappers and match_paren(e, e.index("(")) == e.rfind(")"):
            return self.result(m.group(1), e[e.index("("):e.rfind(")") + 1], m.group(3), f, env, depth, pos)
        m = re.fullmatch(r"(\w+)\s*\.\s*(\w+)", e)
        if m:
            return self.field(m.group(1), m.group(2), f, env, depth, pos)
        if re.fullmatch(r"[A-Za-z_]\w*", e):
            return self.ident(e, f, env, depth, pos)
        m = re.match(r"(\w+)\s*\(", e)
        if m and m.group(1) in self.cf.funcs and not self.cf.funcs[m.group(1)].is_next \
                and match_paren(e, m.end() - 1) == len(e) - 1:
            h = self.cf.funcs[m.group(1)]                  # a typed helper in this file: its return value
            henv = self.helper_env_text(e, m.end() - 1, f, env, pos, h)
            rets = [(r.end(), h.body[r.end():h.body.find(";", r.end())]) for r in re.finditer(r"\breturn\b", h.body)]
            vals = {self.ev(t, h, henv, depth + 1, k) for k, t in rets if t.strip()}
            if len(vals) == 1:
                return vals.pop()
            return self.no("typed helper with several return values")
        if m:
            return self.no("call of a C function in another file")
        if "->" in e:
            return self.no("struct pointer field (->)")
        if "[" in e:
            return self.no("array index")
        if e.startswith("*"):
            return self.no("pointer dereference")
        if e.startswith("&"):
            return self.no("address of")
        return self.no("other expression")

    def signed(self, text: str, f: CFunc) -> bool:
        """Whether the C operand TEXT is signed (so `>>` is an arithmetic shift): an s8/s16/s32/int cast,
        an LDS load, or a variable declared signed."""
        t = text.strip()
        if re.match(r"\(\s*(?:s8|s16|s32|int|signed)\s*\)", t) or re.match(r"LDS(?:8|16)\s*\(", t):
            return True
        t = strip_parens(t)
        if re.fullmatch(r"[A-Za-z_]\w*", t):
            return re.search(r"\b(?:s8|s16|s32|int|signed)\s+(?:const\s+)?%s\b" % t, f.sig + ";" + f.body) is not None
        return False

    def no(self, why: str) -> Val:
        if self.why is not None:
            self.why.append(why)
        return None

    def initial(self, name: str, f: CFunc, env: Env, depth: int, pos: int | None) -> Val:
        """NAME's value where no assignment in F reaches: entry register, parameter, constant."""
        m = re.fullmatch(r"R(\d+)", name)
        if m:
            if f.is_next:
                return ("e", f"r{m.group(1)}")
            if env and "\0caller" in env:          # a helper: the global register as its caller left it
                g, genv, cpos = env["\0caller"]
                return self.ev(name, g, genv, depth + 1, cpos)
            return self.no("R at the start of a table-rooted helper")
        if name in f.params:
            if env is None or name not in env:
                return self.no("helper parameter without a call context")
            arg, cf_, cenv, cpos = env[name]
            return self.ev(arg, cf_, cenv, depth + 1, cpos)
        k = self.const_name(name)
        if k is not None:
            return C(k)
        return self.no("local with no reaching assignment")

    def field(self, var: str, fld: str, f: CFunc, env: Env, depth: int, pos: int | None) -> Val:
        """VAR.FLD: the reaching `VAR.FLD = ...` stores, else the field of the call result VAR holds."""
        if any(rhs == "\0addr" for _, rhs in self.assigns(f, var)):
            return self.no("struct whose address is taken")
        asg = self.assigns(f, r"%s\s*\.\s*%s" % (var, fld))
        if pos is not None and loop_carried(f.body, asg, pos):
            return self.no("assigned again later in an enclosing loop")
        reach, init = reaching(f.body, asg, pos)
        vals = {self.ev(rhs, f, env, depth + 1, idx) for idx, rhs in reach}
        if init:
            whole = self.assigns(f, var)
            if not whole:
                return self.no("struct field not from a wrapper result")
            wreach, winit = reaching(f.body, whole, pos)
            if winit or len(wreach) != 1:
                return self.no("struct field not from a wrapper result")
            rhs = wreach[0][1]
            mm = re.match(r"\s*(call_\w+)\s*\(", rhs)
            if not (mm and mm.group(1) in self.cf.wrappers and re.fullmatch(r"r\d+", fld)):
                return self.no("struct field not from a wrapper result")
            vals.add(self.result(mm.group(1), rhs[mm.end() - 1:], fld, f, env, depth, wreach[0][0]))
        if len(vals) == 1:
            return vals.pop()
        return self.no("several reaching values (if/else, loop)")

    def ident(self, name: str, f: CFunc, env: Env, depth: int, pos: int | None) -> Val:
        asg = self.assigns(f, name)
        if asg is None:
            return self.no("variable modified by ++/op=/&")
        if pos is not None and loop_carried(f.body, asg, pos):
            return self.no("assigned again later in an enclosing loop")
        reach, init = reaching(f.body, asg, pos)
        vals = {self.ev(rhs, f, env, depth + 1, idx) for idx, rhs in reach}
        if init:
            vals.add(self.initial(name, f, env, depth, pos))
        if len(vals) == 1:
            v = vals.pop()
            mt = re.search(r"\b(u8|u16|s8|s16)\s+(?:const\s+)?%s\b" % re.escape(name), f.sig + ";" + f.body)
            return narrow(mt.group(1), v) if mt and v is not None else v     # a narrow local/parameter
        return self.no("several reaching values (if/else, loop)")


LOOPS: dict[int, list[tuple[int, int, int, int]]] = {}


def loops_of(body: str) -> list[tuple[int, int, int, int]]:
    """(start, header end, body start, body end) of each braced for/while/do loop in BODY."""
    if id(body) not in LOOPS:
        out = []
        for m in re.finditer(r"\b(for|while)\s*\(|\bdo\s*\{", body):
            if m.group(0).startswith("do"):
                ob = m.end() - 1
                out.append((m.start(), ob, ob, match_brace(body, ob)))
                continue
            cp = match_paren(body, m.end() - 1)
            if cp < 0:
                continue
            k = cp + 1
            while k < len(body) and body[k].isspace():
                k += 1
            if k < len(body) and body[k] == "{":
                out.append((m.start(), cp, k, match_brace(body, k)))
        LOOPS[id(body)] = out
    return LOOPS[id(body)]


SWITCHES: dict[int, list[tuple[int, int]]] = {}


def other_case(body: str, idx: int, pos: int) -> bool:
    """True when IDX and POS are in different `case` arms of one switch (a `case`/`default` label of that
    switch lies between them), so the assignment at IDX does not reach POS (fall-through not modelled)."""
    if id(body) not in SWITCHES:
        sw = []
        for m in re.finditer(r"\bswitch\s*\(", body):
            cp = match_paren(body, m.end() - 1)
            k = body.find("{", cp)
            if cp >= 0 and k >= 0 and not body[cp + 1:k].strip():
                sw.append((k, match_brace(body, k)))
        SWITCHES[id(body)] = sw
    st = max(body.rfind(";", 0, idx), body.rfind("{", 0, idx), body.rfind("}", 0, idx)) + 1
    if re.match(r"\s*(?:if\s*\(.*\)\s*)?return\b", body[st:idx], re.S):
        return True                                     # `return A;` / `if (c) return A;`: exits
    dx = brace_depth(body, idx)
    if dx > brace_depth(body, pos):                     # in a nested block that returns after IDX
        ob = idx
        d = 0
        while ob > 0:
            ob -= 1
            if body[ob] == "}":
                d += 1
            elif body[ob] == "{":
                if d == 0:
                    break
                d -= 1
        cb = match_brace(body, ob)
        if cb < pos and re.search(r"\breturn\b|RETURN_TO_CALLER\s*\(|\bgoto\b", body[idx:cb]):
            seg = body[idx:cb]
            k = re.search(r"\breturn\b|RETURN_TO_CALLER\s*\(|\bgoto\b", seg).start()
            if brace_depth(body, idx + k) == dx:
                return True
    end = body.find(";", idx)                           # if (c) A; else <POS>: A does not reach
    if 0 <= end < pos:
        du = brace_depth(body, pos)
        for m in reversed(list(re.finditer(r"\belse\b", body[end:pos]))):
            e0 = end + m.end()
            if brace_depth(body, end + m.start()) == du and not body[end + 1:end + m.start()].strip() \
                    and ";" not in body[e0:pos] and "{" not in body[e0:pos]:
                return True
            break
    for ob, cb in SWITCHES[id(body)]:
        if ob < idx < cb and ob < pos < cb:
            d0 = brace_depth(body, ob + 1)
            for m in re.finditer(r"\b(?:case\b[^:]*|default\s*):", body[idx:pos]):
                if brace_depth(body, idx + m.start()) == d0:
                    return True
    return False


def loop_carried(body: str, asg: list[tuple[int, str]], pos: int) -> bool:
    """True when an assignment can reach POS around an enclosing loop's back edge: one inside the loop
    after POS, or in a `for` header's step part."""
    for start, hend, bstart, bend in loops_of(body):
        if not bstart < pos < bend:
            continue
        semi = body.find(";", start, hend)
        for idx, _ in asg:
            if pos < idx < bend:
                return True
            if body.startswith("for", start) and semi >= 0 and body.find(";", semi + 1, hend) >= 0 \
                    and body.find(";", semi + 1, hend) < idx < hend:
                return True
    return False


CALL_SPAN: dict[tuple[int, int], int] = {}     # (id of a body, index of a call) -> index of its ')'


def brace_depth(body: str, k: int) -> int:
    return body.count("{", 0, k) - body.count("}", 0, k)


def reaching(body: str, asg: list[tuple[int, str]], pos: int | None) -> tuple[list[tuple[int, str]], bool]:
    """The assignments that may reach POS (textual approximation) and whether the initial value may:
    walking back from POS, an assignment in a block that encloses POS ends the walk; one in a nested
    (conditional) block does not. With no POS, every assignment (flow-insensitive)."""
    if pos is None:
        return list(asg), True
    du = brace_depth(body, pos)
    out = []
    def before(a: tuple[int, str]) -> bool:
        span = CALL_SPAN.get((id(body), a[0]))
        if span is not None:                     # a call: done before POS unless POS is inside its arguments
            return a[0] < pos and not pos <= span
        return a[0] < pos and body.find(";", a[0]) < pos   # an assignment: its statement ended before POS
    def effect(a: tuple[int, str]) -> int:              # an assignment takes effect at its `;` (after calls in it)
        return a[0] if (id(body), a[0]) in CALL_SPAN else body.find(";", a[0])
    for idx, rhs in sorted((a for a in asg if before(a) and not other_case(body, a[0], pos)), key=effect,
                           reverse=True):
        out.append((idx, rhs))
        da = brace_depth(body, idx)
        if da <= du:
            seg = body[idx:pos]
            d, low = da, da
            for ch in seg:
                if ch == "{":
                    d += 1
                elif ch == "}":
                    d -= 1
                    low = min(low, d)
            if low >= da:
                return out, False
    return out, True


def split_comma(rhs: str) -> str:
    depth = 0
    for k, ch in enumerate(rhs):
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif ch == "," and depth == 0:
            return rhs[:k]
    return rhs


def contexts(cf: CFile, f: CFunc, depth: int = 0, seen: tuple[str, ...] = ()) -> list[tuple[Env, str]]:
    """(env, root Next name) for each call chain from a Next adapter down to F (bounded)."""
    if f.is_next:
        return [({}, f.name)]
    if depth > 5 or f.name in seen:
        return []
    out: list[tuple[Env, str]] = []
    if not cf.callers(f.name):                 # only referenced from a function-pointer table
        for tm in re.finditer(r"(\w+)\s*\[[^\]]*\]\s*=\s*\{([^}]*)\}", cf.text):
            items = [x.strip() for x in tm.group(2).split(",")]
            if f.name not in items:
                continue
            asm_tab = TABLES.get(tm.group(1), [])
            k = items.index(f.name)
            if k < len(asm_tab):                # the asm table entry: that handler is the root, params unknown
                out.append(({}, re.sub(r"\s*\+\s*1$", "", asm_tab[k])))
                continue
            for g in cf.funcs.values():
                if g is not f and re.search(r"\b%s\b" % re.escape(tm.group(1)), g.body):
                    for _genv, root in contexts(cf, g, depth + 1, seen + (f.name,)):
                        out.append(({}, root))
        return out[:24]
    for g, idx in cf.callers(f.name):
        if g is f:
            continue
        args = clr.split_args(g.body, idx)
        for genv, root in contexts(cf, g, depth + 1, seen + (f.name,)):
            cpos = idx - len(f.name)
            while cpos > 0 and g.body[cpos - 1].isspace():
                cpos -= 1
            env = {p: (args[k], g, genv, cpos) for k, p in enumerate(f.params) if k < len(args)}
            env["\0caller"] = (g, genv, cpos)
            out.append((env, root))
            if len(out) >= 24:
                return out
    return out


# ── main ──────────────────────────────────────────────────────────────────────────────────────

REASONS: dict[str, int] = {}     # unresolved register -> why (first unknown leaf of the C value)


def main() -> int:
    argv = [a for a in sys.argv[1:] if not a.startswith("--")]
    show_unchecked = "--unchecked" in sys.argv
    show_unresolved = "--unresolved" in sys.argv
    verbose = "--verbose" in sys.argv
    asm_dir = argv[0] if argv else os.path.join(funcindex.ROOT, "bn6f", "asm")
    load_consts()
    load_pure()
    scan_asm_extra(asm_dir)
    fns = parse_asm(asm_dir)
    index_labels(fns)
    for lab in TABLES:
        mm = re.search(r"_([0-9A-Fa-f]{7,8})$", lab)
        if mm:
            LABEL_AT.setdefault(int(mm.group(1), 16), lab)
    for a_, n_ in ADDR_NAMES.items():
        if n_ in TABLES:
            LABEL_AT.setdefault(a_, n_)
    units: dict = {}        # (kept for the run_fn signature; register effects come from the asm itself)
    readable = funcindex.readable_functions()

    pools: dict[str, list[Site]] = {}

    def pool(root: str, cf: CFile) -> list[Site]:
        if root in pools:
            return pools[root]
        fn = fns.get(root)
        if fn is None or root in ARM:
            pools[root] = []
            return []
        wrapped = {w.callee for w in cf.wrappers.values()} | set(re.findall(r"\bGUEST_CALL\(\s*(\w+)", cf.text))
        out: list[Site] = []

        def go(fn_: clr.Fn, init: State, d: int, chain: tuple[str, ...]) -> None:
            for s in run_fn(fns, units, fn_, init):
                out.append(s)
                c = s.callee
                if d < 2 and c in fns and c not in wrapped and c not in chain and c not in ARM:
                    st = s.state.copy()
                    st.sp, st.slots = 0, {}
                    go(fns[c], st, d + 1, chain + (c,))
        go(fn, entry_state(), 0, (root,))
        pools[root] = out
        return out

    stats = {"calls": 0, "direct": 0, "matched": 0, "unchecked": 0, "noroot": 0, "regs": 0, "agree": 0, "unresolved": 0,
             "mismatch": 0}
    flags: list[str] = []
    unchecked: list[str] = []
    files = sorted(set(readable.values()))
    for path in files:
        CALL_SPAN.clear()          # keyed by id() of bodies: per file
        LOOPS.clear()
        SWITCHES.clear()
        cf = CFile(path)
        ce = CEval(cf, lambda c: callee_writes(fns, units, c))
        base = os.path.basename(path)
        for f in cf.funcs.values():
            for m in re.finditer(r"\b(call_\w+)\s*\(|\bGUEST_CALL\s*\(\s*(\w+)\s*\)", f.body):
                if m.group(2):                        # direct `RN = ...; GUEST_CALL(X)`: the registers X reads
                    callee = m.group(2)
                    if callee not in fns:
                        continue
                    w = Wrapper("GUEST_CALL", callee, [], {})
                    argmap = {r: f"R{r[1:]}" for r in sorted(reads_of(fns, units, callee), key=lambda x: int(x[1:]))}
                    kind = "direct"
                else:
                    w = cf.wrappers.get(m.group(1))
                    if w is None:
                        continue
                    args = clr.split_args(f.body, m.end() - 1)
                    argmap = dict(zip(w.regs, args))
                    kind = "calls"
                stats[kind] += 1
                line = cf.line_of(f, m.start())
                ctxs = contexts(cf, f)
                if not ctxs:
                    stats["noroot"] += 1
                    unchecked.append(f"NOROOT {f.name} {w.callee} {base}:{line}")
                    continue
                any_site = False
                per_reg: dict[str, list[tuple[Val, Val, Site, str]]] = {}
                why: dict[str, str] = {}
                reg_status: dict[str, str] = {}
                for env, root in ctxs:
                    sites = [s for s in pool(root, cf) if s.callee == w.callee]
                    if not sites:
                        continue
                    any_site = True
                    cvals: dict[str, Val] = {}
                    for r, a in list(argmap.items()) + list(w.fixed.items()):
                        ce.why = []
                        cvals[r] = ce.ev(a, f, env, 0, m.start())
                        if cvals[r] is None:
                            why.setdefault(r, ce.why[0] if ce.why else "C: unknown")
                        ce.why = None
                    best = None
                    nth = sum(1 for mm in re.finditer(r"\b(call_\w+)\s*\(|\bGUEST_CALL\s*\(\s*(\w+)\s*\)", f.body[:m.start()])
                              if (cf.wrappers[mm.group(1)].callee if mm.group(1) in cf.wrappers else mm.group(2)) == w.callee)
                    for si, s in enumerate(sites):
                        agree = mis = 0
                        for r, cv in cvals.items():
                            av = s.state.r.get(r)
                            if cv is None or av is None:
                                continue
                            if cv == av:
                                agree += 1
                            else:
                                mis += 1
                        key = (agree, -mis, -abs(si - nth))
                        if best is None or key > best[0]:
                            best = (key, s)
                    s = best[1]
                    for r, cv in cvals.items():
                        av = s.state.r.get(r)
                        st = "unresolved" if cv is None or av is None else ("agree" if cv == av else "mismatch")
                        if st == "unresolved" and show_unresolved:
                            print(f"UNRES {'C' if cv is None else '-'}{'A' if av is None else '-'} {f.name} "
                                  f"{w.callee} {r} C={argmap.get(r, w.fixed.get(r))!r} asm={show(av)} {base}:{line} {s.where}")
                        prev = reg_status.get(r)
                        if prev is None or {"unresolved": 0, "agree": 1, "mismatch": 2}[st] > \
                                {"unresolved": 0, "agree": 1, "mismatch": 2}[prev]:
                            reg_status[r] = st
                        if st == "mismatch":
                            per_reg.setdefault(r, []).append((cv, av, s, root))
                if not any_site:
                    stats["unchecked"] += 1
                    unchecked.append(f"UNCHECKED {f.name} {w.callee} {base}:{line} (roots {' '.join(sorted({r for _, r in ctxs}))})")
                    continue
                stats["matched"] += 1
                for r, st in reg_status.items():
                    stats["regs"] += 1
                    stats[st] += 1
                    if st == "unresolved":
                        REASONS[why.get(r, "asm value unknown (paths merge, unknown base, ...)")] = \
                            REASONS.get(why.get(r, "asm value unknown (paths merge, unknown base, ...)"), 0) + 1
                for r, lst in sorted(per_reg.items()):
                    cv, av, s, root = lst[0]
                    reads = "yes" if r in reads_of(fns, units, w.callee) else "no"
                    flags.append(f"MISMATCH {root} {f.name} {w.callee if kind == 'calls' else 'GUEST_CALL:' + w.callee} {r} C={show(cv)} asm={show(av)} "
                                 f"reads={reads} C {base}:{line} asm {s.where}"
                                 + (f" ({len(lst)} contexts)" if len(lst) > 1 else ""))
                if verbose:
                    print(f"CALL {f.name} {w.callee} {base}:{line} " +
                          " ".join(f"{r}:{st}" for r, st in sorted(reg_status.items())))
    for x in flags:
        print(x)
    if "--reasons" in sys.argv:
        for k, v in sorted(REASONS.items(), key=lambda kv: -kv[1]):
            print(f"REASON {v:5d} {k}")
    if show_unchecked:
        for x in unchecked:
            print(x)
    print(f"# C wrapper calls {stats['calls']} + direct GUEST_CALLs {stats['direct']}: matched to an asm call site {stats['matched']}, unchecked "
          f"{stats['unchecked']} (no call site of that callee in the root asm functions), no Next root "
          f"{stats['noroot']}; registers {stats['regs']}: agree {stats['agree']}, unresolved "
          f"{stats['unresolved']}, mismatch {stats['mismatch']}; flagged lines {len(flags)}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
