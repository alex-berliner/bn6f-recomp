#!/usr/bin/env python3
"""The work trees of this project: bring one to master, or see what each holds.

  tools/tree.py status                    what this tree holds that master does not
  tools/tree.py sync [--keep | --replace] this tree becomes master's state, and its test program is built
  tools/tree.py calls                     links the filled-in calls of the other trees into this one (tools/land.py does it before retest)
  tools/tree.py list [--no-size]          every work tree and copy: size, last use, what differs, what exists only there

Each takes --tree PATH for another tree than the one the tool is in.

Work is a file whose content is on master now nowhere and never was at that path: files that are only older than master are not work (a tree
filled by copying looks modified to git although nothing is lost with it). `sync` refuses a tree with work. --keep leaves those files as
they are and brings the rest to master; --replace takes master's text and puts the tree's own files into build/tree-work/TIME/ first.
Commits of HEAD that master has not are refused too: land them, or keep them on a branch and use --replace.

`list` deletes nothing. "only here" counts work files, commits, and the stored rewrites (build-claude-convert/STORE/NAME) that passed, are
not in this tree's C, whose part is not idiomatic there, and that no other listed copy holds. So bring the tree you run it from to master first.
"""
from __future__ import annotations

import argparse
import functools
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
from collections import defaultdict
from collections.abc import Iterable
from pathlib import Path

import steps

ROOT = Path(__file__).resolve().parent.parent
MASTER = "master"
FILLED = Path("build-snapshots-fill/calls")
CODE = ("cport", "tools", "docs", "symbols", "CLAUDE.md", "README.md", "Makefile", "build.sh")       # compared in a copy that is no git tree
PART = re.compile(r"^/\* ── (\w+) ── \*/$", re.M)


def git(at: Path, *args: str, text: str | None = None, check: bool = True) -> str:
    r = subprocess.run(["git", *args], cwd=at, input=text, capture_output=True, text=True, errors="surrogateescape", timeout=600)
    if check and r.returncode:
        raise SystemExit(f"git {' '.join(args[:4])}: {r.stderr.strip()[-500:]}")
    return r.stdout


def main_checkout(tree: Path) -> Path:
    """The checkout the work tree TREE belongs to."""
    return Path(git(tree, "rev-parse", "--path-format=absolute", "--git-common-dir").strip()).parent


def blobs(repo: Path, rev: str) -> dict[str, str]:
    """path -> blob of REV, without submodules."""
    rows = (x.split("\t", 1) for x in git(repo, "ls-tree", "-rz", rev).split("\0") if x)
    return {path: head.split()[2] for head, path in rows if head.split()[1] == "blob"}


def hashes(repo: Path, at: Path, names: Iterable[str]) -> dict[str, str]:
    """path -> the blob its content in AT would be; links by where they point, as git does."""
    out, files = {}, []
    for n in names:
        p = at / n
        if p.is_symlink():
            data = os.readlink(p).encode()
            out[n] = hashlib.sha1(b"blob %d\0" % len(data) + data).hexdigest()
        elif p.is_file():
            files.append(n)
    if files:
        out |= zip(files, git(repo, "hash-object", "--stdin-paths", text="".join(f"{at / n}\n" for n in files)).split())
    return out


@functools.lru_cache(None)
def history(repo: Path) -> set[tuple[str, str]]:
    """Every (path, blob) that master ever had."""
    out = set()
    for line in git(repo, "log", "--format=", "--raw", "--no-abbrev", "--no-renames", "-m", MASTER).splitlines():
        head, _, path = line.partition("\t")
        out |= {(path, blob) for blob in head.split()[2:4]}
    return out


def was_on_master(repo: Path, have: dict[str, str]) -> set[str]:
    """The paths of HAVE (path -> blob) whose content master had there at some time."""
    return {n for n, blob in have.items() if (n, blob) in history(repo)} if have else set()


def others(tree: Path) -> list[str]:
    """Untracked files that .gitignore does not cover, without links to another place on the disk (the main checkout's build folders)."""
    names = git(tree, "ls-files", "-z", "--others", "--exclude-standard").split("\0")
    return [n for n in names if n and not ((tree / n).is_symlink() and os.readlink(tree / n).startswith("/"))]


def compare(repo: Path, tree: Path, is_git: bool) -> tuple[list[str], list[str]]:
    """(work, only older or missing): the paths of TREE that differ from master."""
    work, old = differing(repo, tree, is_git)
    return sorted(work), old


def differing(repo: Path, tree: Path, is_git: bool) -> tuple[dict[str, str], list[str]]:
    """compare(), with the blob of each file that holds work."""
    want = blobs(repo, MASTER)
    if is_git:
        names = set(want) | set(blobs(tree, "HEAD")) | set(others(tree))
    else:       # a plain copy: master's files, and what lies beside them with a source ending
        names = set(want) | {str(f.relative_to(tree)) for d in ("cport/src/game", "cport/include", "tools", "docs") for f in (tree / d).rglob("*")
                             if not {".venv", "__pycache__"} & set(f.parts) and f.suffix in (".c", ".h", ".py", ".sh", ".md", ".tsv", ".toml") and f.is_file()}
        ignored = set(git(repo, "check-ignore", "--stdin", "-z", text="\0".join(sorted(names)), check=False).split("\0"))
        names -= ignored - set(want)
    have = hashes(repo, tree, sorted(names))
    diff = {n: h for n, h in have.items() if want.get(n) != h}
    old = was_on_master(repo, diff)
    gone = [n for n in want if n not in have and (is_git or n.startswith(CODE))]
    return {n: h for n, h in diff.items() if n not in old}, sorted(old) + gone


def own_commits(tree: Path) -> list[str]:
    return git(tree, "log", "--format=%h %s", f"{MASTER}..HEAD").splitlines()


def sync(tree: Path, keep: bool = False, replace: bool = False) -> str:
    """Bring the files, the index and HEAD of TREE to master. Refuses the main checkout, and work unless told what to do with it."""
    repo = main_checkout(tree)
    if repo == tree:
        raise SystemExit("this is the main checkout, not a work tree")
    work, old = compare(repo, tree, True)
    commits = own_commits(tree)
    if commits and not replace:
        raise SystemExit(f"{len(commits)} commits are not on master, the last: {commits[0]}")
    if commits and not git(tree, "for-each-ref", "--contains", "HEAD", "refs/heads").strip():
        raise SystemExit("commits of a detached HEAD: give them a branch first")
    if work and not (keep or replace):
        raise SystemExit(f"{len(work)} files hold work that is not on master (--keep leaves them, --replace saves and replaces them):\n  "
                         + "\n  ".join(work[:40]))
    saved = ""
    if work and replace:
        to = tree / "build" / "tree-work" / time.strftime("%Y-%m-%d-%H%M%S")
        for n in work:
            (to / n).parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(tree / n, to / n, follow_symlinks=False)
        saved = f"; {len(work)} own files are now in {to}"
    want = blobs(repo, MASTER)
    git(tree, "checkout", "-q", "--detach")        # leaves a branch where it is; no file changes
    git(tree, "reset", "-q", "--mixed", MASTER)
    todo = [n for n in old + (work if replace else []) if n in want]
    if todo:
        git(tree, "checkout-index", "-f", "-z", "--stdin", text="\0".join(todo) + "\0")
    for n in old + (work if replace else []):
        if n not in want and (tree / n).is_file():       # master deleted it; the text is in git's history, or in build/tree-work
            (tree / n).unlink()
    if (repo / "bn6f").is_dir():
        subprocess.run(["rsync", "-a", "--exclude=/.git", f"{repo}/bn6f/", f"{tree}/bn6f/"], check=True, timeout=600)
    return f"{len(todo)} files brought to master ({git(tree, 'rev-parse', '--short', 'HEAD').strip()}), {len(work) if keep else 0} kept as they were{saved}"


# ── the list ──────────────────────────────────────────────────────────────────────────────────────────────

def copies(repo: Path) -> dict[Path, bool]:
    """Every work tree (True) and every plain copy beside the main checkout or in the home folder (False)."""
    out = {Path(x[9:]): True for x in git(repo, "worktree", "list", "--porcelain").splitlines() if x.startswith("worktree ")}
    for d in sorted([*repo.parent.glob("recomp*"), *Path.home().glob("recomp*")]):
        if d.is_dir() and not d.is_symlink() and d not in out and (d / "cport").is_dir():
            out[d] = False
    return {p: g for p, g in out.items() if p.is_dir()}


def passed(tree: Path) -> list[tuple[str, str, str]]:
    """(store, part, digest of the code) of the stored rewrites in TREE that passed."""
    out = []
    for f in sorted((tree / "build-claude-convert").glob("*/*/result.json")):
        try:
            ok, code = json.loads(f.read_text()).get("passed"), f.with_name("code.c")
            if ok and code.exists():
                out.append((f.parent.parent.name, f.parent.name, plain(code.read_text())))
        except (OSError, ValueError):
            continue
    return out


def plain(code: str) -> str:
    """A digest of CODE without comments, spacing and `static`."""
    code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", code, flags=re.S)
    return hashlib.sha1(re.sub(r"\bstatic\b|\s+", "", code).encode()).hexdigest()


def parts(game: Path) -> dict[str, str]:
    """part -> its text, of the C files in GAME."""
    out = {}
    for f in sorted(game.rglob("*.c")):
        cut = PART.split(f.read_text())
        out |= zip(cut[1::2], cut[2::2])
    return out


def open_parts() -> set[str]:
    """The typed parts of this tree that are not idiomatic (redundant casts aside: that check compiles every part)."""
    for sub in ("tools/abi", "tools"):
        sys.path.insert(0, str(ROOT / sub))
    import north_star
    return {n for n in north_star.typed_parts() if not north_star.idiomatic_without_casts(n)}


def last_use(tree: Path) -> float:
    """When a file of the tree's work last changed: sources, tools, build output, stores."""
    spots = [tree / d for d in ("cport/src/game", "cport/include", "tools", "build", "check", "docs", "cport/build", "cport/build-wf-host", "build-claude-convert")]
    return max((f.lstat().st_mtime for d in spots if d.is_dir() and not d.is_symlink() for f in [d, *d.iterdir()]), default=0.0)


def listing(repo: Path, size: bool = True) -> list[str]:
    found = copies(repo)
    stored = {t: passed(t) for t in found}
    where = defaultdict(set)
    for t, rows in stored.items():
        for _, n, code in rows:
            where[n, code].add(t)
    found_in = {t: differing(repo, t, g) for t, g in found.items()}
    holders = defaultdict(set)
    for t, (work, _) in found_in.items():
        for item in work.items():
            holders[item].add(t)
    fit, now = open_parts(), {n: plain(t) for n, t in parts(ROOT / "cport/src/game").items()}
    out = []
    for t, is_git in found.items():
        work, old = found_in[t]
        shared = [n for n, h in work.items() if len(holders[n, h]) > 1]
        work = sorted(work.keys() - set(shared), key=lambda n: (not n.startswith("cport/src"), not n.startswith("cport"), not n.startswith("tools"), n))
        commits = own_commits(t) if is_git and t != repo else []
        branch = git(t, "branch", "--show-current").strip() if commits else ""
        rows = [(s, n) for s, n, code in stored[t] if n in fit and now.get(n) != code and where[n, code] == {t}]
        gb = ""
        if size:
            r = subprocess.run(["du", "-sx", "--block-size=1M", f"--exclude={t}/build-wf-worktrees", str(t)], capture_output=True, text=True, timeout=900)
            gb = f"{int(r.stdout.split()[0] or 0) / 1024:.1f} GB, "
        out.append(f"{t}{'' if is_git else ' (plain copy)'}: {gb}last used {time.strftime('%Y-%m-%d', time.localtime(last_use(t)))}, {len(old)} files older than master")
        only = []
        if work:
            only.append(f"{len(work)} files never on master: {', '.join(work[:4])}{' ...' if len(work) > 4 else ''}")
        if commits:
            only.append(f"{len(commits)} commits {'on branch ' + branch + ' (they stay without the tree)' if branch else 'of a detached HEAD'}, the last: {commits[0][:80]}")
        if rows:
            by = defaultdict(set)
            for s, n in rows:
                by[s].add(n)
            only.append(f"{len({n for _, n in rows})} passed rewrites of open parts: " + ", ".join(f"{s} {len(ns)}" for s, ns in sorted(by.items(), key=lambda x: -len(x[1]))[:6]))
        out += [f"    only here: {x}" for x in only] or ["    nothing that exists only here"]
        out += [f"    never on master, but in another copy too: {len(shared)} files, {', '.join(shared[:2])}"] if shared else []
    return out


def merge_calls(tree: Path, stores: Iterable[Path]) -> tuple[int, int]:
    """(files, functions) that this tree's filled-in calls gain: every call of the other stores whose content it has not yet.

    Each tree fills in calls for what it works on. On 2026-12-30 the landing tree lacked the calls of 350 functions, and three functions
    of master failed on them.
    """
    mine = tree / FILLED
    mine.mkdir(parents=True, exist_ok=True)
    files, functions = 0, set()
    for store in stores:
        if not store.is_dir() or store.resolve() == mine.resolve():
            continue
        for theirs in sorted(p for p in store.iterdir() if p.is_dir()):
            here = mine / theirs.name
            have = list(here.glob("snap_fill_*.bin"))
            inodes = {f.stat().st_ino for f in have}
            new = [f for f in sorted(theirs.glob("snap_fill_*.bin")) if f.stat().st_ino not in inodes]
            if not new:
                continue
            digests = {digest(f) for f in have}
            for f in new:
                if (d := digest(f)) in digests:
                    continue
                digests.add(d)
                here.mkdir(exist_ok=True)
                k = next(k for k in range(len(have), 1 << 20) if not (here / f"snap_fill_{k}.bin").exists())
                os.link(f, here / f"snap_fill_{k}.bin")
                files += 1
                functions.add(theirs.name)
    return files, len(functions)


def digest(f: Path) -> str:
    return hashlib.sha1(f.read_bytes()).hexdigest()


def call_stores(repo: Path) -> list[Path]:
    return [d / FILLED for d in (repo, *sorted((repo / "build-wf-worktrees").glob("*")))]


def main() -> None:
    steps.environment()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("status", "sync", "calls", "list"):
        p = sub.add_parser(name)
        p.add_argument("--tree", type=Path, default=ROOT)
        if name == "sync":
            g = p.add_mutually_exclusive_group()
            g.add_argument("--keep", action="store_true")
            g.add_argument("--replace", action="store_true")
            p.add_argument("--no-build", action="store_true")
            p.add_argument("-j", "--jobs", type=int, default=6)
        if name == "list":
            p.add_argument("--no-size", action="store_true")
    a = ap.parse_args()
    tree = a.tree.resolve()
    if a.cmd == "list":
        print("\n".join(listing(main_checkout(tree), not a.no_size)))
        return
    if a.cmd == "calls":
        print("{} calls of {} functions linked in".format(*merge_calls(tree, call_stores(main_checkout(tree)))))
        return
    if a.cmd == "sync":
        print(sync(tree, a.keep, a.replace), flush=True)
        if not a.no_build:
            subprocess.run([sys.executable, str(tree / "tools/model_tasks.py"), "program", "-j", str(a.jobs)], cwd=tree, check=True, timeout=3000)
        return
    work, old = compare(main_checkout(tree), tree, True)
    commits = own_commits(tree)
    print(f"{len(work)} files with work of its own, {len(old)} older than master, {len(commits)} commits not on master")
    print("\n".join([f"  {n}" for n in work] + [f"  {c}" for c in commits]))


if __name__ == "__main__":
    main()
