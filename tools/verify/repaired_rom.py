#!/usr/bin/env python3
"""The original game as the routes compare with it: bn6f.gba with the faults of docs/ORIGINAL_BUGS.md repaired that would otherwise show as
differences along whole routes. bn6f and its ROM stay as they are; the copy goes to build/repaired (git-ignored), with a link to the ELF,
because no address changes: each repair fits in the place of the code it repairs.

    python3 tools/verify/repaired_rom.py        make it if it is missing or old, and print its path (tools/verify/lockstep.sh does)

The function test has the same repairs in tools/lifter/repairs.txt."""

import os
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import gamepaths

ROOT = Path(__file__).resolve().parents[2]
BASE = 0x08000000


def bl(at: int, to: int) -> list[int]:
    """The two halfwords of a THUMB `bl TO` at AT."""
    d = to - (at + 4)
    return [0xF000 | d >> 12 & 0x7FF, 0xF800 | d >> 1 & 0x7FF]


# (number in docs/ORIGINAL_BUGS.md, ROM address, the original's halfwords, the repaired ones)
REPAIRS: list[tuple[int, int, list[int], list[int]]] = [
    # object_updateCollisionPanels_300777C, which the game copies to IWRAM from 0x081D7C7C
    (22, 0x081D7C80, [0xB401], [0xB408]),                       # push {r3}, its caller's r8, for push {r0}
    (22, 0x081D7D04, [0x1C38, 0x4641], [0x1C30, 0x1C39]),       # refresh the panel (r6, r7) for (r7, r8)
    # battle_addDriftToBg3Scroll_804CE0C
    (24, 0x0804CE10, [0x7809, 0x784A], [0x784A, 0x7809]),       # load both bytes of the table, the one at its start last
    # battle_applyNaviStartupState_8013892: push {r4, r7} before the barrier's number goes to r4, and pop both after the spawn
    (92, 0x080138E2, [0xBC10, 0xB480, 0x6DA8, 0x2760, 0x183F], [0xBC01, 0xB490, 0x0004, 0x6DAF, 0x3760]),
    (92, 0x080138F0, [0xBC80], [0xBC90]),
    # object_presentCollisionData
    (25, 0x0801A022, [0x6561], [0x6560]),                       # str r0, the joined flags, for str r1
    # battle_findApproachPanelTowardEnemy: the search for the enemy returns with Z set when there is none, so `beq` to the return fits once
    # `sub r0, r0, r1` stands for the compare and for the `mov r0, #0` of the same row
    (83, 0x0810A226,
     [0x7CC0, 0x7CE9, 0x4288, 0xD002, 0xDB03, 0x3101, 0xE002, 0x2000, 0xE00C],
     [0xD014, 0x7CC0, 0x7CE9, 0x1A40, 0xD010, 0xDB02, 0x3101, 0xE001, 0x46C0]),
    # object_setupVariantSprite: r2 still holds the side (times 4) where the code tests r6
    (100, 0x0811D84A, [0x4236], [0x4212]),                      # tst r2, r2 for tst r6, r6
    # battle_runPwrAtkStep: load the AI data from the object again. Room: r1 is 1 already, so `strb r1` needs no `mov r0, #1`
    (101, 0x080EADBC,
     [0x8CA0, 0x2101, 0x4208, 0xD001, 0x2001, 0x7138],
     [0x6DA8, 0x8C80, 0x2101, 0x4208, 0xD000, 0x7139]),
]


def spawn_repair(rom: bytes) -> tuple[int, int, list[int], list[int]]:
    """Bug 23, battleObject_beginDestructionSequence_801746E: keep the position over the first spawn. The room for the push and the pop
    comes from two `mov r0, #0` that repeat the one before."""
    at, old = 0x08017476, list(struct.unpack_from("<21H", rom, 0x17476))

    def target(i: int) -> int:
        hi, lo = old[i] & 0x7FF, old[i + 1] & 0x7FF
        return at + 2 * i + 4 + ((hi << 12 | lo << 1) ^ 0x400000) - 0x400000

    sound, spawn = target(11), target(17)
    assert old[0] == 0x2002 and [old[2], old[4], old[7]] == [0x2000] * 3 and target(19) == spawn, "not the function expected"
    new = [*old[:4], *old[5:7], *old[8:11]]                     # without the second and the third `mov r0, #0`
    new += bl(at + 2 * len(new), sound) + old[13:17]            # the sound; r1 to r3 = position, r4 = 3
    new += [0xB40E] + bl(at + 2 * len(new) + 2, spawn)          # push {r1-r3}; spawn
    new += [0xBC0E] + bl(at + 2 * len(new) + 2, spawn)          # pop {r1-r3}; spawn
    return 23, at, old, new


def repaired(rom: bytes) -> bytes:
    out = bytearray(rom)
    for number, at, old, new in [*REPAIRS, spawn_repair(rom)]:
        if len(old) != len(new) or struct.unpack_from(f"<{len(old)}H", rom, at - BASE) != tuple(old):
            sys.exit(f"repaired_rom.py: the ROM does not hold what bug {number} expects at {at:#x}")
        struct.pack_into(f"<{len(new)}H", out, at - BASE, *new)
    return bytes(out)


def main() -> None:
    source = Path(gamepaths.ORIG_ROM)
    folder = ROOT / "build/repaired"
    path, elf = folder / "bn6f.gba", folder / "bn6f.elf"
    want = repaired(source.read_bytes())
    if not path.exists() or path.read_bytes() != want:
        folder.mkdir(parents=True, exist_ok=True)
        new = folder / f"new.{os.getpid()}"                     # several routes start at once
        new.write_bytes(want)
        new.replace(path)
    if not elf.exists():
        new = folder / f"elf.{os.getpid()}"
        new.symlink_to(source.with_suffix(".elf"))
        new.replace(elf)
    print(path)


if __name__ == "__main__":
    main()
