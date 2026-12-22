#!/usr/bin/env python3
"""Real outputs of a function: the registers and flags some caller reads after it returns (ROADMAP stage 4).

  tools/contract_outputs.py stats            how many functions have a known caller set, and how much narrower
                                             it is than the lifted contracts' outputs
  tools/contract_outputs.py pairs            leave what no caller reads out of cport/include/difftest_pairs.h (after a lift,
                                             before running the difftest on the built functions)
  tools/contract_outputs.py show NAME...     a function's callers' reads, its real outputs, and the evidence:
                                             every call site and what the caller does next with each register

The lifted header of a function (cport/src/lifted, tools/lifter/lift.py) lists its outputs: the registers it may
change that the lifter thinks a caller reads. This tool works the caller side out again from bn6f's assembly
alone, so tools/unwrap.py can drop a register write that nobody reads.

How (standard library only, the asm as tools/asmparse.py reads it):
  - every `bl F` is a call site, and every `b F` / `bCC F` to another function is a tail call that hands F the
    caller's own return. After a call site, a register is live when some path reads it before writing it:
    an instruction's reads, a callee's inputs (read before written, transitively), and at the caller's own
    return the caller's own caller-read set (a fixpoint over the call graph). A callee kills only what it
    writes on every path and never restores (pop, sp-relative load and hi-register saves are not kills).
  - push is not a read when it is the prologue save of a function whose pops are all in its epilogues and
    that never loads from its own stack frame; any other push is a read (its value can come back elsewhere).
  - caller_live(F) = what is live after each call site of F, plus caller_live(C) for every tail call from C.
Everything the analysis cannot follow keeps every register and flag (ALL, the conservative answer):
  - F's address is used anywhere but in a direct branch of an analysed function: `ldr rN, =F`, a script macro, a
    macro body in an .inc file, the linker script. A jump table is followed since 2026-12-22 (_tables()): when F's
    address is only in tables that only functions with an indirect call load, those calls are its call sites, and
    a call whose register comes straight out of one table (_table_of()) reads what that table's functions read;
  - F has no call site at all, has an entry in
    the middle that another function calls, is ARM code, or may return somewhere other than to its caller
    (a symbolic stack walk: the popped pc must be the saved lr and the frame balanced; a call to a function
    that may do this counts too);
  - after a site, a path reaches an indirect call or jump (`mov lr, pc; bx rN`, `bx rN`, `mov pc, rN`) through no
    such table, an unknown instruction (data, macros) or the end of the function: everything is live there.
Falling off the end into the next function is a tail call of it, and a branch into another function with a frame
pushed is walked together with that function's code (a shared tail). Indirect calls are assumed to return to their caller (the lifter assumes the same: none unwinds on the routes).

real_outputs(F) is the lifted contract's outputs that F may change (outputs minus preserved) intersected with
caller_live(F); None when the analysis has no answer. Repro: python3 tools/contract_outputs.py show PlayMusic
"""
from __future__ import annotations

import argparse
import glob
import os
import re
import sys
import threading
from dataclasses import dataclass, field

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import asmparse  # noqa: E402

REGS = [f"r{i}" for i in range(13)]
FLAGS = ["nz", "c", "v"]
NAMES = REGS + FLAGS
BIT = {n: 1 << i for i, n in enumerate(NAMES)}
ALL = (1 << len(NAMES)) - 1
NZ, C, V = BIT["nz"], BIT["c"], BIT["v"]
NZCV = NZ | C | V
HI = sum(BIT[f"r{i}"] for i in range(8, 13))
LOW_REGS = {f"r{i}" for i in range(8)}
FLAG_READS = {"beq": NZ, "bne": NZ, "bmi": NZ, "bpl": NZ, "bcs": C, "bcc": C, "bhs": C, "blo": C, "bvs": V,
              "bvc": V, "bhi": C | NZ, "bls": C | NZ, "bge": NZ | V, "blt": NZ | V, "bgt": NZ | V, "ble": NZ | V}
ALIAS = {"adds": "add", "subs": "sub", "movs": "mov", "ands": "and"}
KNOWN = {"mov", "mvn", "neg", "ldr", "ldrb", "ldrh", "ldrsb", "ldrsh", "adr", "add", "sub", "lsl", "lsr", "asr",
         "ror", "orr", "and", "bic", "eor", "mul", "adc", "sbc", "cmp", "cmn", "tst", "str", "strb", "strh",
         "stmia", "ldmia", "push", "pop", "nop", "movflag"}
SKIP_DIRS = ("toolchain", "tools", "docs", "build")


def mask(names) -> int:
    m = 0
    for n in names:
        m |= BIT.get(n, 0)
    return m


def names_of(m: int) -> list[str]:
    return [n for n in NAMES if m & BIT[n]]


def fmt(m: int | None) -> str:
    if m is None:
        return "unknown"
    return " ".join(names_of(m)) or "-"


# ── one instruction ──────────────────────────────────────────────────────────────────────────────────────────

def operands(args: str) -> list[str]:
    return [x.strip() for x in re.sub(r"\{[^}]*\}|\[[^\]]*\]", lambda m: m[0].replace(",", ";"), args).split(",")]


def is_hi(x: str) -> bool:
    return x in ("r8", "r9", "r10", "r11", "r12", "sp", "lr", "pc")


def full_reglist(text: str) -> list[str]:
    """The registers of `{r4-r7, lr}` in ascending order, lr and pc included."""
    m = re.search(r"\{([^}]*)\}", text)
    out: list[str] = []
    for part in (m[1].split(",") if m else []):
        part = part.strip()
        mm = re.fullmatch(r"r(\d+)\s*-\s*r(\d+)", part)
        if mm:
            out += [f"r{i}" for i in range(int(mm[1]), int(mm[2]) + 1)]
        elif part:
            out.append(part)
    order = {n: i for i, n in enumerate(REGS + ["sp", "lr", "pc"])}
    return sorted(out, key=lambda r: order.get(r, 99))


def flag_effect(op: str, args: str) -> tuple[int, int]:
    """(flags read, flags written on every execution) of a Thumb instruction (not a branch)."""
    ops = operands(args)
    if op in ("cmp", "cmn"):
        return 0, NZCV
    if op == "tst":
        return 0, NZ
    if op in ("adc", "sbc"):
        return C, NZCV
    if op == "neg":
        return 0, NZCV
    if op in ("add", "sub"):
        if any(is_hi(x) for x in ops[:3]) or any("sp" in x or "pc" in x for x in ops):
            return 0, 0                                       # hi-register and sp/pc forms leave the flags
        if len(ops) == 2 and not ops[1].startswith("#"):
            return 0, 0                                       # `add rd, rm`: not counted (either encoding)
        return 0, NZCV
    if op == "mov":
        if any(is_hi(x) for x in ops[:2]):
            return 0, 0
        return 0, NZ                                          # movs; C and V as `adds #0` would set them: not counted
    if op in ("lsl", "lsr", "asr", "ror", "orr", "and", "bic", "eor", "mvn", "mul", "movflag"):
        return 0, NZ
    return 0, 0


def reg_effect(ins) -> tuple[int, int]:
    """(registers read, registers written) of a non-branch Thumb instruction."""
    op = ALIAS.get(ins.op, ins.op)
    if op == "movflag":
        return 0, mask(["r0", "r1"])
    probe = asmparse.Ins(op, ins.args, ins.line, ins.file)
    r, w = asmparse.effects(probe)
    return mask(r), mask(w)


# ── a function's shape ───────────────────────────────────────────────────────────────────────────────────────

@dataclass
class Step:
    kind: str                 # op, call, icall, jmp, cjmp, tail, ctail, ret, opaque
    reads: int = 0
    writes: int = 0           # every register or flag the instruction writes (liveness kills)
    kills: int = 0            # writes that count for the function's must-kill summary
    target: tuple[str, int] | None = None   # call/tail: (function, entry index); None when unknown
    local: int | None = None  # jmp/cjmp: instruction index
    popped: int = 0           # ret: registers the return's pop writes


@dataclass
class Func:
    fn: object
    arm: bool = False
    steps: list[Step] = field(default_factory=list)
    unknown: list[str] = field(default_factory=list)    # why its callers' reads cannot be known
    falls_off: bool = False


class Program:
    def __init__(self, asm_dirs: list[str] | None = None, scan_root: str | None = None,
                 texts: dict[str, str] | None = None) -> None:
        """Parse the functions of ASM_DIRS (default bn6f/asm and bn6f/data). TEXTS (file name -> text) replaces
        the files on disk, for tests; SCAN_ROOT is where address uses are looked for (default bn6f)."""
        self.fns: dict[str, object] = {}
        self._equates: dict[str, set[int]] | None = None
        self.arm: set[str] = set()
        self.texts = texts
        if texts is not None:
            self._parse_texts(texts)
        else:
            dirs = asm_dirs or [os.path.join(ROOT, "bn6f", "asm"), os.path.join(ROOT, "bn6f", "data")]
            for d in dirs:
                self.fns.update(asmparse.parse_asm(d))
                for path in sorted(glob.glob(os.path.join(d, "*.s"))):
                    self._arm_names(open(path, encoding="utf-8", errors="replace").read())
        self.scan_root = scan_root or os.path.join(ROOT, "bn6f")
        self.owner: dict[str, str | None] = {}           # label -> its function (None: more than one)
        for name, fn in self.fns.items():
            for lab in fn.labels:
                self.owner[lab] = name if self.owner.get(lab, name) == name else None
        self.funcs: dict[str, Func] = {}
        self.sites: dict[str, list[tuple[str, int, str]]] = {}   # callee -> (caller, index, "call"|"tail")
        self.analysed_lines: set[tuple[str, int]] = set()
        self._build()

    def _parse_texts(self, texts: dict[str, str]) -> None:
        import tempfile
        with tempfile.TemporaryDirectory() as d:
            for name, text in texts.items():
                with open(os.path.join(d, name), "w") as fh:
                    fh.write(text)
                self._arm_names(text)
            self.fns.update(asmparse.parse_asm(d))

    def equate(self, name: str) -> str:
        """The number a `.equiv NAME, n` of bn6f gives (a stack slot's name), or NAME when there is not one value."""
        if self._equates is None:
            self._equates = {}
            texts = list(self.texts.values()) if self.texts is not None else [
                open(f, encoding="utf-8", errors="replace").read()
                for f in glob.glob(os.path.join(self.scan_root, "**", "*"), recursive=True) if f.endswith((".s", ".inc")) and os.path.isfile(f)]
            for t in texts:
                for m in re.finditer(r"^\s*\.(?:equiv|equ|set)\s+(\w+)\s*,\s*(0x[0-9a-fA-F]+|\d+)\b", t, re.M):
                    self._equates.setdefault(m[1], set()).add(int(m[2], 0))
        v = self._equates.get(name, set())
        return str(next(iter(v))) if len(v) == 1 else name

    def _arm_names(self, text: str) -> None:
        pending = False
        for line in text.splitlines():
            if re.match(r"^\s*arm_(?:func|local)_start\b", line):
                pending = True
                continue
            if re.match(r"^\s*thumb_(?:func|local)_start\b", line):
                pending = False
                continue
            m = re.match(r"^(\w+):", line)
            if pending and m:
                self.arm.add(m[1])
                pending = False

    def resolve(self, label: str) -> tuple[str, int] | None:
        if label in self.fns:
            return label, 0
        owner = self.owner.get(label)
        if owner:
            return owner, self.fns[owner].labels[label]
        return None

    def _build(self) -> None:
        for name, fn in self.fns.items():
            f = Func(fn, arm=name in self.arm)
            self.funcs[name] = f
            if f.arm:
                f.unknown.append("ARM code")
                f.steps = [Step("opaque") for _ in fn.ins]
                continue
            saves = prologue_saves(fn)
            ins = fn.ins
            for i, x in enumerate(ins):
                f.steps.append(self._step(name, fn, i, x, saves))
            f.falls_off = bool(ins) and falls_through(f.steps[-1])
        order = sorted(self.fns.values(), key=lambda fn: (fn.file, fn.line))
        for a, b in zip(order, order[1:]):
            if a.file == b.file and self.funcs[a.name].falls_off:       # as a tail call of the next function
                if self.funcs[a.name].arm or self.funcs[b.name].arm:
                    self.funcs[b.name].unknown.append(f"entered by falling off the end of {a.name}")
                else:
                    self.funcs[a.name].steps.append(Step("tail", target=(b.name, 0)))
        for name, f in self.funcs.items():
            for i, s in enumerate(f.steps):
                if s.kind in ("call", "tail", "ctail") and s.target is not None:
                    callee, idx = s.target
                    self.sites.setdefault(callee, []).append((name, i, "call" if s.kind == "call" else "tail"))
                    if idx != 0 and callee != name:
                        self.funcs[callee].unknown.append(f"entered in the middle by {name}")
                    if callee == name and idx != 0 and s.kind == "call":
                        f.unknown.append("calls a label of its own")

    def _step(self, name: str, fn, i: int, x, saves: set[int]) -> Step:
        op = x.op
        first = x.args.split()[0] if x.args else ""
        if op in ("b",) or op in asmparse.COND:
            fr = FLAG_READS.get(op, 0)
            if first in fn.labels:
                self.analysed_lines.add((x.file, x.line))
                return Step("jmp" if op == "b" else "cjmp", reads=fr, local=fn.labels[first])
            t = self.resolve(first)
            if t is not None:
                self.analysed_lines.add((x.file, x.line))
            return Step("tail" if op == "b" else "ctail", reads=fr, target=t)
        if op == "bl":
            if first in fn.labels and first != name:
                self.analysed_lines.add((x.file, x.line))
                return Step("call", target=(name, fn.labels[first]))
            t = self.resolve(first)
            if t is not None:
                self.analysed_lines.add((x.file, x.line))
            return Step("call", target=t)
        if op == "blx":
            return Step("icall")
        if op == "bx":
            reg = first
            if reg == "lr":
                return Step("ret")
            prev = fn.ins[i - 1] if i else None
            if prev is not None and prev.op == "mov" and prev.args.replace(" ", "") == "lr,pc":
                return Step("icall")
            if prev is not None and prev.op == "pop" and reg in full_reglist(prev.args):
                return Step("ret")        # pop {rN}; bx rN: the popped return address
            return Step("opaque")
        if op == "pop" and "pc" in x.args:
            return Step("ret", popped=mask(full_reglist(x.args)))
        if op == "mov" and x.args.replace(" ", "") == "pc,lr":
            return Step("ret")
        if op == "mov" and operands(x.args)[0] == "pc" or (op == "add" and operands(x.args)[0] == "pc"):
            return Step("opaque")
        if op in ("svc", "swi"):
            return Step("op", reads=mask(["r0", "r1", "r2", "r3"]))
        norm = ALIAS.get(op, op)
        if norm not in KNOWN:
            return Step("opaque")
        r, w = reg_effect(x)
        fr, fw = flag_effect(norm, x.args)
        if op == "push":
            r = 0 if i in saves else mask(full_reglist(x.args))
        kills = w | fw
        ops = operands(x.args)
        if op == "pop" or (op.startswith("ld") and "[sp" in x.args.replace(" ", "")) or \
                (norm == "mov" and len(ops) > 1 and is_hi(ops[1])) or (norm == "mov" and len(ops) > 1 and ops[0] == ops[1]) or \
                re.fullmatch(r"(r\d+),\s*\1,\s*#0(x0+)?", x.args.strip()) or \
                (norm in ("add", "sub") and re.fullmatch(r"r\d+,\s*#0(x0+)?", x.args.strip())):
            kills = fw                                  # a restore or a value-preserving write: not a kill
        return Step("op", reads=r | fr, writes=w | fw, kills=kills & ~HI)


def falls_through(s: Step) -> bool:
    return s.kind in ("op", "call", "icall", "cjmp", "ctail")


def prologue_saves(fn) -> set[int]:
    """Indexes of the pushes that only save registers for the epilogue: the leading pushes (with hi-register moves
    and stack allocation between them) of a function whose pops all belong to an epilogue (a straight run of pops,
    hi-register moves and stack frees that ends in a return) and that never reads its own stack frame."""
    ins = fn.ins
    for x in ins:
        a = x.args.replace(" ", "")
        if (x.op.startswith("ld") and "[sp" in a) or (x.op in ("add", "mov") and re.search(r",sp(?:,|$)", a)):
            return set()
    for i, x in enumerate(ins):
        if x.op != "pop" or "pc" in x.args:
            continue
        popped: set[str] = set()
        j = i
        while j < len(ins):
            y = ins[j]
            ops = operands(y.args)
            if y.op == "pop" and "pc" not in y.args:
                popped |= set(full_reglist(y.args))
            elif not ((y.op == "mov" and is_hi(ops[0])) or (y.op in ("add", "sub") and ops[0] == "sp")):
                break
            j += 1
        end = ins[j] if j < len(ins) else None
        if end is None or not ((end.op == "pop" and "pc" in end.args) or
                               (end.op == "bx" and end.args.split()[0] in popped)):
            return set()
    out = set()
    for i, x in enumerate(ins):
        ops = operands(x.args)
        if x.op == "push":
            out.add(i)
        elif (x.op == "mov" and len(ops) > 1 and is_hi(ops[1])) or (x.op in ("add", "sub") and ops[0] == "sp"):
            continue
        else:
            break
    return out


DATA = re.compile(r"^\s*\.(?:word|4byte|int|long|byte|hword|2byte|short|ascii|asciz|string|incbin|space|fill|zero|skip)\b")
ALIGN = re.compile(r"^\s*\.(?:align|balign|p2align)\b")


def data_labels(files) -> set[str]:
    """Labels whose next statement is data (.word, .byte, ...): literal pools and tables, not code."""
    out: set[str] = set()
    for _path, text in files:
        pending: list[str] = []
        in_comment = False
        for raw in text.splitlines():
            if in_comment or "/*" in raw:
                raw, in_comment = asmparse.strip_block_comments(raw, in_comment)
            line = raw.split("//")[0].split("@")[0].strip()
            if not line:
                continue
            m = re.match(r"^(\.?\w+):\s*(.*)$", line) or re.match(r"^(\.\w+)()$", line)
            if m:
                pending.append(m[1])
                line = m[2].strip()
                if not line:
                    continue
            if ALIGN.match(line):
                continue
            if pending:
                if DATA.match(line):
                    out.update(pending)
                pending = []
    return out


# ── the analysis ─────────────────────────────────────────────────────────────────────────────────────────────

class Analysis:
    def __init__(self, prog: Program) -> None:
        self.p = prog
        self.kill: dict[str, int] = {}
        self.unwind: dict[str, str] = {}          # function -> why it may not return to its caller
        self.live0: dict[str, list[int]] = {}     # live-in per instruction with nothing read at the return
        self.pass_: dict[str, list[int]] = {}     # bits of the return's live set that reach each instruction
        self.cl: dict[str, int] = {}              # caller_live
        self.why: dict[str, list[str]] = {}
        self.itargets: dict[tuple[str, int], tuple[str, ...]] = {}   # an indirect call or jump -> what it may reach
        self.isites: dict[str, list[tuple[str, int]]] = {}           # a table function -> the calls that reach it
        self._address_taken()
        self._rom_pointers()
        if prog.texts is not None:
            self._inputs()              # _tables() asks what a callee reads; the lifted headers say it for the game
        self._tables()
        self._must_kill()
        self._unwinding()
        self._inputs()
        self._passes()
        self._callers()

    # functions whose address is used other than by a direct branch
    def _address_taken(self) -> None:
        p = self.p
        self.taken: dict[str, str] = {}
        if p.texts is not None:
            files = list(p.texts.items())
        else:
            files = []
            for path in glob.glob(os.path.join(p.scan_root, "**", "*"), recursive=True):
                rel = os.path.relpath(path, p.scan_root)
                if rel.split(os.sep)[0] in SKIP_DIRS or not path.endswith((".s", ".inc", ".ld")) or not os.path.isfile(path):
                    continue
                files.append((path, open(path, encoding="utf-8", errors="replace").read()))
        data = self.data = data_labels(files)
        label_def = re.compile(r"^\s*(\.?\w+):")
        directive = re.compile(r"^\s*(?:thumb|arm)_(?:func|local)_(?:start|end)\b|^\s*\.(?:global|globl|thumb_func|func|endfunc|size|type)\b")
        token = re.compile(r"(?<![\w.$\\])[A-Za-z_.][\w.$]*")
        for path, text in files:
            base = os.path.basename(path)
            in_comment = False
            for n, raw in enumerate(text.splitlines(), 1):
                if in_comment or "/*" in raw:
                    raw, in_comment = asmparse.strip_block_comments(raw, in_comment)
                line = raw.split("//")[0].split("@")[0]
                if not line.strip() or directive.match(line) or re.match(r"^\s*\.macro\b", line):
                    continue
                m = label_def.match(line)
                if m:
                    line = line[m.end():]
                if (base, n) in p.analysed_lines:
                    continue
                if re.fullmatch(r"\s*\.\w+\s*", line) and not line.strip().startswith((".word", ".4byte", ".int", ".long")):
                    continue        # a colon-less local label on its own line
                for t in token.findall(line):
                    if t in data and t not in p.fns:
                        continue            # a literal pool or table label inside a function
                    owner = t if t in p.fns else p.owner.get(t)
                    if owner and owner not in self.taken:
                        self.taken[owner] = f"its address is used at {base}:{n}"

    def _rom_pointers(self) -> None:
        """Functions whose address (with the Thumb bit; an even one only at an aligned offset) appears anywhere in
        bn6f.gba: a pointer in data the source does not spell as a symbol (.incbin, numbers, packed script bytes).
        A chance match only makes the answer more conservative (the lifter scans the same way)."""
        p = self.p
        bn6f = os.path.join(ROOT, "bn6f")
        if p.texts is not None or not os.path.exists(os.path.join(bn6f, "bn6f.gba")):
            return
        import subprocess
        try:
            out = subprocess.run(["readelf", "-sW", os.path.join(bn6f, "bn6f.elf")], capture_output=True,
                                 text=True, check=True).stdout
        except (OSError, subprocess.CalledProcessError):
            for n in p.fns:             # no symbol table: every function stays unknown
                self.taken.setdefault(n, "bn6f.elf's symbols could not be read")
            return
        self._counts: dict[str, int] = {}
        odd: dict[int, str] = {}
        even: dict[int, str] = {}
        data = self.data
        for line in out.splitlines():
            f = line.split()
            if len(f) < 8 or f[3] not in ("FUNC", "NOTYPE"):
                continue
            name = f[7]
            if name in data and name not in p.fns:
                continue
            owner = name if name in p.fns else p.owner.get(name)
            if not owner:
                continue
            addr = int(f[1], 16) & ~1
            if owner not in p.arm:
                odd[addr | 1] = owner
            even[addr] = owner
        with open(os.path.join(bn6f, "bn6f.gba"), "rb") as fh:
            rom = fh.read()
        for top in (0x02, 0x03, 0x08):
            pos = rom.find(bytes([top]), 3)
            while pos >= 0:
                off = pos - 3
                v = int.from_bytes(rom[off:pos + 1], "little")
                owner = odd.get(v) if v & 1 else (even.get(v) if off % 4 == 0 else None)
                if owner:
                    self._counts[owner] = self._counts.get(owner, 0) + 1
                if owner and owner not in self.taken:
                    self.taken[owner] = f"its address is in bn6f.gba at offset {off:#x}"
                pos = rom.find(bytes([top]), pos + 1)

    def _tables(self) -> None:
        """Functions whose address is only in jump tables, and every table only in the literal pools of functions that
        make an indirect call: their call sites are those calls (2026-12-22). The words of a table run from its label to
        the next one. A function that loads a table and makes no indirect call itself hands it on: unknown, as is a table
        read from anywhere but a literal pool or another table (one level up, whose readers must qualify the same way),
        a table whose address or words leave the function that loads them (_handed_on(): kept in the object, called later),
        and a function whose address the ROM holds more often than the source's `.word`s say (a packed script)."""
        p = self.p
        words: dict[str, list[str]] = {}            # data label -> the symbols in its .word lines
        where: dict[str, list[str]] = {}            # symbol -> the data labels that hold it ("" : used some other way)
        lab, in_comment = "", False
        files = list(p.texts.items()) if p.texts is not None else [
            (f, open(f, encoding="utf-8", errors="replace").read())
            for f in glob.glob(os.path.join(p.scan_root, "**", "*"), recursive=True)
            if os.path.isfile(f) and f.endswith((".s", ".inc", ".ld")) and os.path.relpath(f, p.scan_root).split(os.sep)[0] not in SKIP_DIRS]
        token = re.compile(r"(?<![\w.$\\])[A-Za-z_.][\w.$]*")
        skip = re.compile(r"^\s*(?:thumb|arm)_(?:func|local)_(?:start|end)\b|^\s*\.(?:global|globl|thumb_func|func|endfunc|size|type|macro)\b")
        for path, text in files:
            base, lab = os.path.basename(path), ""
            for n, raw in enumerate(text.splitlines(), 1):
                if in_comment or "/*" in raw:
                    raw, in_comment = asmparse.strip_block_comments(raw, in_comment)
                line = raw.split("//")[0].split("@")[0]
                if not line.strip() or skip.match(line):
                    continue
                m = re.match(r"^\s*(\.?\w+):", line)
                if m:
                    lab, line = m[1], line[m.end():]
                    if not line.strip():
                        continue
                d = re.match(r"^\s*\.(?:word|4byte|int|long)\b(.*)", line)
                if d:
                    for item in d[1].split(","):
                        w = re.fullmatch(r"\s*([A-Za-z_.][\w.$]*)\s*(?:\+\s*(?:1|0x1))?\s*", item)
                        for t in [w[1]] if w else token.findall(item):
                            where.setdefault(t, []).append(lab if w else "")
                            if w:
                                words.setdefault(lab, []).append(t)
                    continue
                if (base, n) in p.analysed_lines:
                    continue
                if re.match(r"^\s*(?:ldr|adr)\b", line):
                    continue                        # a literal pool's label, read below from the parsed code
                for t in token.findall(line):
                    where.setdefault(t, []).append("")
        loads: dict[str, set[str]] = {}             # data label -> the functions whose code names it
        for name, f in p.funcs.items():
            for x in f.fn.ins:
                if x.op in ("ldr", "adr") or x.op.startswith("ld"):
                    if m := re.search(r"=\s*([A-Za-z_]\w*)(?:\s*\+\s*(?:1|0x1))?\s*$", x.args):     # `ldr rN, =T`: its own pool
                        words["=" + m[1]] = [m[1]]
                        if "=" + m[1] not in where.setdefault(m[1], []):
                            where[m[1]].append("=" + m[1])
                        loads.setdefault("=" + m[1], set()).add(name)
                        continue
                    for t in token.findall(x.args):
                        if t in self.data:
                            loads.setdefault(t, set()).add(name)
        indirect = {n: [i for i, s in enumerate(f.steps) if s.kind == "icall" or s.kind == "opaque" and f.fn.ins[i].op == "bx"]
                    for n, f in p.funcs.items()}
        readers: dict[str, set[str] | None] = {}

        def read_by(table: str, depth: int = 0) -> set[str] | None:
            """The functions that make the indirect calls through TABLE; None when one cannot be named."""
            if table in readers:
                return readers[table]
            readers[table] = None
            out: set[str] = set()
            if depth > 3 or not table or table in p.fns or loads.get(table):
                return None                         # the table itself is a literal pool: its address is passed as a value
            for lab in where.get(table, [""]):
                if not lab:
                    return None
                if loads.get(lab):
                    for d in loads[lab]:
                        if not indirect.get(d) or self._handed_on(d, lab, words):
                            return None
                        out.add(d)
                else:
                    up = read_by(lab, depth + 1)
                    if up is None:
                        return None
                    out |= up
            readers[table] = out or None
            return readers[table]
        counts = self._rom_counts()
        reach: dict[str, set[str]] = {}
        self.table_why: dict[str, str] = {}
        for f in list(self.taken):
            labs = where.get(f, [])
            names = {f} | {x for x in p.fns[f].labels if where.get(x) and x not in self.data}
            if len(names) > 1:
                self.table_why[f] = "an inner label is in data too"
                continue
            if not labs or "" in labs:
                self.table_why[f] = "used outside a .word"
                continue
            if counts.get(f, 0) > len(labs):
                self.table_why[f] = "the ROM holds its address more often than the source"
                continue
            got: set[str] = set()
            for lab in labs:
                r = read_by(lab)
                if r is None:
                    self.table_why[f] = f"{lab}: " + ("a literal pool" if loads.get(lab) else "its readers are not known")
                    break
                got |= r
            else:
                reach[f] = got
        targets: dict[str, set[str]] = {}
        for f, ds in reach.items():
            for d in ds:
                targets.setdefault(d, set()).add(f)
        # a call whose register comes straight out of a table: exactly that table's functions
        traced: dict[tuple[str, int], set[str]] = {}
        for d in indirect:
            for i in indirect[d]:
                pool = self._table_of(d, i, loads)
                if pool:
                    ws = {w for t in words.get(pool, []) for w in self._closure(t, words) if w in p.fns}
                    if ws:                  # what the call reads: also when one of them has other, unknown callers
                        self.itargets[d, i] = tuple(sorted(ws))
                    if ws and d in targets and all(w in reach for w in ws):
                        traced[d, i] = ws
        # everything the tables D reads can hold must be known for D's calls to have known inputs
        for d, fs in targets.items():
            all_words = {w for lab, ds in loads.items() if d in ds for t in words.get(lab, []) for w in self._closure(t, words)}
            full = all(w in reach or w not in p.fns for w in all_words)
            rest = [i for i in indirect[d] if (d, i) not in traced]
            for i in indirect[d]:
                if (d, i) not in self.itargets and full and len(rest) == 1:
                    self.itargets[d, i] = tuple(sorted(fs))
                for f in traced.get((d, i), fs):
                    self.isites.setdefault(f, []).append((d, i))
            if not rest:            # a function in a table that no traced call reads: called some way not seen
                for f in fs - set().union(*(traced[d, i] for i in indirect[d])):
                    self.isites.setdefault(f, []).extend((d, i) for i in indirect[d])
        for f in reach:
            del self.taken[f]

    def _reads(self, name: str) -> int:
        """The registers NAME reads before it writes them: its lifted header's inputs, or worked out here (tests)."""
        c = contracts().get(name) if self.p.texts is None else None
        return mask(x for x in c["inputs"] if x in BIT) if c else (self.live0.get(name) or [ALL])[0]

    def _handed_on(self, name: str, pool: str, words: dict[str, list[str]]) -> bool:
        """Does NAME let the table it loads from POOL, or a word read from it, out of its own code: stored outside the
        stack, given to a function that stores it or calls through it, returned to a caller that may read it? Then
        someone else may make the call (battleObject_initPanelTrail_80E25F0 keeps its record in the object,
        battle_panelTrailStepUpdate calls it)."""
        f = self.p.funcs[name]
        named = re.compile(r"=\s*" + re.escape(pool[1:]) + r"\b" if pool.startswith("=") else r"(?<![\w.])" + re.escape(pool) + r"(?![\w.])")
        loads = {i for i, (s, x) in enumerate(zip(f.steps, f.fn.ins))
                 if s.kind == "op" and x.op.startswith(("ld", "adr")) and named.search(x.args)}
        handlers = tuple(sorted({h for t in words.get(pool, []) for h in self._closure(t, words) if h in self.p.funcs}))
        back = self._follow(name, {i + 1: f.steps[i].writes & ALL & ~NZCV for i in loads}, loads, handlers, {})
        c = contracts().get(name) if self.p.texts is None else None
        return back is None or bool(back & (mask(c["outputs"]) if c else ALL))

    def _follow(self, name: str, state: dict[int, int], loads: set[int], handlers: tuple[str, ...] | None,
                seen: dict[tuple[str, int], int | None]) -> int | None:
        """Follow a pointer through NAME from STATE (instruction -> the registers that hold it): which of r0-r3 hold it
        when NAME returns, None when it leaves the code followed here. HANDLERS is what NAME's own indirect calls may
        reach; None in a callee, whose call through the pointer is the call that must not be missed."""
        f = self.p.funcs.get(name)
        if f is None or f.arm:
            return None
        steps, ins, stack, low = f.steps, f.fn.ins, 1 << len(NAMES), sum(BIT[f"r{i}"] for i in range(4))

        def into(callee: str, regs: int) -> int | None:
            given = regs & self._reads(callee)
            if not given:
                return 0
            if (callee, given) not in seen:
                seen[callee, given] = 0             # a recursive call adds nothing new
                seen[callee, given] = self._follow(callee, {0: given}, set(), None, seen)
            return seen[callee, given]
        work, back = list(state), 0
        while work:
            i = work.pop()
            if i >= len(steps):
                return None
            have, s, x = state[i], steps[i], ins[min(i, len(ins) - 1)]     # one step more: falling into the next function
            regs, out = have & ALL, []
            if s.kind == "op":
                on_stack = "sp" in x.args or x.op in ("push", "pop")
                if x.op.startswith("st") or x.op == "push":
                    stored = mask(full_reglist(x.args[x.args.index("{"):]) if "{" in x.args else operands(x.args)[:1])
                    if stored & regs and x.op not in ("strb", "strh"):
                        if not on_stack:
                            return None
                        have |= stack
                elif i not in loads:
                    if x.op.startswith("ld") or x.op == "pop":
                        held = x.op in ("ldr", "ldmia", "pop") and (have & stack if on_stack else s.reads & regs)
                    else:
                        held = s.reads & regs
                    have = have & ~(s.writes | s.popped) | (s.writes & ALL & ~NZCV if held else 0)
                out = [i + 1]
            elif s.kind in ("call", "tail", "ctail"):
                got = into(s.target[0], regs) if s.target and s.target[1] == 0 else None if regs else 0
                if got is None:
                    return None
                if s.kind != "call":
                    back |= got
                    out = [i + 1] if s.kind == "ctail" else []
                else:
                    have, out = have & ~low | got, [i + 1]
            elif s.kind == "icall" or s.kind == "opaque" and x.op == "bx":
                reg = mask([operands(x.args)[0]])
                if handlers is None and regs & (reg | low):
                    return None
                if any(into(h, regs & ~reg) is None for h in handlers or ()):
                    return None
                out = [i + 1] if s.kind == "icall" else []
                have &= ~low
            elif s.kind in ("jmp", "cjmp"):
                out = [s.local] + ([i + 1] if s.kind == "cjmp" else [])
            elif s.kind == "ret":
                back |= regs & low & ~s.popped
            elif regs:
                return None
            for j in out:
                if j not in state or state[j] | have != state[j]:
                    state[j] = state.get(j, 0) | have
                    work.append(j)
        return back

    def _table_of(self, name: str, i: int, loads: dict[str, set[str]]) -> str:
        """The pool label of the table that the register of the indirect call at NAME's instruction I was loaded from
        (`ldr r1, POOL; ... ldr r0, [r1,r2]; ...; bx r0`, straight-line code before the call), or ''."""
        ins = self.p.funcs[name].fn.ins
        steps = self.p.funcs[name].steps
        reg = ins[i].args.split()[0].rstrip(",")
        want, stage = {reg}, 0
        for j in range(i - 1, max(-1, i - 14), -1):
            if steps[j].kind != "op":
                return ""
            x = ins[j]
            ops = operands(x.args)
            if not ops or ops[0] not in want or x.op.startswith(("st", "cmp", "tst", "push")):
                continue
            if x.op != "ldr":
                if stage == 0:
                    return ""
                want.discard(ops[0])        # the index
                continue
            inner = re.search(r"\[(r\d+)(?:\s*,\s*(r\d+|#\w+))?\]", x.args.replace(" ", ""))
            if inner:
                if stage == 1:
                    want.discard(ops[0])    # an index read from memory
                    continue
                want, stage = {r for r in (inner[1], inner[2]) if r and r.startswith("r")}, 1
                continue
            m = re.search(r"=\s*([A-Za-z_]\w*)", x.args)
            lab = "=" + m[1] if m else next((t for t in re.findall(r"[A-Za-z_.][\w.$]*", x.args) if t in self.data), "")
            return lab if stage == 1 and lab in loads else ""
        return ""

    def _closure(self, label: str, words: dict[str, list[str]], depth: int = 0) -> set[str]:
        out = {label}
        if depth < 4 and label not in self.p.fns:
            for w in words.get(label, []):
                out |= self._closure(w, words, depth + 1)
        return out

    def _rom_counts(self) -> dict[str, int]:
        return getattr(self, "_counts", {})

    def _must_kill(self) -> None:
        """Registers and flags a function writes on every path to its return and does not restore (greatest
        fixpoint over the call graph: start from everything, shrink)."""
        p = self.p
        kill = {n: ALL for n in p.funcs}
        restore = {}
        for n, f in p.funcs.items():
            r = 0
            for x, s in zip(f.fn.ins, f.steps):
                if s.kind == "op" and s.writes & ~s.kills:
                    r |= s.writes & ~s.kills
                if s.kind == "ret":
                    r |= s.popped
            restore[n] = r | HI
        changed = True
        while changed:
            changed = False
            for n, f in p.funcs.items():
                k = self._kill_of(f, kill) & ~restore[n]
                if k != kill[n]:
                    kill[n] = k
                    changed = True
        self.kill = kill

    def _kill_of(self, f: Func, kill: dict[str, int]) -> int:
        steps = f.steps
        if not steps or f.arm:
            return 0
        state: list[int | None] = [None] * len(steps)
        state[0] = 0
        work = [0]
        result: int | None = None
        while work:
            i = work.pop()
            d = state[i]
            s = steps[i]
            outs: list[tuple[int, int]] = []
            if s.kind == "op":
                outs.append((i + 1, d | s.kills))
            elif s.kind == "call":
                k = kill.get(s.target[0], 0) if s.target and s.target[1] == 0 else 0
                outs.append((i + 1, d | k))
            elif s.kind == "icall":
                outs.append((i + 1, d))
            elif s.kind in ("jmp", "cjmp"):
                outs.append((s.local, d))
                if s.kind == "cjmp":
                    outs.append((i + 1, d))
            elif s.kind in ("tail", "ctail"):
                k = kill.get(s.target[0], 0) if s.target and s.target[1] == 0 else 0
                result = (d | k) if result is None else result & (d | k)
                if s.kind == "ctail":
                    outs.append((i + 1, d))
            elif s.kind == "ret":
                result = d if result is None else result & d
            else:
                result = 0
            for j, v in outs:
                if j >= len(steps):
                    result = 0
                    continue
                if state[j] is None:
                    state[j] = v
                    work.append(j)
                elif state[j] & v != state[j]:
                    state[j] &= v
                    work.append(j)
        return result or 0

    def _unwinding(self) -> None:
        """Functions that may return somewhere other than to their caller: a symbolic walk of the stack (push,
        pop, sp adjustments, stores into saved slots) where every return must pop the saved lr (or `bx lr` with
        lr untouched) on a balanced frame; then everything that calls or tail-calls such a function."""
        p = self.p
        self.shared: set[tuple[str, int]] = set()        # tail calls that take their frame along: walked together
        for n, f in p.funcs.items():
            if f.arm:
                self.unwind[n] = "ARM code"
                continue
            why = self._walk_stack(f)
            if why:
                self.unwind[n] = why
        changed = True
        while changed:
            changed = False
            for n, f in p.funcs.items():
                if n in self.unwind:
                    continue
                for i, s in enumerate(f.steps):
                    if s.kind in ("call", "tail", "ctail") and (n, i) not in self.shared:
                        if s.target is None:
                            self.unwind[n] = "calls a function the analysis cannot find"
                        elif s.target[0] in self.unwind and s.target[0] != n:
                            self.unwind[n] = f"calls {s.target[0]}, which may not return to its caller"
                        if n in self.unwind:
                            changed = True
                            break

    def _walk_stack(self, f: Func, at: int = 0, start: tuple = ((), True, frozenset()), depth: int = 0) -> str:
        """Why F, entered at AT with the stack state START, may return elsewhere; '' when it returns to the caller of
        the function whose frame START is (a shared tail: `b` or falling into another function with a frame pushed)."""
        ins, steps = f.fn.ins, f.steps
        if not ins:
            return "no instructions"
        states: dict[int, tuple] = {at: start}
        work = [at]
        guard = 0
        while work:
            guard += 1
            if guard > 200000:
                return "stack walk did not settle"
            i = work.pop()
            if i >= len(steps):
                return "falls off its end"
            stack, lr_ra, ra = states[i]
            stack = list(stack)
            x, s = ins[min(i, len(ins) - 1)], steps[i]
            nxt: list[int] = []
            a = x.args.replace(" ", "")
            if "sp,#" in a:
                a = re.sub(r"(?<=sp,#)([A-Za-z_]\w*)\b", lambda m: self.p.equate(m[1]), a)
            if s.kind == "opaque" and (f.fn.name, i) in self.itargets:
                if stack or not lr_ra:
                    return f"jumps through a table with its frame or lr changed at {x.loc()}"
                continue
            if s.kind == "opaque":
                return f"an instruction the analysis does not follow at {x.loc()}: {x.text()}"
            if s.kind == "ret":
                if x.op == "pop":
                    regs = full_reglist(x.args)
                    for r in regs:
                        if not stack:
                            return f"pops more than it pushed at {x.loc()}"
                        tag = stack.pop()
                        if r == "pc" and tag != "RA":
                            return f"returns through a value other than its lr at {x.loc()}"
                        if r in LOW_REGS:
                            ra = ra | {r} if tag == "RA" else ra - {r}
                    if stack:
                        return f"returns with {len(stack)} words left on its stack at {x.loc()}"
                elif x.op in ("bx", "mov"):
                    reg = x.args.split()[0] if x.op == "bx" else "lr"
                    if stack or not (lr_ra if reg == "lr" else reg in ra):
                        return f"returns through {reg}, which may not hold its lr, at {x.loc()}"
                continue
            if s.kind in ("tail", "ctail"):
                if stack or not lr_ra:
                    if s.target is None or depth >= 3 or self.p.funcs[s.target[0]].arm:
                        return f"tail-calls with its frame or lr changed at {x.loc()}"
                    why = self._walk_stack(self.p.funcs[s.target[0]], s.target[1], (tuple(stack), lr_ra, ra), depth + 1)
                    if why:
                        return f"tail-calls {s.target[0]} with its frame at {x.loc()}: {why}"
                    self.shared.add((f.fn.name, i))
                if s.kind == "ctail":
                    nxt.append(i + 1)
            elif s.kind in ("call", "icall"):
                lr_ra, ra = False, frozenset()
                nxt.append(i + 1)
            elif s.kind in ("jmp", "cjmp"):
                nxt.append(s.local)
                if s.kind == "cjmp":
                    nxt.append(i + 1)
            else:
                op = ALIAS.get(x.op, x.op)
                ops = operands(x.args)
                if op == "push":
                    for r in reversed(full_reglist(x.args)):
                        stack.append("RA" if (r == "lr" and lr_ra) or r in ra else None)
                elif op == "pop":
                    for r in full_reglist(x.args):
                        if not stack:
                            return f"pops more than it pushed at {x.loc()}"
                        tag = stack.pop()
                        if r == "lr":
                            lr_ra = tag == "RA"
                        elif r in LOW_REGS:
                            ra = ra | {r} if tag == "RA" else ra - {r}
                elif ops and ops[0] == "sp":
                    m = re.fullmatch(r"sp,(?:sp,)?#(-?(?:0x[0-9a-fA-F]+|\d+))", a)
                    if op in ("add", "sub") and m:
                        n = int(m[1], 0) // 4 * (1 if op == "add" else -1)
                        if n > 0:
                            if n > len(stack):
                                return f"frees more stack than it allocated at {x.loc()}"
                            del stack[len(stack) - n:]
                        else:
                            stack += [None] * (-n)
                    else:
                        return f"sets sp at {x.loc()}"
                elif op.startswith("st") and "[sp" in a:
                    m = re.search(r"\[sp(?:,#(0x[0-9a-fA-F]+|\d+))?\]", a)
                    if not m or op == "stmia":
                        return f"stores to its stack in a way the walk does not follow at {x.loc()}"
                    j = int(m[1] or "0", 0) // 4
                    if j >= len(stack):
                        return f"stores into its caller's frame at {x.loc()}"
                    stack[len(stack) - 1 - j] = "RA" if op == "str" and ops[0] in ra else None
                else:
                    _r, w = asmparse.effects(asmparse.Ins(op, x.args, x.line, x.file))
                    src = None
                    if op == "ldr" and "[sp" in a:
                        m = re.search(r"\[sp(?:,#(0x[0-9a-fA-F]+|\d+))?\]", a)
                        j = int(m[1] or "0", 0) // 4 if m else 10**6
                        src = stack[len(stack) - 1 - j] if j < len(stack) else None
                    if op == "mov" and len(ops) > 1:
                        if ops[0] == "lr":
                            lr_ra = ops[1] in ra or (ops[1] == "lr" and lr_ra)
                        src = "RA" if ops[1] in ra or (ops[1] == "lr" and lr_ra) else None
                    for r in w:
                        if r in LOW_REGS:
                            ra = ra | {r} if src == "RA" else ra - {r}
                    if ops and ops[0] == "lr" and op != "mov":
                        lr_ra = False
                nxt.append(i + 1)
            st = (tuple(stack), lr_ra, frozenset(ra))
            for j in nxt:
                old = states.get(j)
                if old is None:
                    states[j] = st
                    work.append(j)
                    continue
                if len(old[0]) != len(st[0]):
                    return f"reaches {ins[j].loc() if j < len(ins) else 'its end'} with two stack depths"
                merged = (tuple(a_ if a_ == b_ else None for a_, b_ in zip(old[0], st[0])), old[1] and st[1], old[2] & st[2])
                if merged != old:
                    states[j] = merged
                    work.append(j)
        return ""

    def _liveness(self, f: Func, ret_live: int, gen: bool, inputs: dict[str, list[int]]) -> list[int]:
        """Live-in of every instruction of F. GEN false: only the bits of RET_LIVE that reach each point
        (reads are not counted, an unknown point reaches nothing)."""
        steps = f.steps
        name = f.fn.name
        n = len(steps)
        live = [0] * n
        unknown_live = ALL if gen else 0
        changed = True
        while changed:
            changed = False
            for i in range(n - 1, -1, -1):
                s = steps[i]
                after = live[i + 1] if i + 1 < n else unknown_live
                k = s.kind
                if k == "op":
                    v = ((s.reads if gen else 0) | (after & ~s.writes))
                elif k == "call":
                    if s.target is None:
                        v = unknown_live | after
                    else:
                        t, idx = s.target
                        callee_in = inputs.get(t, [ALL] * (idx + 1))[idx] if idx < len(inputs.get(t, [])) else ALL
                        k_ = self.kill.get(t, 0) if idx == 0 else 0
                        v = ((callee_in if gen else 0) | (after & ~k_))
                elif k == "icall":
                    ts = self.itargets.get((name, i))
                    v = after | (unknown_live if ts is None else self._table_inputs(ts, inputs) if gen else 0)
                elif k == "opaque" and (ts := self.itargets.get((name, i))) is not None:       # `bx rN`: a tail call
                    v = ret_live | (self._table_inputs(ts, inputs) if gen else 0)
                elif k in ("jmp", "cjmp"):
                    tgt = live[s.local] if s.local < n else unknown_live
                    v = tgt | (s.reads if gen else 0) | (after if k == "cjmp" else 0)
                elif k in ("tail", "ctail"):
                    if s.target is None:
                        v = unknown_live
                    else:
                        t, idx = s.target
                        ins_t = inputs.get(t, [])
                        callee_in = ins_t[idx] if idx < len(ins_t) else ALL
                        k_ = self.kill.get(t, 0) if idx == 0 else 0
                        v = (callee_in if gen else 0) | (ret_live & ~k_)
                    v |= (s.reads if gen else 0) | (after if k == "ctail" else 0)
                elif k == "ret":
                    v = ret_live & ~s.popped
                else:
                    v = unknown_live
                if v != live[i]:
                    live[i] = v
                    changed = True
        return live

    def _table_inputs(self, targets: tuple[str, ...], inputs: dict[str, list[int]]) -> int:
        v = 0
        for t in targets:
            v |= (inputs.get(t) or [ALL])[0]
        return v

    def _inputs(self) -> None:
        """Live-in with nothing read at the return: a function's inputs at each instruction (least fixpoint)."""
        p = self.p
        live = {n: [0] * len(f.steps) for n, f in p.funcs.items()}
        changed = True
        rounds = 0
        while changed:
            rounds += 1
            changed = False
            for n, f in p.funcs.items():
                if f.arm:
                    new = [ALL] * len(f.steps)
                else:
                    new = self._liveness(f, 0, True, live)
                if new != live[n]:
                    live[n] = new
                    changed = True
        self.live0 = live
        self.rounds = rounds

    def _passes(self) -> None:
        for n, f in self.p.funcs.items():
            self.pass_[n] = [0] * len(f.steps) if f.arm else self._liveness(f, ALL, False, self.live0)

    def after(self, caller: str, i: int) -> tuple[int, int]:
        """(always live, live when the caller's own caller reads it) after the call at CALLER's instruction I."""
        f = self.p.funcs[caller]
        if f.arm or i + 1 >= len(f.steps):
            return ALL, 0
        return self.live0[caller][i + 1], self.pass_[caller][i + 1]

    def _callers(self) -> None:
        p = self.p
        for n, f in p.funcs.items():
            why = list(f.unknown)
            if n in self.taken:
                why.append(self.taken[n])
            if n in self.unwind:
                why.append("may not return to its caller: " + self.unwind[n])
            if not p.sites.get(n) and not self.isites.get(n):
                why.append("no call site found")
            if why:
                self.why[n] = why
        cl = {n: (ALL if n in self.why else 0) for n in p.funcs}
        changed = True
        while changed:
            changed = False
            for callee, sites in p.sites.items():
                if callee in self.why:
                    continue
                v = cl[callee]
                for caller, i, kind in sites:
                    if kind == "call":
                        a, ps = self.after(caller, i)
                        v |= a | (cl[caller] & ps)
                    else:
                        v |= cl[caller]
                if v != cl[callee]:
                    cl[callee] = v
                    changed = True
            for callee, isites in self.isites.items():
                if callee in self.why:
                    continue
                v = cl[callee]
                for caller, i in isites:
                    if p.funcs[caller].steps[i].kind == "icall":
                        a, ps = self.after(caller, i)
                        v |= a | (cl[caller] & ps)
                    else:
                        v |= cl[caller]
                if v != cl[callee]:
                    cl[callee] = v
                    changed = True
        self.cl = cl

    # ── answers ──
    def caller_live(self, name: str) -> int | None:
        """The registers and flags some caller of NAME may read after it returns; None when unknown (ALL)."""
        t = self.p.resolve(name)
        if t is None or t[0] in self.why:
            return None
        v = self.cl.get(t[0])
        return None if v is None or v == ALL else v


# ── the lifted contract ──────────────────────────────────────────────────────────────────────────────────────

HEADER = re.compile(r"\n/\* (\w+): [0-9A-F]{8}-[0-9A-F]{8} [^\n]*\n/\*   inputs:([^\n]*)\n \*   outputs:([^\n]*)\n"
                    r" \*   clobbers[^:\n]*:([^\n]*?)\s*\n \*   preserved:([^\n]*?)\s*\*/")
_CONTRACTS: dict[str, dict[str, set[str]]] = {}


def contracts() -> dict[str, dict[str, set[str]]]:
    """Function -> {inputs, outputs, clobbers, preserved} of its lifted header."""
    if not _CONTRACTS:
        new = {}        # filled before it is shown: other threads read _CONTRACTS
        for path in sorted(glob.glob(os.path.join(ROOT, "cport", "src", "lifted", "*.c"))):
            for m in HEADER.finditer(open(path, errors="replace").read()):
                new[m[1]] = {k: set(m[i].split()) - {"-"} for i, k in
                             enumerate(("inputs", "outputs", "clobbers", "preserved"), 2)}
        _CONTRACTS.update(new)
    return _CONTRACTS


def may_change(name: str) -> set[str] | None:
    """What NAME may leave changed per its lifted header: outputs and clobbers, without what it restores."""
    c = contracts().get(name)
    if c is None:
        return None
    return (c["outputs"] | c["clobbers"]) - c["preserved"] - {"lr", "sp"}


_ANALYSIS: Analysis | None = None


def analysis() -> Analysis:
    global _ANALYSIS
    if _ANALYSIS is None:
        _ANALYSIS = Analysis(Program())
    return _ANALYSIS


def real_outputs(name: str) -> set[str] | None:
    """The registers and flags NAME may change that some caller reads afterwards; None when unknown."""
    ch = may_change(name)
    cl = analysis().caller_live(name)
    if ch is None or cl is None:
        return None
    return {x for x in ch if x in BIT and cl & BIT[x]}


_CACHE_FILE = os.path.join(ROOT, "build", "real-outputs.json")
_CACHED: dict[str, list[str] | None] | None = None
_LOCK = threading.Lock()        # the test runs in several threads; one of them does the analysis


def all_real_outputs() -> dict[str, list[str] | None]:
    """real_outputs() of every lifted function, from build/real-outputs.json while the assembly, the lifted headers and
    this file are the same (the analysis takes about 25 s; farm.py's test, the gate and unwrap ask in many processes)."""
    with _LOCK:
        return _all_real_outputs()


def _all_real_outputs() -> dict[str, list[str] | None]:
    global _CACHED
    if _CACHED is not None:
        return _CACHED
    import hashlib
    import json
    h = hashlib.sha1(open(__file__, "rb").read())
    for path in sorted(glob.glob(os.path.join(ROOT, "bn6f", "asm", "*.s")) + glob.glob(os.path.join(ROOT, "bn6f", "data", "*.s")) +
                       glob.glob(os.path.join(ROOT, "bn6f", "include", "**", "*.inc"), recursive=True) + glob.glob(os.path.join(ROOT, "cport", "src", "lifted", "*.c"))):
        h.update(open(path, "rb").read())
    key = h.hexdigest()
    try:
        with open(_CACHE_FILE) as fh:
            have = json.load(fh)
        if have["key"] == key:
            _CACHED = have["outputs"]
            return _CACHED
    except (OSError, ValueError, KeyError):
        pass
    out = {}
    for name in contracts():
        ro = real_outputs(name)
        out[name] = None if ro is None else sorted(ro)
    _CACHED = out
    if not os.environ.get("CONTRACT_OUTPUTS_NO_CACHE"):
        os.makedirs(os.path.dirname(_CACHE_FILE), exist_ok=True)
        tmp = f"{_CACHE_FILE}.{os.getpid()}"
        with open(tmp, "w") as fh:
            json.dump({"key": key, "outputs": out}, fh)
        os.replace(tmp, _CACHE_FILE)
    return out


def unread(name: str, outputs: set[str], preserved: set[str]) -> set[str]:
    """The registers and flags of a lifted contract's OUTPUTS that no caller of NAME reads: free, like its clobbers."""
    real = all_real_outputs().get(name)
    return set() if real is None else {x for x in outputs if x in BIT and x not in preserved and x not in real}


PAIR = re.compile(r"PAIR\((\w+), (0x[0-9A-Fa-f]+), (\d+),")


def narrow_pairs(path: str) -> int:
    """Take what no caller reads out of the lifter's difftest_pairs.h (what the difftest compares when it runs the built
    functions, without a candidate; farm.py's candidates get the narrow set from contract_of()); how many lines change."""
    changed = 0

    def line(m: re.Match) -> str:
        nonlocal changed
        c = contracts().get(m[1])
        if c is None:
            return m[0]
        free = unread(m[1], c["outputs"], c["preserved"])
        regs, flags = int(m[2], 0), int(m[3])
        new = regs & ~sum(1 << int(x[1:]) for x in free if x.startswith("r"))
        nf = flags & ~sum({"nz": 1, "c": 2, "v": 4}[x] for x in free if x in FLAGS)
        changed += (new, nf) != (regs, flags)
        return f"PAIR({m[1]}, 0x{new:04X}, {nf},"
    with open(path) as fh:
        text = fh.read()
    new = PAIR.sub(line, text)
    if new != text:
        with open(path, "w") as fh:
            fh.write(new)
    return changed


# ── command line ─────────────────────────────────────────────────────────────────────────────────────────────

def show(name: str, a: Analysis) -> None:
    p = a.p
    t = p.resolve(name)
    c = contracts().get(name)
    print(f"{name}:")
    if c:
        print(f"  lifted contract: outputs {' '.join(sorted(c['outputs'])) or '-'}; clobbers {' '.join(sorted(c['clobbers'])) or '-'};"
              f" preserved {' '.join(sorted(c['preserved'])) or '-'}")
    if t is None:
        print("  not found in bn6f's assembly")
        return
    fn = t[0]
    if fn != name:
        print(f"  a label of {fn} (index {t[1]})")
    if fn in a.why:
        print("  callers' reads: unknown (all registers and flags):")
        for w in a.why[fn]:
            print(f"    - {w}")
    else:
        print(f"  callers read after it returns: {fmt(a.cl[fn])}")
    ro = real_outputs(name)
    print(f"  real outputs: {' '.join(sorted(ro, key=NAMES.index)) if ro is not None else 'unknown (the lifted outputs stand)'}")
    for caller, i, kind in p.sites.get(fn, []):
        x = p.funcs[caller].fn.ins[i]
        if kind == "call":
            al, ps = a.after(caller, i)
            live = al | (a.cl.get(caller, ALL) & ps)
            nxt = "; ".join(y.text() for y in p.funcs[caller].fn.ins[i + 1:i + 4])
            print(f"    {x.loc()} {caller}: bl -> live after: {fmt(live)}   next: {nxt}")
        else:
            print(f"    {x.loc()} {caller}: tail call -> live after: what {caller}'s callers read: {fmt(a.cl.get(caller))}")


def stats(a: Analysis) -> None:
    known = [n for n in a.p.funcs if n not in a.why]
    narrower = 0
    dropped = 0
    with_contract = 0
    for n in known:
        c = contracts().get(n)
        if not c:
            continue
        with_contract += 1
        outs = (c["outputs"] - c["preserved"]) & set(NAMES)
        ro = real_outputs(n)
        if ro is not None and outs - ro:
            narrower += 1
            dropped += len(outs - ro)
    kinds: dict[str, int] = {}
    for w in a.why.values():
        k = re.sub(r" at .*| \w+:\d+.*| \w+$|: .*", "", w[0])
        kinds[k] = kinds.get(k, 0) + 1
    print(f"{len(a.p.funcs)} functions in bn6f's assembly; callers' reads known for {len(known)} "
          f"({with_contract} with a lifted contract); inputs settled in {a.rounds} rounds")
    print(f"real outputs narrower than the lifted outputs (outputs minus preserved): {narrower} functions, "
          f"{dropped} registers or flags")
    print("unknown, by first reason: " + "; ".join(f"{v} {k}" for k, v in sorted(kinds.items(), key=lambda kv: -kv[1])))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("stats")
    sub.add_parser("pairs")
    s = sub.add_parser("show")
    s.add_argument("names", nargs="+")
    args = ap.parse_args()
    if args.cmd == "pairs":
        print(narrow_pairs(os.path.join(ROOT, "cport", "include", "difftest_pairs.h")), "functions compare less")
        return
    a = analysis()
    if args.cmd == "stats":
        stats(a)
    else:
        for n in args.names:
            show(n, a)


if __name__ == "__main__":
    main()
