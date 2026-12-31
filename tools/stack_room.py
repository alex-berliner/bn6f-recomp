#!/usr/bin/env python3
"""The least free stack of the port during a replay. boot.c fills the stacks with a pattern; what is still there was never used.

  tools/stack_room.py ROM IWRAM_DUMP    of one replay (mgba_run --dump-ram PREFIX writes PREFIX.iwram.bin; ROM's .elf has the limits)
  tools/stack_room.py --suite DIR       the least of a suite run, from the logs that tools/verify/suite.sh left in DIR

tools/verify/lockstep.sh prints the line for every route, so each suite run records it; tools/stackuse.sh replays one trace for it.
The ROM is not changed. A route run from a handoff counts from its cold start.
"""
import re
import subprocess
import sys
from pathlib import Path

IWRAM = 0x03000000
LINE = re.compile(r"^stack room: (-?\d+) bytes free", re.M)


def symbols(elf: Path) -> dict[str, int]:
    out = subprocess.run(["arm-none-eabi-nm", str(elf)], capture_output=True, text=True, check=True, timeout=60).stdout
    return {f[2]: int(f[0], 16) for f in map(str.split, out.splitlines()) if len(f) == 3}


def lowest(iwram: bytes, start: int, end: int, pattern: bytes) -> int:
    """The first address of START..END that no longer holds PATTERN."""
    at = start
    while at < end and iwram[at - IWRAM:at - IWRAM + 4] == pattern:
        at += 4
    return at


def room(rom: Path, dump: Path) -> str:
    s, iwram = symbols(rom.with_suffix(".elf")), dump.read_bytes()
    bss = (s["__bss_end"] + 3) & ~3
    top, irq, limit = s["__sys_stack_top"], s["__irq_stack_top"], s["__sys_stack_limit"]
    used, entry = lowest(iwram, bss, top, b"\xa5" * 4), lowest(iwram, top, irq, b"\x5a" * 4)
    return (f"stack room: {used - bss} bytes free of {top - bss} (lowest sp {used:#x}; {top - used} used, gba.ld reserves {top - limit}); "
            f"IRQ frame: {entry - top} free of {irq - top}")


def suite(folder: Path) -> int:
    rows = sorted((int(m[1]), p.stem) for p in folder.glob("*.log") if (m := LINE.search(p.read_text(errors="replace"))))
    for free, name in rows[:5]:
        print(f"{free:6d} bytes free  {name}")
    print(f"{len(rows)} routes recorded")
    return 0 if rows else 1


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    if sys.argv[1] == "--suite":
        sys.exit(suite(Path(sys.argv[2])))
    print(room(Path(sys.argv[1]), Path(sys.argv[2])))
