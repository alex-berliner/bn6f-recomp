#!/usr/bin/env python3
"""tools/rom_refs.py ADDR...: every place in bn6f/bn6f.gba that could refer to a code address, by brute force.

For each ADDR (a THUMB function start or any code address) it scans the whole ROM, data included, at every 2-byte
offset for: the 32-bit word ADDR or ADDR|1 (a pointer, a literal, or script bytecode at any alignment); a THUMB bl
pair whose target is ADDR; a THUMB b (11-bit) or b<cond> (8-bit) whose target is ADDR; a THUMB ldr rd, [pc, #imm] that loads the word at ADDR
(for a literal-pool or table label). Data that happens to decode as a
branch shows up too, so a hit is a candidate to read, and no hit means no direct reference anywhere in the ROM (a
computed address, base label plus offset, stays possible and needs reading the code around the address).
Used by the `unreachable` proofs of docs/reviews/never-run-roots.md.
"""
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
rom = open(os.path.join(ROOT, "bn6f", "bn6f.gba"), "rb").read()
N = len(rom)
halves = struct.unpack_from(f"<{N // 2}H", rom)


def scan(a: int):
    out = []
    for v in (a, a | 1):
        b = struct.pack("<I", v)
        i = rom.find(b)
        while i != -1:
            out.append(("word", 0x08000000 + i))
            i = rom.find(b, i + 1)
    for k in range(len(halves) - 1):
        h = halves[k]
        pc = 0x08000000 + 2 * k
        if h & 0xF800 == 0xF000 and halves[k + 1] & 0xF800 in (0xF800, 0xE800):
            off = ((h & 0x7FF) << 12) | ((halves[k + 1] & 0x7FF) << 1)
            if off & 0x400000:
                off -= 0x800000
            if pc + 4 + off == a:
                out.append(("bl", pc))
        elif h & 0xF800 == 0xE000:
            off = (h & 0x7FF) << 1
            if off & 0x800:
                off -= 0x1000
            if pc + 4 + off == a:
                out.append(("b", pc))
        elif h & 0xF800 == 0x4800:
            if ((pc + 4) & ~3) + 4 * (h & 0xFF) == a:
                out.append(("ldr-pc", pc))
        elif h & 0xF000 == 0xD000 and (h >> 8) & 0xF < 0xE:
            off = (h & 0xFF) << 1
            if off & 0x100:
                off -= 0x200
            if pc + 4 + off == a:
                out.append(("bcc", pc))
    return sorted(set(out), key=lambda t: t[1])


if __name__ == "__main__":
    for x in sys.argv[1:]:
        a = int(x, 16) & ~1
        hits = scan(a)
        print(f"0x{a:08X}: " + (", ".join(f"{k} at 0x{p:08X}" for k, p in hits) or "no reference"))
