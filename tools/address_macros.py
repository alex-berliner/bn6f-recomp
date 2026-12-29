#!/usr/bin/env python3
"""Address macros: `#define MARKER_SIZE A_dword_20096AC` becomes the name of the memory, not of its address.

  tools/address_macros.py stats [--game DIR]     macros that stand for an address, uses in accesses, what is left and why
  tools/address_macros.py open [--game DIR]      1. put the label where the macro is used in an access
  tools/address_macros.py close [--game DIR]     3. put the macro's name back

No model. A part that names an address with its own macro (`LD32(MARKER_SIZE)`) hides it: tools/data_types.py types the
labels it finds in accesses and tools/struct_pass.py turns the access into one of the typed label, and both read `A_...`.
`open` puts the label into the address of each LDn/STn (and into the value a local starts with) and keeps the macro's
name in build-claude-convert/_macros.json; 2. data_types and struct_pass run; `close` gives the name back: where every
use of the label became the variable (`dword_20096AC`), the macro names the variable (`#define MARKER_SIZE dword_20096AC`,
`MARKER_SIZE >> 16`), else the part gets the macro as it was. A number with no label at that address stays, and so does
a label with an offset, unless there is a label at the sum.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import cformat  # noqa: E402
import struct_pass as sp  # noqa: E402

GAME = ROOT / "cport" / "src" / "game"
STORE = ROOT / "build-claude-convert" / "_macros.json"
MACRO = re.compile(r"^#define[ \t]+(\w+)[ \t]+(\(?[^\n]*?\)?)[ \t]*(?:/[/*][^\n]*)?$", re.M)
ADDRESS = re.compile(r"\(?\s*(A_\w+(?:\s*\+\s*(?:0[xX][0-9A-Fa-f]+|\d+)u?)?|0[xX]0[2389][0-9A-Fa-f]{6}[uU]?)\s*\)?")


def labels() -> dict[int, str]:
    """Address -> the first label bn6f_syms.h has there."""
    out: dict[int, str] = {}
    for n, a in re.findall(r"^#define (A_\w+) (0[xX][0-9A-Fa-f]+)u\b", sp.SYMS.read_text(), re.M):
        out.setdefault(int(a, 16), n)
    return out


def macros(text: str, at: dict[int, str], left: Counter) -> dict[str, str]:
    """The macros of TEXT that stand for a labelled address: name -> `A_x`."""
    out = {}
    of = {n: a for a, n in at.items()}
    for m in MACRO.finditer(sp.blank(text)):
        q = ADDRESS.fullmatch(text[m.start(2):m.end(2)].strip())
        if not q or m[1].startswith("A_"):                       # a label the part defines itself has its own name already
            continue
        v = re.sub(r"\s+", " ", q[1])
        if v[0] == "0" or "+" in v:
            base, _, more = v.partition("+")
            start = of.get(base.strip()) if v[0] != "0" else 0
            total = None if start is None else start + int((more or base).strip().rstrip("uU"), 0)
            if total is None or total not in at:
                left["a number with no label" if v[0] == "0" else "a label and an offset, with no label there"] += 1
                continue
            v = at[total]
        out[m[1]] = v
    return out


def rewrite(owner: str, text: str, at: dict[int, str], done: Counter, left: Counter) -> str:
    """The part TEXT with its address macros opened."""
    ms = macros(text, at, left)
    if not ms:
        return text
    b = sp.blank(text)
    rx = re.compile(r"(?<![\w.>])(" + "|".join(sorted(map(re.escape, ms), key=len, reverse=True)) + r")\b")
    spans: list[tuple[int, int]] = []
    for ac in sp.ACCESS.finditer(b):
        p = ac.end() - 1
        q = sp.match_paren(b, p)
        if q > 0:
            spans.append(sp.split_top(b, p + 1, q)[0])
    for g in re.finditer(r"(?<![\w.])G\(\s*\w+\s*,", b):               # G(u8, TABLE + i)
        q = sp.match_paren(b, b.index("(", g.start()))
        if q > 0:
            spans.append((g.end(), q))
    for d in re.finditer(r"(?<![\w.])(?:const\s+)?u32\s+\w+\s*=(?!=)", b):
        spans.append((d.end(), sp.expr_end(b, d.end(), len(b))))
    edits: dict[int, tuple[int, str]] = {}
    done_here: Counter = Counter()
    seen: set[int] = set()
    for lo, hi in spans:
        for m in rx.finditer(b, lo, hi):
            v = ms[m[1]]
            edits[m.start()] = (m.end(), v)
            if m.start() not in seen:
                seen.add(m.start())
                done[m[1]] += 1
                done_here[m[1]] += 1
    for a in sorted(edits, reverse=True):
        text = text[:a] + edits[a][1] + text[edits[a][0]:]
    used = {n for n in ms if done_here[n]}
    KEPT.setdefault(owner, {}).update({n: ms[n] for n in used})
    return text


KEPT: dict[str, dict[str, str]] = {}


def close(text: str, names: dict[str, str], done: Counter) -> str:
    """The part TEXT after the passes, with the macros NAMES (name -> label) back in place of the labels."""
    for n, label in names.items():
        b, var = sp.blank(text), label[2:]
        line = re.search(rf"^#define[ \t]+{n}[ \t]+(\(?[^\n]*?\)?)(?=[ \t]*(?:/[/*][^\n]*)?$)", text, re.M)
        if not line:
            continue
        as_address = [m for m in re.finditer(rf"(?<![\w.>]){label}\b", b) if not text[text.rfind("\n", 0, m.start()) + 1:m.start()].startswith("#")]     # other macros keep the label
        as_variable = list(re.finditer(rf"(?<![\w.>]){var}\b", b))
        others = len(re.findall(rf"(?<![\w.>]){n}\b", b)) - 1
        if as_variable and not as_address and not others:                   # the name of the memory
            edits, kind = [(m.start(), m.end(), n) for m in as_variable] + [(line.start(1), line.end(1), var)], "variable"
        else:
            edits, kind = [(m.start(), m.end(), n) for m in as_address], "address"
        for lo, hi, new in sorted(edits, reverse=True):
            text = text[:lo] + new + text[hi:]
        done[kind] += 1
    return text


def main() -> None:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("cmd", choices=("stats", "open", "close"))
    ap.add_argument("--game", default=str(GAME))
    a = ap.parse_args()
    import layout
    at, done, left, changed = labels(), Counter(), Counter(), 0
    if a.cmd == "close":
        KEPT.update(json.loads(STORE.read_text()))
    for file, text in layout.read_game(game_dir=a.game).items():
        if not layout.PART.search(text):
            continue
        head, parts = layout.parts_of(file, text)
        new = [close(p.text, KEPT.get(p.owner, {}), done) if a.cmd == "close" else rewrite(p.owner, p.text, at, done, left) for p in parts]
        n = sum(x != p.text for x, p in zip(new, parts))
        changed += n
        if n and a.cmd != "stats":
            cformat.write(Path(a.game) / file, head + "\n\n".join(new) + "\n")
    if a.cmd == "close":
        print(f"{done['variable']} macros name a variable now, {done['address']} an address as before; {changed} parts")
        return
    if a.cmd == "open":
        STORE.parent.mkdir(parents=True, exist_ok=True)
        STORE.write_text(json.dumps(KEPT, indent=1) + "\n")
    print(f"{len(done)} macros opened in {sum(done.values())} places, {changed} parts; left: "
          + (", ".join(f"{k} {v}" for k, v in left.most_common()) or "-"))


if __name__ == "__main__":
    main()
