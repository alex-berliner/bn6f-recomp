#!/usr/bin/env python3
"""tools/navistats_writes.py: scan bn6f asm for stores that can reach NaviStats bytes 4, 5, 7, 0x39, 0x44 (BButton, BPwrAtk, BLeftAbility,
APwrAtk, mode-9 NaviBonusIndex), the bytes off_80117D4 is indexed by. Simple per-function register tracking of
NaviStats pointers (bl Get*NaviStats*Addr, oToolkit_NaviStatsPtr, literal labels named *NaviStats*, the init
functions' r0); prints each store, Set*NaviStats* call and bulk copy that can reach those bytes, with the value
when it is a constant. Used in docs/reviews/never-run-roots.md, "Proofs (2026-12-05)"."""
import glob
import re
import sys

import os
ROOT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "bn6f")
WANT = {4, 5, 7, 0x39, 0x44}
ADDR_FUNCS = {"GetBattleNaviStatsAddr", "GetBattleNaviStats2034A60Addr", "GetBattleNaviStats203CB10Addr",
              "GetNaviStats203CCE0Addr", "GetNaviStatsAddrGivenCurPETNavi", "pet_GetNaviStatsBaseOrEmpty_8119C58"}
SETTERS = {"SetBattleNaviStatsByte", "SetBattleNaviStatsByte_AllianceFromBattleObject", "SetCurPETNaviStatsByte",
           "SetNaviStatsByte", "SetNaviStats203CCE0Byte", "SetBattleNaviStatsHword",
           "SetBattleNaviStatsHword_AllianceFromBattleObject", "SetCurPETNaviStatsHword", "SetNaviStatsHword",
           "SetNaviStats203CCE0Hword"}
COPIERS = {"CopyWords", "CopyBytes", "CopyHalfwords", "ZeroFillByWord", "ZeroFillByByte", "ZeroFillByHalfword",
           "memcpy", "memset", "CpuSet", "CpuFastSet"}
PARAM_FUNCS = {"initBattleNaviData_8013554": "r0", "battle_initChipSelectState": "r0",
               "initNaviStats_WithDefaultStatsMaybe_8013438": "r0", "initNaviStatsFromNaviId": "r0"}
NS_LABEL = re.compile(r"NaviStats", re.I)


def num(s):
    s = s.strip()
    try:
        return int(s, 0)
    except ValueError:
        return None


def covers(op, off):
    w = {"strb": 1, "strh": 2, "str": 4}[op]
    return any(off <= t < off + w for t in WANT)


out = []
for path in sorted(glob.glob(ROOT + "/asm/*.s")):
    fn = None
    ptr = {}       # reg -> description
    const = {}     # reg -> int
    for no, raw in enumerate(open(path, errors="replace"), 1):
        line = raw.split("//")[0].rstrip()
        m = re.match(r"^([A-Za-z_]\w*):", line)
        if m and not re.match(r"(loc|locret|off|dword|byte|word|unk|jt)_", m.group(1)):
            fn = m.group(1)
            ptr, const = {}, {}
            if fn in PARAM_FUNCS:
                ptr[PARAM_FUNCS[fn]] = "param"
            continue
        if re.match(r"^(loc|locret)_\w+:", line):
            pass   # keep tracking across local labels (approximate)
        ins = line.strip()
        if not ins or ins.startswith("."):
            continue
        if fn in SETTERS or fn in ADDR_FUNCS:
            continue
        m = re.match(r"(mov|movs) (r\d+), #(\S+)$", ins)
        if m:
            const[m.group(2)] = num(m.group(3).replace("oNaviStats_", "X")) if not m.group(3).startswith("o") else m.group(3)
            ptr.pop(m.group(2), None)
            continue
        m = re.match(r"mov (r\d+), (r\d+)$", ins)
        if m:
            d, s = m.groups()
            if s in ptr:
                ptr[d] = ptr[s]
            else:
                ptr.pop(d, None)
            if s in const:
                const[d] = const[s]
            else:
                const.pop(d, None)
            continue
        m = re.match(r"add (r\d+), (r\d+)(?:, (r\d+))?$", ins)
        if m:
            d, a, b = m.groups()
            if a in ptr or (b and b in ptr):
                ptr[d] = ptr.get(a) or ptr.get(b)
            const.pop(d, None)
            continue
        m = re.match(r"ldr (r\d+), \[r\d+,#oToolkit_NaviStatsPtr\]", ins)
        if m:
            ptr[m.group(1)] = "toolkit NaviStatsPtr"
            const.pop(m.group(1), None)
            continue
        m = re.match(r"ldr (r\d+), \w+", ins)
        if m:
            cm = raw.split("//", 1)[1] if "//" in raw else ""
            if NS_LABEL.search(cm):
                ptr[m.group(1)] = cm.strip()
            else:
                ptr.pop(m.group(1), None)
            const.pop(m.group(1), None)
            continue
        m = re.match(r"bl (\w+)", ins)
        if m:
            callee = m.group(1)
            if callee in SETTERS:
                r1 = const.get("r1")
                if isinstance(r1, str):
                    r1 = {"oNaviStats_BButton": 4, "oNaviStats_BPwrAtk": 5, "oNaviStats_BLeftAbility": 7}.get(r1, r1)
                if r1 is None or (isinstance(r1, int) and any(r1 <= t < r1 + (2 if "Hword" in callee else 1) for t in WANT)):
                    out.append((path, no, fn, f"{callee} r1={r1} r2={const.get('r2')}"))
            elif callee in COPIERS and "r1" in ptr:
                out.append((path, no, fn, f"{callee} into NaviStats ({ptr['r1']}) r2={const.get('r2')}"))
            new = {}
            if callee in ADDR_FUNCS:
                new["r0"] = callee
            for r in ("r4", "r5", "r6", "r7"):
                if r in ptr:
                    new[r] = ptr[r]
            ptr = new
            const = {k: v for k, v in const.items() if k in ("r4", "r5", "r6", "r7")}
            continue
        m = re.match(r"(strb|strh|str) (r\d+), \[(r\d+),#?([^\]]*)\]", ins)
        if m:
            op, src, base, off = m.groups()
            if base in ptr:
                o = num(off) if off else 0
                if o is None and off in const:
                    o = const[off]
                if isinstance(o, str):
                    o = None
                if o is None or covers(op, o):
                    out.append((path, no, fn, f"{ins}  (base {ptr[base]}, value r{src[1:]}={const.get(src)})"))
            continue
        m = re.match(r"stmia (r\d+)!", ins)
        if m and m.group(1) in ptr:
            out.append((path, no, fn, f"{ins} (base {ptr[m.group(1)]})"))
            continue
        m = re.match(r"(ldr|ldrb|ldrh|ldrsb|ldrsh|lsl|lsr|asr|sub|mul|orr|and|eor|neg|bic|mvn|ldmia|pop) (r\d+)", ins)
        if m:
            ptr.pop(m.group(2), None)
            const.pop(m.group(2), None)
for p, no, fn, what in out:
    print(f"{p.split('/')[-1]}:{no}\t{fn}\t{what}")
print(len(out), file=sys.stderr)
