"""The bn6f asm as the register sweeps see it: functions split at thumb/arm_*_start, their instructions and
local labels, and the registers one instruction reads and writes. Shared by tools/verify/check_live_regs.py and
tools/verify/check_call_args.py (one parser instead of a copy each). Standard library only.

  parse_asm(DIR)   NAME -> Fn (instructions with their `//` comment, labels, file:line) for every function
                   in DIR/*.s
  asm_lines(DIR)   (file, line number, code, comment) for every line, block comments removed (data scans)
  effects(INS)     (reads, writes) over r0-r12 of one non-branch instruction
  reglist(TEXT)    the registers of a `{r0-r3, r5, lr}` list, ranges expanded (lr/pc/sp left out)

What the parser takes care of (each one used to lose code or invent it):
  - `/* ... */` block comments, also across lines (a comment line like `spoils: r6` looked like a label and
    started a function named `spoils`)
  - colon-less local labels on their own line (`.readjustToolkitExtraPtrsLoop`), which a directive filter
    dropped, so branches to them went nowhere
  - register ranges on the read side too: `stmia r7!, {r0-r3}` reads r0, r1, r2 and r3
"""
from __future__ import annotations

import glob
import os
import re

START = re.compile(r"^\s*(?:thumb|arm)_(?:func|local)_start\b")
END = re.compile(r"^\s*(?:thumb|arm)_func_end\b")
LABEL = re.compile(r"^(\.?\w+)::?|^(\.\w+|(?:loc|if)_[0-9A-F]{7})\s*$")
REG = re.compile(r"\b(r(?:1[0-2]|[0-9])|sp|lr|pc)\b")
COND = {"beq", "bne", "bcs", "bcc", "bhs", "blo", "bmi", "bpl", "bvs", "bvc", "bhi", "bls", "bge", "blt", "bgt", "ble"}
TRACK = [f"r{i}" for i in range(13)]


class Ins:
    __slots__ = ("op", "args", "line", "file", "comment")

    def __init__(self, op: str, args: str, line: int, file: str, comment: str = "") -> None:
        self.op, self.args, self.line, self.file, self.comment = op, args, line, file, comment

    def loc(self) -> str:
        return f"{self.file}:{self.line}"

    def text(self) -> str:
        return f"{self.op} {self.args}".strip()


class Fn:
    def __init__(self, name: str, file: str = "", line: int = 0) -> None:
        self.name, self.file, self.line = name, file, line
        self.ins: list[Ins] = []
        self.labels: dict[str, int] = {}


def regs_of(text: str) -> list[str]:
    return [r for r in REG.findall(text) if r in TRACK]


def reglist(text: str) -> list[str]:
    m = re.search(r"\{([^}]*)\}", text)
    out: list[str] = []
    if not m:
        return out
    for part in m.group(1).split(","):
        part = part.strip()
        mm = re.fullmatch(r"(r\d+)\s*-\s*(r\d+)", part)
        if mm:
            out += [f"r{i}" for i in range(int(mm.group(1)[1:]), int(mm.group(2)[1:]) + 1)]
        elif part in TRACK:
            out.append(part)
    return out


def strip_block_comments(raw: str, in_comment: bool) -> tuple[str, bool]:
    """RAW without its /* */ parts; IN_COMMENT says whether a comment is open at the start (and end)."""
    out, text = "", raw
    while text:
        if in_comment:
            e = text.find("*/")
            if e < 0:
                return out, True
            text, in_comment = text[e + 2:], False
        else:
            b, line = text.find("/*"), text.find("//")
            if b < 0 or 0 <= line < b:          # (a `/*` behind `//` opens nothing: symdb comments quote C)
                return out + text, False
            out, text, in_comment = out + text[:b], text[b + 2:], True
    return out, in_comment


def parse_asm(asm_dir: str) -> dict[str, Fn]:
    return parse_files({path: os.path.basename(path) for path in sorted(glob.glob(os.path.join(asm_dir, "*.s")))})


def parse_files(paths: dict[str, str]) -> dict[str, Fn]:
    """The functions of the files PATHS (path -> the name its instructions carry as their file)."""
    fns: dict[str, Fn] = {}
    for path, file in paths.items():
        cur: Fn | None = None
        pending = False
        in_comment = False
        with open(path, encoding="utf-8", errors="replace") as fh:
            for n, raw in enumerate(fh, 1):
                if in_comment or "/*" in raw:
                    raw, in_comment = strip_block_comments(raw, in_comment)
                if START.match(raw):
                    pending, cur = True, None
                    continue
                if END.match(raw):
                    cur = None
                    continue
                line = raw.split("//")[0].strip()
                if not line or line.startswith("@"):
                    continue
                m = LABEL.match(line)
                if m:
                    lab = m.group(1) or m.group(2)
                    if pending and not lab.startswith("."):
                        cur, pending = Fn(lab, file, n), False
                        fns[cur.name] = cur
                    if cur is not None:
                        cur.labels[lab] = len(cur.ins)
                    line = line[m.end():].strip()
                    if not line:
                        continue
                if line.startswith(".") or cur is None:
                    continue
                parts = line.split(None, 1)
                comment = raw.split("//", 1)[1].strip() if "//" in raw else ""
                cur.ins.append(Ins(parts[0].lower(), parts[1] if len(parts) > 1 else "", n, file, comment))
    return fns


def effects(i: Ins) -> tuple[list[str], list[str]]:
    """(reads, writes) of one non-branch instruction, over r0-r12."""
    op, a = i.op, i.args
    if op == "movflag":
        return [], ["r0", "r1"]
    if op == "push":
        return [], []                       # saving, not using
    if op == "pop":
        return [], reglist(a)
    if op in ("cmp", "cmn", "tst"):
        return regs_of(a), []
    if op in ("str", "strb", "strh"):
        return regs_of(a), []
    if op == "stmia":
        base = a.split(",")[0].replace("!", "").strip()
        b = [base] if base in TRACK else []
        return b + reglist(a), b
    if op == "ldmia":
        base = a.split(",")[0].replace("!", "").strip()
        return [base] if base in TRACK else [], reglist(a) + ([base] if base in TRACK else [])
    ops = [x.strip() for x in a.split(",", 1)]
    if not ops or ops[0] not in TRACK:
        return [], []
    rd = ops[0]
    rest = regs_of(ops[1]) if len(ops) > 1 else []
    if op in ("mov", "mvn", "neg", "ldr", "ldrb", "ldrh", "ldrsb", "ldrsh", "adr"):
        return rest, [rd]
    if op in ("add", "sub", "lsl", "lsr", "asr", "ror", "orr", "and", "bic", "eor", "mul", "adc", "sbc"):
        nops = len(a.split(","))
        if nops >= 3:                         # rd, rs, rt/#imm
            return rest, [rd]
        return rest + [rd], [rd]              # rd, rt/#imm (read-modify-write)
    return [], []


def asm_lines(asm_dir: str):
    """(basename, line number, code without comments, `//` comment) for every non-empty line of DIR/*.s."""
    for path in sorted(glob.glob(os.path.join(asm_dir, "*.s"))):
        base = os.path.basename(path)
        in_comment = False
        with open(path, encoding="utf-8", errors="replace") as fh:
            for n, raw in enumerate(fh, 1):
                if in_comment or "/*" in raw:
                    raw, in_comment = strip_block_comments(raw, in_comment)
                line = raw.split("//")[0].strip()
                if line:
                    yield base, n, line, (raw.split("//", 1)[1].strip() if "//" in raw else "")
