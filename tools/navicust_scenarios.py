#!/usr/bin/env python3
"""NaviCust scenarios: boss scenarios (docs/workflows/scenario.md, kind `navicust`) that replace MegaMan's installed NaviCust
programs before the map change that applies them, so the program handlers (navicust_jt_NCPs), the bug handlers (byte_813CC18)
and the battle effects of the programs (Shield, Reflect, AntiDmg as B+LEFT, SuperArmor, Custom1, ...) run.

  tools/navicust_scenarios.py show [PLAN...]      the plans: slots, command line, the bug counters the game will compute
  tools/navicust_scenarios.py write [PLAN...]     write tools/traces/scenarios/scn_nc_PLAN.toml

The storage (symbols/db/unk_200414C.yaml, unk_2004190.yaml): the board 0x0200414C, u8[7][7] at [y*7+x], each cell the placed
slot + 1; the placed programs 0x02004190, 49 slots x 8 bytes {u16 prog, u8 0, u8 x, u8 y, u8 rot, u8 compressed, u8 0}.
prog = 4 * program + variant indexes the 16-byte ROM entries at 0x0813944C {b0 family, b1 type (0 program, 1 plus part),
b2, b3 colour, b4 bug category, ..., +8 shape, +12 compressed shape}; the handler is navicust_jt_NCPs[prog >> 2].

applyNaviStatsMaybe_813C458 (from reloadCurNaviStatBoosts_813c3ac: EnterMap and other map/PET resets, MegaMan only) rebuilds
from the two arrays and nothing else: battle_initState_813BBD4 recomputes the bug counters 0x0200431C[1..12] and the run lists,
applyNavicustPrograms_813C684 calls the handlers, sub_813CBCC the bug handlers byte_813CC18[16 * category + 4 * min(count, 3)].
This file's layouts give each program one board cell (row 3 is the command line) or none (a "phantom" slot centred at
x = y = 20, whose shape lands outside the 7x7 board): the reload reads only which slot a cell holds, so the counters are exact.
"""
from __future__ import annotations

import argparse
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import gamepaths                                               # noqa: E402

SCENARIOS = os.path.join(ROOT, "tools", "traces", "scenarios")
BOARD, SLOTS, NSLOTS = 0x0200414C, 0x02004190, 49
ENTRIES = 0x0013944C                                          # StructArr_813944C (ROM offset)
BOARD_TYPES = 0x0013B3AE                                      # byte_813B3AE: the board cell types of key item 0x71 = 2 (5x5 board)
NEIGHBOUR_MASK = 0x0013C640                                   # byte_813C640: 0xFF where a cell is never a neighbour (the border)
PHANTOM = 20                                                  # x = y of a slot with no cell: its shape misses the board
NAMES = ("sub0 SuperArmor Custom1 Custom2 MegFldr1 MegFldr2 GigFldr1 FstBarr Shield Reflect AntiDmg FlotShoe AirShoes "
         "UnderSht ChpShufl NumbrOpn SneakRun OilBody Fish Battery Jungle Collect Millions Humor Poem SlipRunr AutoHeal "
         "BustPack BodyPack FldrPak1 FldrPak2 BugStop Rush Beat Tango AttackPlus1 SpeedPlus1 ChargePlus1 AttckMAX SpeedMAX "
         "ChargMAX HPPlus50 HPPlus100 HPPlus200 HPPlus300 HPPlus400 HPPlus500").split()
PLUS = [NAMES.index(n) * 4 for n in ("ChargePlus1", "AttckMAX", "SpeedMAX", "ChargMAX", "HPPlus50", "HPPlus100",
                                      "HPPlus200", "HPPlus300", "HPPlus500")]


def prog(name: str, variant: int = 0) -> int:
    return NAMES.index(name) * 4 + variant


# A plan: the command line (x = 0..6 on row 3, None = empty cell; x = 0 and 6 are border cells), the phantom slots (off the command
# line: a program of type 0 there is a bug of its category, a plus part runs) and `edge` programs on border cells off the command
# line (a bug of its category each: battleItems_countByType_813C584; a border cell is never a neighbour). Families (b0) 1, 2, 4, 5 run once per command line, so Shield/Reflect/AntiDmg,
# Humor/Poem and ChpShufl/NumbrOpn are in different plans.
PLANS: dict[str, dict] = {
    "1": {"line": ["Custom1", "Shield", "Humor", "GigFldr1", "ChpShufl", "SuperArmor", "MegFldr1"],
          "phantom": [*PLUS[:4], *PLUS[5:], prog("Poem"), prog("FlotShoe"), prog("FldrPak1"), prog("FldrPak2"), prog("Collect")],
          "edge": [("HPPlus50", 1, 0)]},
    "2": {"line": ["NumbrOpn", "Reflect", "MegFldr2", "Poem", "FlotShoe", "SneakRun", "AirShoes"],
          "phantom": [prog("AutoHeal"), prog("SlipRunr"), prog("Custom2"), prog("FldrPak1"), prog("FldrPak2"),
                      prog("BustPack"), prog("AttackPlus1"), prog("SpeedPlus1")],
          "edge": [("HPPlus50", 1, 0), ("HPPlus100", 3, 0)]},
    "3": {"line": ["AntiDmg", "AutoHeal", "BodyPack", "FldrPak1", "FldrPak2", "Rush", "Beat"],
          "phantom": [prog("FlotShoe"), prog("Tango"), prog("MegFldr2"), prog("BustPack")],
          "edge": [("HPPlus50", 1, 0), ("HPPlus100", 3, 0), ("HPPlus200", 5, 0), ("AttackPlus1", 1, 6), ("SpeedPlus1", 3, 6)]},
    "4": {"line": [None, "Tango", "BugStop", "sub0", "Shield", None, None], "phantom": []},
}


class Rom:
    def __init__(self, path: str = gamepaths.ORIG_ROM) -> None:
        self.data = open(path, "rb").read()

    def entry(self, p: int) -> bytes:
        return self.data[ENTRIES + 16 * p:ENTRIES + 16 * p + 16]

    def shape(self, p: int) -> list[tuple[int, int]]:
        pointer = struct.unpack("<I", self.entry(p)[8:12])[0] - 0x08000000
        cells = self.data[pointer:pointer + 49]
        return [(r, c) for r in range(7) for c in range(7) if cells[r * 7 + c]]


def plan_slots(plan: dict) -> list[tuple[int, int, int]]:
    """(prog, x, y) per slot: the command line's programs first (one cell each on row 3), then the phantoms."""
    slots = [(prog("sub0", 1) if name == "sub0" else prog(name), x, 3) for x, name in enumerate(plan["line"]) if name]
    slots += [(prog(name), x, y) for name, x, y in plan.get("edge", ())]
    return slots + [(p, PHANTOM, PHANTOM) for p in plan["phantom"]]


def board(slots: list[tuple[int, int, int]]) -> list[int]:
    cells = [0] * 49
    for index, (_, x, y) in enumerate(slots):
        if x < 7 and y < 7:
            cells[y * 7 + x] = index + 1
    return cells


def writes(slots: list[tuple[int, int, int]]) -> str:
    """The .poke write list: the whole board (12 words and a byte) and all 49 slots (two words each; empty slots zero)."""
    if len(slots) > NSLOTS:
        raise ValueError(f"{len(slots)} slots: at most {NSLOTS}")
    cells = board(slots) + [0, 0, 0]
    out = [f"{BOARD + 4 * i:#x}={struct.unpack('<I', bytes(cells[4 * i:4 * i + 4]))[0]:#x}/4" for i in range(12)]
    out.append(f"{BOARD + 48:#x}={cells[48]:#x}/1")
    for index in range(NSLOTS):
        p, x, y = slots[index] if index < len(slots) else (0, 0, 0)
        raw = struct.pack("<HBBBBBB", p, 0, x, y, 0, 0, 0) if p else bytes(8)
        low, high = struct.unpack("<II", raw)
        out += [f"{SLOTS + 8 * index:#x}={low:#x}/4", f"{SLOTS + 8 * index + 4:#x}={high:#x}/4"]
    return ",".join(out)


def predict(rom: Rom, slots: list[tuple[int, int, int]]) -> tuple[list[int], list[int]]:
    """(the bug counters 0x0200431C[0..15] as battle_initState_813BBD4 computes them, the handler indexes that run in order);
    rotation 0 and the normal shape (no compression flag) assumed."""
    cells = board(slots)
    count = [0] * 16
    entry = {i: rom.entry(p) for i, (p, _, _) in enumerate(slots)}
    line = []                                                 # battle_categorizeRandomIds_813BC1C: row 3, x = 6..0, distinct slots
    cf8, cc0 = {}, {}
    for x in range(6, -1, -1):
        v = cells[21 + x]
        if v and v - 1 not in line:
            line.append(v - 1)
            e = entry[v - 1]
            if e[1] == 1:
                count[e[4]] += 1
            (cc0 if e[1] in (1, 2) else cf8)[x] = v - 1
    c88 = []                                                  # sub_813BC98: the rest; programs (type 0) there are bugs
    for i in range(len(slots)):
        if i in line:
            continue
        if entry[i][1] == 0:
            count[entry[i][4]] += 1
        else:
            c88.append(i)
    mask = rom.data[NEIGHBOUR_MASK:NEIGHBOUR_MASK + 49]       # battle_updateTargetPanelsAllRows_813BD24: same-colour neighbours
    for i, (p, x, y) in enumerate(slots):
        found = []
        for dx, dy in ((-1, 0), (1, 0), (0, -1), (0, 1)):
            for r, c in rom.shape(p):
                gy, gx = y + dy - 3 + r, x + dx - 3 + c
                if 0 <= gx < 7 and 0 <= gy < 7 and cells[gy * 7 + gx] and cells[gy * 7 + gx] != i + 1 \
                        and cells[gy * 7 + gx] not in found and not mask[gy * 7 + gx]:
                    found.append(cells[gy * 7 + gx])
        for v in found:
            if entry[v - 1][3] == entry[i][3]:
                count[entry[v - 1][4]] += 1
    colours = len({entry[i][3] for i in range(len(slots))})   # sub_813BEA8
    if colours == 5:
        count[0xB] += 1
    elif colours > 5:
        count[0xC] += 2
    types = rom.data[BOARD_TYPES:BOARD_TYPES + 225]           # battleItems_countByType_813C584: programs on a border cell
    edge = sorted({cells[y * 7 + x] for y in range(7) for x in range(7) if cells[y * 7 + x] and types[(y + 5) * 15 + x + 5] == 3})
    for v in edge:
        count[entry[v - 1][4]] += 1
    run, families = [], []
    for x in range(6, -1, -1):                                # applyNavicustPrograms_813C684
        if x in cf8:
            fam = entry[cf8[x]][0]
            if fam and fam in families:
                continue
            families.append(fam)
            run.append(slots[cf8[x]][0] >> 2)
    run += [slots[i][0] >> 2 for i in c88] + [slots[cc0[x]][0] >> 2 for x in sorted(cc0)]
    return count, run


def bug_handlers(count: list[int]) -> list[str]:
    return [f"{c:X}:{min(n, 3)}" for c, n in enumerate(count) if c and n]


TOML = '''# beastsp_r11's boss battle (settings written in game frame 66763) with MegaMan's NaviCust replaced (kind navicust) before the map
# change at game frame 65915, whose EnterMap reapplies the programs (reloadCurNaviStatBoosts_813c3ac). docs/workflows/scenario.md
base = "beastsp_r11"
kind = "navicust"
from = {start}
to = {to}
note = "beastsp_r11 boss battle of game frame 66763 with NaviCust plan {plan}: command line (row 3, x 0-6) {line}; on border cells {edge}; slots without a board cell {phantom}; programs run {run}; bug counters (category:level) {bugs}. Base input to {play}, then chip_use with B+LEFT holds"

[inputs]
generator = "chip_use"
seed = {seed}
length = {length}
start = {play}
bleft = true
bmix = true

[[pokes]]
frame = {poke}
landed = {poke}
writes = "{writes}"
'''


def scenario_toml(rom: Rom, plan: str, start: int = 65840, poke: int = 65845, play: int = 66820, to: int = 72820,
                  seed: int = 1) -> str:
    slots = plan_slots(PLANS[plan])
    count, run = predict(rom, slots)
    return TOML.format(start=start, to=to, plan=plan, line=", ".join(n or "-" for n in PLANS[plan]["line"]),
                       phantom=", ".join(NAMES[p >> 2] for p in PLANS[plan]["phantom"]) or "none",
                       edge=", ".join(f"{n} ({x},{y})" for n, x, y in PLANS[plan].get("edge", ())) or "none",
                       run=", ".join(NAMES[h] for h in run), bugs=" ".join(bug_handlers(count)) or "none", play=play,
                       seed=seed, length=to - play, poke=poke, writes=writes(slots))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("show", "write"))
    parser.add_argument("plans", nargs="*")
    args = parser.parse_args()
    rom = Rom()
    for plan in args.plans or list(PLANS):
        slots = plan_slots(PLANS[plan])
        count, run = predict(rom, slots)
        if args.command == "show":
            print(f"plan {plan}: {len(slots)} slots; runs {', '.join(NAMES[h] for h in run)}")
            print(f"  counters {' '.join(f'{n:x}' for n in count)}; bug handlers {' '.join(bug_handlers(count))}")
        else:
            path = os.path.join(SCENARIOS, f"scn_nc_{plan}.toml")
            text = scenario_toml(rom, plan)
            old = open(path).read() if os.path.exists(path) else ""
            turns = [line for line in old.splitlines() if line.startswith("turns = ")]   # `wf scenario calibrate` wrote them
            if turns:
                text = text.replace("\nstart = ", f"\n{turns[0]}\nstart = ", 1)
            open(path, "w").write(text)
            print(path)


if __name__ == "__main__":
    main()
