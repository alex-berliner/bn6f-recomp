#!/usr/bin/env python3
"""Data types: typed tables and scalars for the data labels that typed C reads with LDn/STn (goal item 7a).

  tools/data_types.py scan [--no-attempts]    the inventory: labels by shape (array, jump table, scalar, record, refused)
  tools/data_types.py show LABEL              one label: its accesses, its shape, its ROM check, its declaration
  tools/data_types.py header [--write]        cport/include/bn6f_data.h (the declarations, included by game.h)
  tools/data_types.py symdb [--write]         symbols/db/LABEL.yaml: an evidence item for every declared label
  tools/data_types.py count [--list FILE]     parts whose only idiomatic blocker is a data label read (before/after measure)
  tools/data_types.py stock [--write] [NAME..] rewrite the failed idiomatic attempts that fail only on those reads
  tools/data_types.py compile [--game DIR]    every file compiled for the GBA and the -m32 host with the header
  tools/data_types.py test                    the unit tests (tools/test_data_types.py)

No model. Idiomatic C reads memory as struct fields, typed globals and arrays, never with LD/ST (tools/north_star.py,
criterion 7). A data label (`A_off_80F2EE8`, `A_byte_2001802`: bn6f_syms.h, a fixed address) has no C type, so no
single part can drop the macro: the type must exist in a shared header first. This tool finds the labels, gives each
a type, and tools/struct_pass.py then rewrites the reads. The rules:

  array        every access has one width; each has an index expression, or a constant that is a multiple of the width
               (`LD16(A_tbl + i * 2)`, `LD8(A_tbl + i)`, `LD32(A_tbl)` as element 0).
               `#define tbl ((const u16 *)(uintptr_t)A_tbl)`; `const` in ROM.
  jump table   an array of u32 whose bytes in the ROM are all Thumb code addresses (odd, inside the ROM). A table
               whose reads feed a call (the value is called, or passed to a handler/dispatch function) must pass
               this check, else it is refused: a call through a data word that is not code would be a wrong type.
  scalar       accessed only with no offset (or +0), one width: `#define byte_2001802 (*(u8 *)(uintptr_t)A_byte_2001802)`.
  record       mixed widths, an o<Struct>_<Field> offset, a constant offset that is not 0 and no index, an offset that is
               not a multiple of the width: left as it is (stage B: struct types for records).
  refused      the address is video memory, I/O or SRAM (the host maps those specially: LDn/STn must stay), the label is
               no symbol of bn6f.elf at that address, its name is a macro of bn6f_equates.h or bn6f_syms.h (a bare
               name would rewrite the constant) or an identifier of the port's own sources (a type, member, function
               or local; `clash` in `scan`), or the jump-table check failed.

The element type is u8/u16/u32, or s8/s16 when every read is LDSn. A mix of LDn and LDSn is unsigned (struct_pass casts
the signed reads). The element count comes from the gap to the next symbol of bn6f/bn6f.elf (a comment; the macro is a
pointer). A scalar or array read in a wait loop keeps its LD macro (struct_pass: the plain C type is not volatile).
"""
from __future__ import annotations

import argparse
import dataclasses
import json
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))

HEADER = ROOT / "cport" / "include" / "bn6f_data.h"
SYMS = ROOT / "cport" / "include" / "bn6f_syms.h"
EQUATES = ROOT / "cport" / "include" / "bn6f_equates.h"
ELF = ROOT / "bn6f" / "bn6f.elf"
GBA = ROOT / "bn6f" / "bn6f.gba"
GAME = ROOT / "cport" / "src" / "game"
IDIOM = ROOT / "build-claude-convert" / "_idiomatic"
DB = ROOT / "symbols" / "db"
TODAY = "2026-12-18"
ROM_BASE = 0x08000000
ACCESS = re.compile(r"\b(LDS|LD|ST)(8|16|32)\s*\(")
ROM_REGIONS = range(0x08, 0x0E)
RAM_REGIONS = (0x02, 0x03)
CTYPE = {(8, False): "u8", (8, True): "s8", (16, False): "u16", (16, True): "s16", (32, False): "u32", (32, True): "s32"}
CALLEE = re.compile(r"\w*[hH]andler\w*|\w*[dD]ispatch\w*")
NOT_CALLS = {"LD8", "LD16", "LD32", "LDS8", "LDS16", "ST8", "ST16", "ST32", "sizeof", "if", "while", "for", "switch",
             "return", "u8", "u16", "u32", "s8", "s16", "s32", "int", "unsigned", "uintptr_t", ""}


# ── the world: symbols, ROM bytes ──────────────────────────────────────────────────────────────────────────

_CACHE: dict = {}


def label_addresses() -> dict[str, int]:
    """A_<label> -> address, from bn6f_syms.h (the data labels the port reads at their original address)."""
    if "syms" not in _CACHE:
        _CACHE["syms"] = {m[1]: int(m[2], 16) for m in re.finditer(r"^#define A_(\w+) 0x([0-9A-Fa-f]+)u\b", SYMS.read_text(), re.M)}
    return _CACHE["syms"]


def elf_symbols() -> tuple[dict[str, int], list[int]]:
    """(name -> address, the sorted addresses of every symbol at 0x02000000 and up) of bn6f/bn6f.elf."""
    if "elf" not in _CACHE:
        out = subprocess.run(["arm-none-eabi-nm", str(ELF)], capture_output=True, text=True, check=True, timeout=120).stdout
        names: dict[str, int] = {}
        for line in out.splitlines():
            p = line.split()
            if len(p) == 3 and not p[2].startswith("$") and int(p[0], 16) >= 0x02000000:
                names[p[2]] = int(p[0], 16) & ~1
        _CACHE["elf"] = (names, sorted(set(names.values())))
    return _CACHE["elf"]


def rom() -> bytes:
    if "rom" not in _CACHE:
        _CACHE["rom"] = GBA.read_bytes()
    return _CACHE["rom"]


def gap(addr: int) -> int | None:
    """Bytes from ADDR to the next symbol of the ELF (None for the last)."""
    import bisect
    _, addrs = elf_symbols()
    i = bisect.bisect_right(addrs, addr)
    return addrs[i] - addr if i < len(addrs) else None


def macro_names() -> set[str]:
    """Bare names that bn6f_equates.h or bn6f_syms.h #define (not the A_ addresses): a data macro of that name would clash."""
    if "macros" not in _CACHE:
        found: set[str] = set()
        for f in (EQUATES, SYMS):
            if f.exists():
                found |= {m for m in re.findall(r"^#define (\w+)", f.read_text(), re.M) if not m.startswith("A_")}
        _CACHE["macros"] = found
    return _CACHE["macros"]


# ── the accesses ───────────────────────────────────────────────────────────────────────────────────────────

@dataclasses.dataclass
class Access:
    label: str            # without A_
    op: str               # LD, LDS, ST
    width: int            # bits
    literal: int          # the constant part of the offset
    index: bool           # an index expression is added
    oname: bool           # an o<Struct>_<Field> offset is added
    source: str           # part name, or `NAME (attempt)`
    line: int
    code: str
    feeds: bool           # the value is called or passed to a dispatch function


def feeds_call(b: str, lo: int, at: int, end: int, hi: int) -> bool:
    """Whether the read B[at:end] (in the function B[lo:hi]) is used as a code address: it is the callee (`((void (*)())LD32(..))(..)`),
    an argument of a *handler* or *dispatch* function (a call_ wrapper of any other name passes data as often as code), or it is assigned to a variable that is called or passed
    to one of those. (An argument of any other function is a pointer to data as often as code: not counted.)"""
    before = b[max(lo, at - 80):at]
    after = b[end:end + 4]
    if re.match(r"\s*\)\s*\(", after):
        return True
    depth, k = 0, len(before) - 1
    while k >= 0:                      # the nearest unclosed `name(` before the read
        if before[k] == ")":
            depth += 1
        elif before[k] == "(":
            if depth == 0:
                n = re.search(r"([A-Za-z_]\w*)\s*$", before[:k])
                if n and CALLEE.fullmatch(n[1]):
                    return True
                break
            depth -= 1
        k -= 1
    a = re.search(r"([A-Za-z_]\w*)\s*=\s*(?:\([^()]*\)\s*)?$", before)
    if a:
        v = re.escape(a[1])
        rest = b[end:hi]
        if re.search(rf"\b{v}\s*\(|\)\s*\(\s*{v}\b", rest):
            return True
        import struct_pass as sp
        for c in re.finditer(rf"\b(?:{CALLEE.pattern})\s*\(", rest):
            q = sp.match_paren(rest, c.end() - 1)
            if q > 0 and re.search(rf"\b{v}\b", rest[c.end():q]):
                return True
    return False


def scan_text(text: str, source: str, only: set[str] | None = None) -> list[Access]:
    """The accesses `LDn/STn(A_<label> [+ offset])` of the typed functions of TEXT (the functions struct_pass and
    north_star judge: typed, not a call_ wrapper, no register-form note). Struct globals (A_eName) and I/O are not
    data labels."""
    import lint
    import struct_pass as sp
    m = sp.model()
    syms = label_addresses()
    b = sp.blank(text)
    out: list[Access] = []
    nl = [i for i, c in enumerate(text) if c == "\n"]
    import bisect
    for fn in lint.scan_file("part.c", text):
        if fn.kind != "typed" or fn.name.startswith("call_") or fn.exception:
            continue
        lo, hi = fn.body[0], fn.body[1] + 1
        local = sp.local_defines(text)
        for mm in ACCESS.finditer(b, lo, hi):
            p = mm.end() - 1
            q = sp.match_paren(b, p)
            if q < 0:
                continue
            args = sp.split_top(b, p + 1, q)
            terms = sp.sum_terms(b, *args[0])
            if not terms:
                continue
            labels, literal, index, oname = [], 0, False, False
            for a, z in terms:
                t = sp.unwrap_casts(b[a:z].strip())
                if t.startswith("A_") and (t in m.io or t[2:] in m.globals):
                    labels.append("")
                elif t.startswith("A_") and t[2:] in syms:
                    labels.append(t[2:])
                elif sp.NUM.fullmatch(t):
                    literal += sp.number(t)
                elif t in local or t in m.defines:
                    literal += local.get(t, m.defines.get(t, 0))
                elif re.fullmatch(r"o[A-Z]\w*_\w+", t):
                    oname = True
                else:
                    index = True
            if len(labels) != 1 or not labels[0] or (only is not None and labels[0] not in only):
                continue
            line = bisect.bisect_left(nl, mm.start()) + 1
            out.append(Access(labels[0], mm[1], int(mm[2]), literal, index, oname, source, line,
                              " ".join(text[mm.start():q + 1].split())[:100], feeds_call(b, lo, mm.start(), q + 1, hi)))
    return out


def failed_attempts() -> dict[str, tuple[Path, dict]]:
    """name -> (the last attempt's .c file, its result) for each idiomatic result that did not pass whose last attempt
    failed `not idiomatic` (it passed farm.test first: that check runs before the idiomatic one)."""
    out = {}
    for r in sorted(IDIOM.glob("*/result.json")):
        try:
            j = json.loads(r.read_text())
        except ValueError:
            continue
        if j.get("passed") or j.get("installed") or not j.get("attempts"):
            continue
        last = j["attempts"][-1]
        f = r.parent / f"{last['model']}.attempt{last['round']}.c"
        if last.get("failure") == "not idiomatic" and f.exists():
            out[j["name"]] = (f, j)
    return out


def tree_accesses() -> list[Access]:
    out = []
    for path in sorted(GAME.glob("*.c")):
        text = path.read_text(errors="replace")
        out += scan_text(text, path.name)
    return out


def attempt_accesses() -> list[Access]:
    out = []
    for name, (f, _) in failed_attempts().items():
        out += scan_text(f.read_text(), f"{name} (attempt)")
    return out


# ── the shape of each label ────────────────────────────────────────────────────────────────────────────────

@dataclasses.dataclass
class Shape:
    label: str
    address: int
    shape: str                 # array | jump table | scalar | record | refused
    why: str
    ctype: str = ""
    count: int | None = None   # elements (None: unsized, or a scalar)
    rom: bool = False
    accesses: list = dataclasses.field(default_factory=list)
    checked: str = ""          # the ROM check, in words

    @property
    def declared(self) -> bool:
        return self.shape in ("array", "jump table", "scalar")


def code_pointer(v: int) -> bool:
    return v & 1 and ROM_BASE <= v < ROM_BASE + len(rom())


def judge(label: str, accesses: list[Access]) -> Shape:
    addr = label_addresses()[label]
    region = addr >> 24
    sh = Shape(label, addr, "record", "", accesses=accesses, rom=region in ROM_REGIONS)
    names, _ = elf_symbols()
    if region not in ROM_REGIONS and region not in RAM_REGIONS:
        sh.shape, sh.why = "refused", f"address {addr:#010x} is I/O, video memory or SRAM (host maps it specially: LD/ST stay)"
        return sh
    if names.get(label) != addr:
        sh.shape, sh.why = "refused", f"{label} is not a symbol of bn6f.elf at {addr:#010x}"
        return sh
    if label in macro_names():
        sh.shape, sh.why = "refused", f"clash: bn6f_equates.h / bn6f_syms.h #define the bare name {label}"
        return sh
    if len({a.width for a in accesses}) > 1:
        sh.why = "mixed widths " + "/".join(str(w) for w in sorted({a.width for a in accesses}))
        return sh
    if any(a.oname for a in accesses):
        sh.why = "an o<Struct>_<Field> offset: a struct"
        return sh
    width = accesses[0].width
    elem = width // 8
    if any(a.literal % elem for a in accesses):
        sh.why = "a constant offset that is not a multiple of the width"
        return sh
    if sh.rom and any(a.op == "ST" for a in accesses):
        sh.shape, sh.why = "refused", "a store to cartridge ROM"
        return sh
    signed = all(a.op == "LDS" for a in accesses)
    sh.ctype = CTYPE[(width, signed)]
    indexed = any(a.index for a in accesses)
    if not indexed:
        lits = {a.literal for a in accesses}
        if lits != {0}:
            sh.why = "constant offsets " + ", ".join(f"{x:#x}" for x in sorted(lits)[:4]) + " and no index: fields of a record"
            return sh
        sh.shape, sh.why = "scalar", f"{len(accesses)} accesses, no offset"
        return sh
    size = gap(addr)
    sh.count = size // elem if size and size % elem == 0 and size <= 0x4000 else None
    sh.shape, sh.why = "array", f"{len(accesses)} accesses, an index in {sum(a.index for a in accesses)}"
    if width == 32 and sh.rom:
        feeds = any(a.feeds for a in accesses)
        n = sh.count if sh.count is not None else 0
        words = [int.from_bytes(rom()[addr - ROM_BASE + 4 * i:addr - ROM_BASE + 4 * i + 4], "little") for i in range(n)]
        run = next((i for i, w in enumerate(words) if not code_pointer(w)), n)    # the leading run of Thumb code addresses
        if run and (run == n or run >= 2):
            sh.shape, sh.count = "jump table", run
            sh.checked = (f"all {n} words are Thumb code addresses inside the ROM" if run == n else
                          f"the first {run} of the {n} words up to the next symbol are Thumb code addresses inside the ROM "
                          f"(the rest is other data); the entry count is that run")
        elif feeds:
            sh.shape, sh.why = "refused", ("a read of it feeds a call, so it must hold only Thumb code addresses in the ROM: "
                                           + (f"{n - run} of {n} words do not" if n else "its length is unknown (no next symbol within 16 KiB)"))
        else:
            sh.checked = "reads do not feed a call: plain u32 table"
    return sh


def shapes(attempts: bool = True) -> dict[str, Shape]:
    by: dict[str, list[Access]] = defaultdict(list)
    for a in tree_accesses() + (attempt_accesses() if attempts else []):
        by[a.label].append(a)
    return {k: judge(k, v) for k, v in sorted(by.items())}


# ── the header ─────────────────────────────────────────────────────────────────────────────────────────────

HEADER_TOP = """/* Typed data labels: tables and scalars the typed C reads (generated by tools/data_types.py header; do not edit).
 *
 * Idiomatic C reads these as `table[i]` and `scalar`, not LD32(A_table + i * 4). Each is a cast of the label's fixed
 * address (data stays at its original address on the GBA and in the host test build, which maps guest memory at the GBA
 * addresses), so a read is an ordinary non-volatile C access like eToolkit.Field. ROM data is `const`.
 * The comment of each line: its address, what the tool decided, how many elements (the gap to the next symbol).
 * Why each is declared, and how to check it: python3 tools/data_types.py show NAME, and symbols/db/NAME.yaml.
 * Labels left out (records, a failed ROM check, a clash with a bn6f_equates.h constant): python3 tools/data_types.py scan.
 * Read by tools/struct_pass.py, which turns LDn(A_NAME + i * W) into NAME[i] and LDn(A_NAME) into NAME. */
#pragma once
#include "cpu.h"
#include <stdint.h>

"""


def declaration(sh: Shape) -> str:
    const = "const " if sh.rom else ""
    if sh.shape == "scalar":
        body = f"(*({const}{sh.ctype} *)(uintptr_t)A_{sh.label})"
        note = "scalar"
    else:
        body = f"(({const}{sh.ctype} *)(uintptr_t)A_{sh.label})"
        note = sh.shape + (f", {sh.count} entries" if sh.count is not None else ", unsized")
    return f"#define {sh.label} {body}   /* 0x{sh.address:08X} {note} */"


def render(decl: list[Shape], path: Path = HEADER) -> str:
    """The header: every line of PATH's header as it is (a declared label keeps its shape: installed C reads it as
    `label[i]` or `label`, and the scan of the rewritten C may judge it differently or not see it at all), then a line
    per new shape to declare."""
    rows, have = [], set()
    if path.exists():           # a declared label keeps its line: installed C uses it in that shape (t[i] or t)
        for m in DECL.finditer(path.read_text()):
            rows.append((int(m[5], 16), m[0]))
            have.add(m[1])
    rows += [(sh.address, declaration(sh)) for sh in decl if sh.label not in have]
    lines = [HEADER_TOP.rstrip("\n"), ""] + [line for _, line in sorted(rows)]
    return "\n".join(lines) + "\n"


DECL = re.compile(r"^#define (\w+) \((?:\*\(|\()(const )?(\w+) \*\)\(uintptr_t\)A_(\w+)\)\)?[ \t]*/\* 0x([0-9A-Fa-f]+) ([a-z ]+?)(?:, (\d+) entries|, unsized)?[ \t]*\*/$", re.M)


@dataclasses.dataclass
class Decl:
    name: str
    ctype: str
    const: bool
    address: int
    shape: str                 # array | jump table | scalar
    count: int | None


def declared(path: Path = HEADER) -> dict[str, Decl]:
    """The declarations of a header text (what struct_pass reads)."""
    out = {}
    if path.exists():
        for m in DECL.finditer(path.read_text()):
            out[m[1]] = Decl(m[1], m[3], bool(m[2]), int(m[5], 16), m[6].strip(), int(m[7]) if m[7] else None)
    return out


# ── symbols/db ─────────────────────────────────────────────────────────────────────────────────────────────

def evidence_text(sh: Shape, indent: str = "") -> str:
    sites = Counter(a.source.replace(" (attempt)", "") for a in sh.accesses)
    first = "; ".join(f"{a.source}:{a.line} {a.code}" for a in sh.accesses[:2])
    widths = f"{sh.accesses[0].width}-bit"
    detail = (f"Typed as {'a ' + sh.ctype + ' ' + sh.shape if sh.shape != 'scalar' else 'the ' + sh.ctype + ' scalar'} "
              f"({'const, ' if sh.rom else ''}{len(sh.accesses)} {widths} accesses in {len(sites)} places of the typed C: "
              f"{first}). {sh.checked + '. ' if sh.checked else ''}"
              f"Declared in cport/include/bn6f_data.h; tools/struct_pass.py rewrites the reads.")
    result = f"{sh.shape}" + (f", {sh.count} entries" if sh.count is not None else "") + (f"; {sh.checked}" if sh.checked else "")
    ev = {"method": "data-inspection", "date": TODAY, "detail": detail,
          "reproduce": f"python3 tools/data_types.py show {sh.label}", "result": result}
    import yaml
    text = yaml.safe_dump([ev], sort_keys=False, width=110, allow_unicode=True)
    return "".join(indent + l + "\n" for l in text.splitlines())


def add_evidence(path: Path, sh: Shape) -> str:
    """Add the evidence item to an entry that exists (text edit: the rest of the file keeps its form); 'old' when it has
    one already."""
    import yaml
    text = path.read_text()
    if "tools/data_types.py show" in text:
        return "old"
    m = re.search(r"^evidence:\s*\n", text, re.M)
    if not m:
        return "no evidence key"
    nxt = re.search(r"^\S", text[m.end():], re.M)
    end = m.end() + (nxt.start() if nxt else len(text) - m.end())
    first = re.match(r"([ ]*)- ", text[m.end():])
    indent = first[1] if first else ""
    new = text[:end].rstrip("\n") + "\n" + evidence_text(sh, indent) + text[end:]
    try:
        before, after = yaml.safe_load(text), yaml.safe_load(new)
    except yaml.YAMLError as e:
        return f"yaml: {e}"
    if len(after["evidence"]) != len(before["evidence"]) + 1:
        return "evidence not added"
    path.write_text(new)
    return "added"


def new_entry(sh: Shape) -> str:
    import yaml
    what = {"scalar": f"{sh.ctype} scalar", "array": f"array of {sh.ctype}", "jump table": "jump table (Thumb code addresses)"}[sh.shape]
    entry = {"name": sh.label, "address": f"0x{sh.address:08X}", "kind": "data" if sh.rom else "ram",
             "previous_names": [], "status": "probable",
             "summary": f"{'Constant ' if sh.rom else ''}{what} read by the typed C ({len(sh.accesses)} accesses of "
                        f"{sh.accesses[0].width} bits); the type is the shape of the accesses, the meaning is not named yet."}
    text = yaml.safe_dump(entry, sort_keys=False, width=110, allow_unicode=True)
    text += "evidence:\n" + evidence_text(sh)
    text += "open_questions:\n- what the elements mean (name the label and its elements)\nsources:\n- tools/data_types.py (2026-12-18, goal item 7a)\n"
    return text


# ── count and stock ────────────────────────────────────────────────────────────────────────────────────────

def blockers(code: str) -> tuple[set[str], int, int]:
    """(the north_star criteria a part's text fails, its LD/ST accesses, how many of them read or write a data label
    without a struct offset). When the first set is only the LD/ST criterion and the two numbers are equal, only
    data-label accesses keep the part from idiomatic."""
    import lint
    import north_star
    north_star._SOURCES["candidate.c"] = code.splitlines()
    crit: set[str] = set()
    total = 0
    for fn in lint.scan_file("candidate.c", code):
        if north_star.judged(fn):
            crit |= set(north_star.failures(fn))
            total += len(north_star.MEMORY_ACCESS.findall(fn.text))
    labels = sum(1 for a in scan_text(code, "x"))
    return crit, total, labels


def only_data_reads(code: str) -> str | None:
    """'table', 'scalar' or 'both' when the part's only idiomatic blocker is reads and writes of data labels, else None."""
    import north_star
    crit, total, _ = blockers(code)
    if crit != {north_star.CRITERIA[7]}:
        return None
    acc = scan_text(code, "x")
    if len(acc) != total:
        return None
    kinds = {"table" if a.index or a.literal else "scalar" for a in acc}
    return "both" if len(kinds) == 2 else kinds.pop()


def count(listing: Path | None = None) -> dict[str, list[str]]:
    """Failed idiomatic attempts (build-claude-convert/_idiomatic, the last attempt) by what blocks them."""
    out: dict[str, list[str]] = defaultdict(list)
    for name, (f, _) in sorted(failed_attempts().items()):
        k = only_data_reads(f.read_text())
        out[k or "other"].append(name)
    if listing:
        listing.write_text("".join(f"{k}\t{n}\n" for k, v in sorted(out.items()) for n in v))
    return out


COMMENT = re.compile(r"(?P<indent>[ \t]*)/\*(?P<body>(?:(?!\*/).)*?)\*/", re.S)
# A sentence the model wrote about why the read could not be typed yet: false once the table is declared.
STALE = re.compile(r"\b(?:LD|ST)(?:8|16|32)\b|memory macro|typed global|idiomatic|generated header|raw load|"
                   r"cannot pass|stays? (?:as|:)|until the (?:table|header|label)", re.I)
NO_STRUCT = re.compile(r"^(?:there is )?no struct(?: or typed global)?(?: exists)?(?: for (?:this|the) \w+(?: \w+)?)?\s*[:;,]\s*", re.I)


def tidy_comments(text: str) -> str:
    """Comments in a recovered attempt that explain why a data-label read stays an LD/ST (`This load stays as LD32
    because the generated header has no typed global ...`) are false after the rewrite: their stale sentences go, a
    leading `no struct:` goes, and a comment left empty goes with its line. Other comments are kept as written."""
    def fix(m: re.Match) -> str:
        body = m["body"]
        if "register form" in body:         # a `register form: why` note is the checker's exception: never touched
            return m[0]
        if not STALE.search(body) and not NO_STRUCT.match(body.strip()):
            return m[0]
        lines = [re.sub(r"^\s*\*?\s?", "", l) for l in body.strip().splitlines()]
        sentences = re.split(r"(?<=[.;])\s+", " ".join(l for l in lines if l))
        kept = [s for s in sentences if s and not STALE.search(s)]
        rest = NO_STRUCT.sub("", " ".join(kept)).strip()
        if not rest:
            return "\x00"
        rest = rest[0].upper() + rest[1:]
        if "\n" not in body and len(rest) < 100:
            return f"{m['indent']}/* {rest} */"
        words, out, line = rest.split(), [], ""
        for w in words:
            if line and len(line) + 1 + len(w) > 100:
                out.append(line)
                line = w
            else:
                line = f"{line} {w}".strip()
        out.append(line)
        if len(out) == 1:
            return f"{m['indent']}/* {out[0]} */"
        return f"{m['indent']}/* " + f"\n{m['indent']} * ".join(out) + " */"
    new = COMMENT.sub(fix, text).split("\n")
    # an emptied comment alone on its line takes the line; one after code goes with the spaces before it
    return "\n".join(re.sub(r"[ \t]*\x00", "", l) for l in new if l.strip() != "\x00")


def stock(write: bool, names: list[str], jobs: int = 4) -> list[str]:
    """Rewrite the last attempt of each failed idiomatic result that fails only on data-label reads; the ones that pass the
    idiomatic step's own check (claude_convert.check in idiomatic mode: farm.test, kept exports, north_star's criteria) are
    recorded as passed results (winner `datatypes`, round 1) when WRITE."""
    import concurrent.futures as cf
    import claude_convert as cc
    import struct_pass as sp
    cc.index_sources()
    cc.farm._units()
    cc.IDIOMATIC = True
    pool = failed_attempts()
    todo = []
    for name in names or sorted(pool):
        if name not in pool:
            continue
        text = pool[name][0].read_text()
        if only_data_reads(text) is None:
            continue
        new, rep = sp.rewrite_part("/* ── x ── */\n" + text)
        new = tidy_comments(new.split("\n", 1)[1])
        if new == text:
            print(f"{name}: unchanged ({', '.join(f'{k} {v}' for k, v in rep.reasons().most_common(3))})", flush=True)
            continue
        todo.append((name, new))

    def one(job: tuple[str, str]) -> tuple[str, str, bool, str]:
        ok, report = cc.check(job[0], job[1])
        return job[0], job[1], ok, report

    got = []
    with cf.ThreadPoolExecutor(jobs) as ex:
        for name, new, ok, report in ex.map(one, todo):
            print(f"{name}: {'passes' if ok else 'FAILS ' + report.splitlines()[0][:100]}", flush=True)
            if not ok:
                continue
            got.append(name)
            if write:
                f, result = pool[name]
                d = IDIOM / name
                (d / "datatypes.attempt1.c").write_text(new.rstrip("\n") + "\n")
                (d / "datatypes.report1.txt").write_text("passed\n")
                (d / "result.before-data-types.json").write_text((d / "result.json").read_text())
                rec = {"model": "datatypes", "round": 1, "input": 0, "cache_write": 0, "cache_read": 0, "output": 0,
                       "cost_usd": 0, "seconds": 0, "tokens": 0, "passed": True, "failure": None}
                result["attempts"].append(rec)
                result.update(passed=True, winner=["datatypes", 1], installed=False, idiomatic=True)
                (d / "result.json").write_text(json.dumps(result, indent=1) + "\n")
                with open(d / "usage.jsonl", "a") as log:
                    log.write(json.dumps(rec) + "\n")
    print(f"{len(todo)} rewritten, {len(got)} pass")
    return got


# ── commands ───────────────────────────────────────────────────────────────────────────────────────────────

def cmd_scan(a: argparse.Namespace) -> None:
    sh, _ = decide(not a.no_attempts)
    c = Counter(s.shape for s in sh.values())
    print(f"{len(sh)} data labels read by LD/ST in typed C ({'tree and failed attempts' if not a.no_attempts else 'tree only'})")
    for k in ("array", "jump table", "scalar", "record", "refused"):
        print(f"  {k:11} {c[k]:5} labels, {sum(len(s.accesses) for s in sh.values() if s.shape == k):6} accesses")
    why = Counter(s.why.split(":")[0].split(" 0x")[0][:60] for s in sh.values() if s.shape in ("record", "refused"))
    for w, n in why.most_common(8):
        print(f"    {n:4}  {w}")


def cmd_show(a: argparse.Namespace) -> None:
    mine = [x for x in tree_accesses() + attempt_accesses() if x.label == a.label]
    have = declared().get(a.label)
    if not mine and not have:
        raise SystemExit(f"{a.label}: no typed C reads it with LD/ST, and bn6f_data.h does not declare it")
    if mine:
        sh = judge(a.label, mine)
        print(f"{sh.label} at {sh.address:#010x} ({'ROM' if sh.rom else 'RAM'}): {sh.shape}: {sh.why}")
        if sh.ctype:
            print(f"type {sh.ctype}{'' if sh.count is None else f', {sh.count} entries'}; {sh.checked or 'no ROM check needed'}")
    else:
        print(f"{a.label} at {have.address:#010x}: declared {have.shape} of {have.ctype}"
              f"{'' if have.count is None else f', {have.count} entries'} (its reads are not in the tree now)")
    addr = (mine and sh.address) or have.address
    if addr >> 24 in ROM_REGIONS:
        width = (mine[0].width if mine else int(re.sub(r"\D", "", have.ctype)))
        n = (sh.count if mine else have.count) or 0
        if width == 32 and n:
            words = [int.from_bytes(rom()[addr - ROM_BASE + 4 * i:addr - ROM_BASE + 4 * i + 4], "little") for i in range(min(n, 8))]
            print(f"first words: {' '.join(f'{w:#010x}' for w in words)}"
                  + ("" if all(code_pointer(w) for w in words) else "  (not all are Thumb code addresses)"))
    print(f"{len(mine)} accesses:")
    for x in mine[:12]:
        print(f"  {x.source}:{x.line}: {x.code}{'  (feeds a call)' if x.feeds else ''}")


def identifiers() -> dict[str, str]:
    """Every identifier the port's C sources and headers use outside comments (this header excepted) -> the first file
    it is in. A label macro with such a name would rewrite that identifier, so a new label of that name is refused."""
    out: dict[str, str] = {}
    files = sorted((ROOT / "cport" / "src").rglob("*.c")) + sorted((ROOT / "cport" / "include").glob("*.h"))
    for f in files:
        if f.resolve() == HEADER.resolve():
            continue
        text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", f.read_text(errors="replace"), flags=re.S)
        for tok in set(re.findall(r"\b[A-Za-z_]\w*\b", text)):
            out.setdefault(tok, str(f.relative_to(ROOT)))
    return out


def decide(attempts: bool = True) -> tuple[dict[str, Shape], list[Shape]]:
    """(every label's shape, the shapes to declare). A label the header declares already stays (its own uses are the
    uses of the macro); a new one whose bare name is an identifier of the port's sources is refused: `clash`."""
    sh = shapes(attempts)
    have = declared()
    ids = identifiers()
    for s in sh.values():
        if s.declared and s.label not in have and s.label in ids:
            s.shape, s.why = "refused", f"clash: {s.label} is an identifier in {ids[s.label]} (a macro would rewrite it)"
    return sh, [s for s in sh.values() if s.declared]


def cmd_header(a: argparse.Namespace) -> None:
    sh, decl = decide()
    text = render(decl)
    c = Counter(s.shape for s in decl)
    print(f"{len(decl)} declarations: {c['array']} arrays, {c['jump table']} jump tables, {c['scalar']} scalars")
    if a.write:
        HEADER.write_text(text)
        print(f"wrote {HEADER.relative_to(ROOT)}")


def cmd_symdb(a: argparse.Namespace) -> None:
    sh, decl = decide()
    made = Counter()
    for s in decl:
        path = DB / f"{s.label}.yaml"
        if path.exists():
            made[add_evidence(path, s) if a.write else ("old" if "tools/data_types.py show" in path.read_text() else "would add")] += 1
        else:
            made["new" if a.write else "would create"] += 1
            if a.write:
                path.write_text(new_entry(s))
    print(dict(made))


def cmd_count(a: argparse.Namespace) -> None:
    c = count(Path(a.list) if a.list else None)
    n = sum(len(v) for k, v in c.items() if k != "other")
    print(f"{n} parts fail idiomatic only on data-label reads "
          f"({len(c['table'])} table reads, {len(c['scalar'])} scalar reads, {len(c['both'])} both); "
          f"{len(c['other'])} other failed attempts")


def cmd_stock(a: argparse.Namespace) -> None:
    got = stock(a.write, a.names, a.jobs)
    print(f"{len(got)} attempts pass after the rewrite{' and were written as passed results' if a.write else ' (dry run: --write records them)'}")


def cmd_tidy(a: argparse.Namespace) -> None:
    """tidy_comments on the recovered attempts already written (build-claude-convert/_idiomatic/*/datatypes.attempt1.c)
    that are not installed yet: comments only, so the check they passed still holds."""
    changed = 0
    for f in sorted(IDIOM.glob("*/datatypes.attempt1.c")):
        if json.loads((f.parent / "result.json").read_text()).get("installed"):
            continue
        text = f.read_text()
        new = tidy_comments(text)
        if new != text:
            changed += 1
            if a.write:
                f.write_text(new)
    print(f"{changed} recovered attempts have stale comments{' (rewritten)' if a.write else ' (dry run: --write rewrites them)'}")


def cmd_compile(a: argparse.Namespace) -> None:
    """Every file of GAME (default cport/src/game) compiled (-fsyntax-only) for the GBA and the -m32 host with the include directory."""
    import header_sync
    game = Path(a.game) if a.game else GAME
    bad = header_sync.compile_failures(game, Path(a.include) if a.include else ROOT / "cport" / "include")
    print(f"{len(list(game.glob('*.c')))} files: {len(bad)} do not compile")
    for f, e in list(bad.items())[:10]:
        print(f"  {f}: {e[:300]}")
    sys.exit(1 if bad else 0)


def cmd_test(a: argparse.Namespace) -> None:
    sys.exit(subprocess.run([sys.executable, "-m", "pytest", "-q", str(ROOT / "tools" / "test_data_types.py")], cwd=ROOT).returncode)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("scan")
    p.add_argument("--no-attempts", action="store_true")
    p.set_defaults(f=cmd_scan)
    p = sub.add_parser("show")
    p.add_argument("label")
    p.set_defaults(f=cmd_show)
    for n, f in (("header", cmd_header), ("symdb", cmd_symdb)):
        p = sub.add_parser(n)
        p.add_argument("--write", action="store_true")
        p.set_defaults(f=f)
    p = sub.add_parser("count")
    p.add_argument("--list")
    p.set_defaults(f=cmd_count)
    p = sub.add_parser("stock")
    p.add_argument("--write", action="store_true")
    p.add_argument("-j", "--jobs", type=int, default=4)
    p.add_argument("names", nargs="*")
    p.set_defaults(f=cmd_stock)
    p = sub.add_parser("tidy")
    p.add_argument("--write", action="store_true")
    p.set_defaults(f=cmd_tidy)
    p = sub.add_parser("compile")
    p.add_argument("--game")
    p.add_argument("--include")
    p.set_defaults(f=cmd_compile)
    p = sub.add_parser("test")
    p.set_defaults(f=cmd_test)
    a = ap.parse_args()
    a.f(a)


if __name__ == "__main__":
    main()
