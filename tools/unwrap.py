#!/usr/bin/env python3
"""Unwrap: make a typed part call its typed callees directly, not through a generated call_ wrapper.

  tools/unwrap.py list [--game DIR] [--all] [--limit N]   parts with wrappers that can go, by gain
  tools/unwrap.py apply NAME... [--game DIR]                rewrite those parts (and export the callees' typed functions)
  tools/unwrap.py stats [--game DIR]                        how many parts and wrappers would change now

A generated wrapper (tools/abi/gen.py contract_wrapper: `call_X(u32 r0, ...)`, `GUEST_CALL(X)`) runs X through
its register adapter `Next X(void)`. Once X is a thin adapter over a typed C function, the adapter's statements
(`R0 = typed(R0, R1);`) are the whole call: the wrapper runs them in place of GUEST_CALL(X), so the part has no
GUEST_CALL (north_star.untyped_callees) and the registers end exactly as before (the wrapper still sets the
argument registers and R0 still gets the result). Nothing else of the wrapper changes: its name, parameters and
return stay, so the callers in the part are not touched.

What can be unwrapped (everything else is left as it is, the part stays at level 2/3 until its callee changes):
  - the wrapper is a generated one (any result: void, R0 as u32, or a result struct built from the registers,
    which the callee's adapter leaves exactly as GUEST_CALL did);
  - the callee's adapter holds only `[R0 =] typed(R0, G(T, R5) ...);` and SET_FLAGS_NZ/CMP statements;
  - the typed function is the only function of its name in the game files, and its prototype uses only
    void, u8 u16 u32 s8 s16 s32 bool, pointers to them and struct pointers of bn6f_structs.h (a prototype is put into the caller's part and the
    function's `static` is dropped; the callee's own rewrites must keep it: exports_of());
  The prototype line (`u32 f(u32 a);` at file scope, in the caller's part) is what tools/layout.py reads as "this
    part declares f": it does not count as using a name a neighbour part defines.

Register-free form (2026-12-10): the wrapper keeps no guest register. It calls the typed function with C values
(its own parameters, named as the callee's) and returns C values: `static inline u32 call_X(u32 index) { return
typed(index); }`. The register results of a generated wrapper are what the adapter left in R0..R12 and the flags:
the typed function's value (R0 or the register the adapter writes), and every other register untouched, that is
the value the wrapper set before the call. A struct result nobody reads (every call is a statement) becomes void
and its typedef goes. A struct result whose fields callers read keeps only those fields, each from C values (the
typed function's result, the argument the wrapper put in that register, a flag the adapter's SET_FLAGS computes);
one field becomes a plain value (`T v = call_X(a); v.r0` -> `u32 v = call_X(a); v`), and an `rN` field is renamed
for what it holds (`result`, or the parameter's name). A register the wrapper writes must not reach the entry's
caller: it is free in the entry's lifted contract, the entry sets it, or the entry's original leaves it unchanged
(never writes it, or pushes and pops it: unchanged(), 2026-12-18). What stays as it is (the honest limit, counted
by `stats`, reason in Plan.limits):
  - a caller reads a result field that is not a C value (a guest register the wrapper does not set, a flag the
    adapter does not compute), or uses the result struct other than by reading a field;
  - the typed function reads a register the wrapper does not set (a value the caller left in a guest register);
  - the wrapper returns R0 that neither the typed function nor a set gives it;
  - a register the wrapper writes is an output of the entry (the entry's original changes it and a caller reads it);
  - a body that is not the generated shape (a wrapper parameter renamed by hand, `R5 = obj;`, is the generated shape).
Parts already unwrapped in the older register form (`R0 = r0; R0 = typed(R0); return R0;`) are rewritten again.
No rule here proves that a direct call leaves everything the register call left: tools/retest.py tests the parts in the
finished program, and narrow() then stores the callees whose direct call breaks a part (_unwrap/refused.json).
Results and the old parts are kept in build-claude-convert/_unwrap/NAME (result.json, old_part.c) for the batch
(tools/claude_batch.py --unwrap N) to install and take out again.
"""
from __future__ import annotations

import argparse
import bisect
import dataclasses
import functools
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "abi"))
sys.path.insert(0, str(ROOT / "tools" / "verify"))
import cformat  # noqa: E402
OUT = ROOT / "build-claude-convert" / "_unwrap"
GAME = ROOT / "cport" / "src" / "game"

WRAPPER = re.compile(
    r"(?P<td>typedef struct \{[^{}]*\} (?P<tdname>\w+);\n)?"
    r"(?P<proto>[^\n(]+\([^\n)]*\);\n)?"
    r"/\* (?:register form: )?generated wrapper: (?P<callee>\w+) (?:has no typed C interface yet|"
    r"runs its typed function (?P<typed>\w+) directly[^\n]*?) \*/\n"
    r"static inline (?P<ret>[\w ]+?) (?P<wrapper>call_\w+)\((?P<params>[^)]*)\) \{\n"
    r"(?P<body>(?:    [^\n]*\n)*?)\}\n")
SET = re.compile(r"R(\d+) = (\w+);")    # the value is one of the wrapper's parameters (checked)
# An argument is a register or, for a struct pointer parameter (tools/struct_sig.py), `G(AIAttackVars, R7)`: the wrapper
# then does the conversion, `typed(G(AIAttackVars, vars))`, until struct_sig types its own parameter (2026-12-21; before,
# such a callee kept every wrapper of it in the register form).
_ARG = r"(?:R\d+|G\(\w+, R\d+\))"
ADAPTER_STATEMENT = re.compile(rf"(?:R\d+ = )?(?P<typed>\w+)\((?:{_ARG}(?:, {_ARG})*)?\);|SET_FLAGS_(?:NZ|CMP)\(R\d+(?:, R\d+)?\);")
TOOLKIT = "A_eToolkit"
PRIMITIVE = r"(?:void|u8|u16|u32|s8|s16|s32|bool)"
STRUCT_POINTER = r"[A-Z]\w* \*"       # `BattleObject *p`: a struct pointer parameter (tools/struct_sig.py)
PARAM = re.compile(rf"(?:{PRIMITIVE}(?: \*+| )|{STRUCT_POINTER})\w+")


GUEST_STATE = re.compile(r"\b(?:R(?:[0-9]|1[0-2])|SP|LR)\b|\b(?:ZERO|CARRY|NEGATIVE|OVERFLOW)_FLAG\(|\bSET_FLAGS_"
                         r"|\bGUEST_CALL|\bswi_call\b|\bRETURN_TO_CALLER\b")


@dataclasses.dataclass
class Callee:
    name: str             # the register entry X
    typed: str            # its typed function
    statements: list[str] # the adapter's statements, without RETURN_TO_CALLER
    file: str             # where the typed function is
    static: bool
    prototype: str        # `u32 f(u32 a, u8 b)` without static
    guest: bool = False   # the typed function itself reads or writes guest registers or flags (a register form)
    writes: bool = True   # it, or a function it calls, may change a guest register or flag (a GUEST_CALL in a
                          # register-form wrapper it calls): its adapter's caller saw those changes only through it
    adapter: object = None      # adapters.Adapter when the adapter is not just `[R0 =] typed(R0, ...)` (2026-12-22)
    symbolic: object = None     # the same for a plain adapter (a hand-written helper needs it: helper())
    types: tuple = ()           # local result types of the prototype: (name, name in typed_calls.h, definition)
    new_name: str = ""          # what the typed function is called once exported (its name is not unique)
    takes: frozenset = frozenset()   # what the original reads of the registers and flags the typed function takes from guest
                                     # state itself (`R8`): a direct call is right where they hold what they held before it


def stub(name: str) -> None:
    """The result record the batch looks for before it installs NAME (installed by apply()). A part that was
    unwrapped before and has wrappers left to unwrap (plans() lists it) is opened again, so the batch installs the
    new rewrite; its old_part.c is then the text before this round, which a take-out puts back."""
    (OUT / name).mkdir(parents=True, exist_ok=True)
    f = OUT / name / "result.json"
    rec = {"name": name, "passed": True, "winner": True, "installed": False, "unwrap": True, "attempts": [], "tokens": 0}
    if not f.exists():
        f.write_text(json.dumps(rec, indent=1) + "\n")
        return
    old = json.loads(f.read_text())
    if old.get("taken_out"):
        return
    # A part that plans() still lists has wrappers that can go now (a callee became typed since the last unwrap,
    # or the part was unwrapped in the register form). Its result said installed, so the batch never ran apply()
    # on it again: the same 42 parts were planned every batch from 115 on and none changed.
    f.write_text(json.dumps(rec | {"reopened": True}, indent=1) + "\n")


def parts_by_file(game: Path):
    import layout
    return {f: layout.parts_of(f, t) for f, t in layout.read_game(game_dir=str(game)).items() if layout.PART.search(t)}


def callees(game: Path = GAME) -> dict[str, Callee]:
    """Register entry -> Callee, for every callee that can be called directly (see the module docstring)."""
    import lint
    fns = lint.lint([str(game)], reading=True)
    count: dict[str, int] = {}
    for f in fns:
        if f.kind != "file":
            count[f.name] = count.get(f.name, 0) + 1
    typed = {f.name: f for f in fns if f.kind == "typed" and count[f.name] == 1}
    by_name = {f.name: f for f in fns if f.kind != "file" and count[f.name] == 1}
    # a name defined in several files (a static helper or call_ wrapper each part generates for itself) resolves
    # in the caller's own file (2026-12-19, batch 279: sub_8117AB4)
    by_name.update({(f.file, f.name): f for f in fns if f.kind != "file"})
    texts: dict[str, str] = {}
    out: dict[str, Callee] = {}
    for f in fns:
        if f.kind not in ("adapter", "next") or f.static:
            continue
        if f.kind == "next" or f.exception:      # longer glue, or registers it puts back: adapters.read() tells (2026-12-24)
            general_callee(f, count, typed, by_name, texts, game, out)
            continue
        m = re.fullmatch(r"\{(.*?)\s*(?:RETURN_TO_CALLER\(\)|return DONE);\s*\}", f.text.strip(), re.S)
        stmts = [" ".join(s.split()) for s in re.findall(r"[^;]+;", m[1])] if m else []
        if not stmts:
            continue
        general_callee(f, count, typed, by_name, texts, game, out)
        names = []
        for s in stmts:
            m = ADAPTER_STATEMENT.fullmatch(s)
            if not m:
                names = []
                break
            if m["typed"] and not s.startswith("SET_FLAGS"):
                names.append(m["typed"])
        if len(names) != 1 or names[0] not in typed:
            continue
        t = typed[names[0]]
        text = texts.get(t.file) or texts.setdefault(t.file, cformat.read(game / t.file))
        ds = definitions(t.file, text).get(t.name, [])
        if not ds or not re.fullmatch(rf"{PRIMITIVE} \*?", ds[0][2]):
            continue
        m = ds[0]
        params = [p.strip() for p in m[4].replace("\n", " ").split(",")] if m[4].strip() != "void" else []
        if not all(PARAM.fullmatch(p) for p in params):
            continue
        sig = f"{m[2]}{t.name}({', '.join(params) or 'void'})"
        general = out.get(f.name)
        out[f.name] = Callee(f.name, t.name, stmts, t.file, bool(m[1]), sig, uses_guest(t, by_name) and not self_contained(f.name, t, by_name),
                             touches_guest(t, by_name), None, general.symbolic if general else None,
                             takes=taken(f.name, t, by_name))     # over general_callee()'s: the plain form is enough
    return out


TYPED_CALLS = ROOT / "cport" / "include" / "typed_calls.h"
TYPED_CALLS_HEAD = """/* typed_calls.h: result types of typed functions that other parts call directly.
 *
 * Written by tools/unwrap.py when a part's call_ wrapper starts to call a typed function that returns a struct: the
 * type moves here from the function's own part, so that every caller sees the same one. A part that defines such a
 * function keeps its signature (unwrap.keeps_exports) and does not define the type again. */
#ifndef TYPED_CALLS_H
#define TYPED_CALLS_H
"""
REGISTER_LIKE = re.compile(r"(?:entry_)?(?:r(?:[0-9]|1[0-5])|lr|sp|pc)$")


def result_type(name: str, text: str) -> str | None:
    """The definition of the struct or union type NAME (`Name` or `struct tag`) in TEXT, or None. Its members may be unions and structs."""
    if name.startswith("struct "):
        at = text.find(f"\nstruct {name[7:]} {{") + 1
    else:
        end = text.find(f"\n}} {name};\n")
        at = max(text.rfind(f"\ntypedef {kind}", 0, end + 1) for kind in ("struct", "union")) + 1 if end >= 0 else 0
        if not at and (m := re.search(rf"^typedef (?:struct|union)[^\n]*\}} {re.escape(name)};\n", text, re.M)):       # on one line
            at = m.start()
            return m[0] if m[0].count("{") == m[0].count("}") else None
    m = re.compile(r"(?:typedef (?:struct|union)(?: \w+)?|struct \w+) ?\{").match(text, at) if at else None
    if m is None:
        return None
    depth, i = 1, m.end()
    while depth and i < len(text):
        depth += {"{": 1, "}": -1}.get(text[i], 0)
        i += 1
    tail = re.compile(r"[ \w]*;\n").match(text, i)
    body = text[at:tail.end()] if tail and not depth else ""
    return body if name in body else None


_SHARED_TYPES: set[str] | None = None


def shared_types() -> set[str]:
    """The struct types every part sees: bn6f_structs.h, bn6f_data.h, gen/ and typed_calls.h."""
    global _SHARED_TYPES
    if _SHARED_TYPES is None:
        _SHARED_TYPES = set()
        for f in [*(ROOT / "cport" / "include").glob("bn6f_*.h"), *(ROOT / "cport" / "include" / "gen").glob("*.h"), TYPED_CALLS]:
            if f.exists():
                t = f.read_text(errors="replace")
                _SHARED_TYPES |= set(re.findall(r"^\} (\w+);", t, re.M)) | set(re.findall(r"^typedef [^;{]*\b(\w+);", t, re.M))
                _SHARED_TYPES |= set(re.findall(r"^typedef struct[^{;]*\{[^{}]*\} (\w+);", t, re.M))
                _SHARED_TYPES |= {"struct " + x for x in re.findall(r"^struct (\w+) \{", t, re.M)}
    return _SHARED_TYPES


_DEFINED: dict[str, set[str]] = {}


def type_definitions(game: Path) -> dict[str, set[str]]:
    """Struct type or tag name -> the game files that define one of that name."""
    if not _DEFINED:
        for f in sorted(game.rglob("*.c")):
            t = f.read_text(errors="replace")
            for n in re.findall(r"^(?:typedef (?:struct|union)[^{;\n]*\{[^{}\n]*)?\} (\w+);", t, re.M):
                _DEFINED.setdefault(n, []).append(f.name)
            for n in re.findall(r"^struct (\w+) \{", t, re.M):
                _DEFINED.setdefault(n, []).append(f.name)           # a tag and a typedef of one name count together
    return _DEFINED


_DEFINITIONS: dict[str, tuple[str, dict[str, list[re.Match]]]] = {}


def definitions(file: str, text: str) -> dict[str, list[re.Match]]:
    """Function -> its definitions in TEXT of FILE; groups: `static `, the return type, the parameters."""
    have = _DEFINITIONS.get(file)
    if have is None or have[0] is not text:
        by: dict[str, list[re.Match]] = {}
        for m in re.finditer(r"^(static )?(?:inline )?((?:const |struct )?\w+ \*?)(?=(\w+)\()\w+\(([^)]*)\)\s*\{", text, re.M):
            by.setdefault(m[3], []).append(m)
        have = _DEFINITIONS[file] = (text, by)
    return have[1]


_HEADER_NAMES: set[str] | None = None


def header_names() -> set[str]:
    """Constants, macros, globals and types that game.h gives every part."""
    global _HEADER_NAMES
    if _HEADER_NAMES is None:
        _HEADER_NAMES = {"true", "false", "u8", "u16", "u32", "s8", "s16", "s32", "bool", "uintptr_t", "sizeof", "G", "const"}
        inc = ROOT / "cport" / "include"
        for f in [*inc.glob("*.h"), *(inc / "gen").glob("*.h")]:
            t = f.read_text(errors="replace")
            _HEADER_NAMES |= set(re.findall(r"^\s*#\s*define\s+(\w+)", t, re.M))
            _HEADER_NAMES |= set(re.findall(r"^extern [^;(]*?\b(\w+)(?:\[[^;]*)?;", t, re.M))
            for e in re.findall(r"\benum\b[^{;]*\{([^}]*)\}", t):
                _HEADER_NAMES |= set(re.findall(r"(?:^|,|\n)\s*(\w+)\s*(?==|,|$|\n|/)", e))
        _HEADER_NAMES |= shared_types()
    return _HEADER_NAMES


def visible(a, text: str, moved: set[str] = frozenset()) -> str:
    """'' when every name the symbolic adapter A uses means the same in another part (a constant its own file defines as
    a plain number is replaced by the number); else the first name that does not."""
    known = header_names() | set(ENTRY_FLAGS) | moved | {out_name(o) for o in a.outs}
    values: dict[str, str] = {}
    def look(x: str) -> str:
        if re.search(r"&\s*(?:R\d+|SP|LR)\b", x):
            return "the address of a register"
        for n in re.findall(r"(?<![\w.>])([A-Za-z_]\w*)\b", x):
            if n in known or n in values or n == "result" or re.fullmatch(r"R\d+|SP|LR", n):
                continue
            d = re.search(rf"^\s*#\s*define\s+{re.escape(n)}\s+(\(?-?(?:0[xX][0-9A-Fa-f]+|\d+)[uU]?\)?)\s*(?:/[/*].*)?$", text, re.M) or \
                re.search(rf"[{{,\n]\s*{re.escape(n)}\s*=\s*(-?(?:0[xX][0-9A-Fa-f]+|\d+)[uU]?)\s*[,}}/\n]", text)
            if not d and (e := re.search(rf"[{{,\n]\s*{re.escape(n)}\s*=\s*([\w\s*+()<|]+?)\s*[,}}/]", text)):
                e = re.sub(r"\bsizeof\((?:u|s)(8|16|32)\)", lambda x: str(int(x[1]) // 8), e[1])
                for k in set(re.findall(r"\b[A-Za-z_]\w*\b", e)):
                    if v := re.search(rf"[{{,\n]\s*{k}\s*=\s*(\d+)u?\s*[,}}/\n]", text):
                        e = re.sub(rf"\b{k}\b", v[1], e)
                e = re.sub(r"\b(0[xX][0-9A-Fa-f]+|\d+)[uU]\b", r"\1", e)
                if re.fullmatch(r"(?:0[xX][0-9A-Fa-f]+|[\d\s*+()|]|<<)+", e):
                    values[n] = str(eval(e))         # numbers, + * | and << only
                    continue
            if not d:
                return n
            values[n] = d[1]
        return ""
    first = [o.split("=", 1)[1].rstrip("; ") for o in a.outs if "=" in o]
    for x in [*a.args, *first]:
        if bad := look(x):
            return bad
    import adapters                      # a value only its own part can spell: nobody else can say what the register holds
    a.out = {r: adapters.UNKNOWN if look(x) else x for r, x in a.out.items()}
    a.nz, a.cv, a.c = (f and (f[0], *(adapters.UNKNOWN if look(y) else y for y in f[1:])) for f in (a.nz, a.cv, a.c))
    if values:
        import adapters
        a.outs = [adapters.substitute(o, values) for o in a.outs]
        put = lambda x: adapters.substitute(x, values)
        a.args = [put(x) for x in a.args]
        a.out = {r: put(x) for r, x in a.out.items()}
        a.nz = a.nz and (a.nz[0], *map(put, a.nz[1:]))
        a.cv = a.cv and (a.cv[0], *map(put, a.cv[1:]))
        a.c = a.c and (a.c[0], *map(put, a.c[1:]))
    return ""


ENTRY_FLAGS = {"ENTRY_ZERO": "nz", "ENTRY_NEGATIVE": "nz", "ENTRY_CARRY": "c", "ENTRY_OVERFLOW": "v"}      # adapters.read()
_NEW_NAMES: dict[tuple[str, str], str] = {}      # (file, function or type) -> its name once exported
class CannotMove(Exception):
    """Why a type of one part cannot go to typed_calls.h."""


def move_type(name: str, what: str, f, text: str, known: set[str], count: dict, game: Path, out: list) -> None:
    """Put (name, its name in typed_calls.h, its definition) of the struct type NAME, a parameter's or result's of a function
    in F's file, into OUT, the types of its fields before it. Raises CannotMove."""
    if any(name == x[0] for x in out):              # a parameter and the result have the same type
        return
    body = result_type(name, text)
    if body is None:
        raise CannotMove(f"{what} type {name} is not a struct its file defines")
    inner = re.sub(r"/\*.*?\*/|//[^\n]*", " ", body[body.index("{") + 1:body.rindex("}")], flags=re.S)
    inner = re.sub(r"\}[ \w]*;", " ", re.sub(r"\b(?:struct|union)(?: \w+)? ?\{", " ", inner))       # the members of an inner union, one by one
    renamed = {}
    for d in inner.split(";"):
        if not d.strip():
            continue
        for size in re.findall(r"\[([^\]]*)\]", d):                                     # `[COUNT]`, `[SIZE - sizeof(ObjectHeader)]`
            for word in re.findall(r"\b[A-Za-z_]\w*\b", re.sub(r"\bsizeof\(\w+\)", " ", size)):
                if (n := number_of(word, text)) is None and word not in header_names():
                    raise CannotMove(f"{what} type {name} has an array of {word}")
                body = re.sub(rf"\[[^\]\n]*\]", lambda m: re.sub(rf"\b{word}\b", n or word, m[0]), body)
        t = re.sub(r"\b(?:const|volatile)\b", "", re.match(r"\s*((?:const |volatile |struct )*\w+)", d)[1]).strip()
        if t not in known:
            if t == name or t == f"struct {name}":
                raise CannotMove(f"{what} type {name} refers to itself")
            if all(t != x[0] for x in out):
                move_type(t, what, f, text, known, count, game, out)
            renamed[t] = next(x[1] for x in out if x[0] == t)
    for old, shared in renamed.items():
        if old != shared:
            body = re.sub(rf"(?<![\w.>]){re.escape(old)}\b", shared, body)
    shared = name
    if len(type_definitions(game).get(name.removeprefix("struct "), [])) != 1 or name.startswith("struct ") and name[7:] in count:
        shared = _NEW_NAMES.setdefault((f.file, name), f"{name}_{f.name}")
    out.append((name, shared, body))


WHY_NOT: dict[str, str] = {}      # register entry -> why general_callee() leaves it out


def written_by_hand(name: str, text: str) -> bool:
    """The function NAME of TEXT is no generated wrapper although it is called `call_...` (`call_table_handler`)."""
    m = re.search(rf"^(?:static )?(?!inline )[\w ]+[ *]{re.escape(name)}\([^;{{]*\)\s*\{{", text, re.M)
    return m is not None and " inline " not in m[0] and "generated wrapper" not in text[max(0, m.start() - 200):m.start()].rsplit("\n}", 1)[-1]


def number_of(name: str, text: str) -> str | None:
    """The plain number TEXT gives the constant NAME (`#define` or an enum member), or None."""
    d = re.search(rf"^\s*#\s*define\s+{re.escape(name)}\s+\(?((?:0[xX][0-9A-Fa-f]+|\d+))[uU]?\)?\s*(?:/[/*].*)?$", text, re.M) or \
        re.search(rf"[{{,\n]\s*{re.escape(name)}\s*=\s*((?:0[xX][0-9A-Fa-f]+|\d+))[uU]?\s*[,}}/\n]", text)
    return d[1] if d else None


def general_callee(f, count: dict, typed: dict, by_name: dict, texts: dict, game: Path, out: dict) -> None:
    """Add the adapter F to OUT as a Callee with its symbolic adapter (tools/adapters.py), when its typed function can be
    declared in another part: known parameter types, and a result that is a scalar, a pointer to a known struct or a
    struct type that can move to typed_calls.h. callees() puts the plain form over it for a simple adapter."""
    import adapters
    try:
        functions = lambda n: g.text if (g := by_name.get((f.file, n))) is not None and g.kind == "typed" else None
        functions.own = lambda n: functions(n) is not None and written_by_hand(n, texts.get(f.file) or texts.setdefault(
            f.file, (game / f.file).read_text(errors="replace")))
        a = adapters.read(f.name, f.text, functions)
    except adapters.Unread as e:
        WHY_NOT[f.name] = str(e)
        return
    t = by_name.get((f.file, a.typed))
    if t is None or t.kind != "typed":
        WHY_NOT[f.name] = "the typed function is not in the adapter's file" if t is None else f"{a.typed} is {t.kind}"
        return
    text = texts.get(f.file) or texts.setdefault(f.file, cformat.read(game / f.file))
    ms = definitions(f.file, text).get(a.typed, [])
    if len(ms) != 1:
        WHY_NOT[f.name] = f"{a.typed} has {len(ms)} readable definitions in its file"
        return
    m = ms[0]
    ret = m[2].strip()
    params = [" ".join(p.split()) for p in m[4].split(",")] if m[4].strip() not in ("void", "") else []
    params = [re.sub(r"\s*(\*+)\s*", r" \1", p) for p in params]
    known = {"u8", "u16", "u32", "s8", "s16", "s32", "bool", "void", "uintptr_t", "s64", "u64"} | shared_types()
    types: list[tuple[str, str, str]] = []
    try:
        for p in params:
            base = re.sub(r"\b(?:const|volatile)\b", "", re.sub(r"[ *]*\b\w+$", "", p)).replace("*", "").strip()
            if base not in known:
                move_type(base, "parameter", f, text, known, count, game, types)
        base = ret.replace("*", "").replace("const ", "").strip()
        if base not in known and all(base != x[0] for x in types):
            move_type(base, "result", f, text, known, count, game, types)
    except CannotMove as e:
        WHY_NOT[f.name] = str(e)
        return
    if len(params) != len(a.args):
        WHY_NOT[f.name] = "the call and the definition disagree"
        return
    guest, writes = uses_guest(t, by_name), touches_guest(t, by_name)
    late = {x for x in a.late if not leaves(f.name, ENTRY_FLAGS.get(x, x))}
    unsure = late and writes and (guest or f.kind == "next" or f.exception or any(x in late for x in ENTRY_FLAGS))
    a.settle(late if unsure else set())         # its typed function may change them: nobody can say what they are
    if bad := visible(a, text, {x[0] for x in types}):
        WHY_NOT[f.name] = f"uses {bad}, which only its own part knows"
        return
    new = ""
    if m[1] and count.get(a.typed, 0) != 1:      # (one that is not static already has a name of its own)
        new = _NEW_NAMES.setdefault((f.file, a.typed), f"{a.typed}_{f.name}")     # entries may share it
    for old, shared, _ in types:
        if old != shared:
            put = lambda x: re.sub(rf"(?<![\w.>]){re.escape(old)}\b", shared, x)
            ret, params = put(ret), [put(p) for p in params]
            a.args, a.out, a.outs = [put(x) for x in a.args], {r: put(x) for r, x in a.out.items()}, [put(x) for x in a.outs]
    sig = f"{ret}{'' if ret.endswith('*') else ' '}{new or a.typed}({', '.join(params) or 'void'})"
    # a register the adapter sets for the guest calls of its typed function, which a direct call would not set
    # (uses_guest() looks at the reads before the first guest call: `spawned.r6`, given back by object_spawnType1, is one after)
    takes = taken(f.name, t, by_name) | (set(a.before or ()) & reads_below(t, by_name))
    guest = guest and not self_contained(f.name, t, by_name) or bool(a.before and a.before & reads_below(t, by_name))
    out[f.name] = Callee(f.name, a.typed, [], f.file, bool(m[1]), sig, guest, writes,
                         a, a, tuple(types), new, frozenset(takes))


def resolve(by_name: dict, f, c: str):
    """The function C called from F: the one in F's own file, else the only one of that name in the tree. A
    name defined in several files was skipped before (batch 279, 2026-12-19: draw_key_item_count runs
    call_npc_checkKeyItemTrampoline_803D138, a register-form wrapper that three files define, and reads the R6 it
    leaves; touches_guest() did not see it, the unwrapped call of sub_8117B38 dropped `R6 = dest`, and sub_8117AB4
    failed beastsp_r2d and scn_w4m_ncs)."""
    return by_name.get((getattr(f, "file", None), c)) or by_name.get(c)


def key(f) -> tuple:
    return (getattr(f, "file", None), f.name)


# per lint function (by id; the records of one lint run live as long as the run): what the walks below ask of each
_CALLS_OF: dict[int, tuple] = {}
_LEAKS: dict[int, bool] = {}
_WRITES: dict[int, bool] = {}


def calls_of(f) -> frozenset[str]:
    """The names F's body calls."""
    if (have := _CALLS_OF.get(id(f))) is None:
        code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", f.text, flags=re.S)
        have = _CALLS_OF[id(f)] = (f, frozenset(re.findall(r"\b([A-Za-z_]\w*)\s*\(", code[code.find("{") + 1:])))
    return have[1]


def uses_guest(t, by_name: dict) -> bool:
    """Whether the typed function T, or a function it calls (transitively, any function of the tree with a unique
    name), reads or writes guest registers or flags. Its own body alone is not enough: render_text_entry is
    register-free but calls call_text_renderer_raw, which runs the text renderer through GUEST_CALL_ADDR with
    the caller's r2..r7; a direct call to it dropped those registers (batch 197, saveMenuTextGfx_8132F4C, 26
    routes failed)."""
    if GUEST_STATE.search(t.text) or any(t.hits.get(c) for c in ("regs", "sp", "lr", "flags", "cpu")):
        return True
    seen, todo = {key(t)}, []
    def visit(f) -> None:
        for c in calls_of(f):
            g = resolve(by_name, f, c)
            if g is not None and key(g) not in seen and g.kind not in ("adapter", "next"):
                todo.append(g)
    visit(t)
    while todo:
        f = todo.pop()
        if key(f) in seen:
            continue
        seen.add(key(f))
        if (leak := _LEAKS.get(id(f))) is None:
            leak = _LEAKS[id(f)] = leaks_guest(f.text)
        if leak:
            return True
        visit(f)
    return False


GUEST_WRITE = re.compile(r"\b(?:R(?:[0-9]|1[0-2])|SP|LR)\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)|\bSET_FLAGS_|\bcpu\.\w+\s*=(?!=)"
                         r"|\bGUEST_CALL|\bswi_call\b|&R(?:[0-9]|1[0-2])\b")


def touches_guest(t, by_name: dict) -> bool:
    """Whether the typed function T, or any function it calls (transitively, as uses_guest follows them, call_
    wrappers included), may change a guest register or flag: a write, a GUEST_CALL or a BIOS call. Called through
    its adapter, such a change was inside the callee; called directly, it is the caller's own (batch planning
    2026-12-18: spawn_and_place_object runs call_object_spawnType4, which changes R5 that its caller's original
    pushes and pops; tools/abi/preserves.py found 13 such)."""
    seen, todo = set(), [t]
    while todo:
        f = todo.pop()
        if key(f) in seen:
            continue
        seen.add(key(f))
        if (w := _WRITES.get(id(f))) is None:
            code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", f.text, flags=re.S)
            w = _WRITES[id(f)] = GUEST_WRITE.search(code[code.find("{") + 1:]) is not None
        if w:
            return True
        for c in calls_of(f):
            g = resolve(by_name, f, c)
            if g is not None and key(g) not in seen and g.kind not in ("adapter", "next"):
                todo.append(g)
    return False


_INPUTS: dict[str, set[str]] = {}


def contract_inputs() -> dict[str, set[str]]:
    """Function -> the registers its lifted contract reads (`inputs:` of the cport/src/lifted headers) and that the
    original's code may use (contract_outputs.real_inputs(): the lifter counts pushes, and every register at a jump table)."""
    import contract_outputs
    if not _INPUTS:
        for f in sorted((ROOT / "cport" / "src" / "lifted").glob("*.c")):
            for m in re.finditer(r"\n/\* (\w+): [0-9A-F]{8}-[0-9A-F]{8} [^\n]*\n/\*   inputs:([^\n]*)\n",
                                 f.read_text(errors="replace")):
                _INPUTS[m[1]] = set(m[2].split())
        for name, (reads, _) in contract_outputs.all_real_inputs().items():
            if reads is not None and name in _INPUTS:       # what the original's code reads (2026-12-25): a push is no use
                _INPUTS[name] &= {*reads, "sp", "lr", "r10"}
    return _INPUTS


REG = r"(?:R(?:[0-9]|1[0-2])|SP|LR)"
GUEST_CALLS = re.compile(r"\bGUEST_CALL\((\w+)\)|\bGUEST_CALL_ADDR\(((?:[^()]|\([^()]*\))*)\)|\bswi_call\((\w+)\)")
BIOS_INPUTS = {"6": "R0 R1", "7": "R0 R1", "8": "R0", "9": "R0", "10": "R0 R1", "0xA": "R0 R1", "11": "R0 R1 R2", "0xB": "R0 R1 R2",
               "12": "R0 R1 R2", "0xC": "R0 R1 R2"}
FLAG_NAMES = {"ZERO": "nz", "NEGATIVE": "nz", "CARRY": "c", "OVERFLOW": "v"}
LEFT_OUT = {"R10", "SP", "LR"}      # the toolkit, the guest stack (valid at any call) and the return address
_LEFT_READS: dict[int, frozenset[str]] = {}
# Entry -> inputs of its lifted contract that the original only pushes and pops. The lifter counts them when another entry
# jumps in behind the push (loc_801171E) or when a high register is moved to a low one to be pushed. Read from bn6f/asm.
ONLY_SAVED = {
    "object_exitAttackState": "R6 R7",              # asm00_2.s object_exitAttackState_801171C: push {r6,r7,lr}
    "object_removeCollisionData": "R4 R7",          # asm00_2.s object_removeCollisionData: push {r4-r7,lr} ... pop {r4-r7,pc}
    "object_presentCollisionData": "R8",            # asm38.s object_updateCollisionPanels_300777C: mov r3,r8, and r3 is lost
    "object_setPanelType": "R7",                    # asm38.s _object_updatePanelParameters: push {r4-r7,lr}
    "chatbox_runScript_803FD9C": "R4 R5",           # chatbox.s: push {r4,r5,lr}, popped by the runner it jumps into
}
# Entry -> outputs of its lifted contract that the original gives back as they were.
GIVEN_BACK = {
    "object_removeCollisionData": "R4 R5 R6 R7",             # the same push and pop
    "sprite_queueOamEntryThunk_802FE28": "R4 R5 R6 R7",      # asm38.s sprite_queueOamEntry: push {r4-r7,lr} ... pop {r4-r7,pc}
}


HIGH = {"R8", "R9", "R11", "R12"}


@functools.lru_cache(None)
def only_saved(entry: str) -> frozenset[str]:
    """The inputs of ENTRY's lifted contract that no code under it uses: ONLY_SAVED, and the high registers that it or a function it
    calls only copies to a low one, pushes and puts back (contract_outputs.used_inputs(); the wireless library does it everywhere)."""
    import contract_outputs
    used = contract_outputs.used_inputs(entry)
    saved = HIGH - {r.upper() for r in used} if used is not None else set()
    return frozenset(saved | set(ONLY_SAVED.get(entry, "").split()))


_PART_LINES: dict[str, tuple[list[int], list[str], list[str]]] = {}


def indirect_reads(f) -> set[str]:
    """What the calls through a code address in the lint function F may take from registers and flags (`R5`, `c`): what the
    handlers read that the original of F's part reaches through an address, and the functions the part names as
    `A_X | 1`. Everything when the original has no such call."""
    import contract_outputs
    if f.file not in _PART_LINES:
        t = cformat.read(GAME / f.file)
        ms = list(re.finditer(r"^/\* ── (\w+) ── \*/$", t, re.M))
        ends = [m.start() for m in ms[1:]] + [len(t)]
        _PART_LINES[f.file] = ([t.count("\n", 0, m.start()) + 1 for m in ms], [m[1] for m in ms], [t[m.start():e] for m, e in zip(ms, ends)])
    lines, owners, parts = _PART_LINES[f.file]
    i = bisect.bisect_right(lines, f.line) - 1
    every = {f"R{n}" for n in range(13)} | {"nz", "c", "v"}
    name = lambda r: r.upper() if r[0] == "r" and r[1:].isdigit() else r
    if i < 0:
        return every
    found = contract_outputs.all_real_inputs()
    out = {name(r) for r in found[owners[i]][1]} if owners[i] in found else every
    for x in re.findall(r"\bA_(\w+)\s*[+|]\s*1u?\b", parts[i]):
        out |= {name(r) for r in found[x][0]} if x in found and found[x][0] is not None else every
    return out & every


def left_reads(text: str, indirect: set[str] | None = None, calls: dict[str, frozenset[str]] | None = None) -> frozenset[str]:
    """The registers and flags (`R4`, `c`) the function TEXT takes from guest state as its caller left it: read before
    they are set, or an input of a guest call it makes that it does not set first. A call through an address that is not
    a known function reads INDIRECT (indirect_reads()), or every register. CALLS: C function -> what it takes itself; a
    register that TEXT has set on every path before the call (a statement of the body, under no branch) is not left. A register saved only to be put back counts too: self_contained() asks
    whether the original has it as an input at all."""
    import contract_outputs
    code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    body = code[code.find("{") + 1:]
    ins = contract_inputs()
    have: set[str] = set()
    out: set[str] = set()
    every = {f"R{n}" for n in range(13)} | {"nz", "c", "v"}
    pat = re.compile(rf"(?<![\w.>])(?P<set>{REG})\s*=(?!=)|(?<![\w.>])(?P<get>{REG})\b|\b(?P<flag>ZERO|NEGATIVE|CARRY|OVERFLOW)_FLAG\("
                     rf"|\b(?P<setf>SET_FLAGS_\w+)|\bcpu\s*\.\s*(?P<cpu>\w+)|{GUEST_CALLS.pattern}")
    for m in re.finditer(rf"\b(\w+)\s*=\s*({REG})\s*(?=[;,])", body):       # saved only to be put back: no use of it
        if not re.fullmatch(REG, m[1]) and len(re.findall(rf"\b{m[1]}\b", body)) == 1 + (
                back := len(re.findall(rf"\b{m[2]}\s*=\s*{m[1]}\s*[;,]", body))) and back:
            body = body[:m.start(2)] + " " * len(m[2]) + body[m.end(2):]
    always: list[tuple[int, str]] = []          # sets under no branch, from the end of their statement
    for m in re.finditer(rf"(?<![\w.>])({REG})\s*=(?!=)", body) if calls else ():
        lead = body[max(body.rfind(x, 0, m.start()) for x in ";{}") + 1:m.start()]
        if body.count("{", 0, m.start()) == body.count("}", 0, m.start()) and re.fullmatch(rf"\s*(?:{REG}\s*=\s*)*", lead):
            always.append((body.find(";", m.end()), m[1]))
    for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", body) if calls else ():
        out |= calls.get(m[1], frozenset()) - {r for at, r in always if at <= m.start()}
    pending: list[tuple[int, str]] = []         # `R5 = f(R5)` reads before it sets: a set counts from the end of its statement
    for m in pat.finditer(body):
        have |= {r for at, r in pending if at <= m.start()}
        pending = [x for x in pending if x[0] > m.start()]
        end = body.find(";", m.end())
        if m["set"]:
            pending.append((end, m["set"]))
        elif m["get"]:
            out |= {m["get"]} - have
        elif m["flag"]:
            out |= {FLAG_NAMES[m["flag"]]} - have
        elif m["setf"]:
            pending += [(end, f) for f in (("nz",) if m["setf"] == "SET_FLAGS_NZ" else ("nz", "c", "v"))]
        elif m["cpu"]:
            if re.match(r"\s*=(?!=)", body[m.end():]):
                pending.append((end, m["cpu"]))
            else:
                out |= {m["cpu"]} - have
        else:
            name, addr, bios = m[m.re.groups - 2], m[m.re.groups - 1], m[m.re.groups]
            if addr and (fixed := re.fullmatch(r"\(?A_(\w+)\s*[+|]\s*1u?\)?", addr.strip())):
                name = fixed[1]
            if bios:
                need, new = set(BIOS_INPUTS.get(bios, "R0 R1 R2 R3").split()), {"R0", "R1", "R3"}
            elif name in ins:
                need = {r.upper() if r[0] == "r" and r[1:].isdigit() else r for r in ins[name]} & every
                need -= only_saved(name)
                ch = contract_outputs.may_change(name)
                new = every if ch is None else {r.upper() if r[0] == "r" and r[1:].isdigit() else r for r in ch}
            else:
                need, new = every if indirect is None else indirect, every
            out |= need - have
            have |= new
    return frozenset(out - LEFT_OUT)


def inputs_of(entry: str) -> set[str]:
    """The registers and flags (`R5`, `c`) the original ENTRY takes from its caller, as its lifted contract has them."""
    ins = {r.upper() if r[0] == "r" and r[1:].isdigit() else r for r in contract_inputs().get(entry, set())}
    return ins - LEFT_OUT - only_saved(entry)


def self_contained(entry: str, t, by_name: dict) -> bool:
    """Whether a direct call of ENTRY's typed function T needs no register its caller left, though T still makes guest
    calls or writes registers inside (a jump table, a BIOS call, a frame on the guest stack). What T and the functions
    under it take from guest state (left_reads()) must not be an input of the original: then no result depends on it, it
    is only saved and put back, or a handler no table holds could read it. What T leaves changed is not judged here:
    Callee.writes says that it may, and preserves.py and direct_calls.py's not_given_back() check it (2026-12-24)."""
    if entry not in contract_inputs():
        return not reads_below(t, by_name)
    return not (inputs_of(entry) & reads_below(t, by_name))


def taken(entry: str, t, by_name: dict) -> frozenset[str]:
    """The registers and flags that keep ENTRY's typed function T from being self_contained()."""
    below = reads_below(t, by_name)
    return frozenset(below & inputs_of(entry) if entry in contract_inputs() else below)


def reads_below(t, by_name: dict) -> set[str]:
    """left_reads() of T with what the functions under it, reached without an adapter, take from T's own caller."""
    def walk(f, above: tuple) -> tuple[frozenset[str], bool]:
        """(the reads of F, whether a function of ABOVE is called again under it: then they hold for this walk only)"""
        if (have := _LEFT_READS.get(id(f))) is not None:
            return have, False
        calls, loop = {}, False
        for c in calls_of(f):
            g = resolve(by_name, f, c)
            if g is None or g.kind in ("adapter", "next"):
                continue
            if key(g) in above or key(g) == key(f):
                loop |= key(g) in above
                continue
            calls[c], again = walk(g, (*above, key(f)))
            loop |= again
        r = left_reads(f.text, indirect_reads(f) if "GUEST_CALL_ADDR" in f.text else None, calls)
        if not loop:
            _LEFT_READS[id(f)] = r
        return r, loop
    return set(walk(t, ())[0])


def leaks_guest(text: str) -> bool:
    """Whether a function a typed function calls passes on guest state its caller left: it calls through a code
    address (GUEST_CALL_ADDR: the inputs are unknown), it calls GUEST_CALL(X) without setting every input register
    of X's lifted contract first, or it reads a register or flag the caller left (a save that is only restored to
    the same register, and r10, the toolkit, do not count). A generated wrapper sets what its callee reads."""
    code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    body = code[code.find("{") + 1:]
    if "GUEST_CALL_ADDR" in body:
        return True
    ins = contract_inputs()
    for m in re.finditer(r"\bGUEST_CALL\((\w+)\)", body):
        need = {r.upper() for r in ins.get(m[1], {"r0", "r1", "r2", "r3"}) if re.fullmatch(r"r(?:[0-9]|1[12])", r)}
        have = set(re.findall(rf"\b({REG})\s*=(?!=)", body[:m.start()]))
        if need - have:
            return True
    first = body.find("GUEST_CALL(")
    before = body if first < 0 else body[:first]
    for m in re.finditer(rf"(?<![\w.>])({REG})\b(?!\s*=(?!=))", before):
        reg = m[1]
        if reg == "R10":
            continue
        saved = re.match(rf"\s*(\w+)\s*=\s*{reg}\s*;", before[before.rfind(";", 0, m.start()) + 1:m.end() + 2] + ";")
        line = before[before.rfind("\n", 0, m.start()) + 1:before.find("\n", m.end())]
        sv = re.search(rf"\b(\w+)\s*=\s*{reg}\s*;", line)
        if sv and re.search(rf"\b{reg}\s*=\s*{sv[1]}\s*;", body) and \
                len(re.findall(rf"\b{sv[1]}\b", body)) == 2:      # `s = R5; ... R5 = s;` and nothing else
            continue
        return True
    return bool(re.search(r"\b(?:ZERO|CARRY|NEGATIVE|OVERFLOW)_FLAG\(", before))


@dataclasses.dataclass
class Plan:
    part: str
    file: str
    unwrap: list[str]       # callees whose wrappers become direct, register-free calls
    left: list[str]         # callees still called by GUEST_CALL (wrappers or not)
    exports: list[tuple[str, str]]   # (file, typed function) whose `static` goes
    limits: list[str] = dataclasses.field(default_factory=list)   # `wrapper: why` for wrappers that stay as they are
    text: str = ""          # the part rewritten


class Limit(Exception):
    """A wrapper that cannot be register-free: the reason."""


def limit_kind(why: str) -> str:
    """The short class of a Limit reason, for counts."""
    for key, kind in (("fields", "caller reads result fields"), ("which the wrapper does not set", "typed function reads a register the wrapper does not set"),
                      ("is an output of", "register it leaves reaches the entry's caller"), ("flags", "flags it leaves reach the entry's caller"),
                      ("itself uses guest", "typed function uses guest registers"), ("may change it", "R0 returned as passed in, callee may change it"),
                      ("has no typed function", "callee has no typed function"), ("no lifted contract", "entry has no lifted contract"),
                      ("neither", "R0 has no source")):
        if key in why:
            return kind
    return "other: " + why[:40]


def split_params(text: str) -> list[str]:
    return [x.strip() for x in " ".join(text.split()).split(",") if x.strip() and x.strip() != "void"]


def statement_only(wrapper: str, tdname: str | None, text: str, block: tuple[int, int]) -> bool:
    """Whether every use of WRAPPER (and of its result type) in TEXT outside BLOCK is a call statement."""
    rest = text[:block[0]] + text[block[1]:]
    if tdname and re.search(rf"\b{re.escape(tdname)}\b", rest):
        return False
    for m in re.finditer(rf"\b{re.escape(wrapper)}\b", rest):
        before = rest[:m.start()].rstrip()
        if before and before[-1] not in ";{}:" and not before.endswith("else") and before[-1] != ")":
            return False
        depth, i = 0, rest.find("(", m.end())
        if i < 0 or rest[m.end():i].strip():
            return False
        while i < len(rest):
            depth += {"(": 1, ")": -1}.get(rest[i], 0)
            if depth == 0:
                break
            i += 1
        if rest[i + 1:].lstrip()[:1] != ";":
            return False
    return True


CONTRACT = re.compile(r"\n/\* (\w+): [0-9A-F]{8}-[0-9A-F]{8} [^\n]*\n/\*   inputs:[^\n]*\n \*   outputs:([^\n]*)\n"
                      r" \*   clobbers[^:\n]*:([^\n]*?)\s*(?:\*/)?\n")
_CLOBBERS: dict[str, set[str]] = {}
_OUTPUTS: dict[str, set[str]] = {}
ENTRY = re.compile(r"^Next (\w+)\(void\) \{(.*?)\n\}", re.M | re.S)


def clobbers() -> dict[str, set[str]]:
    """Function -> the registers and flags its lifted contract leaves free (`clobbers (unused by callers)`): the
    difftest does not compare them and no caller reads them (cport/src/lifted headers)."""
    if not _CLOBBERS:
        for f in sorted((ROOT / "cport" / "src" / "lifted").glob("*.c")):
            for m in CONTRACT.finditer(f.read_text(errors="replace")):
                _OUTPUTS[m[1]] = set(m[2].split())
                _CLOBBERS[m[1]] = set(m[3].split())
        import contract_outputs
        for n, outs in _OUTPUTS.items():          # what no caller reads is as free as a clobber (2026-12-22)
            preserved = contract_outputs.contracts().get(n, {}).get("preserved", set())
            free = contract_outputs.unread(n, outs, preserved)
            _OUTPUTS[n] = outs - free
            _CLOBBERS[n] |= free
    return _CLOBBERS


REAL_OUTPUTS = False     # also drop what no caller reads (tools/contract_outputs.py); off: farm.py's test compares it


def read_after_call(body: str, reg: str) -> bool:
    """Whether the `Next` BODY reads REG (`R5`, or a flag macro) in a statement after its first call: the value a
    wrapper left there would reach the adapter itself, not only the entry's caller."""
    stmts = [x for x in re.sub(r"/\*.*?\*/|//[^\n]*", " ", body, flags=re.S).split(";")]
    first = next((i for i, x in enumerate(stmts) if re.search(r"\b(?!(?:if|while|for|switch|return|sizeof|G)\b)[A-Za-z_]\w*\s*\(", x)), None)
    if first is None:
        return False
    pat = (rf"\b{reg}\b(?!\s*=(?!=))" if reg.startswith("R") else
           r"\b(?:ZERO|NEGATIVE|CARRY|OVERFLOW)_FLAG\(|\bcpu\.(?:nz|c|v)\b")
    return any(re.search(pat, x) for x in stmts[first + 1:])


def unchanged(entry: str, reg: str, body: str, text: str, callee: Callee | None = None) -> bool:
    """Whether a value a wrapper leaves in REG (`r5`, or a flag `nz`, `c`, `v`) cannot reach ENTRY's caller even though
    the lifted contract does not leave REG free: the original ENTRY leaves REG as it was at entry (it never writes it,
    or pushes and pops it: tools/contract_outputs.may_change), so its caller sees the entry value, which a write that
    is dropped does not change; or, with REAL_OUTPUTS, no caller reads REG after ENTRY returns (contract_outputs.
    real_outputs, from bn6f's assembly). False whenever the part could read the register itself: a call through a
    code address (its inputs are unknown) or a read in the adapter after its first call; and False when the CALLEE's
    typed function may change guest state itself (touches_guest: then what reaches the caller is not only what the
    wrapper writes). What the C leaves in REG is then checked by the gate (tools/abi/preserves.py: the entry value on
    every path) as for any other part.
    (2026-12-22: a callee that changes guest state is no longer refused here. preserves.py reads every file since
    stale_regs.py, so it follows the typed calls into the guest calls below them and names the entry that breaks.)"""
    import contract_outputs
    if callee is None or "GUEST_CALL_ADDR" in text or read_after_call(body, reg.upper() if reg.startswith("r") else reg):
        return False
    ch = contract_outputs.may_change(entry)
    if ch is None:
        return False
    if reg not in ch:
        return True
    if REAL_OUTPUTS:
        real = contract_outputs.real_outputs(entry)
        return real is not None and reg not in real
    return False


def adapter_sets(body: str, reg: int) -> bool:
    """Whether the adapter BODY sets R<REG> itself after its call. `R2 = (R2 & ~early) | (table & early);` does not: it
    passes on what the calls left there (sub_811D6F4, batch 420)."""
    stmts = re.sub(r"/\*.*?\*/|//[^\n]*", " ", body, flags=re.S).split(";")
    at = [i for i, x in enumerate(stmts) if re.search(rf"\bR{reg} = ", x)]
    if not at:
        return False
    value = stmts[at[0]].split(f"R{reg} = ", 1)[1]
    return not re.search(rf"\bR{reg}\b", value) or bool(re.search(r"\b[a-z_]\w*\(", value))


def unobserved(regs: set[int], flags: bool, text: str, callee: Callee | None = None) -> str:
    """The reason a register-free wrapper that no longer writes REGS (and the flags, if FLAGS) would change what
    the part's entry points leave in guest state, or '' when it cannot: each `Next` entry of the part either
    has the register free in its contract, sets it itself, or leaves it unchanged (unchanged())."""
    free = clobbers()
    for name, body in ENTRY.findall(text):
        if name not in free:
            return f"{name} has no lifted contract to check the registers against"
        for r in sorted(regs):
            if f"r{r}" not in free[name] and not adapter_sets(body, r) and not unchanged(name, f"r{r}", body, text, callee):
                return f"R{r} is an output of {name}: the registers the wrapper leaves reach its caller"
        sets = {"nz", "c", "v"} if re.search(r"SET_FLAGS_(?:CMP|ADD)", body) else {"nz"} if "SET_FLAGS" in body else set()
        if flags and not all(unchanged(name, f, body, text, callee) for f in ("nz", "c", "v") if f not in free[name] | sets):
            return f"the flags the wrapper leaves reach the caller of {name}"
    return ""


DECLARATION = re.compile(r"^(?:static |extern )?([A-Za-z_][\w *]*?)\s*\b(\w+)\(([^;{)]*)\)\s*[;{]", re.M)


class FileText(str):
    """The text of a game file with an index of what it declares, so that thousands of wrappers can ask."""
    _index: dict[str, list[tuple[str, str]]] | None = None
    file = ""

    def defines(self, name: str) -> bool:
        return bool(definitions(self.file, self).get(name))

    def declarations(self, name: str) -> list[tuple[str, str]]:
        if self._index is None:
            self._index = {}
            for d in DECLARATION.finditer(self):
                self._index.setdefault(d[2], []).append((d[1], d[3]))
        return self._index.get(name, [])


def declares_otherwise(typed: str, proto: str, text: str, others: str = "") -> str | None:
    """A declaration or definition of TYPED in TEXT whose signature is not PROTO (spaces aside), or None. A second
    prototype in the same file that disagrees does not compile (asm00_2.c, 2026-12-18: another part declares
    `u32 forward_battle_emotion(u32)`, the definition is void)."""
    norm = lambda x: re.sub(r"\s+", " ", re.sub(r"\s*([*(),])\s*", r"\1", x)).strip()
    sig = lambda x: [norm(re.sub(r"\s*\b[A-Za-z_]\w*$", "", a)) if len(a.split()) > 1 or "*" in a else norm(a)
                     for a in split_params(x)]
    pm = re.fullmatch(rf"\s*(.+?)\b{re.escape(typed)}\((.*)\)\s*", proto, re.S)
    params = lambda x: [] if sig(x) == ["void"] else sig(x)
    found = others.declarations(typed) if isinstance(others, FileText) else [(d[1], d[3]) for d in DECLARATION.finditer(others) if d[2] == typed]
    if typed in text:
        found = found + [(d[1], d[3]) for d in DECLARATION.finditer(text) if d[2] == typed]
    for head, args in found:
        if head.strip() == "return":
            continue
        if pm is None or norm(head) != norm(pm[1]) or params(args) != params(pm[2]):
            return f"{norm(head)} {typed}({args.strip()})"
    return None


STRICT_WRITERS = True    # 2026-12-19: the 4b relaxations only for callees whose typed function leaves guest state alone


def guest_writer(callee: Callee | None) -> bool:
    """Whether the 4b relaxations (result narrowing, a hand-renamed wrapper parameter; unchanged() has its own check)
    are off for CALLEE: its typed function may change guest state (touches_guest, or no typed function known). Batch
    274 (2026-12-19): two such unwraps failed routes. init_spawned_panel_object reads the r6 its register-form wrapper
    of object_spawnType3 passes through (`spawned.r6`), which only the old wrapper's `R6 = r6` set; and
    spawn_linked_object_battle_spawnLinkedObject_80E1A6A leaves R5 = the spawned object from its nested GUEST_CALL,
    where its adapter's `R5 = ...` (dropped with the wrapper) put the parent back for the part's next GUEST_CALL.
    Such a callee is unwrapped only in the HEAD-before-f2e1fbc0d form (a result nobody reads)."""
    return STRICT_WRITERS and (callee is None or callee.writes)


RAW_GUEST_CALL = re.compile(r"\bGUEST_CALL_ADDR\b|\bGUEST_CALL\(|\bswi_call\b")


def raw_guest_call(text: str) -> bool:
    """Whether the part TEXT makes a guest call that is not inside a generated wrapper: a code-address call
    (GUEST_CALL_ADDR), a hand-written register-form helper or a BIOS call. Such a call has no contract a wrapper's
    sets cover, so it may read any register an earlier wrapper or adapter left. Batch 274 (2026-12-19):
    battle_aiDispatchByAIDataBLeftAbility_80A78B8 discards call_battle_getAIDataPtr_8142068's r6 result, but the
    handler it then runs through GUEST_CALL_ADDR reads r6; the unwrapped call no longer set R6 (beastsp_r1 failed)."""
    def complete(m: re.Match) -> str:
        body = helper_body(m) if "GUEST_CALL" in m["body"] else None
        if body is None:
            return m[0]
        call = re.search(r"\bGUEST_CALL\((\w+)\)", body)
        need = {r.upper() for r in contract_inputs().get(call[1], {"r11"}) if re.fullmatch(r"r(?:[0-9]|1[12])", r)}
        return "" if need <= set(re.findall(r"\b(R\d+)\s*=(?!=)", body[:call.start()])) else m[0]
    rest = WRAPPER.sub("", text)
    if RAW_GUEST_CALL.search(rest):
        rest = HELPER.sub(complete, rest)
    code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", rest, flags=re.S)
    return RAW_GUEST_CALL.search(code) is not None


def register_free(m: re.Match, cs: dict[str, Callee], text: str, edits: list | None = None, others: str = "") -> str:
    """The replacement text of the wrapper match M (a generated one, or one unwrapped into the register form) as a
    register-free direct call; raises Limit with the reason when it cannot be one. When the callers read fields of
    the result struct, the result keeps only those fields (narrow_result()); the edits the callers need (a field
    renamed, or the struct gone for a single value) go to EDITS, applied to the part after the wrapper."""
    body = [x.strip() for x in m["body"].splitlines()]
    pnames = {x.split()[-1].lstrip("*") for x in split_params(m["params"])}
    env: dict[int, str] = {}            # register -> the wrapper parameter that holds its value
    stmts: list[str] = []
    tail = ""
    callee = cs.get(m["callee"])
    if callee is not None and callee.guest:
        raise Limit(f"{callee.typed} itself uses guest registers")
    if raw_guest_call(text):
        raise Limit("the part makes a guest call outside a generated wrapper (it may read what this wrapper leaves)")
    if callee is not None and callee.adapter is not None:
        return general(m, callee, body, pnames, text, edits, others)
    for line in body:
        if (sm := SET.fullmatch(line)) and sm[2] in pnames and (re.fullmatch(r"r\d+", sm[2]) or not guest_writer(callee)):
            env[int(sm[1])] = sm[2]                              # `R5 = r5;`, or a renamed parameter `R5 = obj;`
        elif line == f"GUEST_CALL({m['callee']});":
            if callee is None:
                raise Limit(f"{m['callee']} has no typed function a wrapper can call")
            stmts += callee.statements
        elif line.startswith("return"):
            tail = line
        elif ADAPTER_STATEMENT.fullmatch(line):
            stmts.append(line)
        else:
            raise Limit(f"body not the generated shape: {line[:50]}")
    calls = [x for x in stmts if not x.startswith("SET_FLAGS")]
    if len(calls) != 1:
        raise Limit("not exactly one typed call")
    cm = ADAPTER_STATEMENT.fullmatch(calls[0])
    typed = cm["typed"]
    dest = re.match(r"R(\d+) = ", calls[0])
    proto = (m["proto"] or "").strip().rstrip(";") or (callee.prototype if callee and callee.typed == typed else "")
    pm = re.fullmatch(rf"({PRIMITIVE}(?: \*+| )){re.escape(typed)}\((.*)\)", proto)
    if not pm:
        raise Limit(f"no prototype of {typed}")
    rettype, ptypes = pm[1].strip(), split_params(pm[2])
    regs = [int(x) for x in re.findall(r"R(\d+)", calls[0][calls[0].index(typed):])]
    if len(regs) != len(ptypes):
        raise Limit("adapter arguments do not match the prototype")
    why = unobserved(set(env) | ({int(dest[1])} if dest else set()), any(x.startswith("SET_FLAGS") for x in stmts), text,
                     callee)
    if why:
        raise Limit(why)
    # tail: what the wrapper returns
    ret = m["ret"].strip()
    uses = None
    if tail and tail != "return R0;":
        if not statement_only(m["wrapper"], m["tdname"], text, m.span()):
            if guest_writer(callee):
                raise Limit("a caller reads the result's fields, and the callee's typed function changes guest state "
                            "(touches_guest)")
            uses = result_uses(m, text)            # raises Limit when a use is not `v.field` or `call(...).field`
            if not uses.fields:
                if uses.vars:
                    raise Limit("a caller reads the result's fields: a result is kept in a local that is never read")
                uses = None                        # every call is a statement (one after a comment, say)
                ret, tail = "void", ""
        else:
            ret, tail = "void", ""
    elif tail and ret != "u32":
        raise Limit("unexpected return")
    wparams = split_params(m["params"])
    wnames = [x.split()[-1] for x in wparams]
    srcs = []
    for r in regs:
        if r == 10 and r not in env:   # r10 is the toolkit and always A_eToolkit (the test pins it; claude_convert.TOOLKIT_NOTE)
            srcs.append(TOOLKIT)
        elif r not in env:
            raise Limit(f"{typed} reads R{r}, which the wrapper does not set")
        else:
            srcs.append(env[r])
    want = {}
    for src, pt in zip(srcs, ptypes):
        if src != TOOLKIT:
            want.setdefault(src, []).append(pt.split()[-1].lstrip("*"))
    rename = {}
    taken = set(wnames)
    for src, names in want.items():
        if len(names) == 1 and (names[0] not in taken or names[0] == src):
            rename[src] = names[0]
            taken.add(names[0])
    if tail == "return R0;":
        if dest and dest[1] == "0":
            result = None
        elif 0 in env:
            clobbers()
            if "r0" in _OUTPUTS.get(m["callee"], {"r0"}):
                raise Limit(f"returns R0 as it was passed in, but {m['callee']} may change it (its contract outputs r0)")
            result = env[0]
            if result in rename and sum(1 for x in srcs if x == result) != 1:
                rename.pop(result, None)
        else:
            raise Limit("returns R0, which neither the typed function nor the wrapper sets")
    keep = set()
    if uses is not None:
        src = result_sources(m)
        keep = {env[int(src[f][1:])] for f in uses.fields if re.fullmatch(r"R\d+", src[f]) and int(src[f][1:]) in env}
    for n in wnames:
        if n not in want and n != env.get(0) and n not in keep:
            rename.setdefault(n, "unused_" + n)
    name = lambda n: rename.get(n, n)
    args = []
    for src, pt in zip(srcs, ptypes):
        sm = re.fullmatch(r"([A-Z]\w*) \*\s*\w*", pt)
        if sm:       # a struct pointer parameter: the guest value becomes the pointer here
            args.append(f"G({sm[1]}, {name(src)})")
        else:
            args.append(f"({pt[:pt.rindex('*') + 1]})(uintptr_t){name(src)}" if "*" in pt else name(src))
    call = f"{typed}({', '.join(args)})"
    if uses is not None:
        if "result" in {name(n) for n in wnames}:
            raise Limit("a caller reads the result's fields, and a parameter is named result")
        ret, line, typedef, edit = narrow_result(m, uses, env, dest, stmts, call, rettype, name,
                                                 callee is None or callee.writes)
        if edits is not None:
            edits.append(edit)
        plist = ", ".join(f"u32 {name(n)}" for n in wnames) or "void"
        own = re.search(rf"^(?:static )?[\w *]+ \*?{re.escape(typed)}\([^;{{]*\)\s*\{{", text, re.M)
        declare = "" if own else f"{rettype} {typed}({', '.join(ptypes) or 'void'});\n"
        disagree = declares_otherwise(typed, declare.rstrip(";\n"), text, others) if declare else None
        if disagree:
            raise Limit(f"another declaration in the file disagrees: `{disagree}`")
        return (f"{declare}{typedef}/* generated wrapper: {m['callee']} calls its typed function "
                f"{typed} directly (C values, no guest registers) */\n"
                f"static inline {ret} {m['wrapper']}({plist}) {{\n{line}}}\n")
    if tail == "return R0;":
        if result is None:
            line = f"    return {'(u32)(uintptr_t)' if '*' in rettype else ''}{call};\n"
        else:
            line = f"    {call};\n    return {name(result)};\n"
    else:
        line = f"    {call};\n"
    plist = ", ".join(f"u32 {name(n)}" for n in wnames) or "void"
    own = re.search(rf"^(?:static )?[\w *]+ \*?{re.escape(typed)}\([^;{{]*\)\s*\{{", text, re.M)
    declare = "" if own else f"{rettype} {typed}({', '.join(ptypes) or 'void'});\n"
    disagree = declares_otherwise(typed, declare.rstrip(";\n"), text, others) if declare else None
    if disagree:
        raise Limit(f"another declaration in the file disagrees: `{disagree}`")
    return (f"{declare}/* generated wrapper: {m['callee']} calls its typed function "
            f"{typed} directly (C values, no guest registers) */\n"
            f"static inline {ret} {m['wrapper']}({plist}) {{\n{line}}}\n")

# Off, a callee whose typed function still makes guest calls is called directly even when its adapter puts r4 to r12 back
# after them; tools/abi/preserves.py then names the parts where that shows (343 of 2,800 on 2026-12-22). UNWRAP_STRICT=1 keeps
# those wrappers, for exactly these parts.
STRICT_RESTORES = os.environ.get("UNWRAP_STRICT", "") == "1"


def restores(callee: Callee, a, text: str) -> None:
    """Refuse a callee whose adapter puts r4 to r12 back after guest calls of its typed function when that shows. An entry
    whose original never changes the register is preserves.py's to check. One whose original changes it on some path, and
    whose callers read it, is not (a value that should be the entry's on the other paths): object_destroySelfAndRemove left
    the spawn attributes of build_spawn_attrs_from_object in r4 (2026-12-22, farm.py's filled-in calls)."""
    put = {r for r in a.kept - {"LR"} | set(a.out) if int(r[1:]) > 3}
    if not callee.writes or not put:
        return
    if STRICT_RESTORES:
        raise Limit(f"the adapter puts {', '.join(sorted(put))} back after guest calls of its typed function")
    if why := unobserved({int(r[1:]) for r in put}, False, text, callee):
        raise Limit(f"the adapter puts registers back after guest calls: {why}")


def handed_back(text: str, skip: tuple[int, int]) -> dict[int, str]:
    """Register -> callee, for the registers a call of the part TEXT (outside SKIP) reads after GUEST_CALL(X) though
    neither the wrapper sets it nor X may change it: the value is what an earlier wrapper left there. Without that
    wrapper's `Rn = ...` it is the entry's caller's (battle_ai_findEnemyTargets_80E1670: battleObject_computeMoveTarget-
    Panel_80E16CC hands back r4, the list the wrapper before it had set; targets 1 and 2 were looked up in a stale
    list, nine routes, 2026-12-22)."""
    import contract_outputs
    out: dict[int, str] = {}
    wrappers = list(WRAPPER.finditer(text))
    for m in HELPER.finditer(text):
        if m.start() < skip[1] and m.end() > skip[0] or "GUEST_CALL(" not in m["body"]:
            continue
        w = next((w for w in wrappers if w.start() <= m.start() < w.end()), None)
        body = re.sub(r"/\*.*?\*/|//[^\n]*", " ", m["body"], flags=re.S)
        call = re.search(r"\bGUEST_CALL\((\w+)\)", body)
        if not call:
            continue
        ch = contract_outputs.may_change(call[1])
        own = {int(r) for r in re.findall(r"\bR(\d+)\s*=(?!=)", body[:call.start()])}
        after = body[call.end():]
        reads = {int(r) for r in re.findall(r"\bR(\d+)\b(?!\s*=(?!=))", after)}
        if w and w["tdname"]:
            try:
                src = result_sources(w)
                reads = {int(src[f][1:]) for f in result_uses(w, text).fields if re.fullmatch(r"R\d+", src[f])}
            except Limit:
                pass
        for r in reads - own - {10}:
            if ch is not None and f"r{r}" not in ch:
                out[r] = call[1]
    return out


_OWN: dict[str, frozenset[str]] = {}
_CONTRACTS: dict = {}


def sets_itself(entry: str) -> frozenset[str]:
    """The registers the original ENTRY's own instructions set (a pop aside; tools/abi/stale_regs.py's Stale.own)."""
    import types

    import leftovers
    import stale_regs
    if not _CONTRACTS:
        _CONTRACTS.update(leftovers.load_contracts().by_entry)
    if entry not in _OWN:
        c = _CONTRACTS.get(entry)
        an = types.SimpleNamespace(entries={entry: types.SimpleNamespace(unit=c)} if c is not None and c.source else {})
        _OWN[entry] = stale_regs.Stale(an).own(entry)
    return _OWN[entry]


def still_needed(m: re.Match, callee: Callee | None, text: str) -> None:
    """Refuse the rewrite of wrapper or helper M when a later call hands back a register that M left (handed_back())."""
    left = {int(r) for r in re.findall(r"\bR(\d+)\s*=(?!=)", m["body"] if "body" in m.re.groupindex else m[0])}
    if callee is not None and callee.adapter is not None:
        left |= {int(r[1:]) for r in set(callee.adapter.out) | callee.adapter.kept if r[1:].isdigit()}
    back = handed_back(text, m.span())
    if back:                  # a register the original never sets holds what the entry's caller left, for both
        own = {r for name, _ in ENTRY.findall(text) for r in sets_itself(name)}
        back = {r: c for r, c in back.items() if f"r{r}" in own}
    if hit := sorted(left & set(back)):
        raise Limit(f"{', '.join(f'R{r}' for r in hit)}: {back[hit[0]]} hands back what this wrapper leaves there")


def out_name(declaration: str) -> str:
    """`left_r1` of `u32 left_r1 = R1;`, a local of an adapter that its typed function fills."""
    return declaration.split("=")[0].rstrip("; ").split()[-1].lstrip("*")


def leaves(entry: str, reg: str) -> bool:
    """Whether the original ENTRY gives REG (`R7`) back as it was, on every path: the wrapper's own value is still there."""
    import contract_outputs
    ch = contract_outputs.may_change(entry)
    return reg in GIVEN_BACK.get(entry, "").split() or ch is not None and reg.lower() not in ch


def passed_on(callee: Callee, reg: str, read_back: set[str], text: str) -> bool:
    """Whether the entry value of REG (`r2`, `c`), which CALLEE's adapter hands its typed function, is only given back
    where the function leaves it alone, and nobody reads it there: REG is no input of the original, the caller does not
    read it after the call, nor does the caller of the part. Any value will do then."""
    if (ins := contract_inputs().get(callee.name)) is None or reg in ins or reg in read_back:
        return False
    if reg.startswith("r"):
        return not unobserved({int(reg[1:])}, False, text, callee)
    return not unobserved(set(), True, text, callee)


def reads_around(callee: Callee, a, env: dict) -> None:
    """Refuse a callee that may read a register past its typed function: its contract has the input and the wrapper sets
    it, its adapter does not pass it on, and there are guest calls below (spawn_collision_region_impl: the damage in
    r6 and the kind in r7 reach object_spawnType3's callee; sub_80F622A spawned the wrong region, 2026-12-22)."""
    if not callee.writes:
        return
    given = {int(r[1:]) for x in [*a.args, *a.out.values()] for r in re.findall(r"\bR\d+", x)}
    ins = {int(r[1:]) for r in contract_inputs().get(callee.name, set()) if re.fullmatch(r"r(?:[0-9]|1[12])", r)}
    if past := sorted((set(env) & ins) - given):
        raise Limit(f"{callee.name} reads {', '.join(f'R{r}' for r in past)} around its typed function")


def general(m: re.Match, callee: Callee, body: list[str], pnames: set[str], text: str, edits: list | None,
            others: str) -> str:
    """register_free() for a callee with a symbolic adapter: the wrapper calls the typed function with the arguments the
    adapter gives it, and returns the values the adapter would leave in the registers and flags its callers read."""
    import adapters
    a = callee.adapter
    env: dict[int, str] = {}
    tail = ""
    called = False
    for line in body:
        sm = SET.fullmatch(line)
        if sm and not called and sm[2] in pnames and (re.fullmatch(r"r\d+", sm[2]) or not guest_writer(callee)):
            env[int(sm[1])] = sm[2]
        elif line == f"GUEST_CALL({m['callee']});" and not called:
            called = True
        elif line.startswith("return") and called:
            tail = line
        elif called and tail:
            tail += " " + line                         # a result struct over several lines
        else:
            raise Limit(f"body not the generated shape: {line[:50]}")
    if not called:
        raise Limit("no GUEST_CALL of the callee")
    written = {int(r[1:]) for r in a.out}
    restores(callee, a, text)
    reads_around(callee, a, env)
    why = unobserved(set(env) - {int(r[1:]) for r in a.kept if r[1:].isdigit()} | written | (
        {int(r[1:]) for r in a.kept if r[1:].isdigit() and int(r[1:]) in env}), a.nz is not None or a.cv is not None or a.c is not None, text, callee)
    if why:
        raise Limit(why)
    wparams = split_params(m["params"])
    wnames = [x.split()[-1].lstrip("*") for x in wparams]
    ret = m["ret"].strip()
    uses = None
    if tail and tail != "return R0;":
        if statement_only(m["wrapper"], m["tdname"], text, m.span()):
            ret, tail = "void", ""
        else:
            uses = result_uses(m, text)
            if not uses.fields:
                if uses.vars:
                    raise Limit("a caller reads the result's fields: a result is kept in a local that is never read")
                uses, ret, tail = None, "void", ""
    elif tail and ret != "u32":
        raise Limit("unexpected return")
    # the wrapper's parameters, named as the typed function names them where one is a whole argument
    ptypes = split_params(re.fullmatch(r".*?\((.*)\)", callee.prototype)[1])
    want: dict[str, list[str]] = {}
    for arg, pt in zip(a.args, ptypes):
        am = re.fullmatch(r"(?:\((?:u8|u16|s8|s16)\)\s*)?R(\d+)|G\(\w+, R(\d+)\)", arg)
        if am and (src := env.get(int(am[1] or am[2]))):
            want.setdefault(src, []).append(pt.split()[-1].lstrip("*"))
    outs = {out_name(o) for o in a.outs}
    taken = set(wnames) | outs | {"result"}
    rename: dict[str, str] = {}
    for src, names in want.items():
        if len(names) == 1 and (names[0] not in taken or names[0] == src) and not REGISTER_LIKE.match(names[0]):
            rename[src] = names[0]
            taken.add(names[0])
    name = lambda n: rename.get(n, n)

    def over(expr: str, where: str) -> str:
        """EXPR of the adapter with the wrapper's parameters for the entry registers."""
        values = {}
        for r in set(adapters.REG.findall(expr)):
            if r in ("SP", "LR"):
                raise Limit(f"{where} uses {r}")
            n = int(r[1:])
            if n in env:
                values[r] = name(env[n])
            elif n == 10:
                values[r] = TOOLKIT
            elif re.fullmatch(rf"(?:\(\w+\)\s*)?{r}|u32 \w+ = {r};?", expr) and passed_on(callee, r.lower(), read_back, text):
                values[r] = "0"
            else:
                raise Limit(f"{where} reads {r}, which the wrapper does not set")
        for f in ENTRY_FLAGS.keys() & set(re.findall(r"\w+", expr)):
            if not passed_on(callee, ENTRY_FLAGS[f], read_back, text):
                raise Limit(f"{where} reads a flag the wrapper does not set")
            values[f] = "false"
        return adapters.substitute(expr, values).replace(f"G(Toolkit, {TOOLKIT})", "&eToolkit")

    source = result_sources(m) if uses is not None else {}
    read_back = {FLAG_KIND.get(x, x.lower()) for x in (source[f] for f in uses.fields)} if uses is not None else {"r0"} if tail else set()
    args = [over(x, callee.typed) for x in a.args]
    typed = callee.new_name or callee.typed

    def register(n: int) -> str:
        r = f"R{n}"
        if a.out.get(r) == adapters.UNKNOWN:
            raise Limit(f"a caller reads the result's fields: guest {r}, which the adapter works out in a way that is not read")
        if r in a.out:
            return over(a.out[r], f"R{n} after {callee.name}")
        if r in a.kept or not callee.writes:
            if n in env:
                return name(env[n])
        if n in env and leaves(callee.name, r):
            return name(env[n])
        raise Limit(f"a caller reads the result's fields: guest {r}, which neither the wrapper nor the adapter sets")

    fields: list[tuple[str, str, str, str]] = []           # (old field, new field, type, value)
    if tail == "return R0;":
        fields.append(("", "", "u32", register(0)))
    elif uses is not None:
        source = result_sources(m)
        for f in uses.fields:
            src = source[f]
            if src in FLAG_FIELD:
                w = FLAG_FIELD[src]
                try:
                    e = adapters.flag(a.nz if w in "zn" else a.c if w == "c" else a.cv, w)
                except adapters.Unread as x:
                    raise Limit(f"a caller reads the result's fields: .{f}: {x}")
                fields.append((f, f, "bool", over(e, "a flag")))
            elif re.fullmatch(r"R\d+", src):
                e = register(int(src[1:]))
                fm = re.fullmatch(r"result\.(\w+)", e)
                new = f if not re.fullmatch(r"r\d+", f) else fm[1] if fm and not REGISTER_LIKE.match(fm[1]) else \
                    e if e in {name(n) for n in wnames} | {"result"} and not REGISTER_LIKE.match(e) else "value"
                fields.append((f, new, "u32", e))
            else:
                raise Limit(f"a caller reads the result's fields: .{f} is {src}")
        seen: set[str] = set()
        for i, (f, n, t, e) in enumerate(fields):
            k, base = 2, n
            while n in seen:
                n, k = f"{base}{k}", k + 1
            seen.add(n)
            fields[i] = (f, n, t, e)
    rettype = re.match(rf"(.*?)\b{re.escape(typed)}\(", callee.prototype)[1].strip()
    call = f"{typed}({', '.join(args)})"
    decls = "".join(f"    {over(o, callee.typed)}\n" for o in a.outs)
    if "result" in {name(n) for n in wnames}:
        raise Limit("a parameter is named result")
    whole = " ".join(e for *_, e in fields)
    nres = len(re.findall(r"(?<![\w.>])result\b", whole))
    if fields and rettype == "void" and nres:
        raise Limit("reads the result of a void function")
    typedef = ""
    single = len(fields) == 1
    pre = f"    {call};\n" if not nres else f"    {rettype}{'' if rettype.endswith('*') else ' '}result = {call};\n"
    if not fields:
        line = f"    {call};\n"
    elif single:
        e = fields[0][3]
        if nres == 1 and not a.outs and re.fullmatch(r"result(?:\.\w+)?", e):
            line = f"    return {call}{e[6:]};\n"
        else:
            line = pre + f"    return {e};\n"
        ret = fields[0][2]
    else:
        ret = m["tdname"]
        typedef = f"typedef struct {{ {' '.join(f'{t} {n};' for _, n, t, _ in fields)} }} {ret};\n"
        line = pre + f"    return ({ret}){{ {', '.join(e for *_, e in fields)} }};\n"
    line = decls + line
    for n in wnames:
        if not re.search(rf"(?<![\w.>]){re.escape(name(n))}\b", line) and n not in rename:
            rename[n] = "unused_" + n
    if uses is not None and edits is not None:
        edits.append(field_edit(m["tdname"], m["wrapper"], uses, {f: None if single else n for f, n, *_ in fields}, ret, single))
    plist = ", ".join(f"u32 {name(n)}" for n in wnames) or "void"
    own = re.search(rf"^(?:static )?(?:inline )?[\w *]+ \*?{re.escape(callee.typed)}\([^;{{]*\)\s*\{{", text, re.M)
    if own and callee.file and re.search(rf"^Next {re.escape(callee.name)}\(void\)", text, re.M) is None and callee.new_name:
        own = None
    if own and (callee.new_name or callee.types):
        raise Limit("the part defines the callee itself, and its name or type would change")
    declare = "" if own else callee.prototype + ";\n"
    if declare and getattr(others, "file", callee.file) != callee.file and isinstance(others, FileText) and others.defines(typed):
        raise Limit(f"the file has a function {typed} of its own")
    disagree = declares_otherwise(typed, callee.prototype, text, others) if declare else None
    if disagree and not callee.types:
        raise Limit(f"another declaration in the file disagrees: `{disagree}`")
    return (f"{declare}{typedef}/* generated wrapper: {m['callee']} calls its typed function "
            f"{typed} directly (C values, no guest registers) */\n"
            f"static inline {ret} {m['wrapper']}({plist}) {{\n{line}}}\n")


# ── hand-written call helpers ───────────────────────────────────────────────────────────────────────────────
# A static function that puts C values into registers, makes one guest call and reads registers back, written by hand
# (`register form: calls X outside this file, which has no typed C interface yet`) or a generated wrapper changed by
# hand. Same meaning as a generated wrapper, any shape: saves and restores around the call, `*out = R1;`, a result
# struct of its own.
HELPER = re.compile(
    r"(?P<note>(?:/\*(?:(?!\*/).)*?\*/\n)?)static (?:inline )?(?P<ret>(?:const |struct )?\w+ \*?)(?P<name>\w+)\((?P<params>[^)]*)\)\s*"
    r"\{(?P<body>[^\n]*\}|.*?\n\})\n", re.S)
FIXED_ADDRESS = re.compile(r"\bGUEST_CALL_ADDR\(\s*\(?A_(\w+)\s*[+|]\s*1u?\)?\s*\)")
FLAG_CALL = re.compile(r"\b(ZERO|NEGATIVE|CARRY|OVERFLOW)_FLAG\(\)")
FLAG_KIND = {f"{x}_FLAG()": y for x, y in FLAG_NAMES.items()}


def helper_body(m: re.Match) -> str | None:
    """The body of helper match M without comments, when it makes exactly one guest call of a named function."""
    body = re.sub(r"/\*.*?\*/|//[^\n]*", " ", m["body"][:m["body"].rindex("}")], flags=re.S)
    body = FIXED_ADDRESS.sub(lambda x: f"GUEST_CALL({x[1]})", body)
    if len(re.findall(r"\bGUEST_CALL\(", body)) != 1 or re.search(r"\bGUEST_CALL_ADDR\b|\bswi_call\b|\bSP\b|\bcpu\b", body):
        return None
    return body


def helper(m: re.Match, cs: dict[str, Callee], text: str, others: str) -> tuple[str, str, str, str]:
    """(old name, new name, replacement text, callee) of helper match M as a direct call; raises Limit."""
    import adapters
    body = helper_body(m)
    if body is None:
        raise Limit("not one guest call of a named function")
    params = split_params(m["params"])
    names = {x.split()[-1].lstrip("*") for x in params}
    env: dict[int, str] = {}
    saved: dict[str, str] = {}
    before: list[str] = []
    after: list[str] = []
    target = ""
    for st in adapters.split_top(" ".join(body.split()), ";"):
        if re.match(r"(?:if|for|while|do|switch|goto|else)\b|[{}]", st):
            raise Limit("a helper with a branch")
        g = re.fullmatch(r"GUEST_CALL\((\w+)\)", st)
        if g:
            target = g[1]
            continue
        if target:
            after.append(st)
            continue
        parts = adapters.split_top(st, ",")
        if all(re.match(r"R(?:[0-9]|1[0-2])\s*=(?!=)", x) for x in parts):
            for x in parts:
                r, e = (y.strip() for y in x.split("=", 1))
                if adapters.REG.search(e) or re.search(r"=(?!=)|\?", e):
                    raise Limit("a helper that computes with registers before the call")
                env[int(r[1:])] = e
            continue
        d = re.fullmatch(r"(?:u32|s32) (.*)", st)
        ds = [re.fullmatch(r"(\w+)\s*=\s*(R(?:[0-9]|1[0-2])|LR)", x) for x in adapters.split_top(d[1], ",")] if d else [None]
        if d and all(ds):
            saved.update({x[1]: x[2] for x in ds})
            continue
        if adapters.REG.search(st) or FLAG_CALL.search(st):
            raise Limit("a helper that reads registers before the call")
        before.append(st)
    callee = cs.get(target)
    if callee is None:
        raise Limit(f"{target} has no typed function a wrapper can call")
    a = callee.symbolic
    if a is None:
        raise Limit(f"the adapter of {target} is not read (tools/adapters.py show {target})")
    if callee.guest:
        raise Limit(f"{callee.typed} itself uses guest registers")
    if raw_guest_call(text):
        raise Limit("the part makes a guest call outside a generated wrapper (it may read what this wrapper leaves)")
    restores(callee, a, text)
    reads_around(callee, a, env)
    out_regs = {int(r[1:]) for r in a.out} | set(env)
    why = unobserved(out_regs, a.nz is not None or a.cv is not None or a.c is not None, text, callee)
    if why:
        raise Limit(why)

    def over(expr: str, where: str) -> str:
        values = {}
        for r in set(adapters.REG.findall(expr)):
            if r in ("SP", "LR"):
                raise Limit(f"{where} uses {r}")
            n = int(r[1:])
            if n in env:
                values[r] = env[n]
            elif n == 10:
                values[r] = TOOLKIT
            elif re.fullmatch(rf"(?:\(\w+\)\s*)?{r}|u32 \w+ = {r};?", expr) and passed_on(callee, r.lower(), read_back, text):
                values[r] = "0"
            else:
                raise Limit(f"{where} reads {r}, which the wrapper does not set")
        for f in ENTRY_FLAGS.keys() & set(re.findall(r"\w+", expr)):
            if not passed_on(callee, ENTRY_FLAGS[f], read_back, text):
                raise Limit(f"{where} reads a flag the wrapper does not set")
            values[f] = "false"
        return adapters.substitute(expr, values).replace(f"G(Toolkit, {TOOLKIT})", "&eToolkit")

    used = set(re.findall(r"\b[A-Za-z_]\w*\b", " ".join([*before, *after, *env.values(), *a.outs]))) | names
    result = next(x for x in ("result", "outcome", "answer", "returned") if x not in used)
    name_result = lambda e: re.sub(r"(?<![\w.>])result\b", result, e)

    def register(r: str) -> str:
        if a.out.get(r) == adapters.UNKNOWN:
            raise Limit(f"a caller reads the result's fields: guest {r}, which the adapter works out in a way that is not read")
        if r in a.out:
            return name_result(over(a.out[r], f"{r} after {callee.name}"))
        if (r in a.kept or not callee.writes or leaves(callee.name, r)) and r[1:].isdigit() and int(r[1:]) in env:
            return env[int(r[1:])]
        raise Limit(f"a caller reads the result's fields: guest {r}, which neither the helper nor the adapter sets")

    def flag(m2: re.Match) -> str:
        w = FLAG_FIELD[m2[0]]
        try:
            e = adapters.flag(a.nz if w in "zn" else a.c if w == "c" else a.cv, w)
        except adapters.Unread as x:
            raise Limit(f"a caller reads the result's fields: a flag: {x}")
        return f"({name_result(over(e, 'a flag'))})"

    left = " ".join(st for st in after if not re.fullmatch(r"(R\d+|LR)\s*=\s*(\w+)", st))
    read_back = {r.lower() for r in adapters.REG.findall(left)} | {FLAG_KIND[x[0]] for x in FLAG_CALL.finditer(left)}
    post = []
    for st in after:
        r = re.fullmatch(r"(R(?:[0-9]|1[0-2])|LR)\s*=\s*(\w+)", st)
        if r and saved.get(r[2]) == r[1]:
            continue
        if all((q := re.fullmatch(r"(R(?:[0-9]|1[0-2])|LR)\s*=\s*(\w+)", x)) and saved.get(q[2]) == q[1] for x in adapters.split_top(st, ",")):
            continue
        if re.search(r"(?<![\w.>])(?:R(?:[0-9]|1[0-2])|SP|LR)\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)", st) or "SET_FLAGS" in st:
            raise Limit("a helper that writes registers after the call")
        if set(re.findall(r"\b\w+\b", st)) & set(saved):
            raise Limit("a helper that uses a register it saved")
        st = FLAG_CALL.sub(flag, st)
        st = adapters.REG.sub(lambda x: adapters.paren(register(x[1])), st)
        st = re.sub(r"\breturn \((\w+(?:\.\w+)?)\)$", r"return \1", st)
        post.append(st)
    args = [over(x, callee.typed) for x in a.args]
    pointers = {x.split()[-1].lstrip("*"): x.split()[-2] for x in params if re.fullmatch(r"[A-Z]\w* \*\w+", x)}
    args = [re.sub(r"G\((\w+), \(?\(u32\)\(uintptr_t\)(\w+)\)?\)", lambda x: x[2] if pointers.get(x[2]) == x[1] else x[0], x) for x in args]
    typed = callee.new_name or callee.typed
    rettype = re.match(rf"(.*?)\b{re.escape(typed)}\(", callee.prototype)[1].strip()
    call = f"{typed}({', '.join(args)})"
    uses = len(re.findall(rf"(?<![\w.>]){result}\b", " ; ".join(post)))
    if uses and rettype == "void":
        raise Limit("reads the result of a void function")
    lines = [*before, *(over(o.rstrip(";"), callee.typed) for o in a.outs)]
    if uses == 1 and len(post) == 1 and not a.outs and (rm := re.fullmatch(rf"return {result}((?:\.\w+)?)", post[0])):
        lines.append(f"return {call}{rm[1]}")
    else:
        lines.append(f"{rettype}{'' if rettype.endswith('*') else ' '}{result} = {call}" if uses else call)
        lines += post
    old = m["name"]
    new = old if old.startswith("call_") else f"call_{old}"
    if new != old:
        entry = ENTRY.search(text)
        if re.search(rf"\b{re.escape(new)}\b", text) or isinstance(others, FileText) and others.defines(new):
            new = f"{new}_{entry[1]}" if entry else new
        if re.search(rf"\b{re.escape(new)}\b", text) or isinstance(others, FileText) and others.defines(new):
            raise Limit(f"the name {new} is taken")
    if re.search(rf"^(?:static )?(?:inline )?[\w *]+ \*?{re.escape(callee.typed)}\([^;{{]*\)\s*\{{", text, re.M):
        raise Limit("the part defines the callee itself")
    if isinstance(others, FileText) and others.file != callee.file and others.defines(typed):
        raise Limit(f"the file has a function {typed} of its own")
    disagree = declares_otherwise(typed, callee.prototype, text, others)
    if disagree and not callee.types:
        raise Limit(f"another declaration in the file disagrees: `{disagree}`")
    if "R10" in m["params"]:
        raise Limit("odd parameters")
    out = (f"{callee.prototype};\n/* generated wrapper: {target} calls its typed function {typed} directly (C values, no guest registers) */\n"
           f"static inline {m['ret']}{new}({' '.join(m['params'].split()) or 'void'}) {{\n" + "".join(f"    {x};\n" for x in lines) + "}\n")
    return old, new, out, target


def rewrite_helpers(text: str, cs: dict[str, Callee], others: str, limits: list[str]) -> tuple[str, list[str]]:
    """TEXT with every helper that can be a direct call rewritten, and the callees called."""
    used: list[str] = []
    pos = 0
    while (m := HELPER.search(text, pos)) is not None:
        if "GUEST_CALL" not in m["body"] or WRAPPER.match(text, m.start()) or helper_body(m) is None:
            pos = m.start() + max(1, len(m["note"]) + 1)
            continue
        try:
            old, new, out, target = helper(m, cs, text, others)
            still_needed(m, cs.get(target), text)
        except Limit as e:
            limits.append(f"{m['name']}: {e}")
            pos = m.end() - 1
            continue
        rest = lambda t: t if new == old else re.sub(rf"(?<![\w.>]){re.escape(old)}\b(?=\s*\()", new, t)
        head, tail = rest(text[:m.start()]), rest(text[m.end():])
        text = head + out + tail
        pos = len(head) + len(out)
        used.append(target)
    return text, used


def convert_part(text: str, cs: dict[str, Callee], others: str, limits: list[str]) -> tuple[str, list[str]]:
    """(the part TEXT with every wrapper and helper that can be a direct call as one, the callees called directly)."""
    text, used = rewrite_helpers(text, cs, others, limits)
    edits: list = []

    def one(m: re.Match) -> str:
        mine: list = []            # kept only when the wrapper changes: a reason may come after its edit
        try:
            still_needed(m, cs.get(m["callee"]), text)
            out = register_free(m, cs, text, mine, others)
            edits.extend(mine)
        except Limit as e:
            try:                                   # a generated wrapper changed by hand
                if not str(e).startswith("body not the generated shape"):
                    raise e
                h = HELPER.search(m[0])
                old, new, body, _ = helper(h, cs, text, others)
                if old != new:
                    raise e
                out = m[0][:h.start()] + body
            except Limit as e2:
                limits.append(f"{m['wrapper']}: {e2}")
                return m[0]
        used.append(m["callee"])
        return out
    new = WRAPPER.sub(one, text)
    for edit in edits:
        new = edit(new)
    return new, list(dict.fromkeys(used))


def field_edit(td: str, w: str, uses: "Uses", rename: dict[str, str | None], ret: str, single: bool):
    """The edit of a part whose wrapper W now returns the fields RENAME (old field -> new, None for the value itself)."""
    def edit(text: str) -> str:
        for v in uses.vars:
            if single:
                text = re.sub(rf"\b{re.escape(td)}(\s+){re.escape(v)}\b", rf"{ret}\g<1>{v}", text)
            for f, n in rename.items():       # through a mark: a new name may be another field's old one
                text = re.sub(rf"(?<![\w.>]){re.escape(v)}\.{f}\b", v if n is None else f"{v}.\x01{n}", text)
        if uses.direct:
            pos = 0
            while (c := re.search(rf"\b{re.escape(w)}\s*\(", text[pos:])) is not None:
                start = pos + c.start()
                end = call_end(text, pos + c.end() - 1)
                fm = re.match(r"\s*\.(\w+)\b", text[end:])
                if fm and fm[1] in rename:
                    n = rename[fm[1]]
                    text = text[:end] + ("" if n is None else f".\x01{n}") + text[end + fm.end():]
                pos = end if end > start else start + 1
        return text.replace("\x01", "")
    return edit


FLAG_FIELD = {"ZERO_FLAG()": "z", "NEGATIVE_FLAG()": "n", "CARRY_FLAG()": "c", "OVERFLOW_FLAG()": "v"}


@dataclasses.dataclass
class Uses:
    vars: list[str]          # locals declared with the result type
    fields: list[str]        # the fields the callers read, in the struct's order
    direct: bool             # some caller reads `call_X(...).field` directly


def struct_fields(td_text: str) -> list[str]:
    """The field names of `typedef struct { u32 r0, r5; bool z; } T;`, in order."""
    inner = re.sub(r"/\*.*?\*/", " ", td_text, flags=re.S).split("{", 1)[1].split("}", 1)[0]
    return re.findall(r"(\w+)\s*[,;]", inner)


def result_sources(m: re.Match) -> dict[str, str]:
    """Field -> the value the register-form wrapper M puts in it (`R5`, `ZERO_FLAG()`), by position."""
    names = struct_fields(m["td"]) if m["td"] else []
    tail = m["body"].split("return", 1)[1] if "return" in m["body"] else ""
    init = re.search(r"\{(.*)\}", tail, re.S)
    inits = [x.strip() for x in init[1].split(",")] if init else []
    if not names or len(inits) != len(names):
        raise Limit("a caller reads the result's fields, and its fields and values do not line up")
    return dict(zip(names, inits))


def call_end(text: str, open_paren: int) -> int:
    """The index just after the `)` that closes the `(` at OPEN_PAREN."""
    depth = 0
    for i in range(open_paren, len(text)):
        depth += {"(": 1, ")": -1}.get(text[i], 0)
        if depth == 0:
            return i + 1
    return len(text)


def result_uses(m: re.Match, text: str) -> Uses:
    """How the part uses the struct result of wrapper M: only through locals of the result type whose fields it
    reads (`T v = call_X(...); ... v.r5`, `v = call_X(...)`) and `call_X(...).r5`; raises Limit otherwise."""
    td, w = m["tdname"], m["wrapper"]
    if not td:
        raise Limit("a caller reads the result's fields, and the result type is not the wrapper's own")
    fields_decl = struct_fields(m["td"])
    rest = text[:m.start()] + "\n" * m[0].count("\n") + text[m.end():]
    code = re.sub(r"/\*.*?\*/|//[^\n]*", lambda x: " " * len(x[0]), rest, flags=re.S)
    vars_: list[str] = []
    for t in re.finditer(rf"\b{re.escape(td)}\b", code):
        d = re.match(r"\s+(\w+)\s*([=;])", code[t.end():])
        if not d:
            raise Limit("a caller reads the result's fields: the result type is used other than for a local")
        vars_.append(d[1])
    read: set[str] = set()
    direct = False
    for v in set(vars_):
        for u in re.finditer(rf"(?<![\w.>]){re.escape(v)}\b", code):
            before = code[:u.start()].rstrip()
            after = code[u.end():]
            if before.endswith(td):
                continue                                                  # the declaration
            f = re.match(r"\.(\w+)\b(?!\s*(?:=(?!=)|[-+*/%&|^]=|\+\+|--))", after)
            if f and f[1] in fields_decl:
                read.add(f[1])
                continue
            if re.match(rf"\s*=\s*{re.escape(w)}\s*\(", after):
                continue                                                  # `v = call_X(...)`
            raise Limit(f"a caller reads the result's fields: {v} is used other than by reading a field")
    for c in re.finditer(rf"\b{re.escape(w)}\s*\(", code):
        end = call_end(code, c.end() - 1)
        before = code[:c.start()].rstrip()
        f = re.match(r"\s*\.(\w+)\b", code[end:])
        if f and f[1] in fields_decl:
            read.add(f[1])
            direct = True
        elif before.endswith("=") and code[end:].lstrip()[:1] in (";", ",") and re.search(rf"(?:\b{re.escape(td)}\s+)?\b(?:{'|'.join(map(re.escape, vars_)) or '(?!)'})\s*=$", before):
            continue
        elif before[-1:] in (";", "{", "}", "") and code[end:].lstrip()[:1] == ";":
            continue                                                      # a call statement
        else:
            raise Limit("a caller reads the result's fields: a call is used other than by reading a field")
    return Uses(sorted(set(vars_)), [f for f in fields_decl if f in read], direct)


def narrow_result(m: re.Match, uses: Uses, env: dict[int, str], dest, stmts: list[str], call: str,
                  rettype: str, name, writes: bool = True) -> tuple[str, str, str, object]:
    """(return type, body, typedef text, edit of the part) of wrapper M whose callers read USES.fields: each field
    gets its value from C (the typed function's result, the argument the wrapper put in that register, or a flag
    computed from them as the adapter's SET_FLAGS does), and the struct keeps only those fields. One field: the
    wrapper returns it as a value and `v.field` becomes `v`. A `rN` field is renamed for what it holds (`result`
    or the parameter's name). Raises Limit when a field would need a guest register or flag the wrapper does not
    set. When the typed function may change guest state (WRITES, touches_guest: a GUEST_CALL in a wrapper it calls),
    a register after the call is not the argument the wrapper put there, so only the typed result is known
    (callPossiblyGetBattleEmotion_8015B54: forward_battle_emotion leaves R0..R6 from the guest callee)."""
    td = m["tdname"]
    source = result_sources(m)
    val: dict[int, str] = {r: name(p) for r, p in env.items()}
    flags: dict[str, str] = {}
    called = False
    result = "(u32)(uintptr_t)" + call if "*" in rettype else call
    for st in stmts:
        if st.startswith("SET_FLAGS_NZ"):
            r = int(re.search(r"R(\d+)", st)[1])
            if r not in val:
                raise Limit(f"a caller reads the result's fields: the flags come from R{r}, which the wrapper does not set")
            x = val[r]
            flags = {"z": f"{x} == 0", "n": f"(s32){x} < 0"}
        elif st.startswith("SET_FLAGS_CMP"):
            a, b = (int(x) for x in re.findall(r"R(\d+)", st))
            if a not in val or b not in val:
                raise Limit("a caller reads the result's fields: the flags compare a register the wrapper does not set")
            x, y = val[a], val[b]
            flags = {"z": f"{x} == {y}", "n": f"(s32)({x} - {y}) < 0", "c": f"{x} >= {y}",
                     "v": f"((({x} ^ {y}) & ({x} ^ ({x} - {y}))) >> 31) != 0"}
        else:
            called = True
            if writes:
                val = {}
            if dest:
                val[int(dest[1])] = "result"
    if not called:
        raise Limit("a caller reads the result's fields, and there is no typed call")
    out: list[tuple[str, str, str]] = []           # (old field, new field, C expression)
    for f in uses.fields:
        src = source[f]
        if src in FLAG_FIELD:
            if FLAG_FIELD[src] not in flags:
                raise Limit(f"a caller reads the result's fields: .{f} is a flag the typed function does not set")
            out.append((f, f, flags[FLAG_FIELD[src]]))
        elif re.fullmatch(r"R\d+", src) and int(src[1:]) in val:
            x = val[int(src[1:])]
            out.append((f, ("result" if x == "result" else x) if re.fullmatch(r"r\d+", f) else f, x))
        else:
            raise Limit(f"a caller reads the result's fields: .{f} is guest {src}, which the wrapper does not set"
                        + (f" or the typed function may change" if writes and re.fullmatch(r"R\d+", src) else ""))
    if len(set(n for _, n, _ in out)) != len(out):
        raise Limit("a caller reads the result's fields, and two would get the same name")
    uses_result = any(re.search(r"\bresult\b", e) for _, _, e in out)
    pre = f"    u32 result = {result};\n" if uses_result else f"    {call};\n"
    if len(out) == 1:
        f, _, e = out[0]
        typ = "bool" if source[f] in FLAG_FIELD else "u32"
        body = f"    return {result};\n" if e == "result" else pre + f"    return {e};\n"
        typedef = ""
        rename = {f: None}
        ret = typ
    else:
        decl = " ".join(f"{'bool' if source[f] in FLAG_FIELD else 'u32'} {n};" for f, n, _ in out)
        typedef = f"typedef struct {{ {decl} }} {td};\n"
        body = pre + f"    return ({td}){{ {', '.join(e for _, _, e in out)} }};\n"
        rename = {f: n for f, n, _ in out if f != n}
        ret = td
    w = m["wrapper"]
    single = len(out) == 1
    vars_ = list(uses.vars)

    def edit(text: str) -> str:
        for v in vars_:
            if single:
                text = re.sub(rf"\b{re.escape(td)}(\s+){re.escape(v)}\b", rf"{ret}\g<1>{v}", text)
            for f, n in rename.items():
                text = re.sub(rf"(?<![\w.>]){re.escape(v)}\.{f}\b", v if n is None else f"{v}.{n}", text)
        if uses.direct and rename:
            pos = 0
            while (c := re.search(rf"\b{re.escape(w)}\s*\(", text[pos:])) is not None:
                start = pos + c.start()
                end = call_end(text, pos + c.end() - 1)
                fm = re.match(r"\s*\.(\w+)\b", text[end:])
                if fm and fm[1] in rename:
                    n = rename[fm[1]]
                    text = text[:end] + ("" if n is None else f".{n}") + text[end + fm.end():]
                pos = end if end > start else start + 1
        return text
    return ret, body, typedef, edit



def rewrite_part(text: str, file: str, cs: dict[str, Callee], wanted: set[str] | None = None,
                 limits: list[str] | None = None, others: str = "") -> str:
    """The part TEXT with the wrappers of the callees in WANTED (default: every one) as register-free direct
    calls; a wrapper that cannot be one stays as it is (its reason goes to LIMITS)."""
    edits: list = []

    def one(m: re.Match) -> str:
        if wanted is not None and m["callee"] not in wanted:
            return m[0]
        mine: list = []
        try:
            out = register_free(m, cs, text, mine, others)
            edits.extend(mine)
            return out
        except Limit as e:
            if limits is not None:
                limits.append(f"{m['wrapper']}: {e}")
            return m[0]
    out = WRAPPER.sub(one, text)
    for edit in edits:
        out = edit(out)
    return out


def plans(game: Path = GAME, only: set[str] | None = None, cs: dict[str, Callee] | None = None) -> list[Plan]:
    cs = callees(game) if cs is None else cs
    clobbers()
    contract_inputs()
    files = [(file, parts, only) for file, (_, parts) in parts_by_file(game).items()]
    out = []
    for ps in in_processes(file_plans, sorted(files, key=lambda x: -sum(len(p.text) for p in x[1])), cs):
        out += ps
    order = {file: i for i, (file, *_) in enumerate(files)}
    out.sort(key=lambda p: order[p.file])
    return out


_CS: dict[str, "Callee"] = {}


def in_processes(fn, items: list, cs: dict) -> list:
    """fn(item) for each item in forked processes that share CS (UNWRAP_JOBS, default 6; 1 for a few items)."""
    import multiprocessing as mp
    global _CS
    _CS = cs
    jobs = min(int(os.environ.get("UNWRAP_JOBS", "6")), len(items))
    if jobs <= 1:
        return [fn(x) for x in items]
    with mp.get_context("fork").Pool(jobs) as pool:
        return pool.map(fn, items, chunksize=1)


def file_plans(item: tuple) -> list[Plan]:
    file, parts, only = item
    cs, out, others = _CS, [], FileText("\n".join(p.text for p in parts))
    keep = refused()
    others.file = file
    for p in parts:
        if only is not None and p.owner not in only:
            continue
        if "GUEST_CALL" not in p.text:
            continue
        limits: list[str] = []
        mine = {n: c for n, c in cs.items() if n not in keep[p.owner]} if p.owner in keep else cs
        text, ok = convert_part(p.text, mine, others, limits)
        if not ok:
            continue
        exports = [(c.file, c.new_name or c.typed) for n in ok if (c := cs.get(n)) is not None and c.static
                   and not re.search(rf"^(?:static )?[\w *]+ \*?{re.escape(c.typed)}\([^;{{]*\)\s*\{{", p.text, re.M)]
        allcalls = list(dict.fromkeys(re.findall(r"\bGUEST_CALL\((\w+)\)", text)))
        left = allcalls + (["(code address)"] if "GUEST_CALL_ADDR" in text else [])
        out.append(Plan(p.owner, file, ok, left, exports, limits, text.rstrip()))
    return out


def refused(path: Path | None = None) -> dict[str, list[str]]:
    """Part -> the callees it keeps in the register form: a direct call of them differs in the finished program
    (narrow(), tools/retest.py)."""
    path = path or OUT / "refused.json"
    return json.loads(path.read_text()) if path.exists() else {}


def narrowed(callees_: list[str], passes) -> list[str] | None:
    """The callees to refuse: the others can all be direct calls together. PASSES(refused) tests a part with these left in
    the register form. None when the part fails with every one of them in the register form too."""
    if not passes(callees_):
        return None
    kept: list[str] = []                       # direct calls that pass together
    for c in callees_:
        if passes([x for x in callees_ if x not in [*kept, c]]):
            kept.append(c)
    return [x for x in callees_ if x not in kept]


def narrow(name: str, test, cs: dict[str, Callee], game: Path = GAME, store: Path = OUT) -> list[str] | None:
    """After an unwrap of NAME that differs in the finished program: find the callees whose direct call breaks it and store
    them in STORE/refused.json, so the next apply() leaves those calls alone. TEST(text) -> bool tests a text of the part;
    CS is callees().
    Returns the callees refused; None when the unwrap is not the cause, or its text is not the one in the tree."""
    f = store / "applied" / f"{name}.json"
    if not f.exists():
        return None
    rec = json.loads(f.read_text())
    file, part = next(((file, p) for file, (_, ps) in parts_by_file(game).items() for p in ps if p.owner == name), (None, None))
    if part is None or part.text.strip() != rec["after"].strip():
        return None
    others = FileText("\n".join(p.text for p in parts_by_file(game)[file][1]))
    others.file = file

    def passes(keep: list[str]) -> bool:
        return test(convert_part(rec["before"], {n: cs[n] for n in rec["callees"] if n in cs and n not in keep}, others, [])[0])
    old = refused(store / "refused.json")
    out = narrowed(rec["callees"], lambda keep: passes(sorted({*keep, *old.get(name, [])})))
    if out is None or not (keep := sorted({*old.get(name, []), *out})):
        return None
    old[name] = keep
    (store / "refused.json").write_text(json.dumps(old, indent=1, sort_keys=True) + "\n")
    return keep


def apply(names: list[str], game: Path = GAME, store: Path | None = OUT, ready: list[Plan] | None = None) -> dict[str, dict]:
    """Rewrite the parts NAMES in the files of GAME; keep each old part and a result.json in STORE/NAME.
    READY: plans() of the same files, made before. Returns name -> result record (a name with nothing to unwrap is left out)."""
    import layout
    cs = callees(game)
    todo = {p.part: p for p in (plans(game, set(names), cs) if ready is None else ready) if p.part in set(names)}
    files = layout.read_game(game_dir=str(game))
    by_file = parts_by_file(game)
    done: dict[str, dict] = {}
    texts: dict[str, list[str]] = {}
    for file, (_, parts) in by_file.items():
        if not any(p.owner in todo for p in parts):
            continue
        new = texts[file] = [todo[p.owner].text if p.owner in todo else p.text for p in parts]
        for p, text in zip(parts, new):
            pl = todo.get(p.owner)
            if pl is None or text == p.text:
                continue
            exports = pl.exports
            rec = {"name": p.owner, "passed": True, "winner": True, "installed": True, "unwrap": True,
                   "callees": pl.unwrap, "left": pl.left, "limits": pl.limits, "register_free": True, "exports": exports, "attempts": [], "tokens": 0}
            done[p.owner] = rec
            if game == GAME:            # what narrow() starts from
                (OUT / "applied").mkdir(parents=True, exist_ok=True)
                (OUT / "applied" / f"{p.owner}.json").write_text(json.dumps({"before": p.text, "after": text, "callees": pl.unwrap}) + "\n")
            if store is not None:
                (store / p.owner).mkdir(parents=True, exist_ok=True)
                (store / p.owner / "old_part.c").write_text(p.text + "\n")
                (store / p.owner / "result.json").write_text(json.dumps(rec, indent=1) + "\n")
    export({n for r in done.values() for n in r["callees"] if n in cs}, cs, by_file, files, texts,
           [x for r in done.values() for x in r["exports"]], game)
    return done


def export(used: set[str], cs: dict[str, Callee], by_file: dict, files: dict[str, str], texts: dict[str, list[str]],
           exports: list, game: Path) -> None:
    """Write the changed parts TEXTS (file -> its part texts) and let other parts call the typed functions of the callees
    USED: they lose `static`, a name that is not unique gets its new one, a result type moves to typed_calls.h."""
    home = {m[1]: (file, i) for file, (_, parts) in by_file.items() for i, p in enumerate(parts)
            for m in re.finditer(r"^Next (\w+)\(void\)", p.text, re.M)}
    types: list[str] = []
    for n in sorted(used):                         # the callees' typed functions lose `static`, their result types move
        c = cs[n]
        file, i = home.get(n, (c.file, None))      # None: a hand-written file without part headers
        parts = texts.setdefault(file, [p.text for p in by_file[file][1]]) if i is not None else []
        text = parts[i] if i is not None else files[file]
        if c.new_name and not re.search(rf"\b{re.escape(c.new_name)}\(", text):
            text = re.sub(rf"(?<![\w.>]){re.escape(c.typed)}\b", c.new_name, text)
        text = re.sub(rf"^static (?:inline )?((?:const |struct )?\w+ \*?{re.escape(c.new_name or c.typed)}\()", r"\1", text, count=1, flags=re.M)
        for old, shared, body in c.types:
            here = body if body in text else result_type(old, text)     # move_type() wrote its array sizes as numbers
            if here is None:
                if re.search(rf"\}} {re.escape(shared)};|^{re.escape(shared)} \{{", "".join(types), re.M):
                    continue                       # another entry of the same part moved it
                raise SystemExit(f"{n}: the definition of {old} is not in its part")
            note = re.search(r"/\*(?:[^*]|\*(?!/))*\*/\n\Z", text[:text.index(here)])      # its comment goes with it
            if note and "──" not in note[0]:
                here, body = note[0] + here, note[0] + body
            assert here in text, f"{n}: the definition of {old} stays behind"
            text = text.replace(here, "", 1)
            if shared != old:
                text = re.sub(rf"(?<![\w.>]){re.escape(old)}\b", shared, text)
                body = re.sub(rf"(?<![\w.>]){re.escape(old)}\b", shared, body)
            have = result_type(shared, TYPED_CALLS.read_text()) if TYPED_CALLS.exists() else None
            if have is not None:                   # the header has it: the part came back from its old text (a take-out)
                if " ".join(have.split()) != " ".join(body.split()):
                    raise SystemExit(f"{n}: typed_calls.h has another {shared}")
                continue
            types.append(f"/* {n} */\n{body}")
        if i is None:
            files[file] = text
        else:
            parts[i] = text
    if types:
        head = TYPED_CALLS.read_text() if TYPED_CALLS.exists() else TYPED_CALLS_HEAD + "\n#endif\n"
        assert head.rstrip().endswith("#endif")
        TYPED_CALLS.write_text(head.rstrip()[:-len("#endif")] + "\n".join(types) + "\n#endif\n")
    for file, new in texts.items():
        head, parts = by_file[file]
        if any(a != b.text for a, b in zip(new, parts)):
            files[file] = head + "\n\n".join(x.strip("\n") for x in new) + "\n"
    for file, typed in exports:                    # callees with a plain adapter (their name and type stay)
        files[file] = re.sub(rf"^static ((?:const |struct )?\w+ \*?{re.escape(typed)}\()", r"\1", files[file], count=1, flags=re.M)
    for file, text in files.items():
        if cformat.read(game / file) != text:
            cformat.write(game / file, text)


def leaving_calls(names: set[str], direct: dict[str, dict[str, str]], game: Path = GAME) -> dict[str, list[str]]:
    """Of the parts NAMES, those that may now leave a register changed that their original gives back (the gate's
    tools/abi/preserves.py), or read one nothing has set, with the direct calls it comes from: DIRECT[part] is callee ->
    typed function. The callee's adapter puts r4-r11 back as the original's push and pop do; its typed function, called
    directly, does not."""
    sys.path[:0] = [str(ROOT / "tools/abi"), str(ROOT / "tools/convert")]
    import farm
    import leftovers
    import preserves
    an = preserves.Analyzer(preserves.Source(sorted(map(str, game.rglob("*.c")))),
                            preserves.Originals(farm.leftover_contracts(), leftovers.DEFAULT_GRAPH))
    out: dict[str, set[str]] = {}
    owner = {e: p.owner for _, ps in parts_by_file(game).values() for p in ps if p.owner in names
             for e in [p.owner, *re.findall(r"^Next (\w+)\(void\)", p.text, re.M)]}        # a part's other entry points
    violations, stale = preserves.scan_both(an, set(owner))
    for v in violations:
        n = owner[v.function]
        out.setdefault(n, set()).update(c for c, typed in direct.get(n, {}).items() if v.reg in (an.changed(typed) or {}))
    for s in stale:             # a register the callee's adapter was handed, read inside its typed function (sub_812D668)
        n = owner[s.function]
        out.setdefault(n, set()).update(c for c, typed in direct.get(n, {}).items() if an.changed(typed))
    return {n: sorted(calls) for n, calls in out.items() if calls}


def apply_checked(names: list[str], game: Path = GAME, store: Path | None = OUT, leaving=leaving_calls) -> dict[str, dict]:
    """apply(), then the direct calls that make a part leave a saved register changed go back to the register form and
    into refused.json (up to 3 rounds). The gate found them only at the end of a batch and took the whole part out: 69 good
    functions of batches 1 to 420, and 90 of 255 in one trial (2026-12-23)."""
    done = apply(names, game, store)
    todo = set(done)
    for _ in range(3):
        cs = callees(game)
        direct = {n: {c: cs[c].new_name or cs[c].typed for c in done[n]["callees"] if c in cs} for n in todo if n in done}
        bad = leaving(set(direct), direct, game) if direct else {}
        if not bad:
            break
        old = refused(OUT / "refused.json")
        for n, calls in bad.items():
            old[n] = sorted({*old.get(n, []), *calls})
        (OUT / "refused.json").write_text(json.dumps(old, indent=1, sort_keys=True) + "\n")
        put_back({n: json.loads((OUT / "applied" / f"{n}.json").read_text())["before"] for n in bad}, game)
        again = apply(sorted(bad), game, store)
        for n in bad:
            print(f"kept in the register form in {n}, the typed function changes a register the adapter puts back: {' '.join(bad[n])}")
            done.pop(n)
            if n in again:
                done[n] = again[n]
            elif store is not None:
                rec = json.loads((store / n / "result.json").read_text())
                rec.update(installed=False, passed=False, taken_out="every direct call leaves a saved register changed")
                (store / n / "result.json").write_text(json.dumps(rec, indent=1) + "\n")
        todo = set(bad)
    return done


def put_back(texts: dict[str, str], game: Path = GAME) -> None:
    """Write TEXTS (part -> text) in place of those parts."""
    for file, (head, parts) in parts_by_file(game).items():
        if any(p.owner in texts for p in parts):
            cformat.write(game / file, head + "\n\n".join(texts.get(p.owner, p.text).strip("\n") for p in parts) + "\n")


def restore(names: list[str], game: Path = GAME, store: Path = OUT) -> list[str]:
    """Put the old part of each of NAMES back (the exported callees stay exported: harmless)."""
    import layout
    gone = []
    for file, (head, parts) in parts_by_file(game).items():
        texts = []
        for p in parts:
            old = store / p.owner / "old_part.c"
            if p.owner in names and old.exists():
                texts.append(cformat.reading(old.read_text()))
                gone.append(p.owner)
            else:
                texts.append(p.text)
        if any(t != p.text for t, p in zip(texts, parts)):
            cformat.write(game / file, head + "\n\n".join(texts) + "\n")
    for n in gone:
        f = store / n / "result.json"
        r = json.loads(f.read_text())
        r.update(installed=False, passed=False, taken_out="the route suite failed with it installed")
        f.write_text(json.dumps(r, indent=1) + "\n")
    return gone


def reexport(game: Path = GAME, store: Path = OUT, wanted=lambda r: r.get("installed")) -> list[str]:
    """Drop `static` again from every typed function an installed unwrap calls from another part (its result's
    "exports"). apply() does this once; a later reinstall of the callee's part (a bisect puts a retype or rewrite back
    from its own result) brings the `static` back, and the unwrapped callers no longer link (batch 167). Returns the
    functions changed. WANTED: the results whose exports count (default: the installed ones)."""
    want: dict[str, set[str]] = {}
    for f in store.glob("*/result.json"):
        r = json.loads(f.read_text())
        if wanted(r):
            for file, typed in r.get("exports") or []:
                want.setdefault(file, set()).add(typed)
    changed = []
    for file, fns in want.items():
        path = game / file
        if not path.exists():
            continue
        text = old = cformat.read(path)
        for fn in sorted(fns):
            new = re.sub(rf"^static ((?:const |struct )?\w+ \*?{re.escape(fn)}\()", r"\1", text, count=1, flags=re.M)
            if new != text:
                changed.append(fn)
                text = new
        if text != old:
            cformat.write(path, text)
    return changed


def exports_of(part: str, game: Path = GAME) -> dict[str, str]:
    """Typed functions of PART that any other part (same file or not) names in a call or prototype: function ->
    prototype. A rewrite of PART has to keep their name, signature and non-static linkage."""
    out: dict[str, str] = {}
    by = parts_by_file(game)
    mine = next(((f, p) for f, (_, ps) in by.items() for p in ps if p.owner == part), None)
    if mine is None:
        return out
    file, p = mine
    others = "\n".join(q.text for f, (_, ps) in by.items() for q in ps if q.owner != part)
    for m in re.finditer(r"^(?:static )?((?:const |struct )?\w+ \*?(\w+))\(([^)]*)\)\s*\{", p.text, re.M):
        if m[1].startswith("Next "):
            continue
        if re.search(rf"\b{re.escape(m[2])}\(", others):
            out[m[2]] = f"{m[1]}({m[3]})"
    return out


def sig_types(prototype: str) -> tuple[str, list[str]]:
    """`u32 f(u32 a, u8 *b)` -> (`u32 f`, [`u32`, `u8 *`]): the signature without the parameter names."""
    m = re.fullmatch(r"\s*(.+?)\((.*)\)\s*", prototype, re.S)
    head, params = (m[1], m[2]) if m else (prototype, "")
    types = [re.sub(r"\s*\w+$", "", " ".join(x.split())).replace(" *", " *").strip() for x in params.split(",") if x.strip() not in ("", "void")]
    return " ".join(head.split()), types


def keeps_exports(code: str, exports: dict[str, str]) -> list[str]:
    """The problems of CODE (the new text of a part) as the home of EXPORTS (exports_of(): other parts call these
    functions directly): each must still be defined, not static, with the same return and parameter types."""
    out = []
    for fn, proto in exports.items():
        m = re.search(rf"^(static\s+)?([\w ]+?[ *]\s*{re.escape(fn)})\(([^)]*)\)\s*\{{", code, re.M)
        if not m:
            out.append(f"{fn} is called directly from other files and must stay defined: `{proto}`")
        elif m[1]:
            out.append(f"{fn} must not be static: other files call it directly: `{proto}`")
        elif sig_types(f"{m[2]}({m[3]})") != sig_types(proto):
            out.append(f"{fn} must keep its signature (other files call it directly): `{proto}`")
    return out


def executed() -> set[str]:
    import coverage
    import funcindex
    pcs = set().union(*coverage.load_maps(str(ROOT / "build" / "intervene" / "exec-maps-spare")).values())
    find = funcindex.unit_finder(funcindex.unit_ranges(funcindex.LIFTED_DIR))
    return {find(pc) for pc in pcs} - {None}


def ranked(game: Path = GAME, everything: bool = False) -> list[Plan]:
    """Plans, best first: the parts that end with no GUEST_CALL (and are rewritten() already) first, then the
    most wrappers (so a part whose only blocker is its register wrappers comes first); only parts a route runs
    unless EVERYTHING."""
    import north_star
    run = None if everything else executed()
    found = [p for p in plans(game) if run is None or p.part in run]
    return sorted(found, key=lambda p: (bool(p.left) or bool(p.limits) or not north_star.rewritten(p.part),
                                        -len(p.unwrap), p.part))


def blocked(game: Path = GAME) -> list[tuple[str, str, str, str, str]]:
    """Every wrapper with a typed callee that stays in the register form, in a part that holds typed code:
    (wrapper, caller part, callee entry, kind, why). `callee has no typed function` is out of scope and not listed;
    parts with no typed code are register-form parts the conversion has not reached yet, and only parts a route
    runs are listed (the goal is the executed code)."""
    import lint
    run = executed()
    cs = callees(game)
    typed: dict[str, set[str]] = {}
    for f in lint.lint([str(game)], reading=True):
        if f.kind == "typed":
            typed.setdefault(f.file, set()).add(f.name)
    out = []
    for file, (_, parts) in parts_by_file(game).items():
        for p in parts:
            if p.owner not in run or not any(re.search(rf"^(?:static )?[\w *]+ \*?{re.escape(n)}\(", p.text, re.M) for n in typed.get(file, ())):
                continue
            for m in WRAPPER.finditer(p.text):
                try:
                    register_free(m, cs, p.text)
                except Limit as e:
                    kind = limit_kind(str(e))
                    if kind not in ("callee has no typed function", "entry has no lifted contract"):
                        out.append((m["wrapper"], p.owner, m["callee"], kind, str(e)))
    return out


HINTS = ROOT / "build-claude-convert" / "_idiomatic" / "hints.tsv"
FIRST = OUT / "rewrite-first.names"


def part_defining(typed_fn: str, game: Path) -> str | None:
    """The part that defines the typed function TYPED_FN (a register-free function of its own, not a wrapper)."""
    for _, (_, parts) in parts_by_file(game).items():
        for p in parts:
            if re.search(rf"^(?:static )?[\w *]+ \*?{re.escape(typed_fn)}\([^;{{]*\)\s*\{{", p.text, re.M):
                return p.owner
    return None


def rewrite_hints(rows: list[tuple[str, str, str, str, str]], game: Path = GAME) -> tuple[dict[str, list[str]], dict[str, list[str]], list[str]]:
    """(part -> hint lines for its idiomatic prompt, honest limits: caller part -> reasons) for the blocked wrappers ROWS.
    The fix per kind : result fields -> bind the typed return value; registers/flags that
    reach the entry's caller -> the typed function returns the value and the adapter writes the register; a callee
    that uses guest registers -> its part becomes register-free; a register the wrapper does not set -> pass it."""
    cs = callees(game)
    texts = {p.owner: p.text for _, (_, ps) in parts_by_file(game).items() for p in ps}
    hints: dict[str, list[str]] = {}
    limits: dict[str, list[str]] = {}
    first: list[str] = []
    for wrapper, part, callee, kind, why in rows:
        text = texts[part]
        c = cs.get(callee)
        m = next((x for x in WRAPPER.finditer(text) if x["wrapper"] == wrapper), None)
        env = sorted({int(x[1]) for x in SET.finditer(m["body"])}) if m else []
        sig = f"`{c.prototype}`" if c else "its typed function"
        if kind == "caller reads result fields":
            fields = sorted({int(x) for x in re.findall(r"\.r(\d+)\b", text)})
            gone = [f for f in fields if f != 0 and f not in env]
            if c is None or gone:
                limits.setdefault(part, []).append(f"{wrapper}: reads .r{gone[0] if gone else '?'}, a register {callee}'s typed function neither returns nor the wrapper sets")
                continue
            hints.setdefault(part, []).append(
                f"{wrapper} (entry {callee}) is a generated wrapper whose result struct the typed code reads ({', '.join('.r%d' % f for f in fields)}). "
                f"Its typed function is {sig}: it returns the value the adapter leaves in R0, and every other register keeps the value "
                f"the wrapper set (R{', R'.join(map(str, env)) or '-'} = the wrapper's own arguments). Do not read any `.rN`: call the typed function "
                f"directly, declare its prototype at file scope (`{c.prototype};`) and bind its return value where `.r0` was read; "
                f"where another field was read use the argument you passed. Then delete the wrapper and its typedef when no call is left. "
                f"(r10 is A_eToolkit.)")
        elif kind in ("register it leaves reaches the entry's caller", "flags it leaves reach the entry's caller"):
            entry = why.split(" is an output of ")[1].split(":")[0] if " is an output of " in why else why.split("caller of ")[-1]
            reg = why.split(" is an output of ")[0] if " is an output of " in why else "the flags"
            hints.setdefault(part, []).append(
                f"The entry {entry} has {reg} in its register contract as an output, and today {reg} reaches the caller through the generated wrapper "
                f"{wrapper} (callee {callee}, {sig}), which leaves it. Make the typed function that holds this call return that value (a result or "
                f"an out-parameter `u32 *`) and let the adapter write it: `{reg if reg.startswith('R') else 'R0'} = <value>;` in the adapter. "
                f"Adapters may write guest registers; the typed function may not name one. The wrapper then no longer has to leave it.")
        elif kind == "typed function uses guest registers":
            owner = part_defining(c.typed, game) if c else None
            if owner:
                first.append(owner)
                hints.setdefault(owner, []).append(
                    f"Other parts call this part's typed function `{c.typed}` through generated wrappers, and cannot call it directly because its body "
                    f"uses guest registers, flags or GUEST_CALL. Rewrite it register-free: every register it reads at entry is already a parameter "
                    f"(keep the signature `{c.prototype}`); remove the guest-state reads/writes in its body (a flag or register it leaves for the caller "
                    f"becomes the return value, written by the adapter). Where the old function has a `register form: why` note and no C form exists, "
                    f"say so in the note and leave that function.")
            else:
                limits.setdefault(part, []).append(f"{wrapper}: {why}")
        elif kind == "typed function reads a register the wrapper does not set":
            hints.setdefault(part, []).append(
                f"{wrapper} (callee {callee}, {sig}): its typed function reads a register that the wrapper does not set ({why.split(' reads ')[1].split(',')[0]}), "
                f"the value is left in it by earlier code. Find where it comes from in this part and pass it explicitly: call the typed function "
                f"directly with that value as an argument (declare `{c.prototype if c else ''};`) and delete the wrapper when no call is left. If the value "
                f"comes from outside the part, leave the call as it is.")
        else:
            limits.setdefault(part, []).append(f"{wrapper}: {why}")
    return hints, limits, list(dict.fromkeys(first))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    for n in ("list", "apply", "stats"):
        p = sub.add_parser(n)
        p.add_argument("--game", default=str(GAME))
        p.add_argument("--real-outputs", action="store_true",
                       help="also drop register writes no caller reads (tools/contract_outputs.py); farm.py's test still "
                            "compares those registers, so this is off in the batch")
        if n == "stats":
            p.add_argument("--list", metavar="FILE", help="write every blocked wrapper with a typed callee (wrapper, caller part, callee, kind, why) to FILE as tsv")
        if n == "list":
            p.add_argument("--all", action="store_true", help="also parts no route runs")
            p.add_argument("--limit", type=int, default=20)
        if n == "apply":
            p.add_argument("names", nargs="+")
            p.add_argument("--no-store", action="store_true")
    a = ap.parse_args()
    game = Path(a.game)
    global REAL_OUTPUTS
    REAL_OUTPUTS = a.real_outputs
    if a.cmd == "list":
        for p in ranked(game, a.all)[:a.limit]:
            print(f"{p.part}\t{len(p.unwrap)} wrappers\tleft: {', '.join(p.left) or '-'}")
    elif a.cmd == "apply":
        done = apply(a.names, game, None if a.no_store else OUT)
        print(json.dumps({n: len(r["callees"]) for n, r in done.items()}))
    else:
        if a.list:
            rows = blocked(game)
            Path(a.list).parent.mkdir(parents=True, exist_ok=True)
            Path(a.list).write_text("wrapper\tcaller_part\tcallee\tkind\twhy\n" + "".join("\t".join(r) + "\n" for r in rows))
            kinds: dict[str, int] = {}
            for r in rows:
                kinds[r[3]] = kinds.get(r[3], 0) + 1
            hints, limits, first = rewrite_hints(rows, game)
            # a part whose unwrap the batch took out (a suite or check failed with its wrappers removed) keeps them:
            # list it with the reason, so every wrapper with a typed callee is either removed or listed
            for p in plans(game):
                f = ROOT / "build-claude-convert" / "_unwrap" / p.part / "result.json"
                r = json.loads(f.read_text()) if f.exists() else {}
                if r.get("taken_out"):
                    limits.setdefault(p.part, []).append(f"unwrap taken out: {' '.join(str(r['taken_out']).split())[:160]}")
                # out of the rule's scope (the callee has no typed function yet), listed so the file accounts for
                # every wrapper the stats line counts as staying
                for x in p.limits:
                    if "has no typed function" in x and x not in limits.get(p.part, []):
                        limits.setdefault(p.part, []).append(x)
            HINTS.parent.mkdir(parents=True, exist_ok=True)
            HINTS.write_text("".join(f"{n}\t{' '.join(h)}\n" for n, h in sorted(hints.items())))
            callers = [n for n in sorted(hints) if n not in first and n not in limits]
            FIRST.parent.mkdir(parents=True, exist_ok=True)
            FIRST.write_text("".join(f"{n}\n" for n in first + callers))
            # every blocked wrapper with a typed callee is listed with its reason (goal of 2026-12-11, rule 3b), also
            # those a rewrite of its part can lift: those say so, and their part's idiomatic prompt gets the hint
            honest = (sum(map(len, limits.values())), len(limits))
            for wrapper, part, callee, kind, why in rows:
                line = f"{wrapper}: {why}"
                if not any(x.startswith(wrapper + ":") for x in limits.get(part, [])):
                    limits.setdefault(part, []).append(f"{line} (a rewrite can lift it: {kind}; hint in _idiomatic/hints.tsv)")
            Path(a.list).with_suffix(".limits.tsv").write_text("".join(f"{n}\t{x}\n" for n, xs in sorted(limits.items()) for x in xs))
            print(f"{len(hints)} parts with hints, {honest[0]} honest limits in {honest[1]} parts; "
                  f"{sum(map(len, limits.values()))} rows in {Path(a.list).with_suffix('.limits.tsv')}")
            print(f"{len(rows)} blocked wrappers with a typed callee -> {a.list}: " + "; ".join(f"{n} {k}" for k, n in sorted(kinds.items(), key=lambda kv: -kv[1])))
            return
        import north_star
        ps = plans(game)
        full = [p for p in ps if not p.left and not p.limits and north_star.rewritten(p.part)]
        run = executed()
        print(f"{len(ps)} parts with wrappers that can go ({sum(len(p.unwrap) for p in ps)} wrappers); "
              f"{len(full)} of them end at level 1; {sum(1 for p in ps if p.part in run)} run in a route "
              f"({sum(1 for p in full if p.part in run)} of the level 1 ones)")
        why: dict[str, int] = {}
        for p in ps:
            for x in p.limits:
                k = limit_kind(x.split(": ", 1)[1])
                why[k] = why.get(k, 0) + 1
        print(f"wrappers that stay in the register form: {sum(why.values())}: " +
              "; ".join(f"{n} {k}" for k, n in sorted(why.items(), key=lambda kv: -kv[1])))


if __name__ == "__main__":
    main()
