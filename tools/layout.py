#!/usr/bin/env python3
"""The layout of cport/src/game: which file each readable function lives in (review 1 Area 8.4 and
A11, joint plan S1 "db and layout": the regroup of the model farm's grab-bag files).

The rule (since 2027-01-02). tools/layout.tsv cuts the original's address space into ranges and gives each
one a file in a folder named by purpose (`battle/panels.c`). The original was compiled module by module, so
functions that belong together are neighbours. A file can have several ranges. In a file the functions
are in address order, each in its own part, which starts with the line `/* ── NAME ── */` and holds
everything the function needs (its comment, local enums and macros, static helpers), as it was
written; the file's header is generated. Laying out never changes a part's text. Files that hold a subsystem
converted as a whole (engine/m4a_mixer.c, ...) have no parts and are not in the table: they stay as they are.
A file's name here and in the other tools is its path inside cport/src/game. No two files have the same
last name, whatever their folders.

Inbox files: the farm's old grab-bags (`leaves_*.c`) and `inbox_*.c` files (and a farm group the
convert workflow is installing) are emptied into the laid-out files and deleted. A file without part
lines (leaves_misc.c) is cut at its functions: each part runs from the end of the previous function
to the end of its own, and joins the previous one when it uses something that one defines.

A part must be self-contained where it lands (a problem stops the layout):
  - no two parts of a file define the same file-level name, other than a macro (C allows defining a
    macro again; each part's own definition comes before its uses, so it sees its own);
  - no part uses a name another part of its file defines, unless it defines it itself: it would see the
    neighbour's definition (a macro counts from its `#define` on, so a part may come before a neighbour
    that defines a macro it takes from the shared headers). Two parts that break this only by order
    are cut apart with one more range in tools/layout.tsv. A neighbour's macro that defines a name of
    the shared headers with the same value (`#define CUR_STATE_DESTROY 8` beside bn6f_syms.h's 0x8u) is
    shared: the part sees what it would see without it. One with another value, or that the neighbour
    `#undef`s again (which takes the headers' definition away too), is renamed apart in the part that
    uses it, which gets the headers' definition under its own name (tools/wf install.renamed_apart).
These are the identifier-level rules tools/stamps.py's body hash follows, so a layout that passes them
moves no function's stamp.

  tools/layout.py                 lay out the working tree: move parts, delete inboxes, update symbols/db
  tools/layout.py --dry-run       say what would move
  tools/layout.py --check         (the commit gate, with --staged for the index) exit 1 unless laid out
  tools/layout.py --where NAME... the file each function belongs in
  tools/layout.py --sizes         functions and lines per laid-out file (add a split above SPLIT_WARN_LINES)

symbols/db: a moved function's entry gets its new file in `readable_c:` and in evidence `refs:` that
named the old file, and a `changes:` item saying it moved (the text of the entry is edited line by
line, nothing else changes). Standard library only, and typed: tools/wf imports it.
"""
from __future__ import annotations

import argparse
import bisect
import datetime
import fnmatch
import functools
import hashlib
import os
import re
import subprocess
import sys
import textwrap
from collections.abc import Iterable, Mapping
from dataclasses import dataclass, field
from typing import NamedTuple

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cformat  # noqa: E402
import gamepaths  # noqa: E402  # tools/gamepaths.py: where bn6f.elf is
import stamps  # noqa: E402  # tools/stamps.py: the C item parser, staged-tree reads, db entry homes

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME = "cport/src/game"
DB = "symbols/db"
TABLE = os.path.join(ROOT, "tools", "layout.tsv")
INBOX = ("leaves_*.c", "inbox_*.c")
SPLIT_WARN_LINES = 4000           # a laid-out file longer than this wants a further range in tools/layout.tsv
PART = re.compile(r"^/\* ── (\w+) ── \*/$", re.M)
GROUP_LINE = re.compile(r"^/\* ── bn6f [\w.]+ ─+ \*/\n", re.M)     # leaves_misc.c's per-source headings
NEXT = re.compile(r"^(?:IWRAM_\w+\s+|ARM_CODE\s+)*Next\s+(\w+)\s*\(\s*void\s*\)\s*\{", re.M)
IWRAM_COPY = re.compile(r"_iwram_([0-9A-F]{8})$")


# ── where bn6f defines each function ──

@dataclass(frozen=True)
class Bn6f:
    """bn6f.elf's symbols (name -> address) and which source each address was assembled from (the
    DWARF line table, as the lifter reads it): runs of (first address, source file)."""
    symbols: Mapping[str, int]
    starts: tuple[int, ...]
    sources: tuple[str, ...]

    def source(self, address: int) -> str | None:
        i = bisect.bisect_right(self.starts, address) - 1
        return self.sources[i] if i >= 0 else None

    def address(self, name: str) -> int | None:
        if name in self.symbols:
            return self.symbols[name]
        m = IWRAM_COPY.search(name)          # the lifter's IWRAM copy of a ROM routine: its run address
        return int(m.group(1), 16) if m else None

    def stems(self) -> set[str]:
        return {os.path.splitext(s)[0] for s in self.sources}


@functools.cache
def bn6f(elf: str = gamepaths.ORIG_ELF) -> Bn6f:
    def run(*args: str) -> str:
        return subprocess.run(["readelf", *args, elf], check=True, capture_output=True, text=True).stdout
    symbols: dict[str, int] = {}
    for line in run("-sW").splitlines():
        p = line.split()
        if len(p) >= 8 and p[0].endswith(":") and p[6] not in ("UND", "ABS") and re.fullmatch(r"[0-9a-f]{8}", p[1]):
            symbols.setdefault(p[7], int(p[1], 16) & ~1)
    at: dict[int, str] = {}
    for line in run("--debug-dump=decodedline").splitlines():
        p = line.split()
        if len(p) >= 3 and p[0].endswith(".s") and p[1].isdigit() and p[2].startswith("0x"):
            at.setdefault(int(p[2], 16), p[0])
    starts: list[int] = []
    sources: list[str] = []
    for address in sorted(at):
        if not sources or sources[-1] != at[address]:
            starts.append(address)
            sources.append(at[address])
    return Bn6f(symbols, tuple(starts), tuple(sources))


# ── the files: which ones the layout owns ──

@dataclass(frozen=True)
class Table:
    """tools/layout.tsv: ranges of addresses, each with its file and a sentence on what is in it."""
    starts: tuple[int, ...]
    files: tuple[str, ...]
    texts: tuple[str, ...]

    def file(self, address: int) -> str | None:
        i = bisect.bisect_right(self.starts, address) - 1
        return self.files[i] if i >= 0 else None

    def about(self, name: str) -> list[str]:
        return list(dict.fromkeys(t for f, t in zip(self.files, self.texts) if f == name and t))

    def problems(self) -> list[str]:
        out = [f"tools/layout.tsv: 0x{b:08X} does not come after 0x{a:08X}" for a, b in zip(self.starts, self.starts[1:]) if b <= a]
        out += [f"tools/layout.tsv: {f} is no path like battle/panels.c" for f in sorted(set(self.files)) if not re.fullmatch(r"(?:[a-z0-9_]+/)*[a-z0-9_]+\.c", f)]
        last: dict[str, str] = {}
        for f in sorted(set(self.files)):
            if (other := last.setdefault(os.path.basename(f), f)) != f:
                out.append(f"tools/layout.tsv: {other} and {f} have the same last name")
        return out


def read_table(path: str = TABLE) -> Table:
    """One range per line: its first address, its file, what is in it (tabs between them). `#` starts a comment line."""
    with open(path, encoding="utf-8") as fh:
        rows = [line.rstrip("\n").split("\t") for line in fh if line.strip() and not line.startswith("#")]
    return Table(tuple(int(r[0], 16) for r in rows), tuple(r[1] for r in rows), tuple(r[2].strip() if len(r) > 2 else "" for r in rows))


def file_for(address: int, table: Table) -> str | None:
    return table.file(address)


def owned_names(table: Table) -> set[str]:
    """Every file name the layout may write."""
    return set(table.files)


def is_inbox(name: str, extra: Iterable[str] = ()) -> bool:
    return name in set(extra) or any(fnmatch.fnmatch(name, pattern) for pattern in INBOX)


def header(name: str, table: Table) -> str:
    lines = [line for text in table.about(name) for line in textwrap.wrap(text, 110)]
    return ("/*\n"
            f" * {name}\n"
            + "".join(f" * {line}\n" for line in lines) +
            " *\n"
            " * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and\n"
            " * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.\n"
            " */\n"
            '#include "game.h"\n'
            '#include "runtime.h"\n')


# ── parts ──

LOCAL = ("macro", "enumerator", "type", "data", "function")
# A prototype line of a typed callee (tools/unwrap.py puts one above a wrapper that calls the callee directly): the
# part declares the name, so it does not "use" what the part of the callee defines in the same file.
PROTOTYPE = re.compile(r"^(?!typedef |return )(?:const |struct )?\w+ \*?(\w+)\([^)\n]*\);$", re.M)     # any result type: a struct
#                                                          one is in cport/include/typed_calls.h (2026-12-22)


@dataclass
class Part:
    """One function's part of a file (or two functions', when one enters the other's frame)."""
    owner: str
    text: str                      # from its `/* ── NAME ── */` line to its end, trailing space removed
    origin: str                    # the file it was read from
    functions: tuple[str, ...]     # the `Next` functions it defines
    defines: frozenset[str]        # file-level names it defines (not its Next functions)
    macros: frozenset[str]
    uses: frozenset[str]           # every identifier in it

    @classmethod
    def of(cls, owner: str, text: str, origin: str) -> Part:
        items = stamps.parse_c(text)
        defined = [it for it in items if it.kind in LOCAL and not it.next]
        declared = set(PROTOTYPE.findall(text))
        return cls(owner, text, origin, tuple(NEXT.findall(text)),
                   frozenset(n for it in defined for n in it.names),
                   frozenset(n for it in defined if it.kind == "macro" for n in it.names),
                   frozenset(i for it in items for i in it.idents) - declared)

    def digest(self) -> str:
        """The part's exact text (comments and layout included), for proving a move changed nothing."""
        return hashlib.sha1(self.text.encode()).hexdigest()[:16]


def parts_of(name: str, text: str) -> tuple[str, list[Part]]:
    """(the text before the first part, the parts) of a file; a file without part lines is cut at its
    functions."""
    marks = list(PART.finditer(text))
    if marks:
        parts = [Part.of(m.group(1), text[m.start(): marks[i + 1].start() if i + 1 < len(marks) else len(text)].rstrip(),
                         name) for i, m in enumerate(marks)]
        return text[: marks[0].start()], parts
    return cut_at_functions(name, text)


def cut_at_functions(name: str, text: str) -> tuple[str, list[Part]]:
    """A hand-assembled file (leaves_misc.c): its header (up to the first blank line after the
    includes), then one part per function, from the end of the previous one to its closing brace."""
    nexts = list(NEXT.finditer(text))
    if not nexts:
        return text, []
    includes = list(re.finditer(r'^#include .*\n', text[: nexts[0].start()], re.M))
    start = includes[-1].end() if includes else 0
    head, rest = text[:start], GROUP_LINE.sub("", text[start:])
    parts: list[Part] = []
    pos = 0
    for m in NEXT.finditer(rest):
        if m.start() < pos:
            continue
        end = closing_brace(rest, m.end() - 1)
        chunk = rest[pos:end].strip("\n")
        pos = end
        part = Part.of(m.group(1), f"/* ── {m.group(1)} ── */\n{chunk}", name)
        if parts and part.uses & parts[-1].defines - part.defines:
            parts[-1] = Part.of(parts[-1].owner, f"{parts[-1].text}\n\n{chunk}", name)
        else:
            parts.append(part)
    if rest[pos:].strip():
        parts[-1] = Part.of(parts[-1].owner, f"{parts[-1].text}\n\n{rest[pos:].strip()}", name)
    return head, parts


def closing_brace(text: str, open_at: int) -> int:
    """The offset just past the brace that closes the one at OPEN_AT (comments and strings skipped)."""
    code, _ = stamps.blank(text)
    depth = 0
    for i in range(open_at, len(code)):
        if code[i] == "{":
            depth += 1
        elif code[i] == "}":
            depth -= 1
            if depth == 0:
                return i + 1
    raise ValueError(f"no closing brace for the one at offset {open_at}")


# ── the layout ──

class Move(NamedTuple):
    function: str
    old: str           # file names under cport/src/game
    new: str


class Conflict(NamedTuple):
    """A part that cannot land where the rule puts it: BLAME names the parts involved, the one to take
    out first (the part that would see a neighbour's definition, the later of two definitions); NAME is the
    C name concerned, and DEFINERS the parts that define it (renaming it in one of them settles it)."""
    text: str
    blame: tuple[str, ...]
    name: str = ""
    definers: tuple[str, ...] = ()


@dataclass
class Plan:
    files: dict[str, str | None] = field(default_factory=dict)   # files to write (None: delete)
    moves: list[Move] = field(default_factory=list)
    problems: list[str] = field(default_factory=list)
    conflicts: list[Conflict] = field(default_factory=list)      # the problems that name parts
    parts: dict[str, Part] = field(default_factory=dict)        # owner -> its part, where it lands

    @property
    def laid_out(self) -> bool:
        return not self.files and not self.problems


@functools.lru_cache(maxsize=4096)
def exported_names(text: str) -> frozenset[str]:
    """The external (non-static) functions and objects a C file defines. A prototype, an `extern`
    declaration, a macro, a type and anything in a comment or string is not a definition."""
    return frozenset(n for it in stamps.parse_c(text) if it.kind in ("function", "data") and not it.static
                     and not (it.kind == "data" and re.match(r"\s*extern\b", it.text)) for n in it.names)


def export_conflicts(base: Mapping[str, str], after: Mapping[str, str | None]) -> list[Conflict]:
    """The parts of AFTER (name -> text, None: deleted) that newly export a C name which another file exports
    too (the link fails: `multiple definition of`). A name BASE already exported twice stays quiet, so a
    duplicate of the committed tree blocks no unrelated part."""
    out: dict[str, set[str]] = {}
    for n, text in after.items():
        for c in (exported_names(text) if text else ()):
            out.setdefault(c, set()).add(n)
    conflicts: list[Conflict] = []
    for c, where_ in sorted(out.items()):
        if len(where_) < 2:
            continue
        for n in sorted(where_):
            if c in exported_names(base.get(n, "")):
                continue
            others = sorted(where_ - {n})
            owner = next((p.owner for p in parts_of(n, after[n] or "")[1] if c in exported_names(p.text)), n)
            conflicts.append(Conflict(f"{GAME}/{n}: {owner} exports {c}, defined in {others[0]} too "
                                      "(a global C name defined in two files)", (owner,), c, (owner,)))
    return conflicts


def plan(files: Mapping[str, str], inbox: Iterable[str] = (), b: Bn6f | None = None,
         table: Table | None = None, base: Mapping[str, str] | None = None) -> Plan:
    """What laying out FILES (name -> text, every .c file of cport/src/game) changes. BASE (default: FILES
    without the inbox) is the tree to compare the exported names with."""
    b = b or bn6f()
    table = read_table() if table is None else table
    owned = owned_names(table)
    out = Plan()
    out.problems += table.problems()
    placed: dict[str, list[tuple[int, Part]]] = {}
    for name in sorted(files):
        if name not in owned and not is_inbox(name, inbox):
            continue
        head, parts = parts_of(name, files[name])
        if name in owned and parts and head != header(name, table) + "\n":
            out.problems.append(f"{GAME}/{name}: text before its first part is not the generated header "
                                "(it would be lost); move it into a part")
        for part in parts:
            address = b.address(part.owner)
            if address is None:
                address = next((a for a in map(b.address, part.functions) if a is not None), None)
            dest = file_for(address, table) if address is not None else None
            if dest is None:
                out.conflicts.append(Conflict(f"{GAME}/{name}: {part.owner} is not a bn6f symbol, so it has no place",
                                              (part.owner,)))
                continue
            placed.setdefault(dest, []).append((address, part))
            if dest != name:
                out.moves += [Move(f, name, dest) for f in part.functions or (part.owner,)]
    for dest, parts in sorted(placed.items()):
        parts.sort(key=lambda ap: (ap[0], ap[1].owner))
        out.conflicts += part_problems(dest, [p for _, p in parts])
        for _, part in parts:
            out.parts[part.owner] = part
        text = header(dest, table) + "\n" + "\n\n".join(p.text for _, p in parts) + "\n"
        if files.get(dest) != text:
            out.files[dest] = text
    for name in files:
        if name in owned and name not in placed and name in files:
            out.files[name] = None              # every part moved out
        elif is_inbox(name, inbox):
            out.files[name] = None
    after = {**files, **out.files}
    out.conflicts += export_conflicts({n: t for n, t in (base if base is not None else files).items()
                                       if not is_inbox(n, inbox)}, after)
    out.problems += [c.text for c in out.conflicts]
    return out


HEADERS = os.path.join(ROOT, "cport", "include")
DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)(\(?)(.*)$", re.M)


def macro_value(text: str) -> str:
    """A macro's replacement text, compared by value: comments, spacing and outer parentheses go, and an
    integer constant is its value (`8`, `0x8u` and `(0x08)` are one value)."""
    value = re.sub(r"/\*.*?\*/|//.*$", "", text).strip()
    while value.startswith("(") and value.endswith(")") and value.count("(") == 1:
        value = value[1:-1].strip()
    number = re.fullmatch(r"(0[xX][0-9a-fA-F]+|0[0-7]*|[1-9][0-9]*)[uUlL]*", value)
    if number:
        digits = number[1]
        return str(int(digits, 16) if digits[:2] in ("0x", "0X") else int(digits, 8) if digits[0] == "0" else int(digits))
    return " ".join(value.split())


@functools.cache
def header_macros(headers: str = HEADERS) -> dict[str, str | None]:
    """Object-like macros the port's shared headers define: name -> macro_value (None: defined with
    different values, or as a function-like macro)."""
    out: dict[str, str | None] = {}
    if not os.path.isdir(headers):
        return out
    for name in sorted(os.listdir(headers)):
        if not name.endswith(".h"):
            continue
        with open(os.path.join(headers, name), errors="replace") as f:
            for m in DEFINE.finditer(f.read()):
                value = None if m[2] else macro_value(m[3])
                out[m[1]] = value if out.get(m[1], value) == value else None
    return out


def shares_header_macro(part: Part, name: str) -> bool:
    """Whether every definition of macro NAME in PART has the value the shared headers give it, and the
    part leaves it defined (a part that ends with `#undef NAME` takes the headers' NAME from every part
    after it too)."""
    want = header_macros().get(name)
    found = [m for m in DEFINE.finditer(part.text) if m[1] == name]
    undone = re.search(rf"^[ \t]*#[ \t]*undef[ \t]+{re.escape(name)}\b", part.text, re.M)
    return (want is not None and bool(found) and not undone
            and all(not m[2] and macro_value(m[3]) == want for m in found))


def only_member(part: Part, name: str) -> bool:
    """Whether PART writes NAME only as a member (`x.NAME`, `p->NAME`, `.NAME = 1`): a function or type of that name
    is another thing to the compiler (a macro is not: it would be expanded there)."""
    code, _ = stamps.blank(part.text)
    return not re.search(rf"(?<![\w.])(?<!->){re.escape(name)}\b", re.sub(r"(\.|->)\s+(?=\w)", r"\1", code))


def part_problems(dest: str, parts: list[Part]) -> list[Conflict]:
    """The rules of the module docstring, for one file's parts in their order. A macro counts from its
    `#define` on (as for the compiler, and tools/stamps.py's body hash), other names everywhere."""
    out: list[Conflict] = []
    definers: dict[str, list[int]] = {}
    for i, part in enumerate(parts):
        for n in part.defines:
            definers.setdefault(n, []).append(i)
    for n, which in sorted(definers.items()):
        if len(which) > 1 and not all(n in parts[i].macros for i in which):
            out.append(Conflict(f"{GAME}/{dest}: {n} is defined by the parts of {', '.join(parts[i].owner for i in which)} "
                                "(a C name defined twice in one file)", tuple(parts[i].owner for i in reversed(which)),
                                n, tuple(parts[i].owner for i in which)))
    for i, part in enumerate(parts):
        for n in sorted((part.uses - part.defines) & definers.keys()):
            seen = [parts[j].owner for j in definers[n] if j != i and (j < i or n not in parts[j].macros)
                    and not (n in parts[j].macros and shares_header_macro(parts[j], n))
                    and (n in parts[j].macros or not only_member(part, n))]
            if seen:
                out.append(Conflict(f"{GAME}/{dest}: {part.owner} uses {n}, which the part of {', '.join(seen)} defines"
                                    f"{' before it' if n in parts[definers[n][0]].macros else ''} (it would see a "
                                    "neighbour's definition)", (part.owner, *seen), n, tuple(seen)))
    return out


# ── the tree ──

def read_game(staged: bool = False, game_dir: str | None = None) -> dict[str, str]:
    """Every .c file of cport/src/game, in the reading layout (tools/cformat.py): in the working tree, the index
    (staged), or another tree."""
    if game_dir is not None:
        return {f: cformat.read(os.path.join(game_dir, f))
                for f in sorted(os.path.relpath(os.path.join(d, n), game_dir) for d, _, ns in os.walk(game_dir) for n in ns if n.endswith(".c"))}
    tree = stamps.Tree(staged=staged)
    paths = tree.listdir(GAME, ".c")
    tree.prefetch(paths)
    return {p[len(GAME) + 1:]: cformat.flat((tree.read(p) or b"").decode("utf-8")) for p in paths}


def write_game(p: Plan, game_dir: str) -> None:
    for name, text in sorted(p.files.items()):
        path = os.path.join(game_dir, name)
        if text is None:
            if os.path.exists(path):
                os.unlink(path)
        else:
            os.makedirs(os.path.dirname(path), exist_ok=True)
            cformat.write(path, text)


def lay_out(game_dir: str = os.path.join(ROOT, GAME), inbox: Iterable[str] = (),
            db_dir: str | None = os.path.join(ROOT, DB), note: str = "") -> Plan:
    """Lay out the files in GAME_DIR (and update the entries in DB_DIR); nothing is written when there
    are problems."""
    p = plan(read_game(game_dir=game_dir), inbox)
    if p.problems:
        return p
    write_game(p, game_dir)
    if db_dir is not None:
        update_db(p.moves, db_dir, note)
    return p


def where(names: Iterable[str]) -> dict[str, str | None]:
    b, table = bn6f(), read_table()
    return {n: (file_for(a, table) if (a := b.address(n)) is not None else None) for n in names}


# ── symbols/db ──

def readable_c_mismatches(files: Mapping[str, str], entries: Iterable[Mapping[str, object]]) -> list[tuple[str, str]]:
    """(entry path, problem) for each entry whose `readable_c:` does not name the file that holds its
    readable function (FILES: every .c file of cport/src/game; ENTRIES as tools/symdb.py loads them)."""
    by_name = {str(e.get("name")): e for e in entries}
    out: list[tuple[str, str]] = []
    for name, text in sorted(files.items()):
        for function in NEXT.findall(text):
            home = stamps.home_entry(function, set(by_name))
            if home is None:
                continue
            e = by_name[home]
            rc = e.get("readable_c")
            if rc is not None and rc != f"{GAME}/{name}":
                out.append((str(e.get("_file") or f"{DB}/{home}.yaml"),
                            f"readable_c is {rc}, but {function} is in {GAME}/{name}"))
    return out


def update_db(moves: Iterable[Move], db_dir: str, note: str = "", items: bool = True) -> list[str]:
    """Each moved function's entry: readable_c, refs that named the old file, and (ITEMS) a changes item."""
    by_entry: dict[str, list[Move]] = {}
    names = {f[:-5] for f in os.listdir(db_dir) if f.endswith(".yaml")}
    for move in moves:
        home = stamps.home_entry(move.function, names)
        if home is not None:
            by_entry.setdefault(home, []).append(move)
    written: list[str] = []
    today = datetime.date.today().isoformat()
    for entry, ms in sorted(by_entry.items()):
        path = os.path.join(db_dir, entry + ".yaml")
        with open(path, encoding="utf-8") as fh:
            text = fh.read()
        new = text
        for m in ms:
            old, dest = f"{GAME}/{m.old}", f"{GAME}/{m.new}"
            new = re.sub(rf"^readable_c: {re.escape(old)}$", f"readable_c: {dest}", new, flags=re.M)
            new = re.sub(rf"^(\s*- ){re.escape(old)}$", rf"\g<1>{dest}", new, flags=re.M)
            if not items:
                continue
            new = add_change(new, {"date": today, "what": f"moved from {old} to {dest} by tools/layout.py "
                                   f"({note or 'tools/layout.tsv'}; the function's text unchanged)",
                                   "tool": "tools/layout.py"})
        if new != text:
            with open(path, "w", encoding="utf-8") as fh:
                fh.write(new)
            written.append(path)
    return written


def add_change(text: str, change: Mapping[str, str]) -> str:
    """Append an item to the entry's `changes:` list (or add the list before `readable_c:`), in the
    form yaml.safe_dump writes, without re-dumping the rest."""
    item = "".join(f"{'- ' if i == 0 else '  '}{k}: {quote(v)}\n" for i, (k, v) in enumerate(change.items()))
    lines = text.splitlines(keepends=True)
    start = next((i for i, ln in enumerate(lines) if ln == "changes:\n"), None)
    if start is None:
        at = next((i for i, ln in enumerate(lines) if ln.startswith(("readable_c:", "coverage:", "related:",
                                                                      "open_questions:", "sources:", "stamp:"))),
                  len(lines))
        return "".join(lines[:at]) + "changes:\n" + item + "".join(lines[at:])
    end = start + 1
    while end < len(lines) and lines[end].startswith(("- ", "  ")):
        end += 1
    return "".join(lines[:end]) + item + "".join(lines[end:])


def quote(value: str) -> str:
    """A scalar as yaml.safe_dump would write it on one line (quoted when plain would not read back)."""
    plain = re.fullmatch(r"[A-Za-z0-9_./(][^:#\n]*[^:\s]|[A-Za-z0-9_]", value) and not re.search(r": | #|^[-?!&*]", value)
    return value if plain and not re.fullmatch(r"\d{4}-\d\d-\d\d|true|false|null|yes|no|on|off|[-+.\d]+", value, re.I) \
        else "'" + value.replace("'", "''") + "'"


# ── command line ──

def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0] if __doc__ else None)
    ap.add_argument("--check", action="store_true", help="exit 1 unless the tree is laid out")
    ap.add_argument("--staged", action="store_true", help="with --check: the index (the commit gate)")
    ap.add_argument("--dry-run", action="store_true", help="say what would move, write nothing")
    ap.add_argument("--where", nargs="+", metavar="NAME", help="the file each function belongs in")
    ap.add_argument("--sizes", action="store_true", help="functions and lines per laid-out file")
    ap.add_argument("--inbox", action="append", default=[], help="another file to empty into the layout")
    ap.add_argument("--no-items", action="store_true", help="a move of whole files: no changes item in each symbols/db entry")
    ap.add_argument("--note", default="", help="why, for the changes items in symbols/db")
    args = ap.parse_args(argv)
    if args.where:
        for name, dest in where(args.where).items():
            print(f"{name}\t{GAME}/{dest}" if dest else f"{name}\t(not a bn6f symbol)")
        return 0
    if args.sizes:
        owned = owned_names(read_table())
        for name, text in read_game().items():
            if name in owned:
                lines = text.count("\n")
                warn = f"  (over {SPLIT_WARN_LINES}: add a range to tools/layout.tsv)" if lines > SPLIT_WARN_LINES else ""
                print(f"{name:52s} {len(NEXT.findall(text)):4d} functions {lines:6d} lines{warn}")
        return 0
    p = plan(read_game(staged=args.check and args.staged), args.inbox)
    for problem in p.problems:
        print(f"layout: {problem}", file=sys.stderr)
    if args.check:
        if p.files:
            print(f"layout: not laid out: {len(p.moves)} functions would move, "
                  f"{sum(t is not None for t in p.files.values())} files would be written and "
                  f"{sum(t is None for t in p.files.values())} deleted ({', '.join(sorted(p.files)[:6])}"
                  f"{' ...' if len(p.files) > 6 else ''}); run tools/layout.py", file=sys.stderr)
        return 0 if p.laid_out else 1
    if args.dry_run or p.problems:
        for m in p.moves:
            print(f"{m.function}\t{m.old} -> {m.new}")
        print(f"{len(p.moves)} functions would move; {len(p.files)} files would change"
              + (f"; {len(p.problems)} problems, nothing written" if p.problems else ""), file=sys.stderr)
        return 1 if p.problems else 0
    write_game(p, os.path.join(ROOT, GAME))
    written = update_db(p.moves, os.path.join(ROOT, DB), args.note, not args.no_items)
    print(f"moved {len(p.moves)} functions; wrote {sum(t is not None for t in p.files.values())} files, deleted "
          f"{sum(t is None for t in p.files.values())}; updated {len(written)} symbols/db entries", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
