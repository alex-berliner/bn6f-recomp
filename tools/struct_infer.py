#!/usr/bin/env python3
"""Struct inference: gives the untyped u32 bases of typed functions a struct type, with evidence (no model).

  tools/struct_infer.py run [--game DIR] [--out FILE]   infer, write build-claude-convert/_infer/types.json
  tools/struct_infer.py show NAME...                    the inferred entries and their evidence for those functions
  tools/struct_infer.py stats                           counts by source, rejects by reason

The struct pass (tools/struct_pass.py) names the struct of a `u32` base from the offset constants used with it
(`p + oX_F`) or the pointer field it was loaded from. Most of the 11,000 accesses it leaves have a numeric offset
(`LD8(beast + 7)`), so no name says what `beast` is. This tool finds the type from the code around it.

Slots: every `u32` parameter and local of a typed function, and every guest register at the entry of a Next function
(`R5` of `battle_beastOutTick`). Values flow into a slot: a local from its `x = expr;`, a parameter from the argument
of each call (`f(a, b)`, a `call_W(...)` wrapper, whose `u32 r5` parameters are the registers of the function it
GUEST_CALLs), a register from the `R5 = expr;` before a GUEST_CALL and from the wrapper's arguments. The Next adapter
that passes `R5` to its typed function hands on the entry register. Nothing assumes what r5 is: it has a type only
when a caller passes one.

Direct sources (a slot needs at least one):
  a  caller: a call argument that is a `T *` variable, `G(T, ..)`, the address of a typed global (`A_eName`), or a
     pointer field read (`LD32(x + oS_F)`, `p->F`) whose header comment names the pointee (`/* -> RenderInfo */`)
  b  call result: a callee whose `return` is one T * (a typed pointer variable, G(T, ..), a global address)
  c  load: the slot is assigned `LD32(base + oX_F)` where field F names its pointee; or `G(T, ..)` / a global address
  e  captured calls (2026-12-21): in every captured call of the entry (build-snapshots/NAME) the register holds the
     address of a typed global, and all of them have one struct type (entry_registers()): what r5 is when the game runs
The type travels along the edges (a local assigned from a parameter, a parameter from a caller's slot) until it
reaches the slot. The offsets that the struct pass would name (`p + oX_F`) type a slot too, for the callers that pass it
on, never for the slot alone.
Check (d), never a source: every access on the slot (numeric offset and width, or a named offset) must be one field of
T (tools/struct_pass.py Model.at_offset): one that does not fit rejects the slot. Conflicting sources reject it.

Output: build-claude-convert/_infer/types.json, a list of {function, file, var, kind, type, sources, evidence, fits}.
struct_pass.py reads it (struct_pass.infer_map) and types the base `T *p = G(T, value)` where it has no type of its own.
"""
from __future__ import annotations

import argparse
import bisect
import hashlib
import json
import os
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402
import struct_pass as sp          # noqa: E402

GAME = ROOT / "cport" / "src" / "game"
OUT = ROOT / "build-claude-convert" / "_infer" / "types.json"
REGS = {f"r{i}" for i in range(13)}
POINTER_PARAM = re.compile(r"\s*(?:const\s+)?(\w+)\s*\*\s*(\w+)\s*")
FIELD_LOAD = re.compile(r"LD32\s*\(")
STATEMENT_START = "{};)"


_NEWLINES: dict[str, list[int]] = {}


class Fn:
    def __init__(self, file: str, name: str, kind: str, b: str, text: str, b0: int, b1: int, sig_start: int, exception):
        self.file, self.name, self.kind, self.b, self.text = file, name, kind, b, text
        self.b0, self.b1, self.sig_start, self.exception = b0, b1, sig_start, exception
        self.params: list[tuple[str, str]] = []        # (type text, name)
        self.ret = ""
        self.fixed: dict[str, str] = {}                # declared `T *x`: name -> struct
        self.u32: set[str] = set()                     # u32 parameters and locals

    @property
    def key(self) -> tuple[str, str]:
        return (self.file, self.name)

    def line(self, at: int) -> int:
        nl = _NEWLINES.get(self.file)
        if nl is None:
            nl = _NEWLINES[self.file] = [i for i, ch in enumerate(self.text) if ch == "\n"]
        return bisect.bisect_left(nl, at) + 1


def load(game: Path) -> list[Fn]:
    import lint
    _NEWLINES.clear()
    m = sp.model()
    fns: list[Fn] = []
    for path in sorted(game.rglob("*.c")):
        text = cformat.read(path, keep_lines=True)
        b = sp.blank(text)
        for f in lint.scan_file(cformat.game_name(path), text):
            if f.kind not in ("typed", "next"):
                continue
            b0, b1 = f.body[0], f.body[1]
            sig_start = max(b.rfind(";", 0, b0), b.rfind("}", 0, b0), b.rfind("\n#", 0, b0), -1) + 1
            fn = Fn(cformat.game_name(path), f.name, f.kind, b, text, b0, b1, sig_start, f.exception)
            sig = b[sig_start:b0]
            pm = re.search(r"\(([^()]*)\)\s*$", sig)
            if not pm:
                continue
            fn.ret = re.sub(r"\w+\s*$", "", sig[:pm.start()]).strip()
            for x in re.finditer(r"[^,]+", pm[1]):
                t = x[0].strip()
                if t in ("", "void"):
                    continue
                mm = re.fullmatch(r"(.*?)(\w+)", t, re.S)
                if mm:
                    fn.params.append((mm[1].strip(), mm[2]))
                    if mm[1].strip() == "u32":
                        fn.u32.add(mm[2])
                    p = POINTER_PARAM.fullmatch(t)
                    if p and m.struct(p[1]):
                        fn.fixed[p[2]] = m.canon(p[1])
            body = b[b0:b1]
            for lm in re.finditer(r"(?<![\w.>])([A-Za-z_]\w*)\s*\*\s*(\w+)\s*(?==|;)", body):
                if m.struct(lm[1]):
                    fn.fixed[lm[2]] = m.canon(lm[1])
            for dm in re.finditer(r"(?<![\w.>])u32\s+(\w+)\s*(?==(?!=)|;)", body):
                k = b0 + dm.start() - 1
                while k >= 0 and b[k].isspace():
                    k -= 1
                if b[k] in STATEMENT_START:
                    fn.u32.add(dm[1])
            fns.append(fn)
    return fns


def global_addresses() -> dict[str, int]:
    """Typed RAM global -> its GBA address (cport/bn6f_globals.ld)."""
    return {n: int(a, 16) for n, a in re.findall(r"^(\w+) = (0x[0-9A-Fa-f]+);", (ROOT / "cport" / "bn6f_globals.ld").read_text(), re.M)}


def asm_tables() -> dict[str, list[str]]:
    """Label -> the names its run of `.word X` lines holds (function pointers drop the +1), in bn6f/asm and bn6f/data."""
    out: dict[str, list[str]] = {}
    for path in sorted((ROOT / "bn6f").glob("asm/*.s")) + sorted((ROOT / "bn6f").glob("data/*.s")):
        label, words = None, []
        for line in path.read_text(errors="replace").splitlines():
            line = line.split("//")[0].strip()
            m = re.fullmatch(r"(\w+):", line)
            if m:
                if label and words:
                    out[label] = words
                label, words = m[1], []
                continue
            w = re.fullmatch(r"\.word\s+(\w+)(?:\+1)?", line)
            if w and label:
                words.append(w[1])
            elif line and not line.startswith((".", "@")) and label:
                if words:
                    out[label] = words
                label, words = None, []
        if label and words:
            out[label] = words
    return out


# structs that lie inside another one (bn6f/include/structs/AIData.inc: r6 and r7 of the AI code point at them)
NESTED = {"AIData": (("AIState", 0x80, "AIState"), ("AttackVars", 0xA0, "AIAttackVars"))}
SNAPSHOTS = ROOT / "build-snapshots"
ENTRY_CACHE = ROOT / "build-claude-convert" / "_infer" / "entry_regs.json"


def entry_registers(names: list[str], snapshots: Path = SNAPSHOTS, cache: Path = ENTRY_CACHE) -> dict[str, dict]:
    """Entry -> {"calls": n, "values": [the distinct values of r0..r12 over its captured calls, None past 64]}. The header
    of a capture is 19 words: magic, version, r0..r14, pc, cpsr (tools/verify/oracle.py). Cached per directory."""
    try:
        old = json.loads(cache.read_text())
    except (OSError, ValueError):
        old = {}
    out, fresh = {}, False
    for n in names:
        d = snapshots / n
        try:
            stamp = os.stat(d).st_mtime_ns
        except OSError:
            continue
        rec = old.get(n)
        if not rec or rec["stamp"] != stamp:
            seen: list[set[int] | None] = [set() for _ in range(13)]
            calls = 0
            for f in os.listdir(d):
                if not f.endswith(".bin") or f.endswith(".exit.bin"):
                    continue
                with open(d / f, "rb") as h:
                    head = h.read(76)
                if len(head) < 76:
                    continue
                calls += 1
                for i, v in enumerate(struct.unpack("<13I", head[8:60])):
                    if seen[i] is not None:
                        seen[i].add(v)
                        if len(seen[i]) > 64:
                            seen[i] = None
            rec = {"stamp": stamp, "calls": calls, "values": [sorted(v) if v is not None else None for v in seen]}
            fresh = True
        out[n] = rec
    if fresh:
        cache.parent.mkdir(parents=True, exist_ok=True)
        tmp = cache.with_suffix(f".{os.getpid()}.tmp")
        tmp.write_text(json.dumps(old | out))
        tmp.replace(cache)
    return out


class Inference:
    def __init__(self, fns: list[Fn]):
        self.m = sp.model()
        self.fns = fns
        self.by_name: dict[str, list[Fn]] = defaultdict(list)
        for f in fns:
            self.by_name[f.name].append(f)
        # slot -> {struct: [(label, why)]}; slot -> [(src slot, label, why)]
        self.direct: dict[tuple, dict[str, list[tuple[str, str]]]] = defaultdict(lambda: defaultdict(list))
        self.feeds: dict[tuple, list[tuple[tuple, str, str]]] = defaultdict(list)
        self.uses: dict[tuple, list[tuple[int, int, str | None, str, int]]] = defaultdict(list)   # (offset, width, named struct, file, line)
        self.unknown: Counter = Counter()
        self.ret: dict[tuple[str, str], tuple[str, str]] = {}
        self.slots: set[tuple] = set()
        self.tables = asm_tables()
        syms = sp.SYMS.read_text()
        addr = {n: int(v, 16) for n, v in re.findall(r"^#define A_(\w+) (0[xX][0-9A-Fa-f]+)u?\b", syms, re.M)}
        header = sp.HEADER.read_text()
        gaddr = {int(a, 16): n for n, a in re.findall(r"^extern \w+ (\w+);\s*/\* 0x([0-9A-Fa-f]+) \*/", header[header.index("#ifdef TARGET_GBA"):], re.M)}
        self.global_at = {n: gaddr[a] for n, a in addr.items() if a in gaddr and gaddr[a] in self.m.globals}   # A_name -> eName at that address

    def captured(self, snapshots: Path = SNAPSHOTS) -> None:
        """Source e: the entry registers whose captured values are all addresses of typed globals of one struct."""
        m = self.m
        nexts = {f.name: f for f in self.fns if f.kind == "next" and len(self.by_name[f.name]) == 1}
        at: dict[int, tuple[str, str]] = {}                 # address -> (its name, struct)
        for n, a in global_addresses().items():
            if n in m.globals:
                t = m.globals[n]
                # an object's register points to objects of any type: the common BattleObject, not one of its subtypes
                at[a] = (n, "BattleObject" if m.compatible("BattleObject", t) and m.struct(t).name.endswith("BattleObject") else t)
        for n, a in global_addresses().items():             # a struct inside a global that the header has as bytes
            for member, off, t in NESTED.get(m.globals.get(n, ""), ()):
                at.setdefault(a + off, (f"{n}.{member}", t))
        for name, rec in entry_registers(sorted(nexts), snapshots).items():
            for r, values in enumerate(rec["values"]):
                if not values or any(v not in at for v in values):
                    continue
                t = sp.pick_type(m, {at[v][1] for v in values})
                if t:
                    self.direct[self.reg_slot(nexts[name], f"r{r}")][t].append(
                        ("e", f"r{r} of {name} is {', '.join(at[v][0] for v in values[:3])} in all {rec['calls']} captured calls"))

    # -- name resolution -------------------------------------------------------------------------------

    def resolve(self, name: str, near: Fn) -> Fn | None:
        c = self.by_name.get(name)
        if not c:
            return None
        same = [f for f in c if f.file == near.file]
        if len(same) == 1:
            return same[0]
        return c[0] if len(c) == 1 else None

    def slot(self, f: Fn, var: str) -> tuple:
        return ("var", f.file, f.name, var)

    def reg_slot(self, target: Fn, reg: str) -> tuple:
        return ("reg", target.file, target.name, reg)

    def is_wrapper(self, f: Fn) -> bool:
        return f.name.startswith("call_")

    # -- expressions -----------------------------------------------------------------------------------

    def classify(self, f: Fn, lo: int, hi: int, at_call: int) -> tuple[str, object]:
        """What the value B[lo:hi] of function F is: ('type', T, label, why), ('slot', slot), ('call', callee), ('unknown',)."""
        b, m = f.b, self.m
        lo, hi = sp.strip_range(b, lo, hi)
        t = b[lo:hi].strip()
        while True:
            mm = sp.CAST.match(t)
            if mm and mm.end() < len(t):
                t = t[mm.end():].strip()
            elif t.startswith("(") and sp.match_paren(t, 0) == len(t) - 1:
                t = t[1:-1].strip()
            else:
                break
        where = f"{f.file}:{f.line(lo)}"
        g = re.fullmatch(r"G\(\s*(\w+)\s*,.*\)", t, re.S)
        if g and m.struct(g[1]):
            return ("type", m.canon(g[1]), "c", f"{where} G({g[1]}, ..)")
        if re.fullmatch(r"&?\s*A_\w+|&\s*e\w+", t):
            name = re.sub(r"^[&\s]*(A_)?", "", t)
            name = self.global_at.get(name, name)
            if name in m.globals:
                return ("type", m.globals[name], "c", f"{where} address of {name}")
        if sp.IDENT.fullmatch(t):
            if t in f.fixed:
                return ("type", f.fixed[t], "a", f"{where} `{t}` is {f.fixed[t]} *")
            if t in f.u32:
                return ("slot", self.slot(f, t))
            rm = re.fullmatch(r"R(\d+)", t)
            if rm and f.kind == "next" and not re.search(rf"(?<![\w.>])R{rm[1]}\s*(?:=(?!=)|[-+*/&|^]=|<<=|>>=|\+\+|--)", b[f.b0:lo]):
                return ("slot", self.reg_slot(f, t.lower()))     # the entry value: nothing wrote it before
            return ("unknown",)
        fl = re.fullmatch(r"(\w+)\s*(?:->|\.)\s*([\w.]+)", t)
        if fl:                                              # p->F, eName.F: a pointer field
            base = f.fixed.get(fl[1]) or m.globals.get(fl[1])
            st = m.struct(base) if base else None
            lf = next((x for x in st.leaves if x.path == fl[2]), None) if st else None
            if lf and lf.pointee not in (None, "void") and m.struct(lf.pointee):
                return ("type", m.canon(lf.pointee), "c", f"{where} field {base}.{fl[2]} -> {lf.pointee}")
            return ("unknown",)
        ld = re.fullmatch(r"LD32\s*\((.*)\)", t, re.S)
        if ld:
            inner = ld[1]
            terms = sp.sum_terms(inner, 0, len(inner)) if inner else None
            names = [inner[a:z].strip() for a, z in (terms or [])]
            consts = [n for n in names if n in m.offsets]
            lit = sum(sp.number(n) for n in names if sp.NUM.fullmatch(n))
            base = [n for n in names if n not in consts and not sp.NUM.fullmatch(n)]
            st = None
            if consts:
                st = m.offsets[consts[0]][0]
                mem = m.struct(st).members.get(m.offsets[consts[0]][1]) if m.struct(st) else None
                lf = mem if isinstance(mem, sp.Leaf) else None
            elif len(base) == 1 and not consts:
                bt = f.fixed.get(base[0]) or m.globals.get(re.sub(r"^A_", "", base[0]))
                found = m.at_offset(bt, lit, 32) if bt else []
                lf = found[0] if len({x.path for x in found}) == 1 else None
            else:
                lf = None
            if lf and lf.pointee not in (None, "void") and m.struct(lf.pointee):
                return ("type", m.canon(lf.pointee), "c", f"{where} LD32 of a field naming {lf.pointee}")
            return ("unknown",)
        cm = re.fullmatch(r"(\w+)\s*\(", t[:t.find("(") + 1]) if "(" in t and t.endswith(")") else None
        if cm and sp.match_paren(t, t.find("(")) == len(t) - 1:
            callee = self.resolve(cm[1], f)
            if callee is not None:
                return ("call", callee, f"{where} {cm[1]}()")
        return ("unknown",)

    def add_value(self, f: Fn, target: tuple, lo: int, hi: int, label_for_edge: str, why_at: str) -> None:
        """A value flows into TARGET."""
        r = self.classify(f, lo, hi, lo)
        if r[0] == "type":
            self.direct[target][r[1]].append((label_for_edge or r[2], r[3]))
        elif r[0] == "slot":
            self.feeds[target].append((r[1], label_for_edge or "c", why_at))
        elif r[0] == "call":
            ret = self.ret.get(r[1].key)
            if ret:
                self.direct[target][ret[0]].append(("b", f"{r[2]} returns {ret[0]} ({ret[1]})"))
            else:
                self.unknown[target] += 1
        else:
            self.unknown[target] += 1

    # -- returns ---------------------------------------------------------------------------------------

    def returns(self) -> None:
        m = self.m
        for f in self.fns:
            if f.kind != "typed" or self.is_wrapper(f):
                continue
            rm = re.fullmatch(r"[\w\s]*?(\w+)\s*\*", f.ret)
            if rm and m.struct(rm[1]):
                self.ret[f.key] = (m.canon(rm[1]), "declared return type")
                continue
            if not re.search(r"\bu32$", f.ret):
                continue
            found: set[str] = set()
            bad = False
            why = ""
            n = 0
            for r in re.finditer(r"\breturn\b", f.b[f.b0:f.b1]):
                a = f.b0 + r.end()
                z = sp.expr_end(f.b, a, f.b1)
                n += 1
                c = self.classify(f, a, z, a)
                if c[0] == "type":
                    found.add(c[1])
                    why = c[3]
                else:
                    bad = True
            if n and not bad and len(found) == 1:
                self.ret[f.key] = (next(iter(found)), why)

    # -- the graph -------------------------------------------------------------------------------------

    def build(self) -> None:
        self.returns()
        for f in self.fns:
            if f.exception and f.kind == "typed" and not self.is_wrapper(f):
                pass
            self.scan_assignments(f)
            self.scan_calls(f)
            self.scan_uses(f)

    def scan_assignments(self, f: Fn) -> None:
        b = f.b
        for name in f.u32:
            for um in re.finditer(rf"(?<![\w.>]){re.escape(name)}\s*=(?!=)", b[f.b0:f.b1]):
                a = f.b0 + um.end()
                z = sp.expr_end(b, a, f.b1)
                self.add_value(f, self.slot(f, name), a, z, "", f"{f.file}:{f.line(a)} `{name} = ..`")
            self.slots.add(self.slot(f, name))

    def scan_calls(self, f: Fn) -> None:
        b = f.b
        text = b[f.b0:f.b1]
        guest_done: set[str] = set()
        for cm in re.finditer(r"(?<![\w.>])(\w+)\s*\(", text):
            name = cm[1]
            at = f.b0 + cm.start()
            p = f.b0 + cm.end() - 1
            if name == "GUEST_CALL_ADDR":
                self.dispatch(f, at, p)
                continue
            if name == "GUEST_CALL":
                close = sp.match_paren(b, p)
                target = self.resolve(b[p + 1:close].strip(), f)
                if target is not None and target.kind == "next" and not self.is_wrapper(f):
                    self.guest_call(f, target, at)
                elif target is not None and target.kind == "next" and self.is_wrapper(f):
                    for _, pname in f.params:
                        if pname in REGS:
                            self.feeds[self.reg_slot(target, pname)].append((self.slot(f, pname), "a",
                                                                              f"{f.file}:{f.line(at)} wrapper {f.name}({pname})"))
                continue
            callee = self.resolve(name, f)
            if callee is None or callee is f or callee.kind != "typed":
                continue
            close = sp.match_paren(b, p)
            args = sp.split_top(b, p + 1, close)
            if len(args) != len(callee.params) and not (len(args) == 1 and not callee.params):
                continue
            for (lo, hi), (ptype, pname) in zip(args, callee.params):
                if ptype != "u32":
                    continue
                self.add_value(f, self.slot(callee, pname), lo, hi, "a", f"{f.file}:{f.line(lo)} {name}(.., {pname}=..)")
                self.slots.add(self.slot(callee, pname))

    def table_targets(self, f: Fn) -> list[Fn]:
        """The functions in the asm tables that F names (`A_off_8008038`, one level of indirection followed)."""
        out: dict[tuple, Fn] = {}
        for tm in set(re.findall(r"\bA_(\w+)", f.b[f.b0:f.b1])):
            names, seen = [tm], set()
            while names:
                n = names.pop()
                if n in seen:
                    continue
                seen.add(n)
                for w in self.tables.get(n, []):
                    if w in self.tables:
                        names.append(w)
                    else:
                        c = self.by_name.get(w, [])
                        c = [x for x in c if x.kind == "next"]
                        if len(c) == 1:
                            out[c[0].key] = c[0]
        return list(out.values())

    def dispatch(self, f: Fn, at: int, p: int) -> None:
        """GUEST_CALL_ADDR(x): the handlers are the functions of the tables F names; each gets the registers F set before
        the call, or F's own entry registers when it set none (F a Next function)."""
        targets = self.table_targets(f)
        if not targets or len(targets) > 64:
            return
        b = f.b
        seg = b[f.b0:at]
        last: dict[str, tuple[int, int]] = {}
        for rm in re.finditer(r"(?<![\w.>])R(\d+)\s*=(?!=)", seg):
            a = f.b0 + rm.end()
            last["r" + rm[1]] = (a, sp.expr_end(b, a, f.b1))
        for t in targets:
            for reg, (lo, hi) in last.items():
                self.add_value(f, self.reg_slot(t, reg), lo, hi, "a",
                               f"{f.file}:{f.line(lo)} R{reg[1:]} before GUEST_CALL_ADDR in {f.name} (table of {t.name})")
            if f.kind == "next":
                for reg in ("r5", "r6", "r7"):
                    if reg not in last:
                        self.feeds[self.reg_slot(t, reg)].append((self.reg_slot(f, reg), "a", f"{f.name} passes {reg} through to its table"))

    def guest_call(self, f: Fn, target: Fn, at: int) -> None:
        """The last `Rn = expr;` of F before the GUEST_CALL(TARGET) is TARGET's entry register n."""
        b = f.b
        seg = b[f.b0:at]
        last: dict[str, tuple[int, int]] = {}
        for rm in re.finditer(r"(?<![\w.>])R(\d+)\s*=(?!=)", seg):
            a = f.b0 + rm.end()
            last["r" + rm[1]] = (a, sp.expr_end(b, a, f.b1))
        for reg, (lo, hi) in last.items():
            self.add_value(f, self.reg_slot(target, reg), lo, hi, "a", f"{f.file}:{f.line(lo)} R{reg[1:]} before GUEST_CALL({target.name})")

    def scan_uses(self, f: Fn) -> None:
        b, m = f.b, self.m
        defs = sp.local_defines(f.text)
        for ac in sp.ACCESS.finditer(b, f.b0, f.b1):
            p = ac.end() - 1
            width = int(ac[2])
            args = sp.split_top(b, p + 1, sp.match_paren(b, p))
            terms = sp.sum_terms(b, *args[0])
            if not terms:
                continue
            lit, named, bases = 0, None, []
            for a, z in terms:
                t = b[a:z].strip()
                if sp.NUM.fullmatch(t):
                    lit += sp.number(t)
                elif t in m.offsets:
                    named = named or m.offsets[t][0]
                    lit += m.offsets[t][2]
                elif t in defs or t in m.defines:
                    lit += defs.get(t, m.defines.get(t, 0))
                else:
                    bases.append(sp.unwrap_casts(t))
            if len(bases) == 1 and bases[0] in f.u32 and f.fixed.get(bases[0]) is None:
                self.uses[self.slot(f, bases[0])].append((lit, width, named, f.file, f.line(ac.start())))
            elif bases:
                for x in bases:                      # indexed or two-term address: the slot is not a plain struct base
                    if x in f.u32:
                        self.uses[self.slot(f, x)].append((-1, width, None, f.file, f.line(ac.start())))


def named_types(inf: Inference) -> None:
    """Slots the struct pass types from the named offsets used on them: a typed variable for the callers that pass it on."""
    m = inf.m
    for slot, uses in inf.uses.items():
        names = {u[2] for u in uses if u[2]}
        t = sp.pick_type(m, names) if names else None
        if t:
            inf.direct[slot][t].append(("d", f"named offsets of {t} in {uses[0][3]}:{uses[0][4]}"))


def solve(inf: Inference) -> dict[tuple, dict[str, list[tuple[str, str]]]]:
    """slot -> {struct: [(label, why)]}: the direct facts plus everything that flows in along the edges."""
    types: dict[tuple, dict[str, list[tuple[str, str]]]] = defaultdict(lambda: defaultdict(list))
    for s, d in inf.direct.items():
        for t, ev in d.items():
            types[s][t] += ev
    changed = True
    rounds = 0
    while changed and rounds < 40:
        changed = False
        rounds += 1
        for s, fs in inf.feeds.items():
            for src, label, why in fs:
                for t, ev in list(types.get(src, {}).items()):
                    if t not in types[s]:
                        lab, w = ev[0]
                        types[s][t].append((label if label != "c" and lab != "e" else lab, f"{why} <- {w}"))
                        changed = True
    return types


def fits(inf: Inference, slot: tuple, t: str) -> tuple[bool, int, str]:
    m = inf.m
    uses = inf.uses.get(slot, [])
    for off, width, named, file, line in uses:
        if named and not m.compatible(named, t):
            return False, len(uses), f"{file}:{line} offsets of {named}, not {t}"
        found = m.at_offset(t, off, width)
        if not found:
            return False, len(uses), f"{file}:{line} {t} has no {width}-bit field at {off:#x}"
        if len({lf.path for lf in found if not lf.alias} or {lf.path for lf in found}) > 1:
            return False, len(uses), f"{file}:{line} {t} has several {width}-bit fields at {off:#x}"
    return True, len(uses), ""


def infer(game: Path = GAME) -> tuple[list[dict], Counter]:
    fns = load(game)
    inf = Inference(fns)
    inf.build()
    if game == GAME:
        inf.captured()
    # a register that the function writes before the typed call is not its entry value: drop those edges
    named_types(inf)
    types = solve(inf)
    out: list[dict] = []
    rejects: Counter = Counter()
    fn_of = {f.key: f for f in fns}
    for slot in sorted(inf.uses):
        if slot[0] != "var":
            continue
        f = fn_of.get((slot[1], slot[2]))
        if f is None or f.kind != "typed" or inf.is_wrapper(f):
            continue
        uses = inf.uses[slot]
        got = types.get(slot)
        if not got:
            rejects["no source"] += 1
            continue
        t = sp.pick_type(inf.m, set(got))
        if not t:
            rejects["sources disagree: " + "/".join(sorted(got))] += 1
            continue
        own = [e for e in got[t] if e[0] != "d"] or []
        if not own:
            rejects["no direct source (only offsets)"] += 1
            continue
        if any(u[0] < 0 for u in uses):
            rejects["used as an index or in a two-term address"] += 1
            continue
        ok, n, why = fits(inf, slot, t)
        if not ok:
            rejects["offsets do not fit"] += 1
            continue
        named = {u[2] for u in uses if u[2]}
        if named and sp.pick_type(inf.m, named) is not None:
            continue                         # the struct pass names it itself
        var = slot[3]
        kind = "param" if any(p == var for _, p in f.params) else "local"
        labels = sorted({e[0] for e in own})
        out.append({"function": f.name, "file": f.file, "var": var, "kind": kind, "type": t, "sources": labels,
                    "evidence": [e[1] for e in own[:3]], "fits": n})
    count = Counter((e["function"], e["var"]) for e in out)
    dup = {k for k, n in count.items() if n > 1}          # a name two files define: the pass finds it by name
    rejects["same function name in two files"] += len(dup)
    return [e for e in out if (e["function"], e["var"]) not in dup], rejects


def write(game: Path = GAME, path: Path = OUT) -> list[dict]:
    entries, rejects = infer(game)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps({"rejects": dict(rejects), "types": entries}, indent=1) + "\n")
    return entries


def fingerprint(game: Path) -> str:
    h = hashlib.sha1()
    for p in sorted(game.rglob("*.c")):
        s = p.stat()
        h.update(f"{p.name}{s.st_size}{s.st_mtime_ns}".encode())
    return h.hexdigest()


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    for n in ("run", "show", "stats"):
        p = sub.add_parser(n)
        p.add_argument("--game", default=str(GAME))
        if n == "run":
            p.add_argument("--out", default=str(OUT))
        if n == "show":
            p.add_argument("names", nargs="+")
    a = ap.parse_args()
    entries, rejects = infer(Path(a.game))
    if a.cmd == "run":
        Path(a.out).parent.mkdir(parents=True, exist_ok=True)
        Path(a.out).write_text(json.dumps({"rejects": dict(rejects), "types": entries}, indent=1) + "\n")
    if a.cmd == "show":
        for e in entries:
            if e["function"] in a.names:
                print(json.dumps(e, indent=1))
        return
    by_src = Counter("+".join(e["sources"]) for e in entries)
    each = Counter(s for e in entries for s in e["sources"])
    print(f"{len(entries)} bases typed in {len({(e['file'], e['function']) for e in entries})} functions "
          f"({sum(1 for e in entries if e['kind'] == 'param')} parameters, {sum(1 for e in entries if e['kind'] == 'local')} locals)")
    print("by source (a caller, b call result, c load/cast, e captured calls, d offsets only never alone): " + ", ".join(f"{k} {v}" for k, v in sorted(each.items())))
    print("by combination: " + ", ".join(f"{k} {v}" for k, v in by_src.most_common()))
    print("rejected: " + ", ".join(f"{k} {v}" for k, v in rejects.most_common(8)))


if __name__ == "__main__":
    main()
