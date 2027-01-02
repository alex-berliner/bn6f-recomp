#!/usr/bin/env python3
"""Land this work tree: check it, run every route on it, commit it, push it. One command, from the tree to GitHub.

  tools/land.py --subject "118 near-miss rewrites finished" --text "{parts} parts: 118 near-miss rewrites finished by ..." \\
                [--experiment "What was tried | what came of it | what it cost | kept or not"] [--new tools/land.py docs/reviews/x]
  tools/land.py --dry                      the same up to the message, without the commit
  tools/land.py --check                    only the checks before the first step (seconds)
  tools/land.py --resume TAG [options]     go on with build/land/TAG from the step that failed; options given now replace the stored ones

Before anything runs: HEAD is master (or only the README picture is between them), every untracked file is named with --new, the main checkout
has no change that the landing would meet, bn6f is as in the main checkout, 60 GB are free, no other landing runs, and no part comes back that
was taken out before with the same text (build-claude-convert/*/refused.tsv, tools/known_bad.tsv; --allow PART after a repair elsewhere).

The steps, each with its log and time in build/land/TAG/:
  program   lift, and build the host test program             retest    with the calls of every tree: nothing fails anew
  entries   no register entry of master is gone               gate      tools/gate.py --all
  copy      to the suite tree (--suite-tree, ~/recomp-mt), with the saves the scenarios declare
  build     the ROM there, from nothing                       suite     every route of routes.tsv has to pass; one that passed before with
                                                                        the same ROM, inputs and test programs is not run again (--all-routes)
  score     changed parts, idiomatic functions, north star
  log       the rows of the conversion log and of the experiments
  commit    through the gate                                  merge     master of the main checkout, fast-forward only
  push      tools/push.py                                     recheck   stored rewrites of --recheck STORE that fit no longer
A step that passed is not run again while the files it saw are the same: after a repair in the C, --resume starts at `program`.

{parts}, {idiomatic}, {north_star}, {tag} and {routes} in --subject, --text and --experiment become the numbers of this landing. The subject gets
"; idiomatic N, north star P%; TAG: N of N routes passed" at its end by itself, and the log row the tests.
Never --no-verify, never a forced push.
"""
from __future__ import annotations

import argparse
import datetime
import filecmp
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
from collections.abc import Iterable
from pathlib import Path
from typing import Any

import push
import steps
import tree as trees
from steps import Failed, Job, Step

ROOT = Path(__file__).resolve().parent.parent
GAME = "cport/src/game"
LOG = "docs/reviews/2026-12-conversion-log.md"
EXPERIMENTS = "docs/reviews/2026-12-experiments.md"
ENTRY = re.compile(r"^Next \w+\(void\)", re.M)
SAVE_LINK = re.compile(r"^# needs-sav: ln -sfn (\w+\.sav) tools/traces/(\w+\.sav)$", re.M)
FREE_GB = 60


# ── checks ────────────────────────────────────────────────────────────────────────────────────────────────

def git(at: Path, *args: str) -> str:
    try:
        return trees.git(at, *args)
    except SystemExit as e:
        raise Failed(str(e)) from None


def base(tree: Path) -> str:
    """Why TREE is not on the current master, or nothing."""
    between = git(tree, "diff", "--name-only", "HEAD", trees.MASTER).split()
    if git(tree, "log", "--format=%h", f"{trees.MASTER}..HEAD").strip():
        return "HEAD has commits that master has not"
    if other := [f for f in between if f not in push.CHART]:
        return f"master has moved on by {len(other)} files ({', '.join(other[:3])}): merge them (tools/tree.py sync --keep takes the rest)"
    return ""


def own_picture(tree: Path) -> list[str]:
    """README.md and the picture, when this tree edits them (tools/push.py writes them on master otherwise)."""
    return [f for f in push.CHART if git(tree, "diff", "--name-only", "HEAD", "--", f).strip() and git(tree, "diff", "--name-only", trees.MASTER, "--", f).strip()]


def strays(tree: Path, new: Iterable[str]) -> list[str]:
    """Untracked files that --new does not name (a folder names what is in it)."""
    named = [n.rstrip("/") for n in new]
    return [f for f in trees.others(tree) if not any(f == n or f.startswith(n + "/") for n in named)]


def changed(tree: Path, new: Iterable[str]) -> list[str]:
    """The files this landing changes, adds or deletes."""
    return sorted(set(git(tree, "diff", "--name-only", "HEAD").split("\n")) - {""} - (set(push.CHART) - set(own_picture(tree))) | {f for f in trees.others(tree) if f not in strays(tree, new)})


def main_in_the_way(main: Path, files: Iterable[str]) -> list[str]:
    """What the main checkout holds that would stop the fast-forward or the picture."""
    if (on := git(main, "branch", "--show-current").strip()) != trees.MASTER:
        return [f"it is on {on or 'no branch'}"]
    files = set(files)
    rows = [(x[:2], x[3:]) for x in git(main, "status", "--porcelain", "-uall").splitlines()]
    return [f"{s.strip()} {f}" for s, f in rows if f in files or s != "??" and f.split("/")[0] in ("cport", "tools", "docs", "README.md", "bn6f")]


def bn6f_differs(tree: Path, main: Path) -> list[str]:
    if not (main / "bn6f/.git").exists():
        return []
    names = [n for n in git(main / "bn6f", "ls-files", "-z").split("\0") if n and (main / "bn6f" / n).is_file()]
    return [n for n in names if not (tree / "bn6f" / n).is_file() or not filecmp.cmp(main / "bn6f" / n, tree / "bn6f" / n)]


def refused(tree: Path) -> dict[str, dict[str, str]]:
    """part -> {digest of the refused text ("" for any new text): why}. A row is PART, WHY, DIGEST; without a digest the stored code is the text."""
    out: dict[str, dict[str, str]] = {}
    for f in [*sorted((tree / "build-claude-convert").glob("*/refused.tsv")), tree / "tools/known_bad.tsv"]:
        for line in f.read_text().splitlines() if f.exists() else ():
            row = (line.split("\t") + ["", ""])[:3]
            if line and not line.startswith("#"):
                code = f.parent / row[0] / "code.c"
                digest = row[2] or (trees.plain(code.read_text()) if code.exists() else "")
                if digest or f.name == "known_bad.tsv":
                    out.setdefault(row[0], {})[digest] = f"{row[1]} ({f.parent.name})"
    return out


def master_parts(tree: Path) -> dict[str, str]:
    """part -> text, of the C on HEAD."""
    with tempfile.TemporaryDirectory() as tmp:
        for f in git(tree, "ls-tree", "-r", "--name-only", "HEAD", f"{GAME}/").split():
            if f.endswith(".c"):
                (Path(tmp) / Path(f).name).write_text(git(tree, "show", f"HEAD:{f}"))
        return trees.parts(Path(tmp))


def changed_parts(tree: Path) -> list[str]:
    old, new = master_parts(tree), trees.parts(tree / GAME)
    return sorted(n for n in old.keys() | new.keys() if old.get(n) != new.get(n))


def returned(tree: Path, parts: Iterable[str], allow: Iterable[str]) -> list[str]:
    """The changed PARTS that were refused before and come back with the same text."""
    bad, now = refused(tree), trees.parts(tree / GAME)
    return [f"{n}: {bad[n].get(d) or bad[n]['']}" for n in parts if n in bad and n in now and n not in allow
            for d in [trees.plain(now[n])] if d in bad[n] or "" in bad[n]]


def problems(tree: Path, main: Path, opt: dict[str, Any]) -> list[str]:
    out = []
    if tree == main:
        return ["land from a work tree, not from the main checkout"]
    if why := base(tree):
        out.append(why)
    if own_picture(tree) and git(tree, "diff", "--name-only", "HEAD", trees.MASTER).strip():
        out.append("README.md is edited here and on master: merge it by hand")
    if some := strays(tree, opt["new"]):
        out.append(f"{len(some)} untracked files, name them with --new or move them away: {', '.join(some[:12])}")
    if gone := [n for n in opt["new"] if not (tree / n).exists()]:
        out.append(f"--new names what is not there: {', '.join(gone)}")
    if way := main_in_the_way(main, changed(tree, opt["new"])):
        out.append(f"the main checkout is not clean: {', '.join(way[:8])}")
    if diff := bn6f_differs(tree, main):
        out.append(f"bn6f differs from the main checkout's in {len(diff)} files ({', '.join(diff[:3])}): commit it there first")
    if (free := shutil.disk_usage(tree).free / 1e9) < opt["free"]:
        out.append(f"{free:.0f} GB free, {opt['free']} needed")
    if back := returned(tree, changed_parts(tree), opt["allow"]):
        out.append(f"{len(back)} parts were taken out before with this text: " + "; ".join(back[:8]))
    if bad := push.bad_files(changed(tree, opt["new"])):
        out.append(f"files that may not be public: {', '.join(bad[:5])}")
    hook = Path(git(tree, "rev-parse", "--path-format=absolute", "--git-path", "hooks/pre-commit").strip())
    if not os.access(hook, os.X_OK):
        out.append("the commit gate is not installed (tools/install_hooks.sh)")
    if not opt["dry"]:
        out += [f"--{k} is missing" for k in ("subject", "text") if not opt[k]]
    out += [f"--experiment has {row.count('|') + 1} cells, not 4: {row[:60]}" for row in opt["experiment"] if row.count("|") != 3]
    return out


# ── the landing ───────────────────────────────────────────────────────────────────────────────────────────

def insert_row(text: str, row: str) -> str:
    """TEXT with the table ROW after the last row of the newest date (the logs hold several tables)."""
    lines = text.split("\n")
    dated = [(m[1], k) for k, x in enumerate(lines) if (m := re.match(r"\| (\d{4}-\d\d-\d\d)\b", x))]
    if not dated:
        raise Failed("the log has no dated row to go after")
    lines.insert(max(dated)[1] + 1, row)
    return "\n".join(lines)


def suite_result(folder: Path, want: int) -> tuple[int, list[str]]:
    """(routes that passed, what is wrong) of a finished suite run."""
    if not (folder / "DONE").exists():
        return 0, ["the suite did not finish"]
    rows = [x.split("\t") for x in (folder / "summary.tsv").read_text().splitlines()]
    good = sum(r[1] == "0" for r in rows)
    return good, [r[0] for r in rows if r[1] != "0"] + ([f"{len(rows)} routes ran, routes.tsv has {want}"] if len(rows) != want else [])


def route_rows(suite: Path) -> dict[str, str]:
    """route -> its row in the routes.tsv of SUITE."""
    return {x.split("\t")[0]: x for x in (suite / "tools/traces/routes.tsv").read_text().splitlines()
            if x and not x.startswith(("#", "name\t")) and x.count("\t") >= 2}


def route_keys(suite: Path, rom: Path, env: dict[str, str]) -> dict[str, str]:
    """route -> a digest of all that its replay depends on: ROM, the original, the emulator, the BIOS, the test programs, its row and its inputs."""
    names = 'printf "%s\\n" "$ORIG_ROM" "$MGBA_RUN" "$GBA_BIOS"; [ ! -f "$1" ] || arm-none-eabi-nm "$1" | grep " main_awaitFrame$"'
    p = subprocess.run(["bash", "-c", f". tools/common.sh; {names}", "keys", str(rom.with_suffix(".elf"))], cwd=suite, env={**os.environ, **env}, capture_output=True, text=True, timeout=60)
    programs = [Path(x) for x in p.stdout.split("\n")[:3]]
    if p.returncode or len(programs) != 3 or not all(f.is_file() for f in [rom, *programs]):
        raise Failed(f"tools/common.sh names no original ROM, emulator and BIOS: {p.stdout.split()} {p.stderr[-200:]}")
    seen: dict[Path, str] = {}

    def digest(f: Path) -> str:
        if f not in seen:
            seen[f] = hashlib.sha1(f.read_bytes()).hexdigest() if f.is_file() else "none"
        return seen[f]

    same = [digest(f) for f in [rom, *programs, suite / "tools/common.sh", suite / "tools/paths.env", *sorted((suite / "tools/verify").glob("*.sh")), *sorted((suite / "tools/verify").glob("*.py"))]]
    same += p.stdout.split("\n")[3:]                    # where the pokes land: the address that poke_args reads from the ELF
    same += [f"{k}={v}" for k, v in sorted(os.environ.items()) if k.startswith("LOCKSTEP_")]
    out = {}
    for name, row in route_rows(suite).items():
        trace = (suite / "tools/traces" / f"{name}.trace").resolve()          # as lockstep.sh: a section uses its route's save and pokes
        out[name] = hashlib.sha1(repr([same, row, [digest(trace.with_suffix(s)) for s in (".trace", ".sav", ".poke")]]).encode()).hexdigest()
    return out


def link_saves(tree: Path, suite: Path, main: Path) -> list[str]:
    """Make the saves in SUITE that the scenarios of TREE start from and git does not hold: links to a section's save beside them."""
    made, traces = [], Path("tools/traces")
    for poke in sorted((tree / traces).glob("*.poke")):
        for target, name in SAVE_LINK.findall(poke.read_text(errors="replace")):
            link, save = suite / traces / name, suite / traces / target
            if not save.exists() and (have := next((d / traces / target for d in (tree, main) if (d / traces / target).exists()), None)):
                shutil.copy2(have, save)
                made.append(target)
            if not link.is_symlink() or os.readlink(link) != target:
                if link.exists() and not link.is_symlink():
                    raise Failed(f"{link} is a file, its scenario wants a link to {target}")
                link.unlink(missing_ok=True)
                link.symlink_to(target)
                made.append(name)
    return made            # a section's save that exists nowhere is made by suite.sh


class Landing:
    def __init__(self, tree: Path, job: Job) -> None:
        self.tree, self.job, self.opt = tree, job, DEFAULTS | job.options      # a resumed job may be older than an option
        self.main, self.suite = trees.main_checkout(tree), Path(self.opt["suite_tree"])

    def tool(self, step: str, *cmd: str, timeout: float, **kw: Any) -> str:
        return self.job.sh(step, [sys.executable, *cmd], timeout, self.tree, **kw)

    def state(self) -> str:
        """A digest of every file that a test sees (docs are not among them)."""
        names = [n for n in git(self.tree, "ls-files", "-z").split("\0") if n and not n.startswith("docs/") and n not in push.CHART and n != "bn6f"]
        have = trees.hashes(self.tree, self.tree, sorted({*names, *(n for n in changed(self.tree, self.opt["new"]) if not n.startswith("docs/"))}))
        return hashlib.sha1(repr(sorted(have.items())).encode()).hexdigest()

    # the tests

    def program(self) -> str:
        return steps.last_line(self.tool("program", "tools/model_tasks.py", "program", "-j", str(self.opt["jobs"]), timeout=3000))

    def retest(self) -> str:
        self.tool("calls", "tools/tree.py", "calls", timeout=3000)
        return steps.last_line(self.tool("retest", "tools/retest.py", "--all", "-j", str(self.opt["jobs"]), timeout=9000))

    def entries(self) -> str:
        old = {e for text in master_parts(self.tree).values() for e in ENTRY.findall(text)}
        new = {e for f in (self.tree / GAME).rglob("*.c") for e in ENTRY.findall(f.read_text())}
        if gone := sorted(old - new):
            raise Failed(f"{len(gone)} entry points are gone: {', '.join(gone[:10])}")
        return f"{len(new)} entry points, none gone"

    def gate(self) -> str:
        return steps.last_line(self.tool("gate", "tools/gate.py", "--all", timeout=3000))

    def copy(self) -> str:
        if self.suite in (self.tree, self.main) or not (self.suite / "tools/verify/suite.sh").exists():
            raise Failed(f"{self.suite} is not a suite tree")
        names = git(self.tree, "ls-files", "-z", "--cached").split("\0") + self.opt_files()
        listed = self.job.folder / "files"
        listed.write_text("\0".join(sorted({n for n in names if n and n != "bn6f" and os.path.lexists(self.tree / n)})))
        for cmd in (["rsync", "-a", "--from0", f"--files-from={listed}", "./", f"{self.suite}/"],
                    ["rsync", "-a", "--delete", f"{GAME}/", f"{self.suite}/{GAME}/"], ["rsync", "-a", "--exclude=/.git", "bn6f/", f"{self.suite}/bn6f/"]):
            self.job.sh("copy", cmd, 1200, self.tree)
        made = link_saves(self.tree, self.suite, self.main)
        return f"{len(names)} files to {self.suite}" + (f", saves made: {', '.join(made)}" if made else "")

    def opt_files(self) -> list[str]:
        return [f for f in changed(self.tree, self.opt["new"]) if (self.tree / f).exists()]

    def env(self) -> dict[str, str]:
        return {"ROOT": str(self.suite), "WF_REPO": str(self.suite)}

    def build(self) -> str:
        script = self.suite / "build-nosub.sh"          # the suite tree is no git checkout
        script.write_text(re.sub(r"^git submodule update.*\n", "", (self.suite / "build.sh").read_text(), flags=re.M))
        shutil.rmtree(self.suite / "cport/build", ignore_errors=True)
        self.job.sh("build", ["bash", str(script)], 3000, self.suite, env=self.env())
        return "a clean build"

    def run_suite(self) -> str:
        tag = f"mt-land-{time.strftime('%H%M')}"
        while (self.suite / "check" / tag).exists():       # a landing at the same minute of another day
            tag += "b"
        self.job.data["tag"] = tag
        self.job.save()
        (self.suite / "check").mkdir(exist_ok=True)
        rom, record = "cport/build/bn6f_lifted.gba", self.suite / "check/passed.json"
        keys = route_keys(self.suite, self.suite / rom, self.env())
        passed = json.loads(record.read_text()) if record.exists() else {}         # route -> [key, tag] of its last pass
        before = {} if self.opt["all_routes"] else {n: passed[n][1] for n, k in keys.items() if n in passed and passed[n][0] == k}
        run = [n for n in keys if n not in before]
        if run:
            self.job.sh("suite", ["tools/verify/suite.sh", "-j", str(self.opt["suite_jobs"]), "--tag", tag, *(["--routes", ",".join(run)] if before else []), rom],
                        6 * 3600, self.suite, env=self.env(), ok=(0, 1))
            good, wrong = suite_result(self.suite / "check" / tag, len(run))
            after = route_keys(self.suite, self.suite / rom, self.env())            # a replay whose files changed meanwhile is no proof
            passed |= {n: [keys[n], tag] for n in run if n not in wrong and after.get(n) == keys[n] and (self.suite / "check" / tag / "DONE").exists()}
            tmp = record.with_suffix(".tmp")
            tmp.write_text(json.dumps(passed, indent=1) + "\n")
            tmp.replace(record)
            if wrong:
                raise Failed(f"{tag}: {good} of {len(run)} routes passed; {', '.join(wrong[:12])}")
        self.job.data["routes"] = len(keys)
        self.job.data["before"] = f" ({len(before)} of them before, on the same ROM: {', '.join(sorted(set(before.values())))})" if before else ""
        return f"{tag}: {len(keys)} of {len(keys)} routes passed{self.job.data['before']}"

    # the numbers and the text

    def score(self) -> str:
        said = self.tool("score", "tools/north_star.py", timeout=900)
        idiomatic, star = re.search(r"\bidiomatic ([\d,]+)", said), re.search(r"^north star\s+([\d.]+)%", said, re.M)
        if not idiomatic or not star:
            raise Failed("tools/north_star.py printed no numbers")
        parts = changed_parts(self.tree)
        self.job.data |= {"parts": f"{len(parts):,}", "idiomatic": idiomatic[1], "north_star": star[1] + "%"}
        return f"{len(parts)} parts changed, idiomatic {idiomatic[1]}, north star {star[1]}%"

    def fill(self, text: str) -> str:
        for k in ("parts", "idiomatic", "north_star", "tag", "routes"):
            text = text.replace("{" + k + "}", str(self.job.data[k]))
        return text.strip()

    def message(self) -> str:
        d = self.job.data
        subject = self.fill(self.opt["subject"] or "{parts} functions").rstrip(".")
        return (f"{subject}; idiomatic {d['idiomatic']}, north star {d['north_star']}; {d['tag']}: {d['routes']} of {d['routes']} routes passed{d.get('before', '')}"
                f"\n\n{push.TRAILER}\n")

    def log(self) -> str:
        """Rows of an earlier try go first."""
        d, day = self.job.data, datetime.date.today().isoformat()
        row = (f"| {day} | {self.fill(self.opt['text']).rstrip('.')}. retest --all 0 anew; gate --all ok, suite {d['tag']} {d['routes']} of {d['routes']} routes{d.get('before', '')} |")
        rows = {LOG: [row], EXPERIMENTS: [f"| {day} | {' | '.join(c.strip() for c in self.fill(x).split('|'))} |" for x in self.opt["experiment"]]}
        for f, new in rows.items():
            text = (self.tree / f).read_text() if new or f in d.get("rows", {}) else ""
            for r in d.get("rows", {}).get(f, []):
                text = text.replace(r + "\n", "", 1)
            for r in new:
                text = insert_row(text, r)
            if text:
                (self.tree / f).write_text(text)
        d["rows"] = {f: new for f, new in rows.items() if new}
        return f"{1 + len(rows[EXPERIMENTS])} rows"

    # out

    def commit(self) -> str:
        if why := base(self.tree):
            raise Failed(why)
        if self.state() != self.job.done["score"]["on"]:
            raise Failed("the files changed since the tests")
        picture = [f for f in push.CHART if f not in own_picture(self.tree)]
        git(self.tree, "reset", "-q", "--mixed", trees.MASTER)          # moves HEAD over the picture commit of the last push
        if picture:
            git(self.tree, "checkout", "-q", "--", *picture)
        if some := strays(self.tree, self.opt["new"]):
            raise Failed(f"untracked files have come since the checks: {', '.join(some[:12])}")
        git(self.tree, "add", "-u")
        if self.opt["new"]:
            git(self.tree, "add", "--", *self.opt["new"])
        message = self.job.folder / "message"
        message.write_text(self.message())
        self.job.sh("commit", ["git", "commit", "-q", "-F", str(message)], 1800, self.tree)
        self.job.data["commit"] = git(self.tree, "rev-parse", "HEAD").strip()
        self.job.save()
        if left := git(self.tree, "status", "--porcelain", "-uno").strip():
            raise Failed(f"committed, but files changed during it: {left[:300]}")
        return f"{self.job.data['commit'][:9]} {self.message().splitlines()[0]}"

    def merge(self) -> str:
        if way := main_in_the_way(self.main, git(self.tree, "diff", "--name-only", trees.MASTER, self.job.data["commit"]).split()):
            raise Failed(f"the main checkout is not clean: {', '.join(way[:8])}")
        self.job.sh("merge", ["git", "merge", "--ff-only", self.job.data["commit"]], 600, self.main)
        return f"master is at {git(self.main, 'rev-parse', '--short', trees.MASTER).strip()}"

    def push(self) -> str:
        said = self.job.sh("push", [sys.executable, str(self.main / "tools/push.py")], 3000, self.main)
        git(self.tree, "reset", "-q", "--mixed", trees.MASTER)          # the next landing starts from the picture commit
        git(self.tree, "checkout", "-q", "--", *push.CHART)
        return "; ".join(said.splitlines()[-2:])

    def recheck(self) -> str:
        out = []
        for store in self.opt["recheck"]:
            said = self.tool("recheck", "tools/model_tasks.py", "recheck", "-j", str(self.opt["jobs"]), timeout=3 * 3600, env={"MODEL_TASKS_STORE": str(Path(store).resolve())})
            out.append(f"{Path(store).name}: {steps.last_line(said)}")
        return "; ".join(out) or "no --recheck STORE given"

    def steps(self) -> list[Step]:
        tests = [Step(n, f, self.state) for n, f in (("program", self.program), ("retest", self.retest), ("entries", self.entries), ("gate", self.gate),
                                                     ("copy", self.copy), ("build", self.build), ("suite", self.run_suite), ("score", self.score))]
        words = hashlib.sha1(repr([self.opt[k] for k in ("subject", "text", "experiment")] + [self.job.data.get("tag")]).encode()).hexdigest()
        out = [Step("log", self.log, lambda: words), Step("commit", self.commit), Step("merge", self.merge), Step("push", self.push), Step("recheck", self.recheck)]
        return tests if self.opt["dry"] else tests + out

    def run(self) -> None:
        """All of it. After the commit nothing before it is looked at again."""
        todo = self.steps()
        if "commit" in self.job.data:
            todo = [s for s in todo if s.name in ("merge", "push", "recheck")]
        elif bad := problems(self.tree, self.main, self.opt):
            raise Failed("not started:\n  " + "\n  ".join(bad))
        self.job.run(todo)
        if self.opt["dry"]:
            self.job.say("dry: no commit. The message would be:\n" + self.message())


def options() -> argparse.Namespace:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter, argument_default=argparse.SUPPRESS)
    ap.add_argument("--subject", help="first line of the commit message, without the numbers")
    ap.add_argument("--text", help="the row of the conversion log, without date and tests")
    ap.add_argument("--experiment", action="append", help="'what | result | cost | decision', a row of the experiments; may be repeated")
    ap.add_argument("--new", nargs="+", help="untracked files or folders that belong to the landing")
    ap.add_argument("--allow", nargs="+", help="parts refused before that are right now")
    ap.add_argument("--recheck", nargs="+", help="stores whose results are tested again after the landing")
    ap.add_argument("--suite-tree", help="where the routes run")
    ap.add_argument("--all-routes", action=argparse.BooleanOptionalAction, help="run also the routes that passed with the same ROM and inputs")
    ap.add_argument("--free", type=float, help="GB that have to be free")
    ap.add_argument("-j", "--jobs", type=int)
    ap.add_argument("--suite-jobs", type=int)
    ap.add_argument("--dry", action=argparse.BooleanOptionalAction)
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--resume", metavar="TAG")
    ap.add_argument("--tree", type=Path, help="the work tree (default: the one this tool is in)")
    return ap.parse_args()


DEFAULTS = {"subject": "", "text": "", "experiment": [], "new": [], "allow": [], "recheck": [], "suite_tree": str(Path.home() / "recomp-mt"), "free": FREE_GB,
            "jobs": 8, "suite_jobs": 12, "dry": False, "all_routes": False}


def main() -> int:
    steps.environment()
    given = vars(options())
    tree = given.pop("tree", ROOT).resolve()
    check, tag = given.pop("check", False), given.pop("resume", "")
    main_dir = trees.main_checkout(tree)
    if check:
        bad = problems(tree, main_dir, DEFAULTS | {"dry": True} | given)
        print("\n".join(bad) or f"ready: {len(changed(tree, given.get('new', [])))} files, {len(changed_parts(tree))} parts changed")
        return 1 if bad else 0
    if tag and not (tree / "build/land" / tag / "state.json").exists():
        raise SystemExit(f"no landing {tag}: {', '.join(sorted(p.name for p in (tree / 'build/land').glob('*/'))[-5:])}")
    folder = tree / "build/land" / (tag or time.strftime("%m%d-%H%M%S"))
    try:
        with steps.lock(main_dir / "build/land.lock", "landing"):
            job = Job(folder, given if tag else DEFAULTS | given)
            Landing(tree, job).run()
    except Failed as e:
        print(f"LANDING FAILED: {e}\ngo on with: tools/land.py --resume {folder.name}")
        return 1
    print(f"LANDED ({folder})" if not job.options["dry"] else f"DRY RUN PASSED ({folder}); land it with --resume {folder.name} --no-dry")
    return 0


if __name__ == "__main__":
    sys.exit(main())
