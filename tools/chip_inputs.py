#!/usr/bin/env python3
"""Which battle chips read the player's buttons while they run, and the input that exercises them.

  tools/chip_inputs.py [--sites] [--readers] [--write]

  --sites    every instruction in bn6f that reads a battle navi's virtual joypad (AIData +0x22..+0x30) or
             the AIFlags word (+0x44) the main input handler fills from it, with the mask it tests
  --readers  per input-reading battle function: the launch-table entries (chip family/subfamily, form,
             navi AI) whose code reaches it (backwards over the tools/never_run_roots.py referrer graph)
  --write    tools/traces/chip_inputs.tsv: one line per chip id, the input recipe in column 2

How input reaches battle code (asm00_2.s): battle_updateNaviAIJoypad_8012DFC copies the per-navi raw
buttons (dword_2036820 + 8*navi + 2) into AIData Held/Pressed/Up/Released (+0x22..+0x28) every frame, and
during a time stop also into a second chain: +0x2A held, +0x2C newly pressed, +0x2E newly released,
+0x30 previous held. pwrAtkRelated_readsFromJoypad_8012FC8 turns those into AIFlags (+0x44) bits (4 = use
chip on A, 8 = charged chip, 1/2 = buster/charged buster on B, 0x10 = B+back, 0x800 = A in a time stop
with a chip in hand, 0x1000/0x2000 = L/R, 0x20000/0x40000 = A/B hold). Chip code reads either the AIData
words directly (often through RelatedObject1Ptr -> AIDataPtr, or ExtraVars -> +0x58) or those flags.

The scan is a linear pass over each function's THUMB code that tracks registers loaded from +0x58
(oBattleObject_AIDataPtr) or returned by battle_getPlayerAIData_8010022, and reports ldrh at the joypad
offsets and ldr at +0x44 (plus calls to GetAIData_Unk_44_Flag). Global joypad reads (oToolkit_JoypadPtr,
eJoypad) are found from the assembler source. Recipes are hand-read from the assembly (RECIPES below);
docs/reviews/chip-inputs.md has the reading behind each one.

TSV format (read by tools/wf/wf/tools/scenario.py load_recipes): `CHIP_ID<TAB>STEPS<TAB>...`, STEPS =
`offset:KEY+KEY:duration` separated by spaces, offsets in frames after the A press that uses the chip,
keys A B START RIGHT LEFT UP DOWN R L held for `duration` frames. Steps never overlap: a step that holds
A and a direction names both. Empty STEPS = the chip reads no input. Further columns are documentation.
"""
import argparse
import os
import re
import struct
import sys
from collections import deque

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools", "verify"))
sys.path.insert(0, os.path.join(ROOT, "tools", "lifter"))
import coverage_exclude as ce  # noqa: E402
import never_run_roots as nr  # noqa: E402

TSV = os.path.join(ROOT, "tools", "traces", "chip_inputs.tsv")
JOY = {0x22: "Held", 0x24: "Pressed", 0x26: "Up", 0x28: "Released", 0x2A: "TSHeld", 0x2C: "TSPressed",
       0x2E: "TSUp", 0x30: "TSHeldPrev"}
GETTERS = ("battle_getPlayerAIData_8010022", "battle_getAIDataPtr_8142068", "battle_getAIDataForEnemyIndex_8142050")
FLAG_GETTERS = ("GetAIData_Unk_44_Flag", "sub_800FFF8")
ANCHORS = ["AIAttackJumptable", "off_802CCB4", "off_802CD5C", "off_80EC3F0", "T1BattleObjectJumptable",
           "T3BattleObjectJumptable", "T4BattleObjectJumptable", "off_80F23AC", "PlayerObjectAIAttackJumptables",
           "off_80117D4", "off_8109050", "off_80F2668"]
SUBTABLE = {0x15: "off_802CCB4", 0x1B: "off_802CD5C", 0x1C: "off_80EC3F0"}

# (family, subfamily or None) -> recipe. kind: select (input picks a variant), mash (repeat presses for
# more), hold (hold a button for an effect), time (a press locks a moving cursor/cycle; no press = timeout).
# steps: the TSV recipe; alt: other recipes for the other branches; gated: never-run functions that run
# only on the input branch (the rest of the chain runs without input).
RECIPES = {
    (0x53, None): dict(
        kind="select", readers="ai_pickAttackChip (Held, low 10 bits) -> sub_8012792",
        effect="keep A held after the press; within 48 frames a held-state sequence picks the sword: "
               "DOWN, DOWN+RIGHT, RIGHT = LongSwrd 0x49; LEFT, DOWN+LEFT, DOWN, DOWN+RIGHT, RIGHT = FtrSword 0x172; "
               "UP, RIGHT, DOWN = WideSwrd 0x48; DOWN, LEFT, UP, RIGHT, DOWN = LifeSrd 0x153; "
               "LEFT, B, RIGHT, B = SonicBom 0x173 (A held in every step; mirrored when DirectionFlip=1). "
               "A released or 48 frames = Sword 0x47",
        steps="0:A:6 6:A+LEFT:3 9:A+B:3 12:A+RIGHT:3 15:A+B:3 18:A:4",
        alt=["LifeSrd: 0:A:6 6:A+DOWN:3 9:A+LEFT:3 12:A+UP:3 15:A+RIGHT:3 18:A+DOWN:3 21:A:4",
             "FtrSword: 0:A:6 6:A+LEFT:3 9:A+DOWN+LEFT:3 12:A+DOWN:3 15:A+DOWN+RIGHT:3 18:A+RIGHT:3 21:A:4",
             "WideSwrd: 0:A:6 6:A+UP:3 9:A+RIGHT:3 12:A+DOWN:3 15:A:4",
             "LongSwrd: 0:A:6 6:A+DOWN:3 9:A+DOWN+RIGHT:3 12:A+RIGHT:3 15:A:4",
             "Sword (default): tap A only"],
        gated=["sub_8012792"]),
    (0x54, None): dict(
        kind="select", readers="ai_selectNaviChip (Held, low 10 bits) -> sub_8012792",
        effect="as VarSwrd, 48 frames, A held: DOWN, RIGHT, UP = CrosSwrd 0x176; LEFT, RIGHT, LEFT, B = SprSonic "
               "0x177; UP, B, DOWN, B, UP, B = DblDream 0x178; A released or timeout = Sword 0x47",
        steps="0:A:6 6:A+UP:3 9:A+B:3 12:A+DOWN:3 15:A+B:3 18:A+UP:3 21:A+B:3 24:A:4",
        alt=["SprSonic: 0:A:6 6:A+LEFT:3 9:A+RIGHT:3 12:A+LEFT:3 15:A+B:3 18:A:4",
             "CrosSwrd: 0:A:6 6:A+DOWN:3 9:A+RIGHT:3 12:A+UP:3 15:A:4",
             "Sword (default): tap A only"],
        gated=["sub_8012792"]),
    (0x5B, None): dict(
        kind="mash", readers="battle_chargeAttackStep (Pressed) -> battle_checkKeyComboBuffer",
        effect="3 slashes of 22 frames; from slash 3 frame 9 (about 53 frames into the action) for 12 frames, "
               "B and LEFT pressed within 3 frames of each other add a 4th cycle: battle_spawnAndInitObject58 "
               "(t3 0x58 wave)",
        steps="56:B+LEFT:2 60:B+LEFT:2 64:B+LEFT:2",
        alt=["no input: 3 slashes, no wave"],
        gated=["battle_spawnAndInitObject58 (also SonicBom/SprSonic's ai_chargedShotStep)", "t3_0x58_80CF7F0",
               "sub_80CF8B0", "sub_80CF8F8", "init_battlePanelObject"]),
    (0x1B, 0x10): dict(
        kind="time", readers="battle_timeStopFlashPhase (TSPressed A)",
        effect="the element cycles every Param1 frames for Param1*20 frames; A picks the current one, "
               "otherwise a random one",
        steps="80:A:2 110:A:2 140:A:2 170:A:2",
        alt=["vary the first A offset to get each of the 4 elements; no A = random"], gated=[]),
    (0x1B, 0x5): dict(
        kind="time", readers="sub_80BB710 -> battle_isTimeStopMirrorActive (TSPressed A)",
        effect="sweep lines every Param1 frames for 360 frames; A ends the sweep early (same next state)",
        steps="150:A:2 200:A:2",
        alt=["no A: 360-frame sweep"], gated=[]),
    (0x1B, 0x4): dict(
        kind="hold", readers="battle_delayPhaseWait -> sub_80D0A80 (Held B, via RelatedObject1Ptr)",
        effect="t3 0x62 wave with Param1 != 0: B held in its delay phase sets Param2 = 1 and plays SOUND_OK "
               "(no reader of that Param2 found)",
        steps="20:B:200", alt=[], gated=[]),
    (0x15, 0x13): dict(
        kind="time", readers="sub_80D65FC (TSPressed A, via battle_findPlayer)",
        effect="while DirectionAngle is 0xFF, A (or Timer2 running out) sets the angle from Param2",
        steps="40:A:2 70:A:2 100:A:2", alt=["no A: angle set at timeout"], gated=[]),
    (0x15, 0x17): dict(
        kind="time", readers="sub_80BB048 -> battle_mirrorTimerStateUpdate (TSPressed A)",
        effect="target cursor steps every 6 frames for 300 frames; A locks it (else fires at timeout)",
        steps="60:A:2 90:A:2 120:A:2", alt=["no A: fires after 300 frames"], gated=[]),
    (0x15, 0x18): dict(
        kind="time", readers="sub_80BB398 -> battle_phasePeriodicSoundWait (TSPressed A)",
        effect="column cursor steps every 12 frames for 300 frames; A locks it (else fires at timeout)",
        steps="60:A:2 90:A:2 120:A:2", alt=["no A: fires after 300 frames"], gated=[]),
}


def rom_u32(r, addr):
    return struct.unpack_from("<I", r.rom, addr - 0x08000000)[0]


def bl_target(r, pc):
    h, h2 = r.u16(pc), r.u16(pc + 2)
    off = ((h & 0x7FF) << 12) | ((h2 & 0x7FF) << 1)
    if off & 0x400000:
        off -= 0x800000
    return pc + 4 + off


def mask_after(r, pc):
    """Constants tested (tst/and) within 8 instructions after pc."""
    regs, out = {}, []
    for k in range(1, 9):
        h = r.u16(pc + 2 * k)
        if h is None:
            break
        if h & 0xF800 == 0x2000:
            regs[(h >> 8) & 7] = h & 0xFF
        elif h & 0xF800 == 0x4800:
            regs[(h >> 8) & 7] = r.info.u32(((pc + 2 * k + 4) & ~3) + (h & 0xFF) * 4)
        elif h & 0xFFC0 in (0x4200, 0x4000):
            v = regs.get((h >> 3) & 7, regs.get(h & 7))
            if v is not None:
                out.append(v)
        if h & 0xF000 == 0xD000 and out:
            break
    return out


def scan(r):
    """[(pc, function, field, masks)] for joypad and AIFlags reads through an AIData pointer."""
    get = {r.by_name[n] for n in GETTERS if n in r.by_name}
    fget = {r.by_name[n] for n in FLAG_GETTERS}
    hits = []
    for a, _m, s, n in r.funcs:
        if a < 0x08000000 or not s:
            continue
        aid, pc = set(), a
        while pc < a + s:
            h = r.u16(pc)
            if h is None:
                break
            if h & 0xF800 == 0xF000 and pc + 2 < a + s:
                t = bl_target(r, pc)
                aid -= {0, 1, 2, 3}
                if t in get:
                    aid.add(0)
                if t in fget:
                    hits.append((pc, n, "AIFlags", mask_after(r, pc + 2)))
                pc += 4
                continue
            rd, rn, imm5 = h & 7, (h >> 3) & 7, (h >> 6) & 31
            if h & 0xF800 == 0x6800:                       # ldr rd, [rn, #imm]
                if imm5 * 4 == 0x44 and rn in aid:
                    hits.append((pc, n, "AIFlags", mask_after(r, pc)))
                aid.discard(rd)
                if imm5 * 4 == 0x58:
                    aid.add(rd)
            elif h & 0xF800 == 0x8800:                     # ldrh rd, [rn, #imm]
                if rn in aid and imm5 * 2 in JOY:
                    hits.append((pc, n, JOY[imm5 * 2], mask_after(r, pc)))
                aid.discard(rd)
            elif h & 0xFF00 == 0x4600:                     # mov hi
                d, sr = (h & 7) | ((h >> 4) & 8), (h >> 3) & 15
                if d < 8:
                    aid.discard(d)
                    if sr in aid:
                        aid.add(d)
            elif h & 0xFFC0 == 0x1C00:                     # mov rd, rn
                aid.discard(rd)
                if rn in aid:
                    aid.add(rd)
            elif h < 0x2000 or 0x4000 <= h < 0x4400 or 0x5000 <= h < 0x6000 or 0x7000 <= h < 0x8000 \
                    or 0x8800 <= h < 0x9000:
                aid.discard(rd)
            elif 0x2000 <= h < 0x4000 or 0x4800 <= h < 0x5000 or 0x9800 <= h < 0xB000:
                aid.discard((h >> 8) & 7)
            pc += 2
    # the global joypad (menus, a few battle helpers)
    lines = {}
    for addr, (f, no) in r.info.lines.items():
        lines[(f, no)] = addr
    for fn in sorted(os.listdir(os.path.join(ROOT, "bn6f", "asm"))):
        if not fn.endswith(".s"):
            continue
        for i, l in enumerate(open(os.path.join(ROOT, "bn6f", "asm", fn)).read().split("\n")):
            if re.search(r"ldr r\d, \[r\d,#oToolkit_JoypadPtr\]|=eJoypad\b", l):
                a = next((lines[(fn, j)] for j in range(i + 1, i + 4) if (fn, j) in lines), None)
                f = r.func_at(a) if a else None
                if f is not None:
                    hits.append((a, r.meta[f][3], "global", mask_after(r, a + 2)))
    return sorted(hits)


def load_graph():
    r, _dead, _bt, words, falls, _m, _wo, _lf = ce.analyse()
    code_refs, lit_users = ce.decode_code_refs(r)
    pred, dlabels, dnames = nr.build_graph(r, code_refs, lit_users, words, falls)
    names = {a: r.meta[a][3] for a in r.starts}
    names.update(dnames)
    return r, pred, names


def entries_reaching(pred, names, by, func, depth=14):
    """Launch-table entries (TABLE[index]) whose code reaches func."""
    anch = {by[n]: n for n in ANCHORS if n in by}
    seen, dq, hits = {func}, deque([(func, 0)]), set()
    while dq:
        x, d = dq.popleft()
        for s, _k, at in pred.get(x, ()):
            if s in anch:
                i = (at - s) // 4 + (0x10 if anch[s] == "AIAttackJumptable" else 0)
                hits.add(f"{anch[s]}[{i:#x}]")
            elif s not in seen and d < depth:
                seen.add(s)
                dq.append((s, d + 1))
    return sorted(hits)


def never_by_entry():
    """(anchor, index) -> never-run target functions (build/never_run_roots.tsv)."""
    out = {}
    for line in open(os.path.join(ROOT, "build", "never_run_roots.tsv")):
        if line.startswith("#"):
            continue
        f = line.rstrip("\n").split("\t")
        if f[8].startswith("+"):
            i = int(f[8][1:], 16) // 4 + (0x10 if f[7] == "AIAttackJumptable" else 0)
            out.setdefault((f[7], i), []).append(f[2])
    return out


def chip_rows():
    nev = never_by_entry()
    rows = []
    for cid, name, fam, sub in nr.chip_table():
        if fam < 0x10:
            continue          # 0x0A: the Gregar-slot beast attacks, not launched as chips
        fam_n = len(nev.get(("AIAttackJumptable", fam), []))
        sub_n = len(nev.get((SUBTABLE[fam], sub), [])) if fam in SUBTABLE else 0
        rec = RECIPES.get((fam, sub)) or RECIPES.get((fam, None))
        rows.append(dict(id=cid, name=name, fam=fam, sub=sub, fam_n=fam_n, sub_n=sub_n,
                         chain=(sub_n if fam in SUBTABLE else fam_n), rec=rec))
    return rows


def write_tsv(rows):
    rows = sorted(rows, key=lambda d: (d["rec"] is None, -len(d["rec"]["gated"]) if d["rec"] else 0, -d["chain"], d["id"]))
    with open(TSV, "w") as fh:
        fh.write("# Battle-chip input recipes (tools/chip_inputs.py --write; method and findings: docs/reviews/chip-inputs.md).\n"
                 "# Column 2, STEPS: `offset:KEY+KEY:duration` separated by spaces; offset = frames after the A press that\n"
                 "# uses the chip; keys A B START RIGHT LEFT UP DOWN R L held for duration frames; steps do not overlap (a step\n"
                 "# that keeps A held while pressing a direction names both). Empty STEPS: the chip's code reads no input.\n"
                 "# Recipes assume MegaMan on the left (DirectionFlip 0). Columns 3+: documentation only.\n"
                 "# chip id\tsteps\tname\tfamily/subfamily\tkind\tnever-run in launch entry\tnever-run behind input\t"
                 "input reader(s)\talternative recipes\n")
        for d in rows:
            rec = d["rec"]
            fs = f"{d['fam']:#04x}/{d['sub']:#04x}"
            if rec:
                fh.write(f"{d['id']:#05x}\t{rec['steps']}\t{d['name']}\t{fs}\t{rec['kind']}\t{d['chain']}\t"
                         f"{len(rec['gated'])}\t{rec['readers']}\t{' | '.join(rec['alt'])}\n")
            else:
                fh.write(f"{d['id']:#05x}\t\t{d['name']}\t{fs}\tnone\t{d['chain']}\t0\t-\t-\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--sites", action="store_true")
    ap.add_argument("--readers", action="store_true")
    ap.add_argument("--write", action="store_true")
    opt = ap.parse_args()
    if opt.sites or opt.readers:
        r, pred, names = load_graph()
        by = {v: k for k, v in names.items()}
        hits = scan(r)
        if opt.sites:
            for pc, n, field, masks in hits:
                print(f"0x{pc:08X}\t{n}\t{field}\t{','.join('%#x' % m for m in masks if m is not None)}")
        if opt.readers:
            battle = sorted({n for pc, n, field, _m in hits if field != "AIFlags" and 0x080B0000 <= pc < 0x08100000
                             or field in JOY.values() and pc < 0x080B0000})
            for n in battle:
                print(f"{n}\t{' '.join(entries_reaching(pred, names, by, by[n])) or '-'}")
    if opt.write:
        write_tsv(chip_rows())
        print(f"wrote {TSV}")


if __name__ == "__main__":
    main()
