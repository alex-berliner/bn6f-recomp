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
    a call whose register comes straight out of one table (_tables_of()) reads what that table's functions read;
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
import bisect
import collections
import glob
import os
import re
import sys
import threading
from dataclasses import dataclass, field
from typing import Iterable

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
    kind: str                 # op, call, icall, jmp, cjmp, tail, ctail, ret, switch, opaque
    reads: int = 0
    writes: int = 0           # every register or flag the instruction writes (liveness kills)
    saved: int = 0            # what a prologue push saves (not among its reads)
    back: tuple[tuple[str, str, int], ...] = ()     # push or `str rN, [sp]` (FRAMES): (rN, the register the slot is loaded into, where)
    kills: int = 0            # writes that count for the function's must-kill summary
    target: tuple[str, int] | None = None   # call/tail: (function, entry index); None when unknown
    local: int | None = None  # jmp/cjmp: instruction index
    popped: int = 0           # ret: registers the return's pop writes
    locals: tuple[int, ...] = ()            # switch: the instruction indexes of its jump table
    copy: tuple[int, int] | None = None     # high_saves(): (the bit it writes, the bit it reads)


@dataclass
class Func:
    fn: object
    arm: bool = False
    steps: list[Step] = field(default_factory=list)
    unknown: list[str] = field(default_factory=list)    # why its callers' reads cannot be known
    falls_off: bool = False


# A register the original reads although its callers leave only a remnant there, and the one it means (docs/ORIGINAL_BUGS.md):
# function -> (operands of the instruction, operands the repaired references use)
REPAIRED = {
    "object_presentCollisionData": ("r1, [r4,#oCollisionData_CollisionFlagsAccumulator]",       # bug 25
                                    "r0, [r4,#oCollisionData_CollisionFlagsAccumulator]"),
}


class Program:
    def __init__(self, asm_dirs: list[str] | None = None, scan_root: str | None = None,
                 texts: dict[str, str] | None = None, whole: bool | None = None, frames: bool = False, copies: bool = False) -> None:
        """Parse the functions of ASM_DIRS (default bn6f/asm and bn6f/data). TEXTS (file name -> text) replaces
        the files on disk, for tests; SCAN_ROOT is where address uses are looked for (default bn6f). WHOLE: nothing
        outside the program calls into it but its entry point (_closed(); default: only the game). FRAMES: a push reads only
        what frame_reads() says (for real_inputs(); the callers' reads keep the rule check_reads.py has checked)."""
        self.frames, self.copies = frames, copies       # COPIES: high_saves() too
        self.whole = texts is None if whole is None else whole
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
            if asm_dirs is None:                # the code of the maps (175 functions): each has a loader.s
                maps = sorted(glob.glob(os.path.join(ROOT, "bn6f", "maps", "**", "*.s"), recursive=True))
                self.fns.update(asmparse.parse_files({path: self.file_of(path) for path in maps}))
                for path in maps:
                    self._arm_names(open(path, encoding="utf-8", errors="replace").read())
        self._repair()
        self.scan_root = scan_root or os.path.join(ROOT, "bn6f")
        self.owner: dict[str, str | None] = {}           # label -> its function (None: more than one)
        for name, fn in self.fns.items():
            for lab in fn.labels:
                self.owner[lab] = name if self.owner.get(lab, name) == name else None
        self.funcs: dict[str, Func] = {}
        self.sites: dict[str, list[tuple[str, int, str]]] = {}   # callee -> (caller, index, "call"|"tail")
        self.analysed_lines: set[tuple[str, int]] = set()
        self._build()

    def _repair(self) -> None:
        """Read the instructions that tools/lifter/repairs.txt replaces as the repaired references run them (REPAIRED)."""
        for name, (old, new) in REPAIRED.items():
            for ins in self.fns[name].ins if name in self.fns else ():
                if ins.args == old:
                    ins.args = new

    @staticmethod
    def file_of(path: str) -> str:
        """The name of a source file: its own, or `maps/NAME/loader.s` (the maps' files share their names)."""
        m = re.search(r"(?:^|/)(maps/.+)$", path)
        return m[1] if m else os.path.basename(path)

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
            lead = leading_pushes(fn)
            back: dict[int, set[tuple[str, str, int]]] | None = {} if self.frames else None
            loads = frame_reads(fn, hi_saves(fn), self.equate, back) if self.frames else frame_reads(fn) if lead - saves else None
            copies = high_saves(fn) if self.frames and self.copies and (loads is not None or name in COPIES_R8) else {}
            for i, x in enumerate(ins):
                f.steps.append(self._step(name, fn, i, x, saves))
                f.steps[-1].copy = copies.get(i)
                if x.op == "push" and loads is not None and i not in saves and (self.frames or i in lead):
                    f.steps[-1].reads = mask(loads[i])
                    f.steps[-1].saved = mask(full_reglist(x.args)) & ~mask(loads[i])
                if x.op == "push" and not self.frames and name in SAVED_IN_PIECES:
                    s, b = f.steps[-1], BIT[SAVED_IN_PIECES[name]]
                    s.reads, s.saved = s.reads & ~b, s.saved | s.reads & b
                if back and i in back and loads is not None:
                    f.steps[-1].back = tuple(sorted(back[i]))
                if x.op == "str" and loads is not None and i in loads:
                    f.steps[-1].reads, f.steps[-1].saved = mask(loads[i]), mask(operands(x.args)[:1]) & ~mask(loads[i])
            if self.frames and name in NOT_HANDED:
                for st in f.steps:
                    st.reads &= ~BIT[NOT_HANDED[name]]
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
                    self.sites.setdefault(s.target[0], []).append((name, i, "call" if s.kind == "call" else "tail"))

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
            if prev is not None and prev.op == "pop" and reg in full_reglist(prev.args) and i not in fn.labels.values():
                return Step("ret")        # pop {rN}; bx rN: the popped return address
            return Step("opaque")
        if op == "pop" and "pc" in x.args:
            return Step("ret", popped=mask(full_reglist(x.args)))
        if op == "mov" and x.args.replace(" ", "") == "pc,lr":
            return Step("ret")
        if op == "mov" and operands(x.args)[0] == "pc" or (op == "add" and operands(x.args)[0] == "pc"):
            return Step("opaque")
        if op in ("svc", "swi"):
            num = re.fullmatch(r"#?(0x[0-9a-fA-F]+|\d+)", x.args.split("//")[0].strip())
            return Step("op", reads=mask(SVC_READS.get(int(num[1], 0) if num else -1, ["r0", "r1", "r2", "r3"])))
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
        return Step("op", reads=r | fr, writes=w | fw, kills=kills & ~HI, saved=mask(full_reglist(x.args)) if op == "push" and i in saves else 0)


def falls_through(s: Step) -> bool:
    return s.kind in ("op", "call", "icall", "cjmp", "ctail")


# The one indirect call of these functions takes its address from these tables only (read in bn6f/asm, 2026-12-22):
# _tables_of() follows straight-line code, these have a loop, a branch or a stack slot between the load and the call.
# The value is the literal-pool label (`=NAME` for `ldr rN, =NAME`).
NAMED_TABLES = {
    "RunBattleObjectLogic": (".BattleObjectFunctionJumptableTable_p",),
    "SpawnObjectsFromList": ("SpawnObjectJumptable_p",),
    "FreeAllObjectsOfSpecifiedTypes": ("off_8003618",),
    "scenario_runEffectStateJumptable_80039AA": ("off_80039F4",), "endScenarioEffectMaybe_8003940": ("off_80039F4",),
    "object_dispatchByType_8003AFA": ("off_8003B44",), "endMinigameEffectMaybe_8003a90": ("off_8003B44",),
    "battle_DispatchEnemyAiRoutine_8010DDA": ("off_8010E08",), "battle_dispatchSpawnHelperByKind_8010DF6": ("off_8010E08",),
    "battle_callActorActionHandler_801102A": ("off_8011058",), "battle_runObjectTeardownByNameID": ("off_8011058",),
    "battle_dispatchFlaggedUpdates_801BEE0": ("off_801BF00",), "runFlaggedCallbacks_801BF64": ("off_801BF84",),
    "map_dispatchInternetGroupHook": ("off_8035050",),
    "mapObject_spawnMapObjectsForMap": ("=RealWorldSpawnMapObjectJumptable", "=InternetSpawnMapObjectJumptable"),
    "LoadBGAnimForMapGroup": ("=InternetLoadBGAnimJumptable",),
    "pet_applyStatModsToCurNavi": ("off_81315FC",),
    "checkCollision_8030b6a": ("off_8030C3C",),
    # the table's address stays in a stack slot, a register the handlers keep (the loop reads it again), or r6 + 4n (2026-12-26)
    "TryUpdateEachOWPlayerObject_8003BA2": ("off_8003BF0",), "TryUpdateEachOverworldNPCObject_800461E": ("off_8004678",),
    "TryUpdateEachOverworldMapObject_80048D2": ("off_800492C",),
    "dispatch_801DA48": ("off_801DA68",), "dispatch_801DACC": ("off_801DAEC",),
    "StoreMapScriptsThenRunOnInitMapScript": ("off_803608C",), "RunContinuousMapScript": ("off_803608C",),
    "RunSecondaryContinuousMapScript": ("off_803608C",), "battleObject_runUpdateJumpTable_80895A8": ("off_80895BC",),
    "chatbox_interpreteAndDrawDialogChar": ("off_8040020",), "chatbox_interpreteAndDrawDialogChar_1": ("off_8040120",),
    "RunCutscene": ("=CutsceneCommandJumptable",),
    # the queue at dword_200A490: only sound_8000808 writes it, and each of its callers (QUEUES) puts one of these in r3
    "main_drainPendingRequestQueueAndForwardSoundReq_80007BE": tuple(
        f"off_80008{x}" for x in ("68", "6C", "70", "74", "78", "7C", "80", "84", "88", "8C", "90", "94", "98", "9C")),
    "chatbox_E8_msgbox": ("off_8040FD4",), "sprite_buildOamShadow": ("off_30068E0",),
    "palette_addOrSubtractColor": ("off_3005F1C",), "palette_fadeTowardWhiteOrBlack": ("off_3005FAC",),
    "RunAIAttack": ("off_801BB10",), "ai_beastSpAttackStep": ("off_80EDD48",),       # a stack slot (asm31.s:126576-126610)
}
# The caller of a TABLE_PARAM function takes the table it passes and, after the call, the function it calls next out of two
# tables with the same index (r4 = AIIndex * 4, kept across the call: asm31.s): caller -> (the call, its table of tables, the
# indirect call after it, that one's table). A handler of row k is followed by row k's function only.
PAIRED = {
    "battle_8108F74": (77, "off_8109050", 81, "off_81091D0"),
    "battleObject_runTableDrivenAiTick_80F2354": (18, "off_80F23AC", 22, "off_80F25A0"),
    "playerObject_update_80EA484": (9, "PlayerObjectAIAttackJumptables", 13, "playerObjectUpdateJumptable_80EA93C"),
}
def pointer_tables(text: str, fns: Iterable[str]) -> set[int]:
    """The line numbers of tables of code in TEXT: three `.word`s or more under one label, all of them a function + 1 or a
    small number. A script is never that: a command byte stands before each pointer, and no command takes three."""
    out, block, good = set(), [], False
    for n, raw in enumerate([*text.splitlines(), "end:"], 1):
        line = raw.split("//")[0].split("@")[0].strip()
        if not line or line.startswith(("thumb_func", "thumb_local")):
            continue
        if m := re.match(r"\.?\w+::?\s*", line):
            if good and len(block) >= 3:
                out.update(block)
            block, good, line = [], True, line[m.end():]
            if not line:
                continue
        m = re.fullmatch(r"\.word\s+(\w+?)\s*(\+\s*(?:1|0x1))?", line)
        if m and (m[2] and m[1] in fns or m[1] in ("0", "0x0", "NULL")):
            block.append(n)
        else:
            good = False
    return out


# Unaligned bytes that look like an address in tables of halfwords: byte_80A6620 and byte_80A6676 (asm29.s, PtrTable_80A6050:
# 0x8, 0x12C, 0x78, 0x8, 0x48 and so on; the match starts at the high byte of the 0x12C)
NOT_A_POINTER = {0x080A6623, 0x080A667D}
# Where the address an open indirect call goes to can come from (read in bn6f/asm, 2026-12-26). `rom` is an address in
# bn6f.gba that the source does not spell; it stays possible everywhere.
_AI = re.compile(r"rom$|(?:file|pool|table) (?:asm31|asm32|dat31|asm00_2|asm03_0)\.s$")
# A match by `rom` alone (the ROM holds those four bytes somewhere) or by a table of asm03_0.s (the map loaders, the camera's scroll
# steps) counts for the AI's panel choosers only when the function stands where such choosers do; GameEntryPoint, the interrupt handler
# and the world map's drawing are none (2026-12-29: listed with what each of the 300 candidates is used by).
_AI_WEAK, _AI_FILES = re.compile(r"rom$|table asm03_0\.s$"), {"asm31.s", "asm32.s", "dat31.s", "asm00_2.s", "object.s"}
_LIBS = re.compile(r"(?:file|pool|table) (?:libs|dat37)\.s$")
OPEN_FROM = {
    # the m4a driver's command table: words of dat37.s copied to RAM (sound_copyJumpTable_814E09C) and its own functions
    "m4a_mplay_trackEndJumpStub_814E4CC": _LIBS,
    # `bx r1/r2/r3` stubs, called in libs.s only. The fields they call are STWIWork+0x18, +0x1C (STWI_set_Callback_M/S), eStruct200FE00+0x40,
    # +0x44 (rfu_initREQ, rfu_setCallbackArg, rfu_setMscCallbackArg), *dword_2010CC8 +0, +4, code copied to the stack and the
    # sound driver's: every caller of these setters is in libs.s and loads a literal pool there
    # sub_814E008 ends in `pop {r3}; bx r3`, and SoundMain (21616, 21621) calls that `bx r3` too, for SoundInfo+0x20 and +0x28
    "sub_814E008": _LIBS,
    "rfufunc_tailCallStub_814DA64": _LIBS, "rfu_callFuncByPtr_814DA68": _LIBS, "rfu_dispatchCallFromCallback_814DA6C": _LIBS,
}
# The compiler's `bx rN` veneers of libs.s (GCC's _call_via_r1, r2, r3; the ones for r4 and up follow them, unused): compiled C calls
# through them, so what they call takes its arguments in r0-r3 as every C function does, and nothing from r4-r12 or the flags.
VENEERS = {"rfufunc_tailCallStub_814DA64", "rfu_callFuncByPtr_814DA68", "rfu_dispatchCallFromCallback_814DA6C"}
# The address is an operand of a script command (read in bn6f/asm, 2026-12-26): the interpreter takes the command byte at the script
# cursor as the index of its table, and the handler reads the address at a fixed distance behind that byte. So only an address with
# that byte before it in the ROM is ever called. Scripts run from the ROM; of the 1,455 compressed blocks none has such a word
# for the two script interpreters. Site -> ((the interpreter's table, the handler, the distance) ..., functions that code stores there).
OPERANDS: dict[str, tuple[tuple[tuple[str, str, int], ...], tuple[str, ...]]] = {
    # map_script_cutscene.s:1136-1148 and 5826-5839: `mov r6, #1; bl ReadMapScriptWord` (r7 is the cursor); `bx r4`
    "MapScriptCmd_call_native_function": ((("MapScriptCommandJumptable", "MapScriptCmd_call_native_function", 1),), ()),
    "CutsceneCmd_call_native_with_return_value": ((("CutsceneCommandJumptable", "CutsceneCmd_call_native_with_return_value", 1),), ()),
    # npc.s:2393-2475: the only two writers of oOverworldNPCObject_NativeCallbackPtr, `add r0, r6, #1` or `#5` (r6 is the cursor)
    "npc_runNativeCallback_809ea74": ((("NPCCommandsJumptable", "NPCCommand_init_native_callback", 1),
                                       ("NPCCommandsJumptable", "NPCCommand_init_native_callback_with_args", 5)), ()),
    # eStruct200a6a0 +4 and +8: only Initialize_eStruct200a6a0 (asm00_0.s:5462-5479) stores there, r0 and r1. Its callers: the
    # command (map_script_cutscene.s:6159-6174, operands at 1 and 5) and dat21.s:4622, 4646 with two literal pools
    "event_runArmedCallback_80024AE": ((("CutsceneCommandJumptable", "MapScriptCutsceneCmd_init_eStruct200a6a0", 1),
                                        ("MapScriptCommandJumptable", "MapScriptCutsceneCmd_init_eStruct200a6a0", 1)),
                                       ("chatbox_dispatchTable_804C058",)),
    "run_eStruct200a6a0_Callback_8002484": ((("CutsceneCommandJumptable", "MapScriptCutsceneCmd_init_eStruct200a6a0", 5),
                                             ("MapScriptCommandJumptable", "MapScriptCutsceneCmd_init_eStruct200a6a0", 5)),
                                            ("chatbox_clearEventAndRenderFlag_804C074",)),
    # asm31.s:99515-99620: ExtraVars points to one of the three 0x18-byte records of byte_80E2588 (0x18 * Param1), +0x14 is called
    # asm00_0.s:3643-3656: only SetBGScrollCallbacks stores the two words. Its 18 calls (bn6f/maps/*/loader.s, asm21.s:33, 69) load them
    # at +0 and +4 of a 16-byte record of the table in r7; these are all records of the 16 tables
    "CallBGScrollCallback0": ((), ("nullsub_39",)),
    "CallBGScrollCallback1": ((), ("nullsub_35", "nullsub_36", "nullsub_39", *(f"BGScrollCB_{x}Scroll" for x in (
        "BG1Diagonal3to2", "BG1Down", "BG1FastLeft", "BG1SlowRight", "BG1Up", "BG3Diagonal3to2", "BG3Down", "BG3FastLeft", "BG3SlowRight", "BG3Up")))),
    # libs.s:21639-21668, 21878, 22025-22051: SoundMain jumps into the mixer's IWRAM copy (m4aSoundInit copies SoundMainRAM), that to its
    # ARM parts and back. umul3232H32 (21556): the ARM code behind it
    "SoundMain": ((), ("SoundMainRAM",)), "SoundMainRAM": ((), ("sound_eeMixEcho",)), "sub_814DCE8": ((), ("sub_814DE20",)),
    "umul3232H32": ((), ()),
    # asm03_0.s:23150-23196: only initMapTilesState_803037c stores MapTilesState's three callbacks, one column each of the triples behind
    # realWorldMapCallbackTable and internetMapCallbackTable; all of them have the same three functions. The draw functions
    # (23680-23890) call +0x18, and +0x20 when the camera moved by five cells or more
    "decompAndCopyMapTiles_8030472": ((), ("redrawBGTileIdsWindowCellByCell_8030808",)),
    "redrawBGTileIdsWindowCellByCell_8030808": ((), ("setBGTileIdsBlocks1And2_8030628",)),
    **{f"drawBGTileMap{x}": ((), ("setBGTileIdsBlocks1And2_8030628", "redrawBGTileMapWholeWindow_803086C")) for x in (
        "LeftColumns_803066E", "RightColumns_80306C8", "TopRows_8030722", "BottomRows_803077C")},
    # asm03_1_1.s:8945-8953: t1_setMainState1cWithArg stores its r0; its three callers load this address
    "t1_screenFadeBlankAndDispatch": ((), ("game_resetStateAndSetMode_8039570",)),
    # asm00_0.s:469-511: two literal pools; chatbox.s:8799: the word at byte_8043898
    "sound_8000822": ((), ("sound_tickAllMusicPlayers_814EA58", "m4a_SongNumStart")),
    "chatbox_80436E8": ((), ("chatbox_renderLineSubtitleGfx_03007038",)),
    "battle_panelTrailStepUpdate": ((), ("object_crackPanelDup1", "object_breakPanel_dup3", "object_panel_setPoison")),
}
# The functions that the cutscene command 0x4B calls and that read a register they did not get: function -> (the register, the command
# before it in its script as (command byte, length), or the function that command 0x4B calls there). RunCutscene (map_script_cutscene.s:
# 6816-6902) runs the commands of a script one after the other, so the register is what that command left; _behind() checks the bytes
# in the ROM, and that nothing else points at the command. The rows go back to a command that writes the register on every path, or
# to the start of the script (STARTS_SCRIPT). Each is (length of that command, its handler or the function that command 0x4B calls);
# a jump to the command after it has the distance of its destination from its command byte, negative.
# Another way into a command is the start of a frame (the callers of RunCutscene: always counted) and the script in the slot
# before: r1 is loaded between two slots; the scripts of the r2 and r3 rows run in the first slot (asm03_1_0.s:2422 and asm37_1.s:1458 start
# them, no cs_spawn_cutscene_process names one).
_PAUSE, _NOP, _DECOMP = (3, "CutsceneCmd_pause"), (1, "CutsceneCmd_nop_80377d0"), (5, "CutsceneCmd_decomp_text_archive")
_LOCK, _FLAG = (2, "CutsceneCmd_ow_player_sprite_special"), (4, "MapScriptCutsceneCmd_set_event_flag")
_NAVI_SELECT = ((5, "petNaviSelectDialogStep"), (5, "pet_runEffect0AndChatbox30"), (4, "CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac"),
                _FLAG, _NOP, _LOCK)             # asm28_0.s:5094-5100, from byte_809CAD8
_IF_VAR, _TO = "CutsceneCmd_jump_if_var_equal", -3
CUTSCENE_BEHIND: dict[str, tuple[str, tuple[tuple[int, str], ...]]] = {
    "camera_loadMapCameraPos": ("r1", (_PAUSE,)),
    "camera_runScriptedMove": ("r1", ((3, "MapScriptCutsceneCmd_do_pet_effect"),)),
    "camera_snapToIndexedTarget": ("r1", (_DECOMP, _FLAG)),
    "mysteryData_gatherForNavi": ("r1", (_DECOMP, (1, "CutsceneCmd_wait_screen_fade"), (4, "MapScriptCutsceneCmd_set_screen_fade"))),
    "battleObject_runUpdateJumpTable_80895A8": ("r2 r3", (_PAUSE, _DECOMP, _NOP, _LOCK)),       # asm23.s:791
    "battle_waitLink": ("r2", ((_TO, _IF_VAR), *_NAVI_SELECT)),
    "pet_confirmNaviSelect": ("r2", ((_TO, _IF_VAR), _PAUSE, (5, "battle_waitLink"), (_TO, _IF_VAR), *_NAVI_SELECT)),
    "battle_pollLinkStateThenRunScript31_809CD60": ("r2", ((5, "chatbox_runScript1F_809CDC4"), (-4, "MapScriptCutsceneCmd_jump_if_flag_set"),
                                                           (7, _IF_VAR), (7, _IF_VAR), *_NAVI_SELECT)),
}
STARTS_SCRIPT = {n for n, (reg, _) in CUTSCENE_BEHIND.items() if "r2" in reg}
# AIAttackVars.PanelChooseCallback (r7 + 0x28, also ScratchVar): the attack code of asm31.s, asm32.s, dat31.s, asm00_2.s and
# asm03_0.s stores it, out of its literal pools and tables
AI_CALLBACK = re.compile(r"ldr r\d, \[r7, ?#(?:oAIAttackVars_PanelChooseCallback|oAIAttackVars_ScratchVar|0x28)\]")
# sound_8000808 (asm00_0.s) stores r0-r3 as one entry of the queue that main_drainPendingRequestQueue... calls later: r3(r0, r1, r2).
# So its call reads r3 and what the function in r3 reads of r0-r2; the rest of the entry is a leftover that nobody looks at.
# A copy there is still a store the function test compares: with KEEP_QUEUE_COPIES=1 (tools/dead_results.py) it counts as a read
QUEUES = {"sound_8000808": ("r3", ("r0", "r1", "r2"))}
# A call of a stub that only does `bx rN`, where the caller loads rN from one field: caller -> (the stub, rN, what the field holds).
# libs.s:22887-22909 (its one call of the stub): SoundInfo+0x2c, written by soundInit (24241) and by the CGB sound's setup (24045) only
STUB_CALLS = {"sound_stopAllChannelsInBank_814E4DC": ("m4a_mplay_trackEndJumpStub_814E4CC", "r3", ("nullsub_23", "soundStartChannel_814F44C"))}
# These jump through a table their caller gives them in this register (read in bn6f/asm/asm00_2.s, 2026-12-26): each starts
# with `str r0, [sp]` below its saved registers and loads it back with `ldr rN, [sp]` right before the indirect call, or
# before the call that hands it on; nothing else is stored in that slot.
TABLE_PARAM = {
    "battleObject_runCurActionState_801B878": "r0", "battleObject_dispatchActionHandler_801B394": "r0",
    "battleObject_tickStateAndDispatchAction_801B4D4": "r0", "object_updateAction": "r0", "battle_updateObjectHitsAndAction_801B750": "r0",
    "ai_eventuallyRunsAIAttack_801AF44": "r0", "battle_801B1C4": "r0",
    "RunAIAttack": "r0",                    # lines 1-13: the caller's table in r0, or AIAttackJumptable (NAMED_TABLES)
    "indexByActorTypeAndAIIdxThenDispatch_800F420": "r0",       # `ldr r2, [r0,r1]; ldr r0, [r2,r1]; bx r0`
}
# Their `push {r0-r3}` only saves r3, although the `pop {r0-r3}` stands in a tail they share (map_script_cutscene.s, read 2026-12-26:
# CutsceneCamera_InitializeSmoothAutoScroll, _UpdateSmoothAutoScroll, _DoneSmoothAutoScroll): behind each pop they push r3 again or
# return, no instruction uses it before writing it, and SetCameraXYZ does not read it.
SAVED_IN_PIECES = dict.fromkeys(("CutsceneCameraCmd_smooth_auto_scroll_to_pos", "CutsceneCameraCmd_smooth_auto_scroll_cmd_80372ec",
                                 "CutsceneCameraCmd_smooth_auto_scroll_to_soul_weapons_cursor",
                                 "CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player"), "r3")
# Functions that return to their caller although the stack walk cannot count their pushes (read in bn6f/asm, 2026-12-26):
BALANCED = {
    "getMapCellTileIds_80305E4",    # asm03_0.s, loc_8030608: `push {r2}` in a loop with r4 = 8, 4 (two rounds), then `pop {r0,r1}`
    "eBgCounterBuildHexTileIds", "eBgCounterDrawStep",      # asm00_2.s: `mov r7, lr` ... `mov pc, r7` leaves 6 words on the stack
                                        # for its one caller, eBgCounterDrawStep, whose next instructions take them off
    "minigame_setCountdown_80931FA",    # dat26.s: entered at minigameCountdownExpired_80931FE too, code as `.word 0x46F78B28`:
                                        # `ldrh r0, [r5,#0x18]; mov pc, lr`
}
# What a BIOS call reads (GBATEK): Div, Sqrt, ArcTan2, CpuSet, CpuFastSet, LZ77UnComp (WRAM, VRAM). Others: r0-r3.
SVC_READS = {6: ["r0", "r1"], 8: ["r0"], 0xa: ["r0", "r1"], 0xb: ["r0", "r1", "r2"], 0xc: ["r0", "r1", "r2"],
             0x11: ["r0", "r1"], 0x12: ["r0", "r1"]}
# These give the BIOS fill the address of the word (0, or the r2 they moved to r3) they push below their saved r0-r3, and read nothing else of
# their frame: `push {r0-r3,lr}` only saves (bn6f/asm: their `mov r0, sp` follows `sub sp, #4; str r0, [sp]`).
FRAME_WORD_ONLY = {"ZeroFillByWord", "ZeroFillByEightWords", "ZeroFillByHalfword", "WordFill", "HalfwordFill"}


def prologue_saves(fn) -> set[int]:
    """Indexes of the pushes that only save registers for the epilogue: the leading pushes (with hi-register moves
    and stack allocation between them) of a function whose pops all belong to an epilogue (a straight run of pops,
    hi-register moves and stack frees that ends in a return) and that never reads its own stack frame."""
    ins = fn.ins
    if fn.name in FRAME_WORD_ONLY and ins and ins[0].op == "push":
        return {0}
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
            elif not ((y.op == "mov" and is_hi(ops[0]) and ops[0] != "pc") or (y.op in ("add", "sub") and ops[0] == "sp")):
                break
            j += 1
        end = ins[j] if j < len(ins) else None
        if end is None or not ((end.op == "pop" and "pc" in end.args) or
                               (end.op == "bx" and end.args.split()[0] in popped | {"lr"}) or
                               (end.op == "mov" and end.args.replace(" ", "") == "pc,lr")):
            return set()
    return leading_pushes(fn)


def leading_pushes(fn) -> set[int]:
    """The pushes FN starts with, with only hi-register moves and stack allocation between them."""
    out = set()
    for i, x in enumerate(fn.ins):
        ops = operands(x.args)
        if x.op == "push":
            out.add(i)
        elif (x.op == "mov" and len(ops) > 1 and is_hi(ops[1])) or (x.op in ("add", "sub") and ops[0] == "sp"):
            continue
        else:
            break
    return out


def high_saves(fn) -> dict[int, tuple[int, int]]:
    """`mov r2, r9` -> (the bit of r2, the bit of r9), for a function that copies high registers to low ones to push them and
    puts each back from the same low register: the copy reads r9 only if something reads r2 (Analysis._copy_needed())."""
    copies = {i: operands(x.args) for i, x in enumerate(fn.ins) if x.op == "mov" and len(operands(x.args)) == 2
              and is_hi(operands(x.args)[1]) and operands(x.args)[1] in BIT and operands(x.args)[0] in LOW_REGS}
    pushed: dict[int, tuple[str, str]] = {}         # the ones a push saves right behind them, before the function's first label
    for i, (lo, hi) in copies.items():
        j = next((j for j in range(i + 1, len(fn.ins)) if fn.ins[j].op == "push"), None)
        if j is not None and lo in full_reglist(fn.ins[j].args) and not any(i < k <= j for k in fn.labels.values()):
            pushed[i] = (lo, hi)
    back = [operands(x.args) for i, x in enumerate(fn.ins) if x.op == "mov" and len(operands(x.args)) == 2 and i and is_hi(operands(x.args)[0])
            and (fn.ins[i - 1].op == "pop" or fn.ins[i - 1].op == "mov" and is_hi(operands(fn.ins[i - 1].args)[0]))]
    for i, (lo, hi) in pushed.items():
        if any(src == lo and dst != hi for dst, src in back):
            del copies[i]
    return {i: (BIT[lo], BIT[hi]) for i, (lo, hi) in copies.items()}


# `mov r3, r8; push {r0}` at the start of object_updateCollisionPanels_300777C (asm38.s): r8 stays in r3, which it writes on every path
# but one (a region whose panel list is empty). So it, and the function that ends with its call, read r8 only for a caller that reads r3.
# Its other path (region flag 0x80) has `mov r1, r8` as the row for _object_updatePanelParameters although nothing on that path sets r8:
# the row is 0 or the CollisionData pointer that the call before left there (r8 in all 48 captured calls, build-snapshots/NAME, 2026-12-29),
# no panel, and _object_getPanelDataOffset gives 0 for it, so the call does nothing whatever r8 is.
COPIES_R8 = {"object_updateCollisionPanels_300777C", "object_presentCollisionData"}


def back_to(ins, i: int, reg: str, hi: str) -> bool:
    """The `pop` at I puts a saved HI back: `mov HI, REG` follows it, and REG is not used for anything else before it is
    written again or the code leaves the straight line (then it is what the caller finds in REG: a result, not a use)."""
    done = False
    for y in ins[i + 1:]:
        if y.op == "mov" and operands(y.args)[:2] == [hi, reg]:
            done = True
            continue
        if y.op == "push" or y.op == "bl":
            return False
        if y.op.startswith("b") or y.op == "pop":
            return done
        r, w = reg_effect(y)
        if r & BIT.get(reg, 0):
            return False
        if w & BIT.get(reg, 0):
            return done
    return False


def frame_reads(fn, copies: dict[tuple[int, str], str] | None = None, equate=None,
                back: dict | None = None) -> dict[int, list[str]] | None:
    """Push -> the registers whose saved value FN itself loads again (`ldr r0, [sp,#4]`, a pop that is not the epilogue's
    or goes to another register), by a walk over its paths that keeps what each stack slot holds: `push {r0-r7,lr}` of a
    function that keeps its arguments in the frame reads r0-r3 and only saves r4-r7. None when the frame cannot be
    followed (two depths meet, it leaves with a frame). COPIES: (push, rLow) -> the high register whose copy rLow is; a pop
    that puts it back there (back_to()) is no read. EQUATE: Program.equate() (`[sp,#stack_ctx]`); with it (real_inputs(),
    2026-12-29) the walk also follows two things it gives up on otherwise:
      - `mov r1, sp` / `add r1, sp, #n`: a pointer to locals (`sub sp`) reads locals, no saved register behind them; one to
        pushed registers reads every register of that push from there on (`push {r0-r3}; mov r0, sp`: a struct of arguments);
      - BACK gets what a slot is loaded into and where (`push {r4-r7}; bl f; pop {r4-r7}`): the slot's register counts as read only
        when the loaded one is used after that (_liveness()). A `str rN, [sp,#n]` is a slot too, unless a frame address is taken;
      - `mov pc, rN` with a frame: a jump table into the function's own labels, each of them reached with the same frame."""
    ins = fn.ins
    out: dict[int, set[str]] = {i: set() for i, x in enumerate(ins) if x.op == "push"}
    stores = back is not None and not any(x.op != "push" and x.op != "pop" and "[sp" not in x.args.replace(" ", "") and
                                          re.search(r"\bsp\b", x.args) and operands(x.args)[0] != "sp" for x in ins)
    if stores:
        out |= {i: set() for i, x in enumerate(ins) if x.op == "str" and "[sp" in x.args.replace(" ", "")}
    epilogue: set[int] = set()
    for i in range(len(ins)):
        j = i
        while j < len(ins) and (ins[j].op == "pop" and "pc" not in ins[j].args or
                                ins[j].op == "mov" and is_hi(operands(ins[j].args)[0]) and operands(ins[j].args)[0] != "pc" or
                                ins[j].op in ("add", "sub") and operands(ins[j].args)[0] == "sp"):
            j += 1
        if j < len(ins) and (ins[j].op == "pop" and "pc" in ins[j].args or ins[j].op == "bx" or
                             ins[j].op == "mov" and ins[j].args.replace(" ", "") == "pc,lr"):
            epilogue |= set(range(i, j + 1))
    depth: dict[int, int] = {}
    seen: set[tuple] = set()
    todo: list[tuple[int, tuple]] = [(0, ())]
    while todo:
        i, st = todo.pop()
        if i >= len(ins):
            if st:
                return None
            continue
        if (i, st) in seen:
            continue
        if depth.setdefault(i, len(st)) != len(st) or len(seen) > 20000:
            return None
        seen.add((i, st))
        x = ins[i]
        a = x.args.split("//")[0].replace(" ", "")
        ops = operands(x.args)
        if equate and "sp" in a:
            a = re.sub(r"(?<=#)[A-Za-z_]\w*", lambda m: equate(m[0]), a)
        if x.op == "push":
            st = tuple((i, r) for r in full_reglist(x.args)) + st          # (the lowest register at the lowest address)
        elif x.op == "pop":
            regs = full_reglist(x.args)
            if len(regs) > len(st):
                return None
            for r, slot in zip(regs, st):
                if slot and slot in (copies or {}) and back_to(ins, i, r, copies[slot]):
                    continue
                if slot and slot[1] not in ("lr", r if i in epilogue else ""):
                    if back is None or r == "pc":
                        out[slot[0]].add(slot[1])
                    else:
                        back.setdefault(slot[0], set()).add((slot[1], r, i))
            st = st[len(regs):]
            if "pc" in regs:
                continue
        elif x.op in ("add", "sub") and ops and ops[0] == "sp":
            n = re.fullmatch(r"sp,(?:sp,)?#(-?)(0x[0-9a-fA-F]+|\d+)", a)
            if not n or int(n[2], 0) % 4:
                return None
            k = int(n[2], 0) // 4 * (-1 if (x.op == "sub") != bool(n[1]) else 1)
            if k > len(st):
                return None
            st = st[k:] if k >= 0 else (None,) * -k + st
        elif "[sp" in a:
            n = re.search(r"\[sp(?:,#(0x[0-9a-fA-F]+|\d+))?\]", a)
            at = int(n[1] or "0", 0) // 4 if n else 0
            if equate and n and at >= len(st) and x.op.startswith("ld"):     # the caller's frame: an argument it passed there
                at = -1
            elif equate and n and at < len(st) and x.op in ("ldrb", "ldrh", "strb", "strh"):
                if x.op.startswith("ld") and st[at]:
                    out[st[at][0]].add(st[at][1])
                elif x.op.startswith("st"):
                    st = st[:at] + (None,) + st[at + 1:]
                at = -1
            elif not n or at >= len(st) or x.op not in ("ldr", "str"):
                return None
            if at < 0:
                todo.append((i + 1, st))
                continue
            if x.op == "ldr" and st[at]:
                if back is None or st[at][1] == "lr":
                    out[st[at][0]].add(st[at][1])
                else:
                    back.setdefault(st[at][0], set()).add((st[at][1], ops[0], i))
            elif x.op == "str":
                st = st[:at] + ((i, ops[0]) if stores else None,) + st[at + 1:]
        elif re.search(r"\bsp\b", a):
            n = re.fullmatch(r"r[0-7],sp(?:,#(0x[0-9a-fA-F]+|\d+))?", a)
            at = int(n[1] or "0", 0) // 4 if n else 0
            if not equate or not n or x.op not in ("mov", "add") or at >= len(st):
                return None
            if st[at]:
                for slot in st[at:]:
                    if slot and slot[0] == st[at][0] and slot[1] != "lr":
                        out[slot[0]].add(slot[1])
        if x.op == "b" or x.op in asmparse.COND:
            to = a.split("/")[0]
            if to in fn.labels:
                todo.append((fn.labels[to], st))
            elif st:
                return None
            if x.op == "b":
                continue
        elif x.op == "bl" and a in fn.labels and a != fn.name:
            return None
        elif x.op == "bx" and not (i and ins[i - 1].op == "mov" and ins[i - 1].args.replace(" ", "") == "lr,pc"):
            if st:
                return None
            continue
        elif x.op == "mov" and ops[0] == "pc" and equate and st and a != "pc,lr":
            reached = {j for j, _ in seen}
            todo += [(j, st) for j in fn.labels.values() if j < len(ins) and j not in reached and j not in {k for k, _ in todo}]
            continue
        elif x.op == "mov" and ops[0] == "pc":
            if st or a != "pc,lr":
                return None
            continue
        todo.append((i + 1, st))
    return {i: sorted(r) for i, r in out.items()}


# Compiled functions that work with whatever a high register happens to hold, on a path that no caller takes:
# AgbRFU_checkID returns a local it never set (r6) when its count is 0; its callers pass 8 or 30.
# rfu_STC_setSendData_org sets its frame-format pointer (r9) when the link's parentChild byte is 1 or 0 and returns
# before that when it is 0xFF (cmp r1, #0xff / loc_814AC82); the library stores no fourth value.
NOT_HANDED = {"AgbRFU_checkID": "r6", "rfu_STC_setSendData_org": "r9"}


def hi_saves(fn) -> dict[tuple[int, str], str]:
    """(push, rLow) -> rHi for the pushes that save a high register (2026-12-29): `mov r4, r8; push {r4}`, with no label or
    use of rLow between."""
    ins, out = fn.ins, {}
    entries = set(fn.labels.values())
    for i, x in enumerate(ins):
        ops = operands(x.args)
        if x.op != "mov" or len(ops) < 2 or ops[1] not in ("r8", "r9", "r11", "r12") or is_hi(ops[0]):
            continue
        lo, at = ops[0], i + 1
        while at < len(ins) and at not in entries and (ins[at].op in ("add", "sub") and operands(ins[at].args)[0] == "sp" or
                                                       ins[at].op == "mov" and lo not in operands(ins[at].args) or
                                                       ins[at].op == "push" and lo not in full_reglist(ins[at].args)):
            at += 1
        if at < len(ins) and at not in entries and ins[at].op == "push" and lo in full_reglist(ins[at].args):
            out[at, lo] = ops[1]
    return out


# bn6f's names for pictures, samples and LZ77 blocks: what the PPU, the mixer and the decompressor read, no pointers to code
BLOB = re.compile(r"(?i)comp_|comp\w*(?:sprite|text|tiles|tilemap|mapdata)|musicWave|\w*(?:tileset|tilemap)|battleSprite|npcSprite|"
                  r"sprite_8|mapCoordEventData|\w+MapDataBlob|palAnimFrame|battleEffectPartGfx")
# _walk_stack()'s reasons that say a piece of code cannot be entered by a call
POPS = re.compile(r"pops more|returns (?:through|with)|frees more|stores into its caller|falls off")


DATA = re.compile(r"^\s*\.(?:word|4byte|int|long|byte|hword|2byte|short|ascii|asciz|string|incbin|space|fill|zero|skip)\b")
# a local label without a colon on its own line
COLONLESS = re.compile(r"\s*(?!\.(?:word|4byte|int|long))(?:\.\w+|(?:loc|if)_[0-9A-F]{7})\s*")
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
            m = re.match(r"^(\.?\w+)::?\s*(.*)$", line) or re.match(r"^(\.\w+)()$", line)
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
        self.ientries: dict[tuple[str, int], tuple[tuple[str, int], ...]] = {}      # the same with where each function is entered
        self.isites: dict[str, list[tuple[str, int]]] = {}           # a table function -> the calls that reach it
        self.inner: dict[str, set[int]] = {}      # function -> the instructions whose label's address is taken
        self.direct: list[tuple[str, int, str]] = []                 # the calls through a literal pool, made plain
        self._operands: dict[str, list[tuple[int, int]]] = {}        # _commands()
        self.open_in = ALL                        # what a function reached by an address nobody traced may read
        self._entry_ok: dict[tuple[str, int], bool] = {}
        self.open_of: dict[str, int] = {}         # the same for the calls OPEN_FROM knows more about, by their function
        self.open_sites: list[tuple[str, int]] = []                  # the calls that may reach one
        self._entered: set[tuple[str, int]] | None = None            # instructions entered from outside their function
        self.arm_live = 0                         # what the ARM code among them reads after its calls (ARM_CALLS)
        self.lr_in_r12: set[tuple[str, int]] = set()                 # `bx r12` that returns (_followed())
        self.shared: set[tuple[str, int]] = set()        # tail calls that take their frame along: walked together
        self.plain: set[tuple[str, int]] = set()         # tail calls with no frame: their target is entered like a call
        self.dead: set[str] = set()                      # functions nothing calls (_never_run())
        # a table function -> the calls it returns through when its table came from there: (the indirect call, the calls that
        # hand the table on ...). Its callers are not all callers of the function that makes the indirect call.
        self.chains: dict[str, set[tuple[tuple[str, int], ...]]] = {}
        self.rows: dict[tuple[str, tuple[str, int]], set[tuple[int, tuple[str, int]]]] = {}  # (function, call) -> PAIRED's next calls
        self.queued: dict[tuple[str, int], tuple[str, ...]] = {}     # a call that queues a call -> the function queued (QUEUES)
        self._direct()
        self._address_taken()
        self._rom_pointers()
        if prog.texts is not None:
            self._inputs()              # _tables() asks what a callee reads; the lifted headers say it for the game
        self._tables()
        self._closed()
        self._must_kill()
        self._unwinding()
        self._more_kills()
        self._inputs()
        self._passes()
        self._callers()

    # functions whose address is used other than by a direct branch
    def _address_taken(self) -> None:
        p = self.p
        self.taken: dict[str, str] = {}
        # (function, entry index) -> where that address is: `pool FILE` (a word that `ldr rN, label` loads), `table FILE`
        # (pointer_tables()), `file FILE` (any other word), `macro NAME`, `rom`, `even`
        self.uses: dict[tuple[str, int], set[str]] = {}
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
        label_def = re.compile(r"^\s*(\.?\w+)::?")
        directive = re.compile(r"^\s*(?:thumb|arm)_(?:func|local)_(?:start|end)\b|^\s*\.(?:global|globl|thumb_func|func|endfunc|size|type)\b")
        token = re.compile(r"(?<![\w.$\\])[A-Za-z_.][\w.$]*")
        for path, text in files:
            base = p.file_of(path)
            in_comment = False
            tables = pointer_tables(text, p.fns)
            loaded, under = set(re.findall(r"(?m)^\s*ldr\s+r\d+\s*,\s*(\.?\w+)", text)), ""
            for n, raw in enumerate(text.splitlines(), 1):
                if in_comment or "/*" in raw:
                    raw, in_comment = asmparse.strip_block_comments(raw, in_comment)
                line = raw.split("//")[0].split("@")[0]
                if line.strip():
                    under, pool = "", under in loaded
                    if m := label_def.match(line):
                        under, pool = m[1], m[1] in loaded
                if not line.strip() or directive.match(line) or re.match(r"^\s*\.macro\b", line):
                    continue
                m = label_def.match(line)
                if m:
                    line = line[m.end():]
                if (base, n) in p.analysed_lines:
                    continue
                if COLONLESS.fullmatch(line):
                    continue        # a colon-less local label on its own line
                op = line.split(None, 1)[0].lower() if line.strip() else ""
                use = f"pool {base}" if pool and op.startswith(".") and "," not in line or op == "ldr" else \
                    f"table {base}" if n in tables else f"file {base}" if op.startswith(".") or op in KNOWN or op in asmparse.COND or op in ("b", "bl") else f"macro {op}"
                for t in token.findall(line):
                    if t in data and t not in p.fns:
                        continue            # a literal pool or table label inside a function
                    owner = t if t in p.fns else p.owner.get(t)
                    if owner:
                        # a label inside Thumb code without `+ 1` in a `.word` or a script: its even address, which no `bx` can enter
                        odd = owner == t or owner in p.arm or not (op == ".word" or use.startswith("macro")) or re.search(rf"\b{re.escape(t)}\s*\+\s*(?:1|0x1)\b", line)
                        self.uses.setdefault((owner, 0 if owner == t else p.fns[owner].labels[t]), set()).add(use if odd else "even")
                    if owner and owner != t:
                        self.inner.setdefault(owner, set()).add(p.fns[owner].labels[t])
                    if owner and owner not in self.taken:
                        self.taken[owner] = f"its address is used at {base}:{n}"

    def _rom_pointers(self) -> None:
        """Functions whose address (with the Thumb bit; an even one only at an aligned offset) appears anywhere in
        bn6f.gba: a pointer in data the source does not spell as a symbol (.incbin, numbers, packed script bytes).
        Chance matches do not count (2026-12-26): bytes inside pictures, samples and compressed blocks (BLOB), an unaligned match
        inside Thumb code (`code`: a literal pool is aligned) or in a table of halfwords (NOT_A_POINTER),
        the even address of Thumb code once every `mov pc, rN` is a switch read from its table (`bx` to it would be ARM),
        and a label inside a function that nobody can call, because the code there pops a frame it did not push."""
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
        self._switches = False
        self._counts: dict[str, int] = {}
        self._words: dict[tuple[str, int], list[int]] = {}   # the same function and index -> where in the ROM
        self._hits: dict[tuple[str, int], int] = {}          # (function, entry index) -> how often the ROM has that address
        odd: dict[int, str] = {}
        even: dict[int, str] = {}
        labels: dict[int, int] = {}
        data = self.data
        switches = self._switches = all(f.steps[i].kind != "opaque" or x.op == "bx" for f in p.funcs.values() if not f.arm
                       for i, x in enumerate(f.fn.ins) if x.op == "bx" or x.op in ("mov", "add") and re.match(r"pc\s*,", x.args))
        blobs: list[tuple[int, bool]] = []
        for line in out.splitlines():
            f = line.split()
            if len(f) < 8 or f[3] not in ("FUNC", "NOTYPE"):
                continue
            name = f[7]
            if f[1].startswith("08") and not name.startswith("$"):
                blobs.append((int(f[1], 16) & ~1, bool(BLOB.match(name))))
            if name in data and name not in p.fns:
                continue
            owner = name if name in p.fns else p.owner.get(name)
            if not owner:
                continue
            addr = int(f[1], 16) & ~1
            if owner not in p.arm:
                odd[addr | 1] = owner
            if owner in p.arm or not switches:
                even[addr] = owner
            if owner != name:
                labels[addr] = p.fns[owner].labels[name]
        with open(os.path.join(bn6f, "bn6f.gba"), "rb") as fh:
            rom = fh.read()
        self._rom, self._odd, self._label_at = rom, odd, labels
        self._at = {f[7]: int(f[1], 16) & ~1 for f in map(str.split, out.splitlines()) if len(f) >= 8 and f[1].strip("0123456789abcdef") == ""}
        # addresses inside the instructions of a function whose lines are all instructions (each at least two bytes long)
        code = {a for n, f in p.fns.items() if n in self._at and n not in p.arm and all(
                    x.op in KNOWN or x.op in asmparse.COND or x.op in ("b", "bl", "bx", "push", "pop") for x in f.ins)
                for a in range(self._at[n], self._at[n] + 2 * len(f.ins))}
        blobs.sort()
        starts = [a for a, _ in blobs]
        callable_at: dict[int, bool] = {}
        for top in (0x02, 0x03, 0x08):
            pos = rom.find(bytes([top]), 3)
            while pos >= 0:
                off = pos - 3
                v = int.from_bytes(rom[off:pos + 1], "little")
                owner = odd.get(v) if v & 1 else (even.get(v) if off % 4 == 0 else None)
                if owner and (k := bisect.bisect_right(starts, 0x08000000 + off)) and blobs[k - 1][1]:
                    owner = None
                if off % 4 and (0x08000000 + off in code or 0x08000000 + off in NOT_A_POINTER):
                    owner = None
                if owner and v & ~1 in labels and v & 1:
                    if v not in callable_at:
                        callable_at[v] = not POPS.match(self._walk_stack(p.funcs[owner], labels[v & ~1]))
                    owner = owner if callable_at[v] else None
                if owner:
                    self._counts[owner] = self._counts.get(owner, 0) + 1
                    at = (owner, labels.get(v & ~1, 0))
                    self._hits[at] = self._hits.get(at, 0) + 1
                    self._words.setdefault(at, []).append(off)
                    if v & ~1 in labels:
                        self.inner.setdefault(owner, set()).add(labels[v & ~1])
                if owner and owner not in self.taken:
                    self.taken[owner] = f"its address is in bn6f.gba at offset {off:#x}"
                pos = rom.find(bytes([top]), pos + 1)

    def _rom_table(self, label: str, named: set[int]) -> set[tuple[str, int]]:
        """What the ROM has at the table LABEL up to the next address of NAMED: (function, entry index), the index not 0 for
        a label inside a function. The source can end a table early: the rest is spelled as instructions, or has a label
        nobody names."""
        fs: set[tuple[str, int]] = set()
        at = getattr(self, "_at", {}).get(label)
        if at is None or not 0x08000000 <= at < 0x08000000 + len(self._rom) or label in self.p.fns:
            return fs
        while True:
            v = int.from_bytes(self._rom[at - 0x08000000:at - 0x08000000 + 4], "little")
            if v and v not in self._odd:
                return fs
            if v:
                fs.add((self._odd[v], self._label_at.get(v & ~1, 0)))
            at += 4
            if at in named:
                return fs

    def _direct(self) -> None:
        """`ldr r1, =F; ...; mov lr, pc; bx r1` with F in the function's own literal pool is a plain call of F (a jump
        without the `mov lr, pc`): the step becomes one, with F among its known call sites (2026-12-22). F's address stays
        taken: another reader of the pool word may keep it."""
        p = self.p
        if not p.whole:
            return
        words: dict[tuple[str, str], list[str]] = {}         # (file, label) -> its words: `.pool` is a name many files use
        files = list(p.texts.items()) if p.texts is not None else [
            (p.file_of(f), open(f, encoding="utf-8", errors="replace").read()) for f in glob.glob(os.path.join(p.scan_root, "**", "*.s"), recursive=True)
            if os.path.relpath(f, p.scan_root).split(os.sep)[0] in ("asm", "data", "maps")]
        for file, text in files:
            lab, seen = "", collections.Counter()
            for raw in text.splitlines():
                line = raw.split("//")[0].split("@")[0]
                if m := re.match(r"^\s*(\.?\w+)::?", line):
                    lab, line = m[1], line[m.end():]
                    seen[lab] += 1
                    if seen[lab] > 1:
                        words[file, lab] = [""]             # twice in one file: not followed
                if d := re.match(r"^\s*\.(?:word|4byte|int|long)\b(.*)", line):
                    words.setdefault((file, lab), []).append(d[1].strip())
                elif line.strip() and (file, lab) in words:
                    lab = ""
        for n, f in p.funcs.items():
            if f.arm:
                continue
            for i, s in enumerate(f.steps):
                if i < len(f.fn.ins) and s.kind == "opaque":
                    self._followed(n, i, words)
                    s = f.steps[i]
                if i >= len(f.fn.ins) or not (s.kind == "icall" or s.kind == "opaque" and f.fn.ins[i].op == "bx"):
                    continue
                reg = f.fn.ins[i].args.split()[0].rstrip(",")
                for j in range(i - 1, max(-1, i - 14), -1):
                    x = f.fn.ins[j]
                    if f.steps[j].kind != "op" or any(k == j + 1 for k in f.fn.labels.values()):
                        break                       # another path may join after the load
                    if not f.steps[j].writes & mask([reg]):
                        continue
                    m = re.fullmatch(r"\s*r\d+\s*,\s*(?:=\s*)?([A-Za-z_.][\w.$]*)(?:\s*\+\s*(?:1|0x1))?\s*", x.args) if x.op == "ldr" else None
                    if not m:
                        break
                    w = re.match(r"([A-Za-z_]\w*)\s*(?:\+\s*(?:1|0x1))?$", m[1] if "=" in x.args else (words.get((x.file, m[1])) or [""])[0])
                    if w and w[1] in p.funcs:
                        kind = "call" if s.kind == "icall" else "tail"
                        f.steps[i] = Step(kind, target=(w[1], 0))
                        p.sites.setdefault(w[1], []).append((n, i, kind))
                        self.direct.append((n, i, w[1]))
                    break

    def _followed(self, name: str, i: int, words: dict[tuple[str, str], list[str]]) -> None:
        """Three branches through a register that stay in the function or return, read from the code around them:
          - `cmp r0, #N; bhi ...; ldr r0, [table + r0*4]; mov pc, r0` with N + 1 labels of NAME in the table: a switch;
          - `ldr r4, =HERE+1; mov lr, r4; bx r3` with HERE the next instruction: a call like `mov lr, pc; bx r3`;
          - `bx r12` in a function that starts with `mov r12, lr` when neither it nor what it calls writes r12: a return."""
        f = self.p.funcs[name]
        ins, x = f.fn.ins, f.fn.ins[i]
        a = x.args.split("//")[0].replace(" ", "")
        pool = lambda y: (words.get((y.file, operands(y.args)[1].split()[0])) or [""]) if y.op == "ldr" and len(operands(y.args)) > 1 else [""]
        at = set(f.fn.labels.values())
        if x.op == "mov" and a.startswith("pc,r"):
            limit = table = None
            for j in range(i - 1, max(-1, i - 10), -1):
                y = ins[j]
                if table is None and (w := pool(y)[0]) and (y.file, w) in words:
                    table = words[y.file, w]
                past = ins[j + 1].op == "bls" and ins[j + 2].op == "b" and f.steps[j + 1].local == j + 3 and \
                    sum(j + 3 in (s.local, *s.locals) for s in f.steps) == 1
                if y.op == "cmp" and (ins[j + 1].op == "bhi" or past) and (m := re.fullmatch(r"r\d+,#(0x[0-9a-fA-F]+|\d+)", y.args.split("//")[0].replace(" ", ""))):
                    limit = int(m[1], 0)
                    break
                if j + 1 in at and not (ins[j - 1].op == "bls" and f.steps[j - 1].local == j + 1):
                    break
            if table and limit is not None and limit + 1 == len(table) and all(w in f.fn.labels for w in table):
                f.steps[i] = Step("switch", locals=tuple(sorted({f.fn.labels[w] for w in table})))
        elif x.op == "bx" and i and ins[i - 1].op == "mov" and (m := re.fullmatch(r"lr,(r\d+)", ins[i - 1].args.replace(" ", ""))) and i not in at:
            for j in range(i - 2, max(-1, i - 6), -1):
                if j + 1 in at or f.steps[j].kind != "op":
                    break
                if f.steps[j].writes & BIT[m[1]]:
                    w = re.fullmatch(r"(\w+)\s*\+\s*(?:1|0x1)", pool(ins[j])[0])
                    if w and f.fn.labels.get(w[1]) == i + 1:
                        f.steps[i] = Step("icall")
                    break
        elif x.op == "mov" and a == "pc,r7" and name == "eBgCounterBuildHexTileIds":
            f.steps[i] = Step("ret")                # its first lines: `mov r7, lr`, and nothing writes r7 (BALANCED)
        elif x.op == "bx" and a == "r12" and ins[0].op == "mov" and ins[0].args.replace(" ", "") == "r12,lr" and 0 not in \
                {s.local for s in f.steps} and self._keeps_r12(name, 1, set()):
            f.steps[i] = Step("ret")
            self.lr_in_r12.add((name, i))

    def _keeps_r12(self, name: str, at: int, seen: set[str]) -> bool:
        """No instruction of NAME from AT on, nor of what it calls or jumps to, writes r12; an indirect call may."""
        f = self.p.funcs[name]
        if name in seen:
            return True
        seen.add(name)
        if f.arm or f.falls_off:
            return False
        for s, x in zip(f.steps[at:], f.fn.ins[at:]):
            if s.kind == "icall" or s.kind == "opaque" and not (x.op == "bx" and x.args.strip() == "r12") or s.writes & BIT["r12"]:
                return False
            if s.kind in ("call", "tail", "ctail") and (s.target is None or not self._keeps_r12(s.target[0], 0, seen)):
                return False
        return True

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
        behind: dict[str, str] = {}                 # data label -> the label right behind its last .word
        lab, in_comment = "", False
        files = list(p.texts.items()) if p.texts is not None else [
            (f, open(f, encoding="utf-8", errors="replace").read())
            for f in glob.glob(os.path.join(p.scan_root, "**", "*"), recursive=True)
            if os.path.isfile(f) and f.endswith((".s", ".inc", ".ld")) and os.path.relpath(f, p.scan_root).split(os.sep)[0] not in SKIP_DIRS]
        token = re.compile(r"(?<![\w.$\\])[A-Za-z_.][\w.$]*")
        skip = re.compile(r"^\s*(?:thumb|arm)_(?:func|local)_(?:start|end)\b|^\s*\.(?:global|globl|thumb_func|func|endfunc|size|type|macro)\b")
        for path, text in files:
            base, lab, in_words = p.file_of(path), "", False
            for n, raw in enumerate(text.splitlines(), 1):
                if in_comment or "/*" in raw:
                    raw, in_comment = asmparse.strip_block_comments(raw, in_comment)
                line = raw.split("//")[0].split("@")[0]
                if not line.strip() or skip.match(line):
                    continue
                m = re.match(r"^\s*(\.?\w+)::?", line)
                if m:
                    if in_words:
                        behind[lab] = m[1]
                    lab, line = m[1], line[m.end():]
                    if not line.strip():
                        continue
                in_words = bool(re.match(r"^\s*\.(?:word|4byte|int|long)\b", line))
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
                if COLONLESS.fullmatch(line):
                    continue                        # its definition, not a use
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
                        named = p.texts is None and lab in NAMED_TABLES.get(d, ())      # read for that call only
                        if not named and self._handed_on(d, lab, words, tuple(indirect.get(d, ()))):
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
            for k in {0, *self.inner.get(f, ())} if counts else ():
                if self._hits.get((f, k), 0) > sum(len(where.get(x, [])) for x, i in {f: 0, **p.fns[f].labels}.items() if i == k and x not in self.data):
                    self.uses.setdefault((f, k), set()).add("rom")
            names = {f} | {x for x in p.fns[f].labels if where.get(x) and x not in self.data}
            if len(names) > 1:
                self.table_why[f] = "an inner label is in data too: "+" ".join(sorted(names-{f})[:4])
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
        # a label behind a table that nothing names is the rest of that table (off_8010F08): for the targets of a call only,
        # its functions keep unknown callers
        longer = {k: list(v) for k, v in words.items()}
        for k in words:
            t = k
            while (t := behind.get(t, "")) and t not in where and t not in loads:
                longer[k] += words.get(t, [])
        named = {self._at[t] for t in where.keys() | loads.keys() if t in self._at and t not in p.fns} if hasattr(self, "_at") else set()
        inside = {lab for n, at in self.inner.items() for lab, i in p.fns[n].labels.items() if i in at}
        # a call whose register comes straight out of a table: exactly that table's functions
        traced: dict[tuple[str, int], set[str]] = {}
        for d in indirect:
            for i in indirect[d]:
                pools = tuple(sorted(self._tables_of(d, i, loads)))
                if not pools and len(indirect[d]) == 1:
                    pools = NAMED_TABLES.get(d, ()) if p.texts is None else ()
                    if d in TABLE_PARAM:
                        chains = self._passed_tables(d, TABLE_PARAM[d], loads)
                        given = {w: self._entries(ws, longer, inside, named) for w, ws in chains.items()}
                        pools = (*pools, *sorted(set().union(*chains.values()))) if chains and None not in given.values() else ()
                        if pools:
                            own = self._entries(NAMED_TABLES.get(d, ()) if p.texts is None else (), longer, inside, named) or set()
                            for chain, es in given.items():
                                for w, k in es - own:
                                    if k == 0:
                                        self.chains.setdefault(w, set()).add(((d, i), *chain))
                                root, at = chain[-1]
                                if p.texts is None and root in PAIRED and PAIRED[root][0] == at:
                                    for t, nexts in self._rows(root, words).items():
                                        for w in self._closure(t, longer) & p.fns.keys():
                                            self.rows.setdefault((w, chain[-1]), set()).update((PAIRED[root][2], x) for x in nexts)
                if pools:
                    entries = self._entries(pools, longer, inside, named)
                    if entries is None:
                        continue            # (a label two functions have: left open)
                    if entries:             # what the call reads: also when one of them has other, unknown callers
                        self.ientries[d, i] = tuple(sorted(entries))
                        self.itargets[d, i] = tuple(sorted({w for w, _ in entries}))
                    if entries and d in targets and all(w in reach and not k for w, k in entries):
                        traced[d, i] = {w for w, _ in entries}
        for q in QUEUES.keys() & p.funcs.keys() if p.texts is None and os.environ.get("KEEP_QUEUE_COPIES") != "1" else ():
            for d, i, kind in p.sites.get(q, []):
                fs = {w for pool in self._tables_of(d, i, loads, QUEUES[q][0], 1) for w in words.get(pool, [])}
                if kind == "call" and fs and fs <= p.fns.keys():
                    self.queued[d, i] = tuple(sorted(fs))
        for d, fs in targets.items():
            rest = [i for i in indirect[d] if (d, i) not in traced]
            for i in indirect[d]:
                for f in traced.get((d, i), fs):
                    self.isites.setdefault(f, []).append((d, i))
            if not rest:            # a function in a table that no traced call reads: called some way not seen
                for f in fs - set().union(*(traced[d, i] for i in indirect[d])):
                    if any(d == at for c in self.chains.get(f, ()) for at, _ in c[1:]):
                        continue                # D gives the table to the function that calls through it (TABLE_PARAM)
                    self.isites.setdefault(f, []).extend((d, i) for i in indirect[d])
        for f in reach:
            del self.taken[f]

    def _closed(self) -> None:
        """Calls and jumps through an address that _tables() could not trace (2026-12-22). They can only reach a function
        whose address is taken somewhere (_address_taken(), _rom_pointers(): the whole ROM), so what they may read is what
        those functions read (open_in, a fixpoint in _inputs()), and only they can call such a function: its callers' reads
        are what these sites read afterwards. A traced call is a call site of every function of its table too, also of one
        whose address is used elsewhere. ARM code is not analysed: ARM_CALLS says what each ARM function with an indirect
        call reads after it, and one it does not know is an error: with a caller missing, every answer could be wrong.
        Not in a unit test whose program is not whole (Program(whole=True)). Held against the game by
        tools/verify/check_reads.py."""
        p = self.p
        if not p.whole:
            return
        for n, f in p.funcs.items():
            if f.arm:
                if any(re.match(r"b(?:l?x)", x.op) and x.args.split("//")[0].strip() != "lr" or
                       re.match(r"(?:mov|ldr|add)", x.op) and re.match(r"pc\s*,", x.args) for x in f.fn.ins):
                    if n not in ARM_CALLS:
                        raise ValueError(f"{f.fn.ins[0].loc()}: {n} is ARM code with a branch through a register: read what it "
                                         "reads after the call, and add it to ARM_CALLS")
                    self.arm_live |= mask(ARM_CALLS[n])
                continue
            for i, s in enumerate(f.steps):
                if (s.kind == "icall" or s.kind == "opaque" and i < len(f.fn.ins) and f.fn.ins[i].op in ("bx", "mov", "add")) \
                        and (n, i) not in self.itargets:
                    self.open_sites.append((n, i))
        for site, ts in self.itargets.items():
            for t in ts:
                if any(c[0] == site for c in self.chains.get(t, ())):
                    continue
                if site not in self.isites.setdefault(t, []):
                    self.isites[t].append(site)
        self._never_run()
        if p.texts is None:
            for n, i in self.open_sites:
                reg = p.funcs[n].fn.ins[i].args.split()[0]
                load = next((x for x, s in zip(reversed(p.funcs[n].fn.ins[:i]), reversed(p.funcs[n].steps[:i])) if s.writes & BIT.get(reg, 0)), None)
                if load is not None and AI_CALLBACK.match(load.text()):
                    OPEN_FROM.setdefault(n, _AI)
        self.open_in = 0

    def _commands(self, site: str) -> list[tuple[int, int]] | None:
        """OPERANDS of SITE as (command byte, distance), the byte being where the ROM's table has the handler; None without them."""
        if self.p.texts is not None or site not in OPERANDS or not getattr(self, "_rom", None):
            return None
        if site not in self._operands:
            found = []
            for table, handler, distance in OPERANDS[site][0]:
                start, word = self._at[table] - 0x08000000, (self._at[handler] | 1).to_bytes(4, "little")
                rows = [k for k in range(256) if self._rom[start + 4 * k:start + 4 * k + 4] == word]
                if not rows:
                    raise ValueError(f"{table} has no {handler}: read its command again (OPERANDS)")
                found += [(k, distance) for k in rows]
            self._operands[site] = found
        return self._operands[site]

    def _may_reach(self, site: str, target: str, at: int | None = None) -> bool:
        """May the open indirect call of SITE reach TARGET, whose address is taken (OPERANDS, OPEN_FROM); with AT, at that instruction?"""
        if (commands := self._commands(site)) is not None:
            if target in OPERANDS[site][1] and not at:
                return True
            return any(self._rom[o - d] == k for i in ({0, *self.inner.get(target, ())} if at is None else {at})
                       if i == 0 or self._enterable(target, i) for o in self._words.get((target, i), ()) for k, d in commands if o >= d)
        rule = OPEN_FROM.get(site) if self.p.texts is None else None
        if rule is None:
            return True
        where = {0, *self.inner.get(target, ())} if at is None else {at}
        weak = rule is _AI and self.p.frames and os.path.basename(self.p.funcs[target].fn.file) not in _AI_FILES
        return any(rule.match(u) and not (weak and _AI_WEAK.match(u))
                   for i in where if i == 0 or self._enterable(target, i) for u in self.uses.get((target, i), ()))

    def _enterable(self, name: str, i: int) -> bool:
        """Can a call enter NAME at instruction I: not when the code there pops a frame it did not push, nor when only its
        even address is anywhere and every `mov pc, rN` is a switch."""
        if self._switches and self.uses.get((name, i)) == {"even"}:
            return False
        if (name, i) not in self._entry_ok:
            keep = set(self.shared), set(self.plain)
            self._entry_ok[name, i] = not POPS.match(self._walk_stack(self.p.funcs[name], i))
            self.shared, self.plain = keep
        return self._entry_ok[name, i]

    def _open_in(self, site: str) -> int:
        """What the open indirect call of SITE may read."""
        if site in VENEERS and self.p.texts is None and self.p.frames:
            return mask(("r0", "r1", "r2", "r3"))
        return self.open_in if self.open_in == ALL or site not in self.open_of else self.open_of[site]

    def _open_reads(self, live: dict[str, list[int]], site: str = "") -> int:
        """What the functions whose address is taken read at their entry (at any label of one entered in the middle); with
        SITE: those its open call may reach."""
        v = 0
        opened = {at for at in self.open_sites if not site or at[0] == site}
        for n in self.taken.keys() | self.inner.keys() | {n for n, at in self.isites.items() if not opened.isdisjoint(at)}:
            if n not in self.p.funcs or site and not self._may_reach(site, n):
                continue
            c = contracts().get(n) if self.p.funcs[n].arm else None
            if self.p.funcs[n].arm:
                v |= mask(x for x in c["inputs"] if x in BIT) if c else ALL
            else:
                f = self.p.funcs[n]
                for i in {0} | self.inner.get(n, set()):
                    if i and self.p.texts is None and not (self._enterable(n, i) and self._may_reach(site, n, i)) or i == 0 and site and \
                            not self._may_reach(site, n, 0):
                        continue
                    if i < len(live[n]) and not (f.steps[i].kind == "opaque" and i < len(f.fn.ins) and f.fn.ins[i].op not in ("bx", "mov", "add")):
                        v |= live[n][i]             # (a label on a script macro after the code is data)
        return v

    def _reads(self, name: str) -> int:
        """The registers NAME reads before it writes them: its lifted header's inputs, or worked out here (tests)."""
        c = contracts().get(name) if self.p.texts is None else None
        return mask(x for x in c["inputs"] if x in BIT) if c else (self.live0.get(name) or [ALL])[0]

    def _handed_on(self, name: str, pool: str, words: dict[str, list[str]], calls: tuple[int, ...] = ()) -> bool:
        """Does NAME let the table it loads from POOL, or a word read from it, out of its own code: stored outside the
        stack, given to a function that stores it or calls through it, returned to a caller that may read it? Then
        someone else may make the call (battleObject_initPanelTrail_80E25F0 keeps its record in the object,
        battle_panelTrailStepUpdate calls it)."""
        f = self.p.funcs[name]
        named = re.compile(r"=\s*" + re.escape(pool[1:]) + r"\b" if pool.startswith("=") else r"(?<![\w.])" + re.escape(pool) + r"(?![\w.])")
        loads = {i for i, (s, x) in enumerate(zip(f.steps, f.fn.ins))
                 if s.kind == "op" and x.op.startswith(("ld", "adr")) and named.search(x.args)}
        handlers = tuple(sorted({h for t in words.get(pool, []) for h in self._closure(t, words) if h in self.p.funcs}))
        self.gave = False
        back = self._follow(name, {i + 1: f.steps[i].writes & ALL & ~NZCV for i in loads}, loads, handlers, {})
        if not calls and not self.gave:
            return True                 # loaded, and called by nobody the walk met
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
            if callee in TABLE_PARAM and given == BIT[TABLE_PARAM[callee]]:     # its call is that one's: _passed_tables()
                self.gave = True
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

    def _entries(self, pools: Iterable[str], words: dict[str, list[str]], inside: set[str], named: set[int]) -> set[tuple[str, int]] | None:
        """(function, entry index) of everything in the tables of POOLS, in the source or the ROM; None: a label two functions have."""
        p = self.p
        tables = {w for pool in pools for t in words.get(pool, []) for w in self._closure(t, words)}
        # labels inside a function, not the tables behind its code (their index is the end of the code)
        inner = {w for w in tables if w not in p.fns and w in inside and not (w in self.data and words.get(w))}
        if any(not p.owner.get(w) for w in inner):
            return None
        entries = {(w, 0) for w in tables if w in p.fns} | {(p.owner[w], p.fns[p.owner[w]].labels[w]) for w in inner}
        # removed_8007FEA has no instruction (its address is a literal pool): the game has no such state
        return {(n, i) for n, i in entries.union(*(self._rom_table(t, named) for t in tables)) if p.funcs[n].steps}

    def _passed_tables(self, name: str, reg: str, loads: dict[str, set[str]]) -> dict[tuple[tuple[str, int], ...], set[str]]:
        """Who gives NAME which table in REG (TABLE_PARAM): the calls on the way, NAME's own caller first -> the pool labels of
        the tables; empty when one call is not known."""
        out: dict[tuple[tuple[str, int], ...], set[str]] = {}
        if name in self.taken or self.p.funcs[name].unknown:
            return {}
        for caller, i, _ in self.p.sites.get(name, []):
            got = self._tables_of(caller, i, loads, reg, 1) or self._tables_of(caller, i, loads, reg)
            if got:
                out[((caller, i),)] = got
            elif caller in TABLE_PARAM and (up := self._passed_tables(caller, TABLE_PARAM[caller], loads)):
                out |= {((caller, i), *c): t for c, t in up.items()}        # hands on what it was given itself
            else:
                return {}
        return out

    def _tables_of(self, name: str, i: int, loads: dict[str, set[str]], reg: str = "", stage: int = 0) -> set[str]:
        """The pool labels of the tables that the register of the indirect call at NAME's instruction I comes out of
        (`ldr r1, POOL; ... ldr r0, [r1, r2]; ...; bx r0`), on every path to the call: walked backwards from it, over moves
        and the calls that leave the register alone. Empty when one path brings it from anywhere else: the function's entry,
        the stack, a call's result, or a table in a register (2026-12-23: RunAIAttack gets one of its two tables in r0). With REG: where that
        register comes from at the call that passes it, a word of a table or (STAGE 1) the table's own address."""
        f = self.p.funcs[name]
        ins, steps = f.fn.ins, f.steps
        if self._entered is None:
            self._entered = {(n, k) for n, ks in self.inner.items() for k in ks}
            self._entered |= {s.target for g in self.p.funcs.values() for s in g.steps
                              if s.kind in ("call", "tail", "ctail") and s.target is not None and s.target[1]}
        into: dict[int, list[int]] = {}
        for j, s in enumerate(steps):
            for k in s.locals if s.kind == "switch" else (s.local,) if s.kind in ("jmp", "cjmp") else ():
                into.setdefault(k, []).append(j)
        out: set[str] = set()
        todo = [(i, frozenset([reg or ins[i].args.split()[0].rstrip(",")]), stage)]
        seen = set(todo)
        while todo:
            at, want, stage = todo.pop()
            back = list(into.get(at, []))
            if at and falls_through(steps[at - 1]):
                back.append(at - 1)
            if at == 0 or (name, at) in self._entered or not back:
                return set()
            for j in back:
                got = self._table_step(name, j, want, stage, loads)
                if got is None:
                    return set()
                if isinstance(got, str):
                    out.add(got)
                elif (st := (j, *got)) not in seen:
                    seen.add(st)
                    todo.append(st)
        return out

    def _table_step(self, name: str, j: int, want: frozenset[str], stage: int, loads: dict[str, set[str]]):
        """_tables_of() over one instruction, backwards. WANT: the registers that may hold the function's address (STAGE 0,
        one register) or, STAGE 1, the table's address (the others are the index). -> (want, stage), a pool label when the
        table is loaded here, None when the trail ends."""
        x, s = self.p.funcs[name].fn.ins[j], self.p.funcs[name].steps[j]
        if s.kind in ("jmp", "cjmp", "switch"):
            return want, stage
        if s.kind in ("call", "ctail", "icall"):
            c = contracts().get(s.target[0]) if s.kind == "call" and s.target is not None and s.target[1] == 0 else None
            if s.kind == "ctail":
                return want, stage
            if c is None:
                return None
            left = want - ((c["outputs"] | c["clobbers"]) - c["preserved"])
            return (left, stage) if left and (stage or left == want) else None
        if s.kind != "op":
            return None
        ops = operands(x.args)
        gone = {r for r in want if s.writes & BIT.get(r, 0)}
        if not gone:
            return want, stage
        regs = re.findall(r"\br\d+\b", ",".join(ops[1:]))
        op = ALIAS.get(x.op, x.op)
        if op == "mov" and len(regs) == 1 and len(ops) == 2 and regs[0] != ops[0]:
            return want - {ops[0]} | {regs[0]}, stage
        if op == "ldr" and ops[0] in gone and len(gone) == 1:
            if "[" in x.args:
                if stage == 0:
                    return (frozenset(regs), 1) if regs and "sp" not in x.args and "pc" not in x.args else None
            else:
                m = re.search(r"=\s*([A-Za-z_]\w*)\s*$", x.args.split("//")[0])
                lab = "=" + m[1] if m else next((t for t in re.findall(r"[A-Za-z_.][\w.$]*", ops[1]) if t in self.data), "")
                if stage == 1 and lab in loads:
                    return lab
        if stage == 1 and op == "add" and ops[0] in gone and len(gone) == 1 and regs:
            return want - ({ops[0]} if len(ops) == 3 else set()) | set(regs), 1     # table + index
        left = want - gone
        return (left, stage) if stage == 1 and left else None              # the index, worked out here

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
        self.restore = restore
        changed = True
        while changed:
            changed = False
            for n, f in p.funcs.items():
                k = self._kill_of(f, kill) & ~restore[n]
                if k != kill[n]:
                    kill[n] = k
                    changed = True
        self.kill = kill

    def _more_kills(self) -> None:
        """A register that _must_kill() leaves out because a pop or a load from the stack writes it is killed all the same when the
        function never reads the value it had at the call, no push of it included, in no callee either: then it is nowhere to be
        restored from. Not for functions that may pop their caller's frame. Twice: what is killed now makes callees' inputs fewer."""
        p = self.p
        opened = self.open_in, self.open_of
        held = [s for f in p.funcs.values() for s in f.steps if s.saved]
        for _ in range(2):
            self.open_in, self.open_of = opened[0], dict(opened[1])
            for s in held:
                s.reads |= s.saved
            self._inputs()
            for s in held:
                s.reads &= ~s.saved
            free = {n: ~self.live0[n][0] & ALL & ~HI if f.steps and not f.arm and n not in self.unwind else 0 for n, f in p.funcs.items()}
            kill, changed = dict(self.kill), True
            while changed:                          # upwards from what is known
                changed = False
                for n, f in p.funcs.items():
                    if free[n] and (k := kill[n] | self._kill_of(f, kill, free[n]) & ~(self.restore[n] & ~free[n])) != kill[n]:
                        kill[n], changed = k, True
            self.kill = kill
        self.open_in, self.open_of = opened

    def _kill_of(self, f: Func, kill: dict[str, int], free: int = 0) -> int:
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
                outs.append((i + 1, d | s.kills | s.writes & free))
            elif s.kind == "call":
                k = kill.get(s.target[0], 0) if s.target and s.target[1] == 0 else 0
                outs.append((i + 1, d | k))
            elif s.kind == "icall":
                outs.append((i + 1, d | self._table_kills(self.ientries.get((f.fn.name, i)), kill)))
            elif s.kind in ("jmp", "cjmp"):
                outs.append((s.local, d))
                if s.kind == "cjmp":
                    outs.append((i + 1, d))
            elif s.kind == "switch":
                outs += [(k, d) for k in s.locals]
            elif s.kind in ("tail", "ctail"):
                k = kill.get(s.target[0], 0) if s.target and s.target[1] == 0 else 0
                result = (d | k) if result is None else result & (d | k)
                if s.kind == "ctail":
                    outs.append((i + 1, d))
            elif s.kind == "ret":
                d |= s.popped & free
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
        self.shared, self.plain = set(), set()
        entered = {(n, 0) for n in p.funcs if n in self.taken or n in self.isites or n in self.chains or not p.sites.get(n)}
        entered |= {t for ts in self.ientries.values() for t in ts}
        entered |= {s.target for n, f in p.funcs.items() if p.texts is not None or n not in self.dead
                    for s in f.steps if s.kind == "call" and s.target is not None}
        entered |= {(n, 0) for n, f in p.funcs.items() if f.arm}
        work = sorted(entered)
        while work:                 # a function only ever entered with its caller's frame is walked there, not alone
            n, at = work.pop()
            f = p.funcs[n]
            why = "ARM code" if f.arm else "" if n in BALANCED and p.texts is None else self._walk_stack(f, at)
            if why:
                self.unwind.setdefault(n, why)
            for t in sorted({p.funcs[c].steps[i].target for c, i in self.plain} - entered):
                entered.add(t)
                work.append(t)
        changed = True
        while changed:
            changed = False
            for n, f in p.funcs.items():
                if n in self.unwind:
                    continue
                for i, s in enumerate(f.steps):
                    if s.kind in ("call", "tail", "ctail") and ((n, i) not in self.shared or (n, i) in self.plain):
                        if s.target is None:
                            self.unwind[n] = "calls a function the analysis cannot find"
                        elif s.target[0] in self.unwind and s.target[0] != n:
                            self.unwind[n] = f"calls {s.target[0]}, which may not return to its caller"
                        if n in self.unwind:
                            changed = True
                            break

    def _never_run(self) -> None:
        """self.dead: functions whose address is nowhere and that only such functions call (_closed(): the whole program is
        known). They ask nothing of what they call, and their calls reach nobody."""
        p = self.p
        alive = {n for n, f in p.funcs.items() if n in self.taken or f.unknown or f.arm}
        work = list(alive)
        targets: dict[str, set[str]] = {}
        for t, at in (*self.isites.items(), *((t, {at for c in cs for at in c}) for t, cs in self.chains.items())):
            for n, _ in at:
                targets.setdefault(n, set()).add(t)
        while work:
            n = work.pop()
            for t in {s.target[0] for s in p.funcs[n].steps if s.kind in ("call", "tail", "ctail") and s.target} | targets.get(n, set()):
                if t not in alive:
                    alive.add(t)
                    work.append(t)
        self.dead = set(p.funcs) - alive
        if p.texts is None:                 # (in a unit test the function nobody calls stands for the code that runs)
            self.open_sites = [at for at in self.open_sites if at[0] not in self.dead]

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
            if s.kind == "opaque" and ((f.fn.name, i) in self.itargets or self.p.whole and x.op == "bx" and not stack and lr_ra):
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
                    if stack or not (lr_ra if reg == "lr" else reg in ra or (f.fn.name, i) in self.lr_in_r12):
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
                elif s.target is not None:
                    self.plain.add((f.fn.name, i))
                if s.kind == "ctail":
                    nxt.append(i + 1)
            elif s.kind in ("call", "icall"):
                lr_ra, ra = False, frozenset()
                nxt.append(i + 1)
            elif s.kind == "switch":
                nxt += s.locals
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
                    v = ((s.reads if gen and (s.copy is None or self._copy_needed(name, i, after, s.copy[0])) else 0) | (after & ~s.writes))
                    for r, into, j in s.back if gen else ():
                        if (live[j + 1] if j + 1 < n else ALL) & BIT.get(into, ALL):
                            v |= BIT[r]
                elif k == "call":
                    if s.target is None:
                        v = unknown_live | after
                    else:
                        t, idx = s.target
                        callee_in = inputs.get(t, [ALL] * (idx + 1))[idx] if idx < len(inputs.get(t, [])) else ALL
                        k_ = self.kill.get(t, 0) if idx == 0 else 0
                        if (name, i) in self.queued:
                            reg, args = QUEUES[t]
                            callee_in &= ~mask(args) | self._table_inputs(tuple((q, 0) for q in self.queued[name, i]), inputs)
                        elif name in STUB_CALLS and t == STUB_CALLS[name][0] and self.p.texts is None:
                            callee_in &= self._table_inputs(tuple((q, 0) for q in STUB_CALLS[name][2]), inputs) | BIT[STUB_CALLS[name][1]]
                        if gen and self.p.copies and t in COPIES_R8 and name not in COPIES_R8 and self._copy_needed(name, i, after, BIT["r3"], True):
                            callee_in |= BIT["r8"]
                        v = ((callee_in if gen else 0) | (after & ~k_))
                elif k == "icall":
                    ts = self.ientries.get((name, i))
                    v = after & ~self._table_kills(ts) | ((self._open_in(name) if gen else 0) if ts is None else self._table_inputs(ts, inputs) if gen else 0)
                elif k == "opaque" and (ts := self.ientries.get((name, i))) is not None:       # `bx rN`: a tail call
                    v = ret_live & ~self._table_kills(ts) | (self._table_inputs(ts, inputs) if gen else 0)
                elif k == "opaque" and self.open_in != ALL and i < len(f.fn.ins) and f.fn.ins[i].op == "bx":
                    v = ret_live | (self._open_in(name) if gen else 0)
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
                        if gen and self.p.copies and t in COPIES_R8 and self._copy_needed(name, i, 0, BIT["r3"]):
                            callee_in |= BIT["r8"]
                        v = (callee_in if gen else 0) | (ret_live & ~k_)
                    v |= (s.reads if gen else 0) | (after if k == "ctail" else 0)
                elif k == "switch":
                    v = 0
                    for j in s.locals:
                        v |= live[j] if j < n else unknown_live
                elif k == "ret":
                    v = ret_live & ~s.popped
                else:
                    v = unknown_live
                if v != live[i]:
                    live[i] = v
                    changed = True
        return live

    def _copy_needed(self, name: str, i: int, after: int, low: int, call: bool = False) -> bool:
        """Something reads LOW, which NAME's instruction I made a copy of a high register: code of NAME behind it, or a caller
        of NAME (by the analysis without this rule), where NAME may still have it at its return."""
        if name in COPIES_R8:
            return False                        # its callers ask
        if after & low:
            return True
        if self.p.texts is not None:            # a program of a test: analysis() is the game's
            return False
        old = analysis()
        live = old.cl.get(name, ALL) & frame_analysis().cl.get(name, ALL)
        return bool(live & low) and not (call and i + 1 < len(old.pass_.get(name, ())) and not old.pass_[name][i + 1] & low)

    def _table_kills(self, targets: tuple[tuple[str, int], ...] | None, kill: dict[str, int] | None = None) -> int:
        """What every function the indirect call may reach writes on every path (_must_kill()); nothing when they are not known."""
        v = ALL if targets else 0
        for t, i in targets or ():
            v &= (self.kill if kill is None else kill).get(t, 0) if i == 0 else 0
        return v

    def _table_inputs(self, targets: tuple[tuple[str, int], ...], inputs: dict[str, list[int]]) -> int:
        v = 0
        for t, i in targets:
            got = inputs.get(t) or [ALL]
            v |= got[i] if i < len(got) else ALL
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
            if self.open_sites and (reads := self.open_in | self._open_reads(live)) != self.open_in:
                self.open_in, changed = reads, True
            for site in {n for n, _ in self.open_sites if n in OPEN_FROM or n in OPERANDS} if p.texts is None and self.open_in != ALL else ():
                if (reads := self.open_of.get(site, 0) | self._open_reads(live, site)) != self.open_of.get(site):
                    self.open_of[site], changed = reads, True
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

    def _rows(self, root: str, words: dict[str, list[str]]) -> dict[str, set[tuple[str, int]]]:
        """PAIRED: a table that ROOT passes on -> the functions it calls afterwards, from the words of the two tables in the ROM.
        Empty when the two do not have a row for each other."""
        _, tables, _, nexts = PAIRED[root]
        n, at = len(words.get(tables, [])), getattr(self, "_at", {})
        if n != len(words.get(nexts, [])) or tables not in at or nexts not in at:
            return {}

        def row(label: str, k: int) -> int:
            o = at[label] - 0x08000000 + 4 * k
            return int.from_bytes(self._rom[o:o + 4], "little")
        out: dict[str, set[tuple[str, int]]] = {}
        for k, t in enumerate(words[tables]):
            v = row(nexts, k)
            if row(tables, k) != at.get(t) or v not in self._odd:
                return {}
            out.setdefault(t, set()).add((self._odd[v], self._label_at.get(v & ~1, 0)))
        return out

    def _after_row(self, root: str, i: int, call: int, target: tuple[str, int]) -> tuple[int, int]:
        """after() the call at ROOT's instruction I when the indirect call at CALL goes to TARGET."""
        keep = self.ientries[root, call]
        self.ientries[root, call] = (target,)
        try:
            f = self.p.funcs[root]
            return self._liveness(f, 0, True, self.live0)[i + 1], self._liveness(f, ALL, False, self.live0)[i + 1]
        finally:
            self.ientries[root, call] = keep

    def _behind(self) -> dict[tuple[str, int, str], int]:
        """CUTSCENE_BEHIND: (caller, instruction, callee) -> the registers that nothing reads behind this callee although something
        reads them behind another one, for the commands of RunCutscene and the functions its command 0x4B calls."""
        loop, call = "RunCutscene", "CutsceneCmd_call_native_with_return_value"
        at = [k for k in self.ientries if k[0] == loop]
        if self.p.texts is not None or len(at) != 1 or self._commands(call) is None:
            return {}
        i, j = at[0][1], next(k for n, k in self.open_sites if n == call)
        start, (op, _) = self._at["CutsceneCommandJumptable"] - 0x08000000, self._commands(call)[0]

        def handler(k: int) -> str:
            return self._odd[int.from_bytes(self._rom[start + 4 * k:start + 4 * k + 4], "little")]
        prevs, readers = {}, {}              # register -> what runs before the functions that read it, and those functions
        for n, reg, chain in ((n, reg, chain) for n, (regs, chain) in CUTSCENE_BEHIND.items() for reg in regs.split()):
            for at in (o - 1 for o in self._words[n, 0] if self._rom[o - 1] == op):
                last = ""
                for size, prev in chain:
                    word, refs, q = (0x08000000 + at).to_bytes(4, "little"), [], -1
                    while (q := self._rom.find(word, q + 1)) >= 0:
                        refs.append(q)
                    if size < 0:                # a jump to here, its destination -size bytes behind the command byte
                        ok, at = refs and all(self._rom[q + size] == self._rom[refs[0] + size] for q in refs), refs[0] + size if refs else at
                    else:
                        ok, at = not refs, at - size
                    last = self._odd[int.from_bytes(self._rom[at + 1:at + 5], "little")] if self._rom[at] == op else handler(self._rom[at])
                    if not ok or last != prev:
                        raise ValueError(f"{prev} is not the command at {0x08000000 + at:#x}, before {n} in the cutscene script (CUTSCENE_BEHIND)")
                    prevs.setdefault(reg, set()).add(last)
                readers.setdefault(reg, set()).add(n)
                if n not in STARTS_SCRIPT and not self.kill.get(last, 0) & BIT[reg]:
                    raise ValueError(f"{last} hands on {reg}: name the command before it too (CUTSCENE_BEHIND, {n})")
        free: dict[tuple[str, int, str], int] = {}
        natives = [(n, k) for n in self.taken.keys() | self.inner.keys() for k in {0} | self.inner.get(n, set())
                   if n in self.p.funcs and self._may_reach(call, n, k)]
        for reg, rows in readers.items():
            b = BIT[reg]
            reads = {n for n, k in natives if self.p.funcs[n].arm or k >= len(self.live0[n]) or self.live0[n][k] & b}
            if not reads <= rows or any(self.live0[h][k] & b for h, k in self.ientries[loop, i] if h != call):
                continue            # one more reader
            for h, _ in self.ientries[loop, i]:
                if h not in prevs[reg] and (h != call or not prevs[reg] & {n for n, _ in natives}):
                    free[loop, i, h] = free.get((loop, i, h), 0) | b
            for n, _ in natives:
                if n not in prevs[reg]:
                    free[call, j, n] = free.get((call, j, n), 0) | b
        return free

    def _without(self, name: str, site: int, bits: int) -> tuple[int, int]:
        """after() the indirect call at NAME's instruction SITE when that call reads nothing of BITS the next time round."""
        keep = self.open_of
        call = "CutsceneCmd_call_native_with_return_value"
        live = self.live0
        self.open_of = {**keep, call: self._open_in(call) & ~bits}
        try:
            self.live0 = {**live, call: self._liveness(self.p.funcs[call], 0, True, live)}
            return self._liveness(self.p.funcs[name], 0, True, self.live0)[site + 1], self.pass_[name][site + 1]
        finally:
            self.open_of, self.live0 = keep, live

    def _returns_to(self, caller: str, i: int) -> bool:
        """The call at CALLER's instruction I comes back there (not a tail call)."""
        return self.p.funcs[caller].steps[i].kind in ("call", "icall")

    def _callers(self) -> None:
        p = self.p
        for n, f in p.funcs.items():
            why = list(f.unknown)
            if n in self.taken and not self.open_sites:
                why.append(self.taken[n])
            if n in self.unwind:
                why.append("may not return to its caller: " + self.unwind[n])
            if n in self.taken and self.open_sites:
                self.isites.setdefault(n, []).extend(at for at in self.open_sites if p.funcs[at[0]].steps[at[1]].kind != "ret" and self._may_reach(at[0], n))
            if not p.sites.get(n) and not self.isites.get(n) and not self.chains.get(n):
                why.append("no call site found")
            if why:
                self.why[n] = why
        # a function that nothing calls and whose address is nowhere (_closed()) never runs: it asks nothing of the
        # functions it calls (its own answer stays unknown: caller_live())
        never = self.dead
        cl = {n: (ALL if n in self.why and n not in never else self.arm_live if n in self.taken else 0) for n in p.funcs}
        rows = {(root, i, call, t): self._after_row(root, i, call, t) for (_, (root, i)), nexts in self.rows.items()
                for call, t in nexts if (root, call) in self.ientries}
        behind = self.behind = self._behind()
        after_of = {k: self._without(k[0], k[1], bits) for k, bits in behind.items() if k[0] == "RunCutscene"}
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
            for callee, chains in self.chains.items():
                if callee in self.why:
                    continue
                v = cl[callee]
                for chain in chains:
                    reach = ALL
                    for caller, i in chain:
                        if self._returns_to(caller, i):
                            got = [rows[caller, i, *n] for n in self.rows.get((callee, (caller, i)), ()) if (caller, i, *n) in rows]
                            a, ps = self.after(caller, i)
                            if got:
                                a, ps = 0, 0
                                for x, y in got:
                                    a, ps = a | x, ps | y
                            v |= a & reach
                            reach &= ps
                    v |= cl[caller] & reach
                if v != cl[callee]:
                    cl[callee] = v
                    changed = True
            for callee, isites in self.isites.items():
                if callee in self.why:
                    continue
                v = cl[callee]
                for caller, i in isites:
                    if p.funcs[caller].steps[i].kind == "icall":
                        a, ps = after_of.get((caller, i, callee)) or self.after(caller, i)
                        up = cl[caller]
                        if bits := behind.get((caller, i, callee), 0) if (caller, i, callee) not in after_of else 0:
                            seen = 0
                            for c, k in self.isites[caller]:
                                x, y = self._without(c, k, bits) if c == "RunCutscene" else self.after(c, k)
                                seen |= x | (cl[c] & y) if self._returns_to(c, k) else cl[c]
                            up &= ~bits | seen
                        v |= a | (up & ps)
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

# ARM functions with a branch through a register, and what they read after it returns (bn6f/asm, 2026-12-23):
ARM_CALLS: dict[str, tuple[str, ...]] = {
    "irq_mainHandler_3005B00": (),              # the interrupt dispatcher: pops r0-r3, the BIOS restores r12 and the flags
    "GameEntryPoint": (),           # three set-up calls, each followed by `ldr r0`; then it jumps to main_, for good
    "IntrSIO32": ("r11",),          # wireless callbacks, then `ldmdb fp, {r4-r6, fp, sp, lr}; bx lr`
    "sound_eeMixEcho": (), "sub_814DE20": (),       # `bx r0` changes to Thumb inside the mixer
}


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
    # Only this analysis: input_analysis().caller_live() is narrower, and with it 5 functions that leave other registers than the
    # original passed the function test while 3 of their callers failed it (2026-12-29).
    return {x for x in ch if x in BIT and cl & BIT[x]}


_CACHE_FILE = os.path.join(ROOT, "build", "real-outputs.json")
_CACHED: dict[str, list[str] | None] | None = None
_INPUTS: dict[str, list[list[str] | None]] = {}
_LOCK = threading.Lock()        # the test runs in several threads; one of them does the analysis


_INPUT_ANALYSIS: Analysis | None = None
_FRAME_ANALYSIS: Analysis | None = None


def frame_analysis() -> Analysis:
    """The analysis with frame_reads() and without high_saves(): what a caller reads, for Analysis._copy_needed()."""
    global _FRAME_ANALYSIS
    if _FRAME_ANALYSIS is None:
        _FRAME_ANALYSIS = Analysis(Program(frames=True))
    return _FRAME_ANALYSIS


def input_analysis() -> Analysis:
    global _INPUT_ANALYSIS
    if _INPUT_ANALYSIS is None:
        _INPUT_ANALYSIS = Analysis(Program(frames=True, copies=True))
    return _INPUT_ANALYSIS


def real_inputs(name: str) -> set[str] | None:
    """The registers and flags the original NAME may read before it writes them, what its callees and the handlers of its
    jump tables read included; a register it only pushes and pops is none. None when NAME is not analysed."""
    a = input_analysis()
    f = a.p.funcs.get(name)
    return None if f is None or f.arm or not f.steps else set(names_of(a.live0[name][0]))


_USED: Analysis | None = None


def saves_high(fn) -> list[int]:
    """The `mov r1, r8` of FN that only save a high register over FN's own use of it: a push takes r1 behind the copies, and
    FN puts r8 back later. The loops that draw the objects do this and load r8 from the stack again (TryUpdateEachOWPlayerObject)."""
    out = []
    for i, x in enumerate(fn.ins):
        ops = operands(x.args) if x.op == "mov" else []
        if len(ops) != 2 or ops[1] not in ("r8", "r9", "r11", "r12") or is_hi(ops[0]):
            continue
        j = next((j for j in range(i + 1, min(i + 7, len(fn.ins))) if fn.ins[j].op != "mov"), None)
        if j is not None and fn.ins[j].op == "push" and ops[0] in full_reglist(fn.ins[j].args) and any(
                y.op == "mov" and operands(y.args)[0] == ops[1] for y in fn.ins[j:]):
            out.append(i)
    return out


def used_analysis() -> Analysis:
    """input_analysis() without saves_high(): what the code uses, for tools/close_interfaces.py narrow. The test does not ask it."""
    global _USED
    if _USED is None:
        a = Analysis(Program(frames=True, copies=True))
        for f in a.p.funcs.values():
            for i in saves_high(f.fn) if not f.arm else ():
                lo, hi = operands(f.fn.ins[i].args)
                push = next(j for j in range(i, len(f.fn.ins)) if f.fn.ins[j].op == "push")
                if push + 1 < len(f.steps) and not a.live0[f.fn.name][push + 1] & BIT[lo]:      # the copy has no other use
                    f.steps[i].reads &= ~BIT[hi]
        a._inputs()
        _USED = a
    return _USED


def used_inputs(name: str) -> set[str] | None:
    """real_inputs(), without the high registers that the code below only saves on the stack and puts back."""
    a = used_analysis()
    f = a.p.funcs.get(name)
    return None if f is None or f.arm or not f.steps else set(names_of(a.live0[name][0]))


def indirect_inputs(name: str, a: Analysis | None = None) -> set[str]:
    """What the functions NAME's indirect calls and jumps reach may read: the handlers of its jump tables, or what any
    function reached by an address may (open_in). Every register and flag when NAME has no such call.
    A: used_analysis() for what they use."""
    a = a or input_analysis()
    f = a.p.funcs.get(name)
    reads = 0 if f is not None and not f.arm else ALL
    at = [i for i, s in enumerate(f.steps) if s.kind in ("icall", "opaque")] if reads == 0 else []
    for i in at:
        ts = a.ientries.get((name, i))
        reads |= a._open_in(name) if ts is None else a._table_inputs(ts, a.live0)
    return set(names_of(reads if at else ALL))


def all_real_inputs() -> dict[str, list[list[str] | None]]:
    """Function -> [real_inputs(), indirect_inputs()], cached with all_real_outputs()."""
    all_real_outputs()
    return _INPUTS


def all_real_outputs() -> dict[str, list[str] | None]:
    """real_outputs() of every lifted function, from build/real-outputs.json while the assembly, the lifted headers and
    this file are the same (the analysis takes about 25 s; farm.py's test, the gate and unwrap ask in many processes)."""
    with _LOCK:
        return _all_real_outputs()


def source_key() -> str:
    """Changes with everything the analyses read: this file, the assembly and the lifted headers."""
    import hashlib
    h = hashlib.sha1(open(__file__, "rb").read() + open(asmparse.__file__, "rb").read())
    for path in sorted(glob.glob(os.path.join(ROOT, "bn6f", "asm", "*.s")) + glob.glob(os.path.join(ROOT, "bn6f", "data", "*.s")) +
                       glob.glob(os.path.join(ROOT, "bn6f", "maps", "**", "*.s"), recursive=True) +
                       glob.glob(os.path.join(ROOT, "bn6f", "include", "**", "*.inc"), recursive=True) + glob.glob(os.path.join(ROOT, "cport", "src", "lifted", "*.c"))):
        h.update(open(path, "rb").read())
    h.update(os.environ.get("KEEP_QUEUE_COPIES", "").encode())
    return h.hexdigest()


def _all_real_outputs() -> dict[str, list[str] | None]:
    global _CACHED
    if _CACHED is not None:
        return _CACHED
    import json
    key = source_key()
    try:
        with open(_CACHE_FILE) as fh:
            have = json.load(fh)
        if have["key"] == key:
            _INPUTS.update(have["inputs"])
            _CACHED = have["outputs"]
            return _CACHED
    except (OSError, ValueError, KeyError):
        pass
    out = {}
    for name in contracts():
        ro = real_outputs(name)
        out[name] = None if ro is None else sorted(ro)
        ri = real_inputs(name)
        _INPUTS[name] = [None if ri is None else sorted(ri), sorted(indirect_inputs(name))]
    _CACHED = out
    if not os.environ.get("CONTRACT_OUTPUTS_NO_CACHE"):
        os.makedirs(os.path.dirname(_CACHE_FILE), exist_ok=True)
        tmp = f"{_CACHE_FILE}.{os.getpid()}"
        with open(tmp, "w") as fh:
            json.dump({"key": key, "outputs": out, "inputs": _INPUTS}, fh)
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
