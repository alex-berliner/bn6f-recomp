#!/usr/bin/env python3
"""The project's north star in one percentage: how much of the game is documented and how much is typed C.

  tools/north_star.py          print both halves, the overall percentage, the change since the last
                               recorded run, and record this run (build/north-star.tsv)
  tools/north_star.py --dry    print only, record nothing

Symbols documented: every label counts once, done when
  - a function (a lifted unit): it has a descriptive name (not sub_/loc_/nullsub_/thumb_) and a
    symbols/db entry;
  - a struct field (bn6f/include/structs/*.inc): its name is not an Unk_XX placeholder;
  - a data label (bn6f/data/**/*.s): its name is not a placeholder (byte_/word_/dword_/off_/unk_...+address).
C conversion: a lifted function is done when its readable C is typed (a thin adapter over typed C);
register-form bodies and lifted-only functions are not.
The overall percentage is the mean of the two halves.
"""
from __future__ import annotations

import argparse
import datetime as dt
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import funcindex  # noqa: E402
import project_stats  # noqa: E402

HISTORY = ROOT / "build" / "north-star.tsv"
FUNC_PLACEHOLDER = re.compile(r"^(sub|loc|nullsub|thumb)_")
FIELD_PLACEHOLDER = re.compile(r"(Unk|unk)_?[0-9a-fA-F]{2,3}\b")
DATA_PLACEHOLDER = re.compile(r"^(byte|hword|word|dword|off|unk|stru|jt|a|asc|loc|sub)_[0-9A-Fa-f]{5,}$")
FIELD = re.compile(r"^\s*u(?:0|8|16|32)\s+(\w+)", re.M)
LABEL = re.compile(r"^(\w+)::?", re.M)


def symbols() -> dict[str, tuple[int, int]]:
    """(documented, total) for functions, struct fields and data labels."""
    db = {p.stem for p in (ROOT / "symbols/db").glob("*.yaml")}
    units = funcindex.unit_ranges(funcindex.LIFTED_DIR)
    functions = (sum(1 for n in units if not FUNC_PLACEHOLDER.match(n) and n in db), len(units))
    fields = [m[1] for p in sorted((ROOT / "bn6f/include/structs").glob("*.inc"))
              for m in FIELD.finditer(p.read_text(errors="replace"))]
    struct = (sum(1 for f in fields if not FIELD_PLACEHOLDER.search(f)), len(fields))
    labels = {m[1] for p in sorted(set((ROOT / "bn6f/data").rglob("*.s")))
              for m in LABEL.finditer(p.read_text(errors="replace"))}
    data = (sum(1 for n in labels if not DATA_PLACEHOLDER.match(n)), len(labels))
    return {"functions": functions, "struct fields": struct, "data labels": data}


def conversion() -> tuple[int, int, int]:
    """(typed, register form, all lifted functions)."""
    units = funcindex.unit_ranges(funcindex.LIFTED_DIR)
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    kinds = project_stats.lint_kinds()
    typed = sum(1 for n in units if n in readable and kinds.get(n) == "adapter")
    register = sum(1 for n in units if n in readable and kinds.get(n) != "adapter")
    return typed, register, len(units)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dry", action="store_true", help="print only, record nothing")
    opt = ap.parse_args()
    sym = symbols()
    done, total = sum(d for d, _ in sym.values()), sum(t for _, t in sym.values())
    symbols_pct = 100 * done / total
    typed, register, lifted = conversion()
    c_pct = 100 * typed / lifted
    overall = (symbols_pct + c_pct) / 2
    last = None
    if HISTORY.exists():
        rows = [l.split("\t") for l in HISTORY.read_text().splitlines() if l and not l.startswith("#")]
        last = rows[-1] if rows else None

    def change(now: float, column: int) -> str:
        return f"  ({now - float(last[column]):+.2f} since {last[0]})" if last else ""

    print(f"symbols documented  {symbols_pct:5.1f}%{change(symbols_pct, 2)}")
    for kind, (d, t) in sym.items():
        print(f"    {kind:<14} {d:>6,} of {t:>6,}  {100 * d / t:5.1f}%")
    print(f"C conversion        {c_pct:5.1f}%{change(c_pct, 3)}")
    print(f"    typed C        {typed:>6,} of {lifted:>6,}  (register form {register:,}, lifted only {lifted - typed - register:,})")
    print(f"north star          {overall:5.1f}%{change(overall, 1)}")
    if not opt.dry:
        os.makedirs(HISTORY.parent, exist_ok=True)
        new = not HISTORY.exists()
        with HISTORY.open("a") as f:
            if new:
                f.write("# when\tnorth_star\tsymbols\tc_conversion\n")
            f.write(f"{dt.datetime.now():%Y-%m-%d %H:%M}\t{overall:.2f}\t{symbols_pct:.2f}\t{c_pct:.2f}\n")


if __name__ == "__main__":
    main()
