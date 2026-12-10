#!/usr/bin/env python3
"""The project's north star in one percentage: how well the game is documented and how far its C has come.

  tools/north_star.py          print both halves, the overall percentage, the change since the last
                               recorded run, and record this run (build/north-star-levels.tsv)
  tools/north_star.py --dry    print only, record nothing

Both halves give each item a level, worth 0, 1/3, 2/3 or 1 (user, 2026-12-10).

Symbols documented: every label counts once (a function is a lifted unit; a struct field is a field of
bn6f/include/structs/*.inc; a data label is a label in bn6f/data/**/*.s). Its level:
  0    a placeholder name (sub_/loc_/nullsub_/thumb_, Unk_XX, byte_/word_/off_/...+address) with no entry
  1/3  hypothesis: an entry with status hypothesis, or a real name with no symbols/db entry (a name
       nobody recorded evidence for, which is what a hypothesis is)
  2/3  probable: an entry with status probable
  1    confirmed: an entry with status confirmed (§6: seen at runtime)
The entry is symbols/db/NAME.yaml; a placeholder with an entry counts by the entry's status.

C conversion: every lifted function counts once. Its level:
  0    lifted only
  1/3  register form: readable C that works on the guest registers
  2/3  typed C: a thin adapter over a typed C function
  1    idiomatic: typed C that passes idiomatic() (none yet: the check is still to come)

The overall percentage is the mean of the two halves. The earlier measure (a symbol done when named with
an entry, C done when typed) is printed as "before levels" and kept in build/north-star.tsv's columns.
"""
from __future__ import annotations

import argparse
import datetime as dt
import os
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import funcindex  # noqa: E402
import project_stats  # noqa: E402

HISTORY = ROOT / "build" / "north-star-levels.tsv"
FUNC_PLACEHOLDER = re.compile(r"^(sub|loc|nullsub|thumb)_")
FIELD_PLACEHOLDER = re.compile(r"(Unk|unk)_?[0-9a-fA-F]{2,3}\b")
DATA_PLACEHOLDER = re.compile(r"^(byte|hword|word|dword|off|unk|stru|jt|a|asc|loc|sub)_[0-9A-Fa-f]{5,}$")
FIELD = re.compile(r"^\s*u(?:0|8|16|32)\s+(\w+)", re.M)
LABEL = re.compile(r"^(\w+)::?", re.M)
STATUS = re.compile(r"^status:\s*(\w+)", re.M)
LEVEL = {"hypothesis": 1, "probable": 2, "confirmed": 3}
SYM_LEVELS = ("none", "hypothesis", "probable", "confirmed")
C_LEVELS = ("lifted only", "register form", "typed", "idiomatic")


def statuses() -> dict[str, str]:
    """symbols/db entry name -> its status (read with a regex: 15,000 YAML parses would take a minute)."""
    out = {}
    for p in (ROOT / "symbols/db").glob("*.yaml"):
        m = STATUS.search(p.read_text(errors="replace"))
        out[p.stem] = m[1] if m else ""
    return out


def level(name: str, placeholder: bool, status: dict[str, str]) -> int:
    if name in status:
        return LEVEL.get(status[name], 1)
    return 0 if placeholder else 1


def symbols() -> tuple[dict[str, Counter], float]:
    """Per kind (functions, struct fields, data labels): how many items sit at each level 0 to 3; and the earlier
    measure for comparison (a function done when named with an entry, a field or label when named)."""
    st = statuses()
    units = funcindex.unit_ranges(funcindex.LIFTED_DIR)
    fields = [m[1] for p in sorted((ROOT / "bn6f/include/structs").glob("*.inc"))
              for m in FIELD.finditer(p.read_text(errors="replace"))]
    labels = {m[1] for p in sorted(set((ROOT / "bn6f/data").rglob("*.s")))
              for m in LABEL.finditer(p.read_text(errors="replace"))}
    levels = {
        "functions": Counter(level(n, bool(FUNC_PLACEHOLDER.match(n)), st) for n in units),
        "struct fields": Counter(level(f, bool(FIELD_PLACEHOLDER.search(f)), st) for f in fields),
        "data labels": Counter(level(n, bool(DATA_PLACEHOLDER.match(n)), st) for n in labels),
    }
    done = (sum(1 for n in units if not FUNC_PLACEHOLDER.match(n) and n in st)
            + sum(1 for f in fields if not FIELD_PLACEHOLDER.search(f))
            + sum(1 for n in labels if not DATA_PLACEHOLDER.match(n)))
    return levels, 100 * done / (len(units) + len(fields) + len(labels))


def idiomatic(name: str) -> bool:
    """Whether NAME's typed C reads as idiomatic C (the check is still to come: nothing passes yet)."""
    return False


def conversion() -> Counter:
    """How many lifted functions sit at each C level 0 to 3."""
    units = funcindex.unit_ranges(funcindex.LIFTED_DIR)
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    kinds = project_stats.lint_kinds()
    out = Counter()
    for n in units:
        if n not in readable:
            out[0] += 1
        elif kinds.get(n) != "adapter":
            out[1] += 1
        else:
            out[3 if idiomatic(n) else 2] += 1
    return out


def pct(c: Counter) -> float:
    return 100 * sum(lv * n for lv, n in c.items()) / 3 / sum(c.values())


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dry", action="store_true", help="print only, record nothing")
    opt = ap.parse_args()
    sym, before_sym = symbols()
    all_sym = sum(sym.values(), Counter())
    symbols_pct = pct(all_sym)
    conv = conversion()
    c_pct = pct(conv)
    overall = (symbols_pct + c_pct) / 2
    before_c = 100 * (conv[2] + conv[3]) / sum(conv.values())
    last = None
    if HISTORY.exists():
        rows = [l.split("\t") for l in HISTORY.read_text().splitlines() if l and not l.startswith("#")]
        last = rows[-1] if rows else None

    def change(now: float, column: int) -> str:
        return f"  ({now - float(last[column]):+.2f} since {last[0]})" if last else ""

    def levels(c: Counter, names: tuple[str, ...]) -> str:
        return ", ".join(f"{names[lv]} {c[lv]:,}" for lv in range(4))

    print(f"symbols documented  {symbols_pct:5.1f}%{change(symbols_pct, 2)}")
    for kind, c in sym.items():
        print(f"    {kind:<14} {pct(c):5.1f}%  ({levels(c, SYM_LEVELS)})")
    print(f"C conversion        {c_pct:5.1f}%{change(c_pct, 3)}")
    print(f"    functions      {levels(conv, C_LEVELS)}")
    print(f"north star          {overall:5.1f}%{change(overall, 1)}")
    print(f"before levels: north star {(before_sym + before_c) / 2:.1f}%, symbols {before_sym:.1f}%, "
          f"C {before_c:.1f}%")
    if not opt.dry:
        os.makedirs(HISTORY.parent, exist_ok=True)
        new = not HISTORY.exists()
        with HISTORY.open("a") as f:
            if new:
                f.write("# when\tnorth_star\tsymbols\tc_conversion\tbefore_north_star\tbefore_symbols\tbefore_c\n")
            f.write(f"{dt.datetime.now():%Y-%m-%d %H:%M}\t{overall:.2f}\t{symbols_pct:.2f}\t{c_pct:.2f}\t"
                    f"{(before_sym + before_c) / 2:.2f}\t{before_sym:.2f}\t{before_c:.2f}\n")


if __name__ == "__main__":
    main()
