#!/usr/bin/env python3
"""tools/never_run_gates.py: the listings behind three never-run proofs of docs/reviews/never-run-roots.md,
"Wireless lobby, AI 0x17 action 0xE, HUD bits (2026-12-05)".

  tools/never_run_gates.py ai17      every navi id a single-player battle can spawn with AI 0x17 (0x185-0x18A):
                                     the type-1 EnemySetup entries of all 269 battleSettingsList0 records and the
                                     779 encounter records, and the Virus Battle machine's id range
  tools/never_run_gates.py lobby     cb_8048FD4 state 8 (off_8049098): per sub-state, the constant values each
                                     handler (and its bl/table callees that keep r5) stores to eS200A290+1, the
                                     computed stores, and the sub-states reachable from 0 without the adapter
                                     (sub-state 8 = rfu_idMatchAdvanceState: 0xC only when rfu_checkIdMatch reads
                                     the RFU id; otherwise 0x10)
  tools/never_run_gates.py hud BIT..  every bl to dispatch_801DA48 / dispatch_801DACC / the two eStruct2035280 bit
                                     setters whose constant mask has one of the bits (or whose mask is not a
                                     constant), with the function that holds it
"""
import collections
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


def symbols():
    out = subprocess.run(["arm-none-eabi-nm", os.path.join(B, "bn6f.elf")], capture_output=True, text=True).stdout
    return {p[2]: int(p[0], 16) for p in (line.split() for line in out.splitlines()) if len(p) == 3}


def functions():
    """name -> source lines, for every label that is not a local loc_/data label"""
    funcs = {}
    for f in glob.glob(os.path.join(B, "asm", "*.s")):
        cur = None
        for line in open(f, errors="replace"):
            m = re.match(r"^(\w+):", line)
            if m and not m.group(1).startswith(("loc_", "locret_", "off_", "dword_", "byte_", "word_", "unk_")):
                cur = m.group(1)
                funcs[cur] = []
                continue
            if cur:
                funcs[cur].append(line.rstrip())
            if "thumb_func_end" in line:
                cur = None
    return funcs


def ai17():
    syms = symbols()
    l0 = syms["battleSettingsList0"]
    n0 = (syms["byte_80AFF44"] - l0) // 16
    recs = {l0 + 16 * k: f"list0[{k:#x}]" for k in range(n0)}
    groups = {0x8020190: 21, 0x80201E4: 23, 0x8020240: 23, 0x802029C: 23, 0x80202F8: 23}
    for root in (0x8020170, 0x8020178, 0x8020180, 0x8020188):
        for half in (0, 1):
            gt = u(root + 4 * half)
            for g in range(groups[gt]):
                mt = u(gt + 4 * g)
                for m in range(16):
                    r = u(mt + 4 * m)
                    while rom[r - 0x8000000] != 0xFF:
                        recs.setdefault(r, "encounter")
                        r += 16
    print(f"records: {n0} list0 + {sum(v == 'encounter' for v in recs.values())} encounter")
    ids = collections.defaultdict(list)
    for r, src in recs.items():
        p = u(r + 12) - 0x8000000      # BattleSettings.EnemySetupArrPtr
        while rom[p] & 0xF0 != 0xF0:
            if rom[p] >> 4 == 1:       # type 1 = spawnEnemy_80073E2
                ids[rom[p + 2] | (rom[p + 3] & 0xF) << 8].append(f"{src} {r:#x}")
            p += 4
    tab = syms["EnemyVerActorTyAndAIIdxTable"] - 0x8000000
    for e in range(0x185, 0x18B):
        v, t, a = rom[tab + 3 * e:tab + 3 * e + 3]
        print(f"  id {e:#x} (version {v}, actor {t}, AI {a:#x}): {', '.join(ids.get(e, [])) or 'in no record'}")
    print("Virus Battle machine (sub_802AC10): id = (k - 1) * 6 + 1, k = flag - 0x196 for the 27 flags of byte_802B2E0:",
          f"{[hex(u(syms['byte_802B2E0'] + 4 * i) - 0x196) for i in (0, 26)]}, so ids 1..{(0x1B4 - 0x196 - 1) * 6 + 1:#x}")


def lobby():
    funcs = functions()
    names, on = [], False
    for line in open(os.path.join(B, "asm", "asm03_2.s")):
        if line.startswith("off_8049098:"):
            on = True
            continue
        if on:
            m = re.match(r"\s*\.word (\w+)\+1", line)
            if not m:
                break
            names.append(m.group(1))

    def writes(fn, seen):
        if fn in seen or fn not in funcs:
            return set()
        seen.add(fn)
        body = funcs[fn]
        if any(re.search(r"^\s*(mov|ldr)\s+r5,", l) for l in body):
            return set()
        out = set()
        for i, l in enumerate(body):
            if re.search(r"strb r\d, \[r5,#(1|0x1)\]", l):
                m = re.match(r"\s*mov r\d, #(\w+)", body[i - 1])
                out.add(int(m.group(1), 0) if m else "computed in " + fn)
            m = re.search(r"\bbl\s+(\w+)", l) or re.search(r"\.word (\w+)\+1", l)
            if m:
                out |= writes(m.group(1), seen)
        return out

    graph = {}
    for k, n in enumerate(names):
        graph[4 * k] = writes(n, set())
        print(f"  {4 * k:#04x} {n}: {sorted(graph[4 * k], key=str)}")
    print("computed stores: rfu_dispatchRequest / sub_80496B4 store dword_80496EC[id * 8] = 0, 0x4C, 0x54;"
          " sub_804964C (no referrer) stores bytes of 0x00544C00")
    seen, todo = set(), [0]
    while todo:
        s = todo.pop()
        if s in seen:
            continue
        seen.add(s)
        for t in graph.get(s, ()):
            if isinstance(t, int) and not (s == 8 and t == 0xC):
                todo.append(t)
    print("reachable from sub-state 0 without the adapter:", sorted(hex(s) for s in seen))


def hud(bits):
    syms = symbols()
    targets = ("dispatch_801DACC", "dispatch_801DA48", "eStruct2035280_SetRequestBits_801BECC",
               "flagSetBits_eStruct2035280_801BEB8")
    n = 0
    for f in sorted(glob.glob(os.path.join(B, "asm", "*.s"))):
        lines = open(f, errors="replace").read().split("\n")
        cur = None
        for i, l in enumerate(lines):
            m = re.match(r"^(\w+):", l)
            if m and not m.group(1).startswith(("loc_", "locret_")):
                cur = m.group(1)
            m = re.search(r"\bbl\s+(" + "|".join(targets) + r")\b", l)
            if not m:
                continue
            n += 1
            val, how = None, ""
            for j in range(i - 1, max(i - 10, 0), -1):
                s = lines[j].strip()
                mm = re.match(r"mov r0, #(\w+)", s)
                if mm:
                    val, how = int(mm.group(1), 0), s
                    break
                mm = re.match(r"ldr r0, (\w+)", s)
                if mm:
                    if mm.group(1) in syms:
                        val = u(syms[mm.group(1)])
                    how = s
                    break
                mm = re.match(r"lsl r0, r0, #(\w+)", s)
                if mm:
                    m2 = re.match(r"mov r0, #(\w+)", lines[j - 1].strip())
                    if m2:
                        val = int(m2.group(1), 0) << int(mm.group(1), 0)
                    how = lines[j - 1].strip() + "; " + s
                    break
                if re.match(r"(mov|add|orr|ldrb|ldrh) r0,", s) or s.startswith(("bl ", "b ", "pop")) or re.match(r"^\w+:", lines[j]):
                    how = "not a constant: " + s
                    break
            if val is None or any(val >> b & 1 for b in bits):
                print(f"  {os.path.basename(f)}:{i + 1} {cur} {m.group(1)} {hex(val) if val is not None else '?'} ({how})")
    print(f"{n} call sites")


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else ""
    if cmd == "ai17":
        ai17()
    elif cmd == "lobby":
        lobby()
    elif cmd == "hud":
        hud([int(b, 0) for b in sys.argv[2:]])
    else:
        print(__doc__)
