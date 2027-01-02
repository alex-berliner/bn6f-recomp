#!/usr/bin/env python3
"""The project's north star in one percentage: how well the game is documented and how far its C has come.

  tools/north_star.py          print both halves, the overall percentage, the change since the last
                               recorded run, and record this run (build/north-star-levels.tsv)
  tools/north_star.py --dry    print only, record nothing

Both halves give each item a level, worth 0, 1/3, 2/3 or 1 (user, 2026-12-10).

Symbols documented: every label counts once (a function is a lifted unit; a struct field is a field of
bn6f/include/structs/*.inc; a data label is a label in bn6f/data/**/*.s). A loc_ label there is a branch target
inside one routine, not data, and does not count (user, 2026-12-24); documenting them is future work. The level:
  0    a placeholder name (sub_/loc_/nullsub_/thumb_, Unk_XX, byte_/word_/off_/...+address) with no entry
  1/3  hypothesis: an entry with status hypothesis, or a real name with no symbols/db entry (a name
       nobody recorded evidence for, which is what a hypothesis is)
  2/3  probable: an entry with status probable
  1    confirmed: an entry with status confirmed (§6: seen at runtime)
The entry is symbols/db/NAME.yaml; a placeholder with an entry counts by the entry's status.

C conversion: every lifted function counts once. Its level:
  0    lifted only
  1/3  register form: readable C that works on the guest registers
  2/3  typed C: a thin adapter over a typed C function
  1    idiomatic: typed C that passes idiomatic() (idiomatic(): the criteria are in its docstring), and whose
       part makes no GUEST_CALL at all: every callee is reached by a direct typed C call, not through a
       generated call_ wrapper (strict level, 2026-12-10)

Dead code (user, 2026-12-20): a lifted unit that symbols/coverage-exclude.tsv marks unused, unreachable or
Gregar-only can never run, so it cannot be tested and its body does not matter. Its level 3 is the interface
only: once it is typed C (a typed function with a signature behind a thin adapter, so any caller could call it
directly) it counts as idiomatic, whatever its body. dead_code() lists these units. Link cable code counts as
live code.

A function that lives only inside a converted subsystem (a static typed function its file calls directly, with no
adapter: the title screen, cport/src/game/menu/start_screen.c) is typed C: level 2. internal_typed() lists these.

Wireless-adapter code is out of scope (user, 2026-12-20): a lifted unit that symbols/coverage-exclude.tsv marks
wireless (only a GBA wireless adapter session runs it; tools/wireless_reach.py) counts in neither half. It stays
in the refactor work; it just does not move the north star. out_of_scope() lists these units.
The overall percentage is the mean of the two halves. The earlier measure (a symbol done when named with
an entry, C done when typed) is printed as "before levels" and kept in build/north-star.tsv's columns.
"""
from __future__ import annotations

import argparse
import bisect
import datetime as dt
import os
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import cformat  # noqa: E402
import funcindex  # noqa: E402
import project_stats  # noqa: E402

HISTORY = ROOT / "build" / "north-star-levels.tsv"
FUNC_PLACEHOLDER = re.compile(r"^(sub|loc|nullsub|thumb)_")
FIELD_PLACEHOLDER = re.compile(r"(Unk|unk)_?[0-9a-fA-F]{2,3}\b")
DATA_PLACEHOLDER = re.compile(r"^(byte|hword|word|dword|off|unk|stru|jt|a|asc|loc|sub)_[0-9A-Fa-f]{5,}$")
FIELD = re.compile(r"^\s*u(?:0|8|16|32)\s+(\w+)", re.M)
LABEL = re.compile(r"^(\w+)::?", re.M)
BRANCH_TARGET = re.compile(r"^loc(ret)?_[0-9A-Fa-f]{5,}$")      # a jump point inside a routine: no symbol of its own
STATUS = re.compile(r"^status:\s*(\w+)", re.M)
LEVEL = {"hypothesis": 1, "probable": 2, "confirmed": 3}
SYM_LEVELS = ("none", "hypothesis", "probable", "confirmed")
C_LEVELS = ("lifted only", "register form", "typed", "idiomatic")


DEAD = ("unused", "unreachable", "gregar")
OUT_OF_SCOPE = ("wireless",)


def units_of_class(classes: tuple[str, ...]) -> set[str]:
    """Lifted units that start at a symbols/coverage-exclude.tsv function whose class is in CLASSES. Matched by
    address, so a rename since the file was written does not matter."""
    by_start = {lo & ~1: n for n, (lo, _hi) in funcindex.unit_ranges(funcindex.LIFTED_DIR).items()}
    out = set()
    for line in (ROOT / "symbols/coverage-exclude.tsv").read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            addr, _name, reason = line.split("\t", 2)
            if reason.split(":", 1)[0].strip() in classes and (int(addr, 16) & ~1) in by_start:
                out.add(by_start[int(addr, 16) & ~1])
    return out


def out_of_scope() -> set[str]:
    """Lifted units whose coverage-exclude class is wireless: code only a GBA wireless adapter session runs. They
    count in neither half (user, 2026-12-20)."""
    return units_of_class(OUT_OF_SCOPE)


def dead_code() -> set[str]:
    """Lifted units that start at a symbols/coverage-exclude.tsv function whose class is unused, unreachable or
    gregar: code no single Falzar player can run (user, 2026-12-20). Matched by address, so a rename since the
    file was written does not matter."""
    return units_of_class(DEAD)


def statuses() -> dict[str, str]:
    """symbols/db entry name -> its status (read with a regex: 15,000 YAML parses would take a minute)."""
    out = {}
    for p in (ROOT / "symbols/db").glob("*.yaml"):
        m = STATUS.search(p.read_text(errors="replace"))
        out[p.stem] = m[1] if m else ""
    return out


def level(name: str, placeholder: bool, status: dict[str, str]) -> int:
    if name in status:
        return LEVEL.get(status[name], 1)
    return 0 if placeholder else 1


def field_levels(fields: list[str], st: dict[str, str]) -> list[int]:
    """One level per field. An entry is named for the bare field (`Name`, a name used by one struct) or for the struct field
    (`oStruct_Name`, the form for names shared by several structs and for placeholders); a field takes the higher of its two.
    A bare name used by several structs counts for each struct that has no entry of its own."""
    from collections import defaultdict
    sys.path.insert(0, str(ROOT / "tools"))
    import name_data
    by = defaultdict(list)
    for f in name_data.parse_structs(placeholders=True):
        by[f["field"]].append(f["sym"])
    out = []
    for name, total in Counter(fields).items():
        ph = bool(FIELD_PLACEHOLDER.search(name))
        syms = by.get(name, [])
        bare = level(name, False, st) if name in st else None
        lv = []
        for s in syms:
            own = level(s, False, st) if s in st else None
            lv.append(max(x for x in (own, bare) if x is not None) if own is not None or bare is not None else (0 if ph else 1))
        lv += [bare if bare is not None else (0 if ph else 1)] * (total - len(syms))
        out += lv
    return out


def symbols() -> tuple[dict[str, Counter], float]:
    """Per kind (functions, struct fields, data labels): how many items sit at each level 0 to 3; and the earlier
    measure for comparison (a function done when named with an entry, a field or label when named)."""
    st = statuses()
    gone = out_of_scope()
    units = [n for n in funcindex.unit_ranges(funcindex.LIFTED_DIR) if n not in gone]
    fields = [m[1] for p in sorted((ROOT / "bn6f/include/structs").glob("*.inc"))
              for m in FIELD.finditer(re.sub(r"/\*.*?\*/", "", p.read_text(errors="replace"), flags=re.S))]      # a macro in a comment declares nothing
    labels = {m[1] for p in sorted(set((ROOT / "bn6f/data").rglob("*.s")))
              for m in LABEL.finditer(p.read_text(errors="replace")) if not BRANCH_TARGET.match(m[1])}
    levels = {
        "functions": Counter(level(n, bool(FUNC_PLACEHOLDER.match(n)), st) for n in units),
        "struct fields": Counter(field_levels(fields, st)),
        "data labels": Counter(level(n, bool(DATA_PLACEHOLDER.match(n)), st) for n in labels),
    }
    done = (sum(1 for n in units if not FUNC_PLACEHOLDER.match(n) and n in st)
            + sum(1 for f in fields if not FIELD_PLACEHOLDER.search(f))
            + sum(1 for n in labels if not DATA_PLACEHOLDER.match(n)))
    return levels, 100 * done / (len(units) + len(fields) + len(labels))


PART_HEADER = re.compile(r"^/\* ── (\w+) ── \*/", re.M)
MEMORY_ACCESS = re.compile(r"\b(?:LD|LDS|ST)(?:8|16|32)\s*\(")
BARE_OFFSET = re.compile(r"(?<![\w.*<])[+-]\s*(?:\(\w+\)\s*)?(0[xX][0-9A-Fa-f]+|[1-9]\d*)[uUlL]*\b(?!\s*(?:<<|\*))")
REGISTER_NAME = re.compile(r"\b(?:entry_)?(?:r(?:1[0-2]|\d)|lr|sp|pc)\b")
CRITERIA = ("guest register or flag", "GUEST_CALL", "bare numeric offset in LD/ST", "goto", "register-named value",
            "hidden offset in LD/ST", "toolkit parameter (r10 is the global A_eToolkit)",
            "LD/ST memory macro (read and write struct fields, typed globals and arrays)",
            "address arithmetic with an o<Struct>_<Field> offset (use the struct member)",
            "hardware register by address (use the REG_* definitions)",
            "magic number (name the constant: an enum, a #define or a static const)",
            "guest address cast G(T, x) (a struct pointer is a real C pointer: the field, parameter or local has the type T *)")
GUEST_CAST = re.compile(r"\bG\s*\(")
# The struct rule (2026-12-11): memory is read and written as C struct fields, typed globals and arrays
# (cport/include/bn6f_structs.h, tools/abi/gen_structs.py). An o<Struct>_<Field> constant is an offset into a
# struct: `A_eX + oX_Y`, `base + oX_Y` and `LD32(p + oX_Y)` all stand for `x.Y` / `p->Y`.
OFFSET_NAME = re.compile(r"\bo[A-Z][A-Za-z0-9]*_\w+\b")
IO_ADDRESS = re.compile(r"\b0[xX]04[0-9A-Fa-f]{6}[uU]?\b")
_IO_NAMES: re.Pattern | None = None
# The magic-number rule (2026-12-11, user): a literal other than 0, 1 and -1 stands for something (an action id,
# an animation id, a frame count, a mask, a stride) and has a name. magic_numbers() lists the ones that do not.
NUMBER = re.compile(r"(?<![\w.])(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*(?![\w.])")
NAMING_SPAN = re.compile(r"\benum\b[^{;]*\{[^}]*\}"                    # enum { A = 4, B = 8 }
                         r"|(?m:^[ \t]*#[ \t]*define\b(?:[^\n]*\\\n)*[^\n]*)"   # #define X 4
                         r"|(?m:^[ \t]*(?:static[ \t]+)?const\b[^;]*;)")      # static const u32 X = 4;
WIDTH_MASK = re.compile(r"(?:&\s*$|^\s*&)")
SHIFT_COUNT = re.compile(r"(?:<<|>>)=?\s*$")


def magic_numbers(text: str) -> list[tuple[int, str]]:
    """(offset, literal) of every magic number in C TEXT (comments and strings already blanked): an integer
    literal other than 0 and 1 (a -1 is the literal 1 with a minus) that is not
      - the right operand of a shift (`x << 8`, `y >> 4`),
      - inside a naming statement: an enum body, a #define, a `static const` / `const` declaration,
      - a whole-width truncation mask next to `&`: 0xFF, 0xFFFF or 0xFFFFFFFF (`value & 0xFF`).
    Every other literal (array sizes and indices, loop bounds, strides, field masks, ids, counts) is magic:
    the user wants names (the inventory is tools/constants.py)."""
    blank = list(text)
    for m in NAMING_SPAN.finditer(text):
        blank[m.start():m.end()] = " " * (m.end() - m.start())
    code = "".join(blank)
    out = []
    for m in NUMBER.finditer(code):
        value = int(m[1], 0)
        if value in (0, 1) or SHIFT_COUNT.search(code[max(0, m.start() - 4):m.start()]):
            continue
        if value in (0xFF, 0xFFFF, 0xFFFFFFFF) and (WIDTH_MASK.search(code[max(0, m.start() - 3):m.start()])
                                                   or WIDTH_MASK.match(code[m.end():m.end() + 3])):
            continue
        out.append((m.start(), m[0]))
    return out


def io_names() -> re.Pattern:
    """A_<name> of the I/O registers bn6f names (addresses 0x04000000 to 0x040003FF in bn6f_syms.h)."""
    global _IO_NAMES
    if _IO_NAMES is None:
        syms = (ROOT / "cport" / "include" / "bn6f_syms.h")
        names = re.findall(r"^#define (A_\w+) 0x04[0-9A-Fa-f]{6}u", syms.read_text(), re.M) if syms.exists() else []
        _IO_NAMES = re.compile(r"\b(?:" + "|".join(map(re.escape, names)) + r")\b" if names else r"(?!)")
    return _IO_NAMES
NUM = r"(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*"
# An offset that is a constant in disguise, inside the address of an LD/ST (kinds a, b of hidden_offsets()):
CONST_SCALED = re.compile(rf"\(\s*\w+\s*\+\s*{NUM}\s*\)\s*(?:\*|<<)\s*\w|(?<![\w.])\(?\s*{NUM}\s*(?:\*|<<)\s*(?:{NUM}|sizeof)\b"
                          rf"|\bsizeof\s*\([^)]*\)\s*(?:\*|<<)\s*{NUM}")
SIZEOF_OFFSET = re.compile(r"[+-]\s*sizeof\s*\([^()]*(?:\([^()]*\)[^()]*)*\)(?!\s*(?:\*|<<))")
LOCAL_ARRAY = re.compile(r"^[ \t]*(?!static\b|const\b)(?:[A-Za-z_]\w*\s+)+(\w+)\s*\[[^\]]*\]\s*=\s*\{([^}]*)\}", re.M)
UNTYPED = "calls an untyped callee"
# A parameter that carries r10: the toolkit is the global A_eToolkit (r10 is pinned to it), never a parameter.
TOOLKIT_PARAM = re.compile(r"(?i)toolkit|\btk\b|\br10\b")   # also unused_toolkit: \btoolkit missed a name with a prefix
_SOURCES: dict[str, list[str]] = {}     # file name -> its lines, for signatures (typed_parts, idiomatic_text)


def parameters(fn) -> str:
    """The parameter list of FN's definition, read from its source from fn.line up to the opening brace."""
    lines = _SOURCES.get(fn.file)
    if lines is None:
        path = ROOT / "cport/src/game" / fn.file
        lines = _SOURCES[fn.file] = cformat.read(path, keep_lines=True).splitlines() if path.exists() else []
    head = " ".join(lines[fn.line - 1:fn.line + 7])
    head = head.split("{", 1)[0]
    m = re.search(r"\b" + re.escape(fn.name) + r"\s*\((.*)\)", head)
    return m[1] if m else ""
GUEST_CALLS = re.compile(r"\bGUEST_CALL(_ADDR)?\(\s*(\w*)")
_PARTS: dict[str, list] | None = None
_TEXTS: dict[str, str] | None = None


def first_argument(text: str, start: int) -> str:
    """The text of a macro call's first argument, from START (just after the opening parenthesis)."""
    depth = 0
    for j in range(start, len(text)):
        c = text[j]
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth < 0:
                break
        elif c == "," and depth == 0:
            break
    return text[start:j]


def hidden_offsets(text: str) -> list[tuple[str, int]]:
    """Offsets that are constants in disguise in the typed code TEXT: (kind, offset in TEXT) for
      scaled   `(slot + 2) * 4`, `2 * 4` (a `(n - 1) * size` 1-based index passes): a constant sum or product inside the address of an LD/ST, or in the
               expression assigned to a variable that is used in one;
      sizeof   `p + sizeof(u8)`: sizeof as an offset (`i * sizeof(T)` over a table is fine);
      array    a local array built from scalars (`u32 w[4] = {a, b, c, d};`, not static, not const) that is
               indexed inside a `for` loop with LD/ST in it: fixed stores written as a loop.
    A plain `p + i * 4` or `p + (i << 2)` with a variable i passes, and so does a static const lookup table."""
    out = []
    for m in MEMORY_ACCESS.finditer(text):
        arg = first_argument(text, m.end())
        for kind, rx in (("scaled", CONST_SCALED), ("sizeof", SIZEOF_OFFSET)):
            if rx.search(arg):
                out.append((kind, m.start()))
    addr_vars = {v for m in MEMORY_ACCESS.finditer(text) for v in re.findall(r"[A-Za-z_]\w*", first_argument(text, m.end()))}
    for m in re.finditer(r"\b(\w+)\s*=(?!=)\s*([^;]*);", text):
        if m[1] in addr_vars and (CONST_SCALED.search(m[2]) or SIZEOF_OFFSET.search(m[2])):
            out.append(("scaled" if CONST_SCALED.search(m[2]) else "sizeof", m.start(2)))
    for m in LOCAL_ARRAY.finditer(text):
        init = re.sub(r"0[xX][0-9A-Fa-f]+|\b\d+[uUlL]*\b", "", m[2])
        if not re.search(r"[A-Za-z_]", init):
            continue
        uses = re.findall(rf"\b{m[1]}\s*\[", text[m.end():])
        loop = re.search(r"\bfor\s*\(", text[m.end():])
        if uses and loop and MEMORY_ACCESS.search(text[m.end() + loop.start():]):
            out.append(("array", m.start(1)))
    return out


def judged(fn) -> bool:
    """Whether idiomatic() judges this function: a typed one that is not a generated call_ wrapper and has no
    `register form: why` exception."""
    return fn.kind == "typed" and not fn.name.startswith("call_") and not fn.exception


def typed_parts() -> dict[str, list]:
    """Part NAME -> its typed functions (lint.py's Function: static or not, not the generated call_ wrappers),
    from one scan of each cport/src/game file."""
    global _PARTS, _TEXTS
    if _PARTS is None:
        sys.path.insert(0, str(ROOT / "tools" / "abi"))
        import lint
        _PARTS = {}
        _TEXTS = {}
        for path in sorted((ROOT / "cport/src/game").rglob("*.c")):
            text = cformat.read(path, keep_lines=True)
            heads = [(text.count("\n", 0, m.start()) + 1, m[1]) for m in PART_HEADER.finditer(text)]
            if not heads:
                continue
            lines = [h[0] for h in heads]
            code = lint.strip(text)[0]
            starts = [m.start() for m in PART_HEADER.finditer(text)] + [len(text)]
            for i, (_, part) in enumerate(heads):
                _TEXTS[part] = code[starts[i]:starts[i + 1]]
            for fn in lint.scan_file(cformat.game_name(path), text):
                if not judged(fn):
                    continue
                i = bisect.bisect_right(lines, fn.line) - 1
                if i >= 0:
                    _PARTS.setdefault(heads[i][1], []).append(fn)
    return _PARTS


def part_text(name: str) -> str:
    """The code of part NAME (comments and strings blanked), from its header to the next one."""
    typed_parts()
    return (_TEXTS or {}).get(name, "")


def untyped_callees(name: str) -> list[str]:
    """What NAME's part still calls through the guest register convention: the callee of each GUEST_CALL(X) (in
    its generated call_ wrappers or anywhere else), and `(code address)` for a GUEST_CALL_ADDR. Each once, in
    order; empty when every callee is reached by a direct typed C call."""
    found = [m[2] if not m[1] and m[2] else "(code address)" for m in GUEST_CALLS.finditer(part_text(name))]
    return list(dict.fromkeys(found))


# A generated call_ wrapper body, and the guest register state it may still move values through after unwrap
WRAPPER = re.compile(r"static inline[^\n{]*\b(call_\w+)\s*\([^)]*\)\s*\{(.*?)\n\}", re.S)
GUEST_STATE = re.compile(r"\b(?:R(?:[0-9]|1[0-2])|SP|LR)\b|\b(?:ZERO|CARRY|NEGATIVE|OVERFLOW)_FLAG\(|\bSET_FLAGS_")
REGISTER_WRAPPERS = "a call_ wrapper moves values through guest registers"
R10_USE = "uses r10 (the toolkit is the global A_eToolkit)"
EXCEPTED_HELPER = "an excepted helper uses guest registers"
ADAPTER = re.compile(r"(?:^|\n)Next\s+\w+\s*\(void\)\s*\{.*?\n\}", re.S)
FUNCTION = re.compile(r"(?:^|\n)(?:static\s+)?(?:inline\s+)?[A-Za-z_][\w \*]*?\b(\w+)\s*\([^)]*\)\s*\{(.*?)\n\}", re.S)


def guest_state(name: str) -> list[str]:
    """Where NAME's part still uses guest state outside its judged typed functions: the call_ wrappers that move
    values through R0..R12, SP, LR or flags (an unwrapped wrapper that calls a typed function through R0 is
    still the register convention), and any R10 at all (adapter or wrapper: r10 is pinned to A_eToolkit, so
    nothing passes it). Empty when the part talks to guest state only through its adapter's argument and
    result registers."""
    return guest_state_of(part_text(name))


def guest_state_of(text: str) -> list[str]:
    """guest_state() of a part's code TEXT (comments and strings blanked): also a candidate that is not in the tree."""
    out = []
    regs = [m[1] for m in WRAPPER.finditer(text) if GUEST_STATE.search(m[2])]
    if regs:
        out.append(f"{REGISTER_WRAPPERS}: {', '.join(dict.fromkeys(regs))}")
    rest = ADAPTER.sub("", WRAPPER.sub("", text))
    helpers = [m[1] for m in FUNCTION.finditer(rest) if GUEST_STATE.search(m[2])]
    if helpers:     # an excepted (`register form: why`) helper: a BIOS call, a stack read; C cannot say it yet
        out.append(f"{EXCEPTED_HELPER}: {', '.join(dict.fromkeys(helpers))}")
    if re.search(r"\bR10\b", text):
        out.append(R10_USE)
    return out


def unlock_counts() -> dict[str, tuple[int, float]]:
    """Callee -> (typed parts that lose their last GUEST_CALL if the callee gets a typed interface, the sum of
    1/k over the parts that call it among k untyped callees). Counted over the parts that are blocked only on
    callees: rewritten() passes, there is a call, and none is through a code address (that one never goes)."""
    out: dict[str, tuple[int, float]] = {}
    for name in typed_parts():
        callees = untyped_callees(name)
        if not callees or "(code address)" in callees or not rewritten(name):
            continue
        for c in callees:
            last, share = out.get(c, (0, 0.0))
            out[c] = (last + (len(callees) == 1), share + 1 / len(callees))
    return out


def failures(fn) -> list[str]:
    """The idiomatic() criteria one typed function breaks."""
    out = []
    if any(fn.hits.get(c) for c in ("regs", "sp", "lr", "flags", "cpu")):
        out.append(CRITERIA[0])
    if fn.hits.get("guest_call") or fn.hits.get("return"):
        out.append(CRITERIA[1])
    if any(BARE_OFFSET.search(first_argument(fn.text, m.end())) for m in MEMORY_ACCESS.finditer(fn.text)):
        out.append(CRITERIA[2])
    if re.search(r"\bgoto\b", fn.text):
        out.append(CRITERIA[3])
    if REGISTER_NAME.search(fn.text):
        out.append(CRITERIA[4])
    if hidden_offsets(fn.text):
        out.append(CRITERIA[5])
    if TOOLKIT_PARAM.search(parameters(fn)):
        out.append(CRITERIA[6])
    if MEMORY_ACCESS.search(fn.text):
        out.append(CRITERIA[7])
    if OFFSET_NAME.search(fn.text):
        out.append(CRITERIA[8])
    if IO_ADDRESS.search(fn.text) or io_names().search(fn.text):
        out.append(CRITERIA[9])
    if magic_numbers(fn.text):
        out.append(CRITERIA[10])
    if GUEST_CAST.search(fn.text):
        out.append(CRITERIA[11])
    return out


def snippets(fn) -> list[str]:
    """Where a typed function breaks the criteria of failures(), one `criterion: code (line N)` entry per place
    (at most 4 per criterion), N counted from the function's first line. For prompts and reports."""
    lines = fn.text.splitlines()

    def at(offset: int) -> int:
        return fn.text.count("\n", 0, offset) + 1

    def shown(n: int) -> str:
        return lines[n - 1].strip()[:110] if 0 < n <= len(lines) else ""

    out = []
    for criterion, hit in (
            (CRITERIA[2], [at(m.start()) for m in MEMORY_ACCESS.finditer(fn.text)
                           if BARE_OFFSET.search(first_argument(fn.text, m.end()))]),
            (CRITERIA[3], [at(m.start()) for m in re.finditer(r"\bgoto\b", fn.text)]),
            (CRITERIA[4], sorted({at(m.start()) for m in REGISTER_NAME.finditer(fn.text)})),
            (CRITERIA[5], [at(o) for _, o in hidden_offsets(fn.text)]),
            (CRITERIA[7], [at(m.start()) for m in MEMORY_ACCESS.finditer(fn.text)]),
            (CRITERIA[8], sorted({at(m.start()) for m in OFFSET_NAME.finditer(fn.text)})),
            (CRITERIA[9], sorted({at(m.start()) for m in IO_ADDRESS.finditer(fn.text)}
                                 | {at(m.start()) for m in io_names().finditer(fn.text)})),
            (CRITERIA[10], [at(o) for o, _ in magic_numbers(fn.text)]),
            (CRITERIA[11], [at(m.start()) for m in GUEST_CAST.finditer(fn.text)])):
        out += [f"{criterion}: `{shown(n)}` (line {n})" for n in dict.fromkeys(hit)][:4]
    for criterion in failures(fn):
        if criterion in (CRITERIA[0], CRITERIA[1]):
            out.append(f"{criterion}: in {fn.name}")
        if criterion == CRITERIA[6]:
            out.append(f"{criterion}: `{fn.name}({parameters(fn)[:90]})`")
    return out


_U32_PTR: dict[str, set[str]] = {}
BLOCKED_PTR_FIELDS = ROOT / "build-claude-convert" / "_idiomatic" / "blocked-ptr-fields.tsv"


def u32_pointer_fields() -> set[str]:
    """The pointer fields (names) cport/include/bn6f_structs.h still declares `u32` (`/* 0x.. -> T */`): a G(T, ...) through
    one of them cannot go until tools/ptr_pass.py and tools/header_sync.py have typed the field."""
    f = ROOT / "cport" / "include" / "bn6f_structs.h"
    key = f"{f.stat().st_mtime_ns}"
    if key not in _U32_PTR:
        _U32_PTR.clear()
        _U32_PTR[key] = {n for n, t in re.findall(r"^\s+u32(?:_a\d)? (\w+)(?:\[\d+\])?;\s*/\* 0x\w+ -> (\w+) \*/$", f.read_text(), re.M)
                         if t != "void"}
    return _U32_PTR[key]


def ptr_field_blockers(name: str) -> list[str]:
    """The u32 pointer fields (known pointee) that keep NAME's part from level 1 for now, else []: a rewrite follows
    a pointer field with `p->F->X`, and while F is a u32 the only way is G(T, ...), which idiomatic() rejects, so no
    attempt can pass. The part is blocked when
      a. its only failed criterion is the G cast and every G argument is a path ending in such a field, or
      b. it still reads memory by LD/ST or offsets (the rewrite is to come) and names such a field: an offset constant
         `oToolkit_GameStatePtr`, or a member `.GameStatePtr`, `->GameStatePtr`.
    Cheap and a little greedy on b (a part that only reads the field as a number is blocked too): the list is kept in
    build-claude-convert/_idiomatic/blocked-ptr-fields.tsv, and tools/ptr_pass.py clears it field by field."""
    fields = u32_pointer_fields()
    fns = typed_parts().get(name, [])
    if not fns or not fields:
        return []
    failed = part_failures(name)
    found = set()
    if failed == [CRITERIA[11]]:
        for fn in fns:
            for m in GUEST_CAST.finditer(fn.text):
                depth, i, comma = 0, m.end() - 1, None
                while i < len(fn.text):
                    depth += fn.text[i] in "(["
                    depth -= fn.text[i] in ")]"
                    if fn.text[i] == "," and depth == 1 and comma is None:
                        comma = i
                    if depth == 0:
                        break
                    i += 1
                arg = re.sub(r"^\(u32\)\(uintptr_t\)", "", fn.text[(comma or m.end()) + 1:i].strip())
                last = re.search(r"(?:\.|->)(\w+)(?:\[[^\]]*\])?$", arg) if re.fullmatch(r"[\w.>\[\]-]+", arg) else None
                if not (last and last[1] in fields):
                    return []
                found.add(last[1])
        return sorted(found)
    if failed:
        text = "\n".join(fn.text for fn in fns)
        found = {f for f in fields if re.search(r"\bo\w+_" + re.escape(f) + r"\b|(?:\.|->)\s*" + re.escape(f) + r"\b", text)}
    return sorted(found)


def note_ptr_blocked(rows: dict[str, list[str]], examined: set[str]) -> None:
    """Keep BLOCKED_PTR_FIELDS (part TAB fields): the parts in ROWS are in it, the other EXAMINED ones are not."""
    old = {}
    if BLOCKED_PTR_FIELDS.exists():
        old = {l.split("\t")[0]: l.split("\t")[1] for l in BLOCKED_PTR_FIELDS.read_text().splitlines() if "\t" in l}
    old = {n: f for n, f in old.items() if n not in examined}
    old.update({n: ",".join(f) for n, f in rows.items()})
    BLOCKED_PTR_FIELDS.parent.mkdir(parents=True, exist_ok=True)
    BLOCKED_PTR_FIELDS.write_text("".join(f"{n}\t{f}\n" for n, f in sorted(old.items())))


def idiomatic_text(code: str) -> tuple[bool, list[str]]:
    """idiomatic() for C text that is not in the tree (a candidate part): (whether it has a typed function and
    none breaks a criterion, `function: reason` entries for the ones that do)."""
    sys.path.insert(0, str(ROOT / "tools" / "abi"))
    import lint
    code = cformat.flat(code, keep_lines=True)
    _SOURCES["candidate.c"] = code.splitlines()
    fns = [fn for fn in lint.scan_file("candidate.c", code) if judged(fn)]
    why = [f"{fn.name}: {s}" for fn in fns for s in snippets(fn)]
    if not fns:
        why = ["no typed function in the part"]
    return bool(fns) and not why and not any(failures(fn) for fn in fns), why


def part_failures(name: str) -> list[str]:
    """The criteria (CRITERIA names, in order, each once) that NAME's typed functions break; empty for an
    idiomatic part, and for a part without a typed function (use idiomatic() to tell the two apart)."""
    found = {c for fn in typed_parts().get(name, []) for c in failures(fn)}
    return [c for c in CRITERIA if c in found]


def reasons(name: str) -> list[str]:
    """Why NAME is not at level 1, in order: the criteria its typed functions break (part_failures()), then
    `calls an untyped callee: X, Y` (untyped_callees()); empty at level 1."""
    out = part_failures(name)
    callees = untyped_callees(name)
    out = out + ([f"{UNTYPED}: {', '.join(callees)}"] if callees else []) + guest_state(name)
    if not out and idiomatic_without_casts(name) and not cast_clean(name):
        import cast_pass
        out = [f"redundant cast ({cast_pass.left(name)} removable, tools/cast_pass.py show {name})"]
    return out


def rewritten(name: str) -> bool:
    """The part of idiomatic() that a rewrite of the typed functions can reach: NAME's part has at least one
    typed function (the thin adapter and the generated call_ wrappers with their result structs are not judged)
    and none of them breaks a criterion of failures(). Calls are not looked at: a part that calls through
    call_ wrappers can pass this and still fail idiomatic()."""
    fns = typed_parts().get(name, [])
    return bool(fns) and not any(failures(fn) for fn in fns)


def idiomatic(name: str) -> bool:
    """Whether NAME's part is level 1: rewritten() (typed C that reads as idiomatic C) and the part makes no
    GUEST_CALL at all, its own or through a generated call_ wrapper (untyped_callees() is empty). The criteria
    of failures():
      1. no guest register state: R0..R12, SP, LR, the flag macros (SET_FLAGS_*, ZERO_FLAG() ...) and cpu.X
         do not appear;
      2. no GUEST_CALL (or run/dispatch/jump_to/swi_call, RETURN_TO_CALLER): calls go through typed calls or
         call_ wrappers;
      3. no bare numeric offset in the address argument of LD8/LD16/LD32/ST8/ST16/ST32 (and LDS*): `p + 0x1C`
         fails, `p + oObject_Flags` passes; a literal that is scaled (`i * 4`, `i << 2`) or is 0 passes;
      4. no goto;
      5. no value named like a guest register (r0..r12, entry_r1, lr, sp, pc): a typed function that takes or
         returns the register file is the guest ABI in C syntax.
      6. (2026-12-11) no LD8/LD16/LD32/ST8/ST16/ST32 (or LDS*) at all, no o<Struct>_<Field> offset constant
         (`A_eX + oX_Y`, `base + oX_Y`) and no hardware register by address (0x04xxxxxx, A_<io name>): memory is read
         and written as struct fields, typed globals and arrays from cport/include/bn6f_structs.h
         (`eToolkit.X`, `G(RenderInfo, eToolkit.RenderInfoPtr)->Y`), registers as `REG_DISPCNT`. Memory with no
         struct yet (a table at A_byte_2011860) cannot be level 1 until symbol work gives it one.
      11. (2026-12-11) no magic number: an integer literal other than 0, 1 and -1 is named (enum, #define, static
         const; magic_numbers() has the exceptions: right operand of a shift, a naming statement, a whole-width
         `& 0xFF` mask).
      13. (2026-12-11, user; 12 is the redundant-cast check below) no `G(T, x)` cast of an address in a typed function: a pointer to a struct is a
         real C pointer (`T *` fields in bn6f_structs.h, `T *` parameters and locals; the host builds are -m32 so
         that they are 4 bytes). The Next adapter may cast a guest register with G; typed code does not.
    A function with a `register form: why` comment is an excepted one and is not judged (lint.py's rule).
    The Next adapter is not judged: it may still move guest registers and use LD/ST.
    The strict part: the call_ wrappers are not judged by 1 to 5, but a part that calls through one is not
    idiomatic until its callee has a typed interface and the wrapper is a direct call (tools/unwrap.py), and
    the part uses no guest state outside its adapter's argument and result registers (guest_state(): no call_
    wrapper that moves values through registers, no excepted helper that uses them, no R10 anywhere)."""
    return rewritten(name) and not untyped_callees(name) and not guest_state(name) and cast_clean(name)


def cast_clean(name: str) -> bool:
    """The redundant-cast criterion of idiomatic() (2026-12-11, user): NAME's typed functions have no cast or
    clumsy conversion that tools/cast_pass.py proves removable (same GBA object code after the edit). Read from
    cast_pass's cache for the part's current text; a part without a cache entry is compared now (about 0.5 s, and
    conversion() fills the cache for all candidates in parallel first), so the answer is never "unknown"."""
    import cast_pass
    return cast_pass.clean(name)


def idiomatic_without_casts(name: str) -> bool:
    """idiomatic() without the cast criterion (for the count of parts that criterion drops)."""
    return rewritten(name) and not untyped_callees(name) and not guest_state(name)


INTERNAL = re.compile(r"static\s+typed\s+function\s+`(\w+)`")


def internal_typed() -> dict[str, str]:
    """{lifted unit: its static typed function} for the units converted inside their subsystem's file: symbols/db
    names the file (readable_c) and the function, and the file defines it. Until 2026-12-21 they counted as lifted."""
    out = {}
    for path in (ROOT / "symbols" / "db").glob("*.yaml"):
        text = path.read_text()
        if "static typed function" not in " ".join(text.split()):
            continue
        rc, fn = re.search(r"^readable_c: (\S+)", text, re.M), INTERNAL.search(text)
        if not rc or not fn or not (ROOT / rc[1]).exists():
            continue
        if re.search(rf"^static[^;{{}}]*\b{fn[1]}\([^;{{}}]*\)\s*\{{", cformat.read(ROOT / rc[1]), re.M):
            out[path.stem] = fn[1]
    return out


def conversion() -> Counter:
    """How many lifted functions sit at each C level 0 to 3 (wireless units left out: out_of_scope())."""
    gone = out_of_scope()
    units = [n for n in funcindex.unit_ranges(funcindex.LIFTED_DIR) if n not in gone]
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    kinds = project_stats.lint_kinds()
    import cast_pass
    cast_pass.prefetch([n for n in typed_parts() if idiomatic_without_casts(n)])
    dead = dead_code()
    internal = internal_typed()
    out = Counter()
    for n in units:
        if n not in readable:
            out[2 if n in internal else 0] += 1
        elif kinds.get(n) != "adapter":
            out[1] += 1
        else:
            out[3 if n in dead or idiomatic(n) else 2] += 1
    return out


def gaps() -> list[str]:
    """What the score does not say (audit of 2026-12-30, problem 16): functions that count by their interface alone, live functions that
    no route or scenario has run, register adapters still in the C, and how well the function names say what the functions do."""
    import scheduler
    units, dead, gone = set(funcindex.unit_ranges(funcindex.LIFTED_DIR)), dead_code(), out_of_scope()
    live = units - dead - gone
    ran = scheduler.executed()
    unrun = f"{len(live - ran):,} of {len(live):,}" if ran else "an unknown number (no execution maps here) of"
    wrong = sorted(dead & ran)
    adapters = sum(kind == "adapter" for kind in project_stats.lint_kinds().values())
    rows = [line.split("\t") for line in (ROOT / "symbols/meaning_scores.tsv").read_text().splitlines()]
    scores = [int(r[3]) for r in rows if len(r) == 4 and r[1] == "function" and r[3].isdigit()]
    weak = sum(x <= 2 for x in scores)
    return [f"not in the score     {len(units & dead - gone):,} functions count by their interface alone (dead code)",
            f"                     {unrun} live functions were never run by a route or scenario",
            f"                     {adapters:,} register adapters are left in the C",
            f"                     function names score {sum(scores) / len(scores):.1f} of 5 for meaning; {weak:,} of {len(scores):,} are at 2 or less",
            *([f"WRONG                {len(wrong)} functions of symbols/coverage-exclude.tsv run in a route: {', '.join(wrong[:6])}"] if wrong else [])]


def past_24h(overall: float, symbols_pct: float, c_pct: float) -> str:
    """The change against the recorded row nearest to 24 hours ago (rows recorded under earlier, laxer checks
    included as they were: a check that tightened in between makes this smaller than the work done)."""
    rows = []
    if HISTORY.exists():
        for line in HISTORY.read_text().splitlines():
            f = line.split("\t")
            if len(f) >= 4 and f[0][:4].isdigit():
                rows.append((dt.datetime.strptime(f[0], "%Y-%m-%d %H:%M"), float(f[1]), float(f[2]), float(f[3])))
    if not rows:
        return "past 24 h           no recorded rows"
    t = dt.datetime.now() - dt.timedelta(hours=24)
    old = min(rows, key=lambda r: abs((r[0] - t).total_seconds()))
    return (f"past 24 h           north star {overall - old[1]:+.2f}, symbols {symbols_pct - old[2]:+.2f}, "
            f"C {c_pct - old[3]:+.2f} (against {old[0]:%Y-%m-%d %H:%M}: {old[1]:.2f}%)")


def pct(c: Counter) -> float:
    return 100 * sum(lv * n for lv, n in c.items()) / 3 / sum(c.values())


UNNAMED = ROOT / "build" / "unnamed-offsets.tsv"
MEMORY_ACCESS_NAMED = re.compile(r"\b(LDS?|ST)(8|16|32)\s*\(")


def base_of(fn_text: str, arg: str, at: int) -> str:
    """What the base pointer of a bare offset is: the A_ label in the address, else a field name already added (`oStruct_Field +`: an offset inside that field), else the struct field the pointer
    variable was loaded from (`via oStruct_Field`), else `?` (an unknown local or parameter)."""
    head = arg[:at]
    label = re.findall(r"\bA_\w+", head)
    if label:
        return label[-1]
    field = re.findall(r"\bo[A-Z]\w*_\w+", head)
    if field:
        return field[-1] + " +"
    names = re.findall(r"[A-Za-z_]\w*", head)
    for var in reversed(names):
        for m in re.finditer(rf"\b{var}\s*=(?!=)\s*([^;]*);", fn_text):
            src = re.findall(r"\b(?:A_\w+|o[A-Z]\w*_\w+)", m[1])
            if src:
                return "via " + src[-1]
        return "? " + var
    return "?"


def unnamed_offsets() -> list[tuple[str, int, int, str]]:
    """(base, offset, access size in bits, part) for each bare nonzero offset in an LD/ST of the judged typed
    functions of the parts, in no particular order (see base_of() for the base)."""
    out = []
    for name, fns in typed_parts().items():
        for fn in fns:
            for m in MEMORY_ACCESS_NAMED.finditer(fn.text):
                arg = first_argument(fn.text, m.end())
                for b in BARE_OFFSET.finditer(arg):
                    out.append((base_of(fn.text, arg, b.start()), int(b[1], 0), int(m[2]), name))
    return out


def write_unnamed_offsets() -> None:
    """build/unnamed-offsets.tsv: the struct-definition backlog, one row per (base, offset, size) with the number
    of uses and the parts, most used base first."""
    rows = unnamed_offsets()
    groups: dict[str, Counter] = {}
    parts: dict[tuple[str, int, int], set] = {}
    for base, off, size, part in rows:
        groups.setdefault(base, Counter())[(off, size)] += 1
        parts.setdefault((base, off, size), set()).add(part)
    os.makedirs(UNNAMED.parent, exist_ok=True)
    with UNNAMED.open("w") as f:
        f.write("# base\toffset\tbits\tuses\tparts\tbase_total\n")
        for base in sorted(groups, key=lambda b: (-sum(groups[b].values()), b)):
            for (off, size), n in sorted(groups[base].items(), key=lambda kv: (kv[0][0], kv[0][1])):
                ps = sorted(parts[(base, off, size)])
                f.write(f"{base}\t{off:#x}\t{size}\t{n}\t{','.join(ps[:6])}{'...' if len(ps) > 6 else ''}\t"
                        f"{sum(groups[base].values())}\n")
    print(f"{len(rows)} bare offsets in {len({r[3] for r in rows})} parts, {len(groups)} bases: {UNNAMED.relative_to(ROOT)}")
    for base in sorted(groups, key=lambda b: -sum(groups[b].values()))[:10]:
        print(f"  {sum(groups[base].values()):5d}  {base}  ({len(groups[base])} distinct offsets)")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--unnamed-offsets", action="store_true",
                    help="write build/unnamed-offsets.tsv (bare offsets of typed parts by base) and print the top 10")
    ap.add_argument("--dry", action="store_true", help="print only, record nothing")
    opt = ap.parse_args()
    if opt.unnamed_offsets:
        write_unnamed_offsets()
        return
    sym, before_sym = symbols()
    all_sym = sum(sym.values(), Counter())
    symbols_pct = pct(all_sym)
    conv = conversion()
    c_pct = pct(conv)
    overall = (symbols_pct + c_pct) / 2
    before_c = 100 * (conv[2] + conv[3]) / sum(conv.values())
    last = None
    if HISTORY.exists():
        rows = [l.split("\t") for l in HISTORY.read_text().splitlines() if l and not l.startswith("#")]
        last = rows[-1] if rows else None

    def change(now: float, column: int) -> str:
        return f"  ({now - float(last[column]):+.2f} since {last[0]})" if last else ""

    def levels(c: Counter, names: tuple[str, ...]) -> str:
        return ", ".join(f"{names[lv]} {c[lv]:,}" for lv in range(4))

    print(f"symbols documented  {symbols_pct:5.1f}%{change(symbols_pct, 2)}")
    for kind, c in sym.items():
        print(f"    {kind:<14} {pct(c):5.1f}%  ({levels(c, SYM_LEVELS)})")
    print(f"C conversion        {c_pct:5.1f}%{change(c_pct, 3)}")
    print(f"    functions      {levels(conv, C_LEVELS)}")
    print(f"north star          {overall:5.1f}%{change(overall, 1)}")
    print(past_24h(overall, symbols_pct, c_pct))
    plain = [n for n in typed_parts() if idiomatic_without_casts(n)]
    dropped = sum(1 for n in plain if not cast_clean(n))
    print(f"redundant casts     {dropped} of {len(plain)} parts that pass the other criteria fail the cast criterion "
          f"(idiomatic {len(plain) - dropped})")
    print(f"before levels: north star {(before_sym + before_c) / 2:.1f}%, symbols {before_sym:.1f}%, "
          f"C {before_c:.1f}%")
    print("\n".join(gaps()))
    if not opt.dry:
        os.makedirs(HISTORY.parent, exist_ok=True)
        new = not HISTORY.exists()
        with HISTORY.open("a") as f:
            if new:
                f.write("# when\tnorth_star\tsymbols\tc_conversion\tbefore_north_star\tbefore_symbols\tbefore_c\n")
            f.write(f"{dt.datetime.now():%Y-%m-%d %H:%M}\t{overall:.2f}\t{symbols_pct:.2f}\t{c_pct:.2f}\t"
                    f"{(before_sym + before_c) / 2:.2f}\t{before_sym:.2f}\t{before_c:.2f}\n")


if __name__ == "__main__":
    main()
