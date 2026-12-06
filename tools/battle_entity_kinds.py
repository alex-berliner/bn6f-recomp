#!/usr/bin/env python3
"""tools/battle_entity_kinds.py: the entity kinds every battle-settings record's entity list holds.

SpawnBattleObjectUsingBattleEntityConfig_8007368 walks BattleSettings.EnemySetupArrPtr (+0xC) in 4-byte entries until
(byte 0 & 0xF0) == 0xF0 and calls off_80073A0[byte 0 >> 4] (0 MegaMan, 1 enemy, 2 mystery data, 3 rock, 4/5 nullsubs,
6 sub_80074C8, 7 sub_80074DE, 8 RockCube, 9 Guardian, 0xA MetalCube). Its one caller, battle_SpawnEnemyObjects_8007358,
reads eBattleState.BattleSettings; tools/battle_effect8_sources.py lists every record that field can hold (list 0, the
encounter records, list 1 for link battles). This prints, per record set, the kinds found and which records hold
kinds 4-7 and 9, and whether any EnemySetupArrPtr points outside the ROM. Used by docs/reviews/never-run-roots.md,
"Battle entity kinds 4-7 and 9".
"""
import os
import struct
import subprocess
from collections import Counter, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = os.path.join(ROOT, "bn6f")
rom = open(os.path.join(B, "bn6f.gba"), "rb").read()


def u(a):
    return struct.unpack_from("<I", rom, a - 0x8000000)[0]


syms = {}
for line in subprocess.run(["arm-none-eabi-nm", os.path.join(B, "bn6f.elf")], capture_output=True, text=True).stdout.splitlines():
    p = line.split()
    if len(p) == 3:
        syms[p[2]] = int(p[0], 16)

L0, N0 = syms["battleSettingsList0"], (syms["byte_80AFF44"] - syms["battleSettingsList0"]) // 16
L1, N1 = syms["BattleSettingsList1"], 192
sets = {"list0": [L0 + 16 * k for k in range(N0)], "list1 (link)": [L1 + 16 * k for k in range(N1)]}
# encounter records: the same walk as tools/battle_effect8_sources.py
groups = {0x8020190: 21, 0x80201E4: 23, 0x8020240: 23, 0x802029C: 23, 0x80202F8: 23}
enc = []
for root in (0x8020170, 0x8020178, 0x8020180, 0x8020188):
    for half in (0, 1):
        gt = u(root + 4 * half)
        for g in range(groups[gt]):
            mt = u(gt + 4 * g)
            for m in range(16):
                r = u(mt + 4 * m)
                while rom[r - 0x8000000] != 0xFF:
                    enc.append(r)
                    r += 16
sets["encounter"] = sorted(set(enc))

for nm, recs in sets.items():
    kinds = Counter()
    holders = defaultdict(list)
    outside = []
    for rec in recs:
        p = u(rec + 0xC)
        if not 0x8000000 <= p < 0x8000000 + len(rom):
            outside.append((rec, p))
            continue
        n = 0
        while rom[p - 0x8000000] & 0xF0 != 0xF0 and n < 64:
            k = rom[p - 0x8000000] >> 4
            kinds[k] += 1
            if k in (4, 5, 6, 7, 9):
                holders[k].append(rec)
            p += 4
            n += 1
    print(f"{nm}: {len(recs)} records; entries per kind {dict(sorted(kinds.items()))}; "
          f"EnemySetupArrPtr outside the ROM: {', '.join(f'{r:#x}->{p:#x}' for r, p in outside) or 'none'}")
    for k in sorted(holders):
        idx = [f"{(r - L0) // 16:#x}" if nm == "list0" else f"{(r - L1) // 16}" if nm.startswith("list1") else f"{r:#x}"
               for r in holders[k]]
        print(f"  kind {k}: {', '.join(idx)}")
