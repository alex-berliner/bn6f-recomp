#!/usr/bin/env python3
"""Which GUI sprite entity types (off_804646C index = the entity's type byte) any code can spawn, and from where.

  tools/gui_spawn_types.py            one line per type: the functions that spawn it
  tools/gui_spawn_types.py --unresolved   only the call sites whose type the scan cannot read

An entity's type is written only by battle_initEmotionTableEntry_8046670 (r0 = type). Its callers either load r0
with `mov r0, #imm`, or go through battle_spawnEStructRecordsFromTable_80465A0, whose r0 is a 0xFF-terminated table of
{type, slot, u16} records loaded with `ldr r0, =LABEL`. A site that gets r0 any other way is printed as unresolved:
those (event scripts, tables passed in by the caller) are resolved by hand in docs/reviews/never-run-roots.md.
"""
import collections
import glob
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROM = open(os.path.join(ROOT, "bn6f", "bn6f.gba"), "rb").read()
FUNC = re.compile(r"^([A-Za-z_][A-Za-z_0-9]*):")
R0 = re.compile(r"\s+(mov|ldr|ldrb|ldrh|add|sub|lsl|lsr) r0, (.*?)\s*(//.*)?$")


def symbols() -> dict[str, int]:
    out = subprocess.run(["arm-none-eabi-nm", os.path.join(ROOT, "bn6f", "bn6f.elf")], capture_output=True, text=True,
                         check=True).stdout
    return {p[2]: int(p[0], 16) for p in (line.split() for line in out.splitlines()) if len(p) == 3}


def table_types(address: int) -> list[int]:
    offset, types = address - 0x08000000, []
    while ROM[offset] != 0xFF and len(types) < 64:
        types.append(ROM[offset])
        offset += 4
    return types


def main() -> None:
    syms = symbols()
    spawns: dict[int, set[str]] = collections.defaultdict(set)
    unresolved = []
    for path in sorted(glob.glob(os.path.join(ROOT, "bn6f", "asm", "*.s"))):
        lines = open(path).read().split("\n")
        func = None
        for index, line in enumerate(lines):
            match = FUNC.match(line)
            if match and not match.group(1).startswith(("loc_", "locret_")):
                func = match.group(1)
            direct = re.search(r"\bbl battle_initEmotionTableEntry_8046670\b", line)
            table = re.search(r"\bbl battle_spawnEStructRecordsFromTable_80465A0\b", line)
            if not (direct or table):
                continue
            source = None
            for back in range(index - 1, max(index - 15, 0), -1):
                literal = re.search(r"ldr r0, (?:\w+ // )?=(\w+)", lines[back])
                if table and literal:
                    source = ("table", literal.group(1))
                    break
                move = R0.match(lines[back])
                if move:
                    source = ("imm", int(move.group(2)[1:], 0)) if move.group(1) == "mov" and move.group(2).startswith("#") \
                        else ("other", f"{move.group(1)} r0, {move.group(2)}")
                    break
            where = f"{func} ({os.path.basename(path)}:{index + 1})"
            if direct and source and source[0] == "imm":
                spawns[source[1]].add(f"{func} mov #imm")
            elif table and source and source[0] == "table" and source[1] in syms:
                for kind in table_types(syms[source[1]]):
                    spawns[kind].add(f"{func} {source[1]}")
            else:
                unresolved.append(f"{where}: r0 from {source[1] if source else 'nothing found'}")
    if "--unresolved" not in sys.argv:
        for kind in range(0x42):
            print(f"{kind:#04x}\t{', '.join(sorted(spawns[kind])) if kind in spawns else '-'}")
    print("unresolved sites:")
    for line in unresolved:
        print("  " + line)


if __name__ == "__main__":
    main()
