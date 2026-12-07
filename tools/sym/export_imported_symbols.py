#!/usr/bin/env python3
"""Regenerate symbols/imported_symbols.tsv from bn6f's ELF.

The file lists every STT_FUNC symbol of the byte-matching decomp ELF, one row per address,
sorted by address: `addr<TAB>mode<TAB>name`. The address is printed as 0x%08X with the Thumb
bit cleared; mode is `thumb` when the symbol value is odd, else `arm`. tools/names.py reads it
(and the archived tools/sig/rank_meaning.py did). Rerun it (on the build host, where bn6f is built) after
bn6f renames or new disassembly.

    python3 tools/sym/export_imported_symbols.py [--elf bn6f/bn6f.elf] [--out symbols/imported_symbols.tsv]
    python3 tools/sym/export_imported_symbols.py --check     # exit 1 if the file is out of date

Symbols are read with `readelf -sW` (override the binary with --readelf, e.g. arm-none-eabi-readelf).
If two function symbols share an address the first one in the symbol table wins (the current ELF
has none).
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path
from typing import NamedTuple

ROOT = Path(__file__).resolve().parents[2]
HEADER = ("# addr\tmode\tname  (STT_FUNC from a byte-matching decomp ELF; "
          "blank name = let the finder synthesise one)")


class FuncSymbol(NamedTuple):
    addr: int  # Thumb bit cleared
    thumb: bool
    name: str


def read_func_symbols(elf: Path, readelf: str) -> list[FuncSymbol]:
    """Every STT_FUNC symbol of `elf`, one per address (first wins), sorted by address."""
    out = subprocess.run([readelf, "-sW", str(elf)], check=True, capture_output=True, text=True).stdout
    by_addr: dict[int, FuncSymbol] = {}
    for line in out.splitlines():
        cols = line.split()
        # Num: Value Size Type Bind Vis Ndx Name
        if len(cols) < 8 or cols[3] != "FUNC":
            continue
        value = int(cols[1], 16)
        sym = FuncSymbol(value & ~1, bool(value & 1), cols[7])
        by_addr.setdefault(sym.addr, sym)
    return sorted(by_addr.values())


def render(symbols: list[FuncSymbol]) -> str:
    rows = [f"0x{s.addr:08X}\t{'thumb' if s.thumb else 'arm'}\t{s.name}" for s in symbols]
    return "\n".join([HEADER, *rows]) + "\n"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--elf", type=Path, default=ROOT / "bn6f/bn6f.elf")
    ap.add_argument("--out", type=Path, default=ROOT / "symbols/imported_symbols.tsv")
    ap.add_argument("--readelf", default="readelf")
    ap.add_argument("--check", action="store_true", help="write nothing; exit 1 if --out is out of date")
    args = ap.parse_args()

    text = render(read_func_symbols(args.elf, args.readelf))
    if args.check:
        if args.out.read_text() == text:
            print(f"{args.out} is up to date")
            return 0
        print(f"{args.out} is out of date; run {Path(sys.argv[0]).name} without --check", file=sys.stderr)
        return 1
    args.out.write_text(text)
    print(f"wrote {args.out} ({text.count(chr(10)) - 1} rows)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
