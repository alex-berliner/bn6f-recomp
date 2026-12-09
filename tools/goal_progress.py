#!/usr/bin/env python3
"""One percentage for the combined naming + conversion goal (set 2026-12-09), and its change since the last run.

  tools/goal_progress.py            print each part, the overall percentage and the change since the last
                                    recorded run, and record this run (build/goal-progress.tsv)
  tools/goal_progress.py --dry      print only, record nothing

Parts and weights (by expected work). A count part is the share of the way from its baseline (2026-12-09
17:58) to its target; a step part is the share of its checks that hold.
  1  counts in tools/project_stats.py  5%   project_stats prints the three new counts
  2  meaning score back               10%   scorer in tools/sig/, scores rescored after 2026-12-09, in State
  3  naming step in the batch         10%   claude_batch.py has a naming step, PROCESS.md section 4 says so
  4  backlog named                    35%   placeholder names 702 -> 100; no db entry 322 -> 0
  5  struct Unk fields                15%   170 -> 50 in bn6f/include/structs
  6  executed lifted-only             25%   5,245 -> 4,500
"""
from __future__ import annotations

import argparse
import datetime as dt
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import funcindex  # noqa: E402
from verify import coverage  # noqa: E402

MAPS = ROOT / "build" / "intervene" / "exec-maps-spare"
HISTORY = ROOT / "build" / "goal-progress.tsv"
PLACEHOLDER = re.compile(r"^(sub|loc|nullsub)_")
START = dt.datetime(2026, 12, 9, 17, 58).timestamp()


def share(now: float, base: float, target: float) -> float:
    """How far NOW has come from BASE toward TARGET, in 0..1."""
    return max(0.0, min(1.0, (base - now) / (base - target))) if base != target else 1.0


def counts() -> dict[str, int]:
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    ranges = funcindex.unit_ranges(funcindex.LIFTED_DIR)
    find = funcindex.unit_finder(ranges)
    maps = coverage.load_maps(str(MAPS))
    hit = {find(pc) for pc in set().union(*maps.values())} - {None}
    structs = "\n".join(p.read_text(errors="replace") for p in (ROOT / "bn6f/include/structs").glob("*.inc"))
    return {
        "placeholder": sum(1 for n in readable if PLACEHOLDER.match(n)),
        "no_db": sum(1 for n in readable if not (ROOT / "symbols/db" / f"{n}.yaml").exists()),
        "unk": len(re.findall(r"\b(?:Unk|unk)_?[0-9a-fA-F]{2,3}\b", structs)),
        "lifted_only": len((hit & set(ranges)) - readable),
    }


def steps() -> dict[str, float]:
    def text(path: str) -> str:
        p = ROOT / path
        return p.read_text(errors="replace") if p.exists() else ""
    stats = subprocess.run([sys.executable, str(ROOT / "tools/project_stats.py")], cwd=ROOT,
                           capture_output=True, text=True, timeout=900).stdout
    p1 = [bool(re.search(r"placeholder name", stats)), bool(re.search(r"without a symbols/db entry", stats)),
          bool(re.search(r"Unk fields", stats))]
    scores = ROOT / "symbols/meaning_scores.tsv"
    state = text("docs/PROCESS.md").split("## State", 1)[-1][:6000]
    p2 = [(ROOT / "tools/sig/rank_meaning.py").exists(),
          scores.exists() and scores.stat().st_mtime > START,
          "meaning score" in state.lower()]
    batch = text("tools/claude_batch.py")
    p3 = [bool(re.search(r"def name_batch\b", batch)), "naming step" in text("docs/PROCESS.md").lower()]
    return {"1": sum(p1) / 3, "2": sum(p2) / 3, "3": sum(p3) / 2}


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dry", action="store_true", help="print only, record nothing")
    opt = ap.parse_args()
    c, s = counts(), steps()
    parts = [
        ("1", "counts in project_stats", 5, s["1"], ""),
        ("2", "meaning score back", 10, s["2"], ""),
        ("3", "naming step in the batch", 10, s["3"], ""),
        ("4", "backlog named", 35, (share(c["placeholder"], 702, 100) + share(c["no_db"], 322, 0)) / 2,
         f"placeholder {c['placeholder']} (702 -> 100), no db entry {c['no_db']} (322 -> 0)"),
        ("5", "struct Unk fields", 15, share(c["unk"], 170, 50), f"{c['unk']} (170 -> 50)"),
        ("6", "executed lifted-only", 25, share(c["lifted_only"], 5245, 4500), f"{c['lifted_only']:,} (5,245 -> 4,500)"),
    ]
    overall = sum(w * p for _, _, w, p, _ in parts)
    last = None
    if HISTORY.exists():
        rows = [l.split("\t") for l in HISTORY.read_text().splitlines() if l and not l.startswith("#")]
        last = rows[-1] if rows else None
    for key, label, w, p, note in parts:
        print(f"  {key} {label:<26} {p:6.1%} of {w:2d}%  {note}")
    delta = f", {overall - float(last[1]):+.1f} points since {last[0]}" if last else ""
    print(f"overall {overall:.1f}%{delta}")
    if not opt.dry:
        os.makedirs(HISTORY.parent, exist_ok=True)
        new = not HISTORY.exists()
        with HISTORY.open("a") as f:
            if new:
                f.write("# when\toverall\tplaceholder\tno_db\tunk\tlifted_only\n")
            f.write(f"{dt.datetime.now():%Y-%m-%d %H:%M}\t{overall:.1f}\t{c['placeholder']}\t{c['no_db']}\t"
                    f"{c['unk']}\t{c['lifted_only']}\n")


if __name__ == "__main__":
    main()
