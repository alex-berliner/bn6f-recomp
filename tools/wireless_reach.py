#!/usr/bin/env python3
"""Which link-excluded functions only the GBA wireless adapter (RFU) can run (class `wireless` of
symbols/coverage-exclude.tsv; user, 2026-12-20: wireless code stays out of the north star, link cable code counts).

  tools/wireless_reach.py            one row per `link:` or `wireless:` line: address, name, class, verdict
  tools/wireless_reach.py --check    print only the lines whose class and verdict disagree (exit 1 if any)

Verdict, over the referrer graph of tools/never_run_roots.py (bl/b, ROM words, fallthrough):
  ran       some execution map enters it: a route or a cable link session (build/intervene/exec-maps-spare/*.json,
            tools/traces/links.tsv), so it is not wireless-only
  wireless  run functions reach it through the graph, but no longer once the wireless gates below are cut
  cable     a path from run code avoids every wireless gate (a cable session or other code may run it)
  noroot    run functions do not reach it even with the gates in place (needs its own proof)
Passed through: every never-run function except unused, unreachable and gregar ones (those never run).
Link-excluded functions are passed through, so a function counts as wireless only when no cable path exists.

The wireless gates (each proven in docs/reviews/never-run-roots.md):
  - off_8129FF4 +8..+0x10: sub-states 8, 0xC, 0x10 of the comm connect screen sub_8129FE0, the wireless-adapter
    session (sub-state 8 needs the adapter id 0x8001 from rfu_checkIdMatch); "Proofs (2026-12-05)" group 4
  - off_8048FF8 +8: save callback state 8, the wireless lobby, entered only after initSaveStateBlock_8048F9C(0),
    called only by link_waitFadeThenInitLinkAndSaveBlock_812A0E8 (wireless session) and code under the unreferenced sub_8131F20; "Menu pass w4m"
  - cb_80395A4: main subsystem 0x18, entered only from the dead title choice 2 and lobby sub-state 0x58, which
    needs the adapter; "Wireless lobby, AI 0x17 action 0xE, HUD bits"
  - off_803EAF8 +4, +8: eStruct200BC30 modes 4 and 8, the adapter's (sub_8129F04 sends them to sub_8129FE0; a
    cable session runs mode 0), and the mode-0xC sites 0x08020152/0x08020156 (title choice 2, dead); "RFU session modes"
  - off_804646C +0x18..+0x20 and +0x84: GUI sprite types 6, 7, 8 (spawned only in subsystem 0x18) and 0x21 (spawned
    only by initAreaScene in wireless sub-state 0xC); "Wireless lobby ..." and "Proofs (2026-12-05)" group 4
  - battle mode 1 (only battleSettingsList0[0], loaded only by battle_runBattleBootState in subsystem 0x18): HUD bit 5
    slots of off_801BF04/off_801BF88/off_801DA6C/off_801DAF0 +0x14, request site 0x08027DC8, and site 0x0800B1CC;
    "Wireless lobby ..." (HUD bits) and "Battle setting gates"
"""
import glob
import json
import os
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
for p in ("tools", "tools/verify", "tools/lifter"):
    sys.path.insert(0, os.path.join(ROOT, p))
import coverage  # noqa: E402
import coverage_exclude as ce  # noqa: E402
import never_run_roots as nrr  # noqa: E402

GATES = {
    "kill_words": [("off_8129FF4", 8, 20), ("off_8048FF8", 8, 12), ("off_803EAF8", 4, 12),
                   ("off_804646C", 24, 36), ("off_804646C", 132, 136),
                   ("off_801BF04", 20, 24), ("off_801BF88", 20, 24), ("off_801DA6C", 20, 24), ("off_801DAF0", 20, 24)],
    "kill_sites": [0x08020152, 0x08020156, 0x08027DC8, 0x0800B1CC],
    "kill_nodes": ["cb_80395A4"],
}
LINKISH = ("link", "wireless")


def main() -> None:
    check = "--check" in sys.argv
    r, unused, _bt, words, falls, _mentions, _wo, _line_func = ce.analyse()
    code_refs, lit_users = ce.decode_code_refs(r)
    pred, _dlabels, _dnames = nrr.build_graph(r, code_refs, lit_users, words, falls)
    ran = set()
    for path in glob.glob(os.path.join(ROOT, "build", "intervene", "exec-maps-spare", "*.json")):
        ran |= {int(pc) & ~1 for pc in json.load(open(path))["first"]}
    ran_funcs = {a for a in r.starts if a in ran}
    excl = coverage.load_exclusions()
    klass = {a: why.split(":", 1)[0].strip() for a, why in excl.items()}
    gone = set(unused) | {a for a, k in klass.items() if k not in LINKISH}

    def addr_of(nm: str) -> int:
        return r.by_name.get(nm) or r.info.label_names[nm]

    kw = [(addr_of(lab) + lo, addr_of(lab) + hi) for lab, lo, hi in GATES["kill_words"]]
    ks = set(GATES["kill_sites"])
    kn = {addr_of(n) for n in GATES["kill_nodes"]}

    def cut(kind, at) -> bool:
        if at is None:
            return False
        return (kind in ("word", "lit") and any(lo <= at < hi for lo, hi in kw)) or at in ks

    def reach(gated: bool) -> set[int]:
        succ = defaultdict(list)
        for dst, lst in pred.items():
            for src, kind, at in lst:
                if not (gated and cut(kind, at)):
                    succ[src].append(dst)
        seen, stack = set(ran_funcs), list(ran_funcs)
        while stack:
            for y in succ.get(stack.pop(), ()):
                if y not in seen and y not in gone and not (gated and y in kn):
                    seen.add(y)
                    stack.append(y)
        return seen

    base, gated = reach(False), reach(True)
    bad = 0
    for a in sorted(a for a, k in klass.items() if k in LINKISH):
        verdict = ("ran" if a in ran else "noroot" if a not in base else "cable" if a in gated else "wireless")
        name = r.meta[a][3] if a in r.meta else "?"
        wrong = (klass[a] == "wireless") != (verdict == "wireless")
        bad += wrong
        if not check or wrong:
            print(f"0x{a:08X}\t{name}\t{klass[a]}\t{verdict}")
    if check:
        print(f"{bad} lines whose class and verdict disagree", file=sys.stderr)
        sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
