#!/usr/bin/env python3
"""Struct signatures: typed functions take and pass `T *` for object addresses, not `u32`.

  tools/struct_sig.py stats [--game DIR] [--list FILE]    parameters that can be retyped, callers updated, what is left
  tools/struct_sig.py show NAME... [--game DIR]           the diff of the parts of the groups NAME is in
  tools/struct_sig.py check NAME... [--game DIR]          farm.test each changed part of those groups (all must pass)
  tools/struct_sig.py apply NAME... [--game DIR]          write those groups in place (no test)
  tools/struct_sig.py list [--limit N] [--all]            the groups the batch would take, in order

No model. After tools/struct_pass.py a typed function takes `u32 p_addr` and starts with `T *p = G(T, p_addr);`:
the signature stays so that no caller changes. This step changes the signature: `T *p`, the conversion goes, and
every use site of the function is updated in the same step, so typed code passes typed pointers to typed code and
only the register adapters convert (docs/PROCESS.md, "Struct signatures"):

  definition   `u32 p_addr` + `T *p = G(T, p_addr);`  ->  `T *p` (a use of p_addr as a number: `(u32)(uintptr_t)p`)
  prototype    `u32 f(u32 a);` in any part           ->  `u32 f(T *a);`
  caller       f(R5) in a Next adapter                ->  f(G(T, R5))        (the one place a guest value becomes a pointer)
               f((u32)(uintptr_t)q), q is a `T *`     ->  f(q)
               f(x), x a `u32`                        ->  f(G(T, x))          (x is a register value or a parameter of a
                                                                                function that is not retypable yet)
  forwarder    a function whose `u32 w` parameter is only ever `G(T, w)` (a generated call_ wrapper over a retyped
               callee, a helper that hands the address on) is retyped the same way, until nothing changes.

Parameters only: a function that returns an object address as `u32` keeps its return type (counted by `stats`).

Which parameters: `u32 w` with a use `G(T, w)` (one struct T), or the body starts with `T *p = G(T, w);` and w is read
nowhere before it. Other uses of w read as numbers. A static function is retyped in its own file, so two files may
define the same name. Left as they are, with the reason (`stats` counts them): w is assigned; two struct types; the
name has two definitions in its file, or two exported ones; the function's address is taken or the
name appears in a macro; a caller passes an address of a different struct than T (ObjectHeader * <-> BattleObject * is
allowed, see below) or a pointer expression this tool cannot type.

ObjectHeader. ObjectHeader is the common prefix of the object structs (cport/include/bn6f_structs.h asserts it per
struct). A function that only touches the header takes `ObjectHeader *`; a caller that holds a `BattleObject *` passes
`(ObjectHeader *)obj`, the cast the header documents. It is a plain C cast of a pointer to its first member's
struct: no macro, no helper, and the compiler's -Wincompatible-pointer-types stays on for every other pair.
Another pair (BattleObject * to GameState *) is not converted: the callee stays as it is.

Order and groups. Retyping f changes f's part, every part that calls f and every part with a prototype of f, and
then the forwarders among them: the parts one retype touches form a group, and a group installed alone builds
(every edit a retype needs is inside it). `list` is the groups in order: small groups first, only parts a route
runs unless --all. A group is tested part by part with farm.test (captured calls, random inputs, registers,
leftovers: the test of every typed conversion; the host build passes pointers and u32 as the same 32-bit guest
address, so the test of one part against the old text of its neighbours is valid) and then as a whole by the
route suite on the spare.
"""
from __future__ import annotations

import argparse
import dataclasses
import difflib
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402
import struct_pass as sp  # noqa: E402

OUT = ROOT / "build-claude-convert" / "_structsig"
GAME = ROOT / "cport" / "src" / "game"

KEYWORDS = {"if", "for", "while", "switch", "return", "else", "do", "sizeof", "case", "goto"}
FN = re.compile(r"^(?P<pre>(?:(?:static|inline|extern)\s+)*)(?P<ret>[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*(?:\s*\*+)?)\s*"
                r"(?<=[\s*])(?P<name>[A-Za-z_]\w*)\s*\((?P<params>[^;{}()]*)\)\s*\{", re.M)
SKIP_RET = {"Next", "typedef", "struct", "union", "enum"}
IDENT = re.compile(r"[A-Za-z_]\w*")


@dataclasses.dataclass
class Fn:
    owner: str
    name: str
    start: int
    params: list[tuple[int, int]]     # absolute ranges of each parameter's text
    body: tuple[int, int]             # absolute offsets of `{` and `}`
    static: bool = False


class Left(Exception):
    """A retype that cannot be done: the reason (a short class, for counts)."""


# ── the tree: every part of the game, as text ───────────────────────────────────────────────────────────

class Tree:
    def __init__(self, texts: dict[str, str], files: dict[str, str] | None = None) -> None:
        self.text = dict(texts)                         # owner -> part text
        self.file = files or {o: "" for o in texts}
        self.old = dict(texts)
        self._fns: dict[str, list[Fn]] = {}
        self._blank: dict[str, str] = {}
        self.index: dict[str, set[str]] = defaultdict(set)   # identifier -> owners that mention it
        for o, t in self.text.items():
            self._reindex(o)
        self.ops: list[dict] = []
        self.left: Counter = Counter()
        self.left_where: list[tuple[str, str, str]] = []
        self.groups_uf: dict[str, str] = {}
        self.lost: set[str] = set()
        self.refused: set[tuple[str, str, int]] = set()      # (owner, function, parameter index) that stay u32 (keep_clean)

    def _reindex(self, owner: str) -> None:
        for w in set(IDENT.findall(self.blank(owner))):
            self.index[w].add(owner)

    def set_text(self, owner: str, text: str) -> None:
        self.text[owner] = text
        self._fns.pop(owner, None)
        self._blank.pop(owner, None)
        self._reindex(owner)

    def blank(self, owner: str) -> str:
        if owner not in self._blank:
            self._blank[owner] = sp.blank(self.text[owner])
        return self._blank[owner]

    def fns(self, owner: str) -> list[Fn]:
        if owner not in self._fns:
            b = self.blank(owner)
            out = []
            for m in FN.finditer(b):
                ret = m["ret"].split()
                if ret[0] == "struct" and len(ret) == 2:     # `static struct target_result find_target(...) {`
                    ret = ret[1:]
                if m["name"] in KEYWORDS or ret[0] in SKIP_RET or m["pre"].strip().startswith("extern"):
                    continue
                op = m.end() - 1
                cl = sp.match_paren(b, op)
                if cl < 0:
                    continue
                po = m.start("params")
                ranges = [(lo, hi) for lo, hi in sp.split_top(b, po, m.end("params")) if b[lo:hi].strip() not in ("", "void")]
                out.append(Fn(owner, m["name"], m.start(), ranges, (op, cl), "static" in m["pre"].split()))
            self._fns[owner] = out
        return self._fns[owner]

    def definitions(self, name: str) -> list[Fn]:
        return [f for o in self.index.get(name, ()) for f in self.fns(o) if f.name == name]

    def owners(self) -> list[str]:
        return list(self.text)

    def scope(self, fn: Fn) -> set[str] | None:
        """The parts where the name of FN means FN: the parts of its file for a static function, every part outside
        the files that define a static function of that name for an exported one. None when FN is not the only
        definition there (or the files are not known and the name has two definitions)."""
        defs = self.definitions(fn.name)
        file = self.file.get(fn.owner, "")
        same = [d for d in defs if self.file.get(d.owner, "") == file]
        if len(same) != 1:
            return None
        if len(defs) == 1:
            return set(self.text)
        if fn.static:
            return {o for o in self.text if self.file.get(o, "") == file}
        others = {self.file.get(d.owner, "") for d in defs if d is not same[0] and d.static}
        if any(not d.static for d in defs if (d.owner, d.start) != (fn.owner, fn.start)):
            return None
        return {o for o in self.text if self.file.get(o, "") not in others}


# ── the struct types of a function's variables ──────────────────────────────────────────────────────────

PTR_DECL = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)\s*\*\s*(\w+)\s*(?=[=;,)\[])")


def pointer_vars(t: str, b: str, fn: Fn) -> dict[str, str]:
    """name -> struct type of the `T *x` parameters and locals of FN."""
    m = sp.model()
    out = {}
    lo, hi = fn.start, fn.body[1]
    for x in PTR_DECL.finditer(b, lo, hi):
        if (m.struct(x[1]) or x[1] in sp.SCALAR) and not b[max(0, x.start() - 1):x.start()].isalnum():
            out[x[2]] = m.canon(x[1])
    return out


def scalar_vars(b: str, fn: Fn) -> set[str]:
    return {x[1] for x in re.finditer(r"\b(?:u8|u16|u32|s8|s16|s32|int|bool)\s+(\w+)\s*(?=[=;,)\[])", b[fn.start:fn.body[1]])}


def enclosing(tree: Tree, owner: str, pos: int) -> Fn | None:
    for f in tree.fns(owner):
        if f.start <= pos <= f.body[1]:
            return f
    return None


# ── what is a retypable parameter ───────────────────────────────────────────────────────────────────────

@dataclasses.dataclass
class Param:
    fn: Fn
    index: int
    name: str
    struct: str
    decl: tuple[int, int, str] | None       # the line `T *id = G(T, w);` (start, end, id)
    gwraps: list[tuple[int, int]]           # G(T, w) outside the declaration
    plain: list[tuple[int, int]]            # w used as a number


def analyse(tree: Tree, fn: Fn, index: int) -> Param:
    """The uses of the `u32` parameter INDEX of FN, or Left."""
    t, b = tree.text[fn.owner], tree.blank(fn.owner)
    lo, hi = fn.params[index]
    pm = re.fullmatch(r"\s*u32\s+(\w+)\s*", b[lo:hi])
    if not pm:
        raise Left("not a u32 parameter")
    w = pm[1]
    b0, b1 = fn.body
    body = b[b0 + 1:b1]
    uses = [(b0 + 1 + m.start(), b0 + 1 + m.end()) for m in re.finditer(rf"(?<![\w.>]){w}(?!\w)", body)]
    if not uses:
        raise Left("unused")
    gw = re.compile(rf"\bG\(\s*(\w+)\s*,\s*{w}\s*\)")
    wraps = [(b0 + 1 + m.start(), b0 + 1 + m.end(), m[1]) for m in gw.finditer(body)]
    if not wraps:
        raise Left("no G(T, p) use")
    if re.search(rf"(?<![\w.>]){w}\s*(?:=(?!=)|[-+*/|&^]=|<<=|>>=|\+\+|--)|(?:\+\+|--)\s*{w}(?!\w)", body):
        raise Left("assigned")
    if re.search(rf"(?<!&)&\s*{w}(?!\w)(?!\s*(?:\.|->|\[))", re.sub(rf"[\w)\]]\s*&\s*{w}(?!\w)", "", body)):
        raise Left("its address is taken")
    types = {x[2] for x in wraps}
    decl = None
    dm = re.search(rf"^[ \t]*(\w+) \*(\w+) = G\(\1, {w}\);[ \t]*\n", t[b0 + 1:b1], re.M)
    if dm:
        d0 = b0 + 1 + dm.start()
        if all(not (a < d0) for a, _ in uses):          # w is read nowhere before the declaration
            decl = (d0, b0 + 1 + dm.end(), dm[2])
            types.add(dm[1])
    if len(types) != 1:
        raise Left("two struct types")
    T = next(iter(types))
    if not sp.model().struct(T) and T not in sp.SCALAR:
        raise Left("not a known struct")
    gwraps = [(a, c) for a, c, _ in wraps if not (decl and decl[0] <= a < decl[1])]
    inside = [(a, c) for a, c in gwraps] + ([(decl[0], decl[1])] if decl else [])
    plain = [(a, c) for a, c in uses if not any(x <= a and c <= y for x, y in inside)]
    if decl:
        rest = body.replace(b[decl[0]:decl[1]], "", 1)
        if re.search(rf"(?<![\w.>]){decl[2]}\s*(?:=(?!=)|[-+*/|&^]=|\+\+|--)|(?:\+\+|--)\s*{decl[2]}(?!\w)", rest) and plain:
            raise Left("the pointer is assigned")            # the parameter itself can move, but not a number it is also read as
    return Param(fn, index, w, T, decl, gwraps, plain)


# ── call sites ──────────────────────────────────────────────────────────────────────────────────────────

CALL_KIND = ("typed pointer passed", "register (R<n>)", "u32 variable", "expression", "ObjectHeader cast", "byte view cast")


# a pointer variable passed as a number, in each form the tree has: (u32)(uintptr_t)p, (uintptr_t)p (after tools/cast_pass.py), (u32)p
ADDRESS_OF_VAR = re.compile(r"(?:\(u32\)\(uintptr_t\)|\(uintptr_t\)|\(u32\))(?:([A-Za-z_]\w*)|\(([A-Za-z_]\w*)\))")


def wrap_arg(tree: Tree, owner: str, at: Fn | None, arg: str, T: str, kinds: Counter) -> tuple[str, str]:
    """(kind, new text) of one argument ARG of a call whose parameter becomes `T *`; Left when it cannot."""
    m = sp.model()
    a = arg.strip()
    field = re.fullmatch(r"(?:\(u32\))?(?:\(uintptr_t\))?((?:G\(\w+, \w+\)|[A-Za-z_]\w*)(?:(?:\.|->)[A-Za-z_]\w*)+)", a)
    if field:       # a pointer field of the header: `f(obj->CollisionDataPtr)`
        have = sp.pointer_pointees().get(re.split(r"\.|->", field[1])[-1])
        if have and len(have) == 1:
            h = next(iter(have))
            if h == m.canon(T):
                return "typed pointer passed", field[1]
            if m.compatible(T, h):
                return "ObjectHeader cast", f"({T} *){field[1]}"
            raise Left(f"caller holds a {h} *, the parameter is {T} *")
    whole = re.fullmatch(r"A_(e\w+)", a)
    if whole and m.globals.get(whole[1]) and m.canon(m.globals[whole[1]]) == m.canon(T):
        return "typed pointer passed", "&" + whole[1]
    if "&" in a.replace("&&", "") or "uintptr_t" in a and not ADDRESS_OF_VAR.fullmatch(a):
        raise Left("pointer expression of unknown type")
    env_p = pointer_vars(tree.text[owner], tree.blank(owner), at) if at else {}
    g = re.fullmatch(r"G\((\w+),\s*(.*)\)", a, re.S)
    if g and sp.match_paren(a, a.index("(")) == len(a) - 1:
        if g[1] == T:
            return "typed pointer passed", a
        raise Left("argument is G(another struct)")
    q = ADDRESS_OF_VAR.fullmatch(a)
    ident = (q[1] or q[2]) if q else (a if re.fullmatch(r"[A-Za-z_]\w*", a) else None)
    if ident and ident in env_p:
        have = env_p[ident]
        if have == T or m.canon(have) == m.canon(T):
            return "typed pointer passed", ident
        if m.compatible(T, have):
            return "ObjectHeader cast", f"({T} *){ident}"
        if T in sp.SCALAR and have not in sp.SCALAR:       # a copy or a fill takes the object as bytes
            return "byte view cast", f"({T} *){ident}"
        raise Left(f"caller holds a {have} *, the parameter is {T} *")
    if q:
        raise Left("pointer cast of an unknown variable")
    if re.search(r"\([A-Z]\w* \*\)", a):
        raise Left("pointer expression of unknown type")
    kind = "register (R<n>)" if re.fullmatch(r"R\d+", a) else \
        "u32 variable" if ident and at is not None and ident in scalar_vars(tree.blank(owner), at) else "expression"
    return kind, f"G({T}, {a})"


def call_sites(tree: Tree, name: str, scope: set[str] | None = None):
    """(owner, position of the name, definition?, prototype?) of each mention of NAME in the parts of SCOPE (all of
    them without one); Left on any other use."""
    out = []
    for o in sorted(tree.index.get(name, ())):
        if scope is not None and o not in scope:
            continue
        b = tree.blank(o)
        proto = {m.start("n"): m for m in re.finditer(
            rf"^(?:(?:static|extern)\s+)*[A-Za-z_][\w ]*?[\s*]+(?P<n>{name})\s*\((?P<p>[^;{{}}]*)\)\s*;", b, re.M)}
        defs = {f.start + (re.search(rf"\b{name}\b", b[f.start:f.body[0]]).start()) for f in tree.fns(o) if f.name == name}
        for m in re.finditer(rf"(?<![\w.>]){name}(?!\w)", b):
            line_start = b.rfind("\n", 0, m.start()) + 1
            if b[line_start:m.start()].lstrip().startswith("#"):
                raise Left("the name is in a macro")
            if m.start() in defs:
                out.append((o, m.start(), "def"))
            elif m.start() in proto:
                out.append((o, m.start(), "proto"))
            elif re.match(r"\s*\(", b[m.end():m.end() + 20]):
                out.append((o, m.start(), "call"))
            else:
                raise Left("the function's address is taken")
    return out


_HEADERS: set[str] | None = None


def header_names() -> set[str]:
    """Every name a hand-written header declares or defines as a function (bios.h, game.h ...): the part is not the
    only place its signature stands. The generated headers of the lifter and tools/abi declare entries, not typed bodies."""
    global _HEADERS
    if _HEADERS is None:
        _HEADERS = set()
        for h in sorted((ROOT / "cport" / "include").glob("*.h")):
            if h.name not in ("lifted.h", "lifted_originals.h", "difftest_pairs.h", "bn6f_syms.h", "bn6f_equates.h"):
                _HEADERS |= set(re.findall(r"^[A-Za-z_][\w \t*]*?\b(\w+)[ \t]*\([^;{}#]*\)[ \t]*[;{]", h.read_text(errors="replace"), re.M))
    return _HEADERS


def retype(tree: Tree, fn: Fn, index: int) -> dict:
    """Retype parameter INDEX of FN to `T *` and update every use site; Left (and no change) when impossible."""
    param = analyse(tree, fn, index)
    name, T = fn.name, param.struct
    if (fn.owner, name, index) in tree.refused:
        raise Left("a clean caller would get a conversion")
    if name in header_names() and not fn.static:
        raise Left("declared in a header")
    scope = tree.scope(fn)
    if scope is None:
        raise Left("the name is defined more than once")
    sites = call_sites(tree, name, scope)
    edits: dict[str, list[tuple[int, int, str]]] = defaultdict(list)
    kinds: Counter = Counter()
    added: list[tuple[str, str]] = []
    for owner, pos, what in sites:
        b = tree.blank(owner)
        if what == "def":
            continue
        op = b.index("(", pos)
        cl = sp.match_paren(b, op)
        parts = [x for x in sp.split_top(b, op + 1, cl) if b[x[0]:x[1]].strip()]
        if len(parts) <= index:
            raise Left("a call has fewer arguments")
        lo, hi = sp.strip_range(b, *parts[index])
        if what == "proto":
            txt = tree.text[owner][lo:hi]
            pm = re.fullmatch(r"u32(?:\s+(\w+))?", txt.strip())
            if not pm:
                raise Left("prototype parameter is not u32")
            edits[owner].append((lo, hi, f"{T} *{pm[1] or ''}".rstrip() if pm[1] else f"{T} *"))
            continue
        at = enclosing(tree, owner, pos)
        kind, new = wrap_arg(tree, owner, at, tree.text[owner][lo:hi], T, kinds)
        kinds[kind] += 1
        if new != tree.text[owner][lo:hi]:
            edits[owner].append((lo, hi, new))
            if at is not None and not at.name.startswith("call_"):
                added.append((owner, new))
    # the definition's own edits (offsets of the part's text before any edit)
    do = fn.owner
    lo, hi = sp.strip_range(tree.blank(do), *fn.params[index])
    edits[do].append((lo, hi, f"{T} *{param.decl[2] if param.decl else param.name}"))
    if param.decl:
        edits[do].append((param.decl[0], param.decl[1], ""))
    for a, c in param.gwraps:
        edits[do].append((a, c, param.decl[2] if param.decl else param.name))
    for a, c in param.plain:
        edits[do].append((a, c, f"(u32)(uintptr_t){param.decl[2] if param.decl else param.name}"))
    new_text = {}
    for owner, es in edits.items():
        t = tree.text[owner]
        es.sort(key=lambda e: (e[0], e[1]), reverse=True)
        for (a, c, s), (a2, c2, _) in zip(es, es[1:]):
            if c2 > a:
                raise Left("overlapping edits")
        for a, c, s in es:
            t = t[:a] + s + t[c:]
        new_text[owner] = t
    touched = sorted(new_text)
    for owner, t in new_text.items():
        tree.set_text(owner, t)
    return {"fn": name, "param": param.name, "struct": T, "owners": touched, "callers": dict(kinds),
            "decl": bool(param.decl), "key": (do, name, index), "added": added}


# ── the fixpoint ────────────────────────────────────────────────────────────────────────────────────────

def candidates(tree: Tree, owner: str):
    for fn in tree.fns(owner):
        for i, (lo, hi) in enumerate(fn.params):
            if re.fullmatch(r"\s*u32\s+\w+\s*", tree.blank(owner)[lo:hi]):
                yield fn, i


def run(tree: Tree, only: set[str] | None = None) -> Tree:
    """Retype every parameter that can be, until nothing changes. Records tree.ops, tree.left."""
    dirty = list(tree.owners())
    seen_left: dict[tuple[str, str], str] = {}
    while dirty:
        nxt: set[str] = set()
        for owner in dirty:
            if only is not None and owner not in only:
                continue
            i = 0
            while True:
                cands = [(f, k) for f, k in candidates(tree, owner)]
                if i >= len(cands):
                    break
                fn, k = cands[i]
                name = fn.name
                try:
                    op = retype(tree, fn, k)
                except Left as e:
                    if str(e) not in ("not a u32 parameter", "unused", "no G(T, p) use"):
                        seen_left[(owner, f"{name}#{k}")] = str(e)
                    i += 1
                    continue
                tree.ops.append(op)
                nxt.update(op["owners"])
                seen_left.pop((owner, f"{name}#{k}"), None)
                # the function's own text changed (its parameter list too): look again from the same place
        dirty = sorted(nxt)
    # what is left: reasons on the final tree
    tree.left = Counter(seen_left.values())
    tree.left_where = [(o, n, why) for (o, n), why in sorted(seen_left.items())]
    return tree


def keep_clean(texts: dict[str, str], files: dict[str, str]) -> Tree:
    """run() without the retypes that take a part from idiomatic text to text with a conversion: the parameters whose callers got a
    `G(T, x)` there stay u32, and the run is done again, until every part that was clean still is."""
    import north_star as ns
    memo: dict[str, bool] = {}

    def clean(text: str) -> bool:
        if text not in memo:
            memo[text] = ns.idiomatic_text(text)[0]
        return memo[text]

    refused: set[tuple[str, str, int]] = set()
    while True:
        tree = Tree(texts, files)
        tree.refused = refused
        run(tree)
        lost = {o for o, t in tree.text.items() if t != tree.old[o] and clean(tree.old[o]) and not clean(t)}
        new = {op["key"] for op in tree.ops for o, snippet in op["added"] if o in lost and "G(" in snippet and snippet in tree.text[o]}
        for o in lost - {o for op in tree.ops if op["key"] in new for o in op["owners"]}:     # no conversion explains it: none of its retypes
            new |= {op["key"] for op in tree.ops if o in op["owners"]}
        if not new:
            tree.lost = lost
            return tree
        refused = refused | new
        print(f"{len(lost)} clean parts lost, {len(new)} parameters stay u32", flush=True)


def groups_of(tree: Tree) -> list[dict]:
    """Connected groups of parts: the parts one retype touched, merged when they share a part."""
    parent: dict[str, str] = {}

    def find(x: str) -> str:
        parent.setdefault(x, x)
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    for op in tree.ops:
        for o in op["owners"][1:]:
            parent[find(o)] = find(op["owners"][0])
        find(op["owners"][0])
    by: dict[str, list[str]] = defaultdict(list)
    for o in parent:
        by[find(o)].append(o)
    out = []
    for root, owners in by.items():
        owners = sorted(o for o in owners if tree.text[o] != tree.old[o])
        ops = [op for op in tree.ops if find(op["owners"][0]) == root]
        if owners:
            out.append({"key": owners[0], "parts": owners, "ops": ops})
    return sorted(out, key=lambda g: (len(g["parts"]), g["key"]))


# ── on the game ─────────────────────────────────────────────────────────────────────────────────────────

def load(game: Path = GAME) -> Tree:
    texts, files = {}, {}
    for f, p in sp.game_parts(game):
        texts[p.owner] = p.text
        files[p.owner] = f
    return Tree(texts, files)


_ENTRIES: dict[str, int] = {}


def entries(game: Path = GAME) -> dict[str, int]:
    if not _ENTRIES:
        for f, p in sp.game_parts(game):
            _ENTRIES[p.owner] = len(p.functions)
    return _ENTRIES


def executed() -> set[str]:
    return sp.executed()


KEEP_CLEAN = False          # --keep-clean


def groups(game: Path = GAME, tree: Tree | None = None) -> tuple[Tree, list[dict]]:
    tree = tree or load(game)
    tree = keep_clean(tree.old, tree.file) if KEEP_CLEAN else run(tree)
    return tree, groups_of(tree)


def body_of(text: str) -> str:
    return text.split("\n", 1)[1] if text.startswith("/* ──") else text


def ranked(game: Path = GAME, everything: bool = False, limit_parts: int = 6) -> list[dict]:
    """Groups, smallest first (callees and callers together), only groups whose parts all have one entry, every
    part one a route runs unless EVERYTHING."""
    tree, gs = groups(game)
    ent = entries(game)
    run_ = None if everything else executed()
    out = []
    for g in gs:
        if len(g["parts"]) > limit_parts or any(ent.get(o) != 1 for o in g["parts"]):
            continue
        if run_ is not None and not any(o in run_ for o in g["parts"]):
            continue
        g["tree"] = tree
        out.append(g)
    return out


def stub(group: dict) -> None:
    for o in group["parts"]:
        (OUT / o).mkdir(parents=True, exist_ok=True)
        f = OUT / o / "result.json"
        if not f.exists():
            f.write_text(json.dumps({"name": o, "passed": False, "winner": False, "installed": False, "structsig": True,
                                     "attempts": [], "tokens": 0}, indent=1) + "\n")


def counts(group: dict) -> dict:
    callers: Counter = Counter()
    for op in group["ops"]:
        callers.update(op["callers"])
    return {"functions": len(group["ops"]), "parts": len(group["parts"]), "callers": dict(callers)}


def compile_only(name: str, code: str) -> tuple[bool, str]:
    """Compile CODE (the part as installed) with the host flags: the part's types and calls are consistent."""
    import tempfile
    import farm
    with tempfile.TemporaryDirectory() as wd:
        return farm._compile(name, farm.finished(name, code), wd, False)


def prepare(group: dict, tree: Tree, store: Path = OUT, test: bool = True) -> bool:
    """farm.test of every part of GROUP as it would be installed; keep new_part.c and result.json in STORE/NAME."""
    results = {}
    ok_all = True
    how: dict[str, str] = {}
    for o in group["parts"]:
        new = tree.text[o]
        ok, report = sp.check_part(o, body_of(new)) if test else (True, "not tested")
        how[o] = "farm.test" if test else "not tested"
        if not ok and test:
            old_ok, old_report = sp.check_part(o, body_of(tree.old[o]))
            if not old_ok and "undefined symbol" in old_report and "undefined symbol" in report:
                # the part calls a typed function of another part directly, which the test's library does not hold:
                # the old text cannot be tested either; the new text must compile (types) and the suite runs the group
                ok, report = compile_only(o, body_of(new))
                how[o] = "compile only (calls typed functions of other parts)"
            else:
                report = ("" if old_ok else "the part fails the test as it is, before the pass:\n") + report
        results[o] = (ok, report)
        ok_all &= ok
    c = counts(group)
    for o, (ok, report) in results.items():
        rec = {"name": o, "passed": ok_all and ok, "winner": ok_all and ok, "installed": False, "structsig": True,
               "group": group["parts"], "converted": {"parameters retyped": c["functions"], **{f"caller: {k}": v for k, v in c["callers"].items()}},
               "left": {}, "tested": how[o], "input_hash": sp.input_hash(tree.old[o]), "attempts": [], "tokens": 0, "report": "" if ok else report[:1500],
               "functions": [op["fn"] for op in group["ops"]]}
        (store / o).mkdir(parents=True, exist_ok=True)
        (store / o / "new_part.c").write_text(tree.text[o] + "\n")
        (store / o / "result.json").write_text(json.dumps(rec, indent=1) + "\n")
    return ok_all


def apply(names: list[str], game: Path = GAME, store: Path | None = OUT, tree: Tree | None = None) -> list[str]:
    """Write the groups that have every one of their parts in NAMES into the files of GAME. With a STORE the
    groups' records there must have passed with the text that is now computed. The layout check accepts the whole
    change, or the groups are tried one at a time."""
    import layout
    tree, gs = groups(game, tree)
    want = set(names)
    chosen = []
    for g in gs:
        if not set(g["parts"]) <= want:
            continue
        if store is not None:
            ok = all((store / o / "result.json").exists() and json.loads((store / o / "result.json").read_text()).get("passed")
                     and (store / o / "new_part.c").exists() and (store / o / "new_part.c").read_text().rstrip() == tree.text[o].rstrip()
                     for o in g["parts"])
            if not ok:
                continue
        chosen.append(g)
    files = layout.read_game(game_dir=str(game))

    def put(trial: dict[str, str], pick: list[dict]) -> dict[str, str]:
        trial = dict(trial)
        swap = {o: tree.text[o].rstrip() for g in pick for o in g["parts"]}
        for file in {tree.file[o] for o in swap}:
            head, parts = layout.parts_of(file, trial[file])
            trial[file] = head + "\n\n".join(swap.get(p.owner, p.text) for p in parts) + "\n"
        return trial

    before: list[set[str]] = []

    def accepted(trial: dict[str, str]) -> bool:
        plan = layout.plan(trial)
        if plan.problems and not before:     # a problem the tree had already is not the groups'
            before.append(set(layout.plan(files).problems))
        return not plan.files and not (set(plan.problems) - (before[0] if before else set()))

    def place(pick: list[dict], groups: list[dict]) -> list[dict]:
        """PICK and those of GROUPS the layout accepts with it: all at once, else by halves."""
        if not groups or accepted(put(files, pick + groups)):
            return pick + groups
        if len(groups) == 1:
            print(f"not installed {' '.join(groups[0]['parts'])}: the layout check rejects the group")
            return pick
        mid = len(groups) // 2
        return place(place(pick, groups[:mid]), groups[mid:])

    chosen = place([], chosen)
    for file, text in put(files, chosen).items():
        if cformat.read(game / file) != text:
            cformat.write(game / file, text)
    done = [o for g in chosen for o in g["parts"]]
    if store is not None:
        for o in done:
            (store / o / "old_part.c").write_text(tree.old[o] + "\n")
            f = store / o / "result.json"
            f.write_text(json.dumps(json.loads(f.read_text()) | {"installed": True}, indent=1) + "\n")
    return done


def restore(names: list[str], game: Path = GAME, store: Path = OUT) -> list[str]:
    """Put the old part of each of NAMES back, and of every part of their groups (a group is one change)."""
    import layout
    want = set(names)
    for n in names:
        f = store / n / "result.json"
        if f.exists():
            want.update(json.loads(f.read_text()).get("group", []))
    gone = []
    for file, text in layout.read_game(game_dir=str(game)).items():
        if not layout.PART.search(text):
            continue
        head, parts = layout.parts_of(file, text)
        texts = []
        for p in parts:
            old = store / p.owner / "old_part.c"
            if p.owner in want and old.exists():
                texts.append(cformat.reading(old.read_text()))
                gone.append(p.owner)
            else:
                texts.append(p.text)
        if any(a != b.text for a, b in zip(texts, parts)):
            cformat.write(game / file, head + "\n\n".join(texts) + "\n")
    for n in gone:
        f = store / n / "result.json"
        r = json.loads(f.read_text())
        r.update(installed=False, passed=False, taken_out="the route suite failed with it installed")
        f.write_text(json.dumps(r, indent=1) + "\n")
    return gone


def stats(game: Path, list_file: str | None) -> None:
    tree, gs = groups(game)
    changed = [o for o in tree.text if tree.text[o] != tree.old[o]]
    callers: Counter = Counter()
    for op in tree.ops:
        callers.update(op["callers"])
    by_t = Counter(op["struct"] for op in tree.ops)
    run_ = executed()
    print(f"retypable parameters: {len(tree.ops)} in {len({op['fn'] for op in tree.ops})} functions "
          f"({sum(1 for op in tree.ops if op['decl'])} with the `T *p = G(T, p_addr)` line, {sum(1 for op in tree.ops if not op['decl'])} forwarders)")
    print("  by struct: " + "; ".join(f"{k} {v}" for k, v in by_t.most_common(6)))
    print(f"call sites updated: {sum(callers.values())}: " + "; ".join(f"{k} {v}" for k, v in callers.most_common()))
    print(f"parts changed: {len(changed)} ({sum(1 for o in changed if o in run_)} run in a route), in {len(gs)} groups; "
          "sizes: " + ", ".join(f"{k} parts x{v}" for k, v in sorted(Counter(min(len(g['parts']), 9) for g in gs).items())))
    print(f"parameters left (they hold a G(T, p) use): {sum(tree.left.values())}")
    for r, n in tree.left.most_common():
        print(f"  {n:5d}  {r}")
    rets = 0
    for o in tree.text:
        for f in tree.fns(o):
            body = tree.text[o][f.body[0]:f.body[1]]
            if re.match(r"u32\b", tree.text[o][f.start:f.start + 40].replace("static ", "").replace("inline ", "").lstrip()) and \
                    re.search(r"return \(u32\)\(uintptr_t\)\w+;", body):
                rets += 1
    print(f"functions that return an object address as u32 (return types are not retyped): {rets}")
    if list_file:
        Path(list_file).parent.mkdir(parents=True, exist_ok=True)
        Path(list_file).write_text("part\tfunction\treason\n" + "".join(f"{o}\t{n}\t{why}\n" for o, n, why in tree.left_where))
        print(f"{len(tree.left_where)} places -> {list_file}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    for n in ("stats", "apply", "check", "show", "list"):
        p = sub.add_parser(n)
        p.add_argument("--game", default=str(GAME))
        p.add_argument("--keep-clean", action="store_true", help="no retype that puts a conversion into a part that is idiomatic text")
        if n == "stats":
            p.add_argument("--list", metavar="FILE")
        elif n == "list":
            p.add_argument("--all", action="store_true")
            p.add_argument("--limit", type=int, default=30)
        else:
            p.add_argument("names", nargs="+")
    a = ap.parse_args()
    global KEEP_CLEAN
    KEEP_CLEAN = a.keep_clean
    game = Path(a.game)
    if a.cmd == "stats":
        stats(game, a.list)
    elif a.cmd == "list":
        for g in ranked(game, a.all)[:a.limit]:
            c = counts(g)
            print(f"{' '.join(g['parts'])}\t{c['functions']} functions\t{sum(c['callers'].values())} callers")
    else:
        tree, gs = groups(game)
        want = set(a.names)
        mine = [g for g in gs if set(g["parts"]) & want]
        if a.cmd == "show":
            for g in mine:
                for o in g["parts"]:
                    sys.stdout.writelines(difflib.unified_diff(tree.old[o].splitlines(True), tree.text[o].splitlines(True), o, o))
        elif a.cmd == "apply":
            print("installed:", " ".join(apply(sorted({o for g in mine for o in g["parts"]}), game, None, tree)))
        else:
            for g in mine:
                print(" ".join(g["parts"]), "passed" if prepare(g, tree) else "FAILED (see " + str(OUT) + ")")


if __name__ == "__main__":
    main()
