#!/usr/bin/env python3
"""Style rules for the C in cport/src/game (plan step 13): false comments, unused constants, names. Only new violations fail.

  tools/style_rules.py check [--game DIR]     exit 1 on a violation that tools/style_rules_baseline.tsv lacks (tools/gate.py)
  tools/style_rules.py report [RULE]          every violation, with the counts per rule
  tools/style_rules.py apply [RULE...]        repair what is mechanical, then lay the files out (tools/cformat.py)
  tools/style_rules.py baseline               record what is left as accepted; it may only shrink (see check)
  tools/style_rules.py --test                 its own tests

Rules (a violation is keyed by rule, part and word, so moved lines do not matter):
  claim     the comment above an adapter lists a result (`NAME(r5 = object) -> r1, r3`) that the adapter does not set.
            Not a violation: "r5 unchanged" (kept, preserved, untouched), which tools/abi/handed_back.py checks; "as left by the
            callee" when a callee may write the emulated register; an adapter that runs the lifted body (DONE).
            apply corrects the list and never the code. A register that the original changes and a caller reads
            (tools/contract_outputs.py) is not taken out: that may be a defect of the code, and apply prints it.
  unused    an enum entry or #define that nothing in its file uses. A complete set stays: 3 or more constants with one name
            prefix, whose values have one step (0, 4, 8) or are single bits, at least half of them used. It describes the values of
            a field or the entries of a table. A constant that a comment elsewhere names stays too.
  stale     a comment names a function by a name that bn6f no longer has; apply writes the present one (same address in the name, or
            `previous_names` in symbols/db). Also `name:` or `name` in quotes above a typed function where no code has that name.
  number    a comment says that the interface passes an address as a number, and the function takes no such number
  step      "hit element" or "attack element" for AIAttackVars byte 0 or 1, which are the attack step and its initialized flag
            (symbols/db/oAIAttackVars_HitElement.yaml). HitElementFlags is a real element and keeps its name.
  name      a constant or a type that starts with a small letter (bn6f's offsets, oStruct_Field, are fine). Measured 2026-12-31: 99%
            do not. No rule for functions (snake_case, but 1% repeat bn6f's camelCase name, which is no fault) and none for locals and
            parameters (snake_case only 2 to 1 over camelCase): these would only make noise.
  length    a new typed function of more than LONG lines: a warning, never a failure (1 in 1,000 is longer).
"""
from __future__ import annotations

import argparse
import bisect
import functools
import re
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/abi")]
import cformat  # noqa: E402

GAME = ROOT / "cport/src/game"
BASELINE = ROOT / "tools/style_rules_baseline.tsv"
RULES = ("claim", "unused", "stale", "number", "step", "name", "length")
LONG = 128

WORD = re.compile(r"[A-Za-z_]\w*")
PART = re.compile(r"^/\* ── (\w+) ── \*/$", re.M)
FUNCTION = re.compile(r"^((?:static |inline )*)([A-Za-z_][\w ]*?[ *]+)(\w+)\(([^;{}]*?)\) \{ *\n(.*?)^\}", re.M | re.S)
REGISTER_WRITE = re.compile(r"\bR(1[0-2]|\d)\s*(?:[-+|&^*]|<<|>>)?=(?!=)|&\s*R(1[0-2]|\d)\b|\bR(1[0-2]|\d)(?:\+\+|--)")
FLAG_WRITE = re.compile(r"\bSET_FLAGS\w*|\bcpu\s*\.\s*(?:nz|n|z|c|v)\w*\s*=|&\s*cpu\b")
UNKNOWN_WRITER = re.compile(r"\bGUEST_CALL|\brun\(|\bdispatch\(|\bjump_to\(|\bswi_call\(|\bcpu\s*=|\(\*\w+\)\(")
ALL = frozenset({*(f"r{i}" for i in range(13)), "flags"})


@dataclass(frozen=True)
class Hit:
    rule: str
    part: str
    word: str
    line: int
    why: str

    @property
    def key(self) -> tuple[str, str, str]:
        return self.rule, self.part, self.word


LITERAL = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'', re.S)
NOT_NEWLINE = re.compile(r"[^\n]")


def blank(text: str) -> tuple[str, list[tuple[int, int, str]]]:
    """TEXT with comments and the insides of literals as spaces (offsets kept), and the comments: (start, end, text)."""
    comments = []

    def spaces(m: re.Match) -> str:
        if m[0][0] == "/":
            comments.append((m.start(), m.end(), m[0]))
            return NOT_NEWLINE.sub(" ", m[0])
        return m[0][0] + " " * (len(m[0]) - 2) + m[0][0]
    return LITERAL.sub(spaces, text), comments


class Source:
    """One file: its text, the text without comments, the comments, the parts and the functions."""

    def __init__(self, path: Path, text: str) -> None:
        self.path, self.text = path, text
        self.code, self.comments = blank(text)
        self.marks = [(m.start(), m[1]) for m in PART.finditer(text)]
        self.starts = [a for a, _ in self.marks]
        self.functions = [(m.start(), m.end(), m[2].strip(), m[3], m[4], m[5]) for m in FUNCTION.finditer(self.code)]
        self.newlines = [i for i, c in enumerate(text) if c == "\n"]

    def part(self, at: int) -> str:
        i = bisect.bisect_right(self.starts, at) - 1
        return self.marks[i][1] if i >= 0 else self.path.name

    def span(self, at: int) -> tuple[int, int]:
        i = bisect.bisect_right(self.starts, at) - 1
        return self.starts[i] if i >= 0 else 0, self.starts[i + 1] if i + 1 < len(self.starts) else len(self.text)

    def line(self, at: int) -> int:
        return bisect.bisect_left(self.newlines, at) + 1


# ── claim ──

ITEM = re.compile(r"(?:\b(?:and|or)\s+|&\s*)?(?:\b[rR](?P<a>1[0-2]|\d)\b(?:\s*(?:-|\.\.|to)\s*[rR](?P<b>1[0-2]|\d)\b)?"
                  r"|\b(?P<f>flags|nz|NZ|N/Z|[nzcvNZCV](?![\w'])(?!/[^nzcvNZCV]))|\b(?P<lr>lr)\b)")
SEPARATOR = re.compile(r"(?:^|[,/]|\band|&|[\w)])\s*$")
VERB = re.compile(r"(?:\s*(?:/|,|and)\s*[rR]\d+)*\s+(?:are|is|was|were|stays?|keeps?|comes?|ends?|holds?|has|have|goes|go)\b")
KEPT = re.compile(r"unchang|preserv|untouch|\bkept\b|\bkeeps?\b|restor|left alone|surviv|as (?:it was|they were|(?:on|at) entry)|not changed|pass(?:es|ed) through", re.I)
LEFT = re.compile(r"\bleft|\bleaves?\b|\bleaving|callee|leftover|clobber|scratch|\bfrom\b", re.I)


@dataclass
class Item:
    names: list[str]
    start: int          # offsets in the raw comment
    end: int
    head: int           # where its description starts
    said: str           # what the list says about it


def flatten(comment: str) -> tuple[str, list[int]]:
    """The words of a comment on one line, and the raw offset of each character."""
    out, where, i = [], [], 2
    end = len(comment) - 2
    while i < end:
        m = re.compile(r"\s*\n[ \t]*\*?[ \t]*|[ \t]+").match(comment, i, end)
        if m:
            out.append(" ")
            where.append(i)
            i = m.end()
        else:
            out.append(comment[i])
            where.append(i)
            i += 1
    return "".join(out), [*where, end]


def claims(comment: str) -> tuple[int, int, list[Item]] | None:
    """(offset of the arrow, end of the list, the items) of the first `-> r0, r1 = x, flags` in COMMENT."""
    flat, where = flatten(comment)
    arrow = re.search(r"\s*->\s*(?=[rR]\d|flags|nz\b|[cv]\b|lr\b)", flat)
    if not arrow:
        return None
    stop, depth = len(flat), 0
    for i in range(arrow.end(), len(flat)):
        depth += (flat[i] in "([") - (flat[i] in ")]")
        if depth < 0 or (depth == 0 and (flat[i] == ";" or (flat[i] in ".:" and flat[i + 1:i + 2] in (" ", "")) or flat.startswith("->", i))):
            stop = i
            break
    while flat[stop - 1] == " ":
        stop -= 1
    found, depth, i = [], 0, arrow.end()
    while i < stop:
        m = ITEM.match(flat, i) if depth == 0 else None
        before = flat[arrow.end():i].rstrip()
        bare = found and not flat[found[-1][0].end():i].strip()
        if m and (not before or before[-1] in ",/&" or bare or re.search(r"\band$", before)):
            found.append((m, i))
            i = m.end()
            continue
        depth += (flat[i] in "([") - (flat[i] in ")]")
        i += 1
    for n, (m, _) in enumerate(found):       # `lr` at the end of a line, then `r4-r7 are saved`: a sentence of its own
        if n and VERB.match(flat, m.end()):
            stop = found[n][1]
            while flat[stop - 1] == " ":
                stop -= 1
            del found[n:]
            break
    items = []
    for n, (m, at) in enumerate(found):
        end = found[n + 1][1] if n + 1 < len(found) else stop
        if m["a"]:
            names = [f"r{r}" for r in range(int(m["a"]), int(m["b"] or m["a"]) + 1)]
        else:
            names = ["lr" if m["lr"] else "flags"]
        items.append(Item(names, where[at], where[end], where[m.end()], flat[m.end():stop]))
    return where[arrow.start()], where[stop], items


class Writers:
    """What the functions of the port write into the emulated registers."""

    def __init__(self, sources: list[Source]) -> None:
        self.defs = defaultdict(list)
        self.own, self.calls = {}, {}
        for s in sources:
            for start, _, kind, name, _, body in s.functions:
                key = (s.part(start), name)
                self.own[key] = self.written(body)
                self.calls[key] = set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", body)) - {name}
                if kind != "Next":
                    self.defs[name].append(key)
        self.deep = {k: set(v) for k, v in self.own.items()}
        users = defaultdict(set)
        for k in self.calls:
            for t in self.targets(k):
                users[t].add(k)
        todo = set(self.deep)
        while todo:
            t = todo.pop()
            for k in users[t]:
                if self.deep[t] - self.deep[k]:
                    self.deep[k] |= self.deep[t]
                    todo.add(k)

    @staticmethod
    def written(body: str) -> set[str]:
        if UNKNOWN_WRITER.search(body):
            return set(ALL)
        out = {f"r{next(x for x in m.groups() if x)}" for m in REGISTER_WRITE.finditer(body)}
        return out | ({"flags"} if FLAG_WRITE.search(body) else set())

    def targets(self, key: tuple[str, str]) -> set[tuple[str, str]]:
        out = set()
        for name in self.calls[key]:
            found = self.defs.get(name, [])
            out |= {k for k in found if k[0] == key[0]} or set(found[:1])
        return out

    def adapter(self, part: str, name: str) -> set[str]:
        """What an adapter writes itself, or through the helpers of its own part."""
        seen, todo, out = set(), [(part, name)], set()
        while todo:
            k = todo.pop()
            if k in seen:
                continue
            seen.add(k)
            out |= self.own[k]
            todo += [t for t in self.targets(k) if t[0] == part]
        return out


def false_claims(s: Source, w: Writers):
    """(hit, comment start, comment, list, item, name) for each result that an adapter does not set."""
    ends = {}
    for a, b, text in s.comments:
        ends[b] = (a, text)
    for start, _, kind, name, _, body in s.functions:
        at = start
        while at and s.text[at - 1].isspace():
            at -= 1
        if kind != "Next" or at not in ends or PART.match(ends[at][1]):
            continue
        a, text = ends[at]
        tails = re.findall(r"\breturn\b[^;]*;|\bRETURN_\w+\(", body)
        if "DONE" in body or "RETURN_POP_FRAME" in body or any(t.startswith("return") for t in tails):
            continue
        listed = claims(text)
        if not listed:
            continue
        part = s.part(start)
        own, deep = w.adapter(part, name), w.deep[part, name]
        for item in listed[2]:
            for r in item.names:
                if r in own or KEPT.search(item.said) or (LEFT.search(item.said) and r in deep):
                    continue
                why = f"the comment of {name} claims the result {r}, which the adapter does not set"
                yield Hit("claim", part, f"{name}:{r}", s.line(a), why), a, text, listed, item, r


def without(text: str, listed: tuple[int, int, list[Item]], drop: set[str]) -> str:
    """The comment TEXT with the results DROP taken out of its list."""
    arrow, stop, items = listed
    kept = []
    for it in items:
        names = [n for n in it.names if n not in drop]
        if not names:
            continue
        raw = text[it.start:it.head]
        head = raw if len(names) == len(it.names) else ", ".join(names)
        kept.append(re.sub(r"^(?:and|or|&)\s+", "", head) + re.sub(r"(?:\s|\*(?!/)|,|\band\b|/|&)*$", "", text[it.head:it.end]))
    return text[:arrow] + (" -> " + ", ".join(kept) if kept else "") + text[stop:]


# ── unused ──

ENUM = re.compile(r"^[ \t]*enum\s*\{([^{}]*)\}\s*;[ \t]*\n?", re.M)
DEFINES = re.compile(r"(?:^[ \t]*#[ \t]*define[ \t]+[A-Za-z_]\w*[ \t]+[^\n]*\n)+", re.M)
DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(?=[ \t(\n])((?:[^\\\n]|\\.|\\\n)*)\n", re.M)
ENTRY = re.compile(r"([A-Za-z_]\w*)\s*(?:=([^,]*))?(,|$)")


@functools.cache
def header_words() -> frozenset[str]:
    """What the headers name: they use constants and types of the game files."""
    return frozenset(w for p in (ROOT / "cport/include").glob("*.h") for w in WORD.findall(blank(p.read_text(errors="replace"))[0]))


def number(value: str | None) -> int | None:
    m = re.fullmatch(r"\s*\(?\s*(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*\)?\s*", value or "")
    return int(m[1], 0) if m else None


def complete(entries: list[tuple[str, int | None]], used: set[str]) -> bool:
    """A set that describes the values of a field or the entries of a table (see the docstring)."""
    if len(entries) < 3 or any(v is None for _, v in entries) or sum(n in used for n, _ in entries) * 2 < len(entries):
        return False
    if len({n.split("_")[0] for n, _ in entries}) > 1:
        return False
    values = sorted({v for _, v in entries})
    return len(values) == len(entries) and (len({b - a for a, b in zip(values, values[1:])}) == 1 or all(v and v & (v - 1) == 0 for v in values))


def groups(s: Source):
    """Every set of constants: [(name, value text, start, end)]."""
    for m in ENUM.finditer(s.code):
        yield [(e[1], e[2], m.start(1) + e.start(), m.start(1) + e.end()) for e in ENTRY.finditer(m[1])], m
    run: list = []
    for m in DEFINE.finditer(s.code):
        if run and s.code[run[-1][3]:m.start()].strip(" \t") != "":
            yield run, None
            run = []
        run.append((m[1], m[2], m.start(), m.end()))
    if run:
        yield run, None


def unused(s: Source):
    """(hit, start, end, enum match, is the value of the next entry implied) for each constant that nothing uses."""
    count = Counter(WORD.findall(s.code))
    spoken = Counter(w for _, _, c in s.comments for w in WORD.findall(c))
    for entries, enum in groups(s):
        used = {n for n, _, _, _ in entries if count[n] > 1 or n in header_words()}
        if len(used) == len(entries):
            continue
        implied = enum is not None and any(v is None for _, v, _, _ in entries[1:])
        if complete([(n, number(v)) for n, v, _, _ in entries], used):
            continue
        for n, _, a, b in entries:
            if n not in used and not spoken[n] and not n.startswith("_"):
                yield Hit("unused", s.part(a), n, s.line(a), f"the constant {n} is never used"), a, b, enum, implied


def cut(s: Source, holes: list[tuple[int, int]]) -> str:
    """The text without the constants at HOLES, their own comments, and headings that then head nothing."""
    text = s.text
    remove = []
    comment_at = {a: b for a, b, _ in s.comments}
    for a, b in holes:
        k = bisect.bisect_left(s.comments, (b,)) - 1
        if k >= 0 and s.comments[k][0] >= a and s.comments[k][1] > b:      # a #define whose comment goes on in the next line
            nl = text.find("\n", s.comments[k][1])
            b = nl + 1 if nl >= 0 else len(text)
        a = text.rfind("\n", 0, a) + 1 if not text[text.rfind("\n", 0, a) + 1:a].strip() else a
        i = b
        while True:          # the comment behind the constant, on its line
            m = re.compile(r"[ \t]*").match(text, i)
            if m.end() in comment_at:
                i = comment_at[m.end()]
            else:
                break
        nl = re.compile(r"[ \t]*\n").match(text, i)
        i = nl.end() if nl and text[b - 1] != "\n" and (a == 0 or text[a - 1] == "\n") else i
        remove.append((a, i))
    remove.sort()
    merged: list[list[int]] = []
    for a, b in remove:
        if merged and a <= merged[-1][1]:
            merged[-1][1] = max(b, merged[-1][1])
        else:
            merged.append([a, b])
    ends = {b: a for a, b, _ in s.comments}
    for hole in merged:      # a heading directly above, when a blank line, another heading or the end of the set follows
        a, b = hole
        follows = text[b:b + 200].lstrip(" \t")
        if not (follows.startswith(("\n", "/*", "}")) or not follows):
            continue
        at = len(text[:a].rstrip())
        if at in ends and text[at:a].count("\n") == 1 and not PART.match(text[ends[at]:at]):
            line = text.rfind("\n", 0, ends[at]) + 1
            if not text[line:ends[at]].strip():
                hole[0] = line
    out, last = [], 0
    for a, b in merged:
        out.append(text[last:a])
        last = max(last, b)
    return re.sub(r"\n{3,}", "\n\n", "".join(out) + text[last:])


# ── stale, number ──

FUNCTION_NAME = re.compile(r"\b(?:sub_0?8[0-9A-Fa-f]{6}|[A-Za-z]\w*_8[0-9A-Fa-f]{6})\b")
IDENTIFIER = re.compile(r"[a-z]+[a-z0-9]*(?:_[A-Za-z0-9]+)+|[a-z]+[0-9]*(?:[A-Z][a-z0-9]+)+")
AS_NUMBER = re.compile(r"[^.;*]*(?:\bas an? (?:plain |raw )?(?:number|u32(?: address)?)\b|\bpasses a number\b|\bas a (?:plain )?u32 address)[^.;*]*[.;]?", re.I)


class Names:
    """The names that exist, and the present name of a renamed function."""

    def __init__(self, sources: list[Source]) -> None:
        self.known: set[str] = set()
        for s in sources:
            self.known |= set(WORD.findall(s.code)) | {p for _, p in s.marks}
        headers = [p for d in ("cport/include", "cport/include/gen", "cport/src/runtime", "cport/src/gba") for p in (ROOT / d).glob("*.[chsS]")]
        headers += (ROOT / "bn6f").rglob("*.inc")
        for p in headers:
            self.known |= set(WORD.findall(p.read_text(errors="replace")))
        symbols = (ROOT / "cport/include/bn6f_syms.h").read_text() + (ROOT / "cport/include/lifted.h").read_text()
        self.functions = set(re.findall(r"^Next (\w+)\(void\);", symbols, re.M))
        by_address = defaultdict(set)
        for n in self.functions:
            m = re.search(r"_(8[0-9A-Fa-f]{6})$", n)
            if m:
                by_address[m[1].upper()].add(n)
        self.by_address = {a: next(iter(n)) for a, n in by_address.items() if len(n) == 1}

    @functools.cached_property
    def previous(self) -> dict[str, str]:
        """old name -> the entry of symbols/db that lists it"""
        out = defaultdict(set)
        for p in (ROOT / "symbols/db").glob("*.yaml"):
            m = re.search(r"^previous_names:\n((?:- .*\n)+)", p.read_text(), re.M)
            for old in m[1].splitlines() if m else ():
                out[old[2:].strip("'\" ")].add(p.stem)
        return {old: next(iter(new)) for old, new in out.items() if len(new) == 1}

    def present(self, old: str) -> str | None:
        new = self.previous.get(old) or self.by_address.get(old[-7:].upper())
        return new if new in self.functions else None


def stale(s: Source, names: Names):
    """(hit, start, end, the present name or None)"""
    heads = {a: params for a, _, kind, _, params, _ in s.functions if kind != "Next"}
    for a, b, text in s.comments:
        for m in FUNCTION_NAME.finditer(text):
            if m[0] in names.known or re.match(r"(?:asm|dat|data)\d", m[0]) or text[:m.start()].endswith(("Proposed name: ", "formerly ", "was ")):
                continue
            new = names.present(m[0])
            if new:
                yield Hit("stale", s.part(a), m[0], s.line(a), f"a comment names {m[0]}, now {new}"), a + m.start(), a + m.end(), new
        following = b + len(s.text[b:b + 9]) - len(s.text[b:b + 9].lstrip())
        if following in heads:
            for m in re.finditer(r"`(\w+)`|\b(\w+)(?=\s?[:=] )", text):
                w = m[1] or m[2]
                if IDENTIFIER.fullmatch(w) and w not in names.known and not FUNCTION_NAME.fullmatch(w):
                    yield Hit("stale", s.part(a), w, s.line(a), f"a comment describes {w}, which no code has"), a + m.start(), a + m.end(), None


def numbers(s: Source):
    """(hit, start, end) of a sentence about an address passed as a number where the function takes and converts none."""
    for a, b, text in s.comments:
        m = AS_NUMBER.search(text) if "number" in text or "u32" in text else None
        if not m or not re.search(r"interface|signature|callers?|passes|takes", m[0]):
            continue
        near = next((f for f in s.functions if f[0] <= a < f[1]), None) or next((f for f in s.functions if f[0] >= b), None)
        if near and near[2] != "Next" and not re.search(r"\bu32 \w+|\buintptr_t \w+", near[4]) and not re.search(r"\([A-Za-z]\w* \*+\)\s*\(?\s*(?:uintptr_t\))?\w", near[5]):
            yield Hit("number", s.part(a), near[3], s.line(a), f"the comment says {near[3]} is handed an address as a number; it takes ({near[4][:60]})"), a, b


def told(text: str) -> str:
    """The comment TEXT without its sentences about the number and its conversion; empty when nothing else is said."""
    sentences = re.split(r"(?<=[.;])(?=\s)", text[2:-2])
    kept = [x for x in sentences if not re.search(r"\bas an? (?:plain |raw )?(?:number|u32)\b|\bpasses a number\b|\bto-pointer\b|\bconver(?:t|sion)|\bcasts?\b", x)]
    left = "".join(kept)
    return "/*" + left.rstrip(" *\n") + " */" if re.search(r"\w", left) else ""


# ── step ──

HIT = re.compile(r"(?P<w>hit(?P<s>[ _]?)element)(?!s?[ _]?flags)", re.I)
ATTACK = re.compile(r"(?P<w>attack(?P<s>[ _]?)element)(?!s?[ _]?flags)", re.I)
FLAG_TALK = re.compile(r"(?<![\w-])((?:the|its) )attack element(?= (?:is|was) (?:still |already |not )?(?:un)?(?:set|0|zero|clear(?:ed)?|nonzero|non-zero)\b)"
                       r"|(?<=clears )((?:the|its) )attack element\b|(?<=clear )((?:the|its) )attack element\b", re.I)


def step_word(m: re.Match) -> str:
    w, sep = m["w"], m["s"]
    if w.isupper():
        return f"ATTACK{sep}STEP"
    first = "Attack" if w[0].isupper() else "attack"
    return first + sep + ("Step" if not sep and w[-7] == "E" else "step")


def steps(s: Source, protected: re.Pattern):
    """(hit, start, end, new word or None) for the attack step under the name of an element."""
    for i, (start, part) in enumerate(s.marks):
        end = s.starts[i + 1] if i + 1 < len(s.starts) else len(s.text)
        code = s.code[start:end]
        step = re.search(r"\b(?:AttackStep|StepAndInitFlag|StepAndInitFlags)\b|\boAIAttackVars_HitElement\b", code)
        flag = re.search(r"\bStepInitialized\b|\boAIAttackVars_AttackElement\b", code)
        if not step and not flag:
            continue
        element = re.search(r"(?:->|\.)(?:\w*Element|HitElementFlags)\b", code)
        spans = [(m.start(), m.end()) for m in protected.finditer(s.text, start, end)]
        for pattern in (HIT, ATTACK):
            for m in pattern.finditer(s.text, start, end):
                if any(a <= m.start() < b for a, b in spans):
                    continue
                in_code = s.code[m.start()] != " "
                new = step_word(m)
                if element or not step or (pattern is ATTACK and flag and not in_code):
                    new = None
                yield Hit("step", part, m["w"], s.line(m.start()), f"`{m['w']}` is the attack step or its initialized flag"), m.start("w"), m.end("w"), new


# ── name, length ──

def shape(s: Source):
    for a, _, kind, name, _, body in s.functions:
        if kind == "Next":
            continue
        n = body.count("\n")
        if n > LONG:
            yield Hit("length", s.part(a), name, s.line(a), f"{name} has {n} lines (more than {LONG}): split it where it does several things")
    for entries, _ in groups(s):
        for n, _, a, _ in entries:
            if not re.match(r"[A-Z_]|o[A-Z]", n) and s.code[a:a + 80].find("(") != s.code[a:a + 80].find(n) + len(n):
                yield Hit("name", s.part(a), n, s.line(a), f"the constant {n} starts with a small letter")
    for m in re.finditer(r"^\}[^;\n]*?\b(\w+);", s.code, re.M):
        if re.match(r"[a-z]", m[1]) and not m[1].startswith("call_") and "typedef" in s.code[max(0, s.code.rfind("\n}", 0, m.start())):m.start()]:
            yield Hit("name", s.part(m.start()), m[1], s.line(m.start()), f"the type {m[1]} starts with a small letter")


# ── all rules ──

def load(game: Path) -> list[Source]:
    return [Source(p, p.read_text()) for p in sorted(game.rglob("*.c"))]


def protected_names(names: Names) -> re.Pattern:
    """bn6f's own names that hold the word: the port repeats them until bn6f renames them."""
    own = sorted((n for n in names.functions | {w for w in names.known if w.startswith("oAIAttackVars_")}
                  if HIT.search(n) or ATTACK.search(n)), key=len, reverse=True)
    return re.compile("|".join(map(re.escape, own)) or r"(?!)")


def violations(sources: list[Source], rules=RULES) -> list[Hit]:
    names, writers, out = Names(sources), Writers(sources), []
    protected = protected_names(names)
    for s in sources:
        found = {"claim": lambda: (x[0] for x in false_claims(s, writers)), "unused": lambda: (x[0] for x in unused(s)),
                 "stale": lambda: (x[0] for x in stale(s, names)), "number": lambda: (x[0] for x in numbers(s)),
                 "step": lambda: (x[0] for x in steps(s, protected)), "name": lambda: shape(s)}
        for rule, run in found.items():
            if rule in rules or (rule == "name" and "length" in rules):
                out += [h for h in run() if h.rule in rules]
    return out


def read_baseline(path: Path = BASELINE) -> Counter:
    lines = path.read_text().splitlines() if path.exists() else []
    rows = [line.split("\t") for line in lines if line and not line.startswith("#")]
    return Counter({(r, p, w): int(n) for r, p, w, n in rows})


def new_ones(found: list[Hit], accepted: Counter) -> list[Hit]:
    seen, out = Counter(), []
    for h in found:
        seen[h.key] += 1
        if seen[h.key] > accepted[h.key]:
            out.append(h)
    return out


def write_baseline(found: list[Hit]) -> None:
    rows = Counter(h.key for h in found)
    head = "# Accepted violations of tools/style_rules.py: rule, part, word, count. Written by `tools/style_rules.py baseline`.\n"
    BASELINE.write_text(head + "".join("\t".join((*k, str(n))) + "\n" for k, n in sorted(rows.items())))


def splice(text: str, edits: list[tuple[int, int, str]]) -> str:
    out, last = [], 0
    for a, b, new in sorted(set(edits)):
        if a < last:
            continue
        out += [text[last:a], new]
        last = b
    return "".join(out) + text[last:]


def apply(rules: list[str]) -> None:
    sources = load(GAME)
    before = {s.path: s.text for s in sources}
    done: Counter = Counter()

    def replace(changed: dict[Path, str]) -> None:
        nonlocal sources
        sources = [Source(s.path, changed.get(s.path, s.text)) for s in sources]
    if "claim" in rules:
        import contract_outputs
        read = contract_outputs.all_real_outputs()
        writers, changed = Writers(sources), {}
        for s in sources:
            comments: dict = {}
            for hit, a, text, listed, _, r in false_claims(s, writers):
                name = hit.word.split(":")[0]
                really = read.get(name)
                wanted = {"nz", "c", "v"} if r == "flags" else {r}
                if really and wanted & set(really):
                    print(f"look: {name} does not set {r}, but a caller reads it (tools/contract_outputs.py show {name})")
                    continue
                comments.setdefault(a, (text, listed, set()))[2].add(r)
                done["claim"] += 1
            changed[s.path] = splice(s.text, [(a, a + len(t), without(t, li, drop)) for a, (t, li, drop) in comments.items()])
        replace(changed)
    if "number" in rules:
        changed = {}
        for s in sources:
            edits = []
            for _, a, b in numbers(s):
                new, line = told(s.text[a:b]), s.text.rfind("\n", 0, a) + 1
                own_line = not new and not s.text[line:a].strip() and s.text[b:b + 1] == "\n"
                edits.append((line, b + 1, "") if own_line else (a, b, new))
            done["number"] += len(edits)
            changed[s.path] = splice(s.text, edits)
        replace(changed)
    names = Names(sources)
    if "stale" in rules:
        changed = {}
        for s in sources:
            edits = [(a, b, new) for _, a, b, new in stale(s, names) if new]
            done["stale"] += len(edits)
            changed[s.path] = splice(s.text, edits)
        replace(changed)
    if "step" in rules:
        protected, changed = protected_names(names), {}
        functions = {f[3] for s in sources for f in s.functions}
        everywhere: dict[str, str] = {}      # a function or a type: in every file. A constant: in its file. A local: in its part.
        in_file: dict[Path, dict[str, str]] = defaultdict(dict)
        all_words = {w for s in sources for w in WORD.findall(s.code)}
        members = {w for s in sources for w in re.findall(r"(?:\.|->)([a-z]\w*)", s.code)}
        for s in sources:
            edits, words = [], set(WORD.findall(s.code))
            for hit, a, b, new in steps(s, protected):
                if not new:
                    continue
                if s.code[a] == " ":
                    again = re.compile(r"\s+step\b").match(s.text, b)      # "the hit element step"
                    edits.append((a, again.end() if again else b, new))
                    continue
                start, end = s.span(a)
                m = next(m for m in WORD.finditer(s.text, max(start, a - 200)) if m.end() >= b)
                old = m[0]
                word = re.sub(r"(?i)(attack_?step)_?steps?(?![a-z])", r"\1", old[:a - m.start()] + new + old[b - m.start():])
                shared = old in functions or old[0].isupper() and not old.isupper() and re.search(rf"\}} (?:__attribute__\S+ )?{old};", s.code)
                taken = all_words if shared else words if old[0].isupper() else set(WORD.findall(s.code[start:end])) | functions
                member = old in members or old in header_words()
                if any(new == word and was != old for was, new in (*everywhere.items(), *in_file[s.path].items())):
                    taken = {word}          # another name has become this one
                if word in taken or member:
                    print(f"look: {'a member or a name of a header' if member else word + ' exists already'}: {old} stays ({hit.part})")
                elif shared:
                    everywhere[old] = word
                elif old[0].isupper():
                    in_file[s.path][old] = word
                else:
                    edits.append((m.start(), m.end(), word))
            done["step"] += len(set(edits))
            changed[s.path] = splice(s.text, edits)
        for path, text in changed.items():
            new_words = everywhere | in_file[path]
            if new_words:
                changed[path] = WORD.sub(lambda m, table=new_words: table.get(m[0], m[0]), text)
        replace(changed)
        changed = {}
        for s in sources:
            edits = [(m.start(), m.end(), (m[1] or m[2] or m[3]) + "step-initialized flag") for a, b, _ in s.comments
                     if re.search(r"\bStepInitialized\b|\bStepAndInitFlag", s.code[slice(*s.span(a))]) for m in FLAG_TALK.finditer(s.text, a, b)]
            done["step"] += len(edits)
            changed[s.path] = splice(s.text, edits)
        replace(changed)
    while "unused" in rules:             # a constant that only an unused one names is unused in the next round
        changed = {}
        for s in sources:
            holes, enums = [], defaultdict(list)
            for _, a, b, enum, implied in unused(s):
                if enum is None:
                    holes.append((a, b))
                elif not implied:
                    enums[enum.span()].append((a, b))
            for (a, b), some in enums.items():
                inside = s.code[s.code.index("{", a) + 1:s.code.rindex("}", a, b)]
                holes += [(a, b)] if len(some) == sum(1 for _ in ENTRY.finditer(inside)) else some
            if holes:
                done["unused"] += len(holes)
                changed[s.path] = cut(s, holes)
        if not changed:
            break
        replace(changed)
    todo = {s.path: s.text for s in sources if s.text != before[s.path]}
    for path, text in todo.items():
        cformat.write(path, text)
    print(f"{len(todo)} files changed; repairs: {dict(done)}")


# ── tests ──

def self_test() -> int:
    failed = 0

    def expect(what: str, got, want) -> None:
        nonlocal failed
        if got != want:
            failed += 1
            print(f"FAIL {what}: {got!r}, not {want!r}")

    def source(text: str) -> Source:
        return Source(Path("x.c"), "/* ── f ── */\n" + text)

    def claim(comment: str, body: str) -> str:
        s = source(f"{comment}\nNext f(void) {{\n    {body}\n    RETURN_TO_CALLER();\n}}\n")
        rows = list(false_claims(s, Writers([s])))
        return without(rows[0][2], rows[0][3], {r[5] for r in rows}) if rows else comment
    for what, comment, body, want in (
            ("one of two", "/* f(r5 = object) -> r1, r3 */", "R3 = f_typed(R5);", "/* f(r5 = object) -> r3 */"),
            ("none left", "/* f(r5 = object) -> r5 */", "f_typed(R5);", "/* f(r5 = object) */"),
            ("true", "/* f() -> r0 = x, r1, flags */", "R0 = 1; R1 = 2; SET_FLAGS_NZ(1);", "/* f() -> r0 = x, r1, flags */"),
            ("unchanged", "/* f(r5) -> r5 unchanged */", "f_typed(R5);", "/* f(r5) -> r5 unchanged */"),
            ("description stays", "/* f() -> r0 = a, r1 = the rest (see r2, r3). More. */", "R1 = 1;", "/* f() -> r1 = the rest (see r2, r3). More. */"),
            ("range", "/* f() -> r0-r2 */", "R1 = 1;", "/* f() -> r1 */"),
            ("spaces", "/* f() -> r0 r1 r3 */", "R1 = 1; R3 = 1;", "/* f() -> r1, r3 */"),
            ("lifted body", "/* f() -> r0, r1 */", "return DONE;", "/* f() -> r0, r1 */"),
            ("a sentence behind", "/* f() -> r0 r1 lr\n * r4-r7 are saved. */", "R0 = 1;", "/* f() -> r0\n * r4-r7 are saved. */"),
            ("by pointer", "/* f() -> r2 */", "f_typed(&R2);", "/* f() -> r2 */")):
        expect(f"claim, {what}", claim(comment, body), want)

    def constants(text: str) -> list[str]:
        return [x[0].word for x in unused(source(text))]
    expect("unused entry", constants("enum { A = 2, B = 9 };\nint x = A;\n"), ["B"])
    expect("complete set", constants("enum { S_A = 0, S_B = 4, S_C = 8 };\nint x = S_A + S_B;\n"), [])
    expect("named in a comment", constants("enum { A = 2, B = 9 };\n/* B is not needed */\nint x = A;\n"), [])
    expect("define", constants("#define A 1\n#define B 2\nint x = A;\n"), ["B"])
    s = source("enum {\n    A = 2, /* a */\n    /* of b */\n    B = 9 /* b */\n};\nint x = A;\n")
    expect("cut", cut(s, [(x[1], x[2]) for x in unused(s)]), "/* ── f ── */\nenum {\n    A = 2, /* a */\n};\nint x = A;\n")
    s = source("#define A 1 /* a\n * more */\n#define B 2\nint x = B;\n")
    expect("cut, a long comment", cut(s, [(x[1], x[2]) for x in unused(s)]), "/* ── f ── */\n#define B 2\nint x = B;\n")
    s = source("void f(AIAttackVars *v) {\n    v->AttackStep = HIT_ELEMENT_NEXT; /* the hit element */\n}\n")
    expect("step", [x[3] for x in steps(s, re.compile("(?!)"))], ["ATTACK_STEP", "attack step"])
    s = source("void f(AIAttackVars *v) {\n    v->AttackStep = v->HitElementFlags; /* the hit element */\n}\n")
    expect("a real element", [x[3] for x in steps(s, re.compile("(?!)"))], [None])
    s = source("/* The interface passes a number. */\nvoid f(ListRecord *r) {\n    g(r);\n}\n")
    expect("number", [x[0].word for x in numbers(s)], ["f"])
    s = source("/* The interface passes the record as a number. */\nvoid f(u32 r) {\n    g(r);\n}\n")
    expect("a real number", [x[0].word for x in numbers(s)], [])
    expect("number, repaired", told("/* Draws it.\n * The interface passes it as a number, so it is converted. */"), "/* Draws it. */")
    h = Hit("name", "f", "w", 1, "")
    expect("baseline", len(new_ones([h, h], Counter({h.key: 1}))), 1)
    print("style_rules: tests " + ("FAILED" if failed else "ok"))
    return failed


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("what", nargs="?", choices=("check", "report", "apply", "baseline"))
    ap.add_argument("rules", nargs="*", help="only these rules (report, apply)")
    ap.add_argument("--game", type=Path, default=GAME)
    ap.add_argument("--test", action="store_true")
    a = ap.parse_args()
    if a.test:
        return 1 if self_test() else 0
    if bad := set(a.rules) - set(RULES):
        ap.error(f"no such rule: {', '.join(sorted(bad))}")
    if a.what == "apply":
        apply(a.rules or list(RULES))
        return 0
    found = violations(load(a.game), a.rules or RULES)
    if a.what == "baseline":
        write_baseline(found)
        print(f"{len(found)} accepted: {dict(Counter(h.rule for h in found))}")
        return 0
    if a.what == "report":
        for h in found:
            print(f"{h.rule}\t{h.part}:{h.line}\t{h.why}")
        print(dict(Counter(h.rule for h in found)), file=sys.stderr)
        return 0
    new = new_ones(found, read_baseline())
    for h in new:
        print(f"{'warning: ' if h.rule == 'length' else ''}{h.rule}: {h.part}: {h.why}")
    return 1 if any(h.rule != "length" for h in new) else 0


if __name__ == "__main__":
    sys.exit(main())
