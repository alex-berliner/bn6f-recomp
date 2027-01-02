#!/usr/bin/env python3
"""Compare the switches that replaced a jump table with the table in the ROM.

  tools/dispatch_check.py          every part with a "Selectors of TABLE (...; the ROM words, in order: ...)" enum, and every part that
                                   calls some of the functions of a table its original reads; exit 1 if one is wrong

The function tests only see the cases that a call selects. This reads the table itself: every entry needs a case, and the case has to
call the typed function of the part at the entry's address. It does not look at the arguments.

Without the enum (left_out()): the original loads the table's address, the C no longer names the table and calls at least one of its
functions, but not all. An entry that is left out hangs the game when a script or a state selects it (two landings, 2027-01-01). Empty
words in the middle do not end a table.
"""
from __future__ import annotations

import bisect
import re
import struct
import subprocess
import sys
from collections.abc import Iterable
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import tree  # noqa: E402

ROM = 0x08000000
BLOCK = re.compile(r"Selectors of (\w+) \(([^;]*); the ROM words, in order: ([^)]*)\)\. \*/\s*enum \{(.*?)\};", re.S)
CASE = re.compile(r"((?:case \w+:\s*(?:/\*.*?\*/\s*)?)+)(.*?)(?=\bcase \w+:|\bdefault:|\Z)", re.S)
DEFINITION = re.compile(r"^(?!static|typedef|return|else)[A-Za-z_][\w \*\n]*?\b(\w+)\([^;{}]*\)\s*(?:/\*.*?\*/\s*)?\{", re.M | re.S)

ENTRY = re.compile(r"^Next (\w+)\(void\) \{\n(.*?)^\}", re.M | re.S)
ANY_DEFINITION = re.compile(DEFINITION.pattern.replace("static|", ""), DEFINITION.flags)     # static ones too


def check(parts: dict[str, str], address: dict[str, int], rom: bytes) -> tuple[int, list[str]]:
    """(cases that are right, what is wrong)."""
    def word(at: int) -> int:
        return struct.unpack_from("<I", rom, at - ROM)[0]

    labels = {a & ~1 for a in address.values()}
    owner: dict[str, set[str]] = {}
    for part, text in parts.items():
        for m in DEFINITION.finditer(text):
            owner.setdefault(m[1], set()).add(part)
        for m in ENTRY.finditer(text):      # a second entry of the part is also a function a table can hold
            if m[1] != part:
                for name in re.findall(r"\b(\w+)\(", m[2]):
                    owner.setdefault(name, set()).add(m[1])
    good, wrong = 0, []
    for part, text in parts.items():
        for table, unit, words, body in BLOCK.findall(text):
            if table not in address:
                wrong.append(f"{part}: {table} has no address")
                continue
            noted = [int(x, 16) for x in re.findall(r"0x[0-9a-fA-F]+", words)]
            real = [word(address[table] + 4 * i) for i in range(len(noted))]
            if noted != real:
                wrong.append(f"{part}: {table} holds {', '.join(map(hex, real))}")
            end = address[table] + 4 * len(noted)
            if end not in labels and word(end) & 1 and word(end) & ~1 in labels:
                wrong.append(f"{part}: {table} goes on after its {len(noted)} noted words: {word(end):#x}")
            step = 4 if "byte offset" in unit else 1
            value = {k: int(v, 0) for k, v in re.findall(r"(\w+)\s*=\s*(\w+)", body)}
            missing = {k for k, w in enumerate(real) if w}     # a null entry has no function to call
            for m in CASE.finditer(text):
                called = {address.get(p, 0) & ~1 for c in re.findall(r"\b(\w+)\(", m[2]) for p in owner.get(c, {c})}
                for name in re.findall(r"case (\w+):", m[1]):
                    if name not in value:
                        continue
                    k, rest = divmod(value[name], step)
                    if rest or k >= len(real) or real[k] & ~1 not in called:
                        wrong.append(f"{part}: {name} does not call the function of entry {k} of {table}")
                    else:
                        good += 1
                    missing.discard(k)
            wrong += [f"{part}: entry {k} of {table} has no case" for k in sorted(missing)]
    return good, wrong


def left_out(parts: dict[str, str], address: dict[str, int], rom: bytes) -> list[str]:
    """Parts that call some functions of a table their original loads, no longer name the table, and leave others out."""
    code = {address[p] & ~1: p for p in parts if p in address}
    part_at, label_at = sorted(code), sorted({*address.values()})
    named: dict[int, list[str]] = {}
    for name, at in address.items():
        named.setdefault(at, []).append(name)
    typed: dict[str, set[str]] = {}
    for part, text in parts.items():
        for m in ANY_DEFINITION.finditer(text):
            typed.setdefault(part, set()).add(m[1])

    def after(starts: list[int], at: int) -> int:
        k = bisect.bisect_right(starts, at)
        return starts[k] if k < len(starts) else ROM + len(rom)

    def idle(at: int) -> bool:
        """The function returns at once: `bx lr`, `mov pc, lr`, or `push {lr}; pop {pc}`."""
        first, second = struct.unpack_from("<HH", rom, at - ROM)
        return first in (0x4770, 0x46F7) or (first, second) == (0xB500, 0xBD00)

    wrong = []
    for at, part in code.items():
        if not ROM <= at < ROM + len(rom):
            continue
        said = set(re.findall(r"\w+", parts[part]))
        end = min(after(part_at, at), ROM + len(rom) - 3)
        loads = [(pc, struct.unpack_from("<H", rom, pc - ROM)[0]) for pc in range(at, end, 2)]
        pools = {(pc + 4 & ~3) + 4 * (op & 0xFF) for pc, op in loads if op >> 11 == 0b01001}      # ldr rN, [pc, #...]
        for pool in sorted(x for x in pools if x < end):
            base = struct.unpack_from("<I", rom, pool - ROM)[0]
            if base & 3 or base not in named or not ROM <= base < ROM + len(rom):
                continue
            size = (min(after(label_at, base), ROM + len(rom)) - base) // 4
            words = struct.unpack_from(f"<{size}I", rom, base - ROM)
            handlers = {w & ~1 for w in words if w}
            if len(handlers) < 2 or not all(w in code for w in handlers) or any(w and not w & 1 for w in words):
                continue
            if any(n in said or f"A_{n}" in said for n in named[base]):
                continue
            handlers = {h for h in handlers if not idle(h)}
            gone = {h for h in handlers if not said & (typed.get(code[h], set()) | {code[h]})}
            if gone and len(gone) < len(handlers):
                wrong += [f"{part}: {code[h]}, entry {', '.join(str(k) for k, w in enumerate(words) if w & ~1 == h)} of {named[base][0]}, "
                          "is neither called nor is the table read" for h in sorted(gone)]
    return wrong


def tree_check(texts: Iterable[str] | None = None) -> tuple[int, list[str]]:
    """check() of the C of this tree, or of the files with these TEXTS (tools/gate.py: what is staged)."""
    nm = subprocess.run(["arm-none-eabi-nm", str(ROOT / "bn6f/bn6f.elf")], capture_output=True, text=True, check=True, timeout=60).stdout
    address = {x[2]: int(x[0], 16) for x in map(str.split, nm.splitlines()) if len(x) == 3}
    if texts is None:
        texts = [f.read_text() for f in (ROOT / "cport/src/game").rglob("*.c")]
    parts = {name: text for cut in map(tree.PART.split, texts) for name, text in zip(cut[1::2], cut[2::2])}
    rom = (ROOT / "bn6f/bn6f.gba").read_bytes()
    good, wrong = check(parts, address, rom)
    return good, wrong + left_out(parts, address, rom)


def main() -> int:
    good, wrong = tree_check()
    print("\n".join([*wrong, f"{good} cases call the function of their table entry, {len(wrong)} wrong"]))
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
