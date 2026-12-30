#!/usr/bin/env python3
"""Pack old test runs into one archive, compare every file, and only on request remove the originals.

  tools/old_checks.py ~/recomp/check                    pack the entries older than 5 days into a .tar.zst beside the tree
  tools/old_checks.py ~/recomp/check --remove           the same, then remove what is in the verified archive
  tools/old_checks.py ~/recomp/check --archive FILE --remove     remove what an archive made earlier holds, after comparing it again

An entry is old when neither it nor anything in it changed for --days days. Entries that docs/, tools/ or symbols/ cite stay, and those of
--keep. The archive goes to TREE-check-archive-DATE.tar.zst. An entry whose content differs from the archive, or that has changed since,
is not removed. Unpack with: zstd -dc --long=27 ARCHIVE | tar -x -C check [NAME]
"""
from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
import time
from collections.abc import Iterable
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ZSTD = ["zstd", "-q", "--long=27"]


def newest(p: Path) -> float:
    """The last change of P or of anything in it."""
    last = p.lstat().st_mtime
    if p.is_dir() and not p.is_symlink():
        for at, dirs, files in os.walk(p):
            last = max([last, *(os.lstat(os.path.join(at, x)).st_mtime for x in dirs + files)])
    return last


def cited(root: Path = ROOT) -> set[str]:
    """The runs that the docs, the tools or the symbol database name, as check/NAME or by the suite's tag."""
    texts = [f.read_text(errors="replace") for d in ("docs", "tools", "symbols") for f in (root / d).rglob("*")
             if f.suffix in (".md", ".py", ".sh", ".tsv", ".yaml") and ".venv" not in f.parts and f.is_file()]
    return {m[1] for t in texts for m in re.finditer(r"(?:\bcheck/|\btag\s+)([\w.-]*\w)", t)}


def old_entries(folder: Path, days: float, keep: Iterable[str], now: float | None = None) -> list[str]:
    cut, keep = (time.time() if now is None else now) - days * 86400, set(keep)
    return sorted(e.name for e in folder.iterdir() if e.name not in keep and newest(e) < cut)


def members(folder: Path, names: Iterable[str]) -> int:
    """How many files, links and folders the entries NAMES are."""
    return sum(1 + (sum(len(d) + len(f) for _, d, f in os.walk(folder / n)) if (folder / n).is_dir() and not (folder / n).is_symlink() else 0) for n in names)


def pipe(first: list[str], second: list[str], out: Path | None = None) -> str:
    """FIRST | SECOND (> OUT); raises SystemExit with the messages when either fails."""
    with (out.open("xb") if out else open(os.devnull, "wb")) as sink:
        a = subprocess.Popen(first, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        b = subprocess.Popen(second, stdin=a.stdout, stdout=sink if out else subprocess.PIPE, stderr=subprocess.STDOUT if not out else subprocess.PIPE)
        assert a.stdout
        a.stdout.close()
        said, err = b.communicate()
        first_err = a.stderr.read() if a.stderr else b""
        a.wait()
    if a.returncode or b.returncode:
        raise SystemExit(f"FAILED {first[0]} | {second[0]}: {(first_err + (err or b'') + (said or b''))[-600:].decode(errors='replace')}")
    return (said or b"").decode(errors="surrogateescape")


def pack(folder: Path, names: list[str], archive: Path) -> None:
    listed = archive.with_name(archive.name + ".list")
    listed.write_text("".join(f"./{n}\n" for n in names))
    part = archive.with_name(archive.name + ".part")
    pipe(["tar", "-C", str(folder), "--verbatim-files-from", "-T", str(listed), "-cf", "-"], [*ZSTD, "-3", "-T4", "-c"], part)
    os.sync()
    part.rename(archive)


def verify(folder: Path, names: list[str], archive: Path) -> None:
    """Every file of NAMES is in ARCHIVE with the same content, size, owner and time, and nothing is missing."""
    read = [*ZSTD, "-dc", str(archive)]
    listed = archive.with_name(archive.name + ".list")
    listed.write_text("".join(f"./{n}\n" for n in names))
    these = ["--verbatim-files-from", "-T", str(listed)]
    pipe(read, ["tar", "-C", str(folder), "-df", "-", *these])
    have = len(pipe(read, ["tar", "--quoting-style=escape", "-tf", "-", *these]).splitlines())
    if have != (want := members(folder, names)):
        raise SystemExit(f"FAILED: the archive holds {have} files and folders, the originals are {want}")


def names_in(archive: Path) -> list[str]:
    out = pipe([*ZSTD, "-dc", str(archive)], ["tar", "--quoting-style=literal", "-tf", "-"])
    return sorted({x.removeprefix("./").split("/")[0] for x in out.splitlines()} - {""})


def remove(folder: Path, names: Iterable[str], packed: float) -> list[str]:
    """Remove the entries NAMES of FOLDER; returns those kept because they changed after PACKED (the archive's time)."""
    kept = []
    for n in names:
        p = folder / n
        if "/" in n or n in ("", ".", "..") or not os.path.lexists(p):
            continue
        if newest(p) >= packed:
            kept.append(n)
        elif p.is_dir() and not p.is_symlink():
            shutil.rmtree(p)
        else:
            p.unlink()
    return kept


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("folder", type=Path)
    ap.add_argument("--days", type=float, default=5)
    ap.add_argument("--keep", nargs="+", default=[])
    ap.add_argument("--archive", type=Path)
    ap.add_argument("--remove", action="store_true")
    a = ap.parse_args()
    folder = a.folder.resolve()
    if folder.name != "check":
        raise SystemExit("not a check folder")
    archive = a.archive or folder.parent.parent / f"{folder.parent.name}-check-archive-{time.strftime('%Y-%m-%d')}.tar.zst"
    if a.archive and archive.exists():
        names = [n for n in names_in(archive) if (folder / n).exists() or (folder / n).is_symlink()]
        print(f"{len(names)} of {len(names_in(archive))} entries of the archive are still in {folder}", flush=True)
        if not names:
            return
    elif archive.exists():
        raise SystemExit(f"{archive} exists: name it with --archive, or another file")
    else:
        names = old_entries(folder, a.days, cited() | set(a.keep))
        if not names:
            print("nothing is that old")
            return
        print(f"{len(names)} entries, {members(folder, names)} files and folders; {len(list(folder.iterdir())) - len(names)} stay", flush=True)
        pack(folder, names, archive)
    verify(folder, names, archive)
    print(f"VERIFIED {archive}, {archive.stat().st_size / 1e9:.2f} GB: every file is the same", flush=True)
    if not a.remove:
        print("nothing removed (--archive FILE --remove does it)")
        return
    kept = remove(folder, names, archive.stat().st_mtime)
    print(f"removed {len(names) - len(kept)} entries" + (f"; changed since, kept: {', '.join(kept)}" if kept else ""))


if __name__ == "__main__":
    main()
