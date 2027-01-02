#!/usr/bin/env python3
"""Prove that `t[x / sizeof(*t)]` names the element the original read: the byte offset x must be a multiple of the
element size on every path.

  tools/verify/check_byte_offsets.py [FILE.c ...]     every use in cport/src/game (or FILEs) with its verdict
  tools/verify/check_byte_offsets.py --check [...]    exit 1 when a use is neither proved nor in the reasons file

The original reads `ldr r0,[table,x]`. At an unaligned address the ARM7TDMI rotates the word, so for x = 1 it reads
another value than t[1 / 4] = t[0] (off_81190F4, a byte table read as words: beastsp_r6a, 2026-12-21). The host test
does not hold a port to a misaligned random input, so it cannot see this.

Proof: the largest power of two that divides x, from the C of the function (multiple()): constants, + - * << & | ?:,
casts, and the names it is built on, each with every value the function gives it. What this cannot prove comes from
another function (a parameter, a field, a call); it needs a line in tools/verify/byte_offsets.tsv: function, table, the
multiple, and why, from the writers in bn6f. Tables of bytes need no proof; tables of code addresses (jump tables) neither: the original
branches to the word it reads.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import data_types  # noqa: E402
import struct_pass as sp  # noqa: E402

REASONS = Path(__file__).with_name("byte_offsets.tsv")
USE = re.compile(r"/\s*(?:\(u32\)\s*)?sizeof\s*\(\s*\*\s*(\w+)\s*\)")
CAST = re.compile(r"\(\s*(?:u8|u16|u32|s8|s16|s32|int|unsigned|uintptr_t)\s*\)\s*")
ANY = 1 << 16       # the multiple of 0


def low(n: int) -> int:
    n &= 0xFFFFFFFF
    return n & -n if n else ANY


class Prover:
    """The function body B[lo:hi] of TEXT (blanked twin B) with the constants it can name."""

    def __init__(self, part: str, b: str, lo: int, hi: int):
        """PART: the text whose constants the function can name (its part of the file)."""
        self.b, self.lo, self.hi, self.part = b, lo, hi, part
        m = sp.model()
        self.args = ({**sp.local_defines(part), **data_types.enum_constants(part), **self.consts(part)}, m.defines,
                     data_types.label_addresses(), m.offsets)
        self.busy: set[str] = set()

    @staticmethod
    def consts(text: str) -> dict[str, int]:
        return {x[1] or x[3]: int(x[2] or x[4], 0) for x in re.finditer(r"\bconst\s+(?:u32|s32|u16|u8|int)\s+(\w+)\s*=\s*(0[xX][0-9A-Fa-f]+|\d+)[uU]?\s*;"
                                                  r"|^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+\(?(0[xX][0-9A-Fa-f]+|\d+)[uU]?\)?[ \t]*(?:/\*.*)?$", text, re.M)}

    def multiple(self, a: int, z: int) -> int:
        """The largest power of two known to divide the value of B[a:z]."""
        a, z = sp.strip_range(self.b, a, z)
        b = self.b
        if a >= z:
            return 1
        v = data_types.const_value(b[a:z], *self.args)
        if v is not None:
            return low(v)
        if b[a] == "(" and sp.match_paren(b, a) == z - 1:
            return self.multiple(a + 1, z - 1)
        q = self.top(a, z, "?")
        if q is not None:
            c = self.top(q + 1, z, ":", last=True)
            return min(self.multiple(q + 1, c), self.multiple(c + 1, z)) if c is not None else 1
        for ops in (("|", "^"), ("&",), ("<<", ">>"), ("+", "-"), ("*", "/", "%")):
            at = max(((k, op) for op in ops if (k := self.top(a, z, op, last=True)) is not None), default=None)
            if at is None:
                continue
            k, op = at
            x, y = (a, k), (k + len(op), z)
            if op == "<<":
                n = data_types.const_value(b[slice(*y)], *self.args)
                return min(ANY, self.multiple(*x) << n) if n is not None and 0 <= n < 32 else self.multiple(*x)
            if op == "*":
                return min(ANY, self.multiple(*x) * self.multiple(*y))
            if op == "&":
                return max(self.multiple(*x), self.multiple(*y))
            if op in ("+", "-", "|", "^", "%"):
                return min(self.multiple(*x), self.multiple(*y))
            return 1
        c = CAST.match(b, a)
        if c and c.end() < z:
            return min(self.multiple(c.end(), z), 1 << 8)     # a cast to u8 keeps the low bits
        n = b[a:z].strip()
        return self.name(n) if re.fullmatch(r"[A-Za-z_]\w*", n) else 1

    def top(self, a: int, z: int, op: str, last: bool = False) -> int | None:
        """The position of the binary operator OP outside brackets in B[a:z]."""
        b, depth, hit, k = self.b, 0, None, a
        while k < z:
            c = b[k]
            if c in "([{":
                depth += 1
            elif c in ")]}":
                depth -= 1
            elif depth == 0:
                two = b[k:k + 2]
                if two in ("->", "&&", "||", "==", "!=", "<=", ">=") or (two in ("<<", ">>") and op != two):
                    if two in ("&&", "||", "==", "!=", "<=", ">=") and op == "&":
                        return None
                    k += 2
                    continue
                if b.startswith(op, k) and b[a:k].strip() and b[a:k].rstrip()[-1] not in "+-*/%&|^?:(<>=,":
                    if not last:
                        return k
                    hit = k
                    k += len(op)
                    continue
            k += 1
        return hit

    def name(self, n: str) -> int:
        """Every value the function gives the local N (a parameter, or a local whose address is taken, is unknown)."""
        body = self.b[self.lo:self.hi]
        if n in self.busy:
            return ANY                       # its own earlier value: the other values decide
        rx = re.escape(n)
        if re.search(rf"(?:\+\+|--|(?<![&\w)\]]\s)(?<![&\w)\]])&)\s*{rx}\b|(?<![\w.>]){rx}\s*(?:\+\+|--|/=|%=|>>=|\^=)", body):
            return 1
        self.busy.add(n)
        try:
            got = self.arguments(n)
            for m in re.finditer(rf"(?<![\w.>]){rx}\s*([-+|&*]|<<)?=(?!=)", body):
                at = self.lo + m.end()
                v = self.multiple(at, self.end(at))
                if m[1] in ("&", "*", "<<"):
                    continue                 # keeps every factor of two the old value has
                got.append(v)
            return min(got) if got else 1
        finally:
            self.busy.discard(n)

    def arguments(self, n: str) -> list[int]:
        """The multiples of what the calls in this part pass for the parameter N ([]: N is no parameter). A function that
        another part can call (not static) is unknown."""
        sig = re.search(r"((?:static\s[^;{}()]*?)?)\b(\w+)\s*\(([^()]*)\)\s*$", self.b[:self.lo])
        if not sig:
            return []
        names = [re.sub(r".*?(\w+)\s*$", r"\1", p.strip(), flags=re.S) for p in sig[3].split(",")]
        if n not in names:
            return []
        import lint
        got = []
        for fn in lint.scan_file("part.c", self.part) if "static" in sig[1] else []:
            lo, hi = fn.body[0], fn.body[1] + 1
            for c in re.finditer(rf"(?<![\w.>]){re.escape(sig[2])}\s*\(", self.b[lo:hi]):
                at = lo + c.end() - 1
                args = sp.split_top(self.b, at + 1, sp.match_paren(self.b, at))
                if len(args) != len(names):
                    return [1]
                pv = Prover(self.part, self.b, lo, hi)
                pv.busy = set(self.busy) if lo == self.lo else set()
                got.append(pv.multiple(*args[names.index(n)]))
        return got or [1]

    def end(self, at: int) -> int:
        """The end of an assigned value: `;`, or `,` and `)` outside brackets (a for header, a declaration list)."""
        depth = 0
        for k in range(at, self.hi):
            c = self.b[k]
            if c in "([{":
                depth += 1
            elif c in ")]}":
                if depth == 0:
                    return k
                depth -= 1
            elif c in ";," and depth == 0:
                return k
        return self.hi


def element(table: str, text: str) -> tuple[int, str]:
    """(element size, shape) of TABLE: a declared data label, or a local pointer to code addresses."""
    d = data_types.declared().get(table)
    if d:
        size = sp.SCALAR[d.ctype][0] // 8 if d.ctype in sp.SCALAR else d.stride or 4
        return size, d.shape
    m = re.search(rf"\b(u8|s8|u16|s16|u32|s32)\s+(?:const\s*)?\*?\s*(?:const\s+)?{re.escape(table)}\b", text)
    size = sp.SCALAR[m[1]][0] // 8 if m else 4
    labels = pointed_labels(table, text)
    return size, "jump table" if size == 4 and labels and all(code_table(x) for x in labels) else "local"


def pointed_labels(table: str, text: str) -> set[str]:
    """The data labels the local pointer TABLE is given: assigned, or passed by the calls of its function in TEXT."""
    b, out = sp.blank(text), set()
    for m in re.finditer(rf"\b{re.escape(table)}\s*=(?!=)([^;]+);", b):
        out |= set(re.findall(r"\b(?:A_)?(\w+)\b", m[1])) & data_types.label_addresses().keys()
    for f in re.finditer(r"\b(\w+)\s*\(([^()]*)\)\s*\{", b):
        names = [re.sub(r".*?(\w+)\s*$", r"\1", p.strip(), flags=re.S) for p in f[2].split(",")]
        if table not in names:
            continue
        for c in re.finditer(rf"\b{re.escape(f[1])}\s*\(", b):
            args = sp.split_top(b, c.end(), sp.match_paren(b, c.end() - 1))
            if c.start() != f.start() and len(args) == len(names):
                x, y = args[names.index(table)]
                words = set(re.findall(r"\w+", b[x:y]))
                for w in list(words):            # `#define AI_STEP_TABLE A_off_8129AB0`
                    words |= {w for d in re.findall(rf"^[ \t]*#[ \t]*define[ \t]+{w}[ \t]+(.*)$", text, re.M) for w in re.findall(r"\w+", d)}
                out |= {w.removeprefix("A_") for w in words} & data_types.label_addresses().keys()
    return out


def code_table(label: str) -> bool:
    at = data_types.label_addresses()[label] - data_types.ROM_BASE
    return 0 <= at < len(data_types.rom()) and bool(data_types.code_pointer(int.from_bytes(data_types.rom()[at:at + 4], "little")))


def uses(text: str) -> list[tuple[str, str, int, str, int, str, int]]:
    """(function, table, element size, shape, line, offset text, proved multiple) of each use in TEXT."""
    out: list = []
    if not USE.search(text):
        return out
    starts = [m.start() for m in re.finditer(r"^/\* ── \w+ ── \*/", text, re.M)] or [0]
    for a, z in zip(starts, starts[1:] + [len(text)]):
        if USE.search(text, a, z):
            out += [(*u[:4], u[4] + text.count("\n", 0, a), *u[5:]) for u in part_uses(text[a:z])]
    return out


def part_uses(text: str) -> list[tuple[str, str, int, str, int, str, int]]:
    import lint
    b, out = sp.blank(text), []
    for fn in lint.scan_file("part.c", text):
        lo, hi = fn.body[0], fn.body[1] + 1
        if not USE.search(b, lo, hi):
            continue
        pv = Prover(text, b, lo, hi)
        for m in USE.finditer(b, lo, hi):
            size, shape = element(m[1], text)
            k, depth = m.start() - 1, 0          # the dividend: back to the bracket or operator that opens it
            while k > lo:
                c = b[k]
                if c in ")]}":
                    depth += 1
                elif c in "([{":
                    if depth == 0:
                        break
                    depth -= 1
                elif depth == 0 and (c in "+,;=?:" or c == "-" and b[k + 1] != ">"):
                    break
                k -= 1
            out.append((fn.name, m[1], size, shape, text.count("\n", 0, m.start()) + 1, " ".join(text[k + 1:m.start()].split()),
                        pv.multiple(k + 1, m.start())))
    return out


def reasons() -> dict[tuple[str, str], tuple[int, str]]:
    out = {}
    if REASONS.exists():
        for line in REASONS.read_text().splitlines():
            f = line.split("\t")
            if len(f) == 4 and not line.startswith("#"):
                out[f[0], f[1]] = (int(f[2]), f[3])
    return out


def verdict(use, why: dict) -> str:
    fn, table, size, shape, _, _, mult = use
    if size == 1 or shape == "jump table":
        return "no proof needed"
    if mult >= size:
        return "proved"
    r = why.get((fn, table))
    return "reason" if r and r[0] % size == 0 else "UNPROVED"


def problems(code: str) -> list[str]:
    """The uses in a candidate part that are neither proved nor in the reasons file, for its test report."""
    if not USE.search(code):
        return []
    why = reasons()
    return [f"`{u[1]}[{u[5]} / sizeof(*{u[1]})]` in {u[0]}" for u in part_uses(code) if verdict(u, why) == "UNPROVED"]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", type=Path)
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    why, count, bad = reasons(), {}, 0
    for f in a.files or sorted((ROOT / "cport" / "src" / "game").rglob("*.c")):
        for u in uses(f.read_text(errors="replace")):
            v = verdict(u, why)
            count[v] = count.get(v, 0) + 1
            if v == "UNPROVED":
                bad += 1
                print(f"{f.name}:{u[4]} {u[0]}: {u[1]}[{u[5]} / {u[2]}] ({u[3]}): the offset is a multiple of {u[6]} at most by this function")
    print("; ".join(f"{k} {n}" for k, n in sorted(count.items())))
    return 1 if a.check and bad else 0


if __name__ == "__main__":
    sys.exit(main())
