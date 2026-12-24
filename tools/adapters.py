#!/usr/bin/env python3
"""What a thin adapter `Next X(void)` does around its typed function, as C expressions over the entry registers.

    python3 tools/adapters.py show NAME...     the call, and what each register and flag holds afterwards
    python3 tools/adapters.py stats            how many adapters are read, and why the others are not

An adapter is straight-line glue (`FrontDirection res = front_direction_of(G(BattleObject, R5)); R0 = res.facing;
SET_FLAGS_CMP(0, res.pre);`). read() runs its statements symbolically: a register is the text of its value over the
entry's registers (`R5`) and the typed function's result (`result`, `result.facing`). tools/unwrap.py then writes the
same values into a `call_X` wrapper without any guest register, whatever the shape of the adapter (2026-12-22; before,
only `[R0 =] typed(R0, ...);` with SET_FLAGS_NZ/CMP of registers was understood, and 1,500 of 1,900 clean functions
stayed below level 3 because of one other callee).

Refused (Unread, with the reason): a branch or a return, a memory access or a second call in the adapter, a value that
is read before the typed call writes it.
"""
from __future__ import annotations

import dataclasses
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools" / "abi"), str(ROOT / "tools" / "verify")]

REG = re.compile(r"(?<![\w.>])(R(?:[0-9]|1[0-2])|SP|LR)\b")
IDENT = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)\b")
CALL = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)\s*\(")
DECL = re.compile(r"(?:static |const |struct )*[A-Za-z_]\w*(?: \*+|\*+ | )(?=[A-Za-z_]\w*\s*(?:=(?!=)|,|$))")
SCALAR = {"u32", "s32", "int", "unsigned", "uintptr_t"}      # a value kept in one of these is the 32-bit value itself
NOT_CALLS = {"G", "sizeof"}
MACROS = {"SET_FLAGS_NZ": 1, "SET_FLAGS_CMP": 2, "SET_FLAGS_ADD": 2}


class Unread(Exception):
    """An adapter read() cannot put into expressions: the reason."""


@dataclasses.dataclass
class Adapter:
    name: str
    typed: str                                   # the typed function
    args: list[str]                              # its arguments, over the entry registers
    rettype: str                                 # of the local that takes the result ("" when it is not kept in one)
    out: dict[str, str]                          # register -> its value afterwards, for the registers written
    kept: set[str]                               # registers the adapter restores to their entry value itself
    nz: str | tuple | None = None                # ('nz', x) ('cmp', a, b) ('add', a, b): what the N and Z flags are of
    cv: tuple | None = None                      # the same for V
    c: tuple | None = None                       # and C: as CV, or ('is', x) after `cpu.c = x`
    outs: list[str] = dataclasses.field(default_factory=list)     # declarations of locals the call fills (`&x`)
    late: set[str] = dataclasses.field(default_factory=set)       # entry registers and flags read after the typed call


def clean(text: str) -> str:
    return " ".join(re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S).split())


def split_top(text: str, sep: str) -> list[str]:
    out, depth, start = [], 0, 0
    for i, c in enumerate(text):
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == sep and depth == 0:
            out.append(text[start:i].strip())
            start = i + 1
    out.append(text[start:].strip())
    return [x for x in out if x]


def atom(x: str) -> bool:
    """X can stand inside a larger expression without parentheses."""
    if re.fullmatch(r"[\w.]+", x):
        return True
    if x[:1] == "(" and x[-1:] == ")":
        depth = 0
        for i, c in enumerate(x):
            depth += {"(": 1, ")": -1}.get(c, 0)
            if depth == 0:
                return i == len(x) - 1
    return False


def paren(x: str) -> str:
    return x if atom(x) else f"({x})"


def substitute(expr: str, values: dict[str, str]) -> str:
    """EXPR with each name of VALUES replaced by its value (never a field after `.` or `->`)."""
    def one(m: re.Match) -> str:
        v = values.get(m[1])
        if v is None:
            return m[0]
        whole = m.start() == 0 and m.end() == len(expr)
        return v if whole else paren(v)
    return IDENT.sub(one, expr)


def read(name: str, text: str) -> Adapter:
    """The adapter NAME from its body TEXT (`{ ... }`)."""
    body = clean(text)
    if not (body.startswith("{") and body.endswith("}")):
        raise Unread("no body")
    m = re.fullmatch(r"\{(.*?)\s*RETURN_TO_CALLER\(\);\s*\}", body)
    if not m:
        raise Unread("does not end in one RETURN_TO_CALLER()")
    code = re.sub(r"\b(ZERO|NEGATIVE|CARRY|OVERFLOW)_FLAG\(\)", r"ENTRY_\1", m[1])      # a flag as the entry's caller left it
    late: set[str] = set()
    env: dict[str, str] = {}          # a register or local -> its value text; a register not in it holds its entry value
    out: dict[str, str] = {}
    kept: set[str] = set()
    nz = cv = carry = None
    typed, args, rettype, outs = "", [], "", []
    open_locals: dict[str, str] = {}
    result_local = ""

    kinds: dict[str, str] = {}        # a local with a value -> its type
    given: list[str] = []             # the ones whose address the typed call takes

    def value(expr: str, ctype: str = "u32") -> str:
        """EXPR over the entry registers and `result`; runs the typed call when EXPR is or holds it."""
        nonlocal typed, args, rettype, result_local
        filled = re.findall(r"(?<=[(,])\s*&\s*(R\d+)\b(?=\s*[,)])", expr)      # `f(a, &R1)`: a local the call may fill
        for r in filled:
            outs.append(f"u32 left_{r.lower()} = {env.get(r, r)};")
            expr = re.sub(rf"&\s*{r}\b", f"&left_{r.lower()}", expr)
        calls = [c for c in CALL.finditer(expr) if c[1] not in NOT_CALLS and not re.fullmatch(r"[us](?:8|16|32)", c[1])]
        if re.search(r"\b(?:LDS?|ST)(?:8|16|32)\b|->|\[", expr):
            raise Unread("reads or writes memory itself")
        for am in re.finditer(r"(?:^|[(,=])\s*&\s*(\w+)\b", expr):      # the operator, not a bitwise and
            if am[1] in env:                 # `u32 r = R2; f(a, &r);`: a local with a first value that the call may change
                if typed or am[1] not in kinds or "result" in env[am[1]]:
                    raise Unread("the address of a local it has set")
                outs.append(f"{kinds[am[1]]}{'' if kinds[am[1]].endswith('*') else ' '}{am[1]} = {env[am[1]]};")
                given.append(am[1])
        if "?" in expr:
            raise Unread("a conditional value")
        for x in re.findall(r"\bENTRY_[A-Z]+\b", expr):
            if (carry if x == "ENTRY_CARRY" else cv if x == "ENTRY_OVERFLOW" else nz) is not None:
                raise Unread("a flag it has set")
        if typed:
            late.update(x for x in re.findall(r"\bENTRY_[A-Z]+\b|(?<![\w.>])R\d+\b", expr) if x not in env)
        if calls:
            if len(calls) != 1 or typed:
                raise Unread("calls more than one function")
            c = calls[0]
            depth, i = 0, c.end() - 1
            while True:
                depth += {"(": 1, ")": -1}.get(expr[i], 0)
                if depth == 0:
                    break
                i += 1
            if c[1].startswith("call_") or re.fullmatch(r"[A-Z_0-9]+", c[1]):
                raise Unread(f"calls {c[1]}")
            typed = c[1]
            args = [a if a.lstrip("& ") in given else substitute(a, env) for a in split_top(expr[c.end():i], ",")]
            for x in given:
                env[x] = x
            for r in filled:
                env[r] = out[r] = f"left_{r.lower()}"
            for v in open_locals:
                env[v] = v              # filled by the call: the local itself from here on
            expr = expr[:c.start()] + "result" + expr[i + 1:]
        for x in IDENT.findall(expr):
            if x in open_locals and x not in env and not calls:
                raise Unread(f"{x} is read before it is set")
        v = substitute(expr, env)
        if ctype not in SCALAR and ctype and not v.startswith("result"):
            v = f"({ctype})({v})" if not atom(v) else f"({ctype}){v}"
        return v

    code = re.sub(r"\b(R\d+)\s*(\+|-|\||&|<<|>>)=\s*([^;,]+)", r"\1 = \1 \2 (\3)", code)
    for st in split_top(code, ";"):
        if st.startswith("(") and st.endswith(")") and atom(st) and re.match(r"\(R\d+\s*=(?!=)", st):
            st = st[1:-1]                    # `(R0 = r.a, R1 = r.b);`
        if re.match(r"(?:if|for|while|do|switch|return|goto)\b", st) or st.startswith("{"):
            raise Unread("a branch, a loop or a return")
        f = re.fullmatch(r"(SET_FLAGS_\w+)\((.*)\)", st)
        if f:
            if f[1] not in MACROS:
                raise Unread(f"unknown {f[1]}")
            xs = [value(x) for x in split_top(f[2], ",")]
            if len(xs) != MACROS[f[1]]:
                raise Unread("flag arguments")
            if f[1] == "SET_FLAGS_NZ":
                nz = ("nz", xs[0])
            else:
                nz = cv = carry = ("cmp" if f[1] == "SET_FLAGS_CMP" else "add", xs[0], xs[1])
            continue
        f = re.fullmatch(r"cpu\s*\.\s*(c|v)\s*=(?!=)\s*(.*)", st)
        if f:
            if f[1] == "c":
                carry = ("is", value(f[2]))
            else:
                cv = ("is", value(f[2]))
            continue
        d = DECL.match(st)
        if d and not REG.match(st) and re.match(r"[A-Za-z_]\w*\s*(?:=(?!=)|,|$)", st[d.end():]):
            ctype = d[0].strip()
            for item in split_top(st[d.end():], ","):
                n = re.match(r"(\w+)\s*(?:=(?!=)\s*(.*))?$", item)
                if not n:
                    raise Unread("a declaration it cannot read")
                if n[2] is None:
                    open_locals[n[1]] = ctype
                    outs.append(f"{ctype}{'' if ctype.endswith('*') else ' '}{n[1]};")
                    continue
                had = typed
                bare = ctype.replace("const ", "").replace("static ", "").strip()
                v = value(n[2], bare)
                if typed != had and v == "result":
                    rettype = bare
                    env[n[1]] = "result"
                else:
                    env[n[1]] = v
                    kinds[n[1]] = ctype
            continue
        parts = split_top(st, ",")
        if all(re.match(r"(?:R(?:[0-9]|1[0-2])|LR|SP)\s*=(?!=)", p) for p in parts):
            for p in parts:
                reg, expr = (x.strip() for x in p.split("=", 1))
                chain = re.fullmatch(r"((?:R\d+\s*=\s*)+)(.*)", expr)
                regs = [reg]
                if chain:
                    regs += re.findall(r"R\d+", chain[1])
                    expr = chain[2]
                v = value(expr)
                for r in regs:
                    env[r] = v
                    out[r] = v
            continue
        a = re.fullmatch(r"(\w+)\s*=(?!=)\s*(.*)", st)
        if a and a[1] in open_locals | env.keys():
            env[a[1]] = value(a[2])
            continue
        if CALL.match(st):
            v = value(st, "")
            if v != "result":
                raise Unread("a call with something around it")
            continue
        if st.startswith("(void)"):
            continue
        raise Unread(f"statement: {st[:40]}")
    if not typed:
        raise Unread("no typed call")
    for r in list(out):
        if out[r] == r:
            kept.add(r)
            del out[r]
    if "SP" in out or "LR" in out:
        raise Unread("changes SP or LR")
    used = " ".join(args + list(out.values()) + [x for f in (nz, cv, carry) if f for x in f[1:]])
    outs = [o for o in outs if re.search(rf"\b{re.escape(o.split('=')[0].rstrip('; ').split()[-1].lstrip('*'))}\b", used)]
    return Adapter(name, typed, args, rettype, out, kept, nz, cv, carry, outs, late)


def number(x: str) -> int | None:
    m = re.fullmatch(r"\(?(0[xX][0-9a-fA-F]+|\d+)[uU]?\)?", x)
    return int(m[1], 0) & 0xFFFFFFFF if m else None


def flag(f: tuple | None, which: str) -> str:
    """The C expression (bool) of flag WHICH (z n c v) after F, an Adapter's nz or cv."""
    if f is None:
        raise Unread("a flag the adapter does not set")
    if f[0] == "is":
        n = number(f[1])
        return f"{paren(f[1])} != 0" if n is None else "true" if n else "false"
    if f[0] == "nz":
        x = f[1]
        n = number(x)
        if n is not None:
            return "true" if (n == 0 if which == "z" else n >> 31) else "false"
        return f"{paren(x)} == 0" if which == "z" else f"(s32){paren(x)} < 0"
    a, b = f[1], f[2]
    na, nb = number(a), number(b)
    if na is not None and nb is not None:
        r = (na - nb if f[0] == "cmp" else na + nb) & 0xFFFFFFFF
        v = ((na ^ nb) & (na ^ r) if f[0] == "cmp" else ~(na ^ nb) & (na ^ r)) >> 31 & 1
        c = na >= nb if f[0] == "cmp" else r < na
        return "true" if {"z": r == 0, "n": r >> 31, "c": c, "v": v}[which] else "false"
    if nb == 0:
        return {"z": f"{paren(a)} == 0", "n": f"(s32){paren(a)} < 0", "c": "true" if f[0] == "cmp" else "false", "v": "false"}[which]
    ua, ub = f"(u32){paren(a)}", f"(u32){paren(b)}"
    if f[0] == "cmp":
        return {"z": f"{ua} == {ub}", "n": f"(s32)({ua} - {ub}) < 0", "c": f"{ua} >= {ub}",
                "v": f"((({ua} ^ {ub}) & ({ua} ^ ({ua} - {ub}))) >> 31) != 0"}[which]
    return {"z": f"{ua} + {ub} == 0", "n": f"(s32)({ua} + {ub}) < 0", "c": f"{ua} + {ub} < {ua}",
            "v": f"((~({ua} ^ {ub}) & ({ua} ^ ({ua} + {ub}))) >> 31) != 0"}[which]


def all_adapters(game: Path = ROOT / "cport" / "src" / "game"):
    """(lint function, Adapter or the reason it is not read) for every adapter of the tree."""
    import lint
    for f in lint.lint([str(game)]):
        if f.kind == "adapter" and not f.static and not f.exception:
            try:
                yield f, read(f.name, f.text)
            except Unread as e:
                yield f, str(e)


def main() -> None:
    if sys.argv[1:2] == ["show"]:
        want = set(sys.argv[2:])
        for f, a in all_adapters():
            if f.name in want:
                print(f.name, "in", f.file)
                print(f"  {a}" if isinstance(a, str) else
                      f"  {a.typed}({', '.join(a.args)}) -> {a.rettype or 'its own type'}\n  out {a.out}\n  kept {sorted(a.kept)}\n"
                      f"  nz {a.nz}\n  v {a.cv}\n  c {a.c}\n  locals {a.outs}")
        return
    from collections import Counter
    c = Counter()
    for f, a in all_adapters():
        c["read" if not isinstance(a, str) else re.sub(r"(calls|statement:|unknown) .*", r"\1 ...", a)] += 1
    for k, n in c.most_common():
        print(n, k)


if __name__ == "__main__":
    main()
