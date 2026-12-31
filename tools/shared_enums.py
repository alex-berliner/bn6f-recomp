#!/usr/bin/env python3
"""Shared named enums: one name for a value of a struct field instead of one per function (plan step 12).

  tools/shared_enums.py report FIELD... [--names N]   the constants used with a field: values, names per value, uses.
                                                      FIELD is Struct.Field, or a bare field name for every struct
  tools/shared_enums.py apply [--dry]                 put the shared names into cport/src/game, drop unused local ones
  tools/shared_enums.py check [FILES]                 exit 1 when a local constant repeats a shared value on its field
  tools/shared_enums.py evidence                      what bn6f/asm stores into the pilot's fields and its handler tables
  tools/shared_enums.py count                         enums, their entries and lines of cport/src/game

The shared enums are the named enums of HEADERS; the `fields:` line of the comment above each one gives its fields.

A constant is used *with* a field where it is the whole other operand: a comparison, an assignment (also an arm of `c ? A : B`), a bit
test, a `case` of `switch (p->Field)`, the same through a local that only ever holds the field, or an argument of a typed
function that does nothing with that parameter but put it into the field. Every other use keeps the local name, and its entry.

apply changes a use only when all of this holds, and says why when it does not (`--dry` too):
  - the base of the access has a declared type of the field's struct, or a one-function record type (`Rec_...`) where the original
    function names that struct's field (a guess from the field's name alone is not enough);
  - the original function names that field in bn6f/asm. The port sometimes types a pointer as BattleObject that is not one:
    there `CurState` is some other struct's counter;
  - the function uses no value of that field the shared enum lacks (one object has 4 states: its 8 is not the last one);
  - for a GUARDED field, the original function also tests the field for zero.
The values stay the same, so the machine code does too.
"""
from __future__ import annotations

import argparse
import bisect
import dataclasses
import functools
import itertools
import re
import sys
from collections import Counter, defaultdict
from collections.abc import Iterable, Iterator
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify"):
    sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402

GAME = ROOT / "cport" / "src" / "game"
INCLUDE = ROOT / "cport" / "include"
HEADERS = [INCLUDE / "battle_object_enums.h"]
ASM = ROOT / "bn6f" / "asm"
OPEN = {"BattleObject.CurAnimCopy"}              # its other values are numbers of the object's own animations: they say nothing about 0xFF
GUARDED = {"BattleObject.PhaseInitialized"}      # some objects count steps in this byte: 4 is the flag only where the function also tests for zero
STATE_FIELDS = ("CurState", "CurAction", "CurPhase", "PhaseInitialized")
PILOT = [f"BattleObject.{f}" for f in (*STATE_FIELDS, "CurState_CurAction", "CurPhaseAndPhaseInitialized",
                                       "CurStateActionPhaseAndPhaseInitialized", "CurAnim", "CurAnimCopy")]

NUMBER = r"(?:0[xX][0-9A-Fa-f]+|\d+)[uU]?"
CONST = rf"(?:[A-Z][A-Za-z0-9_]*|{NUMBER})"
CASTS = r"(?:\(\s*(?:u8|u16|u32|s8|s16|s32|int|unsigned)\s*\)\s*)?"
OPERAND = rf"{CASTS}(?P<k>{CONST})\b"
AFTER = r"(?=\s*(?:[;),?:\]}]|&&|\|\|))"          # what may follow a constant that is a whole operand
OPS = r"(?:==|!=|<=|>=|<(?!<)|>(?!>)|&=\s*~?|\|=|\^=|\+=|-=|=(?!=)|&(?!&)\s*~?|\|(?!\|))"
PART = re.compile(r"^/\* ── (\w+) ── \*/$", re.M)
ENUM = re.compile(r"^([ \t]*)enum\s*\{([^{}]*)\}\s*;[ \t]*\n?", re.M)
DEFINE = re.compile(rf"^[ \t]*#[ \t]*define[ \t]+([A-Z]\w*)[ \t]+\(?({NUMBER})\)?[ \t]*$", re.M)
FUNCTION = re.compile(r"^(?!enum|struct|typedef|union|#)[A-Za-z_][^;{}#=]*?\b(\w+)\s*\(([^;{}]*)\)\s*\{", re.M)


def blank(text: str) -> str:
    """TEXT with comments and strings as spaces: same length, same lines."""
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)


def number(text: str) -> int:
    text = text.rstrip("uU")
    return int(text, 16 if text[:2] in ("0x", "0X") else 10)


def closing(b: str, at: int) -> int:
    """Offset after the bracket that closes the one at AT."""
    depth = 0
    for m in re.compile(r"[(){}\[\]]").finditer(b, at):
        depth += 1 if m[0] in "({[" else -1
        if depth == 0:
            return m.end()
    return len(b)


# ── the shared enums and the headers' constants ──

@dataclasses.dataclass(frozen=True)
class Shared:
    enum: str
    fields: tuple[str, ...]
    names: dict[int, str]


def shared_enums(headers: Iterable[Path] | None = None) -> list[Shared]:
    out = []
    for h in headers or HEADERS:
        for m in re.finditer(r"/\*((?:(?!\*/).)*?)\*/\s*enum (\w+) \{(.*?)\};", h.read_text(), re.S):
            fields = re.search(r"\bfields:([\s\w.*]*)", m[1])
            if fields:
                body = re.sub(r"/\*.*?\*/", "", m[3], flags=re.S)
                names = {number(v): n for n, v in re.findall(rf"(\w+)\s*=\s*({NUMBER})", body)}
                out.append(Shared(m[2], tuple(re.findall(r"\w+\.\w+", fields[1])), names))
    return out


def shared_names(enums: Iterable[Shared]) -> dict[str, dict[int, str]]:
    return {f: e.names for e in enums for f in e.fields}


@functools.cache
def header_constants() -> dict[str, int]:
    """The number macros and enum entries of cport/include (the generated names among them)."""
    out: dict[str, int] = {}
    for h in sorted(INCLUDE.glob("*.h")):
        text = blank(h.read_text(errors="replace"))
        out |= {n: number(v) for n, v in DEFINE.findall(text)}
        if h in HEADERS:
            out |= {n: number(v) for n, v in re.findall(rf"^\s+(\w+)\s*=\s*({NUMBER})", text, re.M)}
    return out


@functools.cache
def fields_of() -> dict[str, set[str]]:
    """Field name -> the struct families that have it."""
    import struct_pass
    out: dict[str, set[str]] = defaultdict(set)
    for s in struct_pass.model().structs.values():
        for f in s.members:
            out[f].add(family(s.name) or s.name)
    return out


@functools.cache
def family(struct: str) -> str | None:
    import constants
    return constants.family(struct)


# ── one C file ──

@dataclasses.dataclass
class Local:
    name: str
    value: int
    part: str
    kind: str                       # enum or define
    span: tuple[int, int]           # of the entry


@dataclasses.dataclass
class Use:
    field: str                      # Struct.Field; `?.Field` when the base has no known type
    token: str                      # the constant as written
    value: int
    span: tuple[int, int]
    part: str
    function: str
    typed: bool                     # the base's type is declared, not guessed


@dataclasses.dataclass
class Function:
    name: str
    params: list[str]
    start: int                      # of the head
    body: int
    end: int


class File:
    def __init__(self, name: str, text: str) -> None:
        self.name, self.text, self.b = name, text, blank(text)
        self.heads = [(m.start(), m[1]) for m in PART.finditer(text)]
        self.functions: list[Function] = []
        at = 0
        for m in FUNCTION.finditer(self.b):
            if m.start() >= at:
                at = closing(self.b, m.end() - 1)
                params = [(re.findall(r"\w+", p) or [""])[-1] for p in m[2].split(",")]
                self.functions.append(Function(m[1], params, m.start(), m.end(), at))
        self.enums = [(m.start(), m.end()) for m in ENUM.finditer(self.b)]
        self.locals = {x.name: x for x in self._locals()}

    def part(self, at: int) -> str:
        i = bisect.bisect_right(self.heads, (at, "\uffff")) - 1
        return self.heads[i][1] if i >= 0 else ""

    def _locals(self) -> Iterator[Local]:
        """Enum entries with a known value and number macros. A name defined twice in the file is left out."""
        found: list[Local] = []
        for m in ENUM.finditer(self.b):
            value: int | None = -1
            for e in re.finditer(r"([A-Za-z_]\w*)\s*(?:=([^,]*))?(?:,|$)", m[2]):
                if e[2] is None:
                    value = None if value is None else value + 1
                else:
                    v = re.sub(r"^\((.*)\)$", r"\1", e[2].strip())
                    value = number(v) if re.fullmatch(NUMBER, v) else None
                if value is not None:
                    found.append(Local(e[1], value, self.part(m.start()), "enum", (m.start(2) + e.start(), m.start(2) + e.end())))
        for m in DEFINE.finditer(self.b):
            found.append(Local(m[1], number(m[2]), self.part(m.start()), "define", m.span()))
        n = Counter(x.name for x in found)
        return iter([x for x in found if n[x.name] == 1])

    def value(self, token: str) -> int | None:
        if token[0].isdigit():
            return number(token)
        return self.locals[token].value if token in self.locals else header_constants().get(token)

    def base_type(self, f: Function, base: str, field: str) -> tuple[str, bool]:
        """(family, whether it is declared) of the object BASE in `BASE->field`."""
        base = base.strip()
        cast = re.search(r"\(\s*(?:G\s*\(\s*)?([A-Z]\w*)\s*(?:\*\s*\)|,)", base)
        name = cast[1] if cast else None
        if not name and re.fullmatch(r"\w+", base):
            decl = re.findall(r"\b([A-Z]\w*)\s*\*?\s*(?:const\s+)?\b" + base + r"\b\s*(?=[=;,)])", self.b[f.start:f.end])
            name = decl[0] if len(set(decl)) == 1 else None
        fam = family(name) if name else None
        if fam and fam in fields_of().get(field, ()):
            return fam, True
        fams = fields_of().get(field, set())
        if name and name.startswith("Rec_"):         # a record made for one function's parameter: the original says which struct it is
            told = [x for x in fams if original_uses(self.part(f.start), f"{x}.{field}")]
            return (told[0], True) if len(told) == 1 else ("?", False)
        return (next(iter(fams)), False) if len(fams) == 1 and not fam else ("?", False)

    def accesses(self, f: Function, wanted: set[str]) -> Iterator[tuple[int, int, str, bool]]:
        """(start, end, Struct.Field, typed) of each access of a field named in WANTED, and of each local that only holds one."""
        body = self.b[f.body:f.end]
        found = []
        for m in ACCESS.finditer(body):
            if m["field"] in wanted:
                base = m["base"]
                start = m.start()
                if base == ")":
                    depth, i = 0, m.start()
                    while i >= 0:
                        depth += (body[i] == ")") - (body[i] == "(")
                        if depth == 0:
                            break
                        i -= 1
                    word = re.search(r"\w*$", body[:max(i, 0)])
                    start = word.start() if word and word[0] == "G" else max(i, 0)
                    base = body[start:m.start() + 1]
                fam, typed = self.base_type(f, base, m["field"])
                found.append((start, m.end(), f"{fam}.{m['field']}", typed))
        yield from ((f.body + a, f.body + z, k, t) for a, z, k, t in found)
        for a, z, k, t in found:
            held = re.search(r"\b(?:const\s+)?(?:u8|u16|u32|s32|int)\s+(?:const\s+)?(\w+)\s*=\s*" + CASTS + r"$", body[:a])
            if held and re.match(r"\s*;", body[z:]):
                v = held[1]
                if not re.search(rf"(?:\+\+|--|&)\s*{v}\b(?!\s*[=!]=)|\b{v}\s*(?:\+\+|--|[-+*/|&^]?=(?!=))", body[z:] + body[:held.start()]):
                    for u in re.finditer(rf"(?<![\w.>]){v}\b(?!\s*(?:->|\.|\[|\())", body[z:]):
                        yield f.body + z + u.start(), f.body + z + u.end(), k, t

    def uses(self, wanted: set[str], arguments: dict[tuple[str, int], str] | None = None) -> list[Use]:
        """Every constant used with a field named in WANTED."""
        out: dict[tuple[int, int], Use] = {}
        for f in self.functions:
            acc = list(self.accesses(f, wanted))
            def add(key: str, typed: bool, m: re.Match) -> None:
                value = self.value(m["k"])
                if value is not None:
                    out[m.span("k")] = Use(key, m["k"], value, m.span("k"), self.part(f.start), f.name, typed)

            for a, z, key, typed in acc:
                if m := OP_CONST.match(self.b, z):
                    add(key, typed, m)
                elif m := CHOICE.match(self.b, z):
                    add(key, typed, m)
                    if m := re.compile(r"\s*:\s*" + OPERAND + r"(?=\s*;)").match(self.b, m.end()):
                        add(key, typed, m)
                if m := CONST_OP.search(self.b, max(f.body, a - 80), a):
                    add(key, typed, m)
                if (s := re.search(r"\bswitch\s*\(\s*" + CASTS + r"$", self.b[max(f.body, a - 40):a])) and s:
                    if o := re.match(r"\s*\)\s*\{", self.b[z:z + 40]):
                        end = closing(self.b, z + o.end() - 1)
                        inner = self.b[z + o.end():end]
                        for n in re.finditer(r"\bswitch\s*\([^{;]*\{", inner):
                            stop = closing(inner, n.end() - 1)
                            inner = inner[:n.start()] + re.sub(r"[^\n]", " ", inner[n.start():stop]) + inner[stop:]
                        shift = z + o.end()
                        for c in CASE.finditer(inner):
                            value = self.value(c["k"])
                            if value is not None:
                                span = (shift + c.start("k"), shift + c.end("k"))
                                out[span] = Use(key, c["k"], value, span, self.part(f.start), f.name, typed)
            if arguments:
                for c in re.finditer(r"\b([a-z_]\w*)\s*\(", self.b[f.body:f.end]):
                    if c[1] not in {n for n, _ in arguments}:
                        continue
                    for i, (a, z) in enumerate(split_arguments(self.b, f.body + c.end())):
                        key = arguments.get((c[1], i))
                        m = re.fullmatch(r"\s*" + OPERAND + r"\s*", self.b[a:z])
                        if key and m and (value := self.value(m["k"])) is not None:
                            span = (a + m.start("k"), a + m.end("k"))
                            out[span] = Use(key, m["k"], value, span, self.part(f.start), f.name, True)
        return [out[s] for s in sorted(out)]


ACCESS = re.compile(r"(?P<base>(?<![\w>.])\w+(?:\s*(?:->|\.)\s*\w+)*?|\))\s*(?:->|\.)\s*(?P<field>\w+)\b(?!\s*(?:->|\.|\[|\())")
OP_CONST = re.compile(rf"\s*(?P<op>{OPS})\s*{OPERAND}{AFTER}")
CHOICE = re.compile(rf"\s*=(?!=)[^;?{{}}]*\?\s*{OPERAND}(?=\s*:)")
CONST_OP = re.compile(rf"(?:[(,;?:]|&&|\|\||return)\s*{OPERAND}\s*(?:==|!=|<=|>=|<|>)\s*$")
NOTES = re.compile(r"(?:[ \t]*(?:/\*.*?\*/|//[^\n]*))*[ \t]*\n?", re.S)
CASE = re.compile(rf"\bcase\s+(?P<k>{CONST})\s*:")


def split_arguments(b: str, start: int) -> list[tuple[int, int]]:
    """The spans of the arguments of the call whose `(` ends at START."""
    end = closing(b, start - 1) - 1
    out, depth, a = [], 0, start
    for i in range(start, end):
        depth += (b[i] in "([{") - (b[i] in ")]}")
        if b[i] == "," and depth == 0:
            out.append((a, i))
            a = i + 1
    return [*out, (a, end)]


def field_parameters(files: Iterable[File], wanted: set[str]) -> dict[tuple[str, int], str]:
    """(function, argument number) -> the field that parameter goes into, when that is all the function does with it (also through
    a wrapper). Static helpers of different parts that share a name must agree."""
    files = list(files)
    found: dict[tuple[str, int], set[str | None]] = defaultdict(set)
    passes: dict[tuple[str, int], set[tuple[str, int]]] = defaultdict(set)
    for file in files:
        for f in file.functions:
            for i, p in enumerate(f.params):
                body = file.b[f.body:f.end]
                uses = list(re.finditer(rf"(?<![\w.>]){p}\b", body)) if p else []
                if len(uses) != 1:
                    if p:
                        found[f.name, i].add(None)
                    continue
                at = f.body + uses[0].start()
                key = None
                for a, z, k, typed in file.accesses(f, wanted) if any(w in body for w in wanted) else ():
                    if typed and re.fullmatch(r"\s*=\s*" + CASTS, file.b[z:at]) and re.match(r"\s*;", file.b[f.body + uses[0].end():]):
                        key = k
                if key:
                    found[f.name, i].add(key)
                    continue
                call = re.search(r"\b([a-z_]\w*)\s*\(([^()]*(?:\([^()]*\)[^()]*)*)$", file.b[f.body:at])
                nth = next((n for n, (a, z) in enumerate(split_arguments(file.b, f.body + call.start(2)))
                            if re.fullmatch(CASTS + re.escape(p), file.b[a:z].strip())), None) if call else None
                if call and nth is not None and call[1] not in ("if", "while", "switch", "return"):
                    passes[f.name, i].add((call[1], nth))
                else:
                    found[f.name, i].add(None)
    for _ in range(4):
        for k, targets in passes.items():
            for t in targets:
                found[k] |= found.get(t, set())
    return {k: next(iter(v)) for k, v in found.items() if len(v) == 1 and None not in v
            and all(found.get(t) == v for t in passes.get(k, ()))}


# ── the original ──

@functools.cache
def asm_functions() -> dict[str, str]:
    """Name -> its assembly, from its label to its `thumb_func_end NAME` line (only some have a thumb_func_start)."""
    out = {}
    for f in sorted(ASM.glob("**/*.s")):
        text = f.read_text(errors="replace")
        label = {m[1]: m.start() for m in re.finditer(r"^(\w+)::?", text, re.M)}
        for m in re.finditer(r"^\s*(?:thumb|arm)_func_end (\w+)", text, re.M):
            if m[1] in label:
                out[m[1]] = text[label[m[1]]:m.start()]
    return out


def original_uses(part: str, field: str) -> bool:
    """Whether the original function names this field."""
    struct, _, name = field.partition(".")
    return re.search(rf"\bo\w*{struct}_{name}\b", asm_functions().get(part, "")) is not None


def original_tests_zero(part: str, field: str) -> bool:
    struct, _, name = field.partition(".")
    return re.search(rf"ldrb (r\d+), \[r\d+, ?#o\w*{struct}_{name}\]\s*\n\s*(?:tst \1, ?\1|cmp \1, ?#0(?:x0+)?\b)",
                     re.sub(r"[ \t]*//.*", "", asm_functions().get(part, ""))) is not None


# ── commands ──

def load(names: Iterable[str] = ()) -> list[File]:
    return [File(p.name, p.read_text(encoding="utf-8")) for p in cformat.game_files(names)]


GENERIC = set("CUR STATE STATES PHASE ACTION ANIM ANIMATION BATTLE OBJECT OBJ VALUE FLAG FLAGS ID THE OF TO AND FIELD INIT SET "
              "IS AFTER ON FOR IN AT NEXT SUB NUMBER INDEX OFFSET CODE KIND TYPE MODE STEP BYTE WORD".split())


def words(name: str) -> set[str]:
    """The words of a constant's name that say something: no digits, no word like STATE."""
    return {w for w in re.split(r"_|(?<=[a-z])(?=[A-Z])", re.sub(r"_(?:sub|battle|object|ai|battleObject)_?[a-z0-9].*$", "", name))
            if w.isalpha() and w.isupper() and w not in GENERIC and len(w) > 1}


def disagree(names: Iterable[str]) -> bool:
    """Whether no word is shared by at least half of NAMES (two or more). A measure, not a reading of what they mean."""
    names = list(names)
    n = Counter(w for x in names for w in words(x))
    return len(names) > 1 and (not n or max(n.values()) * 2 < len(names) or len(names) == 2 and max(n.values()) < 2)


def field_matches(key: str, wanted: Iterable[str]) -> bool:
    return any(key == w or "." not in w and key.partition(".")[2] == w for w in wanted)


def survey(files: list[File], fields: Iterable[str]) -> list[tuple[File, Use]]:
    bare = {f.rpartition(".")[2] for f in fields}
    args = field_parameters(files, bare)
    return [(f, u) for f in files for u in f.uses(bare, args) if field_matches(u.field, fields)]


def cmd_report(a: argparse.Namespace) -> int:
    fields = a.fields or PILOT
    found = survey(load(), fields)
    for want in fields:
        us = [u for _, u in found if field_matches(u.field, [want])]
        named = [u for u in us if not u.token[0].isdigit()]
        by: dict[int, Counter[str]] = defaultdict(Counter)
        for u in named:
            by[u.value][u.token] += 1
        many = [v for v in by if len(by[v]) > 1]
        bad = [v for v in many if disagree(by[v])]
        distinct = sum(len(c) for c in by.values())
        print(f"{want}: {len(us)} uses, {len(named)} of them named ({len({u.part for u in named})} "
              f"parts), {len(by)} values, {distinct} names, {len(many)} values with several names, {len(bad)} of these disagree")
        for v in sorted(by, key=lambda v: -sum(by[v].values()))[:a.values]:
            top = ", ".join(f"{n} {c}" for n, c in by[v].most_common(a.names))
            print(f"  {v:#6x} {sum(by[v].values()):5d} uses {len(by[v]):4d} names{' DISAGREE' if v in bad else ''}: {top}")
    return 0


@dataclasses.dataclass
class Edit:
    uses: list[tuple[Use, str]]     # a use and its shared name
    drop: list[Local]               # entries nothing uses any more
    left: list[tuple[str, str]]     # (name in part, why it stays)


def plan(file: File, shared: dict[str, dict[int, str]], args: dict[tuple[str, int], str]) -> Edit:
    edit = Edit([], [], [])
    uses = file.uses({f.partition(".")[2] for f in shared}, args)
    odd = {(u.part, u.field) for u in uses if u.field in shared and u.field not in OPEN and u.value and u.value not in shared[u.field]}
    for u in uses:
        name = shared.get(u.field, {}).get(u.value)
        if u.token[0].isdigit() or u.token == name:
            continue
        if u.field.startswith("?.") or not u.typed:
            if any(u.value in v for k, v in shared.items() if k.partition(".")[2] == u.field.partition(".")[2]):
                edit.left.append((f"{u.token} in {u.part}", "the object's type is not declared"))
        elif name is None:
            continue
        elif (u.part, u.field) in odd:
            edit.left.append((f"{u.token} in {u.part}", "the function uses other values of this field too"))
        elif u.field in GUARDED and not original_tests_zero(u.part, u.field):
            edit.left.append((f"{u.token} in {u.part}", "the original does not test the field for zero here"))
        elif not original_uses(u.part, u.field):
            edit.left.append((f"{u.token} in {u.part}", "the original does not name this field here"))
        else:
            edit.uses.append((u, name))
    gone = Counter(u.token for u, _ in edit.uses)
    for token, n in gone.items():
        x = file.locals.get(token)
        if x and len(re.findall(rf"\b{token}\b", file.b)) - 1 == n:
            edit.drop.append(x)
    return edit


def rewrite(file: File, edit: Edit) -> str:
    """The file's text with the shared names in and the unused entries out."""
    cuts = [(*u.span, name) for u, name in edit.uses]
    dropped = {x.span for x in edit.drop}
    for x in edit.drop:
        if x.kind == "define":
            cuts.append((file.b.rfind("\n", 0, x.span[0]) + 1, file.b.find("\n", x.span[1]) + 1, ""))
    for start, end in file.enums:
        inside = file.text[start:end]
        entries = list(re.finditer(r"([A-Za-z_]\w*)\s*(?:=[^,}]*)?(?:,|(?=\s*\}))", file.b[start:end][(o := file.b[start:end].index("{") + 1):]))
        mine = [(start + o + e.start(), e[1], "=" in e[0]) for e in entries]
        goes = [any(a == s[0] for s in dropped) for a, _, _ in mine]
        if not any(goes):
            continue
        if all(goes):
            cuts.append((*enum_with_comment(file.text, start, end), ""))
            continue
        for i, (a, name, _) in enumerate(mine):
            if not goes[i]:
                if i and goes[i - 1] and not mine[i][2]:          # its value came from the entry before it
                    cuts.append((a + len(name), a + len(name), f" = {file.locals[name].value}"))
                continue
            z = a + len(entries[i][0].rstrip())
            z = NOTES.match(file.text, z).end()                   # with the comments that start on its last line
            if re.match(r"\s*(?:/\*|\})", file.text[z:]):          # nothing below shares the comment above it
                above = re.search(r"\n[ \t]*/\*(?:(?!\*/).)*\*/[ \t]*(?=\n[ \t]*$)", file.text[start:a], re.S)
                a = start + above.start() + 1 if above else a
            cuts.append((a, z, ""))
    text = file.text
    for a, z, new in sorted(cuts, reverse=True):
        text = text[:a] + new + text[z:]
    return text


def enum_with_comment(text: str, start: int, end: int) -> tuple[int, int]:
    """The span of an enum that goes, with the one-line comment above it (a longer one may be about the function: it stays)."""
    above = re.search(r"(?:^|\n)([ \t]*/\*(?:(?!\*/)[^\n])*\*/[ \t]*\n)$", text[:start])
    if above and "──" not in above[1] and "generated wrapper" not in above[1] and not re.search(r"\(r\d|0x?80[0-9A-F]{5}", above[1]):
        start = above.start(1)
    while text[end:end + 1] == "\n":
        end += 1
    return start, end


def edits(files: list[File]) -> list[tuple[File, Edit]]:
    shared = shared_names(shared_enums())
    args = field_parameters(files, {f.partition(".")[2] for f in shared})
    return [(f, plan(f, shared, args)) for f in files]


def cmd_apply(a: argparse.Namespace) -> int:
    uses = entries = 0
    parts: set[str] = set()
    names: Counter[tuple[str, str]] = Counter()
    left: Counter[tuple[str, str]] = Counter()
    for file, e in edits(load()):
        uses += len(e.uses)
        entries += len(e.drop)
        parts |= {u.part for u, _ in e.uses}
        names.update((u.token, name) for u, name in e.uses)
        left.update(e.left)
        if e.uses and not a.dry:
            cformat.write(GAME / file.name, rewrite(file, e))
    if a.dry:
        for (old, new), n in names.most_common():
            print(f"  {old} -> {new} ({n})")
    for (what, why), n in sorted(left.items(), key=lambda x: (x[0][1], x[0][0])):
        print(f"  left: {what} ({n}): {why}")
    print(f"shared_enums: {uses} uses of {len(names)} names in {len(parts)} functions {'would get' if a.dry else 'got'} a shared name, "
          f"{entries} local entries removed, {sum(left.values())} uses left")
    return 0


def cmd_check(a: argparse.Namespace) -> int:
    wanted = {Path(n).name for n in a.files}
    bad = [(f, u, name) for f, e in edits(load()) if not wanted or f.name in wanted for u, name in e.uses]
    for f, u, name in bad:
        print(f"{f.name}:{f.text.count(chr(10), 0, u.span[0]) + 1}: {u.part}: `{u.token}` = {u.value:#x} on {u.field}: use `{name}`")
    print(f"shared_enums: {len(bad)} uses with another name for a shared value (tools/shared_enums.py apply)", file=sys.stderr)
    return 1 if bad else 0


def handler_tables(field: str) -> dict[str, list[str]]:
    """Label of each table the original indexes with a BattleObject field (`ldrb rX, [r5,#FIELD]; ldr rT, [rT,rX]`) -> its handlers."""
    lines, at = [], {}
    for f in sorted(ASM.glob("**/*.s")):
        for line in f.read_text(errors="replace").splitlines():
            line = line.split("//")[0].strip()
            if m := re.match(r"(\w+)::?", line):
                at[m[1]] = len(lines)
            lines.append(line)

    def words_at(label: str) -> list[str]:
        out: list[str] = []
        for line in lines[at[label]:at[label] + 80] if label in at else ():
            line = re.sub(r"^\w+::?\s*", "", line)
            if line and not line.startswith(".word"):
                break
            out += [w.strip() for w in line[5:].split(",")] if line else []
        return out
    out = {}
    for i, line in enumerate(lines):
        m = re.match(rf"ldrb (r\d+), \[r\d+, ?#oBattleObject_{field}\]", line)
        if m and re.search(rf"ldr r\d+, \[r\d+, ?{m[1]}\]", " ".join(lines[i + 1:i + 4])):
            for near in lines[max(0, i - 3):i + 3]:
                if t := re.match(r"ldr r\d+, =?([A-Za-z_]\w+)", near):
                    # the loaded word is the table's address; the table stands at its own label, mostly right behind
                    here = words_at(t[1])
                    table = words_at(here[0]) if here and here[0] in at else here
                    out[t[1]] = list(itertools.takewhile(lambda w: not words_at(w), table))      # a data label is no handler
                    break
    return out


def cmd_evidence(a: argparse.Namespace) -> int:
    del a
    asm = "\n".join(f.read_text(errors="replace") for f in sorted(ASM.glob("**/*.s")))
    for f in [p.partition(".")[2] for p in PILOT]:
        stores = Counter(re.findall(rf"^\s*mov (?:r\d+), #(\w+)[^\n]*\n\s*strh?b? r\d+, \[r\d+, ?#oBattleObject_{f}\]", asm, re.M))
        print(f"{f}: stored right after `mov`: " + (", ".join(f"{v} {n}" for v, n in stores.most_common(9)) or "none"))
        if f in STATE_FIELDS:
            tables = handler_tables(f)
            if tables:
                size = Counter(map(len, tables.values()))
                print(f"  {len(tables)} handler tables, by number of handlers: " + ", ".join(f"{k}: {n}" for k, n in sorted(size.items())))
    return 0


def cmd_count(a: argparse.Namespace) -> int:
    del a
    files = load()
    entries = sum(len(re.findall(r"[A-Za-z_]\w*\s*(?:=[^,}]*)?(?:,|(?=\s*\}))", f.b[s:e])) for f in files for s, e in f.enums)
    print(f"{sum(len(f.enums) for f in files)} anonymous enums, {entries} entries, "
          f"{sum(1 for f in files for x in f.locals.values() if x.kind == 'define')} local number macros, "
          f"{sum(f.text.count(chr(10)) for f in files)} lines")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("report")
    p.add_argument("fields", nargs="*")
    p.add_argument("--names", type=int, default=6, help="names shown per value")
    p.add_argument("--values", type=int, default=12, help="values shown per field")
    sub.add_parser("apply").add_argument("--dry", action="store_true")
    sub.add_parser("check").add_argument("files", nargs="*")
    sub.add_parser("evidence")
    sub.add_parser("count")
    a = ap.parse_args(argv)
    return {"report": cmd_report, "apply": cmd_apply, "check": cmd_check, "evidence": cmd_evidence, "count": cmd_count}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main())
