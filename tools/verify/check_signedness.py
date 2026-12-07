#!/usr/bin/env python3
"""Sweep for signedness and width mismatches between readable C and the asm it replaces.

For each readable function (`Next NAME` plus the static helpers before it in its file, as
tools/check_live_regs.region cuts it) the C operations of four kinds are paired with the asm instructions
of the same kind in NAME's asm (and the asm of non-readable callees it reaches with bl / b that the C has
no call for, depth 2: code the C reimplemented inline):

  load     LD8/LD16/LD32/LDS8/LDS16(base + OFF)  vs  ldrb/ldrsb/ldrh/ldrsh/ldr [rb, #OFF] (or [rb, rm] with
           rm = #OFF set just before). Paired by OFF. LOAD-SIGN: at one offset and width the asm loads only
           signed and the C only unsigned, or the other way (a `(s8)`/`(s16)` cast right before the load or an
           s8/s16 declaration it initialises counts as signed). LOAD-WIDTH: the widths at that offset differ.
  store    ST8/ST16/ST32(base + OFF, v)  vs  strb/strh/str [rb, #OFF]. STORE-WIDTH: widths differ.
  compare  `x < K`, `<=`, `>`, `>=` with a constant K  vs  `cmp rN, #K` (or rM = #K just before) and the
           conditional branch that consumes it (bge/blt/bgt/ble/bmi/bpl signed, bhi/bls/bcs/bcc unsigned;
           beq/bne say nothing). Paired by K, K-1 or K+1 (the asm may test the opposite condition). A
           signed branch whose flags come from another instruction (`sub r0, #1; bge`) is a signed test
           against 0. CMP-SIGN: every asm candidate has the other signedness. The C side is signed when the
           left operand has an s8/s16/s32/int cast, is an LDS load, or is a variable declared s8/s16/s32/int;
           a narrow unsigned operand (u8/u16 variable, LD8/LD16) is marked `narrow` (it cannot be negative).
  shift    `x >> K`  vs  asr/lsr #K (not the `lsl #k; lsr/asr #k` extension idiom). Paired by K.
           SHIFT-SIGN: every asm candidate has the other signedness.

Operations with no candidate on the other side are counted as unchecked. Conservative and textual: the same
offset in two different structs pairs too, so flags need manual review (docs/reviews/signedness-sweep.md).

usage: tools/verify/check_signedness.py [--game DIR] [--asm DIR] [--verbose]
"""
from __future__ import annotations

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))   # tools/
import asmparse  # noqa: E402
import check_call_args as cc  # noqa: E402
import check_live_regs as clr  # noqa: E402
import funcindex  # noqa: E402

SIGNED_BR = {"bge", "blt", "bgt", "ble", "bmi", "bpl"}
UNSIGNED_BR = {"bhi", "bls", "bcs", "bcc", "bhs", "blo"}
NOFLAG = {"ldr", "ldrb", "ldrh", "ldrsb", "ldrsh", "str", "strb", "strh", "push", "pop", "nop", "b"}
LOADS = {"ldrb": (8, False), "ldrsb": (8, True), "ldrh": (16, False), "ldrsh": (16, True), "ldr": (32, False)}
STORES = {"strb": 8, "strh": 16, "str": 32}


# ── asm side ─────────────────────────────────────────────────────────────────────────────────

def imm(text: str) -> int | None:
    v = cc.eval_const(text.strip())
    return None if v is None else (v - (1 << 32) if v & 0x80000000 else v)


def recent_const(ins: list[asmparse.Ins], k: int, reg: str) -> int | None:
    """The constant REG was set to by `mov REG, #c` / `ldr REG, =c` in the 4 instructions before K."""
    for j in range(k - 1, max(-1, k - 5), -1):
        i = ins[j]
        if i.op in ("bl", "b", "bx") or i.op in asmparse.COND:
            return None
        ops = [x.strip() for x in i.args.split(",")]
        if ops and ops[0] == reg:
            if i.op == "mov" and len(ops) > 1 and ops[1].startswith("#"):
                return imm(ops[1])
            if i.op == "ldr" and len(ops) > 1 and ops[1].startswith("="):
                return imm(ops[1][1:])
            return None
    return None


def mem_offset(ins: list[asmparse.Ins], k: int, text: str) -> int | None:
    """OFF of `[rb, #OFF]`, `[rb]` (0) or `[rb, rm]` with rm a recent constant."""
    m = re.search(r"\[([^\]]*)\]", text)
    if not m:
        return None
    parts = [p.strip() for p in m.group(1).split(",")]
    if parts[0] in ("pc", "sp"):
        return None
    if len(parts) == 1:
        return 0
    if parts[1].startswith("#"):
        return imm(parts[1])
    return recent_const(ins, k, parts[1])


def nonneg_at(ins: list[asmparse.Ins], k: int, reg: str) -> bool:
    """REG at instruction K was last written (same straight-line block) by an unsigned byte/halfword load,
    a small constant, a logical shift right or a small mask: it cannot be negative."""
    for j in range(k - 1, max(-1, k - 8), -1):
        i = ins[j]
        if i.op in ("bl", "b", "bx") or i.op in asmparse.COND:
            return False
        ops = [x.strip() for x in i.args.split(",")]
        if not ops or ops[0] != reg:
            if i.op in ("pop", "ldmia") and reg in asmparse.reglist(i.args):
                return False
            continue
        if i.op in ("ldrb", "ldrh"):
            return True
        if i.op == "mov" and len(ops) > 1 and ops[1].startswith("#"):
            return True
        if i.op == "lsr" and ops[-1].startswith("#") and (imm(ops[-1]) or 0) > 0:
            return True
        if i.op == "and":
            src = ops[1] if len(ops) > 1 else ""
            c = recent_const(ins, j, src) if src in asmparse.TRACK else None
            return c is not None and 0 <= c <= 0xFFFF
        return False
    return False


class AsmOps:
    def __init__(self) -> None:
        self.loads: list[tuple[int, int, bool, str]] = []      # (off, width, signed, where)
        self.stores: list[tuple[int, int, str]] = []
        self.cmps: list[tuple[int, bool, str]] = []            # (const, signed, where)
        self.shifts: list[tuple[int, bool, str]] = []          # (k, signed, where)


def scan_fn(fn: asmparse.Fn, out: AsmOps) -> None:
    ins = fn.ins
    for k, i in enumerate(ins):
        where = i.loc()
        ops = [x.strip() for x in i.args.split(",")]
        if i.op in LOADS and "[" in i.args and "=" not in i.args:
            off = mem_offset(ins, k, i.args)
            if off is not None:
                w, s = LOADS[i.op]
                rd = ops[0]
                if w < 32 and not s and k + 2 < len(ins) and ins[k + 1].op == "lsl" and ins[k + 2].op == "asr" \
                        and ins[k + 1].args.split(",")[0].strip() == rd \
                        and imm(ins[k + 1].args.split(",")[-1]) == 32 - w == imm(ins[k + 2].args.split(",")[-1]):
                    s = True                                    # ldrb; lsl #24; asr #24: a signed load
                out.loads.append((off, w, s, where))
        elif i.op in STORES and "[" in i.args:
            off = mem_offset(ins, k, i.args)
            if off is not None:
                out.stores.append((off, STORES[i.op], where))
        elif i.op in ("asr", "lsr") and ops and ops[-1].startswith("#"):
            kk = imm(ops[-1])
            src = ops[1] if len(ops) == 3 else ops[0]
            prev = ins[k - 1] if k > 0 else None
            if prev is not None and prev.op == "lsl" and prev.args.split(",")[0].strip() == src \
                    and prev.args.split(",")[-1].strip() == ops[-1]:
                continue                                        # lsl #k; asr/lsr #k: an extension idiom
            if kk is not None:
                out.shifts.append((kk, i.op == "asr", where))
        if i.op in asmparse.COND and i.op not in ("beq", "bne", "bvs", "bvc"):
            signed = i.op in SIGNED_BR
            # the flag source: walk back over instructions that leave the flags
            j = k - 1
            while j >= 0 and (ins[j].op in NOFLAG or (ins[j].op == "mov" and any(
                    r in ins[j].args for r in ("r8", "r9", "r10", "r11", "r12", "sp", "lr")))):
                j -= 1
            if j < 0 or ins[j].op in asmparse.COND or ins[j].op in ("bl", "bx"):
                continue
            src = ins[j]
            sops = [x.strip() for x in src.args.split(",")]
            if src.op == "cmp" and len(sops) == 2:
                c = imm(sops[1]) if sops[1].startswith("#") else recent_const(ins, j, sops[1])
                if c is not None:
                    out.cmps.append((c, signed, where + (" nonneg" if nonneg_at(ins, j, sops[0]) else "")))
            elif signed and src.op != "cmn":
                out.cmps.append((0, True, where))               # sign test of a result


# ── C side ───────────────────────────────────────────────────────────────────────────────────

class COps:
    def __init__(self) -> None:
        self.loads: list[tuple[int, int, bool, int]] = []      # (off, width, signed, line)
        self.stores: list[tuple[int, int, int]] = []
        self.cmps: list[tuple[int, bool, bool, int, str]] = []  # (const, signed, narrow, line, text)
        self.shifts: list[tuple[int, bool, int, str]] = []


def c_offset(arg: str, consts: dict[str, int]) -> int | None:
    """The constant part OFF of `base + C1 + C2 ...` (all constant terms summed; the base is the one
    non-constant term), 0 for a bare variable; None when there is no single variable base."""
    a = cc.strip_parens(arg)
    parts = cc.split_top(a, ("+", "-"))
    off, bases = 0, 0
    for op_, t in parts:
        v = cc.eval_const(t.strip(), consts)
        if v is None:
            if op_ == "-" or not re.fullmatch(r"\s*(?:\(\s*u32\s*\))?\s*[A-Za-z_]\w*\s*", t):
                return None
            bases += 1
            continue
        v = v - (1 << 32) if v & 0x80000000 else v
        off += -v if op_ == "-" else v
    return off if bases == 1 else None


def declared(text: str, name: str, types: str) -> bool:
    return re.search(r"\b(?:%s)\s+(?:const\s+)?%s\b" % (types, re.escape(name)), text) is not None


def assigned_narrow(ctx: str, name: str) -> bool:
    """NAME (a u32 local) only ever holds non-negative small values: every assignment is a constant, an
    unsigned 8/16-bit load or a small mask, and it is otherwise only incremented (a counter)."""
    rhs = [ctx[m.end():ctx.find(";", m.end())] for m in re.finditer(r"(?<![\w.>])%s\s*=(?!=)" % re.escape(name), ctx)]
    if not rhs or re.search(r"(?<![\w.>])%s\s*(?:-=|--)|--\s*%s\b|&\s*%s\b(?!\s*[&=])" % ((re.escape(name),) * 3), ctx):
        return False
    for r in rhs:
        r = cc.strip_parens(r.split(",")[0].strip())
        if re.fullmatch(r"(0x[0-9a-fA-F]+|\d+)[uU]?", r) or re.fullmatch(r"LD(?:8|16)\s*\(.*\)", r, re.S):
            continue
        m = re.search(r"&\s*(0x[0-9a-fA-F]+|\d+)[uU]?\s*$", r)
        if m and int(m.group(1), 0) <= 0xFFFF:
            continue
        return False
    return True


def operand_sign(left: str, ctx: str) -> tuple[bool, bool]:
    """(signed, narrow) of a C operand text; narrow = cannot be negative (u8/u16, narrow loads, masks,
    counters)."""
    t = re.sub(r"^(?:return\b|\(+(?=\s*\())", "", left.strip()).strip()
    if re.match(r"\(\s*(?:s8|s16|s32|int|signed)\s*\)", t) or re.match(r"LDS(?:8|16)\s*\(", t):
        return True, False
    if re.match(r"\(\s*(?:u8|u16)\s*\)", t) or re.match(r"LD(?:8|16)\s*\(", t):
        return False, True
    if re.match(r"\(\s*(?:u32|unsigned|uintptr_t)\s*\)", t):
        return False, False
    s = re.sub(r"^(?:\+\+|--)|(?:\+\+|--)$", "", cc.strip_parens(t).strip()).strip()
    mcall = re.fullmatch(r"(\w+)\s*\(.*\)", s, re.S)
    if mcall:                                           # a call: the declared return type of a local helper
        mt = re.search(r"^(?:static\s+)?(?:inline\s+)?(s8|s16|s32|int|u8|u16|bool)\s+%s\s*\(" % mcall.group(1), ctx, re.M)
        if mt:
            return (mt.group(1) in ("s8", "s16", "s32", "int")), mt.group(1) in ("u8", "u16", "bool")
    if re.fullmatch(r"[A-Za-z_]\w*", s):
        if declared(ctx, s, "s8|s16|s32|int|signed|s64"):
            return True, False
        if declared(ctx, s, "u8|u16|bool") or assigned_narrow(ctx, s):
            return False, True
    m = re.search(r"&\s*(0x[0-9a-fA-F]+|\d+)[uU]?\s*\)?$", s)
    if m and int(m.group(1), 0) <= 0xFFFF:
        return False, True
    return False, False


def left_operand(text: str, idx: int) -> str:
    """The expression to the left of the operator at IDX (back to an unmatched '(' or a delimiter)."""
    depth, k = 0, idx - 1
    while k >= 0:
        ch = text[k]
        if ch == ")":
            depth += 1
        elif ch == "(":
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and (ch in ";,?:{}!=" or text.startswith("&&", k - 1) or text.startswith("||", k - 1)):
            break
        k -= 1
    return text[k + 1:idx]


CMP = re.compile(r"(?<![<>=!-])(<=|>=|<|>)(?![<>=])\s*(\(?-?\s*(?:0x[0-9a-fA-F]+|\d+|[A-Z_][A-Z0-9_]*)[uU]?\)?)")
SHR = re.compile(r">>=?\s*(0x[0-9a-fA-F]+|\d+)")


def scan_c(region: str, first_line: int, consts: dict[str, int]) -> COps:
    out = COps()
    text = region

    def line(i: int) -> int:
        return first_line + text.count("\n", 0, i)
    for m in re.finditer(r"\b(LD8|LD16|LD32|LDS8|LDS16)\s*\(", text):
        args = clr.split_args(text, m.end() - 1)
        if not args:
            continue
        off = c_offset(args[0], consts)
        if off is None:
            continue
        w = {"LD8": 8, "LD16": 16, "LD32": 32, "LDS8": 8, "LDS16": 16}[m.group(1)]
        signed = m.group(1).startswith("LDS")
        before = text[max(0, m.start() - 40):m.start()]
        if re.search(r"\(\s*s(?:8|16)\s*\)\s*\(?\s*$", before) or re.search(r"\bs(?:8|16)\s+\w+\s*=\s*$", before):
            signed = True
        out.loads.append((off, w, signed, line(m.start())))
    for m in re.finditer(r"\b(ST8|ST16|ST32)\s*\(", text):
        args = clr.split_args(text, m.end() - 1)
        if not args:
            continue
        off = c_offset(args[0], consts)
        if off is not None:
            out.stores.append((off, int(m.group(1)[2:]), line(m.start())))
    for m in CMP.finditer(text):
        if text[m.start() - 1:m.start()] in ("-",) or text.startswith("->", m.start() - 1):
            continue
        k = cc.eval_const(m.group(2).strip().strip("()").replace(" ", ""), consts)
        rhs = m.group(2).strip().strip("()").replace(" ", "")
        if k is None and rhs.startswith("-"):
            v = cc.eval_const(rhs[1:], consts)
            k = None if v is None else -v
        if k is None:
            continue
        k = k - (1 << 32) if k & 0x80000000 else k
        left = left_operand(text, m.start())
        if not left.strip() or re.search(r"\b(?:for|while|if)\s*$", left):
            continue
        # an operand inside a template/shift context is not a comparison
        signed, narrow = operand_sign(left, text)
        out.cmps.append((k, signed, narrow, line(m.start()), (left.strip() + " " + m.group(1) + " " + rhs)[-70:]))
    for m in SHR.finditer(text):
        k = int(m.group(1), 0)
        if text[m.start() - 1:m.start()] == ">":
            continue
        left = left_operand(text, m.start())
        signed, _ = operand_sign(left, text)
        out.shifts.append((k, signed, line(m.start()), (left.strip() + " >> " + m.group(1))[-60:]))
    return out


# ── pairing ──────────────────────────────────────────────────────────────────────────────────

def main() -> int:
    argv = sys.argv[1:]
    game = argv[argv.index("--game") + 1] if "--game" in argv else funcindex.GAME_DIR
    asm_dir = argv[argv.index("--asm") + 1] if "--asm" in argv else os.path.join(funcindex.ROOT, "bn6f", "asm")
    verbose = "--verbose" in argv
    cc.load_consts()
    fns = asmparse.parse_asm(asm_dir)
    readable = funcindex.readable_functions(game)
    stats = {k: [0, 0] for k in ("load", "store", "compare", "shift")}      # [paired, unchecked]
    flags: list[str] = []
    files: dict[str, cc.CFile] = {}
    for name, path in sorted(readable.items()):
        fn = fns.get(name)
        if fn is None:
            continue
        if path not in files:
            files[path] = cc.CFile(path)
        cf = files[path]
        reg = clr.region(cf.text, name)
        if reg is None:
            continue
        body, first = reg
        base = os.path.basename(path)
        consts = dict(cf.local_consts)
        a = AsmOps()
        scan_fn(fn, a)
        called = set(re.findall(r"\bGUEST_CALL\s*\(\s*(\w+)", body)) | {
            w.callee for wn, w in cf.wrappers.items() if re.search(r"\b%s\s*\(" % wn, body)}
        seen = {name}
        frontier = [fn]
        for _depth in range(2):                                 # callees the C reimplemented inline
            nxt = []
            for f_ in frontier:
                for i in f_.ins:
                    if i.op in ("bl", "b") and i.args:
                        t = i.args.split()[0]
                        if t in fns and t not in seen and t not in called and t not in readable:
                            seen.add(t)
                            scan_fn(fns[t], a)
                            nxt.append(fns[t])
            frontier = nxt
        c = scan_c(body, first, consts)

        # loads / stores by offset
        for kind, cl, al in (("load", c.loads, a.loads), ("store", c.stores, a.stores)):
            for item in cl:
                off, w = item[0], item[1]
                cands = [x for x in al if x[0] == off]
                if not cands:
                    stats[kind][1] += 1
                    continue
                stats[kind][0] += 1
                widths = {x[1] for x in cands}
                if w not in widths:
                    if w == 32 and kind == "load":
                        continue
                    where = cands[0][-1]
                    flags.append(f"{kind.upper()}-WIDTH {name} C {base}:{item[-1]} {('LD' if kind == 'load' else 'ST')}{w} "
                                 f"off={off:#x} asm widths {sorted(widths)} at {where}")
                    continue
                if kind == "load" and w < 32:
                    signs = {x[2] for x in cands if x[1] == w}
                    if len(signs) == 1 and item[2] not in signs:
                        where = [x[3] for x in cands if x[1] == w][0]
                        flags.append(f"LOAD-SIGN {name} C {base}:{item[3]} {'signed' if item[2] else 'unsigned'} {w}-bit "
                                     f"off={off:#x} asm {'ldrs' if True in signs else 'ldr'}{'b' if w == 8 else 'h'} at {where}")
        # compares
        for k, s, narrow, ln, txt in c.cmps:
            cands = [x for x in a.cmps if x[0] in (k - 1, k, k + 1)]
            if not cands:
                stats["compare"][1] += 1
                continue
            stats["compare"][0] += 1
            if all(x[1] != s for x in cands):
                safe = narrow or (not s and all(x[2].endswith(" nonneg") for x in cands))
                flags.append(f"CMP-SIGN{'(nonneg)' if safe else ''} {name} C {base}:{ln} "
                             f"{'signed' if s else 'unsigned'}{' narrow' if narrow else ''} "
                             f"`{txt}` asm {'signed' if cands[0][1] else 'unsigned'} branch at {cands[0][2]}")
        for k in sorted({x[0] for x in c.shifts}):
            cs = [x for x in c.shifts if x[0] == k]
            cands = [x for x in a.shifts if x[0] == k]
            if not cands:
                stats["shift"][1] += len(cs)
                continue
            stats["shift"][0] += len(cs)
            n_asr = sum(1 for x in cands if x[1])
            n_signed = sum(1 for x in cs if x[1])
            # every C shift of one kind has no asm partner of that kind, or the C has more signed (unsigned)
            # shifts by K than the asm has asr (lsr) and fewer of the other: one of them has the wrong kind
            if (n_signed > n_asr and len(cs) - n_signed < len(cands) - n_asr) or \
                    (len(cs) - n_signed > len(cands) - n_asr and n_signed < n_asr):
                want_signed = n_signed > n_asr
                for _, s_, ln, txt in [x for x in cs if x[1] == want_signed]:
                    flags.append(f"SHIFT-SIGN {name} C {base}:{ln} {'signed' if s_ else 'unsigned'} `{txt}` "
                                 f"asm by #{k}: {n_asr} asr, {len(cands) - n_asr} lsr (C {n_signed} signed, "
                                 f"{len(cs) - n_signed} unsigned) at {cands[0][2]}")
        if verbose:
            print(f"FN {name} loads {len(c.loads)}/{len(a.loads)} stores {len(c.stores)}/{len(a.stores)} "
                  f"cmps {len(c.cmps)}/{len(a.cmps)} shifts {len(c.shifts)}/{len(a.shifts)}")
    for f_ in flags:
        print(f_)
    print("# " + ", ".join(f"{k}: {v[0]} paired, {v[1]} unchecked" for k, v in stats.items())
          + f"; flags {len(flags)}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
