#!/usr/bin/env python3
"""tools/battle_effect8_sources.py: list every BattleSettings a battle can run with and whether its effects word
(+8, GetBattleEffects) has bit 8, the gate of battle_lowHPTileTrigger_8010660, battle_applyInvisibleClear_80106C0 and
battleObject_stealChipFromEnemyNavi_8010740. Used by the `link` proof of docs/reviews/never-run-roots.md, "Battle
effect bit 8".

The chain it checks:
  GetBattleEffects reads eBattleState.BattleSettings (0x020348BC), stored only by initBattleStructsAndVram_80071D4;
  its callers pass GameState.CurBattleDataPtr, battleSettings_802D2B2(), battleSettingsList0[0] or
  BattleSettings_200AF60 (and loc_80071FE, the same value again).
  CurBattleDataPtr is stored with 0, StartBattle's r0, an encounter record or S2001c04.OptCurBattleDataPtr
  (a copy of S2001c04+0x1C, itself StartBattle's r0).
  StartBattle's r0 is battleSettingsList0[idx] (cutscene command 0x55, text command FB 03, start_battle_809913C with the
  cutscene parameter) or an encounter record (pickBattleSettingsEntry_80AA5F4).
Prints the counts, the indexes and the scans; `--grep` also prints the source greps it relies on.
"""
import glob
import os
import re
import struct
import subprocess
import sys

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
eff0 = [u(L0 + 16 * k + 8) for k in range(N0)]
eff1 = [u(L1 + 16 * k + 8) for k in range(N1)]
print(f"battleSettingsList0: {N0} records, bit 8 in {sum(e & 8 != 0 for e in eff0)}, bit 0x400 in {sum(e & 0x400 != 0 for e in eff0)}")
print(f"BattleSettingsList1: {N1} records, bit 8 in {sum(e & 8 != 0 for e in eff1)}, bit 0x400 in {sum(e & 0x400 != 0 for e in eff1)}")

# encounter records: off_8020170/178/180/188 -> [real world, internet] -> group table -> 16 map lists -> records to 0xFF
groups = {0x8020190: 21, 0x80201E4: 23, 0x8020240: 23, 0x802029C: 23, 0x80202F8: 23}
recs = {}
for root in (0x8020170, 0x8020178, 0x8020180, 0x8020188):
    for half in (0, 1):
        gt = u(root + 4 * half)
        for g in range(groups[gt]):
            mt = u(gt + 4 * g)
            for m in range(16):
                r = u(mt + 4 * m)
                while rom[r - 0x8000000] != 0xFF:
                    recs[r] = u(r + 8)
                    r += 16
print(f"encounter records (4 roots x 2 halves x groups x 16 maps): {len(recs)}, bit 8 in "
      f"{sum(e & 8 != 0 for e in recs.values())}, bit 0x400 in {sum(e & 0x400 != 0 for e in recs.values())}")

# list-0 indexes: decoded cutscene command 0x55 and text command FB 03 in the sources
cs = sorted(set(int(x, 16) for x in re.findall(r"cs_start_fixed_battle hword1=(0x[0-9A-Fa-f]+)",
                                                 "".join(open(f, errors="replace").read() for f in glob.glob(B + "/**/*.s", recursive=True)))))
ts = []
for f in glob.glob(B + "/data/textscript/**/*.s", recursive=True) + glob.glob(B + "/asm/*.s"):
    s = open(f, errors="replace").read()
    ts += [int(x, 0) for x in re.findall(r"ts_start_fixed_battle battle=(\S+)", s)]
    if re.search(r"0x[Ff][Bb], ?0x0?3\b", s):
        print("raw FB 03 bytes in", f)
print("cs_start_fixed_battle indexes:", [hex(i) for i in cs])
print("ts_start_fixed_battle indexes:", [hex(i) for i in sorted(set(ts))])

# start_battle_809913C reads the cutscene parameter (hword at +4): every start of its two scripts
for name in ("byte_80990B8", "byte_80990DC"):
    a = syms[name]
    hits = [p for p in range(len(rom) - 8) if struct.unpack_from("<I", rom, p)[0] == a]
    ms = [p for p in hits if rom[p - 1] == 0x26]   # ms_start_cutscene ptr1 word5
    idx = sorted(set(struct.unpack_from("<H", rom, p + 4)[0] for p in ms))
    print(f"{name}: {len(hits)} ROM words, {len(ms)} after opcode 0x26 (ms_start_cutscene), param indexes {idx[0]:#x}-{idx[-1]:#x}"
          f" ({sum(i >= N0 for i in idx)} >= {N0}); the others:",
          ", ".join(f"{0x8000000 + p:#x} (byte before {rom[p - 1]:#x})" for p in hits if p not in ms) or "none")
ghost = [struct.unpack_from("<H", rom, syms["byte_803530C"] - 0x8000000 + 4 * k)[0] for k in range(7)]
print("ghostNaviCheck_8035274 starts byte_80990B8 with params (byte_803530C):", [hex(x) for x in ghost])

# raw scan for a 0x55 opcode with a list-0 index that would land on a bit-8 word, in the files holding cutscene scripts
Bset = set(i for i in range(0x10000) if L0 + 16 * i + 12 - 0x8000000 <= len(rom) and u(L0 + 16 * i + 8) & 8)
print(f"list-0 indexes 0..0xFFFF whose +8 word has bit 8: {len(Bset)}, smallest {min(Bset):#x} (beyond the {N0} records)")
csfiles = [f for f in glob.glob(B + "/asm/*.s") + glob.glob(B + "/data/*.s") + glob.glob(B + "/maps/*/*.s")
           if re.search(r"^\s*cs_", open(f, errors="replace").read(), re.M)]
for f in sorted(csfiles):
    labs = [syms[m] for m in re.findall(r"^([A-Za-z_]\w*)::?", open(f, errors="replace").read(), re.M)
            if m in syms and 0x8000000 <= syms[m] < 0x8800000]
    lo, hi = min(labs), max(labs) + 0x400
    hits = [p for p in range(lo - 0x8000000, hi - 0x8000000) if rom[p] == 0x55 and (rom[p + 1] | rom[p + 2] << 8) in Bset]
    print(f"  {os.path.relpath(f, B)} {lo:#x}-{hi:#x}: 0x55 + bit-8 index at", ", ".join(
        f"{0x8000000 + p:#x} (bytes {rom[p - 1:p + 4].hex()})" for p in hits) or "none")

# literals of the RAM structs
for lo, hi, nm in ((0x02034880, 0x02034970, "eBattleState"), (0x0200AF60, 0x0200AF70, "BattleSettings_200AF60"),
                   (0x02001B80, 0x02001BA0, "eGameState (CurBattleDataPtr at +0x1C)")):
    r = [f"{0x8000000 + p:#x}" for p in range(0, len(rom) - 3, 4) if lo <= struct.unpack_from("<I", rom, p)[0] < hi]
    print(f"aligned ROM words pointing into {nm}: {', '.join(r)}")

if "--grep" in sys.argv:
    for pat in (r"oBattleState_BattleSettings\]", r"oGameState_CurBattleDataPtr\]", r"OptCurBattleDataPtr|S2001c04_Unk_1c|#0x2c\]",
                r"bl (StartBattle|initBattleStructsAndVram_80071D4|loc_80071FE|loc_8007204|getBattleSettingsFromList[01]|"
                r"copyBattleSettingsTo_200AF60|battleSettings_set\w+|getBattleSettings_200AF60|battleSettings_802D2B2)\b"):
        out = subprocess.run(["grep", "-nE", pat] + sorted(glob.glob(B + "/asm/*.s")), capture_output=True, text=True).stdout
        print(f"== grep {pat}")
        print("\n".join(l for l in out.splitlines() if "symdb" not in l and ("#0x2c]" not in l or "str " in l)))
