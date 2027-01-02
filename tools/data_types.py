#!/usr/bin/env python3
"""Data types: typed tables and scalars for the data labels that typed C reads with LDn/STn (goal item 7a).

  tools/data_types.py scan [--no-attempts]    the inventory: labels by shape (array, jump table, scalar, record, refused)
  tools/data_types.py show LABEL              one label: its accesses, its shape, its ROM check, its declaration
  tools/data_types.py header [--write]        cport/include/bn6f_data.h (the declarations, included by game.h) and bn6f_records.h (the record types)
  tools/data_types.py symdb [--write]         symbols/db/LABEL.yaml: an evidence item for every declared label
  tools/data_types.py count [--list FILE] [--after]  parts whose only idiomatic blocker is a data label read, and the record-style reads (before/after measure)
  tools/data_types.py stock [--write] [--records] [NAME..] rewrite the failed idiomatic attempts that fail only on those reads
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
               not a multiple of the width (stage B, goal item 7b, gives each a struct: below).
  refused      the address is video memory, I/O or SRAM (the host maps those specially: LDn/STn must stay), the label is
               no symbol of bn6f.elf at that address, its name is a macro of bn6f_equates.h or bn6f_syms.h (a bare
               name would rewrite the constant) or an identifier of the port's own sources (a type, member, function
               or local; `clash` in `scan`), or the jump-table check failed.

  record       (stage B) a struct in cport/include/bn6f_records.h and a label macro in bn6f_data.h: `((const Rec_x *)A_x)` for a
               table (stride: the constant every index is scaled by, `i * 12` or `i << 3`; all must agree), `(*(Rec_x *)A_x)`
               for one record. Fields: every (offset, width, signedness) an access uses, named `unk_<hex offset>` (or bn6f's
               name of an o<Struct>_<Field> offset). `u8 pad_XX[n]` fills each gap; a union holds the fields that read the same
               bytes at different widths (and a byte array indexed by a bare variable). `_Static_assert`s check sizeof and every
               offset. Refused, with the reason in `scan`: two index terms, an index not scaled on a 16/32-bit access, two strides, a
               field past the stride, a field over 0x100 bytes from the previous one (a read of another object through the
               label), a misaligned field or label, a store to ROM, a record past the end of the ROM. A typedef and a macro
               line, once written, stay as they are (installed C uses the field names).

The element type is u8/u16/u32, or s8/s16 when every read is LDSn. A mix of LDn and LDSn is unsigned (struct_pass casts
the signed reads). The element count comes from the gap to the next symbol of bn6f/bn6f.elf (a comment; the macro is a
pointer). A scalar or array read in a wait loop keeps its LD macro (struct_pass: the plain C type is not volatile).
"""
from __future__ import annotations

import argparse
import dataclasses
import datetime
import json
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402

HEADER = ROOT / "cport" / "include" / "bn6f_data.h"
RECORDS = ROOT / "cport" / "include" / "bn6f_records.h"
SYMS = ROOT / "cport" / "include" / "bn6f_syms.h"
EQUATES = ROOT / "cport" / "include" / "bn6f_equates.h"
ELF = ROOT / "bn6f" / "bn6f.elf"
GBA = ROOT / "bn6f" / "bn6f.gba"
GAME = ROOT / "cport" / "src" / "game"
IDIOM = ROOT / "build-claude-convert" / "_idiomatic"
DB = ROOT / "symbols" / "db"
TODAY = datetime.date.today().isoformat()
ROM_BASE = 0x08000000
ACCESS = re.compile(r"\b(LDS|LD|ST)(8|16|32)\s*\(")
ROM_REGIONS = range(0x08, 0x0E)
RAM_REGIONS = (0x02, 0x03)
CTYPE = {(8, False): "u8", (8, True): "s8", (16, False): "u16", (16, True): "s16", (32, False): "u32", (32, True): "s32"}
MAX_PAD = 0x100      # a record field this far from the previous one is a read of another object through this label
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
    """(name -> address, the sorted addresses of every symbol at 0x02000000 and up) of bn6f/bn6f.elf. A local label
    (`FUNCTION.label`) has the name C knows it by, `FUNCTION_label`, as in bn6f_syms.h."""
    if "elf" not in _CACHE:
        out = subprocess.run(["arm-none-eabi-nm", str(ELF)], capture_output=True, text=True, check=True, timeout=120).stdout
        names: dict[str, int] = {}
        for line in out.splitlines():
            p = line.split()
            if len(p) == 3 and not p[2].startswith("$") and int(p[0], 16) >= 0x02000000:
                names[p[2].replace(".", "_")] = int(p[0], 16)      # nm shows a Thumb function without its low bit; an odd address is data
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
    full: int = 0         # the whole constant offset: literal plus every term that evaluates (an A_x - 0x2000780, an oS_F)
    iterms: tuple = ()    # the terms that do not evaluate: (text, scale) with the scale of `x * K` / `x << n`, else None
    hint: str = ""        # the bn6f field name of an o<Struct>_<Field> term
    unknown: bool = False # an o<Struct>_<Field> term that bn6f_syms.h does not define
    via: bool = False     # through a local pointer to the label (label_pointers)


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


def enum_constants(text: str) -> dict[str, int]:
    """The `enum { NAME = 8, NEXT };` constants of a part (a named stride or offset the part defines itself)."""
    out: dict[str, int] = {}
    for m in re.finditer(r"\benum\b[^{;]*\{([^}]*)\}", re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)):
        nxt = 0
        for item in m[1].split(","):
            mm = re.fullmatch(r"\s*([A-Za-z_]\w*)\s*(?:=\s*(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*)?\s*", item)
            if not mm:
                nxt = None
                continue
            nxt = int(mm[2], 0) if mm[2] else nxt
            if nxt is not None:
                out[mm[1]] = nxt
                nxt += 1
    return out


def const_value(t: str, local: dict, defines: dict, syms: dict, offsets: dict) -> int | None:
    """The number the C expression T evaluates to (numbers, the part's and the include files' constants, o<Struct>_<Field>
    offsets, `A_label` addresses, sizeof(uN), + - * / << >> | & and brackets), or None."""
    t = re.sub(r"\bsizeof\s*\(\s*(u8|s8|u16|s16|u32|s32)\s*\)", lambda m: str(int(m[1][1:]) // 8), t)
    t = re.sub(r"\(\s*(?:u8|u16|u32|s8|s16|s32|int|unsigned|uintptr_t)\s*\)", " ", t)
    out = []
    for tok in re.finditer(r"0[xX][0-9A-Fa-f]+[uUlL]*|\d+[uUlL]*|[A-Za-z_]\w*|<<|>>|\S", t):
        x = tok[0]
        if x[0].isdigit():
            out.append(str(int(re.sub(r"[uUlL]+$", "", x), 0)))
        elif x[0].isalpha() or x[0] == "_":
            if x in local:
                out.append(str(local[x]))
            elif x in defines:
                out.append(str(defines[x]))
            elif x in offsets:
                out.append(str(offsets[x][2]))
            elif x.startswith("A_") and x[2:] in syms:
                out.append(str(syms[x[2:]]))
            else:
                return None
        elif x in "+-*()|&" or x in ("<<", ">>"):
            out.append(x)
        elif x == "/":
            out.append("//")
        else:
            return None
    if not out:
        return None
    try:
        v = eval("".join(" " + o for o in out), {"__builtins__": {}}, {})
    except Exception:
        return None
    return v if isinstance(v, int) else None


def term_scale(t: str, local: dict, defines: dict, syms: dict, offsets: dict) -> int | None:
    """K when the index term T is `x * K`, `K * x` or `x << n` (K a constant): the stride the index steps by; else None."""
    import struct_pass as sp
    t = t.strip()
    while t.startswith("(") and sp.match_paren(t, 0) == len(t) - 1:
        t = t[1:-1].strip()
    const = lambda x: const_value(x, local, defines, syms, offsets)
    parts = sp.split_top(t, 0, len(t), "*")
    if len(parts) == 2:
        (a, b), (c, d) = parts
        ka, kb = const(t[a:b]), const(t[c:d])
        if kb is not None and ka is None:
            return kb
        if ka is not None and kb is None:
            return ka
    depth = 0
    for k, ch in enumerate(t):
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif depth == 0 and t.startswith("<<", k) and const(t[:k]) is None:
            n = const(t[k + 2:])
            if n is not None and 0 <= n < 16:
                return 1 << n
    return None


@dataclasses.dataclass
class PointerValue:
    """One value a local pointer takes: `p = A_label + i * 12 + 4` (a set) or `p += 12` (a step)."""
    label: str
    full: int                  # the constant part of the offset
    iterms: tuple              # the terms that do not evaluate: (text, scale)
    lo: int                    # the value's range in the text (the step's amount for a step)
    hi: int
    step: bool = False


LOCAL_U32 = re.compile(r"(?<![\w.(])(?:const\s+)?u32\s+(?=\w+\s*(?:=(?!=)|;|,))")


def label_pointers(text: str, b: str, lo: int, hi: int, consts: dict | None = None,
                   roots: set[str] = frozenset()) -> dict[str, list[PointerValue]]:
    """The `u32` locals of the function body B[lo:hi] whose every value is a data label plus an offset: `u32 entry = A_tbl
    + i * 12;`, `p += 2`, or another such local plus an offset. An access through one is an access of the label. A local
    with any other value (a call, a load, a parameter) or whose address is taken is not in the result. ROOTS: parameters
    that are bases too (tools/param_types.py), with the label `@name`."""
    import struct_pass as sp
    m, syms = sp.model(), label_addresses()
    if consts is None:
        consts = {**sp.local_defines(text), **enum_constants(text)}
    names: Counter = Counter()               # declared once in the function
    for d in LOCAL_U32.finditer(b, lo, hi):
        end = d.end()
        while end < hi and b[end] != ";":    # `u32 a, b = x;`
            end = sp.match_paren(b, end) + 1 if b[end] in "([{" else end + 1
        for x, y in sp.split_top(b, d.end(), end):
            if w := re.match(r"\s*(\w+)\s*(?:=(?!=)|$)", b[x:y]):
                names[w[1]] += 1
    head = b[max(0, b.rfind("}", 0, lo)):lo]
    raw: dict[str, list[tuple[bool, int, int]]] = {}
    for n in [n for n, k in names.items() if k == 1 and not re.search(rf"\b{re.escape(n)}\b", head)]:
        vals, ok = [], True
        for u in re.finditer(rf"(?<![\w.>]){re.escape(n)}\b", b[lo:hi]):
            at, end = lo + u.start(), lo + u.end()
            before, after = b[max(lo, at - 4):at].rstrip(), b[end:end + 4]
            if re.search(r"(?<!&)&$", before) or before.endswith("--") or re.match(r"\s*(?:--|[-*/%&|^]=|<<=|>>=)", after):
                ok = False
                break
            if before.endswith("++") or re.match(r"\s*\+\+", after):
                vals.append((True, -1, -1))
                continue
            s_ = re.match(r"\s*(\+?=)(?!=)", after)
            if s_:
                z = sp.expr_end(b, end + s_.end(), hi)
                vals.append((s_[1] == "+=", end + s_.end(), z))
        if ok and any(not v[0] for v in vals):
            raw[n] = vals
    out: dict[str, list[PointerValue]] = {}

    def parse(name: str, a: int, z: int) -> list[PointerValue] | None:
        """The values the expression B[a:z] can have (one per value of the local it is built on), None when it is not a label sum."""
        terms = sp.sum_terms(b, a, z)
        if not terms:
            return None
        bases, full, it, own = [], 0, [], False
        for x, y in terms:
            t = sp.unwrap_casts(b[x:y].strip())
            if t.startswith("A_") and t[2:] in syms and t not in m.io and t[2:] not in m.globals:
                bases.append([PointerValue(t[2:], 0, (), a, z)])
            elif t == name:
                own = True
            elif t in roots:
                bases.append([PointerValue("@" + t, 0, (), a, z)])
            elif t in out:
                bases.append(out[t])
            elif t in raw:
                return None                  # a later round, or never
            else:
                v = const_value(t, consts, m.defines, syms, m.offsets)
                if v is not None:
                    full += v
                else:
                    it.append((t, term_scale(t, consts, m.defines, syms, m.offsets)))
        if own and not bases:                # p = p + 12: a step
            if full:
                it.append((str(full), full))
            return [PointerValue("", 0, tuple(it), a, z, True)]
        if len(bases) != 1 or own:
            return None
        return [PointerValue(v.label, v.full + full, v.iterms + tuple(it), a, z) for v in bases[0]]

    for _ in range(4):
        for n, vals in raw.items():
            if n in out:
                continue
            got: list[PointerValue] = []
            for step, a, z in vals:
                if step:
                    if a < 0:
                        got.append(PointerValue("", 0, (("1", 1),), a, z, True))
                        continue
                    v = const_value(b[a:z], consts, m.defines, syms, m.offsets)
                    k = v if v is not None else term_scale(b[a:z], consts, m.defines, syms, m.offsets)
                    got.append(PointerValue("", 0, ((b[a:z].strip(), k),), a, z, True))
                else:
                    x = parse(n, a, z)
                    if x is None:
                        break
                    got += x
            else:
                labels = {v.label for v in got if v.label}
                if labels:                   # two tables read by one loop: the steps go with each
                    out[n] = [dataclasses.replace(v, label=lab) for lab in sorted(labels) for v in got if v.label in ("", lab)]
    return out


def pointer_offsets(values: list[PointerValue]) -> list[tuple[str, int, tuple]]:
    """(label, constant offset, index terms) for each place a local pointer can point to: each set, plus every step's scale."""
    out: dict = {}
    for lab in dict.fromkeys(v.label for v in values):
        mine = [v for v in values if v.label == lab]
        steps = tuple(t for v in mine if v.step for t in v.iterms)
        out |= dict.fromkeys((v.label, v.full, merge_scales(v.iterms + steps)) for v in mine if not v.step)
    return list(out)


def merge_scales(iterms: tuple) -> tuple:
    """Index terms of one scale are one index (`i * 12` and a step of 12); the smallest scale wins when the others are
    multiples of it (a row of 6 records of 4 bytes: the record is 4)."""
    scales = [k for _, k in iterms]
    if len(iterms) > 1 and all(scales):
        low = min(abs(k) for k in scales)
        if all(k % low == 0 for k in scales):
            return (next((t, abs(k)) for t, k in iterms if abs(k) == low),)
    return iterms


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
    enums = enum_constants(text) if re.search(r"\benum\b", text) else {}
    nl = [i for i, c in enumerate(text) if c == "\n"]
    import bisect
    for fn in lint.scan_file("part.c", text):
        if fn.kind != "typed" or fn.name.startswith("call_") or fn.exception:
            continue
        lo, hi = fn.body[0], fn.body[1] + 1
        local = sp.local_defines(text)
        consts = {**local, **enums}
        pointers = label_pointers(text, b, lo, hi, consts) if "A_" in b[lo:hi] else {}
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
            full, iterms, hint, unknown = 0, [], "", False
            via: list[PointerValue] = []
            for a, z in terms:
                t = sp.unwrap_casts(b[a:z].strip())
                if t.startswith("A_") and (t in m.io or t[2:] in m.globals):
                    labels.append("")
                elif t.startswith("A_") and t[2:] in syms:
                    labels.append(t[2:])
                elif t in pointers:
                    labels.append("*")
                    via = pointers[t]
                elif sp.NUM.fullmatch(t):
                    literal += sp.number(t)
                    full += sp.number(t)
                elif t in local or t in m.defines:
                    literal += local.get(t, m.defines.get(t, 0))
                    full += local.get(t, m.defines.get(t, 0))
                elif re.fullmatch(r"o[A-Z]\w*_\w+", t):
                    oname = True
                    if t in m.offsets:
                        full += m.offsets[t][2]
                        hint = hint or m.offsets[t][1]
                    else:
                        unknown = True
                else:
                    index = True
                    v = const_value(t, consts, m.defines, syms, m.offsets)
                    if v is not None:
                        full += v
                    else:
                        iterms.append((t, term_scale(t, consts, m.defines, syms, m.offsets)))
            if len(labels) != 1 or not labels[0]:
                continue
            line = bisect.bisect_left(nl, mm.start()) + 1
            for label, base, its in (pointer_offsets(via) if via else [(labels[0], 0, ())]):
                if only is not None and label not in only:
                    continue
                all_terms = merge_scales(its + tuple(iterms)) if via else tuple(iterms)
                out.append(Access(label, mm[1], int(mm[2]), literal + base, index or bool(its), oname, source, line,
                                  " ".join(text[mm.start():q + 1].split())[:100], feeds_call(b, lo, mm.start(), q + 1, hi),
                                  full + base, all_terms, hint, unknown, bool(via)))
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
    for path in sorted(GAME.rglob("*.c")):
        text = cformat.read(path, keep_lines=True)
        out += scan_text(text, cformat.game_name(path))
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
    record: "Record | None" = None
    was_record: bool = False   # judge() called it a record (stage A left it as it was)

    @property
    def declared(self) -> bool:
        return self.shape in ("array", "jump table", "scalar", "record", "record array")


def code_pointer(v: int) -> bool:
    return v & 1 and ROM_BASE <= v < ROM_BASE + len(rom())


def wide_stride(accesses: list[Access], elem: int) -> int | None:
    """The one stride every scaled index of ACCESSES has, when it is wider than ELEM bytes: records, not elements."""
    ks = {k for a in accesses for _, k in a.iterms}
    return ks.pop() if len(ks) == 1 and None not in ks and min(ks) > elem else None


BYTE_OFFSET = "an index that is not scaled by the width: it can be any byte offset, and an unaligned read rotates the value"


def byte_offsets(accesses: list[Access]) -> bool:
    return any(k is None or k % (a.width // 8) for a in accesses for _, k in a.iterms)


def data_pointer(v: int) -> bool:
    return v >> 24 in RAM_REGIONS or not v & 1 and ROM_BASE <= v < ROM_BASE + len(rom())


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
    if wide_stride(accesses, elem) and label not in declared() and not isinstance(
            infer_record(label, accesses, addr, sh.rom, gap(addr)), str):
        sh.ctype, sh.why = "", "one width, and a stride wider than it: a table of records"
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
        elif feeds and not (n and all(data_pointer(w) for w in words)):
            sh.shape, sh.why = "refused", ("a read of it feeds a call, so it must hold only Thumb code addresses in the ROM: "
                                           + (f"{n - run} of {n} words do not" if n else "its length is unknown (no next symbol within 16 KiB)"))
        elif sh.count == 1 and byte_offsets(accesses):       # one word read at a byte offset: a table of bytes
            sh.shape, sh.why = "refused", BYTE_OFFSET
        else:
            sh.checked = "reads do not feed a call: plain u32 table" if not feeds else \
                f"all {n} words are addresses of data (RAM, or even ROM addresses), passed to a handler: a u32 table"
    return sh


# ── records (stage B): a struct for the labels the accesses show are records ─────────────────────────────────

@dataclasses.dataclass
class Member:
    offset: int
    width: int                 # bits of one element
    signed: bool
    count: int | None = None   # elements of a byte array (indexed by a bare variable), else None
    name: str = ""

    @property
    def size(self) -> int:
        return self.width // 8 * (self.count or 1)

    @property
    def end(self) -> int:
        return self.offset + self.size

    @property
    def ctype(self) -> str:
        return CTYPE[(self.width, self.signed)]


@dataclasses.dataclass
class Record:
    label: str
    stride: int | None         # bytes between two records of a table; None for a single record
    size: int                  # sizeof the struct
    members: list
    checked: str = ""
    named: str = ""            # the struct of bn6f_structs.h it is an array of (known_struct)

    @property
    def type(self) -> str:
        return self.named or f"Rec_{self.label}"


def infer_record(label: str, accesses: list[Access], addr: int, rom_label: bool, size_of_symbol: int | None,
                 max_pad: int = MAX_PAD) -> Record | str:
    """The struct the ACCESSES of LABEL show, or the reason there is none. Stride: the constant the index is scaled by (every
    scaled index must agree; none means one record). Fields: every (offset, width, signedness) any access uses; an access
    with a bare variable index and 8 bits reads a byte array. Gaps are padding, and a union holds the fields that read
    the same bytes at different widths (see `body`)."""
    stride: int | None = None
    fields: dict[tuple[int, int], dict] = {}
    arrays: dict[int, str] = {}
    for a in accesses:
        if a.unknown:
            return "an o<Struct>_<Field> offset that bn6f_syms.h does not define"
        if len(a.iterms) > 1:
            return "more than one index term: a variable offset inside the record"
        if a.full < 0:
            return "a negative offset"
        w = a.width
        if a.iterms:
            _, k = a.iterms[0]
            if k is None:
                if w != 8:
                    return f"a {w}-bit access indexed by a variable that is not scaled: the element size is unknown"
                arrays.setdefault(a.full, a.hint)
                continue
            if stride not in (None, k):
                return f"two strides, {stride} and {k}"
            stride = k
        key = (a.full, w)
        f = fields.setdefault(key, {"signed": True, "hint": ""})
        f["signed"] &= a.op == "LDS"
        f["hint"] = f["hint"] or a.hint
    if stride is not None:            # `A_t + 12` with a stride of 12 and no index: the second record's first field
        for a in accesses:
            if not a.iterms and a.full >= stride:
                f = fields.pop((a.full, a.width), None)
                if f and (a.full % stride, a.width) not in fields:
                    fields[(a.full % stride, a.width)] = f
    if stride is not None and arrays:
        return "a byte-indexed array and a stride in one label"
    if len(arrays) > 1:
        return "two byte-indexed arrays"
    if rom_label and any(a.op == "ST" for a in accesses):
        return "a store to cartridge ROM"
    for (off, w) in fields:
        if off % (w // 8):
            return f"a {w}-bit field at {off:#x} that is not aligned to its width"
    wide = max([w for _, w in fields] + [8])
    if addr % (wide // 8):
        return f"the label's address {addr:#x} is not aligned to its {wide}-bit field"
    members = [Member(off, w, f["signed"], None, f["hint"]) for (off, w), f in fields.items()]
    if stride is not None:
        for m in members:
            if m.end > stride:
                return f"a field at {m.offset:#x} ({m.width} bits) ends past the stride {stride}: the table starts inside a larger record"
        if stride % (wide // 8):
            return f"the stride {stride} is not a multiple of the widest field ({wide // 8} bytes)"
        size = stride
    else:
        end = max([m.end for m in members] + [0])
        for off, hint in arrays.items():
            if size_of_symbol is None:
                return "a byte array of unknown length (no next symbol)"
            total = max(size_of_symbol, end)
            if total - off < 1:
                return "a byte array that starts past the symbol"
            members = [m for m in members if not (m.width == 8 and off <= m.offset < total)]   # a byte read in the array is an element
            members.append(Member(off, 8, False, total - off, hint))
        end = max([m.end for m in members] + [0])
        size = -(-end // (wide // 8)) * (wide // 8)
    if size <= 0:
        return "no field"
    far = max(((b.offset - a.end, a) for a, b in zip(sorted(members, key=lambda m: m.offset), sorted(members, key=lambda m: m.offset)[1:])), default=(0, None), key=lambda x: x[0])
    if far[0] > max_pad:
        return f"a field {far[0]:#x} bytes after the previous one: the read is of another object, not a field of this record"
    if addr >> 24 in ROM_REGIONS and addr - ROM_BASE + size > len(rom()):
        return "the record ends past the end of the ROM"
    name_members(members)
    members.sort(key=lambda m: (m.offset, -m.size, m.name))
    inside = [n for n, ad in elf_symbols()[0].items() if addr < ad < addr + size and n != label]
    checked = (f"stride {stride}, " if stride else "single record, ") + f"{size} bytes, {len(members)} fields at offsets " \
        + ", ".join(f"{m.offset:#x}/{m.width}" for m in members[:8]) + ("..." if len(members) > 8 else "")
    if inside:
        checked += f"; its bytes also hold {len(inside)} other symbol(s) of bn6f.elf (" + ", ".join(sorted(inside)[:4]) + ("..." if len(inside) > 4 else "") + ")"
    if addr >> 24 in ROM_REGIONS:
        checked += f"; the {'first record' if stride else 'record'} lies inside the ROM ({addr - ROM_BASE + size} of {len(rom())} bytes)"
    if stride is not None:
        n = size_of_symbol // stride if size_of_symbol and size_of_symbol >= stride and size_of_symbol % stride == 0 else None
        checked += f"; the symbol is {size_of_symbol} bytes" + (f" = {n} records" if n else ", not a whole number of records: the table is unsized")
    return Record(label, stride, size, members, checked)


def name_members(members: list[Member]) -> None:
    """unk_<hex offset>, or the bn6f field name of an o<Struct>_<Field> offset; a second member at one offset takes the type as a suffix."""
    used: set[str] = set()
    for m in sorted(members, key=lambda m: (m.offset, -m.size)):
        base = m.name if m.name and re.fullmatch(r"[A-Za-z_]\w*", m.name) and not m.name.startswith("pad_") else f"unk_{m.offset:02X}"
        name = base
        if name in used:
            name = f"{base}_{m.ctype}"
        while name in used:
            name += "_"
        used.add(name)
        m.name = name


def clusters(members: list[Member]) -> list[list[Member]]:
    """The members grouped by overlapping bytes: a group of two or more is a union."""
    out: list[list[Member]] = []
    end = -1
    for m in sorted(members, key=lambda m: (m.offset, -m.size)):
        if out and m.offset < end:
            out[-1].append(m)
            end = max(end, m.end)
        else:
            out.append([m])
            end = m.end
    return out


def member_line(m: Member, indent: str) -> str:
    return f"{indent}{m.ctype} {m.name}{f'[{m.count}]' if m.count else ''};   /* 0x{m.offset:02X} */"


def body(rec: Record) -> list[str]:
    """The lines of the struct: members in offset order, `u8 pad_XX[n]` over each gap, a union (of anonymous structs that
    pad each member to its offset) where members overlap. Each member line says its offset."""
    lines: list[str] = []
    pos = 0

    def pad(at: int, n: int, indent: str, tag: str = "") -> str:
        return f"{indent}u8 pad_{at:02X}{tag}[{n}];   /* 0x{at:02X} */"

    for group in clusters(rec.members):
        start = group[0].offset
        if start > pos:
            lines.append(pad(pos, start - pos, "    "))
        if len(group) == 1:
            lines.append(member_line(group[0], "    "))
        else:
            lines.append("    union {")
            for k, m in enumerate(group):       # the pads of the anonymous structs share one namespace: each has its own name
                if m.offset == start:
                    lines.append(member_line(m, "        "))
                else:
                    lines += ["        struct {", pad(start, m.offset - start, "            ", f"_{k}"), member_line(m, "            "), "        };"]
            lines.append("    };")
        pos = max(m.end for m in group)
    if pos < rec.size:
        lines.append(pad(pos, rec.size - pos, "    "))
    return lines


def typedef_text(rec: Record, address: int) -> str:
    """The typedef and its static asserts (sizeof and every member's offset), as bn6f_records.h keeps them."""
    out = [f"/* 0x{address:08X} {rec.label}: {'a table of records, stride ' + str(rec.stride) if rec.stride else 'one record'}, "
           f"{rec.size} bytes; field names are offsets, not meanings (python3 tools/data_types.py show {rec.label}) */",
           f"typedef struct {rec.type} {{"] + body(rec) + [f"}} {rec.type};",
           f"_Static_assert(sizeof({rec.type}) == {rec.size}, \"{rec.type}\");"]
    out += [f"_Static_assert(offsetof({rec.type}, {m.name}) == 0x{m.offset:X}, \"{rec.type}.{m.name}\");" for m in rec.members]
    return "\n".join(out) + "\n"


def known_struct(rec: Record, accesses: list[Access]) -> str:
    """The struct of bn6f_structs.h whose o<Struct>_<Field> offsets the accesses use, when the stride is its size and it has
    every field: the table is an array of it. Else "" (a Rec_ type)."""
    import struct_pass as sp
    m = sp.model()
    names = {m.canon(m.offsets[t][0]) for a in accesses for t in re.findall(r"\bo[A-Z]\w*_\w+", a.code) if t in m.offsets}
    if len(names) != 1 or rec.stride is None:
        return ""
    name = names.pop()
    fits = all(m.at_offset(name, x.offset, x.width) for x in rec.members)
    return name if m.sizes.get(name) == rec.stride and fits else ""


def finalize(sh: Shape) -> Shape:
    """Stage B: a label judge() left as a record gets its struct, or is refused with the reason."""
    if sh.shape != "record":
        return sh
    sh.was_record = True
    r = infer_record(sh.label, sh.accesses, sh.address, sh.rom, gap(sh.address))
    fixed = [a for a in sh.accesses if not a.iterms]
    if isinstance(r, str) and "index" in r and 2 * len(fixed) >= len(sh.accesses) and any(a.full for a in fixed):
        # one record with a table inside it: the fields at fixed offsets get names, the indexed accesses stay LD/ST
        r = infer_record(sh.label, fixed, sh.address, sh.rom, gap(sh.address), 0x1000)     # the table fills the gap
        if not isinstance(r, str):
            r.checked += f"; {len(sh.accesses) - len(fixed)} accesses with an index into it are not described"
    if isinstance(r, str):
        sh.shape, sh.why = "refused", f"record: {r}"
        return sh
    r.named = known_struct(r, sh.accesses)
    sh.record, sh.ctype, sh.checked = r, r.type, r.checked
    sh.count = None
    if r.stride:
        g = gap(sh.address)
        sh.count = g // r.stride if g and g >= r.stride and g % r.stride == 0 else None
    sh.shape = "record array" if r.stride else "record"
    return sh


def shapes(attempts: bool = True) -> dict[str, Shape]:
    by: dict[str, list[Access]] = defaultdict(list)
    for a in tree_accesses() + (attempt_accesses() if attempts else []):
        by[a.label].append(a)
    return {k: finalize(judge(k, v)) for k, v in sorted(by.items())}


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
#include "bn6f_records.h"
#include <stdint.h>

"""

RECORDS_TOP = """/* Record types of the data labels bn6f_data.h declares as records (generated by tools/data_types.py header; do not edit).
 *
 * A record is a label whose accesses show a struct: a stride from the index scaling, a field for every offset and width
 * any reader uses, `u8 pad_XX[n]` over each gap, a union where two readers read the same bytes at different widths.
 * Field names are `unk_<hex offset>` (or bn6f's name of an o<Struct>_<Field> offset): a hypothesis of the layout, not a
 * meaning. sizeof and every offset are checked by the static asserts. Why each is a record, and how to check it:
 * python3 tools/data_types.py show LABEL, and symbols/db/LABEL.yaml. Read by tools/struct_pass.py. */
#pragma once
#include "cpu.h"
#include <stddef.h>

"""

BLOCK = re.compile(r"(?:^/\*[^\n]*\*/\n)?^typedef struct (\w+) \{\n.*?^\} \1;\n(?:_Static_assert\([^\n]*\n)+", re.M | re.S)


def declaration(sh: Shape) -> str:
    const = "const " if sh.rom else ""
    if sh.shape in ("scalar", "record"):
        body = f"(*({const}{sh.ctype} *)(uintptr_t)A_{sh.label})"
        note = "scalar" if sh.shape == "scalar" else "record"
    elif sh.shape == "record array":
        body = f"(({const}{sh.ctype} *)(uintptr_t)A_{sh.label})"
        note = "record array" + (f", {sh.count} entries" if sh.count is not None else ", unsized") + f", stride {sh.record.stride}"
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
            rows.append((int(m["at"], 16), m[0]))
            have.add(m[1])
    rows += [(sh.address, declaration(sh)) for sh in decl if sh.label not in have]
    lines = [HEADER_TOP.rstrip("\n"), ""] + [line for _, line in sorted(rows)]
    return "\n".join(lines) + "\n"


def render_records(decl: list[Shape], path: Path = RECORDS) -> str:
    """The records header: every typedef of PATH as it is (installed C reads the fields by these names), then one typedef
    per new record."""
    blocks: dict[str, tuple[int, str]] = {}
    if path.exists():
        for m in BLOCK.finditer(path.read_text()):
            at = re.match(r"/\* 0x([0-9A-Fa-f]{8}) ", m[0])
            blocks[m[1]] = (int(at[1], 16) if at else 0, m[0])
    for sh in decl:
        if sh.record and not sh.record.named and sh.record.type not in blocks:
            blocks[sh.record.type] = (sh.address, typedef_text(sh.record, sh.address))
    text = "\n".join(t for _, t in sorted(blocks.values(), key=lambda x: x[0]))
    ahead = sorted(blocks.keys() & set(re.findall(r"^\s+(?:const )?(\w+) \*\w+;", text, re.M)))      # a member that points to a record (tools/value_types.py)
    return RECORDS_TOP + "".join(f"typedef struct {t} {t};\n" for t in ahead) + ("\n" if ahead else "") + text


DECL = re.compile(r"^#define (\w+) \((?:\*\(|\()(const )?(\w+) \*(?P<elements>(?:const )?\*)?\)\(uintptr_t\)A_(?P<label>\w+)\)\)?[ \t]*/\* 0x(?P<at>[0-9A-Fa-f]+) (?P<shape>[a-z ]+?)(?:, (?P<n>\d+) entries|, unsized)?(?:, stride (?P<stride>\d+))?[ \t]*\*/$", re.M)


@dataclasses.dataclass
class Decl:
    name: str
    ctype: str
    const: bool
    address: int
    shape: str                 # array | jump table | scalar | record | record array (ctype is then the struct)
    count: int | None
    stride: int | None = None  # record array: the struct's size
    pointee: str | None = None # a table of pointers (tools/value_types.py): what its elements point to; ctype is u32


def declared(path: Path = HEADER) -> dict[str, Decl]:
    """The declarations of a header text (what struct_pass reads)."""
    out = {}
    if path.exists():
        for m in DECL.finditer(path.read_text()):
            # `(BattleObject *const *)`: a table of words that point to BattleObjects; `(BattleObject **)`: the same in RAM
            table = bool(m["elements"])
            out[m[1]] = Decl(m[1], "u32" if table else m[3], m["elements"] == "const *" if table else bool(m[2]), int(m["at"], 16), m["shape"].strip(),
                             int(m["n"]) if m["n"] else None, int(m["stride"]) if m["stride"] else None, m[3] if table else None)
    return out


def record_sizes(path: Path = RECORDS) -> dict[str, int]:
    """Rec_<label> -> sizeof, from the header's static asserts."""
    return {m[1]: int(m[2]) for m in re.finditer(r"^_Static_assert\(sizeof\((\w+)\) == (\d+),", path.read_text(), re.M)} if path.exists() else {}


# ── symbols/db ─────────────────────────────────────────────────────────────────────────────────────────────

def evidence_text(sh: Shape, indent: str = "") -> str:
    sites = Counter(a.source.replace(" (attempt)", "") for a in sh.accesses)
    first = "; ".join(f"{a.source}:{a.line} {a.code}" for a in sh.accesses[:2])
    widths = f"{sh.accesses[0].width}-bit"
    if sh.record:
        r = sh.record
        fields = ", ".join(f"{m.name} {m.ctype}{f'[{m.count}]' if m.count else ''} at {m.offset:#x}" for m in r.members)
        detail = (f"Typed as {r.type}, {'a table of records (stride ' + str(r.stride) + ')' if r.stride else 'one record'} of {r.size} bytes "
                  f"({'const, ' if sh.rom else ''}{len(sh.accesses)} accesses of {'/'.join(str(w) for w in sorted({a.width for a in sh.accesses}))} bits "
                  f"in {len(sites)} places of the typed C: {first}). Fields (an offset name, not a meaning): {fields}. {r.checked}. "
                  f"The type is in cport/include/{'bn6f_structs.h' if r.named else 'bn6f_records.h'} and the label in cport/include/bn6f_data.h; tools/struct_pass.py rewrites the reads.")
        result = f"{sh.shape}, {r.type}, {r.size} bytes, {len(r.members)} fields" + (f", {sh.count} entries" if sh.count is not None else "")
        ev = {"method": "data-inspection", "date": TODAY, "detail": detail,
              "reproduce": f"python3 tools/data_types.py show {sh.label}", "result": result}
        import yaml
        text = yaml.safe_dump([ev], sort_keys=False, width=110, allow_unicode=True)
        return "".join(indent + l + "\n" for l in text.splitlines())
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
    what = {"scalar": f"{sh.ctype} scalar", "array": f"array of {sh.ctype}", "jump table": "jump table (Thumb code addresses)",
            "record": f"record ({sh.ctype})", "record array": f"table of records ({sh.ctype}, stride {sh.record.stride if sh.record else ''})"}[sh.shape]
    widths = "/".join(str(w) for w in sorted({a.width for a in sh.accesses}))
    entry = {"name": sh.label, "address": f"0x{sh.address:08X}", "kind": "data" if sh.rom else "ram",
             "previous_names": [], "status": "probable",
             "summary": f"{'Constant ' if sh.rom else ''}{what} read by the typed C ({len(sh.accesses)} accesses of "
                        f"{widths} bits); the type is the shape of the accesses, the meaning is not named yet."}
    text = yaml.safe_dump(entry, sort_keys=False, width=110, allow_unicode=True)
    text += "evidence:\n" + evidence_text(sh)
    text += "open_questions:\n- what the elements mean (name the label and its elements)\nsources:\n- tools/data_types.py (2026-12-18, goal item 7" + ("b" if sh.record else "a") + ")\n"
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


def reads_a_record(text: str) -> bool:
    """Whether the part reads a label that bn6f_data.h declares as a record (stage B)."""
    have = {n for n, d in declared().items() if d.shape.startswith("record")}
    return any(a.label in have for a in scan_text(text, "x"))


def stock(write: bool, names: list[str], jobs: int = 4, records: bool = False) -> list[str]:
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
        if only_data_reads(text) is None or (records and not reads_a_record(text)):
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
    if write and records:
        (IDIOM / "records-stock.names").write_text("".join(f"{n}\n" for n in got))
    return got


# ── commands ───────────────────────────────────────────────────────────────────────────────────────────────

def cmd_scan(a: argparse.Namespace) -> None:
    sh, _ = decide(not a.no_attempts)
    c = Counter(s.shape for s in sh.values())
    print(f"{len(sh)} data labels read by LD/ST in typed C ({'tree and failed attempts' if not a.no_attempts else 'tree only'})")
    for k in ("array", "jump table", "scalar", "record", "record array", "refused"):
        print(f"  {k:12} {c[k]:5} labels, {sum(len(s.accesses) for s in sh.values() if s.shape == k):6} accesses")
    was = [s for s in sh.values() if s.was_record]
    print(f"  of those, {len(was)} labels were records for stage A ({sum(len(s.accesses) for s in was)} accesses): "
          f"{sum(1 for s in was if s.record)} have a struct, {sum(1 for s in was if not s.record)} refused")
    for w, n in Counter(s.why.removeprefix("record: ").split(" (")[0][:70] for s in was if not s.record).most_common():
        print(f"    {n:4}  {w}")
    why = Counter(s.why.split(":")[0].split(" 0x")[0][:60] for s in sh.values() if s.shape == "refused" and not s.was_record)
    print("  refused for another reason:")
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
        sh = finalize(sh)
        if sh.record:
            print(f"{sh.shape} {sh.record.type}{'' if sh.count is None else f', {sh.count} entries'}; {sh.checked}")
            print("\n".join(["typedef struct {"] + body(sh.record) + ["} " + sh.record.type + ";"]))
        elif sh.shape == "refused" and sh.was_record:
            print(f"record refused: {sh.why}")
        elif sh.ctype:
            print(f"type {sh.ctype}{'' if sh.count is None else f', {sh.count} entries'}; {sh.checked or 'no ROM check needed'}")
    else:
        print(f"{a.label} at {have.address:#010x}: declared {have.shape} of {have.ctype}"
              f"{'' if have.count is None else f', {have.count} entries'} (its reads are not in the tree now)")
        if have.shape.startswith("record") and RECORDS.exists():
            m = re.search(rf"^typedef struct {have.ctype} \{{\n.*?^\}} {have.ctype};", RECORDS.read_text(), re.S | re.M)
            print(m[0] if m else f"{have.ctype}: not in {RECORDS.name}")
    addr = (mine and sh.address) or have.address
    if addr >> 24 in ROM_REGIONS and not (have and have.shape.startswith("record")) and not (mine and sh.record):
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
    print(f"{len(decl)} declarations: {c['array']} arrays, {c['jump table']} jump tables, {c['scalar']} scalars, "
          f"{c['record']} records, {c['record array']} tables of records")
    new = [s for s in decl if s.label not in declared()]
    print(f"{len(new)} new: " + ", ".join(f"{k} {v}" for k, v in Counter(s.shape for s in new).items()))
    if a.write:
        HEADER.write_text(text)
        RECORDS.write_text(render_records(decl))
        print(f"wrote {HEADER.relative_to(ROOT)} and {RECORDS.relative_to(ROOT)}")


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


def record_counts(after: bool = False) -> dict:
    """Stage B's measure. Record-style reads: the LD/ST accesses of the labels judge() calls a record (the tree, and the
    failed idiomatic attempts); blocked parts: failed attempts whose only idiomatic blocker is data-label reads and
    that read at least one such label. With AFTER the tree and the attempts are first rewritten in memory by
    tools/struct_pass.py (nothing is installed): what is left once the declared records are used."""
    sh, _ = decide()
    rec = {k for k, s in sh.items() if s.was_record}
    refused = {k for k in rec if sh[k].shape == "refused"}
    out: dict = {"labels": len(rec), "structs": len(rec) - len(refused), "refused": Counter(sh[k].why.split(": ", 1)[-1].split(" (")[0][:70] for k in refused)}
    mine = lambda text, src: [x for x in scan_text(text, src) if x.label in rec]
    tree = 0
    if after:
        import struct_pass as sp
        texts = [p.new for p in sp.plans(GAME)]
        tree = sum(len(mine(t, "x")) for t in texts)
    else:
        tree = len([x for x in tree_accesses() if x.label in rec])
    att, blocked, names = 0, 0, []
    for name, (f, _) in failed_attempts().items():
        text = f.read_text()
        if after:
            import struct_pass as sp
            text = sp.rewrite_part("/* ── x ── */\n" + text)[0].split("\n", 1)[1]
        att += len(mine(text, name))
        if only_data_reads(text) is not None and mine(text, name):
            blocked += 1
            names.append(name)
    out.update(tree_reads=tree, attempt_reads=att, blocked_parts=blocked, blocked_names=names)
    return out


def cmd_count(a: argparse.Namespace) -> None:
    c = count(Path(a.list) if a.list else None)
    n = sum(len(v) for k, v in c.items() if k != "other")
    print(f"{n} parts fail idiomatic only on data-label reads "
          f"({len(c['table'])} table reads, {len(c['scalar'])} scalar reads, {len(c['both'])} both); "
          f"{len(c['other'])} other failed attempts")
    for after in ((False, True) if a.after else (False,)):
        r = record_counts(after)
        print(f"record-style reads {'after the pass (in memory)' if after else 'now'}: {r['tree_reads']} in the tree, {r['attempt_reads']} in "
              f"failed attempts; {r['blocked_parts']} failed parts fail only on data-label reads that include a record read "
              f"({r['structs']} of {r['labels']} record labels have a struct; refused: {dict(r['refused'])})")


def cmd_stock(a: argparse.Namespace) -> None:
    got = stock(a.write, a.names, a.jobs, a.records)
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
    print(f"{len(list(game.rglob('*.c')))} files: {len(bad)} do not compile")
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
    p.add_argument("--after", action="store_true", help="also count after struct_pass rewrote the tree and the attempts in memory")
    p.set_defaults(f=cmd_count)
    p = sub.add_parser("stock")
    p.add_argument("--write", action="store_true")
    p.add_argument("-j", "--jobs", type=int, default=4)
    p.add_argument("--records", action="store_true", help="only parts that read a record label (stage B); --write lists the names in records-stock.names")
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
