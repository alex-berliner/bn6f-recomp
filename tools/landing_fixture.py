"""A main checkout with a work tree and a suite tree in a temporary folder, for the tests of tools/tree.py, tools/land.py and tools/batch.py:
real git, and small stand-ins for the slow tools. No network."""
from __future__ import annotations

import os
import subprocess
from pathlib import Path

PART = "/* ── {0} ── */\nstatic u32 {0}_value(void) {{\n    return {1};\n}}\n\nNext {0}(void) {{\n    R0 = {0}_value();\n    RETURN_TO_CALLER();\n}}\n"
STUB = """import os, sys, pathlib
name = pathlib.Path(sys.argv[0]).stem
with open({calls!r}, "a") as f: f.write(" ".join([name, *sys.argv[1:]]) + "\\n")
fail = pathlib.Path({fail!r})
if fail.exists() and fail.read_text().strip() == name: print(name, "says no"); sys.exit(1)
{body}
"""
SCORE = 'print("    functions      lifted only 1, register form 2, typed 3, idiomatic 1,234\\nnorth star           87.7%  (+0.10 since x)")'
SUITE = """#!/bin/bash
# the options of suite.sh: -j N --tag TAG [--routes a,b] ROM
only=; [ "$5" != --routes ] || only=",$6,"
D=check/$4; mkdir -p $D
[ -f cport/build/bn6f_lifted.gba ] || exit 2
grep -v '^#' tools/traces/routes.tsv | while IFS=$'\\t' read -r n _; do
  case "$only" in ""|*",$n,"*) echo "$n" >> {ran} ;; *) continue ;; esac
  if [ "$n" = "$(cat {bad} 2>/dev/null)" ]; then printf '%s\\t1\\tFAIL\\n' "$n"; else printf '%s\\t0\\tOK\\n' "$n"; fi; done > $D/summary.tsv
touch $D/DONE; ! grep -q FAIL $D/summary.tsv
"""
LOG = "# Log\n\n| Date | What |\n|---|---|\n| 2026-12-28 | a |\n| 2026-12-30 | b |\n\n| Date | What |\n|---|---|\n| 2026-12-29 | c |\n"


def git(at: Path, *args: str) -> str:
    env = {**os.environ, "GIT_CONFIG_GLOBAL": "/dev/null", "GIT_CONFIG_SYSTEM": "/dev/null"}
    return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.invalid", *args], cwd=at, check=True, capture_output=True, text=True, env=env, timeout=60).stdout


def write(at: Path, files: dict[str, str]) -> None:
    for name, text in files.items():
        (at / name).parent.mkdir(parents=True, exist_ok=True)
        (at / name).write_text(text)


class Place:
    """main, tree (a detached work tree of it), suite; calls: what the stand-ins were asked; fail/bad_route: files that make one fail."""

    def __init__(self, tmp: Path) -> None:
        self.main, self.tree, self.suite = tmp / "main", tmp / "tree", tmp / "suite"
        self.calls, self.fail, self.bad_route, self.ran = tmp / "calls", tmp / "fail", tmp / "bad-route", tmp / "ran"
        self.main.mkdir()
        stub = {n: STUB.format(calls=str(self.calls), fail=str(self.fail), body=body) for n, body in
                {"model_tasks": "print('built')", "tree": "print('0 calls')", "retest": "print('2 functions, 0 anew')", "gate": "print('gate: ok')", "north_star": SCORE,
                 "push": "print('fork: 0\\norigin/master: 1 commits pushed')"}.items()}
        write(self.main, {
            "cport/src/game/a.c": '#include "game.h"\n\n' + PART.format("one", 1) + "\n" + PART.format("two", 2),
            "docs/reviews/2026-12-conversion-log.md": LOG, "docs/reviews/2026-12-experiments.md": LOG, "docs/progress.svg": "<svg/>\n", "README.md": "readme\n",
            "tools/traces/routes.tsv": "# routes\nr1\t10\t0\t\nr2\t20\t0\t\n", "tools/traces/scn_x.poke": "# needs-sav: ln -sfn sec_1.sav tools/traces/scn_x.sav\n",
            "tools/verify/suite.sh": SUITE.replace("{bad}", str(self.bad_route)).replace("{ran}", str(self.ran)),
            "tools/common.sh": "ORIG_ROM=$ROOT/old.txt MGBA_RUN=$ROOT/tools/verify/suite.sh GBA_BIOS=$ROOT/old.txt\n", "tools/traces/r1.trace": "0\n", "tools/traces/r2.trace": "0\n",
            "build.sh": "git submodule update --init bn6f\nmkdir -p cport/build\necho rom > cport/build/bn6f_lifted.gba\n",
            ".gitignore": "build/\nbuild-*/\n*.sav\ncheck/\n__pycache__/\n", "old.txt": "1\n", **{f"tools/{n}.py": t for n, t in stub.items()}})
        (self.main / "tools/verify/suite.sh").chmod(0o755)
        git(self.main, "init", "-q", "-b", "master")
        git(self.main, "config", "user.name", "t")
        git(self.main, "config", "user.email", "t@example.invalid")
        hook = self.main / ".git/hooks/pre-commit"
        hook.parent.mkdir(exist_ok=True)
        hook.write_text(f"#!/bin/sh\necho hook >> {self.calls}\n! grep -qx hook {self.fail} 2>/dev/null\n")
        hook.chmod(0o755)
        self.commit("start")
        git(self.main, "worktree", "add", "-q", "--detach", str(self.tree))
        write(self.suite, {"tools/verify/suite.sh": "", "tools/traces/sec_1.sav": "save"})
        (self.main / "bn6f").mkdir()
        (self.tree / "bn6f").mkdir(exist_ok=True)
        self.calls.write_text("")

    def commit(self, message: str) -> None:
        git(self.main, "add", "-A")
        git(self.main, "commit", "-q", "--no-verify", "-m", message)

    def asked(self) -> list[str]:
        return [x.split()[0] for x in self.calls.read_text().splitlines()]
