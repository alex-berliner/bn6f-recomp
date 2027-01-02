#!/usr/bin/env python3
"""Regenerate cport/include/bn6f_structs.h from the tree that will be built, and keep only the flips that compile.

  tools/header_sync.py status [--game DIR]     what the header says and what the tree allows (no write)
  tools/header_sync.py sync [--game DIR]       rewrite the header and cport/bn6f_globals.ld when a pointer field flips

gen_structs.py types a pointer field (`T *RenderInfoPtr`) when no code in the tree uses it as a number. It reads the
uses by their text, and the text cannot tell `Joypad *j = toolkit->JoypadPtr;` (a use only a typed field allows) from
`u32 j = toolkit->JoypadPtr;` (a use only a u32 allows). So the compiler has the last word here: the header the
generator proposes is written to a scratch include directory, every file of the tree is compiled with it
(`-fsyntax-only`, once for the GBA and once for the -m32 host, with -Werror=int-conversion and
-Werror=incompatible-pointer-types), and a field whose flip makes a file fail stays as it was (`--hold-typed`,
`--hold-u32` of gen_structs). The batch (tools/claude_batch.py) runs `sync` after every install and take-out, with
the tree it is going to build and suite, so a flip never reaches the suite without the uses that allow it.
Docs: docs/PROCESS.md, "Typed pointer fields" and "Pointer pass".
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CPORT = ROOT / "cport"
HEADER = CPORT / "include" / "bn6f_structs.h"
LINKER = CPORT / "bn6f_globals.ld"
GEN = ROOT / "tools" / "abi" / "gen_structs.py"
TYPED = re.compile(r"^\s+\w+ \*(\w+)(?:\[\d+\])?;\s*/\* 0x\w+ -> \w+ \*/$", re.M)
U32 = re.compile(r"^\s+u32(?:_a\d)? (\w+)(?:\[\d+\])?;\s*/\* 0x\w+ -> [A-Z]\w* \*/$", re.M)
GBA = ["arm-none-eabi-gcc", "-mcpu=arm7tdmi", "-mthumb", "-mthumb-interwork", "-ffreestanding", "-fno-strict-aliasing",
       "-DTARGET_GBA", "-Wno-comment", "-fsyntax-only", "-Werror=int-conversion", "-Werror=incompatible-pointer-types"]
HOST = ["gcc", "-m32", "-DTARGET_FLAT", "-DDIFFTEST", "-fno-strict-aliasing", "-fsyntax-only", "-Wno-comment",
        "-Werror=int-conversion", "-Werror=incompatible-pointer-types"]


def typed_fields(text: str) -> set[str]:
    """The pointer fields (names) a header text declares as `T *Name`."""
    return set(TYPED.findall(text))


def known_pointee_fields(text: str) -> set[str]:
    """The pointer fields with a known pointee: typed ones and u32 ones whose comment names a struct."""
    return typed_fields(text) | set(U32.findall(text))


def generate(out: Path, ld: Path | None, game: str | None, hold_typed: set[str], hold_u32: set[str]) -> None:
    cmd = [sys.executable, str(GEN), "--out", str(out), "--ld", str(ld) if ld else "",
           "--hold-typed", ",".join(sorted(hold_typed)), "--hold-u32", ",".join(sorted(hold_u32))]
    if game:
        cmd += ["--game", str(game)]
    p = subprocess.run(cmd, capture_output=True, text=True, timeout=900, cwd=ROOT)
    if p.returncode:
        raise SystemExit("gen_structs failed:\n" + (p.stdout + p.stderr)[-1500:])


def scratch_include(header: Path, dest: Path) -> Path:
    """A copy of cport/include (symlinks) whose bn6f_structs.h is HEADER."""
    inc = dest / "include"
    inc.mkdir(parents=True)
    for f in (CPORT / "include").iterdir():
        if f.name != "bn6f_structs.h":
            (inc / f.name).symlink_to(f)
    shutil.copy(header, inc / "bn6f_structs.h")
    return inc


def compile_failures(game: Path, inc: Path, jobs: int = 16) -> dict[str, str]:
    """File name -> first error lines, for every file of GAME that does not compile with the include directory INC
    (GBA and -m32 host)."""
    files = sorted(Path(game).rglob("*.c"))
    env = dict(os.environ, PATH=f"{Path.home()}/arm13/usr/bin:" + os.environ.get("PATH", ""))

    def one(job: tuple[list[str], Path, str]) -> tuple[str, str] | None:
        base, f, tag = job
        extra = [f"-I{inc}"] + ([f"-I{CPORT / 'host'}"] if tag == "host" else [])
        p = subprocess.run(base + extra + [str(f)], capture_output=True, text=True, timeout=300, env=env, cwd=CPORT)
        if p.returncode:
            err = [l for l in p.stderr.splitlines() if "error" in l][:3]
            return f.name, f"{tag}: " + " | ".join(err)
        return None

    bad: dict[str, str] = {}
    with cf.ThreadPoolExecutor(jobs) as ex:
        for r in ex.map(one, [(b, f, t) for f in files for b, t in ((GBA, "gba"), (HOST, "host"))]):
            if r:
                bad.setdefault(r[0], r[1])
    return bad


def mentions(game: Path, files: list[str], fields: set[str]) -> set[str]:
    out = set()
    for f in files:
        text = (Path(game) / f).read_text(errors="replace")
        out |= {n for n in fields if re.search(r"(?:\.|->)\s*" + re.escape(n) + r"\b", text)}
    return out


def sync(game: str | Path | None = None, write: bool = True, header: Path = HEADER, linker: Path = LINKER) -> dict:
    """Regenerate the header from GAME (default the tree) and keep the flips that compile. Returns
    {typed: [fields that became T *], u32: [fields that became u32 again], held: [flips that did not compile],
    errors: {file: first errors} of the final try}."""
    game_dir = Path(game) if game else CPORT / "src" / "game"
    before = header.read_text()
    prev = typed_fields(before)
    known = known_pointee_fields(before)
    hold_t: set[str] = set()       # kept typed although the uses say u32 (the typed uses are not in the text rule)
    hold_u: set[str] = set()       # kept u32 although the uses allow typed (the flip did not compile)
    errors: dict[str, str] = {}
    ok = False
    with tempfile.TemporaryDirectory(prefix="hsync_") as d:
        dd = Path(d)
        for attempt in range(6):
            out = dd / f"h{attempt}.h"
            generate(out, None, str(game_dir) if game else None, hold_t, hold_u)
            new = typed_fields(out.read_text())
            changed = (new ^ prev) & known
            errors = compile_failures(game_dir, scratch_include(out, dd / f"i{attempt}")) if changed else {}
            if not errors:
                ok = True
                break
            culprits = mentions(game_dir, list(errors), changed)
            back, flips = culprits & (prev - new), culprits & (new - prev)
            if back:                    # first take back what the text rule undid: the uses it cannot read are typed ones
                hold_t |= back
            elif flips:
                hold_u |= flips
            else:
                break
        final = dd / "final.h"
        if ok:
            generate(final, None, str(game_dir) if game else None, hold_t, hold_u)
            new = typed_fields(final.read_text())
            if write and final.read_text() != before:
                generate(header, linker, str(game_dir) if game else None, hold_t, hold_u)
        else:                           # nothing compiles with a change: the header stays as it is
            new, hold_t, hold_u = prev, set(), set()
    held = hold_u                      # a flip the compiler refused (hold_t: fields kept typed whose typed uses the text rule cannot read)
    return {"typed": sorted((new - prev) & known), "u32": sorted((prev - new) & known), "held": sorted(held),
            "errors": errors, "typed_total": len(new)}


def main() -> None:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("cmd", choices=["status", "sync"])
    ap.add_argument("--game", default=None)
    ap.add_argument("--header", default=str(HEADER), help="the header to read and write (a scratch copy for a pilot)")
    ap.add_argument("--linker", default=str(LINKER))
    a = ap.parse_args()
    r = sync(a.game, write=a.cmd == "sync", header=Path(a.header), linker=Path(a.linker))
    print(f"typed pointer fields: {r['typed_total']}; now typed: {', '.join(r['typed']) or '-'}; "
          f"back to u32: {', '.join(r['u32']) or '-'}; a flip held back (did not compile): {', '.join(r['held']) or '-'}")
    for f, e in list(r["errors"].items())[:5]:
        print(f"  {f}: {e}")


if __name__ == "__main__":
    main()
