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
  - the callee's adapter holds only `[R0 =] typed(R0, R1 ...);` and SET_FLAGS_NZ/CMP statements;
  - the typed function is the only function of its name in the game files, and its prototype uses only
    void, u8 u16 u32 s8 s16 s32 bool and pointers to them (a prototype is put into the caller's part and the
    function's `static` is dropped; the callee's own rewrites must keep it: exports_of());
  The prototype line (`u32 f(u32 a);` at file scope, in the caller's part) is what tools/layout.py reads as "this
    part declares f": it does not count as using a name a neighbour part defines.

Register-free form (2026-12-10): the wrapper keeps no guest register. It calls the typed function with C values
(its own parameters, named as the callee's) and returns C values: `static inline u32 call_X(u32 index) { return
typed(index); }`. The register results of a generated wrapper are what the adapter left in R0..R12 and the flags:
the typed function's value (R0 or the register the adapter writes), and every other register untouched, that is
the value the wrapper set before the call. A struct result nobody reads (every call is a statement) becomes void
and its typedef goes. What stays as it is (the honest limit, counted by `stats`, reason in Plan.limits):
  - a caller reads fields of the result struct (`.r2`: the part still names guest registers; needs a rewrite);
  - the typed function reads a register the wrapper does not set (a value the caller left in a guest register);
  - the wrapper returns R0 that neither the typed function nor a set gives it;
  - a body that is not the generated shape.
Parts already unwrapped in the older register form (`R0 = r0; R0 = typed(R0); return R0;`) are rewritten again.
Results and the old parts are kept in build-claude-convert/_unwrap/NAME (result.json, old_part.c) for the batch
(tools/claude_batch.py --unwrap N) to install and take out again.
"""
from __future__ import annotations

import argparse
import dataclasses
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "abi"))
sys.path.insert(0, str(ROOT / "tools" / "verify"))
OUT = ROOT / "build-claude-convert" / "_unwrap"
GAME = ROOT / "cport" / "src" / "game"

WRAPPER = re.compile(
    r"(?P<td>typedef struct \{[^}\n]*\} (?P<tdname>\w+);\n)?"
    r"(?P<proto>[^\n(]+\([^\n)]*\);\n)?"
    r"/\* (?:register form: )?generated wrapper: (?P<callee>\w+) (?:has no typed C interface yet|"
    r"runs its typed function (?P<typed>\w+) directly[^\n]*?) \*/\n"
    r"static inline (?P<ret>[\w ]+?) (?P<wrapper>call_\w+)\((?P<params>[^)]*)\) \{\n"
    r"(?P<body>(?:    [^\n]*\n)*?)\}\n")
SET = re.compile(r"R(\d+) = (r\d+);")
ADAPTER_STATEMENT = re.compile(r"(?:R\d+ = )?(?P<typed>\w+)\((?:R\d+(?:, R\d+)*)?\);|SET_FLAGS_(?:NZ|CMP)\(R\d+(?:, R\d+)?\);")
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


def callees(game: Path) -> dict[str, Callee]:
    """Register entry -> Callee, for every callee that can be called directly (see the module docstring)."""
    import lint
    fns = lint.lint([str(game)])
    count: dict[str, int] = {}
    for f in fns:
        if f.kind != "file":
            count[f.name] = count.get(f.name, 0) + 1
    typed = {f.name: f for f in fns if f.kind == "typed" and count[f.name] == 1}
    by_name = {f.name: f for f in fns if f.kind != "file" and count[f.name] == 1}
    texts: dict[str, str] = {}
    out: dict[str, Callee] = {}
    for f in fns:
        if f.kind != "adapter" or f.static or f.exception:
            continue
        m = re.fullmatch(r"\{(.*?)\s*RETURN_TO_CALLER\(\);\s*\}", f.text.strip(), re.S)
        stmts = [" ".join(s.split()) for s in re.findall(r"[^;]+;", m[1])] if m else []
        if not stmts:
            continue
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
        text = texts.setdefault(t.file, (game / t.file).read_text(errors="replace"))
        m = re.search(rf"^(static )?({PRIMITIVE} \*?{re.escape(t.name)})\(([^)]*)\)\s*\{{", text, re.M) or \
            re.search(rf"^(static )?({PRIMITIVE}) {re.escape(t.name)}\(([^)]*)\)\s*\{{", text, re.M)
        if not m:
            continue
        params = [p.strip() for p in m[3].replace("\n", " ").split(",")] if m[3].strip() != "void" else []
        if not all(PARAM.fullmatch(p) for p in params):
            continue
        sig = f"{m[2]}({', '.join(params) or 'void'})"
        out[f.name] = Callee(f.name, t.name, stmts, t.file, bool(m[1]), sig, uses_guest(t, by_name))
    return out


def uses_guest(t, by_name: dict) -> bool:
    """Whether the typed function T, or a function it calls (transitively, any function of the tree with a unique
    name), reads or writes guest registers or flags. Its own body alone is not enough: render_text_entry is
    register-free but calls call_text_renderer_raw, which runs the text renderer through GUEST_CALL_ADDR with
    the caller's r2..r7; a direct call to it dropped those registers (batch 197, saveMenuTextGfx_8132F4C, 26
    routes failed)."""
    if GUEST_STATE.search(t.text) or any(t.hits.get(c) for c in ("regs", "sp", "lr", "flags", "cpu")):
        return True
    seen, todo = {t.name}, []
    def visit(f) -> None:
        code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", f.text, flags=re.S)
        for c in set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", code)):
            g = by_name.get(c)
            if g is not None and g.name not in seen and g.kind not in ("adapter", "next"):
                todo.append(g)
    visit(t)
    while todo:
        f = todo.pop()
        if f.name in seen:
            continue
        seen.add(f.name)
        if leaks_guest(f.text):
            return True
        visit(f)
    return False


_INPUTS: dict[str, set[str]] = {}


def contract_inputs() -> dict[str, set[str]]:
    """Function -> the registers its lifted contract reads (`inputs:` of the cport/src/lifted headers)."""
    if not _INPUTS:
        for f in sorted((ROOT / "cport" / "src" / "lifted").glob("*.c")):
            for m in re.finditer(r"\n/\* (\w+): [0-9A-F]{8}-[0-9A-F]{8} [^\n]*\n/\*   inputs:([^\n]*)\n",
                                 f.read_text(errors="replace")):
                _INPUTS[m[1]] = set(m[2].split())
    return _INPUTS


REG = r"(?:R(?:[0-9]|1[0-2])|SP|LR)"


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
    return _CLOBBERS


def unobserved(regs: set[int], flags: bool, text: str) -> str:
    """The reason a register-free wrapper that no longer writes REGS (and the flags, if FLAGS) would change what
    the part's entry points leave in guest state, or '' when it cannot: each `Next` entry of the part either
    has the register free in its contract or sets it itself."""
    free = clobbers()
    for name, body in ENTRY.findall(text):
        if name not in free:
            return f"{name} has no lifted contract to check the registers against"
        for r in sorted(regs):
            if f"r{r}" not in free[name] and not re.search(rf"\bR{r} = ", body):
                return f"R{r} is an output of {name}: the registers the wrapper leaves reach its caller"
        if flags and not {"nz", "c", "v"} <= free[name] and "SET_FLAGS" not in body:
            return f"the flags the wrapper leaves reach the caller of {name}"
    return ""


def register_free(m: re.Match, cs: dict[str, Callee], text: str) -> str:
    """The replacement text of the wrapper match M (a generated one, or one unwrapped into the register form) as a
    register-free direct call; raises Limit with the reason when it cannot be one."""
    body = [x.strip() for x in m["body"].splitlines()]
    env: dict[int, str] = {}            # register -> the wrapper parameter that holds its value
    stmts: list[str] = []
    tail = ""
    callee = cs.get(m["callee"])
    if callee is not None and callee.guest:
        raise Limit(f"{callee.typed} itself uses guest registers")
    for line in body:
        if (sm := SET.fullmatch(line)):
            env[int(sm[1])] = sm[2]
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
    why = unobserved(set(env) | ({int(dest[1])} if dest else set()), any(x.startswith("SET_FLAGS") for x in stmts), text)
    if why:
        raise Limit(why)
    # tail: what the wrapper returns
    ret = m["ret"].strip()
    if tail and tail != "return R0;":
        if not statement_only(m["wrapper"], m["tdname"], text, m.span()):
            raise Limit("a caller reads the result's fields (guest registers by name)")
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
    for n in wnames:
        if n not in want and n != env.get(0):
            rename.setdefault(n, "unused_" + n)
    name = lambda n: rename.get(n, n)
    args = []
    for src, pt in zip(srcs, ptypes):
        sm = re.fullmatch(r"([A-Z]\w*) \*\s*\w*", pt)
        if sm:       # a struct pointer parameter: the guest value becomes the pointer here
            args.append(f"G({sm[1]}, {name(src)})")
        else:
            args.append(f"({pt.rsplit(' ', 1)[0].strip()})(uintptr_t){name(src)}" if "*" in pt else name(src))
    call = f"{typed}({', '.join(args)})"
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
    return (f"{declare}/* generated wrapper: {m['callee']} calls its typed function "
            f"{typed} directly (C values, no guest registers) */\n"
            f"static inline {ret} {m['wrapper']}({plist}) {{\n{line}}}\n")


def rewrite_part(text: str, file: str, cs: dict[str, Callee], wanted: set[str] | None = None,
                 limits: list[str] | None = None) -> str:
    """The part TEXT with the wrappers of the callees in WANTED (default: every one) as register-free direct
    calls; a wrapper that cannot be one stays as it is (its reason goes to LIMITS)."""
    def one(m: re.Match) -> str:
        if wanted is not None and m["callee"] not in wanted:
            return m[0]
        try:
            return register_free(m, cs, text)
        except Limit as e:
            if limits is not None:
                limits.append(f"{m['wrapper']}: {e}")
            return m[0]
    return WRAPPER.sub(one, text)


def plans(game: Path = GAME, only: set[str] | None = None) -> list[Plan]:
    cs = callees(game)
    out = []
    for file, (_, parts) in parts_by_file(game).items():
        for p in parts:
            if only is not None and p.owner not in only:
                continue
            ms = list(WRAPPER.finditer(p.text))
            if not ms:
                continue
            limits: list[str] = []
            ok, exports = [], []
            for m in ms:
                try:
                    register_free(m, cs, p.text)
                except Limit as e:
                    limits.append(f"{m['wrapper']}: {e}")
                    continue
                c = cs.get(m["callee"])
                if c is not None and m["callee"] not in ok and c.static and not m["typed"] \
                        and not re.search(rf"^(?:static )?[\w *]+ \*?{c.typed}\([^;{{]*\)\s*\{{", p.text, re.M):
                    exports.append((c.file, c.typed))
                if m["callee"] not in ok:
                    ok.append(m["callee"])
            if not ok:
                continue
            allcalls = list(dict.fromkeys(re.findall(r"\bGUEST_CALL\((\w+)\)", p.text)))
            left = [c for c in allcalls if c not in ok] + (["(code address)"] if "GUEST_CALL_ADDR" in p.text else [])
            out.append(Plan(p.owner, file, ok, left, exports, limits))
    return out


def apply(names: list[str], game: Path = GAME, store: Path | None = OUT) -> dict[str, dict]:
    """Rewrite the parts NAMES in the files of GAME; keep each old part and a result.json in STORE/NAME.
    Returns name -> result record (a name with nothing to unwrap is left out)."""
    import layout
    cs = callees(game)
    todo = {p.part: p for p in plans(game, set(names))}
    files = layout.read_game(game_dir=str(game))
    done: dict[str, dict] = {}
    for file, (head, parts) in parts_by_file(game).items():
        new = []
        for p in parts:
            pl = todo.get(p.owner)
            if pl is None:
                new.append(p.text)
                continue
            text = rewrite_part(p.text, file, cs, set(pl.unwrap))   # the same wrappers register_free() passed
            if text == p.text:
                new.append(p.text)
                continue
            new.append(text.rstrip())
            rec = {"name": p.owner, "passed": True, "winner": True, "installed": True, "unwrap": True,
                   "callees": pl.unwrap, "left": pl.left, "limits": pl.limits, "register_free": True, "exports": pl.exports, "attempts": [], "tokens": 0}
            done[p.owner] = rec
            if store is not None:
                (store / p.owner).mkdir(parents=True, exist_ok=True)
                (store / p.owner / "old_part.c").write_text(p.text + "\n")
                (store / p.owner / "result.json").write_text(json.dumps(rec, indent=1) + "\n")
        if any(a != b.text for a, b in zip(new, parts)):
            files[file] = head + "\n\n".join(new) + "\n"
    for rec in done.values():                      # the callees' typed functions lose `static`
        for file, typed in rec["exports"]:
            text = files[file]
            text = re.sub(rf"^static ({PRIMITIVE} \*?{re.escape(typed)}\()", r"\1", text, count=1, flags=re.M)
            files[file] = text
    for file, text in files.items():
        if (game / file).read_text(errors="replace") != text:
            (game / file).write_text(text)
    return done


def restore(names: list[str], game: Path = GAME, store: Path = OUT) -> list[str]:
    """Put the old part of each of NAMES back (the exported callees stay exported: harmless)."""
    import layout
    gone = []
    for file, (head, parts) in parts_by_file(game).items():
        texts = []
        for p in parts:
            old = store / p.owner / "old_part.c"
            if p.owner in names and old.exists():
                texts.append(old.read_text().rstrip())
                gone.append(p.owner)
            else:
                texts.append(p.text)
        if any(t != p.text for t, p in zip(texts, parts)):
            (game / file).write_text(head + "\n\n".join(texts) + "\n")
    for n in gone:
        f = store / n / "result.json"
        r = json.loads(f.read_text())
        r.update(installed=False, passed=False, taken_out="the route suite failed with it installed")
        f.write_text(json.dumps(r, indent=1) + "\n")
    return gone


def reexport(game: Path = GAME, store: Path = OUT) -> list[str]:
    """Drop `static` again from every typed function an installed unwrap calls from another part (its result's
    "exports"). apply() does this once; a later reinstall of the callee's part (a bisect puts a retype or rewrite back
    from its own result) brings the `static` back, and the unwrapped callers no longer link (batch 167). Returns the
    functions changed."""
    want: dict[str, set[str]] = {}
    for f in store.glob("*/result.json"):
        r = json.loads(f.read_text())
        if r.get("installed"):
            for file, typed in r.get("exports") or []:
                want.setdefault(file, set()).add(typed)
    changed = []
    for file, fns in want.items():
        path = game / file
        if not path.exists():
            continue
        text = old = path.read_text(errors="replace")
        for fn in sorted(fns):
            new = re.sub(rf"^static ({PRIMITIVE} \*?{re.escape(fn)}\()", r"\1", text, count=1, flags=re.M)
            if new != text:
                changed.append(fn)
                text = new
        if text != old:
            path.write_text(text)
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
    for m in re.finditer(rf"^(?:static )?({PRIMITIVE} \*?(\w+))\(([^)]*)\)\s*\{{", p.text, re.M):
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
        m = re.search(rf"^(static\s+)?([\w ]+?\*?\s*{re.escape(fn)})\(([^)]*)\)\s*\{{", code, re.M)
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
    for f in lint.lint([str(game)]):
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
