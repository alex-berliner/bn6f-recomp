#!/usr/bin/env python3
"""Results nobody reads: a typed function stops returning the registers and flags that no caller of the original looks at.

  tools/dead_results.py stats              parts that change, parts left by reason
  tools/dead_results.py show NAME...       the diff of those parts
  tools/dead_results.py apply [NAME...] [--skip FILE]  rewrite cport/src/game in place (all parts without NAME; no test)

No model. A converted function often returns what the original left in r0-r3 and the flags, in a struct with the fields r0, r1,
because the lifted contract lists them as outputs. contract_outputs.real_outputs() says which of them some caller reads
(checked at run time by tools/verify/check_reads.py). For the others the pass deletes, in this order:

  the adapter's `R1 = result.r1;` and `SET_FLAGS_NZ(...)`        when nothing reads that register or those flags
  the field, and every statement that only fills it              the struct belongs to this part and nothing else reads the field
  the struct, when one field is left (its value is returned) or none (the function returns void)
  locals, parameters and static functions with no use left       the parameter's function is static, its calls are in this part
  sentences of the comments that name a deleted register

A value is only deleted when computing it does nothing else: reads of memory and arithmetic. A call stays as a statement.
What the pass cannot follow leaves the part as it is, with the reason in `stats`. The proof of each part is farm.py's test.
"""
from __future__ import annotations

import argparse
import difflib
import os
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / d) for d in ("tools", "tools/abi", "tools/verify", "tools/convert")]
import cformat  # noqa: E402
import contract_outputs as co  # noqa: E402
import struct_pass as sp  # noqa: E402

GAME = ROOT / "cport" / "src" / "game"
HEAD = re.compile(r"^/\* ── (\w+) ── \*/[^\n]*\n", re.M)
PURE = {"G", "LD8", "LD16", "LD32", "LDS8", "LDS16", "sizeof", "u8", "u16", "u32", "s8", "s16", "s32", "bool", "uintptr_t"}
FLAG_SETTERS = {"SET_FLAGS_NZ": {"nz"}, "SET_FLAGS_CMP": {"nz", "c", "v"}, "SET_FLAGS_ADD": {"nz", "c", "v"}}
FLAG_VARS = {"N": "nz", "Z": "nz", "C": "c", "V": "v", "FLAG_N": "nz", "FLAG_Z": "nz", "FLAG_C": "c", "FLAG_V": "v"}
WORD = r"[A-Za-z_]\w*"


class Left(Exception):
    """The part stays as it is; the reason."""


def cut(text: str, lo: int, hi: int) -> str:
    """TEXT without [lo, hi), and without the line when nothing else is on it (a comment behind the statement goes too)."""
    a = text.rfind("\n", 0, lo) + 1
    z = text.find("\n", hi)
    z = len(text) if z < 0 else z
    rest = text[hi:z]
    if not text[a:lo].strip() and re.fullmatch(r"\s*(?:/\*[^\n]*?\*/|//[^\n]*)?\s*", rest):
        return text[:a] + text[z + 1:]
    return text[:lo] + text[hi:]


_statics: set[str] = set()      # the static functions of the part at hand
_pure: set[str] = set()         # the static functions of the part at hand that only compute (pure_functions)


def pure_functions(text: str) -> set[str]:
    """The static functions of the part that read and compute, and change nothing but their own locals."""
    import lint
    b = sp.blank(text)
    body = {f.name: b[f.body[0]:f.body[1]] for f in lint.scan_file("part.c", text) if f.static and f.kind == "typed" and f.body[1]}
    out = set(body)
    while True:
        bad = set()
        for n in out:
            t = body[n]
            own = set(re.findall(rf"(?:^|[;{{}}(])\s*(?:const\s+)?{WORD}\s+({WORD})\s*[;=]", t))
            sets = re.findall(rf"([\w.\]\[>)*-]+)\s*(?:[-+*/|&^]|<<|>>)?=(?!=)", re.sub(r"[=!<>]=", "  ", t))
            if any(c not in PURE | out and c not in ("if", "while", "for", "switch", "return") for c in re.findall(rf"\b({WORD})\s*\(", t)) \
                    or any(re.split(r"\.", x)[0] not in own for x in sets) or re.search(r"\+\+|--|\bREG_|\bwhile\b|\bfor\b|\*\s*\w+\s*=(?!=)", t) or re.search(r"\b(?:R\d+|LR|SP)\b", t):
                bad.add(n)
        if not bad:
            return out
        out -= bad


def impure(expr: str) -> list[str]:
    """The calls and changes in an expression (blanked) that are more than arithmetic and reads."""
    out = [m[1] for m in re.finditer(rf"\b({WORD})\s*\(", expr) if m[1] not in PURE and m[1] not in _pure]
    if re.search(r"\+\+|--|(?<![=!<>])=(?!=)", expr):
        out.append("=")
    if re.search(r"\bREG_|0[xX]0?4[0-9A-Fa-f]{6}\b|\bA_REG", expr):
        out.append("hardware register")
    return out


def statement_end(b: str, at: int) -> int:
    depth = 0
    for k in range(at, len(b)):
        if b[k] in "([{":
            depth += 1
        elif b[k] in ")]}":
            depth -= 1
            if depth < 0:
                break
        elif b[k] == ";" and depth == 0:
            return k + 1
    raise Left("a statement without an end")


def starts_statement(b: str, at: int) -> bool:
    """Is AT the start of a statement of a block (not the only statement of an `if` without braces)?"""
    before = b[:at].rstrip()
    return before.endswith((";", "{", "}"))


def drop_statement(text: str, at: int, value: tuple[int, int] | None) -> str:
    """TEXT without the statement at AT; when its VALUE is a call, the call alone stays."""
    b = sp.blank(text)
    end = statement_end(b, at)
    if value:
        v = b[value[0]:value[1]].strip()
        bad = impure(v)
        if bad:
            m = re.match(rf"({WORD})\s*\(", v)
            z = sp.match_paren(v, v.index("(")) if m else -1
            if not m or m[1] in PURE or m[1] in _pure:
                raise Left("a dropped value has a side effect")
            if not re.fullmatch(rf"\s*(?:\.{WORD})*\s*", v[z + 1:]):
                raise Left("a dropped value has a side effect")
            lo = value[0] + (len(b[value[0]:value[1]]) - len(b[value[0]:value[1]].lstrip()))
            return text[:at] + text[lo:lo + z + 1] + ";" + text[end:]
    if starts_statement(b, at):
        return cut(text, at, end)
    before = b[:at].rstrip()
    if before.endswith((")", "else")):
        return text[:at] + "{ }" + text[end:]
    raise Left("a statement in an unknown place")


def struct_def(b: str, name: str) -> tuple[int, int, int, int] | None:
    """(start, body start, body end, end) of `typedef struct { ... } NAME;`."""
    for m in re.finditer(r"\btypedef\s+struct\s*(?:\w+\s*)?\{", b):
        z = sp.match_paren(b, m.end() - 1)
        n = re.match(rf"\s*{name}\s*;", b[z + 1:])
        if n:
            return m.start(), m.end(), z, z + 1 + n.end()
    return None


def fields(b: str, lo: int, hi: int) -> list[tuple[str, str, int, int]]:
    """(type, name, start, end) of the fields; several names in one declaration share its range."""
    out, at = [], lo
    for m in re.finditer(r";", b[lo:hi]):
        end = lo + m.end()
        decl = b[at:end - 1]
        start = at + len(decl) - len(decl.lstrip())
        d = re.fullmatch(rf"((?:const\s+|struct\s+)*{WORD})\s*(\**)\s*({WORD}(?:\s*,\s*{WORD})*)", decl.strip())
        if not d:
            raise Left("a struct field that is no plain declaration")
        for n in d[3].split(","):
            out.append((f"{d[1]} {d[2]}".strip(), n.strip(), start, end))
        at = end
    return out


def of_struct(b: str, struct: str, after: str = r"") -> list[re.Match]:
    """The uses `v<after>` of the locals of type STRUCT, each only inside the block that declares it."""
    out = {}
    for d in re.finditer(rf"\b{struct}\s+({WORD})\s*[;=]", b):
        depth, k = 0, d.end()
        while k < len(b) and depth >= 0:
            depth += (b[k] == "{") - (b[k] == "}")
            k += 1
        for m in re.compile(rf"(?<![\w.>])\b{d[1]}\b{after}").finditer(b, d.start(1), k):
            out[m.start()] = m
    return [out[k] for k in sorted(out)]


def function_of(b: str, name: str) -> re.Match:
    """The definition `static T NAME(...) {` of the part."""
    ms = list(re.finditer(rf"^(static\s+(?:inline\s+)?)((?:struct\s+)?{WORD}\s*\**)\s*\b{name}\s*\(", b, re.M))
    ms = [m for m in ms if re.match(r"\s*\{", b[sp.match_paren(b, m.end() - 1) + 1:])]
    if len(ms) != 1:
        raise Left("the typed function is not static in this part")
    return ms[0]


def adapter(b: str, name: str) -> tuple[int, int]:
    m = re.search(rf"^Next {name}\(void\)\s*\{{", b, re.M)
    if not m:
        raise Left("no adapter")
    return m.end(), sp.match_paren(b, m.end() - 1)


def dead_lines(text: str, name: str, real: set[str], change: set[str]) -> tuple[str, set[str]]:
    """The adapter without the writes nobody reads; and the registers and flags they were."""
    gone: set[str] = set()
    b = sp.blank(text)                          # does it call anything outside itself? (that may use guest registers inside)
    own = PURE | set(FLAG_SETTERS) | _statics | {name, "if", "while", "for", "switch", "return", "RETURN_TO_CALLER", "void"}
    guest = set(re.findall(rf"\b({WORD})\s*\(", b)) - own
    while True:
        b = sp.blank(text)
        lo, hi = adapter(b, name)
        if not re.search(r"\bRETURN_TO_CALLER\(\);\s*$", b[lo:hi]) or len(re.findall(r"\bRETURN_TO_CALLER\b|\breturn\b|\bTAIL", b[lo:hi])) != 1:
            raise Left("the adapter does not end in one RETURN_TO_CALLER")
        for m in reversed(list(re.finditer(rf"(?<![\w.>])(?:R(\d+)|({'|'.join(FLAG_VARS)}))\s*=(?!=)|\b({'|'.join(FLAG_SETTERS)})\s*\(", b[lo:hi]))):
            at = lo + m.start()
            what = {f"r{m[1]}"} if m[1] else {FLAG_VARS[m[2]]} if m[2] else FLAG_SETTERS[m[3]]
            if what & real or not starts_statement(b, at):
                continue
            if not what <= change and guest:
                continue                                        # it puts a register back that a call in between changed
            end = statement_end(b, at)
            after = b[end:hi]
            if m[1] and re.search(rf"\bR{m[1]}\b", after) or re.search(r"\bGUEST_CALL\b", after):
                continue
            if m[1] or m[2]:
                value = (lo + m.end(), end - 1)
            else:
                value = (lo + m.end(), sp.match_paren(b, lo + m.end() - 1))
                if impure(b[value[0]:value[1]]):
                    continue
            text = drop_statement(text, at, value)
            gone |= what
            break
        else:
            return text, gone


def initialisers(b: str, struct: str, var: str | None) -> list[tuple[int, int]]:
    """The `{ ... }` that fill a STRUCT: `(S){...}` and `S x = {...}`."""
    out = []
    for m in re.finditer(rf"\(\s*{struct}\s*\)\s*\{{|\b{struct}\s+{WORD}\s*=\s*\{{", b):
        out.append((m.end() - 1, sp.match_paren(b, m.end() - 1)))
    return out


def drop_field(text: str, struct: str, field: str) -> str:
    """TEXT without FIELD of STRUCT, which nothing reads."""
    while True:                                                 # the statements that fill it
        b = sp.blank(text)
        m = next(iter(of_struct(b, struct, rf"\.{field}\b(?:\.{WORD})*\s*=(?!=)")), None)
        if m is None:
            break
        end = statement_end(b, m.start())
        text = drop_statement(text, m.start(), (m.end(), end - 1))
    b = sp.blank(text)
    d = struct_def(b, struct)
    assert d
    fs = fields(b, d[1], d[2])
    order = [f[1] for f in fs]
    for lo, hi in reversed(initialisers(b, struct, None)):
        items = [r for r in sp.split_top(b, lo + 1, hi) if b[r[0]:r[1]].strip()]
        named = [re.match(rf"\s*\.({WORD})\s*=", b[x:y]) for x, y in items]
        if any(named) and not all(named):
            raise Left("an initialiser with and without names")
        which = [i for i, k in enumerate(named) if k and k[1] == field] if any(named) else [order.index(field)] if order.index(field) < len(items) else []
        for i in which:
            x, y = items[i]
            if impure(b[x:y].split("=", 1)[1] if named[i] else b[x:y]):
                raise Left("a dropped value has a side effect")
            if len(items) == 1:
                text = text[:x] + "0" + text[y:] if len(order) > 1 else text[:lo + 1] + text[hi:]
            elif i + 1 < len(items):
                text = text[:x] + (" " if text[x] == " " else "") + text[items[i + 1][0]:].lstrip(" ")
            else:
                text = text[:items[i - 1][1]] + text[y:]
    b = sp.blank(text)
    if of_struct(b, struct, rf"\.{field}\b"):
        raise Left("a dropped field is still used")
    d = struct_def(b, struct)
    assert d
    t, n, lo, hi = next(f for f in fields(b, d[1], d[2]) if f[1] == field)
    same = [f[1] for f in fields(b, d[1], d[2]) if f[2] == lo]
    if len(same) == 1:
        return cut(text, lo, hi)
    return text[:lo] + t + " " + ", ".join(x for x in same if x != field) + ";" + text[hi:]


def whole_uses(b: str, struct: str) -> None:
    """STRUCT is only a result: locals of it, returned whole or read by field. Anything else ends the pass."""
    for m in of_struct(b, struct, r"(?!\s*\.)"):
        before, after = b[:m.start()].rstrip(), b[m.end():].lstrip()
        if not (before.endswith(struct) or before.endswith("return") and after.startswith(";") or after.startswith("=") and not after.startswith("==")):
            raise Left("the result struct is used as a whole")
    if re.search(rf"\b{struct}\s*(?:\*|{WORD}\s*[,)\[])|\({struct}\s*,", b):
        raise Left("the result struct is used as a whole")


def to_void(text: str, struct: str, fn: str) -> str:
    """No field left: FN returns nothing."""
    b = sp.blank(text)
    if len(re.findall(rf"^static[^\n;{{]*\b{struct}\s+{WORD}\s*\(", b, re.M)) != 1:
        raise Left("two functions return the result struct")
    m = function_of(b, fn)
    text = text[:m.start(2)] + "void " + text[m.start(2) + len(m[2]):].lstrip(" ")
    while True:
        b = sp.blank(text)
        m = re.search(rf"\breturn\s*(\(\s*{struct}\s*\)\s*\{{)", b)
        if m:
            z = sp.match_paren(b, m.end() - 1)
            if b[m.end():z].strip(" 0\n"):
                raise Left("a dropped value has a side effect")
            text = text[:m.start()] + "return" + text[z + 1:]
            continue
        m = re.search(rf"\b{struct}\s+({WORD})\s*(;|=)", b)
        if not m:
            break
        v = m[1]
        end = statement_end(b, m.start())
        value = b[m.end():end - 1].strip() if m[2] == "=" else ""
        if value and not value.startswith("{"):                 # the adapter's `S result = fn(...)`, or a helper's
            if not re.match(rf"{WORD}\s*\(", value):
                raise Left("the result struct is used as a whole")
            text = drop_statement(text, m.start(), (m.end(), end - 1))
        else:
            if value.strip("{} 0\n"):
                raise Left("a dropped value has a side effect")
            text = cut(text, m.start(), end)
        depth, k = 0, m.start()                                 # `return v;` of the same block
        t = sp.blank(text)
        while k < len(t) and depth >= 0:
            depth += (t[k] == "{") - (t[k] == "}")
            k += 1
        text = text[:m.start()] + re.sub(rf"\breturn\s+{v}\s*;", "return;", text[m.start():k]) + text[k:]
    b = sp.blank(text)
    d = struct_def(b, struct)
    if d:
        text = cut(text, d[0], d[3])
    b = sp.blank(text)
    if re.search(rf"\b{struct}\b", b):
        raise Left("the result struct is used as a whole")
    m = function_of(b, fn)                                      # a `return;` at the very end says nothing
    lo = b.index("{", sp.match_paren(b, m.end() - 1))
    hi = sp.match_paren(b, lo)
    r = re.search(r"\breturn;\s*$", b[lo:hi])
    if r and starts_statement(b, lo + r.start()):
        text = cut(text, lo + r.start(), lo + r.start() + 7)
    return text


def to_scalar(text: str, struct: str) -> str:
    """One field left: its value is the result."""
    b = sp.blank(text)
    d = struct_def(b, struct)
    assert d
    (typ, field, _, _), = fields(b, d[1], d[2])
    whole_uses(b, struct)
    for lo, hi in reversed(initialisers(b, struct, None)):
        inner = b[lo + 1:hi]
        k = re.match(rf"\s*\.{field}\s*=", inner)
        x = lo + 1 + (k.end() if k else 0)
        value = text[x:hi].strip().rstrip(",").strip() or "0"
        cast = re.search(rf"\(\s*{struct}\s*\)\s*$", b[:lo])
        simple = re.fullmatch(r"[\w.>\-]+|\w+\(.*\)", value, re.S) or not cast or re.search(r"\breturn\s*$", b[:cast.start()])
        text = text[:cast.start() if cast else lo] + (value if simple else f"({value})") + text[hi + 1:]
        b = sp.blank(text)
    for m in reversed(of_struct(b, struct, rf"\.{field}\b")):
        text = text[:m.start()] + m[0].split(".")[0] + text[m.end():]
    b = sp.blank(text)
    for fn in set(re.findall(rf"\b{struct}\s+({WORD})\s*\(", b)):             # `fn(...).r0`
        for m in reversed(list(re.finditer(rf"\b{fn}\s*\(", b))):
            z = sp.match_paren(b, m.end() - 1)
            if u := re.match(rf"\s*\.{field}\b", b[z + 1:]):
                text = text[:z + 1] + text[z + 1 + u.end():]
    b = sp.blank(text)
    d = struct_def(b, struct)
    assert d
    text = cut(text, d[0], d[3])
    b = sp.blank(text)
    sep = "" if typ.endswith("*") else " "
    for m in reversed(list(re.finditer(rf"\b{struct}\b\s*", b))):
        text = text[:m.start()] + typ + sep + text[m.end():]
    return text


def dead_locals(text: str, before: set[str]) -> str:
    """TEXT without locals nothing reads, and without static functions nothing calls (those of BEFORE had a use)."""
    import lint
    while True:
        b = sp.blank(text)
        for fn in lint.scan_file("part.c", text):
            if not fn.body or fn.kind != "typed":
                continue
            lo, hi = fn.body
            if fn.static and len(re.findall(rf"\b{fn.name}\b", b)) == 1:
                a = re.search(rf"^static[^\n;{{}}]*\b{fn.name}\s*\(", b, re.M)
                if a and fn.name in before:
                    start = a.start()
                    c = re.search(r"/\*(?:(?!\*/).)*\*/[ \t]*\n$", text[:start], re.S)
                    if c and not HEAD.match(text[c.start():]) and "generated wrappers of" not in c[0]:
                        start = c.start()
                    tail = hi + 1
                    while text[tail:tail + 1] == "\n":
                        tail += 1
                    text = text[:start] + text[tail:]
                    break
            hit = None
            for m in re.finditer(rf"(?<=[;{{}}])\s*((?:const\s+|struct\s+)*{WORD}(?:\s*\*+\s*|\s+))({WORD})\s*(=(?!=)|;)", b[lo:hi]):
                if m[1].split()[0] in ("return", "goto", "else", "typedef", "enum", "static", "volatile"):
                    continue
                at = lo + m.start(1)
                depth, k = 0, at - 1
                while depth >= 0 and k > lo:
                    depth += (b[k] == "}") - (b[k] == "{")
                    k -= 1
                if re.search(r"\b(?:struct|union)\s*\w*\s*$", b[:k + 1]):
                    continue                        # a field, not a local
                end = statement_end(b, at)
                uses = [u for u in re.finditer(rf"(?<![\w.>])\b{m[2]}\b", b[lo:hi]) if not at <= lo + u.start() < end]
                sets = [u for u in uses if re.match(r"\s*=(?!=)", b[lo + u.end():]) and starts_statement(b, lo + u.start())]
                if len(sets) != len(uses):
                    continue
                if sets:
                    s = lo + sets[-1].start()
                    e = statement_end(b, s)
                    hit = (s, (b.index("=", s) + 1, e - 1))
                else:
                    hit = (at, (b.index("=", at) + 1, end - 1) if m[3] == "=" else None)
                break
            if hit:
                text = drop_statement(text, *hit)
                break
        else:
            return text


def dead_params(text: str, fn: str) -> str:
    """The parameters of static FN that nothing reads, gone from it and from its calls."""
    while True:
        b = sp.blank(text)
        m = function_of(b, fn)
        lo, hi = m.end(), sp.match_paren(b, m.end() - 1)
        body = b.index("{", hi)
        end = sp.match_paren(b, body)
        ps = [r for r in sp.split_top(b, lo, hi) if b[r[0]:r[1]].strip() not in ("", "void")]
        k = next((i for i, (x, y) in enumerate(ps) if not re.search(rf"(?<![\w.>])\b{re.findall(WORD, b[x:y])[-1]}\b", b[body:end])), None)
        if k is None:
            return text
        calls = [c for c in re.finditer(rf"\b{fn}\s*\(", b) if c.end() != m.end()]
        if len(calls) != len(re.findall(rf"\b{fn}\b", b)) - 1:
            return text
        for c in sorted([*calls, m], key=lambda c: -c.end()):
            x, y = c.end(), sp.match_paren(b, c.end() - 1)
            rs = sp.split_top(b, x, y)
            if len(rs) != len(ps) or c is not m and impure(b[rs[k][0]:rs[k][1]]):
                return text
            keep = [text[p:q].strip() for i, (p, q) in enumerate(rs) if i != k]
            text = text[:x] + (", ".join(keep) or ("void" if c is m else "")) + text[y:]


def unused_value(text: str, fn: str) -> str:
    """Static FN returns a plain value and its only call drops it: FN returns nothing."""
    b = sp.blank(text)
    m = function_of(b, fn)
    uses = [u for u in re.finditer(rf"\b{fn}\b", b) if u.end() != m.end() - 1 and b[u.end():m.end()].strip() != "("]
    if m[2].strip() == "void" or not uses or any(not starts_statement(b, u.start()) or b[sp.match_paren(b, b.index("(", u.end())) + 1:].lstrip()[:1] != ";" for u in uses):
        return text
    lo = b.index("{", sp.match_paren(b, m.end() - 1))
    hi = sp.match_paren(b, lo)
    for r in reversed(list(re.finditer(r"\breturn\b", b[lo:hi]))):
        at = lo + r.start()
        end = statement_end(b, at)
        value = b[at + 6:end - 1].strip()
        last = not b[end:hi].strip()
        if impure(value):
            if not re.match(rf"{WORD}\s*\(", value) or sp.match_paren(value, value.index("(")) != len(value) - 1:
                raise Left("a dropped value has a side effect")
            call = text[at + 6:end].strip()
            ind = re.search(r"[ \t]*$", text[:at])[0]
            if last:
                text = text[:at] + call + text[end:]
            elif starts_statement(b, at):
                text = text[:at] + call + "\n" + ind + "return;" + text[end:]
            else:
                text = text[:at] + "{ " + call + " return; }" + text[end:]
        elif last and starts_statement(b, at):
            text = cut(text, at, end)
        else:
            text = text[:at] + "return;" + text[end:]
    return text[:m.start(2)] + "void " + text[m.start(2) + len(m[2]):].lstrip(" ")


def empty_ifs(text: str) -> str:
    """TEXT without the `if`s (and `else`s) whose blocks became empty and whose condition only reads."""
    while True:
        b = sp.blank(text)
        for m in re.finditer(r"\bif\s*\(", b):
            z = sp.match_paren(b, m.end() - 1)
            e = re.match(r"\s*\{\s*\}(\s*else\s*\{\s*\})?(?!\s*else\b)", b[z + 1:])
            if e and starts_statement(b, m.start()) and not impure(b[m.end():z]):
                text = cut(text, m.start(), z + 1 + e.end())
                break
        else:
            m = re.search(r"\s*\belse\s*\{\s*\}", b)
            if not m:
                return text
            text = text[:m.start()] + text[m.end():]


def says_returns(text: str, first: str) -> str:
    """The comment in front of a function that now returns nothing, without its sentences `Returns ...`."""
    for m in reversed(list(re.finditer(rf"(/\*(?:(?!\*/).)*\*/)\n(static (?:inline )?void ({WORD})\()", text, re.S))):
        if re.search(rf"\bvoid {m[3]}\(", first) or not re.search(r"\b[Rr]eturn", m[1]) or "──" in m[1] or "generated wrapper" in m[1]:
            continue
        flat = re.split(r"(?<=\.)\s+", re.sub(r"\n[ \t]*\*(?!/) ?", "\n", m[1][2:-2]).strip())
        keep = [re.sub(r"\s+", " ", x) for x in flat if not re.search(r"\b[Rr]eturn(?:s|ed)?\b", x)]
        import textwrap
        new = "/* " + "\n * ".join(textwrap.wrap(" ".join(keep), 100)) + " */\n" if keep else ""
        text = text[:m.start()] + new + text[m.start(2):]
    return text


def comments(text: str, gone: set[str]) -> str:
    """The comments without the sentences that speak of a register or flag the function no longer returns."""
    regs = [g for g in gone if g[0] == "r"]
    pats = [rf"\b{r}\b" for r in regs]
    if gone & {"nz", "c", "v"}:
        pats += [r"\bflags?\b(?![\s_]*(?:0x|bit|word))(?=[^.]*\b(?:N|Z|C|V|NZ|carry|leaves?|left|caller|CMP|SUBS|original)\b)", r"\bN/Z\b", r"\bN and Z\b", r"\bCMP\b", r"\bSET_FLAGS", r"^\s*[Ff]lags\b", r"\bC and V\b", r"\b(?:SUBS|ADDS|MOVS|NZCV)\b"]
    if not pats:
        return text
    bad = re.compile("|".join(pats))

    def one(m: re.Match) -> str:
        c = m[0]
        if not bad.search(c) or "──" in c or "generated wrapper" in c or "register form" in c.lower() or "leftover unused" in c:
            return c
        inner = re.sub(r"\n[ \t]*\*(?!/) ?", "\n", c[2:-2])
        flat = [s for s in re.split(r"(?<=\.)\s+|\n\s*\n", inner.strip()) if s.strip()]
        keep = []
        for s in flat:                                          # a sentence, or the clauses of it that still hold
            cs = [x for x in s.split(";") if not bad.search(re.sub(r"\([^)]*=[^)]*\)", "", x))]
            t = re.sub(r"\s+", " ", ";".join(cs)).strip(" ;") if cs and cs[0] == s.split(";")[0] else ""
            if t:
                keep.append(t if t.endswith((".", ":")) or len(flat) == 1 and not s.endswith(".") else t + ".")
        if [re.sub(r"\W+", "", k) for k in keep] == [re.sub(r"\W+", "", s) for s in flat]:
            return c
        if not keep:
            return "\0"
        import textwrap
        ind = re.search(r"[ \t]*$", text[:m.start()])[0]
        ls = textwrap.wrap(" ".join(keep), 100 - len(ind))
        return "/* " + f"\n{ind} * ".join(ls) + " */"
    text = re.sub(r"/\*.*?\*/", one, text, flags=re.S)
    return re.sub(r"[ \t]*\0(?=[ \t]*\n)", "", re.sub(r"^[ \t]*\0[ \t]*\n", "", text, flags=re.M)).replace("\0", "")


def rewrite(text: str, name: str, real: set[str], change: set[str]) -> str:
    """The part TEXT (its header line included) without what no caller reads."""
    first = text
    b = sp.blank(text)
    import lint
    if any(f.exception for f in lint.scan_file("part.c", text) if not f.name.startswith("call_")):
        raise Left("register form")
    statics = {f.name for f in lint.scan_file("part.c", text) if f.static}
    used = {n for n in statics if len(re.findall(rf"\b{n}\b", b)) > 1}
    _statics.clear()
    _statics.update(statics)
    _pure.clear()
    _pure.update(pure_functions(text))
    text, gone = dead_lines(text, name, real, change)
    if not gone:
        raise Left("every result is read")
    b = sp.blank(text)
    lo, hi = adapter(b, name)
    m = re.search(rf"\bstruct\s+({WORD})\s+{WORD}\s*=\s*{WORD}\s*\(", b[lo:hi])
    if m and (d := re.search(rf"^struct\s+{m[1]}\s*\{{", b, re.M)):       # `struct NAME {...};` as a typedef
        z = sp.match_paren(b, d.end() - 1)
        text = text[:d.start()] + "typedef struct {" + text[d.end():z + 1] + f" {m[1]}" + text[z + 1:]
        text = re.sub(rf"\bstruct\s+{m[1]}\b", m[1], text)
    b = sp.blank(text)
    lo, hi = adapter(b, name)
    for m in list(re.finditer(rf"\b({WORD})\s+({WORD})\s*=\s*({WORD})\s*\(", b[lo:hi])):
        struct, var, fn = m[1], m[2], m[3]
        d = struct_def(b, struct)
        if d is None or not re.search(rf"^static[^\n;{{]*\b{struct}\s+{fn}\s*\(", b, re.M):
            continue
        whole_uses(b, struct)
        reads = set()
        for u in of_struct(b, struct, rf"\.({WORD})(?:\.{WORD})*\s*(=(?!=))?"):
            if not u[2]:
                reads.add(u[1])
        reads |= set(re.findall(rf"\b{fn}\([^;]*\)\.({WORD})", b))
        fs = [f[1] for f in fields(b, d[1], d[2])]
        for f in fs:
            if f not in reads:
                text = drop_field(text, struct, f) if len(fields(sp.blank(text), *struct_def(sp.blank(text), struct)[1:3])) > 1 else drop_last(text, struct, f)
        left = [f for f in fs if f in reads]
        if not left:
            text = to_void(text, struct, fn)
        elif len(left) == 1:
            text = to_scalar(text, struct)
        b = sp.blank(text)
        break
    else:                                       # `u32 result = fn(...)` with nothing reading it: a plain call
        pass
    text = dead_locals(text, used)
    b = sp.blank(text)
    lo, hi = adapter(b, name)
    for fn in dict.fromkeys(re.findall(rf"\b({WORD})\s*\(", b[lo:hi])):
        if re.search(rf"^static[^\n;{{]*\b{fn}\s*\(", b, re.M):
            text = dead_params(text, fn)
        if re.search(rf"^static[^\n;{{]*\b{fn}\s*\(", b, re.M):
            text = unused_value(text, fn)
    n = None
    while n != text:                            # what fed only the deleted code goes as well
        n = text
        text = dead_locals(empty_ifs(text), used)
        b = sp.blank(text)
        lo, hi = adapter(b, name)
        for fn in dict.fromkeys(re.findall(rf"\b({WORD})\s*\(", b[lo:hi])):
            if re.search(rf"^static[^\n;{{]*\b{fn}\s*\(", b, re.M):
                text = dead_params(text, fn)
    lo, hi = adapter(b, name)
    if not re.search(rf"\b(?!RETURN_TO_CALLER\b){WORD}\s*\(", b[lo:hi]):
        raise Left("nothing would be left of it")
    text = says_returns(comments(text, gone), first)
    text = re.sub(r"\n[ \t]*\{\s*\}[ \t]*(?=\n)", lambda m: m[0] if sp.blank(text)[:m.start()].rstrip().endswith((")", "else", "=")) else "", text)
    text = re.sub(r"\{\n\n+(?=[ \t]*\S)", "{\n", text)
    text = re.sub(r"\n\n+([ \t]*\})", r"\n\1", text)
    text = re.sub(r"\n{3,}", "\n\n", text) if "\n\n\n" not in first else text
    return text


def drop_last(text: str, struct: str, field: str) -> str:
    """The last field: its writes go, the struct itself goes in to_void()."""
    while True:
        b = sp.blank(text)
        m = next(iter(of_struct(b, struct, rf"\.{field}\b(?:\.{WORD})*\s*=(?!=)")), None)
        if m is None:
            break
        end = statement_end(b, m.start())
        text = drop_statement(text, m.start(), (m.end(), end - 1))
    for lo, hi in reversed(initialisers(sp.blank(text), struct, None)):
        b = sp.blank(text)
        inner = re.sub(rf"^\s*\.{field}\s*=", "", b[lo + 1:hi])
        if impure(inner):
            raise Left("a dropped value has a side effect")
        text = text[:lo + 1] + text[hi:]
    return text


def plans(only: set[str] | None = None, skip: frozenset[str] | set[str] = frozenset()) -> tuple[dict[Path, str], dict[str, tuple[str, str]], Counter]:
    """(file -> its new text, part -> (old, new), reasons)."""
    real = co.all_real_outputs()
    files, parts, why = {}, {}, Counter()
    for path in sorted(GAME.rglob("*.c")):
        text = cformat.read(path)
        ms = list(HEAD.finditer(text))
        out = text[:ms[0].start()] if ms else text
        for i, m in enumerate(ms):
            end = ms[i + 1].start() if i + 1 < len(ms) else len(text)
            old, name = text[m.start():end], m[1]
            new = old
            if (only is None or name in only) and name not in skip:
                r = real.get(name)
                try:
                    if r is None:
                        raise Left("callers unknown")
                    new = rewrite(old, name, set(r), co.may_change(name) or set())
                except Left as e:
                    why[str(e)] += 1
                    new = old
            if new != old:
                parts[name] = (old, new)
            out += new
        files[path] = out
    return files, parts, why


def main() -> None:
    os.environ["KEEP_QUEUE_COPIES"] = "1"          # a register copied into the sound queue stays a result
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=["stats", "show", "apply"])
    ap.add_argument("names", nargs="*")
    ap.add_argument("--skip", type=Path, help="a file with parts to leave as they are, one a line")
    a = ap.parse_args()
    files, parts, why = plans(set(a.names) or None, set(a.skip.read_text().split()) if a.skip else set())
    if a.cmd == "show":
        for n, (old, new) in parts.items():
            sys.stdout.writelines(difflib.unified_diff(old.splitlines(True), new.splitlines(True), n, n, n=1))
    if a.cmd == "apply":
        for path, text in files.items():
            if cformat.read(path) != text:
                cformat.write(path, text)
    print(len(parts), "parts change;", ", ".join(f"{v} {k}" for k, v in why.most_common()), file=sys.stderr)


if __name__ == "__main__":
    main()
