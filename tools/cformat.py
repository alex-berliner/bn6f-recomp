#!/usr/bin/env python3
"""The layout of the C in cport/src/game: one clang-format style (docs/PROCESS.md, "Formatting").

  tools/cformat.py check [FILES]    exit 1 when a file of cport/src/game is not formatted (default: all of them)
  tools/cformat.py apply [FILES]    format them

The style is cport/src/game/.clang-format, and the program is pinned: another version lays code out differently
(uv tool install clang-format==21.1.2).

For the tools that read or write that C with regular expressions:
  read(path)         a file in the reading layout, flat(): each statement and each function head on one line
  write(path, text)  a file from any layout, formatted
  reading(text)      C text from anywhere as read() gives it: formatted, then in the reading layout
  pretty(text)       C text, formatted. Works part by part (`/* ── NAME ── */`), and keeps what it has formatted once
"""
from __future__ import annotations

import argparse
import functools
import hashlib
import os
import re
import shutil
import subprocess
import sys
from collections.abc import Iterable
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GAME = ROOT / "cport" / "src" / "game"
STYLE = GAME / ".clang-format"
VERSION = "21.1.2"
INSTALL = f"uv tool install clang-format=={VERSION}"
PASSES = 4          # one pass is not always stable (a comment that moves changes the next line's columns); two were enough so far
BATCH = 400_000     # characters of C in one clang-format run
PART = re.compile(r"^/\* ── \w+ ── \*/", re.M)


class FormatError(RuntimeError):
    """clang-format is missing, has another version or refuses the text."""


@functools.cache
def program() -> str:
    """The path of the pinned clang-format."""
    found = shutil.which("clang-format") or str(Path.home() / ".local" / "bin" / "clang-format")
    try:
        shown = subprocess.run([found, "--version"], capture_output=True, text=True, timeout=60, check=False).stdout
    except OSError:
        raise FormatError(f"clang-format is not installed: {INSTALL}") from None
    if VERSION not in shown.split():
        raise FormatError(f"clang-format {VERSION} is needed, found `{shown.strip()}`: {INSTALL}")
    return found


# ── formatting ──

def _run(text: str) -> str:
    """TEXT as clang-format leaves it when run until nothing changes."""
    for _ in range(PASSES):
        done = subprocess.run([program(), f"--style=file:{STYLE}", "--assume-filename=part.c"], input=text, capture_output=True,
                              text=True, encoding="utf-8", timeout=600, check=False)
        if done.returncode != 0:
            raise FormatError(f"clang-format: {done.stderr.strip()[-400:]}")
        if done.stdout == text:
            return text
        text = done.stdout
    raise FormatError(f"clang-format still changes the text after {PASSES} passes: {text[:80]!r}")


def _key(text: str) -> bytes:
    return hashlib.sha1(text.encode()).digest()


_DONE: dict[bytes, str] = {}        # digest of a piece -> the piece formatted (a formatted piece maps to itself)


def pieces(text: str) -> list[str]:
    """TEXT cut before each part heading, each piece with its trailing blank lines."""
    at = [m.start() for m in PART.finditer(text)]
    cuts = [0, *(a for a in at if a), len(text)]
    return [text[a:b] for a, b in zip(cuts, cuts[1:]) if b > a]


def _body(piece: str) -> str:
    return piece.strip("\n") + "\n"


def _format_batch(bodies: list[str]) -> None:
    """Format several pieces in one run and keep the results; one by one when the pieces do not come back as they went."""
    back = pieces(_run("\n".join(bodies))) if len(bodies) > 1 else []
    if len(back) != len(bodies):
        back = [_run(b) for b in bodies]
    for b, new in zip(bodies, back):
        _DONE[_key(b)] = _DONE[_key(_body(new))] = _body(new)


def prepare(bodies: Iterable[str]) -> None:
    """Format many parts in a few runs, so that pretty() of each one is a lookup."""
    todo = list(dict.fromkeys(b for b in map(_body, bodies) if _key(b) not in _DONE))
    batches: list[list[str]] = []
    size = BATCH
    for b in todo:
        if size + len(b) > BATCH or not PART.match(b):      # text without a heading is not told apart in a batch
            batches.append([])
            size = 0
        batches[-1].append(b)
        size += len(b) if PART.match(b) else BATCH
    with ThreadPoolExecutor(max_workers=max(2, (os.cpu_count() or 4) // 2)) as pool:
        list(pool.map(_format_batch, batches))


def pretty(text: str) -> str:
    """C text in the style of cport/src/game."""
    bodies = [_body(p) for p in pieces(text) if p.strip()]
    prepare(bodies)
    return "\n".join(_DONE[_key(b)] for b in bodies)


def game_name(path: Path | str) -> str:
    """The name the tools give a C file of cport/src/game (this tree's or a copy's): its path inside that folder, `battle/panels.c`."""
    parts = Path(path).parts
    at = [i for i in range(len(parts) - 1) if parts[i:i + 2] == ("src", "game")]
    return "/".join(parts[at[-1] + 2:]) if at else parts[-1]


def is_game(path: Path | str) -> bool:
    """Whether PATH is a C file of a cport/src/game (this tree's or a copy's)."""
    p = Path(path)
    parts = p.resolve().parts[:-1]
    return p.suffix == ".c" and any(parts[i:i + 3] == ("cport", "src", "game") for i in range(len(parts)))


# ── the reading layout ──

_TOKEN = re.compile(r"""/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'|^[ \t]*\#(?:[^\n]*\\\n)*[^\n]*|\)\{|[()\[\]{}]|[ \t]*\n[ \t\n]*""", re.S | re.M | re.X)


_CONTINUED = re.compile(r"[ \t]*\\\n[ \t]*")


@functools.lru_cache(maxsize=512)
def flat(text: str, keep_lines: bool = False) -> str:
    """TEXT with each wrapped statement, function head and macro joined to one line. Comments, enums and tables stay as
    they are; a compound literal (`(Type){...}`: clang-format puts no space there) is part of its statement. With
    keep_lines the newlines that go are put back after the joined line, so that what starts a line keeps its number."""
    out: list[str] = []
    literal: list[bool] = []        # for each open brace, whether it is a compound literal's
    pos = depth = owed = 0
    fixed = -1          # where the last comment or macro ended: the newline after it stays
    for m in _TOKEN.finditer(text):
        token, a = m[0], m.start()
        if "\n" in token and token.isspace():
            before = text[a - 1] if a else ""
            after = text[m.end()] if m.end() < len(text) else ""
            wrapped = (token.count("\n") == 1 and a != fixed and before and before not in (";:" if depth else ";{}:,")
                       and after and after not in ("#" if depth else "#{}") and text[m.end():m.end() + 2] not in ("/*", "//"))
            if wrapped:
                member = text.startswith("->", m.end()) or after == "." and (before in ")]}" or before.isalnum())
                tight = before in "([{" or after in ")]}" or member
                out += [text[pos:a], "" if tight else " "]
                owed += 1
                pos = m.end()
            elif owed and keep_lines:
                out += [text[pos:a], "\n" * owed]
                owed = 0
                pos = a
        elif token == "){":             # the parenthesis closes, the literal opens: the depth stays
            literal.append(True)
        elif token == "{":
            literal.append(False)
        elif token == "}":
            depth -= literal.pop() if literal else 0
        elif token in ("(", "["):
            depth += 1
        elif token in (")", "]"):
            depth = max(0, depth - 1)
        elif token[0] not in "\"'":
            fixed = m.end()
            if token[0] in " \t#":
                if "\\\n" in token:
                    out += [text[pos:a], _CONTINUED.sub(" ", token)]
                    owed += token.count("\\\n")
                    pos = m.end()
                depth = 0
                literal.clear()
    out.append(text[pos:])
    return "".join(out)


def read(path: Path | str, keep_lines: bool = False) -> str:
    """The C file PATH in the reading layout."""
    return flat(Path(path).read_text(encoding="utf-8", errors="replace"), keep_lines)


def reading(text: str) -> str:
    """C text from anywhere (a stored rewrite, a model's answer) as read() would give it once it is in the tree."""
    return flat(pretty(text)).rstrip("\n")


def write(path: Path | str, text: str) -> None:
    """Save C text to PATH, formatted; an unchanged file is not touched."""
    p = Path(path)
    new = pretty(text)
    if not p.exists() or p.read_text(encoding="utf-8", errors="replace") != new:
        p.write_text(new, encoding="utf-8")


# ── command line ──

def game_files(names: Iterable[str]) -> list[Path]:
    return [Path(n) for n in names] or sorted(GAME.rglob("*.c"))


def unformatted(texts: dict[str, str]) -> list[str]:
    """The names in TEXTS (name -> C text) whose text is not formatted."""
    def bad(name: str) -> bool:
        return pretty(texts[name]) != texts[name]
    with ThreadPoolExecutor(max_workers=max(2, (os.cpu_count() or 4) // 2)) as pool:
        return [n for n, b in zip(texts, pool.map(bad, texts)) if b]


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("command", choices=("check", "apply"))
    ap.add_argument("files", nargs="*", help="C files (default: all of cport/src/game)")
    a = ap.parse_args(argv)
    texts = {str(p): p.read_text(encoding="utf-8") for p in game_files(a.files)}
    try:
        bad = unformatted(texts)
        for name in bad if a.command == "apply" else ():
            write(name, texts[name])
    except FormatError as e:
        print(f"cformat: {e}", file=sys.stderr)
        return 2
    for name in bad:
        print(name)
    print(f"cformat: {len(bad)} of {len(texts)} files {'were formatted' if a.command == 'apply' else 'are not formatted'}", file=sys.stderr)
    return 1 if bad and a.command == "check" else 0


if __name__ == "__main__":
    sys.exit(main())
