#!/usr/bin/env python3
"""Install a batch of stored rewrites into this work tree: from the stores of the runs to C that tools/land.py can land.

  tools/batch.py run NAME --from STORE [STORE ...]     collect what passed there into build-claude-convert/NAME, then every step below
  tools/batch.py resume NAME                           go on from the step that failed
  tools/batch.py report NAME                           the numbers of a batch, on one screen

STORE is the folder of a model run (build-claude-convert/_x of any work tree); it is only read. The tree has to be at master first
(tools/tree.py sync). A part stays out when it is idiomatic by now, when tools/known_bad.tsv names it, or when its text is one that was taken
out before (refused.tsv of any store here): those are listed in the report.

The steps, each with its log and time in build/batch/NAME/ (all but the first and the last are commands of tools/model_tasks.py):
  collect   copy the results                                   exports   the callees' typed functions become callable
  program   lift, and build the test program                   names     results whose names say which register held a value wait
  recheck   those whose part changed since: the full test      joint     with their typed callers
  coverage  does a call take every branch                      install   what passed all of that
  settle    repair callers, take out what breaks the program   retest    every function of the tree
  gate      what the gate would refuse at the landing; then the report
"""
from __future__ import annotations

import argparse
import json
import re
import shutil
import sys
from collections.abc import Iterable
from pathlib import Path
from typing import Any

import land
import steps
import tree as trees
from steps import Failed, Job, Step

ROOT = Path(__file__).resolve().parent.parent
INSTALLED = Path("build/model-tasks-installed.txt")
NOISE = "no map"


def passed_in(store: Path) -> dict[str, Path]:
    """part -> folder of the results that passed in STORE."""
    return {f.parent.name: f.parent for f in sorted(store.glob("*/result.json")) if json.loads(f.read_text()).get("passed") and f.with_name("code.c").exists()}


def choose(stores: Iterable[Path], done: Iterable[str], refused: dict[str, dict[str, str]]) -> tuple[dict[str, Path], dict[str, str]]:
    """(part -> its result, part -> why it stays out). The newest result counts when several stores have one."""
    best: dict[str, Path] = {}
    for store in stores:
        for n, d in passed_in(store).items():
            if n not in best or d.joinpath("result.json").stat().st_mtime > best[n].joinpath("result.json").stat().st_mtime:
                best[n] = d
    done, out = set(done), {}
    for n, d in best.items():
        why = refused.get(n, {})
        digest = trees.plain((d / "code.c").read_text())
        if n in done:
            out[n] = "idiomatic by now"
        elif digest in why or "" in why:
            out[n] = "taken out before: " + (why.get(digest) or why[""])
    return {n: d for n, d in best.items() if n not in out}, out


def records(store: Path) -> dict[str, dict[str, Any]]:
    return {f.parent.name: json.loads(f.read_text()) for f in sorted(store.glob("*/result.json"))}


def report(job: Job, store: Path) -> list[str]:
    """What became of each collected result, in the order of the steps."""
    d = job.data
    got, held, first, now = d.get("collected", []), d.get("held", {}), set(d.get("installed", [])), set(d.get("settled", []))
    rows = records(store)
    out = [f"BATCH {store.name}: {len(got)} results collected, {len(d.get('left_out', {}))} left out at the start"]
    out.append(f"  names that describe registers: {len(held)} wait")
    waits = [n for n in got if n not in held and n not in first]
    failed = [n for n in waits if not rows.get(n, {}).get("passed")]
    broke = [n for n in failed if (rows[n].get("joint") or {}).get("breaks")]
    out.append(f"  fail on this tree: {len(failed)}, of them {len(broke)} break a caller; {len(waits) - len(failed)} pass and wait (coverage, untested caller, clash)")
    gone = sorted(first - now)
    share = f" ({len(gone) / len(first):.0%} of them, after the joint test; the goal is under 10%)" if first else ""
    out.append(f"  installed: {len(first)}, taken out again: {len(gone)}{share}")
    out += [f"    {n}: {str(rows.get(n, {}).get('why', '?'))[:140]}" for n in gone[:8]] + (["    ..."] if len(gone) > 8 else [])
    out.append(f"KEPT: {len(now)} of {len(got)}")
    out += [f"  {k}: {v['said'][:150]} ({v['seconds'] / 60:.0f} min)" for k, v in job.done.items()]
    return out


class Batch:
    def __init__(self, name: str, job: Job) -> None:
        self.job, self.store = job, ROOT / "build-claude-convert" / name

    def tool(self, step: str, *names: str, timeout: float = 6000, jobs: bool = True) -> str:
        cmd = [sys.executable, "tools/model_tasks.py", step, *names, *(["-j", str(self.job.options["jobs"])] if jobs else [])]
        said = self.job.sh(step, cmd, timeout, ROOT, env={"MODEL_TASKS_STORE": str(self.store)})
        return steps.last_line("\n".join(x for x in said.splitlines() if NOISE not in x))

    def names(self) -> list[str]:
        return [n for n in self.job.data["collected"] if n not in self.job.data["held"]]

    def collect(self) -> str:
        stores = [Path(s) for s in self.job.options["stores"]]
        if missing := [str(s) for s in stores if not s.is_dir()]:
            raise Failed(f"no store {', '.join(missing)}")
        take, out = choose(stores, set(trees.parts(ROOT / land.GAME)) - trees.open_parts(), land.refused(ROOT))
        if not take:
            raise Failed(f"nothing to install: {len(out)} results stay out")
        if self.store.exists() and "collected" not in self.job.data and any(self.store.iterdir()):
            raise Failed(f"{self.store} exists: another name")
        for n, d in take.items():
            shutil.copytree(d, self.store / n, dirs_exist_ok=True)
        self.job.data |= {"collected": sorted(take), "left_out": out, "held": {}}
        mark = ROOT / INSTALLED             # settle looks at what this batch installed, not at the last one, which is landed
        if mark.exists():
            shutil.copy2(mark, self.job.folder / "installed-before.txt")
        mark.parent.mkdir(exist_ok=True)
        mark.write_text("")
        return f"{len(take)} results, {len(out)} stay out"

    def hold_names(self) -> str:
        """What the check of names finds in the finished text; `run` applies it too, but older stores were made before it."""
        import model_tasks as mt
        held = {}
        for n in self.job.data["collected"]:
            if bad := mt.register_names((self.store / n / "code.c").read_text(), (self.store / n / "old_part.c").read_text()):
                held[n] = " ".join(bad)
        self.job.data["held"] = held
        if not self.names():
            raise Failed("every result waits for better names")
        return f"{len(held)} wait: " + ", ".join(sorted(held)[:6]) if held else "none waits"

    def installed(self) -> list[str]:
        return (ROOT / INSTALLED).read_text().split()

    def install(self) -> str:
        said = self.tool("install", *self.names(), jobs=False)
        self.job.data["installed"] = self.installed()
        if not self.job.data["installed"]:
            raise Failed("nothing was installed")
        return said

    def settle(self) -> str:
        said = self.tool("settle", timeout=3 * 3600)
        self.job.data["settled"] = self.installed()
        return said

    def retest(self) -> str:
        self.job.sh("calls", [sys.executable, "tools/tree.py", "calls"], 3000, ROOT)        # as the landing does: the calls of every tree
        return steps.last_line(self.job.sh("retest", [sys.executable, "tools/retest.py", "--all", "-j", str(self.job.options["jobs"])], 9000, ROOT))

    def gate(self) -> str:
        """What the landing's gate would refuse, found here; the C files are laid out first."""
        changed = self.job.sh("changed", ["git", "diff", "--name-only", "HEAD", "--", "cport/src/game"], 60, ROOT).split()
        if files := [f for f in changed if f.endswith(".c") and (ROOT / f).exists()]:
            self.job.sh("cformat", [sys.executable, "tools/cformat.py", "apply", *files], 600, ROOT)
        return steps.last_line(self.job.sh("gate", [sys.executable, "tools/gate.py", "--all"], 1200, ROOT))

    def steps(self) -> list[Step]:
        return [Step("collect", self.collect), Step("exports", lambda: self.tool("exports", jobs=False)), Step("program", lambda: self.tool("program")),
                Step("names", self.hold_names), *(Step(s, lambda s=s: self.tool(s, *self.names())) for s in ("recheck", "joint", "coverage")),
                Step("install", self.install), Step("settle", self.settle), Step("retest", self.retest), Step("gate", self.gate)]


def main() -> int:
    steps.environment()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=("run", "resume", "report"))
    ap.add_argument("name")
    ap.add_argument("--from", dest="stores", nargs="+", default=[])
    ap.add_argument("-j", "--jobs", type=int, default=0)
    a = ap.parse_args()
    if not re.fullmatch(r"\w[\w-]*", a.name):
        ap.error("NAME is letters, digits, _ and -")
    folder = ROOT / "build/batch" / a.name
    if (a.cmd == "run") == (folder / "state.json").exists():
        ap.error(f"{folder} exists: resume it, or take another name" if a.cmd == "run" else f"no batch {a.name}")
    if a.cmd == "run" and not a.stores:
        ap.error("--from STORE is missing")
    if a.cmd == "report":
        job = Job(folder)
        print("\n".join(report(job, ROOT / "build-claude-convert" / a.name)))
        return 0
    try:
        with steps.lock(ROOT / "build/batch.lock", "batch in this tree"):
            job = Job(folder, ({"stores": [str(Path(s).resolve()) for s in a.stores], "jobs": 8} if a.cmd == "run" else {}) | ({"jobs": a.jobs} if a.jobs else {}))
            batch = Batch(a.name, job)
            batch.job.run(batch.steps())
            print("\n".join(report(job, batch.store)))
    except Failed as e:
        print(f"BATCH FAILED: {e}\ngo on with: tools/batch.py resume {a.name}")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
