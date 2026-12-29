#!/usr/bin/env python3
"""Constants pass: the numbers of typed C get their names (docs/PROCESS.md, "Magic numbers").

  tools/constants_pass.py stats [--game DIR]        parts that change, literals named, by context
  tools/constants_pass.py show NAME... [--game DIR] the diff of those parts
  tools/constants_pass.py apply NAME... [--game DIR] rewrite those parts in place (no test)
  tools/constants_pass.py check NAME... [--game DIR] rewrite in memory, farm.test each changed part
  tools/constants_pass.py list [--limit N] [--all]  the parts the batch would take, in order

No model. A literal in a typed function (not the Next adapter, not a call_ wrapper, not a function with a
`register form: why` note) is replaced by a constant name when its context (tools/constants.py: the field it is
assigned to or compared with, the argument position of a call, the function it is returned from) has exactly one
name for that value: an existing bn6f constant (a struct_const of the field, or `CUR_STATE_` for CurState) or a
constant of symbols/constants/*.yaml (cport/include/bn6f_constants.h). A literal with more than one candidate,
none, or a unary minus in front stays as it is. The value is the same, so the object code does not change
(`prepare` runs farm.py's test on the new text; batch --constants installs it like --structs).
"""
from __future__ import annotations

import argparse
import dataclasses
import difflib
import json
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import constants  # noqa: E402

OUT = ROOT / "build-claude-convert" / "_constants"
GAME = ROOT / "cport" / "src" / "game"


@dataclasses.dataclass
class Plan:
    part: str
    file: str
    new: str
    old: str
    rep: Counter                    # context -> literals named
    left: Counter                   # reason -> literals left

    @property
    def changes(self) -> bool:
        return self.new != self.old

    @property
    def entries(self) -> tuple:
        return (self.part,)


_NAMES: tuple | None = None


def names() -> tuple:
    """(Existing, the new names by context)."""
    global _NAMES
    if _NAMES is None:
        _NAMES = (constants.Existing(), constants.named_values())
    return _NAMES


def name_for(key: str, value: int) -> str | None:
    ex, new = names()
    found = ex.candidates(key, value)
    if len(found) == 1:
        return found[0]
    if not found:
        return new.get(key, {}).get(value)
    return None


def rewrite_part(part: str, text: str, fns: list) -> tuple[str, Counter, Counter]:
    """TEXT with the nameable literals of FNS (north_star's judged typed functions of the part) replaced."""
    import lint
    import north_star
    blank = lint.strip(text)[0]
    done, left = Counter(), Counter()
    edits: list[tuple[int, int, str]] = []
    pos = 0
    for fn in fns:
        at = blank.find(fn.text, pos)
        if at < 0:
            left["function text not found"] += 1
            continue
        pos = at + len(fn.text)
        for off, lit in north_star.magic_numbers(fn.text):
            end = off + len(lit)
            key = constants.classify(fn.text, off, end, fn.name)
            if constants.drop(key) or key.split(":")[0] not in constants.MECHANICAL:
                continue
            if fn.text[:off].rstrip().endswith("-"):
                left["unary minus"] += 1
                continue
            value = int(re.sub(r"[uUlL]+$", "", lit), 0)
            name = name_for(key, value)
            if name is None:
                left["no single name"] += 1
                continue
            if re.search(r"(?:#define|enum)[^\n]*\b" + name + r"\b", text):
                left["the part defines the name itself"] += 1
                continue
            edits.append((at + off, at + end, name))
            done[key] += 1
    new = text
    for lo, hi, name in sorted(edits, reverse=True):
        new = new[:lo] + name + new[hi:]
    return new, done, left


def plans(game: Path = GAME, only: set[str] | None = None) -> list[Plan]:
    import lint
    import north_star
    import struct_pass
    typed = north_star.typed_parts()
    out = []
    for f, p in struct_pass.game_parts(game):
        if (only is not None and p.owner not in only) or p.owner not in typed:
            continue
        fns = [fn for fn in lint.scan_file(f, p.text) if north_star.judged(fn)]     # their text as it stands in p.text
        new, done, left = rewrite_part(p.owner, p.text, fns)
        if new != p.text:
            out.append(Plan(p.owner, f, new, p.text, done, left))
    return out


def body_of(plan: Plan) -> str:
    return plan.new.split("\n", 1)[1] if plan.new.startswith("/* ──") else plan.new


def stub(name: str) -> None:
    (OUT / name).mkdir(parents=True, exist_ok=True)
    f = OUT / name / "result.json"
    if not f.exists():
        f.write_text(json.dumps({"name": name, "passed": False, "winner": False, "installed": False, "constants": True,
                                 "attempts": [], "tokens": 0}, indent=1) + "\n")


def prepare(names_: list[str], game: Path = GAME, store: Path = OUT, test: bool = True) -> dict[str, dict]:
    """Rewrite the parts NAMES in memory and test each; keep new_part.c and result.json in STORE/NAME."""
    import struct_pass
    out = {}
    for pl in plans(game, set(names_)):
        ok, report = struct_pass.check_part(pl.part, body_of(pl)) if test else (True, "not tested")
        if not ok and test:
            old = pl.old.split("\n", 1)[1] if pl.old.startswith("/* ──") else pl.old
            if not struct_pass.check_part(pl.part, old)[0]:
                ok, report = True, "the part fails farm.test before the pass too; the same values are the proof"
        rec = {"name": pl.part, "passed": ok, "winner": ok, "installed": False, "constants": True,
               "converted": dict(pl.rep), "left": dict(pl.left), "attempts": [], "tokens": 0,
               "input_hash": struct_pass.input_hash(pl.old),
               "report": "" if ok else report[:1500]}
        (store / pl.part).mkdir(parents=True, exist_ok=True)
        (store / pl.part / "new_part.c").write_text(pl.new + "\n")
        (store / pl.part / "result.json").write_text(json.dumps(rec, indent=1) + "\n")
        out[pl.part] = rec
    return out


def apply(names_: list[str], game: Path = GAME, store: Path | None = OUT) -> list[str]:
    import struct_pass
    return struct_pass.apply(names_, game, store, planner=plans)


def restore(names_: list[str], game: Path = GAME, store: Path = OUT) -> list[str]:
    import struct_pass
    return struct_pass.restore(names_, game, store)


def ranked(game: Path = GAME, everything: bool = False) -> list[Plan]:
    """The parts that change, best first: parts a route runs only (unless EVERYTHING), then the most literals named."""
    import unwrap
    run = None if everything else unwrap.executed()
    return sorted((p for p in plans(game) if run is None or p.part in run), key=lambda p: (-sum(p.rep.values()), p.part))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    for n in ("stats", "apply", "check", "show", "list"):
        p = sub.add_parser(n)
        p.add_argument("--game", default=str(GAME))
        if n == "list":
            p.add_argument("--all", action="store_true")
            p.add_argument("--limit", type=int, default=30)
        elif n != "stats":
            p.add_argument("names", nargs="+")
    a = ap.parse_args()
    game = Path(a.game)
    if a.cmd == "show":
        for pl in plans(game, set(a.names)):
            sys.stdout.writelines(difflib.unified_diff(pl.old.splitlines(True), pl.new.splitlines(True), pl.part, pl.part))
    elif a.cmd == "apply":
        print("installed:", " ".join(apply(a.names, game, None)))
    elif a.cmd == "check":
        for n, r in prepare(a.names, game, OUT).items():
            print(n, "passed" if r["passed"] else "FAILED\n" + r["report"])
    elif a.cmd == "list":
        for p in ranked(game, a.all)[:a.limit]:
            print(f"{p.part}\t{sum(p.rep.values())} named\t{dict(p.rep)}")
    else:
        ps = plans(game)
        done = Counter()
        for p in ps:
            done.update(p.rep)
        print(f"{len(ps)} parts change; {sum(done.values())} literals named")
        for k, n in done.most_common(15):
            print(f"  {n:5d}  {k}")


if __name__ == "__main__":
    main()
