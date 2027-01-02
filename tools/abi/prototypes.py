#!/usr/bin/env python3
"""Declarations in cport/src/game that do not fit the function: another number of parameters, or another result type.

  tools/abi/prototypes.py [--game DIR] [--types]        exit 1 if one is found; --types also lists parameters of another type

A file declares the functions of other files itself, so no compiler sees such a mistake: the callee reads a parameter that nobody passed.
On 2027-01-02 two batches that changed the same functions met this way, and seven function tests failed.
"""
from __future__ import annotations

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
HEAD = re.compile(r"^(?!static\b|typedef\b|return\b|else\b|#|Next )([A-Za-z_][\w ]*?[ *]+)(\w+)\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*(;|\{)", re.M)
PLACE = {"IWRAM_CODE", "IWRAM_THUMB", "extern"}      # where the function lives, not what it returns
Shape = tuple[str, tuple[str, ...]]


def shape(result: str, parameters: str) -> Shape:
    out = []
    parameters = re.sub(r"/\*.*?\*/", "", parameters, flags=re.S)
    for p in parameters.split(",") if parameters.strip() not in ("", "void") else ():
        words = p.replace("*", " * ").split()
        if len(words) > 1 and re.fullmatch(r"[A-Za-z_]\w*", words[-1]) and words[-1] not in ("int", "char", "short", "long"):
            words.pop()
        out.append(" ".join(w for w in words if w not in ("const", "struct")))
    return " ".join(w for w in result.replace("*", " * ").split() if w not in PLACE), tuple(out)


def differ(files: dict[str, str]) -> list[tuple[str, str]]:
    """(kind, message): kind is `count`, `result` or `type`."""
    defined: dict[str, tuple[Shape, str]] = {}
    declared: list[tuple[str, Shape, str]] = []
    for name, text in files.items():
        for m in HEAD.finditer(text):
            at, s = f"{name}:{text.count(chr(10), 0, m.start()) + 1}", shape(m[1], m[3])
            if m[4] == "{":
                defined.setdefault(m[2], (s, at))
            else:
                declared.append((m[2], s, at))
    found = []
    for name, s, at in declared:
        if name in defined and defined[name][0] != s:
            d, where = defined[name]
            kind = "count" if len(d[1]) != len(s[1]) else "result" if d[0] != s[0] else "type"
            found.append((kind, f"{at}: {name} is declared {s[0]}({', '.join(s[1])}), but {where} defines {d[0]}({', '.join(d[1])})"))
    return found


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--game", type=Path, default=ROOT / "cport/src/game")
    ap.add_argument("--types", action="store_true")
    a = ap.parse_args()
    found = [m for kind, m in differ({p.relative_to(a.game).as_posix(): p.read_text() for p in sorted(a.game.rglob("*.c"))}) if a.types or kind != "type"]
    print("\n".join(found) or "every declaration fits its function")
    return bool(found)


if __name__ == "__main__":
    raise SystemExit(main())
