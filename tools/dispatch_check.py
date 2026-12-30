#!/usr/bin/env python3
"""Compare the switches that replaced a jump table with the table in the ROM.

  tools/dispatch_check.py          every part with a "Selectors of TABLE (...; the ROM words, in order: ...)" enum; exit 1 if one is wrong

The function tests only see the cases that a call selects. This reads the table itself: every entry needs a case, and the case has to
call the typed function of the part at the entry's address. It does not look at the arguments.
"""
from __future__ import annotations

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


def check(parts: dict[str, str], address: dict[str, int], rom: bytes) -> tuple[int, list[str]]:
    """(cases that are right, what is wrong)."""
    def word(at: int) -> int:
        return struct.unpack_from("<I", rom, at - ROM)[0]

    owner: dict[str, set[str]] = {}
    for part, text in parts.items():
        for m in DEFINITION.finditer(text):
            owner.setdefault(m[1], set()).add(part)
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
            step = 4 if "byte offset" in unit else 1
            value = {k: int(v, 0) for k, v in re.findall(r"(\w+)\s*=\s*(\w+)", body)}
            missing = set(range(len(real)))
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


def tree_check(texts: Iterable[str] | None = None) -> tuple[int, list[str]]:
    """check() of the C of this tree, or of the files with these TEXTS (tools/gate.py: what is staged)."""
    nm = subprocess.run(["arm-none-eabi-nm", str(ROOT / "bn6f/bn6f.elf")], capture_output=True, text=True, check=True, timeout=60).stdout
    address = {x[2]: int(x[0], 16) for x in map(str.split, nm.splitlines()) if len(x) == 3}
    if texts is None:
        texts = [f.read_text() for f in (ROOT / "cport/src/game").glob("*.c")]
    parts = {name: text for cut in map(tree.PART.split, texts) for name, text in zip(cut[1::2], cut[2::2])}
    return check(parts, address, (ROOT / "bn6f/bn6f.gba").read_bytes())


def main() -> int:
    good, wrong = tree_check()
    print("\n".join([*wrong, f"{good} cases call the function of their table entry, {len(wrong)} wrong"]))
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
