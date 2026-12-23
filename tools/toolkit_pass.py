#!/usr/bin/env python3
"""No typed function takes the toolkit as a parameter: r10 always holds A_eToolkit, so the body reads the global eToolkit (no model).

  tools/toolkit_pass.py stats          the parameters that can go, and why the others stay
  tools/toolkit_pass.py apply          drop them in every definition, prototype and call of the tree; the parts before are in STATE/pre.pkl
  tools/toolkit_pass.py test [-j N]    farm.py's test of every changed part (tools/param_pass.py test)

A rewrite of one part cannot do this: the function's callers in other parts pass the argument, so all of them change at once.
A parameter stays when a caller passes something that is not known to be the toolkit, when the body assigns it, when the function's
address is taken, or when a hand-written header declares the function."""
from __future__ import annotations

import argparse
import pickle
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / d) for d in ("tools", "tools/abi", "tools/verify", "tools/convert")]
import param_pass as pp  # noqa: E402
import struct_pass as sp  # noqa: E402
import struct_sig as ss  # noqa: E402

pp.STATE = ROOT / "build" / "toolkit-pass"
PARAM = re.compile(r"^\s*(?:const\s+)?Toolkit\s*\*\s*(?:const\s+)?(\w+)\s*$")
GLOBAL = re.compile(r"&\s*eToolkit|G\(\s*Toolkit\s*,\s*(?:R10|A_eToolkit)\s*\)|\(Toolkit \*\)\s*(?:\(uintptr_t\)\s*)?(?:R10|A_eToolkit)")
Edit = tuple[int, int, str]


def edited(text: str, edits: list[Edit]) -> str:
    for lo, hi, new in sorted(edits, reverse=True):
        text = text[:lo] + new + text[hi:]
    return text


def is_toolkit(tree: ss.Tree, owner: str, pos: int, arg: str) -> bool:
    """ARG, at POS of OWNER's part, is the toolkit: the global, R10, or a variable that only ever holds one of them."""
    if GLOBAL.fullmatch(arg):
        return True
    fn = ss.enclosing(tree, owner, pos)
    if not re.fullmatch(r"\w+", arg):
        return False
    b = tree.blank(owner)
    lo, hi = fn.body if fn else next(((m.end() - 1, sp.match_paren(b, m.end() - 1)) for m in re.finditer(r"^Next \w+\(void\)\s*\{", b, re.M)
                                      if m.end() <= pos < sp.match_paren(b, m.end() - 1)), (0, 0))
    values = [m[1].strip() for m in re.finditer(rf"(?<![\w.>]){arg}\s*=(?!=)\s*([^;]*);", b[lo:hi])]
    if fn and any((m := PARAM.match(b[x:y])) and m[1] == arg for x, y in fn.params):
        return not values
    return bool(values) and all(GLOBAL.fullmatch(v) for v in values) and re.search(rf"\bToolkit\s*\*\s*{arg}\b", b[lo:hi]) is not None


def without(b: str, ranges: list[tuple[int, int]], index: int, empty: str) -> Edit:
    """The edit that takes item INDEX out of a comma list at RANGES (each item's text up to its comma)."""
    if len(ranges) == 1:
        return (*ranges[0], empty)
    if index:
        return b.rindex(",", 0, ranges[index][0] + 1), ranges[index][1], ""
    after = ranges[1][0]
    return ranges[0][0], after + len(b[after:]) - len(b[after:].lstrip()), ""


def drop(tree: ss.Tree, fn: ss.Fn, index: int) -> None:
    """Take parameter INDEX, the toolkit, out of FN everywhere; ss.Left (and no change) when impossible."""
    b = tree.blank(fn.owner)
    m = PARAM.match(b[slice(*fn.params[index])])
    assert m
    var = m[1]
    if fn.name in ss.header_names() and not fn.static:
        raise ss.Left("declared in a header")
    scope = tree.scope(fn)
    if scope is None:
        raise ss.Left("several definitions of the name")
    if re.search(r"\bR10\s*=(?!=)", b):
        raise ss.Left("the part writes R10")
    lo, hi = fn.body
    if re.search(rf"(?<![\w.>]){var}\s*(?:=(?!=)|[+\-|&]=|\+\+|--)|&\s*{var}\b(?!\s*->)|\b[A-Za-z_]\w*\s*\*?\s+\**{var}\s*[;=,]", b[lo:hi]):
        raise ss.Left("the body assigns the parameter or declares the name again")
    if re.search(r"\beToolkit\b", b[slice(fn.start, lo)]):
        raise ss.Left("a parameter is named eToolkit")
    edits: dict[str, list[Edit]] = {fn.owner: []}
    for m in re.finditer(rf"(?<![\w.>])(\*\s*)?{var}\b(\s*->\s*)?", b[lo:hi]):
        deref = m[1] and re.search(r"[=(,;{}!&|+\-?:]\s*$|\breturn\s*$", b[lo:lo + m.start()])
        if m[1] and not deref:
            raise ss.Left("a * before the parameter that may be a product")
        edits[fn.owner].append((lo + m.start(), lo + m.end(), "eToolkit." if m[2] and not m[1] else "eToolkit" if m[1] and not m[2] else "&eToolkit"))
    for owner, at, kind in ss.call_sites(tree, fn.name, scope):
        t = tree.blank(owner)
        op = t.index("(", at)
        items = [(x, y) for x, y in sp.split_top(t, op + 1, sp.match_paren(t, op)) if t[x:y].strip()]
        if len(items) != len(fn.params):
            raise ss.Left("a call or prototype with another number of arguments")
        if kind == "call" and not is_toolkit(tree, owner, at, tree.text[owner][slice(*items[index])].strip()):
            raise ss.Left("a caller passes something else")
        if kind != "call" and "Toolkit" not in t[slice(*items[index])]:
            raise ss.Left("a prototype with another type")
        edits.setdefault(owner, []).append(without(t, items, index, "" if kind == "call" else "void"))
    for owner, es in edits.items():
        spans = sorted(es)
        if any(a[1] > c[0] for a, c in zip(spans, spans[1:])):
            raise ss.Left("nested calls")
    for owner, es in edits.items():
        tree.set_text(owner, tidy(edited(tree.text[owner], es), var if owner == fn.owner else ""))


def tidy(text: str, var: str) -> str:
    """Without the locals that held the toolkit for a call, and without the comment line that explained the parameter VAR."""
    b = sp.blank(text)
    for m in reversed(list(re.finditer(r"^[ \t]*(?:const\s+)?Toolkit\s*\*\s*(\w+)\s*=\s*([^;\n]*);[ \t]*\n", b, re.M))):
        end = b.find("\n}", m.end())
        if GLOBAL.fullmatch(m[2].strip()) and not re.search(rf"\b{m[1]}\b", b[m.end():end]):
            text = text[:m.start()] + text[m.end():]
    if var:
        text = re.sub(rf"^ \*[ \t]+{var}[ \t]*(?::|=|-)[^\n]*\n(?= \*(?:/|[ \t]*\n|[ \t]+\w+[ \t]*(?::|=|-)))", "", text, flags=re.M)
    return text


def run(tree: ss.Tree) -> tuple[int, Counter[str], list[tuple[str, str]]]:
    """Every parameter that can go, until none is left: a caller that hands its own parameter on follows its callee or goes first."""
    n = 0
    while True:
        done, left, where = 0, Counter(), []
        for owner in tree.owners():
            again = True
            while again:
                again = False
                for fn in tree.fns(owner):
                    k = next((i for i, (x, y) in enumerate(fn.params) if PARAM.match(tree.blank(owner)[x:y])), None)
                    if k is None or (fn.name, "stays") in where:
                        continue
                    try:
                        drop(tree, fn, k)
                    except ss.Left as e:
                        left[str(e)] += 1
                        where += [(fn.name, "stays"), (fn.name, str(e))]
                        continue
                    done += 1
                    again = True
                    break
        n += done
        if not done:
            return n, left, [w for w in where if w[1] != "stays"]


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=("stats", "apply", "test"))
    ap.add_argument("-j", "--jobs", type=int, default=4)
    a = ap.parse_args()
    if a.cmd == "test":
        raise SystemExit(pp.test(a.jobs) != 0)
    tree = ss.load()
    n, left, where = run(tree)
    changed = sorted(o for o in tree.text if tree.text[o] != tree.old[o])
    print(f"{n} toolkit parameters go, {len(changed)} parts change; {sum(left.values())} stay: {dict(left)}")
    for name, why in where:
        print(f"  {name}: {why}")
    if a.cmd == "apply":
        pp.STATE.mkdir(parents=True, exist_ok=True)
        (pp.STATE / "pre.pkl").write_bytes(pickle.dumps(tree.old))
        (pp.STATE / "changed.txt").write_text("\n".join(changed))
        pp.write({o: tree.text[o].rstrip() for o in changed}, tree.file)


if __name__ == "__main__":
    main()
