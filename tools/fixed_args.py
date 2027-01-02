#!/usr/bin/env python3
"""A value that a function's adapter supplies itself has to be the same at every C caller.

  tools/fixed_args.py            every caller that passes another constant than the callee's own adapter (exit 1 if there is one)
  tools/fixed_args.py --list     every constant compared

`Next f(void)` calls its typed function with guest registers and, for what the original loads itself, with constants: draw_arena_tiles(G(SubMenu, R5),
G(u32, 0x06007400)). A rewrite that calls draw_arena_tiles() directly has to repeat that constant. A wrong one passes the function's own test when
the callee returns early in all its calls: battle_tickObjectFrameRefreshSprites_8125198 passed 0x0600A000 (2026-12-30; two routes failed).
Only callers whose original calls that entry are compared: another label of the same code may load another value (sprite_initGuiSprite, loc_8002774).
A data symbol counts as its address, and one that reads a pointer in the ROM as that pointer: pet_menu_frame() passed the table that off_811F0F8
points to where the callee takes the address of the pointer, and 25 routes had a wrong color (2027-01-01).
A caller's argument that is one of its own parameters is followed to its calls in the same part. Arguments that are no constants are not compared.
"""
from __future__ import annotations

import argparse
import functools
import re
import sys
from collections.abc import Iterable
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/abi")]
import gamepaths  # noqa: E402
import lint  # noqa: E402
import tree  # noqa: E402

FUNCTION = re.compile(r"^(static )?(?:inline )?((?:const |struct )*\w+ \*?)(\w+)\(([^;{}]*)\)\s*\{\n(.*?)^\}", re.M | re.S)
ENUM = re.compile(r"\benum\s*\w*\s*\{([^}]*)\}")
ENTRY = re.compile(r"^(\w+)\s*=\s*(.+)$", re.S)
NUMBER = re.compile(r"\(?-?(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*\)?$")
ADDRESS = re.compile(r"^#define A_(\w+) (0x[0-9A-Fa-f]+)u?\b", re.M)
DATA = re.compile(r"^#define (\w+) \(\s*(\*?)\s*\((.*?)\)\s*\(uintptr_t\)A_(\w+)\)", re.M)
ROM = range(0x08000000, 0x0A000000)


@functools.lru_cache(None)
def symbols() -> dict[str, int]:
    """What the headers' data names are worth as an argument: `A_x`, an array `x` and `&x` its address, a pointer `x` in the ROM its value."""
    text = "\n".join(f.read_text() for f in sorted((ROOT / "cport/include").glob("*.h")))
    at = {m[1]: int(m[2], 16) for m in ADDRESS.finditer(text)}
    rom = Path(gamepaths.ORIG_ROM).read_bytes() if Path(gamepaths.ORIG_ROM).exists() else b""
    out = {f"A_{n}": a for n, a in at.items()}
    for name, read, kind, symbol in DATA.findall(text):
        if (a := at.get(symbol)) is None:
            continue
        out[f"&{name}" if read else name] = a
        if read and kind.count("*") > 1 and a in ROM and a - ROM.start + 4 <= len(rom):
            out[name] = int.from_bytes(rom[a - ROM.start:][:4], "little")
    return out


def split(args: str) -> list[str]:
    """The arguments of a call, at the top level."""
    out, depth, start = [], 0, 0
    for i, c in enumerate(args):
        depth += c in "([{"
        depth -= c in ")]}"
        if c == "," and not depth:
            out.append(args[start:i].strip())
            start = i + 1
    return [x for x in [*out, args[start:].strip()] if x]


def calls(name: str, text: str) -> Iterable[list[str]]:
    for m in re.finditer(rf"\b{name}\(", text):
        depth, i = 1, m.end()
        while depth and i < len(text):
            depth += text[i] == "("
            depth -= text[i] == ")"
            i += 1
        yield split(text[m.end():i - 1])


class Part:
    def __init__(self, text: str) -> None:
        self.text = lint.strip(text)[0]
        self.functions = {m[3]: (bool(m[1]), split(m[4]), m[5], m[2].strip()) for m in FUNCTION.finditer(self.text)}
        self.enums: dict[str, str] = {}
        for body in ENUM.findall(self.text):
            self.enums |= {m[1]: m[2].strip() for x in split(body) if (m := ENTRY.match(x))}

    def constant(self, arg: str) -> int | None:
        """The number ARG is, without casts and G(TYPE, ...)."""
        for _ in range(8):
            was = arg = arg.strip()
            if m := re.fullmatch(r"G\([^,()]+,(.*)\)", arg, re.S):
                arg = m[1]
            arg = re.sub(r"^\((?:const |struct )*[A-Za-z_]\w*(?: \w+)*[ *]*\)(?=[\w(&])", "", arg.strip())
            arg = self.enums.get(arg, arg)
            if (known := symbols().get(arg)) is not None:
                return known
            if NUMBER.match(arg):
                return int(arg.strip("()").rstrip("uUlL"), 0) & 0xFFFFFFFF
            if arg == was:
                return None
        return None

    def values(self, function: str, arg: str, depth: int = 3) -> set[int]:
        """The constants ARG can be inside FUNCTION: itself, or what the calls of FUNCTION in this part pass for it."""
        if (n := self.constant(arg)) is not None:
            return {n}
        names = [re.sub(r".*?(\w+)$", r"\1", p, flags=re.S) for p in self.functions[function][1]]
        if arg not in names or not depth or re.search(rf"\b{arg}\s*(?:[-+*/|&^]|<<|>>)?=[^=]", self.functions[function][2]):
            return set()
        out: set[int] = set()
        for other, (_, _, body, _) in self.functions.items():
            for args in calls(function, body):
                if len(args) == len(names):
                    out |= self.values(other, args[names.index(arg)], depth - 1)
        return out


def original_calls() -> dict[str, set[str]]:
    """function of bn6f -> the names its code branches to or loads, with the entries of a jump table it loads."""
    out: dict[str, set[str]] = {}
    code: set[str] = set()                      # labels with an instruction behind them: no tables
    label = ""
    for f in [*(ROOT / "bn6f/asm").glob("*.s"), *(ROOT / "bn6f/data").glob("*.s")]:
        names: set[str] = set()
        for line in f.read_text().splitlines():
            line = line.split("//")[0] if "=" not in line else line
            if m := re.match(r"(\w+):", line):
                label = m[1]
                if not m[1].startswith(("loc_", "locret_", "off_", "dword_", "byte_", "word_")) or m[1] not in out:
                    names = out.setdefault(m[1], set()) if not m[1].startswith(("loc_", "locret_", "off_", "dword_", "byte_", "word_")) else names
            elif m := re.match(r"\s+(?:bl|b|\.word|ldr)\s+(?:r\d+, )?(?:\w+\s*// =)?(\w+)", line):
                names.add(m[1])
                if not line.lstrip().startswith(".word"):
                    code.add(label)
    for name in code & set(out):
        for table in [x for x in out[name] if x in out and x not in code and x != name]:
            out[name] = out[name] | out[table]
    return out


def check(parts: dict[str, str], original: dict[str, set[str]]) -> tuple[list[str], list[str]]:
    """(the constants compared, those that differ)."""
    read = {n: Part(t) for n, t in parts.items()}
    fixed: dict[str, tuple[str, dict[int, int]]] = {}
    for n, p in read.items():
        entry = p.functions.get(n)
        if not entry or entry[3] != "Next":
            continue
        for f, (static, params, _, kind) in p.functions.items():
            if static or kind == "Next":
                continue
            found = [a for a in calls(f, entry[2]) if len(a) == len(params)]
            if len(found) == 1 and (known := {k: v for k, a in enumerate(found[0]) if (v := p.constant(a)) is not None}):
                fixed[f] = (n, known)
    same, wrong = [], []
    names = re.compile(r"\b(" + "|".join(map(re.escape, fixed)) + r")\(") if fixed else None
    for n, p in read.items():
        for f, (_, _, body, _) in p.functions.items():
            for callee in sorted(set(names.findall(body))) if names else ():
                owner, known = fixed[callee]
                if owner == n or owner not in original.get(n, ()):
                    continue
                for k, want in known.items():
                    passed = {got for args in calls(callee, body) if k < len(args) for got in p.values(f, args[k])}
                    if passed:                              # one call with WANT is enough: the original may also enter by another label
                        what = f"{n}: {callee}() argument {k + 1} is {', '.join(map(hex, sorted(passed)))}, {owner} passes {want:#x}"
                        (same if want in passed else wrong).append(what)
    return same, sorted(set(wrong))


def tree_check(texts: Iterable[str] | None = None) -> tuple[int, list[str]]:
    """(constants that agree, what differs) in the C of this tree, or in the files with these TEXTS (tools/gate.py: what is staged)."""
    if texts is None:
        texts = [f.read_text() for f in (ROOT / "cport/src/game").rglob("*.c")]
    same, wrong = check({name: text for cut in map(tree.PART.split, texts) for name, text in zip(cut[1::2], cut[2::2])}, original_calls())
    return len(same), wrong


def main() -> None:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("--list", action="store_true")
    a = ap.parse_args()
    same, wrong = check(tree.parts(ROOT / "cport/src/game"), original_calls())
    if a.list:
        print("\n".join(same))
    print("\n".join([*wrong, f"{len(same)} constants are the callee's own, {len(wrong)} differ"]))
    sys.exit(bool(wrong))


if __name__ == "__main__":
    main()
