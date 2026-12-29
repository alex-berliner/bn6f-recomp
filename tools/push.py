#!/usr/bin/env python3
"""Push master (and the bn6f branch it pins) with a fresh progress picture in README.md.

  tools/push.py [--dry]        --dry: draw, check and stop before the commit and the push

1. draws docs/progress.svg and the block at the top of README.md (tools/progress_map.py --readme) and commits them if they changed;
2. checks what goes out: only a fast-forward, no save, ROM, BIOS or key files besides the tracked route saves, no tokens or addresses;
3. pushes bn6f's recomp-fixes to `fork`, then master to `origin`, and compares both with GitHub.
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BN6F = ROOT / "bn6f"
HELPER = ("-c", "credential.helper=!gh auth git-credential")
CHART = ("README.md", "docs/progress.svg")
FILES = re.compile(r"\.(?:sav|gba|bin|key|pem|env|dmp|ss\d)$|credential|secret", re.I)
ROUTE_SAVE = re.compile(r"tools/traces/[^/]+\.sav$")
TEXT = re.compile(r"gh[pousr]_\w{20}|github_pat_\w{20}|sk-ant-\w|BEGIN [A-Z ]*PRIVATE KEY|[\w.]+@gmail\.com")
TRAILER = ("Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>\n"
           "Claude-Session: https://claude.ai/code/session_019re4QNxn4vzb3ZkL7vj4gs")


def git(*args: str, at: Path = ROOT, timeout: int = 600) -> str:
    r = subprocess.run(["git", *args], cwd=at, capture_output=True, text=True, errors="replace", timeout=timeout)
    if r.returncode:
        raise SystemExit(f"git {' '.join(args[:4])}: {(r.stderr or r.stdout).strip()[-600:]}")
    return r.stdout.strip()


def bad_files(names: list[str]) -> list[str]:
    return [n for n in names if FILES.search(n) and not ROUTE_SAVE.search(n) and not n.startswith("symbols/db/")]


def bad_text(diff: str) -> list[str]:
    """The kinds of secret in the added lines of DIFF (never the text itself)."""
    return sorted({m[0][:4] + "..." for line in diff.splitlines() if line.startswith("+") for m in TEXT.finditer(line)})


def check(at: Path, remote: str, branch: str) -> int:
    """How many commits would go to REMOTE/BRANCH; stops when they may not."""
    git("fetch", "-q", remote, branch, at=at)
    if git("merge-base", "FETCH_HEAD", branch, at=at) != git("rev-parse", "FETCH_HEAD", at=at):
        raise SystemExit(f"{remote}/{branch} is not a fast-forward")
    out = f"FETCH_HEAD..{branch}"
    files = bad_files(git("log", "--format=", "--name-only", "--diff-filter=AM", out, at=at).splitlines())
    text = bad_text(git("log", "-p", "--format=%B", out, at=at))
    if files or text:
        raise SystemExit(f"not pushed: files {files[:5]}, text like {text}")
    return int(git("rev-list", "--count", out, at=at))


def main() -> None:
    if git("branch", "--show-current") != "master" or git("branch", "--show-current", at=BN6F) != "recomp-fixes":
        raise SystemExit("not on master, or bn6f is not on recomp-fixes")
    if git("diff", "HEAD", "--name-only", "--", "cport", "tools", "docs", "README.md", "bn6f"):
        raise SystemExit("the checkout has uncommitted changes: the picture would not show master")
    subprocess.run([sys.executable, str(ROOT / "tools/progress_map.py"), "--readme"], cwd=ROOT, check=True, timeout=1200)
    dry = "--dry" in sys.argv
    if not dry and git("status", "--porcelain", "--", *CHART):
        git("add", *CHART)
        git("commit", "-q", "-m", f"README: progress picture\n\n{TRAILER}", "--", *CHART, timeout=1200)
    for at, remote, branch in ((BN6F, "fork", "recomp-fixes"), (ROOT, "origin", "master")):
        n = check(at, remote, branch)
        if n and not dry:
            git(*HELPER, "push", remote, branch, at=at)
            there = git("ls-remote", remote, f"refs/heads/{branch}", at=at).split()[0]
            if there != git("rev-parse", branch, at=at):
                raise SystemExit(f"{remote}/{branch} is at {there[:9]} after the push")
        print(f"{remote}/{branch}: {n} commits {'to push' if dry else 'pushed'}, {git('rev-parse', '--short=9', branch, at=at)}")


if __name__ == "__main__":
    main()
