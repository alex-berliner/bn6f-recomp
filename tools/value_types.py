#!/usr/bin/env python3
"""Value types: a `u32` that always holds the address of one struct is declared as a pointer to it.

  VPY tools/value_types.py stats [--game DIR]          values by what types them, what is refused and why
  VPY tools/value_types.py show NAME [--game DIR]      the values of function NAME: type, evidence
  VPY tools/value_types.py apply [--game DIR]          rewrite the declarations, in place; prints what changed
  VPY tools/value_types.py verify --old DIR            GBA objects of the game files, DIR against --game: identical?

  (VPY: a Python with the libclang bindings of the system's libclang 18:
   uv venv build/clang-venv && uv pip install --python build/clang-venv/bin/python clang==18.1.8)

No model. tools/struct_sig.py types the parameters of functions. A struct address also travels as a local, as the
result of a function and as a member of the result struct of a call (`u32 screen = pick.r5;`), and an access on such a
value (`LD8(pick.r5 + 0xC)`) has a base that nothing names. This pass follows every value through the whole tree with
a C parser and gives each declaration the one struct type its value has. It changes declarations and puts the
conversions where a register or a plain number meets a pointer; every access stays an LD/ST until tools/struct_pass.py
turns it into a field. So the code does not change: `verify` compares the object code function by function (run `apply`
with VALUE_TYPES_RAW=1 for it), compiled without optimization, where a pointer and a number are the same instructions
(with -Os gcc gives a pointer other registers and inlines differently in about 2% of the functions).

Values (nodes): a local, a parameter, the result of a function, a member of a struct defined in a game file (or in
typed_calls.h), and the guest registers at the entry and the exit of each function, so that a value passes through a
wrapper (`R5 = r5; GUEST_CALL(f); return (T){ R5 };`) into the function and back out. A register the callee leaves
alone (its contract in the lifted header) holds after the call what it held before.

Evidence, forward (what flows in): a `T *` variable or field, a call that returns one, the address of a typed global,
G(T, x), and for entry registers the captured calls (tools/struct_infer.py). Backward (what it is used as): it is passed
as a `T *`, or an offset constant of T is added to it. A forward type wins; two structs in one value leave it a number.
Only values that are read through (or cast to a pointer in typed code) get a type, with the values that lead to them.
Refused, with the reason (stats): the struct has no field at an offset and width the code reads through the value (the list
of members to name), the value is changed by arithmetic, its address is taken, it is masked, scaled or shifted, it shares a
declaration with an initializer, or typing it would put a G(T, x) into a function that has no other flaw.
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402
GAME = ROOT / "cport" / "src" / "game"
INCLUDE = ROOT / "cport" / "include"
RECORDS = "bn6f_records.h"                  # the layout records: a member that holds an address gets its type there
SHARED = "typed_calls.h"                    # a header whose structs are game code's own
LIBCLANG = os.environ.get("LIBCLANG", "/usr/lib/llvm-18/lib/libclang-18.so.18")
STUB = "vf_g.h"                             # as long as game.h: the offsets of the file stay
REG = re.compile(r"R(1[0-2]|\d)")
LOADS = {"LD8": 8, "LD16": 16, "LD32": 32, "LDS8": 8, "LDS16": 16}
STORES = {"ST8": 8, "ST16": 16, "ST32": 32}
STUB_TEXT = '#include "game.h"\n' + "".join(
    f"#undef {n}\n" for n in [*LOADS, *STORES, "GUEST_CALL", "GUEST_CALL_ADDR", "G", *(f"R{i}" for i in range(13))]) + \
    "".join(f"u32 {n}(u32);\n" for n in LOADS) + "".join(f"void {n}(u32, u32);\n" for n in STORES) + \
    "void GUEST_CALL(Next (*)(void));\nvoid GUEST_CALL_ADDR(u32);\n" + "".join(f"extern u32 R{i};\n" for i in range(13)) + \
    "#define G(T, addr) ((T *)(addr))\n"


# ── the parser ──────────────────────────────────────────────────────────────────────────────────────────

_CI = None


def cindex():
    global _CI
    if _CI is None:
        import ctypes
        import clang.cindex as ci
        ci.Config.set_library_file(LIBCLANG)
        lib = ci.conf.lib
        u = ctypes.c_uint
        lib.clang_getFileLocation.argtypes = [ci.SourceLocation, ctypes.POINTER(ci.c_object_p), ctypes.POINTER(u),
                                              ctypes.POINTER(u), ctypes.POINTER(u)]
        lib.clang_getFileLocation.restype = None
        _CI = ci
    return _CI


def offset(loc) -> int:
    import ctypes
    ci = cindex()
    f, a, b, o = ci.c_object_p(), ctypes.c_uint(), ctypes.c_uint(), ctypes.c_uint()
    ci.conf.lib.clang_getFileLocation(loc, ctypes.byref(f), ctypes.byref(a), ctypes.byref(b), ctypes.byref(o))
    return o.value


def parse(path: Path, text: str, include: Path):
    ci = cindex()
    fake = re.sub(r'#include "game\.h"', f'#include "{STUB}"', text, count=1)
    src = str(path)
    if path.name == SHARED:                         # read through game.h, which gives it its types
        fake, src = f'#include "{STUB}"\n', str(path.with_name("vf.c"))
    args = ["-m32", "-target", "i386-linux-gnu", "-std=gnu11", "-DTARGET_FLAT", f"-I{include}", "-Wno-everything", "-Wno-int-conversion",
            "-Wno-incompatible-pointer-types"]
    files = [(src, fake), (str(include / STUB), STUB_TEXT)] + ([(str(path), text)] if path.name == SHARED else [])
    return ci.Index.create().parse(src, args=args, unsaved_files=files)


class File:
    """One parsed game file: its text (bytes offsets are character offsets: the files are ASCII, or made so)."""

    def __init__(self, path: Path, include: Path) -> None:
        self.path, self.name = path, path.name
        self.text = cformat.read(path) if path.suffix == ".c" else path.read_text(errors="replace")
        self.ascii = re.sub(r"[^\x00-\x7f]", "?", self.text)
        self.tu = parse(path, self.ascii, include)
        self.K = cindex().CursorKind
        self.errors = [str(d) for d in self.tu.diagnostics if d.severity >= 3]

    def src(self, c) -> str:
        return self.ascii[offset(c.extent.start):offset(c.extent.end)]

    def top(self):
        for c in self.tu.cursor.get_children():
            f = c.location.file
            if f and Path(f.name).name == self.name:
                yield c


STRIP = None


def strip(f: File, c):
    """The expression under parentheses, implicit conversions and casts to a number."""
    K = f.K
    while True:
        if c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            kids = list(c.get_children())
            if len(kids) != 1:
                return c
            c = kids[0]
        elif c.kind == K.CSTYLE_CAST_EXPR and c.type.spelling in ("u32", "uintptr_t", "s32"):
            c = list(c.get_children())[-1]
        else:
            return c


def is_u32(t) -> bool:
    return t.spelling in ("u32", "const u32")            # a member read through a `const S *` is a const u32


def pointee(t) -> str | None:
    """`BattleObject *` -> "BattleObject", `const u8 *` -> "u8"; None for a number and for `void *`."""
    m = re.fullmatch(r"(?:const )?(\w+) \*(?:const)?", t.spelling)
    return m[1] if m and m[1] not in ("void", "char", "int", "Cpu") else None


NARROW = ("u8", "u16", "s8", "s16", "bool", "_Bool")
SCALARS = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4}
_TABLES: dict[str, bool] | None = None


def data_label(name: str) -> bool:
    """A label of game data in RAM or ROM (A_NAME, bn6f_syms.h) that is no function."""
    import data_types as dt
    a = dt.label_addresses().get(name) or dt.label_addresses().get("A_" + name) or 0
    return a >> 24 in (2, 3, 8) and re.match(r"(?:e[A-Z]|unk_|byte_|word_|dword_|off_|pt_|\w+(?:Table|Arr|Entries|Data|Buffer)\w*$|\w*Struct|\w*Arr_)", name) is not None


def hardware(term: str) -> bool:
    """TERM is the address of a hardware register, a label or a number. Its accesses must stay volatile (LDn/STn, REG_x): a
    plain pointer let gcc drop and merge writes to the DMA and sound registers, and the ROM stopped while it started up."""
    import data_types as dt
    import struct_pass as sp
    t = term.strip().strip("()").strip()
    a = dt.label_addresses().get(t[2:]) if t.startswith("A_") else sp.number(t) if sp.NUM.fullmatch(t) else None
    return a is not None and a >> 24 == 4


def pointer_tables() -> dict[str, bool]:
    """The ROM tables of words (cport/include/bn6f_data.h) whose every element is the address of data."""
    global _TABLES
    if _TABLES is None:
        import struct
        import data_types as dt
        rom, code, _TABLES = (ROOT / "bn6f" / "bn6f.gba").read_bytes(), dt.label_addresses(), {}
        for n, d in dt.declared().items():
            a = code.get("A_" + n, code.get(n, 0))
            if d.ctype != "u32" or d.shape != "array" or not 0x08000000 <= a < 0x08800000 or not d.count or d.count > 256:
                continue
            w = struct.unpack_from(f"<{d.count}I", rom, a - 0x08000000)
            if all(x >> 24 in (2, 3, 8) for x in w):
                _TABLES[n] = True
    return _TABLES


# ── what one file says ──────────────────────────────────────────────────────────────────────────────────

class Facts:
    """Nodes, edges, evidence and uses of one file. A node is a tuple: ("v", file, offset) a local, ("p", fn, i) a parameter,
    ("r", fn) a result, ("f", file, struct, member), ("in" | "out", entry, register). FN is (file or "", name)."""

    def __init__(self) -> None:
        self.decl: dict[tuple, dict] = {}                       # node -> {"fn", "name", "single"}
        self.edges: list[tuple[tuple, tuple]] = []              # source -> destination, the value unchanged
        self.fwd: list[tuple[tuple, str, str]] = []             # node, struct, why
        self.back: list[tuple[tuple, str, str]] = []
        self.uses: list[tuple[tuple, int, int, str, tuple, str]] = []    # node, offset, width, where, index terms, LD | LDS | ST
        self.bad: list[tuple[tuple, str]] = []
        self.index: list[tuple] = []                            # nodes added to an address
        self.strides: list[tuple[tuple, int | None]] = []       # node <- `table + i * bytes`
        self.casts: list[tuple] = []                            # nodes cast to a pointer in typed code
        self.pairs: list[tuple] = []                            # nodes added to each other
        self.small: list[tuple] = []                            # nodes a small number flows into
        self.hw: list[tuple] = []                               # nodes the address of a hardware register flows into
        self.derived: list[tuple[tuple, tuple]] = []            # source -> destination, with something added
        self.errors: list[str] = []
        self.kinds: dict[str, str] = {}                         # function -> judged | other


class Reader:
    """Walks a file. Used twice: to collect Facts, and (class Writer) to rewrite."""

    def __init__(self, f: File, statics: set[str], preserved: dict[str, set[str]], globals_: dict[str, str]) -> None:
        self.f, self.K = f, f.K
        self.statics = statics
        self.preserved = preserved
        self.globals = globals_
        self.params: dict[int, tuple] = {}
        self.fn = None                       # the function being read
        self.regs: dict[int, object] = {}

    # -- names -------------------------------------------------------------------------------------

    def fkey(self, c) -> tuple[str, str]:
        n = c.spelling
        return (self.f.name if n in self.statics else "", n)

    def file_of(self, c) -> str:
        f = c.location.file
        return Path(f.name).name if f else ""

    def node_of_decl(self, d) -> tuple | None:
        K = self.K
        if d is None:
            return None
        if d.kind == K.PARM_DECL:
            return self.params.get(offset(d.location))
        if d.kind == K.VAR_DECL:
            at = offset(d.location)                 # a macro's own variable (`u32 a_ = (a)` in SET_FLAGS_ADD) is not in the text
            here = self.f.ascii.startswith(d.spelling, at)
            return ("v", self.f.name, at) if here and self.file_of(d) == self.f.name and self.fn else None
        if d.kind == K.FIELD_DECL:
            where = self.file_of(d)
            if where not in (self.f.name, SHARED, RECORDS):
                return None
            rec = re.sub(r"^struct ", "", d.semantic_parent.spelling or d.semantic_parent.type.spelling)
            n = ("f", where, rec, d.spelling)
            if where == RECORDS:                    # a member of a layout record: its type is in the header
                if not rec.startswith("Rec_") or d.type.spelling != "u32":
                    return None
                if isinstance(self, Collect):
                    self.out.decl.setdefault(n, {"fn": None, "name": d.spelling})
            return n
        return None

    def table_node(self, c) -> tuple | None:
        """`off_80B97B8[i]`: the elements of a table of data addresses are one value."""
        m = re.match(r"(\w+)\s*\[", self.f.src(c))
        return ("t", m[1]) if m and m[1] in pointer_tables() else None

    def operator(self, c, a, b) -> str:
        return re.sub(r"\s|\(|\)", "", self.f.ascii[offset(a.extent.end):offset(b.extent.start)])

    def terms(self, c) -> list:
        K = self.K
        x = c
        while x.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) or x.kind == K.CSTYLE_CAST_EXPR and x.type.spelling in ("u32", "uintptr_t"):
            kids = list(x.get_children())
            if len(kids) != 1 and x.kind != K.CSTYLE_CAST_EXPR:
                break
            x = kids[-1]
        if x.kind == K.BINARY_OPERATOR:
            a, b = list(x.get_children())
            if self.operator(x, a, b) == "+":
                return self.terms(a) + self.terms(b)
        return [x]

    def element(self, c):
        """(base, index, bytes) of `base + i * 12`, an element of the table at BASE; `A_label + offset` too, with the bytes
        unknown (None). None for any other sum."""
        K = self.K
        ts = self.terms(c)
        if len(ts) != 2:
            return None
        for b, i in (ts, ts[::-1]):
            b_ = strip(self.f, b)
            label = b_.kind == K.INTEGER_LITERAL and self.f.src(b_).startswith("A_")
            if not label and b_.kind not in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) or not self.value(b):
                continue
            x = i
            while x.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(list(x.get_children())) == 1:
                x = list(x.get_children())[0]
            if x.kind == K.BINARY_OPERATOR:
                l, r = list(x.get_children())
                op = self.operator(x, l, r)
                for idx, k in ((l, r), (r, l)):
                    v = self.number(k)
                    if v and self.number(idx) is None and (op == "*" and v >= 4 or op == "<<" and idx is l and v >= 2):
                        return b, idx, v if op == "*" else 1 << v
            if label and self.number(i) is None and not self.value(i):
                return b, None, None
        return None

    def number(self, c) -> int | None:
        import data_types as dt
        import struct_pass as sp
        m = sp.model()
        return dt.const_value(self.f.src(c), self.defs, m.defines, {}, m.offsets)

    defs: dict[str, int] = {}

    def given(self, c) -> list[tuple[str, object]]:
        """value(C), with ("small", 0) for a number no address is: a constant below 0x02000000, a byte or a halfword;
        ("hw", 0) for the address of a hardware register, and ("derived", n) for a sum with the value N in it."""
        x = strip(self.f, c)
        ts = self.terms(x)
        if (hw := any(self.is_hardware(t) for t in ts)) or any(hardware(self.f.src(t)) for t in ts):
            return [("small", 0)] + [("hw", 0)] * hw             # not small, but no pointer either
        vals = self.plain(x)
        if x.kind == self.K.BINARY_OPERATOR:
            a, b = list(x.get_children())
            if self.operator(x, a, b) in ("+", "-"):
                vals = vals + [("derived", n) for t in (ts if len(ts) > 1 else (a, b)) for k, n in self.given(t) if k in ("node", "derived")]
                vals += [("hw", 0)] if any(("hw", 0) in self.given(t) for t in (ts if len(ts) > 1 else (a, b))) else []
        return vals

    def is_hardware(self, c) -> bool:
        """The address of a register; the number 0x04000000 alone is more often a flag (object_setFlag1) than REG_DISPCNT."""
        import data_types as dt
        import struct_pass as sp
        s = self.f.src(c).strip().strip("()").strip()
        if s.startswith("A_") and hardware(s):
            return True
        m = sp.model()
        v = dt.const_value(s, self.defs, m.defines, dt.label_addresses(), m.offsets) if re.fullmatch(r"\w+", s) else None
        return v is not None and 0x04000000 < v < 0x04000400

    def plain(self, x) -> list[tuple[str, object]]:
        K = self.K
        if x.kind == K.CONDITIONAL_OPERATOR:
            return [v for k in list(x.get_children())[1:] for v in self.given(k)]
        if vals := self.value(x):
            return vals
        if x.type.spelling in NARROW or x.kind == K.CALL_EXPR and x.spelling in LOADS and LOADS[x.spelling] < 32:
            return [("small", 0)]
        if x.kind == K.BINARY_OPERATOR:
            a, b = list(x.get_children())
            op = self.operator(x, a, b)
            if op in ("*", "/", "%", "<", ">", "==", "!=", "<=", ">=", "&&", "||") or \
                    op == "&" and any(0 <= (n if (n := self.number(y)) is not None else -1) < 0x02000000 for y in (a, b)) or \
                    op in ("+", "-", "|", "^", "<<", ">>") and all(("small", 0) in self.given(y) for y in (a, b)):
                return [("small", 0)]
        if x.kind in (K.INTEGER_LITERAL, K.DECL_REF_EXPR, K.BINARY_OPERATOR) and 0 < (self.number(x) or 0) < 0x02000000:
            return [("small", 0)]
        return []

    # -- values ------------------------------------------------------------------------------------

    def value(self, c) -> list[tuple[str, object]]:
        """What the value of expression C is: ("node", n), ("type", T), ("null", 0), or [] (a number)."""
        K = self.K
        c = strip(self.f, c)
        if c.kind == K.CSTYLE_CAST_EXPR:
            if c.type.spelling in ("u8", "u16", "s8", "s16", "bool", "int"):
                return [("narrow", 0)]
            t = pointee(c.type)
            inner = self.value(list(c.get_children())[-1])
            return [("type", t)] + [v for v in inner if v[0] == "node"] if t else []
        if c.kind == K.CONDITIONAL_OPERATOR:
            kids = list(c.get_children())
            return [v for k in kids[1:] for v in self.value(k)]
        if c.kind == K.INTEGER_LITERAL:
            s = self.f.src(c)
            if s in ("0", "0u", "NULL"):
                return [("null", 0)]
            m = re.fullmatch(r"A_(\w+)", s)
            if not m:
                return []
            return [("type", self.globals[m[1]])] if m[1] in self.globals else [("node", ("a", m[1]))] if data_label(m[1]) else []
        if c.kind == K.BINARY_OPERATOR:
            got = self.element(c)
            if got is None:
                return []
            base, _, k = got
            return [("stride", k)] + self.value(base)
        if c.kind == K.UNARY_OPERATOR and self.f.src(c).startswith("&"):
            t = pointee(c.type)
            return [("type", t)] if t else []
        if c.kind == K.DECL_REF_EXPR:
            m = REG.fullmatch(c.spelling)
            if m:
                return list(self.regs.get(int(m[1]), []))
            t = pointee(c.type)
            if t:
                return [("type", t)]
            n = self.node_of_decl(c.referenced)
            return [("node", n)] if n and is_u32(c.type) else []
        if c.kind == K.MEMBER_REF_EXPR:
            t = pointee(c.type)
            if t:
                return [("type", t)]
            n = self.node_of_decl(c.referenced)
            return [("node", n)] if n and is_u32(c.type) else []
        if c.kind == K.ARRAY_SUBSCRIPT_EXPR:
            if t := pointee(c.type):
                return [("type", t)]
            n = self.table_node(c)
            return [("node", n)] if n else []
        if c.kind == K.CALL_EXPR:
            t = pointee(c.type)
            if t:
                return [("type", t)]
            d = c.referenced
            if d is not None and d.kind == K.FUNCTION_DECL and is_u32(c.type) and d.spelling not in LOADS \
                    and self.file_of(d) == self.f.name:
                return [("node", ("r", self.fkey(d)))]
        return []


class Collect(Reader):
    def __init__(self, *a) -> None:
        super().__init__(*a)
        self.out = Facts()

    def run(self) -> Facts:
        K = self.K
        self.out.errors = self.f.errors[:5]
        for c in self.f.top():
            if c.kind in (K.STRUCT_DECL, K.TYPEDEF_DECL):
                rec = c if c.kind == K.STRUCT_DECL else next((k for k in c.get_children() if k.kind == K.STRUCT_DECL), None)
                for fd in (rec.get_children() if rec else []):
                    if fd.kind == K.FIELD_DECL and fd.type.spelling == "u32":
                        n = self.node_of_decl(fd)
                        self.out.decl.setdefault(n, {"fn": None, "name": fd.spelling})
            elif c.kind == K.FUNCTION_DECL:
                self.function(c)
        return self.out

    def function(self, c) -> None:
        K, key = self.K, self.fkey(c)
        body = next((k for k in c.get_children() if k.kind == K.COMPOUND_STMT), None)
        ps = list(c.get_arguments())
        for i, p in enumerate(ps):
            n = ("p", key, i)
            self.params[offset(p.location)] = n
            if p.type.spelling == "u32":
                if body is not None:
                    self.out.decl[n] = {"fn": key, "name": p.spelling}
            elif t := pointee(p.type):
                self.out.fwd.append((n, t, "declared"))
        if t := pointee(c.result_type):
            self.out.fwd.append((("r", key), t, "declared"))
        if body is None:
            return
        if c.result_type.spelling == "u32":
            self.out.decl[("r", key)] = {"fn": key, "name": "return"}
        self.fn, self.next = key, c.result_type.spelling == "Next"
        self.regs = {i: [("node", ("in", key[1], i))] for i in range(13)} if self.next else {}
        self.ret_struct = c.result_type
        for k in body.get_children():
            self.visit(k)
        if self.next:
            for i, v in self.regs.items():
                if v != [("node", ("in", key[1], i))]:
                    self.flow(v, ("out", key[1], i))
        self.fn = None

    # -- facts -------------------------------------------------------------------------------------

    def flow(self, vals: list, dst: tuple | None, why: str = "") -> None:
        if dst is None:
            return
        for k, v in vals:
            if k == "stride":
                self.out.strides.append((dst, v))
            elif k == "small":
                self.out.small.append(dst)
            elif k == "hw":
                self.out.hw.append(dst)
            elif k == "derived" and v != dst:
                self.out.derived.append((v, dst))
            elif k == "narrow":
                self.out.small.append(dst)
                self.out.bad.append((dst, "holds a narrowed number"))
        for k, v in vals:
            if k == "node" and v != dst:
                self.out.edges.append((v, dst))
            elif k == "type":
                self.out.fwd.append((dst, v, why))

    def where(self, c) -> str:
        o = offset(c.extent.start)
        return f"{self.f.name}:{self.f.ascii.count(chr(10), 0, o) + 1}"

    def wanted(self, src, T: str | None, why: str) -> None:
        """The value SRC goes where a `T *` is wanted."""
        for k, v in self.value(src):
            if k == "node" and T:
                self.out.back.append((v, T, why))

    def assign_registers(self, i: int, rhs) -> None:
        self.regs[i] = self.given(rhs)

    def visit(self, c) -> None:
        K = self.K
        k = c.kind
        if k == K.DECL_STMT:
            vs = [d for d in c.get_children() if d.kind == K.VAR_DECL]
            for d in vs:
                n = self.node_of_decl(d)
                init = [x for x in d.get_children() if x.kind.is_expression()]
                if d.type.spelling == "u32" and n is not None:
                    self.out.decl[n] = {"fn": self.fn, "name": d.spelling}
                    if len(vs) > 1 and self.in_for:
                        self.out.bad.append((n, "a loop's own declaration"))
                    if "static" in self.f.src(c)[:8]:
                        self.out.bad.append((n, "a static variable"))
                    if init:
                        self.flow(self.given(init[-1]), n, self.where(d))
                elif T := pointee(d.type):
                    if init:
                        self.wanted(init[-1], T, self.where(d))
                elif init and init[-1].kind in (K.INIT_LIST_EXPR,):
                    self.init_list(init[-1], d.type)
                for x in init:
                    self.visit(x)
            return
        if k == K.COMPOUND_LITERAL_EXPR:
            il = next((x for x in c.get_children() if x.kind == K.INIT_LIST_EXPR), None)
            if il is not None:
                self.init_list(il, c.type)
        if k == K.BINARY_OPERATOR:
            a, b = list(c.get_children())
            op = self.operator(c, a, b)
            if op == "=":
                self.visit(b)
                target = strip(self.f, a)
                if target.kind == K.DECL_REF_EXPR and (m := REG.fullmatch(target.spelling)):
                    self.assign_registers(int(m[1]), b)
                    return
                if target.kind == K.DECL_REF_EXPR and not self.f.ascii.startswith(target.spelling, offset(target.location)):
                    self.out.bad += [(n, "a macro uses it") for kind, n in self.value(a) if kind == "node"]
                if is_u32(a.type):
                    vals = self.value(a)
                    for kind, n in vals:
                        if kind == "node":
                            self.flow(self.given(b), n, self.where(c))
                elif T := pointee(a.type):
                    self.wanted(b, T, self.where(c))
                self.visit(a)
                return
            self.arithmetic(op, a, b)
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            a, b = list(c.get_children())
            for kind, n in self.value(a) + self.value(b):
                if kind == "node":
                    self.out.bad.append((n, "changed by arithmetic"))
        elif k == K.UNARY_OPERATOR:
            s = self.f.src(c)
            x = list(c.get_children())[0]
            if s.startswith(("&", "~", "-")) or s.startswith("++") or s.endswith(("++", "--")):
                for kind, n in self.value(x):
                    if kind == "node" and not (s.startswith("&") and x.type.spelling != "u32"):
                        self.out.bad.append((n, "its address is taken" if s[0] == "&" else "changed by arithmetic"))
        elif k == K.CSTYLE_CAST_EXPR:
            if T := pointee(c.type):
                x = list(c.get_children())[-1]
                self.wanted(x, T, self.where(c))
                if T in SCALARS and self.fn and not self.next:           # `G(u8, row + column)`: ROW is read as bytes
                    self.access(x, 8 * SCALARS[T], "G")
                if self.fn and not self.next and not self.fn[1].startswith("call_"):
                    self.out.casts += [n for kind, n in self.value(x) if kind == "node"]
        elif k == K.RETURN_STMT:
            x = list(c.get_children())
            if x and self.fn:
                self.flow(self.given(x[0]), ("r", self.fn), self.where(c))
        elif k == K.CALL_EXPR:
            self.call(c)
            return
        elif k == K.DECL_REF_EXPR:                          # a macro of the lifted code (SAVE, RETURN) names the variable itself
            if not self.f.ascii.startswith(c.spelling, offset(c.location)) and (n := self.node_of_decl(c.referenced)):
                self.out.bad.append((n, "a macro uses it"))
        for i, x in enumerate(c.get_children()):
            self.in_for = k == K.FOR_STMT and i == 0
            self.visit(x)
            self.in_for = False

    in_for = False

    def arithmetic(self, op: str, a, b) -> None:
        if op in ("*", "/", "%", "<<", ">>", "&", "|", "^"):
            for x in (a, b):
                for kind, n in self.value(x):
                    if kind == "node":
                        self.out.bad.append((n, f"used as a number ({op})"))

    def init_list(self, il, t) -> None:
        """`(T){ a, b }` or `{ .x = a }`: each value flows into its member."""
        K = self.K
        fields = list(t.get_canonical().get_fields())
        i = 0
        for x in il.get_children():
            m = re.match(r"\.\s*(\w+)\s*=", self.f.src(x))
            if m:
                i = next((j for j, fd in enumerate(fields) if fd.spelling == m[1]), len(fields))
                x = [y for y in x.get_children() if y.kind.is_expression()][-1]
            if i < len(fields):
                fd = fields[i]
                if fd.type.spelling == "u32":
                    self.flow(self.given(x), self.node_of_decl(fd), self.where(x))
                elif T := pointee(fd.type):
                    self.wanted(x, T, self.where(x))
            i += 1

    def call(self, c) -> None:
        K, d = self.K, c.referenced
        args = list(c.get_arguments())
        name = d.spelling if d is not None else ""
        if name == "GUEST_CALL":
            h = strip(self.f, args[0]).spelling
            for i, v in self.regs.items():
                self.flow(v, ("in", h, i), self.where(c))
            keep = self.preserved.get(h, set())
            for i in range(13):
                if f"r{i}" not in keep:
                    self.regs[i] = [("node", ("out", h, i))]
            return
        if name == "GUEST_CALL_ADDR" or name in ("run", "dispatch", "jump_to", "swi_call"):
            self.regs = {}
            for x in args:
                self.visit(x)
            return
        if name in LOADS or name in STORES:
            self.access(args[0], LOADS.get(name) or STORES[name], re.sub(r"\d+", "", name))
        elif d is not None and d.kind == K.FUNCTION_DECL and self.file_of(d) == self.f.name:
            key = self.fkey(d)
            ps = list(d.get_arguments())
            for i, x in enumerate(args[:len(ps)]):
                n = ("p", key, i)
                if ps[i].type.spelling == "u32":
                    self.flow(self.given(x), n, self.where(x))
                elif T := pointee(ps[i].type):
                    self.wanted(x, T, self.where(x))
        else:
            ps = list(d.get_arguments()) if d is not None and d.kind == K.FUNCTION_DECL else []
            for p, x in zip(ps, args):
                if T := pointee(p.type):
                    self.wanted(x, T, self.where(x))
        for x in args:
            self.visit(x)

    def access(self, a, width: int, op: str) -> None:
        """LDn/STn(node + constants): a use of the node at an offset."""
        import struct_pass as sp
        m = sp.model()
        terms = self.terms(a)
        nodes, total, named, index = [], 0, None, []
        import data_types as dt
        for k, t in enumerate(terms):
            v = [n for kind, n in self.value(t) if kind == "node"]
            s = self.f.src(t).strip()
            while s.startswith("(") and s.endswith(")") and sp.match_paren(s, 0) == len(s) - 1:
                s = s[1:-1].strip()
            if v and strip(self.f, t).kind != self.K.CONDITIONAL_OPERATOR:
                nodes += v
            elif s in m.offsets:
                total += m.offsets[s][2]
                named = named or m.offsets[s][0]
            elif sp.NUM.fullmatch(s):
                total += sp.number(s)
            elif (v := dt.const_value(s, self.defs, m.defines, dt.label_addresses(), m.offsets)) is not None:
                total += v
            else:
                index.append((s, dt.term_scale(s, self.defs, m.defines, dt.label_addresses(), m.offsets)))
        vals = [[v for v in self.value(t) if v[0] not in ("small", "hw", "derived")] for t in terms]
        if any(k == "type" for v in vals for k, _ in v) or nodes and not vals[0]:
            self.out.index += nodes                          # `obj + n`, `A_table + n`: n is a number
            nodes = []
        elif len(nodes) > 1:                                 # `a + b`: which one is the address shows later
            self.out.pairs.append(tuple(nodes))
            index += [("?", None)] * (len(nodes) - 1)
            nodes = nodes[:1]
        if len(nodes) == 1:
            n = nodes[0]
            self.out.uses.append((n, total, width, self.where(a), tuple(index), op))
            if named and m.struct(named):
                self.out.back.append((n, named, f"{self.where(a)} offset of {named}"))


# ── all files ───────────────────────────────────────────────────────────────────────────────────────────

FN_DEF = re.compile(r"^static\b[^;{}()=]*?\b(\w+)\s*\([^;{}]*\)\s*\{", re.M)


def sources(game: Path, include: Path) -> list[Path]:
    out = sorted(game.rglob("*.c"), key=lambda p: -p.stat().st_size)
    return out + ([include / SHARED] if (include / SHARED).exists() else [])


def statics_of(path: Path) -> set[str]:
    import struct_pass as sp
    return set(FN_DEF.findall(sp.blank(cformat.read(path) if path.suffix == ".c" else path.read_text(errors="replace"))))


def preserved_registers() -> dict[str, set[str]]:
    """Entry -> the registers its original leaves as they were (neither output nor clobber)."""
    import leftovers
    c = leftovers.load_contracts()
    regs = {f"r{i}" for i in range(13)}
    return {n: regs - u.outputs - u.clobbers for n, u in c.by_entry.items()}


_PRES: dict | None = None


def collect(job: tuple[str, str]) -> tuple[str, Facts]:
    path, include = Path(job[0]), Path(job[1])
    import struct_pass as sp
    global _PRES
    if _PRES is None:
        _PRES = preserved_registers()
    m = sp.model()
    f = File(path, include)
    c = Collect(f, statics_of(path), _PRES, m.globals)
    c.defs = {**sp.enum_constants(f.text), **sp.local_defines(f.text)}
    return path.name, c.run()


class Solution:
    """The type of every node."""

    def __init__(self, facts: dict[str, Facts], game: Path, seeds: dict[tuple, list[tuple[str, str]]] | None = None) -> None:
        import struct_pass as sp
        self.m = m = sp.model()
        self.facts = facts
        self.decl: dict[tuple, dict] = {}
        out, inn = defaultdict(set), defaultdict(set)
        fwd: dict[tuple, dict[str, str]] = defaultdict(dict)
        back: dict[tuple, dict[str, str]] = defaultdict(dict)
        self.bad: dict[tuple, str] = {}
        self.uses: dict[tuple, list] = defaultdict(list)
        self.index: set[tuple] = set()
        self.strides: dict[tuple, set[int]] = defaultdict(set)
        def known(t: str) -> bool:
            return bool(m.struct(t)) or t in SCALARS
        for x in facts.values():
            self.decl |= x.decl
            for a, b in x.edges:
                out[a].add(b)
                inn[b].add(a)
            for n, t, why in x.fwd:
                if known(t):
                    fwd[n].setdefault(m.canon(t), why)
            for n, t, why in x.back:
                if known(t):
                    back[n].setdefault(m.canon(t), why)
            for n, why in x.bad:
                self.bad.setdefault(n, why)
            for n, *use in x.uses:
                self.uses[n].append(use)
            self.index.update(x.index)
            for n, k in x.strides:
                if k:
                    self.strides[n].add(k)
        small = {n for x in facts.values() for n in x.small}
        # an address made from a hardware register's (`timer + 2`, through parameters and results) keeps its volatile accesses,
        # whatever else flows in: gcc dropped the write that starts the timer AgbRFU_checkID waits for, and the ROM stopped
        after = defaultdict(set)
        for x in facts.values():
            for a, b in x.derived:
                after[a].add(b)
        self.hw = {n for x in facts.values() for n in x.hw}
        work = list(self.hw)
        while work:
            n = work.pop()
            for d in (out.get(n, set()) | after.get(n, set())) - self.hw:
                self.hw.add(d)
                work.append(d)
        for n in self.hw:
            self.bad[n] = "the address of a hardware register"
        for n, d in self.decl.items():
            if d["fn"] and d["fn"][1].startswith("L_"):
                self.bad.setdefault(n, "a lifted copy stays as the lifter wrote it")
        self.labels = sorted({n for ns in (*out.values(), *inn.values()) for n in ns if n[0] == "a"} | {n for n in out if n[0] == "a"})
        for n in self.labels:
            d = m.data.get(n[1])
            if d is not None and d.shape != "scalar" and not d.pointee:
                fwd[n][m.canon(d.ctype)] = "declared in bn6f_data.h"
        for n, ts in (seeds or {}).items():
            for t, why in ts:
                fwd[n].setdefault(m.canon(t), why)
        self.out_ = out
        fwd = self.settle(fwd, out, inn)
        # backward: only where nothing flows in; an ObjectHeader * asks for no more than an object
        # `x = arg; if (n) x = obj; return x`: what X is used as says nothing about ARG, so a use goes back only through a
        # value with one source, or into the callers of a function (each hands over what the function reads)
        one = {n: ns for n, ns in inn.items() if n[0] in ("p", "in") or len(ns) == 1}
        back = self.settle(back, defaultdict(set, one), out)
        work = [n for n in small if n not in fwd]                 # what a small number reaches is a number, unless a struct flows in too
        numbers = set(work)
        while work:
            for d in out.get(work.pop(), ()):
                if d not in numbers and d not in fwd:
                    numbers.add(d)
                    work.append(d)
        for n in numbers:
            self.bad.setdefault(n, "a small number flows in")
        reach: dict[tuple, set[str]] = defaultdict(set)          # the data labels whose address can be the value (up to 3)
        for n in self.labels:
            if not any(self.m.struct(t) for t in fwd.get(n, ())):
                work, seen = [n], {n}
                while work:
                    for d in out.get(work.pop(), ()):
                        if d not in seen and len(reach[d]) < 3:
                            seen.add(d)
                            reach[d].add(n[1])
                            work.append(d)
        self.type: dict[tuple, str] = {}
        self.why: dict[tuple, str] = {}
        self.refused: dict[tuple, str] = {}
        self.missing: Counter = Counter()
        for n in [*self.decl, *(("t", x) for x in pointer_tables()), *self.labels]:
            f, b = fwd.get(n, {}), back.get(n, {}) if n[0] != "a" else {}     # an offset name used on a table is no proof of its type
            t = self.pick(set(f)) if f else None
            if f and not t:
                self.refused[n] = "two structs flow in: " + "/".join(sorted(f)[:3])
                continue
            how = "forward"
            if not t or t == "ObjectHeader" and set(b) - {"ObjectHeader"}:
                t2 = self.pick(set(b) | ({t} if t else set())) if b else None
                if not t and not t2:
                    self.refused[n] = ("used as two structs: " + "/".join(sorted(b)[:3])) if b else "no struct"
                    continue
                if t2:
                    t, how = t2, "backward"
            if n in self.bad:
                self.refused[n] = self.bad[n]
                continue
            if len(reach.get(n, ())) > 1 and t not in SCALARS and m.struct(t):
                self.refused[n] = "other data goes there too"       # a fill or a copy: one caller's object is not its type
                continue
            if n in self.index:
                self.refused[n] = "added to an address"
                continue
            size = SCALARS.get(t) or m.sizes.get(t) or m_sizes().get(t)
            uses = [u for u in self.uses.get(n, []) if u[4] != "G"]
            if any(k % size for k in self.strides_of(n)) if size else self.strides_of(n):
                self.refused[n] = "a table with another stride"
                continue
            if t in SCALARS:
                k = SCALARS[t]
                if any(w != 8 * k or o % k or any(s != k and not (s is None and k == 1) for _, s in ix) for o, w, _, ix, _ in uses):
                    self.refused[n] = "accesses of another size"
                    continue
                self.type[n], self.why[n] = t, how
                continue
            miss = [(o, w, at) for o, w, at, ix, _ in uses if not ix and not m.at_offset(t, o, w)]
            if miss:
                self.refused[n] = "no such member"
                for o, w, at in miss:
                    self.missing[t, o, w, at] += 1
                continue
            self.type[n], self.why[n] = t, f"{how}: {(f or b).get(t) or next(iter((f or b).values()))}"
        for x in facts.values():
            for ns in x.pairs:                       # the address is the one with a struct, else the first
                base = next((n for n in ns if n in self.type), ns[0])
                self.index |= {n for n in ns if n != base}
        for n in self.index & set(self.type):
            self.refused[n] = "added to an address"
            del self.type[n]
        self.records: list = []
        self.unnamed(out)
        self.keep({n for n in self.uses} | {n for x in facts.values() for n in x.casts}, inn)

    def keep(self, wanted: set[tuple], inn: dict[tuple, set]) -> None:
        """Only the values that are read through, or cast to a pointer, and what leads to them, so that the conversion is
        where the address comes in. A register that is only saved and restored stays a number: its type is no news."""
        work, seen = list(wanted), set(wanted)
        while work:
            for p in inn.get(work.pop(), ()):
                if p not in seen:
                    seen.add(p)
                    work.append(p)
        for n in [n for n in self.type if n not in seen]:
            del self.type[n]
            self.refused[n] = "nothing reads through it"

    def unnamed(self, out: dict[tuple, set]) -> None:
        """Values no struct is known for, but whose accesses show a layout: the values one address flows through are one
        object. Its type is the element all accesses read (`u8 *`), or a record with a field for each (param_types.py)."""
        import data_types as dt
        up: dict[tuple, tuple] = {}

        def find(n: tuple) -> tuple:
            while up.get(n, n) != n:
                up[n] = up.get(up[n], up[n])
                n = up[n]
            return n
        free = {n for n, why in self.refused.items() if why == "no struct" and n not in self.bad and n not in self.index}
        regs = {n for n in out if n[0] in ("in", "out")} | {d for ds in out.values() for d in ds if d[0] in ("in", "out")}
        open_ = free | regs
        for a, ds in out.items():
            for d in ds:
                if a in open_ and d in open_:
                    up[find(a)] = find(d)
        flows: dict[tuple, list[tuple]] = defaultdict(list)
        for n in open_:
            flows[find(n)].append(n)
        for root in [r for r, ns in flows.items() if sum(n in free for n in ns) > 80]:      # a register that everything passes
            for n in flows[root]:                                                            # through: without the registers
                up.pop(n, None)
            for a in flows[root]:
                for d in out.get(a, ()):
                    if a in free and d in free:
                        up[find(a)] = find(d)
            for n in flows.pop(root):
                flows[find(n)].append(n)
        typed_near = {n for n in self.type}
        for ns in sorted(flows.values(), key=lambda x: min(map(str, x))):
            acc = sorted(((n, u) for n in ns for u in self.uses.get(n, [])), key=str)
            acc = [x for x in acc if x[1][4] != "G"] or acc               # a cast says less than a read
            mine = [n for n in ns if n in free]
            if not acc or not mine:
                continue
            if len(mine) > 80:
                self.refuse(mine, "no struct: more than 80 values in one flow")
                continue
            if any(d in typed_near or d in self.refused and d not in free for n in ns for d in out.get(n, ()) if d[0] not in ("in", "out")):
                self.refuse(mine, "no struct, and it flows into a value of another kind")
                continue
            a_ = [dt.Access("x", "LD" if op == "G" else op, w, o, bool(ix), False, at, 0, "", False, o, ix, "") for _, (o, w, at, ix, op) in acc]
            f = self.layout(a_)
            if isinstance(f, str):
                self.refuse(mine, "no layout: " + re.sub(r"0x[0-9a-f]+|\d+", "N", f))
                continue
            t, record = f
            steps = {k for n in ns for k in self.strides.get(n, ())}
            if record is not None and steps:
                if len(steps | ({record.stride} if record.stride else set())) > 1 or max(x.end for x in record.members) > (k := min(steps)) \
                        or k % max(x.width // 8 for x in record.members):
                    self.refuse(mine, "no layout: a table with another stride")
                    continue
                record.stride = record.size = k
            elif steps and any(k % SCALARS[t] for k in steps):
                self.refuse(mine, "no layout: a table with another stride")
                continue
            if record is not None:
                owner = min((n for n, _ in acc), key=lambda n: str(n))
                record.label = min((n[1] for n in mine if n[0] == "a"), default=None) or self.label(owner)
                t = record.type
                self.records.append((record, sorted(mine, key=str)))
            for n in mine:
                self.type[n], self.why[n] = t, "layout of its accesses"
                self.refused.pop(n, None)

    def strides_of(self, n: tuple) -> set[int]:
        return self.strides.get(n, set()) | {k for d in self.out_.get(n, ()) for k in self.strides.get(d, ())}

    def refuse(self, ns: list[tuple], why: str) -> None:
        for n in ns:
            self.refused[n] = why

    def label(self, n: tuple) -> str:
        d = self.decl.get(n)
        if n[0] == "t":
            return n[1] + "_element"
        if n[0] == "a":
            return n[1]
        name = f"{d['fn'][1] if d and d['fn'] else n[2] if n[0] == 'f' else n[1]}_{'result' if n[0] == 'r' else d['name'] if d else n[-1]}"
        return re.sub(r"^call_", "", name)

    @staticmethod
    def layout(acc: list):
        """(element type, None), or ("", the record), or the reason there is neither."""
        import data_types as dt
        widths, scales = {a.width for a in acc}, {k for a in acc for _, k in a.iterms}
        if len(widths) == 1:
            e = next(iter(widths)) // 8
            if scales <= {e} and all(a.full % e == 0 for a in acc) and (scales or {a.full for a in acc} == {0}) or e == 1 and scales == {None}:
                return dt.CTYPE[8 * e, all(a.op == "LDS" for a in acc)], None
        r = dt.infer_record("x", acc, 0x02000000, False, None)
        return r if isinstance(r, str) else ("", r)

    def pick(self, types: set[str]) -> str | None:
        """The one struct of TYPES; objects of several kinds have their common header."""
        import struct_pass as sp
        types = {t for t in types if t not in SCALARS} or types          # a copy takes any object as bytes
        if types <= set(SCALARS):
            return next(iter(types)) if len(types) == 1 else None
        if t := sp.pick_type(self.m, types):
            return t
        return "ObjectHeader" if types and all(self.m.compatible("ObjectHeader", t) for t in types) else None

    def settle(self, first: dict[tuple, dict[str, str]], nxt: dict[tuple, set], prev: dict[tuple, set]) -> dict:
        """The types that reach each node. A value where two structs meet (a copy routine, a list of any object) is typed as
        neither, and hands neither on: the nodes past it keep what else they know."""
        stop: set[tuple] = set()
        while True:
            types: dict[tuple, dict[str, str]] = defaultdict(dict)
            for n, ts in first.items():
                types[n].update(ts)
            self.spread(types, nxt, stop)
            clash = {n for n, ts in types.items() if n not in stop and len(ts) > 1 and self.pick(set(ts)) in (None, "ObjectHeader")}
            # the first ones: no node before them has the same clash
            new = {n for n in clash if not any(p in clash for p in prev.get(n, ()))} or clash
            if not new:
                return types
            stop |= new

    @staticmethod
    def spread(types: dict[tuple, dict[str, str]], nxt: dict[tuple, set], stop: set[tuple] = frozenset()) -> None:
        work = [n for n in types if n not in stop]
        while work:
            n = work.pop()
            for d in nxt.get(n, ()):
                new = {t: w for t, w in types[n].items() if t not in types.get(d, {})}
                if new:
                    types[d].update(new)
                    if d not in stop:
                        work.append(d)


_SIZES: dict[str, int] | None = None


def m_sizes() -> dict[str, int]:
    global _SIZES
    if _SIZES is None:
        import data_types as dt
        _SIZES = dt.record_sizes()
    return _SIZES


def seeds(names: list[str]) -> dict[tuple, list[tuple[str, str]]]:
    """Entry registers whose captured values are all addresses of typed globals of one struct (struct_infer, source e)."""
    import struct_infer as si
    import struct_pass as sp
    m = sp.model()
    at: dict[int, str] = {}
    for n, a in si.global_addresses().items():
        if n in m.globals:
            t = m.globals[n]
            at[a] = "BattleObject" if m.compatible("BattleObject", t) and m.struct(t).name.endswith("BattleObject") else t
    for n, a in si.global_addresses().items():
        for _, off, t in si.NESTED.get(m.globals.get(n, ""), ()):
            at.setdefault(a + off, t)
    out: dict[tuple, list] = {}
    for name, rec in si.entry_registers(names).items():
        for r, values in enumerate(rec["values"]):
            if values and all(v in at for v in values):
                t = sp.pick_type(m, {at[v] for v in values})
                if t:
                    out["in", name, r] = [(t, f"r{r} of {name} in all {rec['calls']} captured calls")]
    return out


def gather(game: Path, include: Path, jobs: int) -> dict[str, Facts]:
    with cf.ProcessPoolExecutor(jobs) as pool:
        return dict(pool.map(collect, [(str(p), str(include)) for p in sources(game, include)]))


# ── the rewrite ─────────────────────────────────────────────────────────────────────────────────────────

OPT = os.environ.get("VALUE_TYPES_OPT", "-O0")     # verify: without optimization a pointer and a u32 give the same code
RAW = os.environ.get("VALUE_TYPES_RAW") == "1"    # G(T, A_eX) for &eX: the constant, not a linker symbol, so that objects compare


class Writer(Reader):
    """Edits of one file for a table of node types."""

    def __init__(self, f: File, statics, preserved, globals_, types: dict[tuple, str]) -> None:
        super().__init__(f, statics, preserved, globals_)
        import struct_pass as sp
        self.types, self.m = types, sp.model()
        self.pre: dict[int, list[tuple[int, str]]] = defaultdict(list)       # offset -> [(depth, text)]
        self.post: dict[int, list[tuple[int, str]]] = defaultdict(list)
        self.repl: list[tuple[int, int, str]] = []
        self.wraps: Counter = Counter()                                       # function -> new G(T, x)
        self.bad: list[tuple[tuple, str]] = []
        self.depth = 0
        self.done_fields: set[int] = set()
        self.adapter = False

    # -- edits -------------------------------------------------------------------------------------

    def span(self, c) -> tuple[int, int]:
        return offset(c.extent.start), offset(c.extent.end)

    def around(self, c, before: str, after: str = "") -> None:
        a, z = self.span(c)
        self.pre[a].append((self.depth, before))
        if after:
            self.post[z].append((self.depth, after))

    def result(self) -> str:
        t = self.f.text
        events: list[tuple[int, int, int, str, int]] = []
        for a, z, s in self.repl:
            events.append((a, 1, 0, s, z))
        for z, xs in self.post.items():
            for d, s in xs:
                events.append((z, -1, -d, s, z))                 # closing: inner first
        for a, xs in self.pre.items():
            for d, s in xs:
                events.append((a, 0, d, s, a))                   # opening: outer first
        events.sort(key=lambda e: (e[0], e[1], e[2]))
        out, i = [], 0
        for at, _, _, s, z in events:
            if at < i:
                raise ValueError(f"{self.f.name}: overlapping edits at {at}")
            out += [t[i:at], s]
            i = z
        return "".join(out) + t[i:]

    # -- declarations ------------------------------------------------------------------------------

    def retype(self, start: int, T: str) -> None:
        """`u32 x` at START -> `T *x`."""
        m = re.match(r"(?:const\s+)?u32\b\s*", self.f.ascii[start:start + 40])
        if not m:
            raise ValueError(f"{self.f.name}:{start}: no u32 here: {self.f.ascii[start:start + 40]!r}")
        self.repl.append((start, start + m.end(), f"{T} *"))

    def fields(self, rec) -> None:
        K = self.K
        groups: dict[int, list] = defaultdict(list)
        for fd in rec.get_children():
            if fd.kind == K.FIELD_DECL:
                groups[offset(fd.extent.start)].append(fd)
        for start, fs in groups.items():
            ts = [self.types.get(self.node_of_decl(x)) if x.type.spelling == "u32" else None for x in fs]
            if not any(ts):
                continue
            if len(fs) == 1:
                self.retype(start, ts[0])
                continue
            end = offset(fs[-1].extent.end)
            out, run = [], []
            for x, t in zip(fs, ts):
                if t:
                    if run:
                        out.append("u32 " + ", ".join(run) + ";")
                        run = []
                    out.append(f"{t} *{x.spelling};")
                else:
                    run.append(x.spelling)
            if run:
                out.append("u32 " + ", ".join(run) + ";")
            self.repl.append((start, end, " ".join(out).rstrip(";")))

    def run(self) -> str:
        K = self.K
        for c in self.f.top():
            if c.kind == K.STRUCT_DECL:
                if offset(c.location) not in self.done_fields:
                    self.done_fields.add(offset(c.location))
                    self.fields(c)
            elif c.kind == K.FUNCTION_DECL:
                self.function(c)
        return self.result()

    def function(self, c) -> None:
        K, key = self.K, self.fkey(c)
        body = next((k for k in c.get_children() if k.kind == K.COMPOUND_STMT), None)
        for i, p in enumerate(c.get_arguments()):
            n = ("p", key, i)
            self.params[offset(p.location)] = n
            if p.type.spelling == "u32" and n in self.types:
                self.retype(offset(p.extent.start), self.types[n])
        if c.result_type.spelling == "u32" and ("r", key) in self.types:
            a = offset(c.extent.start)
            head = self.f.ascii[a:offset(c.location)]
            m = list(re.finditer(r"\bu32\b\s*", head))[-1]
            self.repl.append((a + m.start(), a + m.end(), f"{self.types['r', key]} *"))
        if body is None:
            return
        self.fn, self.adapter = key, c.result_type.spelling == "Next"
        for k in body.get_children():
            self.stmt(k)
        self.fn, self.adapter = None, False

    # -- expressions -------------------------------------------------------------------------------

    def have(self, c) -> str | None:
        """The struct C points to in the new text (None: a number)."""
        K = self.K
        while c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            kids = list(c.get_children())
            if len(kids) != 1:
                return None
            c = kids[0]
        if t := pointee(c.type):
            return t
        if c.kind == K.ARRAY_SUBSCRIPT_EXPR:
            return self.types.get(self.table_node(c) or ())
        if c.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) and is_u32(c.type):
            return self.types.get(self.node_of_decl(c.referenced) or ())
        if c.kind == K.CALL_EXPR and is_u32(c.type):
            d = c.referenced
            if d is not None and d.kind == K.FUNCTION_DECL and self.file_of(d) == self.f.name:
                return self.types.get(("r", self.fkey(d)))
        if c.kind == K.CONDITIONAL_OPERATOR:
            a, b = (self.have(x) for x in list(c.get_children())[1:])
            return a if a and (a == b) else None
        return None

    def same(self, a: str, b: str) -> bool:
        return self.m.canon(a) == self.m.canon(b)

    def expr(self, c, want: str | None = None, truth: bool = False) -> None:
        """Rewrite C for a place that wants a `WANT *`, a number (None), or a truth value."""
        self.depth += 1
        try:
            self._expr(c, want, truth)
        finally:
            self.depth -= 1

    def _expr(self, c, want: str | None, truth: bool) -> None:
        K, k = self.K, c.kind
        if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            kids = list(c.get_children())
            if len(kids) == 1:
                return self.expr(kids[0], want, truth)
        if k == K.CONDITIONAL_OPERATOR:
            a, b, d = list(c.get_children())
            self.expr(a, None, True)
            inner = want or (self.have(c) if truth else None)
            self.expr(b, inner)
            self.expr(d, inner)
            return
        was = pointee(c.type)
        now = self.have(c)
        if k == K.CSTYLE_CAST_EXPR:
            inner = list(c.get_children())[-1]
            if was:
                src = self.f.src(c)
                got = self.have(inner) or self.have(strip(self.f, inner))
                if got and re.match(r"G\s*\(", src) and pointee(inner.type) is None:       # G(T, x), x now a pointer
                    core = strip(self.f, inner)
                    a, z = self.span(c)
                    x0, x1 = self.span(core)
                    if self.same(got, was):
                        self.repl += [(a, x0, ""), (x1, z, "")]
                        return self.children(core)
                    if self.m.compatible(was, got) or self.m.compatible(got, was):
                        self.repl += [(a, x0, f"(({was} *)"), (x1, z, ")")]
                        return self.children(core)
                if not got and not RAW and re.match(r"G\s*\(", src) and (text := self.table_element(inner, was)):
                    self.repl.append((*self.span(c), text))              # G(Row, A_rows + i * 12) -> &rows[i]
                    return None
                return self.expr(inner, None, True)              # G takes a number or a pointer
            if c.type.spelling in ("u32", "uintptr_t", "s32"):
                got = self.have(strip(self.f, inner))
                if got and want and c.type.spelling != "s32":     # `(u32)(uintptr_t)p` passed where a pointer is wanted now
                    core = strip(self.f, inner)
                    a, z = self.span(c)
                    x0, x1 = self.span(core)
                    if self.same(got, want) or self.m.compatible(want, got):
                        self.repl += [(a, x0, "" if self.same(got, want) else f"({want} *)"), (x1, z, "")]
                        return self.children(core)
                if want and self.wrap(c, want):
                    return None
                return self.expr(inner, None, bool(got))          # the cast itself makes the number
            return self.expr(inner, None)
        if now and not was:                                       # a value this pass types
            if want:
                if not self.same(now, want):
                    if not (self.m.compatible(want, now) or self.m.compatible(now, want)):
                        n = [v for kk, v in self.value(c) if kk == "node"]
                        self.bad += [(x, f"goes where a {want} * is wanted") for x in n]
                    self.around(c, f"({want} *)")
            elif not truth:
                self.around(c, "(u32)(uintptr_t)")
            return self.children(c)
        if was and want and (not self.same(was, want) or c.type.spelling.startswith("const ")):
            self.around(c, f"({want} *)")
            return self.children(c)
        if want and not was:                                      # a number where a pointer is wanted
            s = self.f.src(c).strip()
            if s in ("0", "0u"):
                if s == "0u":
                    self.repl.append((*self.span(c), "0"))
                return
            m = re.fullmatch(r"A_(\w+)", s)
            if m and self.same(self.m.globals.get(m[1], ""), want):
                self.repl.append((*self.span(c), f"G({want}, {s})" if RAW else "&" + m[1]))
                return
            if self.wrap(c, want):
                return
        self.children(c)

    def label_text(self, c, T: str) -> str | None:
        """The table or record at the data label C as a `T *`: `chips` or `&chip`."""
        m = re.fullmatch(r"A_(\w+)", self.f.src(strip(self.f, c)).strip())
        if not m or self.types.get(("a", m[1])) != T:
            return None
        d = self.m.data.get(m[1])
        if d is not None and self.m.canon(d.ctype) != self.m.canon(T):
            return None                                   # its declaration says another type
        return (f"({T} *)" if d is not None and d.const else "") + ("&" if (d.shape in ("record", "scalar") if d else not self.types.get(("stride", m[1]))) else "") + m[1]

    def table_element(self, c, T: str) -> str | None:
        """`A_chips + i * 44` as `&chips[i]`, `base + i * 44` as `&base[i]`."""
        x = strip(self.f, c)
        if x.kind != self.K.BINARY_OPERATOR:
            return self.label_text(c, T)
        got = self.element(x)
        if not got or got[1] is None or got[2] != self.types.get(("size", T)):
            return None
        base, i, _ = got
        text = self.label_text(base, T)
        if text is None and self.have(strip(self.f, base)) == T:
            text = self.f.src(strip(self.f, base))
        idx = self.f.src(i).strip()
        if text is None or text.startswith("&") or ")&" in text or any(k != "stride" for k, _ in self.value(i)) or re.search(r"\b(?:LD|G\b)|A_", idx):
            return None
        cast, text = (text[:text.index(")") + 1], text[text.index(")") + 1:]) if text.startswith("(") else ("", text)
        return f"{cast}&{text}[{idx[1:-1] if idx.startswith('(') and idx.endswith(')') and idx.count('(') == 1 else idx}]"

    def wrap(self, c, T: str) -> bool:
        if not RAW and (text := self.table_element(c, T)):
            self.repl.append((*self.span(c), text))
            return True
        self.around(c, f"G({T}, ", ")")
        self.wraps[self.fn] += 1
        return False

    def children(self, c) -> None:
        """The parts of an expression whose own value has been dealt with."""
        K, k = self.K, c.kind
        kids = list(c.get_children())
        if k == K.CALL_EXPR:
            d = c.referenced
            args = list(c.get_arguments())
            own = d is not None and d.kind == K.FUNCTION_DECL and self.file_of(d) == self.f.name
            ps = list(d.get_arguments()) if d is not None and d.kind == K.FUNCTION_DECL else []
            for i, x in enumerate(args):
                T = None
                if i < len(ps):
                    T = pointee(ps[i].type) or (self.types.get(("p", self.fkey(d), i)) if own and ps[i].type.spelling == "u32" else None)
                    if pointee(ps[i].type) and pointee(x.type) and not self.have(strip(self.f, x)):
                        T = None
                self.expr(x, T)
            return
        if k == K.BINARY_OPERATOR:
            a, b = kids
            op = re.sub(r"\s|\(|\)", "", self.f.ascii[offset(a.extent.end):offset(b.extent.start)])
            if op == "=":
                t = strip(self.f, a)
                T = self.have(t) if t.kind != K.CSTYLE_CAST_EXPR else pointee(a.type)
                if t.kind == K.DECL_REF_EXPR and REG.fullmatch(t.spelling):
                    return self.expr(b, None)
                self.children(t)
                return self.expr(b, T if T and (not pointee(b.type) or not pointee(a.type)) else None, bool(pointee(b.type)))
            if op in ("==", "!=", "<", ">", "<=", ">="):
                ha, hb = self.have(strip(self.f, a)), self.have(strip(self.f, b))
                za, zb = (self.f.src(strip(self.f, x)).strip() in ("0", "0u") for x in (a, b))
                if op in ("==", "!=") and (za or zb):
                    return (self.expr(a, None, True), self.expr(b, None, True))[0]
                if ha and hb and self.same(ha, hb):
                    return (self.expr(a, ha), self.expr(b, hb))[0]
                return (self.expr(a, None), self.expr(b, None))[0]
            if op in ("&&", "||"):
                return (self.expr(a, None, True), self.expr(b, None, True))[0]
            if op == ",":
                return (self.expr(a, None, True), self.expr(b, None))[0]
            return (self.expr(a, None), self.expr(b, None))[0]
        if k == K.UNARY_OPERATOR:
            s = self.f.src(c)
            return self.expr(kids[0], None, s.startswith(("!", "*", "&")))
        if k == K.COMPOUND_LITERAL_EXPR:
            il = next((x for x in kids if x.kind == K.INIT_LIST_EXPR), None)
            if il is not None:
                self.init_list(il, c.type)
            return
        if k == K.INIT_LIST_EXPR:
            return self.init_list(c, c.type)
        if k == K.MEMBER_REF_EXPR or k == K.ARRAY_SUBSCRIPT_EXPR:
            for i, x in enumerate(kids):
                self.expr(x, None, i == 0)
            return
        for x in kids:
            if x.kind.is_expression():
                self.expr(x, None)
            elif x.kind.is_statement():
                self.stmt(x)

    def init_list(self, il, t) -> None:
        fields = list(t.get_canonical().get_fields())
        i = 0
        for x in il.get_children():
            m = re.match(r"\.\s*(\w+)\s*=", self.f.src(x))
            if m:
                i = next((j for j, fd in enumerate(fields) if fd.spelling == m[1]), len(fields))
                x = [y for y in x.get_children() if y.kind.is_expression()][-1]
            T = None
            if i < len(fields):
                T = pointee(fields[i].type) or (self.types.get(self.node_of_decl(fields[i])) if fields[i].type.spelling == "u32" else None)
                if pointee(fields[i].type) and pointee(x.type):
                    T = None
            self.expr(x, T)
            i += 1

    # -- statements --------------------------------------------------------------------------------

    def stmt(self, c) -> None:
        K, k = self.K, c.kind
        if k == K.DECL_STMT:
            vs = [d for d in c.get_children() if d.kind == K.VAR_DECL]
            ts = [self.types.get(self.node_of_decl(d)) if d.type.spelling == "u32" else None for d in vs]
            if self.adapter and len(vs) > 1:              # an adapter stays short (lint.py): its saved registers keep one declaration
                self.bad += [(self.node_of_decl(d), "an adapter's list of registers") for d, t in zip(vs, ts) if t]
            for j, (d, t) in enumerate(zip(vs, ts)):
                if j == 0 and t:
                    self.retype(offset(d.extent.start), t)
                elif j and (t or ts[j - 1]):                  # `u32 a = x, b = y;` -> `u32 a = x; T *b = y;`
                    a, z = offset(vs[j - 1].extent.end), offset(d.location)
                    self.repl.append((a, z, f"; {t} *" if t else "; u32 "))
                init = [x for x in d.get_children() if x.kind.is_expression()]
                if init:
                    x = init[-1]
                    if x.kind == K.INIT_LIST_EXPR and d.type.get_canonical().kind.name == "RECORD":
                        self.init_list(x, d.type)
                    else:
                        T = t or pointee(d.type)
                        self.expr(x, T if not (pointee(d.type) and pointee(x.type)) else None, bool(pointee(d.type)))
            return
        if k == K.RETURN_STMT:
            for x in c.get_children():
                T = self.types.get(("r", self.fn))
                self.expr(x, T, bool(pointee(x.type)))
            return
        if k in (K.IF_STMT, K.WHILE_STMT, K.DO_STMT, K.FOR_STMT, K.SWITCH_STMT):
            for x in c.get_children():
                if x.kind.is_expression():
                    self.expr(x, None, k != K.SWITCH_STMT)
                else:
                    self.stmt(x)
            return
        if k.is_expression():
            return self.expr(c, None, True)
        for x in c.get_children():
            if x.kind.is_expression():
                self.expr(x, None, k != K.CASE_STMT)
            else:
                self.stmt(x)


def write_headers(include: Path, types: dict[tuple, str], records: list) -> None:
    """The records the values need (bn6f_records.h) and the element type of the pointer tables (bn6f_data.h)."""
    import data_types as dt
    used = set(types.values())
    path = include / "bn6f_records.h"
    text = path.read_text()
    have = set(re.findall(r"^typedef struct (\w+)", text, re.M))
    for r, nodes in records:
        if r.type not in used or r.type in have:
            continue
        have.add(r.type)
        who = ", ".join(dict.fromkeys(NAMES(n) for n in nodes if not str(NAMES(n)).startswith("call_")))
        body = "\n".join(x for x in dt.typedef_text(r, 0).splitlines() if "offsetof(" not in x) + "\n"
        shape = f"a table of records, stride {r.stride}" if r.stride else "one record"
        text += (f"\n/* 0x00000000 {r.type}: {shape}, {r.size} bytes, what these values point to: {who[:300]}; field names are "
                 f"offsets, not meanings (python3 tools/value_types.py show) */" + body[body.index("\n"):])
    for n, t in types.items():
        if n[0] == "f" and n[1] == RECORDS:
            block = re.search(rf"^typedef struct {n[2]} \{{\n.*?^\}} {n[2]};", text, re.M | re.S)
            if block:
                new = re.sub(rf"^(\s+)u32 {n[3]};(\s*/\* 0x[0-9A-Fa-f]+)(?: -> \w+)?( \*/)", rf"\g<1>{t} *{n[3]};\g<2> -> {t}\g<3>", block[0], flags=re.M)
                if new == block[0]:
                    raise SystemExit(f"{n[2]}.{n[3]}: no such line in {RECORDS}")
                text = text[:block.start()] + new + text[block.end():]
    path.write_text(text)
    path.write_text(dt.render_records([], path))            # in address order, with the names used ahead of their record
    path = include / "bn6f_data.h"
    text = path.read_text()
    import struct_pass as sp
    lines = []
    for n, t in types.items():
        if n[0] == "a" and n[1] not in sp.model().data:
            a = dt.label_addresses()
            at, k = a.get("A_" + n[1]) or a[n[1]], types.get(("stride", n[1]))
            const = "const " if False else ""
            lines.append(f"#define {n[1]} (({const}{t} *)(uintptr_t)A_{n[1]})   /* 0x{at:08X} record array, unsized, stride {k} */" if k else
                         f"#define {n[1]} (*({const}{t} *)(uintptr_t)A_{n[1]})   /* 0x{at:08X} record */")
    if lines:
        text = text.rstrip("\n") + "\n" + "\n".join(sorted(lines)) + "\n"
        path.write_text(text)
        text = dt.render([], path)
    for n, t in types.items():
        if n[0] == "t":
            text = re.sub(rf"^(#define {n[1]} \(\()const u32 \*(\)\(uintptr_t\))", rf"\g<1>{t} *const *\g<2>", text, flags=re.M)
    path.write_text(text)


def NAMES(n: tuple) -> str:
    d = DECL.get(n)
    if n[0] == "f":
        return f"{n[2]}.{n[3]}"
    return n[1] if n[0] == "t" else f"{n[1][1]}()" if n[0] == "r" else f"{d['fn'][1]}({d['name']})" if d and d["fn"] else str(n[1:])


def write(job: tuple[str, str, dict]) -> tuple[str, str, str | None, Counter, list]:
    path, include, types = Path(job[0]), Path(job[1]), job[2]
    import struct_pass as sp
    f = File(path, include)
    w = Writer(f, statics_of(path), {}, sp.model().globals, types)
    w.defs = {**sp.enum_constants(f.text), **sp.local_defines(f.text)}
    try:
        new = w.run()
    except (ValueError, IndexError) as e:
        return path.name, f.text, None, Counter(), [(None, f"{type(e).__name__}: {e}")]
    return path.name, f.text, new, w.wraps, w.bad


# ── objects ─────────────────────────────────────────────────────────────────────────────────────────────

def compile_object(job: tuple[str, str]) -> tuple[str, dict[str, str], str]:
    """(file, {function: hash of its code and relocations; "": the data}, errors)."""
    import cast_pass
    src, include = job
    with tempfile.TemporaryDirectory() as d:
        o = Path(d) / "x.o"
        cmd = [x if not x.startswith("-I") else f"-I{include}" for x in cast_pass.GCC if x != "-Os"] + [OPT, src, "-o", str(o)]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode:
            return Path(src).name, {}, r.stderr[:60000]
        code = subprocess.run(["arm-none-eabi-objdump", "-d", "-r", str(o)], capture_output=True, text=True).stdout
        data = subprocess.run(["arm-none-eabi-objdump", "-s", "-j", ".rodata*", "-j", ".data*", str(o)], capture_output=True, text=True).stdout
        out = {"": hashlib.sha1(data.split("\n", 3)[-1].encode()).hexdigest()}
        for part in re.split(r"^Disassembly of section \.\w+\.", code, flags=re.M)[1:]:
            name, body = part.split(":\n", 1)
            out[name] = hashlib.sha1(body.encode()).hexdigest()
        return Path(src).name, out, ""


def objects(game: Path, include: Path, jobs: int, only: set[str] | None = None) -> dict[str, tuple[dict, str]]:
    files = [p for p in sources(game, include) if p.suffix == ".c" and (only is None or p.name in only)]
    with cf.ProcessPoolExecutor(jobs) as pool:
        return {n: (h, e) for n, h, e in pool.map(compile_object, [(str(p), str(include)) for p in files])}


# ── the pass ────────────────────────────────────────────────────────────────────────────────────────────

def clean_functions() -> set[str]:
    """The typed functions with no flaw: a new G(T, x) in one of them is a step back."""
    import north_star as ns
    return {fn.name for fns in ns.typed_parts().values() for fn in fns if not ns.failures(fn)}


def solve(game: Path = GAME, include: Path = INCLUDE, jobs: int = 5) -> tuple[Solution, dict[str, Facts]]:
    facts = gather(game, include, jobs)
    names = sorted({n[1] for x in facts.values() for e in x.edges for n in e if n[0] == "in"})
    return Solution(facts, game, seeds(names)), facts


def rewrite(types: dict[tuple, str], game: Path, include: Path, jobs: int, clean: set[str]) -> tuple[dict[str, str], dict[tuple, str]]:
    """({file: new text}, the types that held): nodes that cause a conflict or a new G(T, x) in a clean function go."""
    types = dict(types)
    for _ in range(12):
        with cf.ProcessPoolExecutor(jobs) as pool:
            res = list(pool.map(write, [(str(p), str(include), types) for p in sources(game, include)]))
        drop: set[tuple] = set()
        for name, _, new, wraps, bad in res:
            for n, why in bad:
                if n is None:
                    raise SystemExit(f"{name}: {why}")
                drop.add(n)
            for fn, k in wraps.items():
                if fn and fn[1] in clean:
                    drop |= {n for n in types if n[0] in ("p", "r") and n[1] == fn or
                             n[0] == "v" and DECL.get(n, {}).get("fn") == fn}
        drop &= set(types)
        if not drop:
            return {n: new for n, old, new, _, _ in res if new is not None and new != old}, types
        for n in drop:
            del types[n]
    raise SystemExit("the types did not settle in 12 rounds")


DECL: dict[tuple, dict] = {}


def with_sizes(s: Solution, game: Path) -> dict[tuple, str]:
    """The types, with what the writer has to know besides: the size of each struct and the stride of the new tables. A label
    whose bare name the game files use for something else, or a table of numbers, stays an address."""
    import struct_pass as sp
    out: dict = dict(s.type)
    sizes = {**s.m.sizes, **m_sizes(), **{r.type: r.size for r, _ in s.records}, **SCALARS}
    stride = {r.type: r.stride for r, _ in s.records}
    words = set(re.findall(r"[A-Za-z_]\w*", "\n".join(sp.blank(p.read_text(errors="replace")) for p in game.rglob("*.c"))))
    for n, t in s.type.items():
        out["size", t] = sizes.get(t)
        if n[0] == "a" and n[1] not in s.m.data:
            if n[1] in words or t in SCALARS:
                del out[n]
            elif s.strides_of(n) or stride.get(t):
                out["stride", n[1]] = sizes.get(t)
    return out


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=("stats", "show", "apply", "verify"))
    ap.add_argument("names", nargs="*")
    ap.add_argument("--game", default=str(GAME))
    ap.add_argument("--include", default=str(INCLUDE))
    ap.add_argument("--old", help="verify: the game directory before the pass")
    ap.add_argument("--old-include", default=None)
    ap.add_argument("-j", "--jobs", type=int, default=5)
    a = ap.parse_args()
    game, include = Path(a.game), Path(a.include)
    if a.cmd == "verify":
        new = objects(game, include, a.jobs)
        old = objects(Path(a.old), Path(a.old_include or include), a.jobs)
        bad = [n for n in new if new[n] != old.get(n)]
        for n in bad:
            a_, b_ = new[n][0], old.get(n, ({}, ""))[0]
            names = [k or "(data)" for k in sorted({*a_, *b_}) if a_.get(k) != b_.get(k)]
            print(f"{n}: {new[n][1] or str(len(names)) + ' functions differ: ' + ' '.join(names)}")
        print(f"{len(new)} objects, {len(new) - len(bad)} identical; {sum(len(v[0]) for v in new.values())} functions")
        raise SystemExit(bool(bad))
    s, facts = solve(game, include, a.jobs)
    for n, x in facts.items():
        for e in x.errors:
            print("parse error:", e[:200])
    DECL.update(s.decl)
    if a.cmd == "show":
        for n, d in s.decl.items():
            if (d["fn"] or ("", ""))[1] in a.names or n[0] == "f" and n[2] in a.names:
                print(n, d["name"], s.type.get(n, "-"), s.why.get(n) or s.refused.get(n))
        return
    print(f"{len(s.decl)} u32 values: {len(s.type)} typed; by kind " +
          ", ".join(f"{k} {v}" for k, v in Counter(n[0] for n in s.type).most_common()))
    print("refused: " + ", ".join(f"{k} {v}" for k, v in Counter(re.sub(r": .*", "", w) for w in s.refused.values()).most_common()))
    if a.cmd == "stats":
        miss: dict[tuple, int] = Counter()
        for (t, o, w, _), k in s.missing.items():
            miss[t, o, w] += k
        for (t, o, w), k in sorted(miss.items(), key=lambda kv: -kv[1])[:60]:
            print(f"  no member: {t} +{o:#x} {w}-bit  {k} uses")
        return
    new, types = rewrite(with_sizes(s, game), game, include, a.jobs, clean_functions())
    write_headers(include, types, s.records)
    for n, t in new.items():
        (include / n).write_text(t) if n == SHARED else cformat.write(game / n, t)
    print(f"{sum(n in s.decl or n[0] in 'at' for n in types)} values typed in {len(new)} files")


if __name__ == "__main__":
    main()
