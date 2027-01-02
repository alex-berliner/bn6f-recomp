#!/usr/bin/env python3
"""One conversion batch, end to end (the `batch` command of tools/claude_convert.py; docs/PROCESS.md §4).

  tools/claude_convert.py batch [--retype N] [--idiomatic N] [--unwrap N] [--structs N] [--struct-sig N] [--ptr-pass N] [--casts N] [--constants N] [--new N] [--source A.s,B.s | auto] [--max-bytes 400] [--order unlock|address] [-j 8]
                                [--stock N] [--names NAME... | --names-file FILE] [--idiomatic-names FILE] [--batches K]

What one batch does, in order (each step is restartable; state is build-claude-convert/_batch/state.json):
To stop between batches: touch build-claude-convert/_batch/stop (the loop removes it and exits before the next batch).
  1. waits while tools/claude_usage.sh shows the 5-hour meter at LIMIT_5H (default LIMIT, 80) or more, and with
     WEEKLY_PACE=1 while the weekly meter is at its budget for the day (I/7 by the end of day I of the quota
     week); the weekly meter at LIMIT ends the run instead: the next reset is days away;
  2. picks and converts: --retype N executed register-form bodies, --new N executed lifted-only functions from
     --source (a bn6f assembly file, a comma list, or `auto`: the sources with the most candidates first),
     --stock N results that passed an earlier run and were never installed, --names / --names-file named
     functions (a result with a passing attempt is reused: a function taken out before is put back),
     --unwrap N typed parts whose generated call_ wrappers can become direct calls of the callees' typed
     functions (tools/unwrap.py: no model; the parts with no GUEST_CALL left first; results in
     build-claude-convert/_unwrap/NAME; same install, gate, suite, bisect and commit as the rest),
     --structs N typed parts that read memory with LD/ST and named offsets, rewritten to struct, typed-global
     and REG_ access (tools/struct_pass.py: no model; each part must pass farm.py's test on the rewritten text
     before it joins the batch; results in build-claude-convert/_structs/NAME; same install, gate, suite,
     bisect and commit as the rest),
     --ptr-pass N parts (in groups: parts that share a pointer field) whose numeric uses of a struct pointer field
     (`u32 x = p->F + 4;`, `p->F = 0;`) become forms a `T *` field takes too, so that tools/header_sync.py can type
     the field (tools/ptr_pass.py: no model; an edit stays only when the part's GBA object is identical; each
     part passes farm.py's test first; results in build-claude-convert/_ptrs/NAME; the commit message says
     "Ptrs batch"). After every install and take-out the batch regenerates cport/include/bn6f_structs.h from the
     tree it is going to build, keeps the flips that compile, and commits the header with the batch,
     --struct-sig N functions whose `u32 p_addr` parameters become `T *p`, with every caller, prototype and
     forwarding wrapper updated (tools/struct_sig.py: no model; a group is the parts one retype touches, all
     installed together; each part passes farm.py's test on its new text first; results in
     build-claude-convert/_structsig/NAME; the commit message says "Struct-sig batch"),
     --casts N typed parts with casts and conversions that change nothing (tools/cast_pass.py: no model; an edit
     stays only when the part's GBA object is identical after it; each part passes farm.py's test on the new
     text first; results in build-claude-convert/_casts/NAME; the commit message says "Casts batch"),
     --constants N typed parts whose numbers have a name (tools/constants_pass.py: no model; a literal becomes the
     one constant its context has: bn6f's own or symbols/constants/*.yaml via cport/include/bn6f_constants.h; each part
     passes farm.py's test on the new text first; results in build-claude-convert/_constants/NAME; the commit
     message says "Constants batch"),
     --idiomatic N executed typed parts that fail north_star.rewritten() (idiomatic() minus the call check), rewritten (results in
     build-claude-convert/_idiomatic/NAME, never in the stock; the part is replaced, the old one kept there);
  3. installs by name (retype names and new names in separate install calls; a wrapper-name clash is
     renamed or the function dropped by claude_convert's install);
  4. tools/gate.py --all, and takes out the functions its checks (preserves, lint) fail, until it is ok;
     then tools/retest.py: the batch's installed parts and what calls them directly, in a program built from the
     whole tree; a part that differs there goes out, or keeps the calls that break it in the register form;
  5. stages cport/src/game (--blocked files taken from HEAD), rsyncs it to the spare, and there runs
     `rm -rf cport/build && ./build.sh` and `tools/verify/suite.sh -j 14 --tag TAG`, one suite at a time, with
     a fresh tag every run (counters are in the state file and the tag is checked against the spare);
  6. when routes fail, halves the batch's functions that those routes run until a culprit is found, takes it
     out, and runs the whole suite again under a new tag;
  7. only when a full suite says "0 failed" under its own tag, and at least one function is installed: `finish`
     (retype queue, lint baseline), one row in docs/reviews/2026-12-conversion-log.md, and a commit with
     explicit paths (the gate hook runs). Nothing is committed when 0 functions are installed.
Nothing here pushes. The kill rule: this module never matches processes by command line; it waits on files
on the spare and on `kill -0` of a PID it was given.
"""
from __future__ import annotations

import concurrent.futures as cf
import fcntl
import datetime
import dataclasses
import functools
import hashlib
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path
from typing import Any, Callable, Iterable
import cformat  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build-claude-convert"
STATE_DIR = OUT / "_batch"
STATE = STATE_DIR / "state.json"
LOGFILE = STATE_DIR / "batch.log"
CONV_LOG = ROOT / "docs" / "reviews" / "2026-12-conversion-log.md"
SPARE = os.environ.get("CLAUDE_BATCH_SPARE", "alex@10.67.1.167")
GAME = "cport/src/game"
GAME_DIR = ROOT / GAME
LIMIT = int(os.environ.get("LIMIT", "80"))
# a higher 5-hour pause until a time (LIMIT_5H=95 LIMIT_5H_UNTIL="2026-12-10 17:00": a quota period in which every
# window is to be used up); the weekly meter keeps LIMIT
LIMIT_5H = int(os.environ.get("LIMIT_5H", LIMIT))
LIMIT_5H_UNTIL = os.environ.get("LIMIT_5H_UNTIL", "")


def limit_5h() -> int:
    if LIMIT_5H_UNTIL and time.strftime("%Y-%m-%d %H:%M") >= LIMIT_5H_UNTIL:
        return LIMIT
    return LIMIT_5H


# WEEKLY_PACE=1 (user, 2026-12-15; continuous and late since 2026-12-21): the weekly meter stays under the elapsed
# share of the quota week, by the hour, minus PACE_RESERVE points for the user (models.period_budget()); the week
# starts at the reset tools/claude_usage.sh prints minus 7 days. At the line the loop waits instead of stopping.
# LIMIT stays the hard stop. From 2026-12-22 02:00 until the user's free reset Claude's line is models.SPRINT_CAP.
WEEKLY_PACE = os.environ.get("WEEKLY_PACE", "") == "1"
# the rung that names converted functions (tools/name_data.py functions --model): the batch's Codex rung while
# its ladder has one (the naming pilot of 2026-12-16: Codex promoted 5 of 30 data labels, each checked against
# the assembly, Haiku 1 of the same 30), else NAMING_MODEL (docs/PROCESS.md §4, "Models")
NAMING_MODEL = os.environ.get("NAMING_MODEL", "haiku")
LADDER = ""     # the current batch's ladder (plan())


def wait_quota_claude_out() -> bool:
    """True when Claude has no room now (the 5-hour or weekly meter, WEEKLY_PACE): Claude-only steps skip."""
    s, w, line = usage()
    budget = weekly_budget(line) if WEEKLY_PACE else None
    return s < 0 or w >= LIMIT or (budget is not None and w >= budget) or s >= claude_limit_5h(line)
MONTHS = {m: i for i, m in enumerate("Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec".split(), 1)}


def weekly_budget(line: str, now: datetime.datetime | None = None) -> float | None:
    """(percent of the weekly meter allowed by now under WEEKLY_PACE, or None when the reset is not in LINE).
    LINE is tools/claude_usage.sh's: `... week 12% (Dec 22, 2am (America/New_York))` (local time)."""
    reset = week_reset(line, now)
    if reset is None:
        return None
    import models as backends
    stamp = (now or datetime.datetime.now()).timestamp()
    w = re.search(r"week (\d+)%", line)
    if backends.sprint_on(reset, int(w[1]) if w else None, stamp):
        return backends.SPRINT_CAP
    return backends.period_budget(reset, 7, stamp)


def claude_limit_5h(line: str, now: datetime.datetime | None = None) -> int:
    """Claude's 5-hour pause: limit_5h() at every hour, in the sprint too (user, 2026-12-22: "Stop at 80% again in the
    5-hour context"; from 2026-12-21 16:40 until then it was 95% from 23:00 to 08:00)."""
    return limit_5h()


def week_reset(line: str, now: datetime.datetime | None = None) -> float | None:
    """When the Claude week in LINE ends (unix seconds), or None."""
    m = re.search(r"week \d+% \((\w{3}) (\d+)(?:, \d{4})?, (\d+)(?::(\d+))?(am|pm)", line)
    if not m or m[1] not in MONTHS:
        return None
    now = now or datetime.datetime.now()
    hour = int(m[3]) % 12 + (12 if m[5] == "pm" else 0)
    reset = datetime.datetime(now.year, MONTHS[m[1]], int(m[2]), hour, int(m[4] or 0))
    if reset < now - datetime.timedelta(days=1):     # December's run reads a January reset
        reset = reset.replace(year=now.year + 1)
    return reset.timestamp()


ATTRIBUTION = ("Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>\n"
               "Claude-Session: https://claude.ai/code/session_019re4QNxn4vzb3ZkL7vj4gs")


class Stop(Exception):
    """The run cannot go on (weekly meter, a suite that will not pass, a failed commit)."""


# ── small helpers ─────────────────────────────────────────────────────────────────────────────────────────

PLAN_ONLY = False       # --plan-only: no log, no lock, no state


def say(*a: object) -> None:
    line = time.strftime("%Y-%m-%d %H:%M:%S ") + " ".join(str(x) for x in a)
    print(line, flush=True)
    if PLAN_ONLY:
        return
    STATE_DIR.mkdir(parents=True, exist_ok=True)
    with open(LOGFILE, "a") as f:
        f.write(line + "\n")


def sh(cmd: str | list[str], timeout: int = 3600, env: dict[str, str] | None = None) -> subprocess.CompletedProcess:
    full = dict(os.environ, **(env or {}))
    return subprocess.run(cmd, shell=isinstance(cmd, str), capture_output=True, text=True, timeout=timeout,
                          cwd=ROOT, env=full)


def ssh(cmd: str, timeout: int = 120) -> subprocess.CompletedProcess:
    return subprocess.run(["ssh", "-n", "-o", "ConnectTimeout=10", "-o", "BatchMode=yes", SPARE, cmd],
                          capture_output=True, text=True, timeout=timeout)


IDIOM: set[str] = set()     # this batch's idiomatic rewrites: their results are in OUT/_idiomatic/NAME


UNWRAP: set[str] = set()    # this batch's unwraps (tools/unwrap.py): results in OUT/_unwrap/NAME, no model
STRUCTS: set[str] = set()   # this batch's struct rewrites (tools/struct_pass.py): results in OUT/_structs/NAME, no model
SIGS: set[str] = set()      # this batch's struct signatures (tools/struct_sig.py): results in OUT/_structsig/NAME, no model
PTRS: set[str] = set()      # this batch's pointer-field uses (tools/ptr_pass.py): results in OUT/_ptrs/NAME, no model
FLIPS: dict[str, list[str]] = {"typed": [], "u32": [], "held": []}    # what tools/header_sync.py changed in this batch
CASTS: set[str] = set()     # this batch's cast clean-ups (tools/cast_pass.py): results in OUT/_casts/NAME, no model
CONSTS: set[str] = set()    # this batch's named constants (tools/constants_pass.py): results in OUT/_constants/NAME, no model


IDIOM_RULES_AT = datetime.datetime(2026, 12, 11, 16, 33).timestamp()   # db0f14c1a: the last change of the idiomatic prompt (e7ca60b8d) and check (G ban)


def idiom_failed(name: str) -> bool:
    """True if NAME's idiomatic rewrite failed under the current prompt and checks: it is not tried again, and it no
    longer holds a place in the --idiomatic-names window (60 failed names kept the queue at 2 runs a batch). A
    failure older than IDIOM_RULES_AT is set aside (result.json -> result.old.json) so the part is tried once more."""
    f = OUT / "_idiomatic" / name / "result.json"
    if not f.exists():
        return False
    r = json.loads(f.read_text())
    if r.get("passed") or r.get("installed") or r.get("winner"):
        return False
    if f.stat().st_mtime < IDIOM_RULES_AT:
        f.rename(f.with_name("result.old.json"))
        return False
    return True


def rfile(name: str) -> Path:
    return (OUT / "_idiomatic" if name in IDIOM else OUT / "_unwrap" if name in UNWRAP else
            OUT / "_structs" if name in STRUCTS else OUT / "_structsig" if name in SIGS else OUT / "_casts" if name in CASTS else OUT / "_ptrs" if name in PTRS else OUT / "_constants" if name in CONSTS else OUT) / name / "result.json"


def res(name: str) -> dict[str, Any]:
    return json.loads(rfile(name).read_text())


def sres(step: str, name: str) -> dict[str, Any]:
    """A mechanical step's own result, read from its directory: res() routes by the step sets, and a part picked
    by an earlier step or batch (IDIOM, UNWRAP, ...) would be read from that step's result instead."""
    return json.loads((OUT / step / name / "result.json").read_text())


def put(name: str, **kw: Any) -> None:
    r = res(name)
    r.update(kw)
    rfile(name).write_text(json.dumps(r, indent=1) + "\n")


def load_state() -> dict[str, Any]:
    if STATE.exists():
        return json.loads(STATE.read_text())
    last = max((int(m[1]) for m in re.finditer(r"batch (\d+)", CONV_LOG.read_text())), default=0)
    return {"next_batch": last + 1, "tag_seq": 0, "tags": [], "pending": None, "last_commit": None}


def save_state(st: dict[str, Any]) -> None:
    STATE_DIR.mkdir(parents=True, exist_ok=True)
    tmp = STATE.with_suffix(".tmp")
    tmp.write_text(json.dumps(st, indent=1) + "\n")
    tmp.replace(STATE)


def fresh_tag(st: dict[str, Any], prefix: str) -> str:
    """A suite tag nobody used: counted in the state file, and checked on the spare and in check/ here."""
    while True:
        st["tag_seq"] += 1
        tag = f"{prefix}-{st['pending']['N'] if st.get('pending') else 0}-{st['tag_seq']}"
        if tag in st["tags"] or (ROOT / "check" / tag).exists():
            continue
        try:
            if ssh(f"test -e ~/recomp/check/{tag} -o -e ~/recomp/check/{tag}.exit").returncode == 0:
                continue
        except subprocess.TimeoutExpired:
            pass
        st["tags"].append(tag)
        save_state(st)
        return tag


# ── quota ─────────────────────────────────────────────────────────────────────────────────────────────────

def usage() -> tuple[int, int, str]:
    out = sh("tools/claude_usage.sh", 200).stdout.strip().splitlines()
    line = out[-1] if out else ""
    m = re.search(r"session (\d+)%.*week (\d+)%", line)
    return (int(m[1]), int(m[2]), line) if m else (-1, -1, line)


def codex_room(rung: str) -> tuple[bool, str]:
    """(may the batch use the Codex rung RUNG, why): its 5-hour meter under limit_5h(), its weekly meter under
    LIMIT and, with WEEKLY_PACE, under the day's share of its own week (I/7 by the end of day I; the Codex week
    resets at its own time). An unreadable meter is no room."""
    import models as backends
    try:
        c = backends.codex_usage()
    except Exception as e:   # noqa: BLE001  the app server can fail; Claude still runs the batch
        return False, f"codex meter unreadable ({str(e)[:80]})"
    budget = 100.0
    if WEEKLY_PACE:
        budget = backends.period_budget(c["weekly_resets"], 7)
    why = f"codex 5-hour {c['five_hour']}%, weekly {c['weekly']}% (budget {budget:.0f}%)"
    ok = c["five_hour"] < limit_5h() and c["weekly"] < min(LIMIT, budget)
    return ok, why


def opencode_room(rung: str) -> tuple[bool, str]:
    """(may the batch use the OpenCode Go rung RUNG, why): its 5-hour meter under limit_5h(), its weekly meter under
    LIMIT and, with WEEKLY_PACE, under the day's share of its week (I/7 by the end of day I), and its monthly meter
    under LIMIT and, with WEEKLY_PACE, under the day's share of its month (I/D by the end of day I of a D-day
    period that ends at the monthly reset: user, 2026-12-20, "the monthly meter should approach 100% like how the
    weekly budget approaches 100%"). An unreadable meter is no room."""
    import models as backends
    try:
        o = backends.opencode_usage()
    except Exception as e:   # noqa: BLE001
        return False, f"opencode meter unreadable ({str(e)[:80]})"
    week, month = 100.0, 100.0
    if WEEKLY_PACE:
        week = backends.period_budget(o["weekly_resets"], 7)
        days = round((o["monthly_resets"] - backends.month_start(o["monthly_resets"])) / 86400)
        month = backends.period_budget(o["monthly_resets"], days)
    why = (f"opencode 5-hour {o['five_hour']:g}%, weekly {o['weekly']:g}% (budget {week:.0f}%), "
           f"monthly {o['monthly']:g}% (budget {month:.0f}%)")
    ok = o["five_hour"] < limit_5h() and o["weekly"] < min(LIMIT, week) and o["monthly"] < min(LIMIT, month)
    return ok, why


def sub_room(rung: str) -> tuple[bool, str]:
    """codex_room() or opencode_room() by the rung's backend."""
    return opencode_room(rung) if rung.startswith("opencode:") else codex_room(rung)


SUBSCRIPTION_PREFIXES = ("codex:", "opencode:")


def wait_quota(a: Any = None) -> tuple[int, int, str]:
    """Wait until a backend has room; returns the Claude meters and the batch's ladder (tools/models.py rungs).
    Claude has room while its 5-hour meter is under limit_5h() and its weekly meter under LIMIT and, with
    WEEKLY_PACE, under the day's budget; --codex RUNGS (a comma list of codex: and opencode: rungs) go first in the
    ladder, in their order, each while its own meters allow it (sub_room()), and with Claude out the batch runs on
    them alone. The weekly Claude meter at LIMIT with no such rung ends the run."""
    unreadable = 0
    codex = getattr(a, "codex", "") if a is not None else ""
    claude_models = getattr(a, "models", "") or "haiku,sonnet"
    while True:
        s, w, line = usage()
        if s < 0:
            unreadable += 1
            say("quota unreadable:", line)
            if unreadable > 6:
                raise Stop("tools/claude_usage.sh cannot be read")
            time.sleep(120)
            continue
        if w >= LIMIT and not codex:
            raise Stop(f"weekly meter at {w}% (limit {LIMIT}%)")
        budget = weekly_budget(line) if WEEKLY_PACE else None
        claude_why = ""
        if w >= LIMIT:
            claude_why = f"weekly meter at {w}% (limit {LIMIT}%)"
        elif budget is not None and w >= budget:
            claude_why = f"weekly meter at {w}%, today's budget {budget:.0f}% (WEEKLY_PACE)"
        elif s >= claude_limit_5h(line):
            claude_why = f"5-hour meter at {s}% (limit {claude_limit_5h(line)}%)"
        subs = [(r, *sub_room(r)) for r in codex.split(",") if r.strip()] if codex else []
        codex_why = "; ".join(why for _, _, why in subs)
        rungs = [r for r, ok, _ in subs if ok] + ([] if claude_why else claude_models.split(","))
        if rungs:
            if codex:
                say(f"ladder {','.join(rungs)} ({codex_why}{'; claude: ' + claude_why if claude_why else ''})")
            return s, w, ",".join(rungs)
        say(f"{claude_why}{'; ' + codex_why if codex_why else ''}: waiting "
            f"{'30' if 'weekly' in claude_why else '10'} minutes")
        time.sleep(1800 if "weekly" in claude_why else 600)


# ── claude_convert calls ──────────────────────────────────────────────────────────────────────────────────

def cc(*args: str, timeout: int = 3600, blocked: str = "") -> subprocess.CompletedProcess:
    return sh([sys.executable, "tools/claude_convert.py", *args], timeout, env={"CLAUDE_CONVERT_BLOCKED": blocked})


def pick(args: list[str], blocked: str) -> list[tuple[str, int, str]]:
    out = cc("pick", *args, timeout=1800, blocked=blocked).stdout
    rows = []
    for line in out.splitlines():
        cells = line.split("\t")
        if len(cells) == 3 and cells[1].isdigit():
            rows.append((cells[0], int(cells[1]), cells[2]))
    return rows


RUN_PROCESSES = 3


def split_run(names: list[str], processes: int = RUN_PROCESSES) -> list[list[str]]:
    """NAMES dealt over at most PROCESSES processes of `claude_convert.py run`. A run's jobs are threads of one Python
    process, which its own work around the function tests held at one core: 27 minutes for 40 functions (batch 421).
    Each function writes only its own folder, so processes do not meet."""
    return [names[i::processes] for i in range(processes) if names[i::processes]]


def convert(names: list[str], retype: bool, a: Any) -> None:
    """Convert NAMES (not yet converted) in runs of at most 40 (split over RUN_PROCESSES processes). The meters are read
    again before each run: read once per batch, batch 420 (240 functions) took Codex from 41% to 100% of its 5-hour
    window. With the subscription rung gone, a function that moved here to be retried on it is left for later."""
    todo = [n for n in names if not rfile(n).exists()]
    for i in range(0, len(todo), 40):
        had_sub = any(r.startswith(SUBSCRIPTION_PREFIXES) for r in (getattr(a, "ladder", "") or "").split(","))
        ladder = wait_quota(a)[2]
        chunk = todo[i:i + 40]
        if had_sub and not any(r.startswith(SUBSCRIPTION_PREFIXES) for r in ladder.split(",")):
            chunk = [n for n in chunk if not any(rfile(n).parent.glob("result.prev-*.json"))]
        if not chunk:
            continue
        idiom = bool(chunk) and chunk[0] in IDIOM
        extra = ["--idiomatic"] if idiom else ["--retype"] if retype else []
        parts = split_run(chunk)
        with cf.ThreadPoolExecutor(len(parts)) as pool:
            runs = list(pool.map(lambda names: cc("run", *names, *extra, "-j", str(max(2, -(-a.jobs // len(parts)) + 1)),
                                                  "--models", ladder, timeout=4000, blocked=a.blocked), parts))
        say(f"run {len(chunk)} {'idiomatic' if idiom else 'retype' if retype else 'new'}:",
            *[(r.stdout.strip().splitlines()[-1:] or [r.stderr[-200:]])[0] for r in runs])
    restore_unrun(todo)


def restore_unrun(names: list[str]) -> int:
    """A retried function (retry_on_codex moved its result to result.prev-N.json) whose run left no result, because
    the call failed (a usage limit hit mid-batch: batch 254, 2026-12-17), gets its last result back. Without it the
    function looks never tried, and a Claude-only batch would convert it again on the rungs that already failed it."""
    back = 0
    for n in names:
        f = rfile(n)
        prev = sorted(f.parent.glob("result.prev-*.json"), key=lambda p: int(p.stem.rsplit("-", 1)[1]))
        if not f.exists() and prev:
            prev[-1].rename(f)
            back += 1
    if back:
        say(f"{back} retried functions left without a result (a failed call); their earlier result is back")
    return back


def reuse(names: list[str]) -> list[str]:
    """For named functions: a result with a passing attempt that was taken out is put back as passed."""
    out = []
    for n in names:
        if not rfile(n).exists():
            out.append(n)
            continue
        r = res(n)
        if r.get("winner") and not r.get("installed") and not r.get("passed"):
            put(n, passed=True, taken_out=None)
        out.append(n)
    return out


@functools.cache
def _ccm() -> Any:
    sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools" / "verify"), str(ROOT / "tools" / "convert")]
    import claude_convert as ccm
    ccm.index_sources()
    ccm.farm._units()
    return ccm


def reconcile() -> list[str]:
    """Results marked installed that the tree does not hold (an uncommitted batch was reset): marked not installed,
    so that stock and named runs can install them again."""
    ccm = _ccm()
    import funcindex
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    ccm.register_parts.cache_clear()   # cached per process: the loop process outlives many batches' trees
    parts = ccm.register_parts()
    stale = []
    norm = lambda s: re.sub(r"\s+", " ", s).strip()

    def retype_gone(name: str) -> bool:
        """A retype is out of the tree when its part still holds the text it replaced (old_part.c). Not "its part is
        still register form by lint": that marked installed retypes not installed after their batch's commit, and
        the next batch offered them again (46 to 49 results a batch refused with 'no register-form part')."""
        old = OUT / name / "old_part.c"
        return name in parts and (not old.exists() or norm(old.read_text()) == norm(parts[name][1].text))

    for pth in OUT.glob("*/result.json"):
        r = json.loads(pth.read_text())
        if r.get("installed") and ((r.get("retype") and retype_gone(r["name"])) or (not r.get("retype") and r["name"] not in readable)):
            stale.append(r["name"])
            put(r["name"], installed=False)
    idiom = [p.parent.name for p in (OUT / "_idiomatic").glob("*/result.json")
             if json.loads(p.read_text()).get("installed")]
    if idiom:   # an idiomatic rewrite marked installed whose part still holds its pre-rewrite text is not in the tree.
        # Not "fails the check": a stricter check (struct access, 95c2ffb8) fails rewrites that are installed, and
        # reinstalling them every batch reverted that batch's unwraps and struct-pass edits of the same parts.
        import north_star
        norm = lambda s: re.sub(r"\s+", " ", s).strip()
        for n in idiom:
            old = OUT / "_idiomatic" / n / "old_part.c"
            if not north_star.rewritten(n) and old.exists() and norm(old.read_text()) in norm(north_star.part_text(n)):
                f = OUT / "_idiomatic" / n / "result.json"
                f.write_text(json.dumps({**json.loads(f.read_text()), "installed": False}, indent=1) + "\n")
                stale.append(n)
    if stale:
        say(f"{len(stale)} results were marked installed but are not in the tree; marked not installed")
    return stale


def preserves_prefilter(names: list[str]) -> list[str]:
    """Stock converted before farm.test checked preserves: run that check now (farm.preserves_problems) and
    leave out what the gate would fail; returns the rest."""
    ccm = _ccm()
    keep = []
    for n in names:
        code = ccm.passed_code(n)
        if code is None:
            continue
        try:
            why = ccm.farm.preserves_problems(n, code)
        except Exception as e:      # an analysis that cannot run: the gate decides
            why = ""
            say("preserves prefilter error", n, e)
        if why:
            put(n, passed=False, taken_out="farm.test preserves: " + why.splitlines()[1][:120])
            say("prefilter takes out", n, why.splitlines()[1][:100])
        else:
            keep.append(n)
    return keep


# ── install, gate ─────────────────────────────────────────────────────────────────────────────────────────

def install(names: list[str], blocked: str) -> None:
    """Retype names, idiomatic names and new names in separate install calls."""
    todo = [n for n in names if rfile(n).exists() and res(n).get("passed") and not res(n)["installed"]]
    idiom = [n for n in todo if n in IDIOM]
    unwrap = [n for n in todo if n in UNWRAP]
    structs = [n for n in todo if n in STRUCTS]
    sigs = [n for n in todo if n in SIGS]
    casts = [n for n in todo if n in CASTS]
    consts = [n for n in todo if n in CONSTS]
    ptrs = [n for n in todo if n in PTRS]
    for group in ([n for n in todo if n not in IDIOM | UNWRAP | STRUCTS | SIGS | CASTS | CONSTS | PTRS and res(n).get("retype")], idiom, unwrap, structs, sigs, ptrs, casts, consts,
                  [n for n in todo if n not in IDIOM | UNWRAP | STRUCTS | SIGS | CASTS | CONSTS | PTRS and not res(n).get("retype")]):
        if group:
            flag = ["--idiomatic"] if group is idiom else ["--unwrap"] if group is unwrap else \
                ["--structs"] if group is structs else ["--struct-sig"] if group is sigs else ["--ptrs"] if group is ptrs else ["--casts"] if group is casts else ["--constants"] if group is consts else []
            r = cc("install", *flag, *group, timeout=3600, blocked=blocked)
            say("install", len(group), (r.stdout[-200:] + r.stderr[-300:]).replace("\n", " | "))
            for line in r.stdout.splitlines():   # every left-out result with the layout's reason
                if line.startswith("not installed "):
                    say(line[:400])
                    refused(line)
    reexport()
    sync_header(blocked)


def reexport() -> None:
    """unwrap.reexport(): the callees of installed unwraps stay non-static after any install or take-out."""
    if PLAN_ONLY:
        return
    import unwrap
    fns = unwrap.reexport()
    if fns:
        say(f"re-exported {len(fns)} typed functions installed unwraps call: {' '.join(fns)[:200]}")


def file_hashes(why: str) -> dict[str, str]:
    """sha1 of every game file a refusal names (the files whose change can lift it)."""
    out = {}
    for f in sorted(set(re.findall(r"cport/src/game/[\w./-]+\.c", why))):
        p = ROOT / f
        out[f] = hashlib.sha1(p.read_bytes()).hexdigest() if p.exists() else ""
    return out


def refused(line: str) -> None:
    """Record an install refusal (`not installed NAME: why`) in the result, with the hashes of the files it names, so
    the stock step does not pick the same result again until one of those files changes."""
    m = re.match(r"not installed (\S+): (.*)", line)
    if not m or not rfile(m[1]).exists():
        return
    put(m[1], install_refused=m[2][:400], refused_files=file_hashes(m[2]))


def still_refused(r: dict[str, Any]) -> bool:
    """A refusal stands while every file it names is unchanged (a refusal that names no file stands for good)."""
    if not r.get("install_refused"):
        return False
    files = r.get("refused_files") or {}
    return file_hashes(" ".join(files)) == files


def sync_header(blocked: str) -> None:
    """cport/include/bn6f_structs.h for the tree this batch is going to build and suite (tools/header_sync.py): a pointer
    field is typed exactly when no code in that tree needs it to be a u32, and a flip that does not compile is held.
    Runs after every install and take-out, so the header and the tree the suite sees always agree."""
    import header_sync
    if PLAN_ONLY:
        return
    game = None
    stg = None
    if blocked:                      # the suite builds the blocked files as they are in HEAD
        stg = stage("hsync", blocked)
        game = stg
    try:
        r = header_sync.sync(game)
    except SystemExit as e:
        raise Stop(f"header_sync failed: {e}")
    finally:
        if stg is not None:
            sh(f"rm -rf {stg}")
    for k in ("typed", "u32", "held"):
        for f in r[k]:
            if f not in FLIPS[k]:
                FLIPS[k].append(f)
    for f in r["typed"]:
        if f in FLIPS["u32"]:
            FLIPS["u32"].remove(f)
    say("header: typed now", ", ".join(r["typed"]) or "-", "; u32 again", ", ".join(r["u32"]) or "-",
        "; held", ", ".join(r["held"]) or "-", f"; {r['typed_total']} typed pointer fields")


def uninstall(names: list[str], why: str | dict[str, str], blocked: str = "") -> None:
    names = [n for n in names if res(n)["installed"]]
    for group, flag in (([n for n in names if n not in IDIOM | UNWRAP | STRUCTS | SIGS | CASTS | CONSTS | PTRS], []), ([n for n in names if n in IDIOM], ["--idiomatic"]),
                        ([n for n in names if n in UNWRAP], ["--unwrap"]), ([n for n in names if n in STRUCTS], ["--structs"]),
                        ([n for n in names if n in SIGS], ["--struct-sig"]), ([n for n in names if n in PTRS], ["--ptrs"]), ([n for n in names if n in CASTS], ["--casts"]), ([n for n in names if n in CONSTS], ["--constants"])):
        if group:
            cc("uninstall", *flag, *group, blocked=blocked)
    for n in names:
        put(n, passed=False, installed=False, taken_out=why if isinstance(why, str) else why[n])
    reexport()
    sync_header(blocked)


def reinstall(names: list[str], blocked: str) -> None:
    for n in names:
        put(n, passed=True, installed=False, taken_out=None)
    install(names, blocked)


# A gate failure names a function as "FAIL file:line NAME" (lint, preserves, ...) or, from the layout check,
# as "FAIL symbols/db/NAME.yaml: ...".
GATE_FAIL = re.compile(r"FAIL (?:symbols/db/(\w+)\.yaml:|\S+?:\d+ (\w+)[: ])")


def part_owners(names: set[str], game: Path | None = None) -> set[str]:
    """NAMES, each other entry point replaced by the function whose part it is in: the gate names loc_80126EA, the batch
    knows somethingWriteChipParams_80126E4 (2026-12-23: the batch would have stopped there)."""
    owner = {}
    for f in (game or GAME_DIR).rglob("*.c"):
        for part in re.split(r"^(?=/\* ── \w+ ── \*/$)", cformat.read(f), flags=re.M)[1:]:
            head = re.match(r"/\* ── (\w+)", part)[1]
            owner |= {e: head for e in re.findall(r"^Next (\w+)\(void\)", part, re.M)}
    return {owner.get(n, n) for n in names}


def reached(name: str, depth: int) -> set[str]:
    """The functions NAME's readable C calls by GUEST_CALL, and theirs, DEPTH calls deep."""
    bodies: dict[str, str] = {}
    for f in GAME_DIR.rglob("*.c"):
        text = cformat.read(f)
        for m in re.finditer(r"^/\* ── (\w+) ── \*/$", text, re.M):
            end = text.find("/* ── ", m.end())
            bodies[m[1]] = text[m.end(): end if end > 0 else len(text)]
    seen: set[str] = set()
    frontier = {name}
    for _ in range(depth):
        frontier = {c for n in frontier for c in re.findall(r"GUEST_CALL\((\w+)\)", bodies.get(n, ""))} - seen
        seen |= frontier
    return seen


DIRECT_CALL = re.compile(r"/\* generated wrapper: (\w+) calls its typed function \w+ directly")


def direct_calls() -> dict[str, set[str]]:
    """Per part of cport/src/game, the functions whose typed C its call helpers call directly (tools/unwrap.py's note)."""
    import layout
    out: dict[str, set[str]] = {}
    for file, body in layout.read_game(game_dir=str(ROOT / "cport/src/game")).items():
        if layout.PART.search(body):
            for part in layout.parts_of(file, body)[1]:
                out.setdefault(part.owner, set()).update(DIRECT_CALL.findall(part.text))
    return out


def take_out(bad: list[str], why: dict[str, str], batch: list[str], blocked: str) -> None:
    """Uninstall BAD. The batch's parts that call a typed function of BAD directly would no longer link (batch 419:
    tryShowCommErrorAndSetState calls run_comm_error_script), so they are installed again: their call helpers are then
    generated for what the callee is now, a guest call. One that still needs a function of BAD stays out."""
    inst = [n for n in batch if res(n)["installed"]]
    direct = direct_calls()
    callers = [n for n in inst if n not in bad and direct.get(n, set()) & set(bad)]
    uninstall([*bad, *callers], {**why, **{n: "gate: calls a typed function that was taken out" for n in callers}}, blocked)
    if callers:
        say("installed again, they called a part taken out directly:", *callers)
        reinstall(callers, blocked)


COMPILE_LINE = re.compile(r"^src/game/([\w./]+\.c):(\d+):\d+: (error|note): (.*)$", re.M)


def compile_errors(cport: Path = ROOT / "cport") -> dict[str, str]:
    """The parts of CPORT/src/game the compiler names in an error, and the first error of each. The function tests
    compile a part alone; only whole files show two parts that declare one function differently (batch 420 stopped at
    the suite's build). A clash is noted at both places, so the owner of the other declaration counts too."""
    import concurrent.futures as cf
    import layout
    flags = ("-mcpu=arm7tdmi -mthumb -mthumb-interwork -ffreestanding -fno-strict-aliasing -DTARGET_GBA -Iinclude "
             "-fsyntax-only -Wno-all -Werror=implicit-function-declaration -Werror=return-type").split()
    env = dict(os.environ, PATH=f"{Path.home()}/arm13/usr/bin:{os.environ['PATH']}")

    def one(f: Path) -> str:
        r = subprocess.run(["arm-none-eabi-gcc", *flags, f"src/game/{f.relative_to(cport / 'src/game')}"], cwd=cport, env=env,
                           capture_output=True, text=True, timeout=600)
        if r.returncode and not COMPILE_LINE.search(r.stderr):
            raise Stop(f"{f.name} does not compile: {r.stderr[-600:]}")
        return r.stderr if r.returncode else ""

    with cf.ThreadPoolExecutor(8) as ex:
        text = "".join(ex.map(one, sorted((cport / "src/game").rglob("*.c"))))
    out: dict[str, str] = {}
    error = ""
    for file, line, kind, msg in COMPILE_LINE.findall(text):
        error = msg if kind == "error" else error
        if kind == "note" and "declaration" not in msg and "definition" not in msg:
            continue
        above = (cport / "src/game" / file).read_text().splitlines()[:int(line)]
        owner = next((m[1] for l in reversed(above) if (m := layout.PART.match(l))), file)
        out.setdefault(owner, error)
    return out


def gate_fix(batch: list[str], blocked: str) -> None:
    """tools/gate.py --all, then a compile of the whole files; the batch's functions they name are taken out (up to
    6 rounds)."""
    for _ in range(6):
        g = sh("python3 tools/gate.py --all 2>&1", 3000).stdout
        if re.search(r"^gate: ok", g, re.M):
            errors = compile_errors()
            if not errors:
                return
            bad = sorted(n for n in errors if n in set(batch) and res(n)["installed"])
            say("the game files do not compile; taking out", bad, str(errors)[:600])
            if not bad:
                raise Stop(f"the game files do not compile, and no batch function is named: {str(errors)[:1200]}")
            take_out(bad, {n: "compile: " + errors[n][:110] for n in bad}, batch, blocked)
            continue
        names = part_owners({a or b for a, b in GATE_FAIL.findall(g)})
        bad = names & set(batch)
        if not bad:
            # A preserves failure in a function outside the batch: a batch function it calls (directly or a
            # few calls down) changed what that call may change; take those out.
            bad = {n for f in names - set(batch) for n in reached(f, 4)} & {n for n in batch if res(n)["installed"]}
        say("gate failed; taking out", sorted(bad), "\n".join(l[:200] for l in g.splitlines() if "FAIL" in l)[:800])
        if not bad:
            raise Stop("the gate fails on something that is not a batch function:\n" + g[-1500:])
        why = {n: next((re.sub(r"^FAIL (symbols/db/\w+\.yaml|\S+:\d+ \w+):? ?", "", l[l.index("FAIL"):])[:110]
                        for l in g.splitlines()
                        if "FAIL" in l and re.search(rf"(:\d+ {n}[: ]|symbols/db/{n}\.yaml:)", l)), "check failed")
               for n in bad}
        take_out(sorted(bad), {n: "gate: " + why[n] for n in bad}, batch, blocked)
    raise Stop("the gate did not settle in 6 rounds")


def settle(batch: list[str], blocked: str) -> None:
    """gate_fix(), then tools/retest.py: the batch's installed parts and what calls them directly, tested in a program
    built from the whole tree; what differs from the original there and is not in tools/retest_known.tsv is taken out
    (up to 6 rounds). Each part was tested alone, against older neighbours, and an unwrap not at all (batch 420 passed
    every route with 13 functions that differ)."""
    import layout
    import retest
    for _ in range(6):
        gate_fix(batch, blocked)
        inst = {n for n in batch if res(n)["installed"]}
        if not inst:
            return
        t = time.time()
        files = layout.read_game(game_dir=str(ROOT / "cport/src/game"))
        names = retest.with_callers(inst, files)
        try:
            new, reports = retest.check(names)
        except retest.BuildError as e:
            raise Stop(f"the retest's program does not build: {e}")
        say(f"retest in the finished program: {len(names)} functions, {len(new)} fail anew, {time.time() - t:.0f} s")
        if not new:
            retest.publish()
            return
        for k in sorted(new):
            say("retest fails:", *k, new[k], reports[k][:300].replace("\n", " | "))
        why = retest.blame({n for n, _ in new}, inst, files)
        if not why:
            raise Stop("the retest fails on something the batch does not reach: " + ", ".join(sorted({n for n, _ in new})))
        import unwrap
        cs = unwrap.callees()
        again = {}          # an unwrap is the cause: those calls stay in the register form and the part goes back in
        for n in sorted(why):
            if calls := unwrap.narrow(n, lambda text, n=n: retest.part_passes(n, text), cs):
                again[n] = calls
        for n, calls in again.items():
            say("retest: direct calls refused in", n, *calls)
        say("retest takes out", *sorted(why))
        take_out(sorted(why), {n: "retest: " + w for n, w in why.items()}, batch, blocked)
        if again:
            reinstall(sorted(again), blocked)
    raise Stop("the retest did not settle in 6 rounds")


# ── the suite on the spare ────────────────────────────────────────────────────────────────────────────────

def stage(tag: str, blocked: str) -> Path:
    st = STATE_DIR / f"stage-{tag}"
    sh(f"rm -rf {st} && mkdir -p {st} && cp -a {GAME}/. {st}/")
    for f in filter(None, blocked.split(",")):
        shown = sh(["git", "show", f"HEAD:{GAME}/{f}"])
        if shown.returncode == 0:
            (st / f).write_text(shown.stdout)
        elif (st / f).exists():
            (st / f).unlink()
    return st


def run_suite(st: dict[str, Any], prefix: str, blocked: str, routes: str = "") -> tuple[bool, list[str], str]:
    """Stage, rsync, clean build, suite on the spare under a fresh tag; (all passed, failed routes, tag)."""
    tag = fresh_tag(st, prefix)
    stg = stage(tag, blocked)
    say("suite", tag, "routes", routes or "all")
    env = "export ROOT=$HOME/recomp PATH=$HOME/arm13/usr/bin:$PATH WF_REPO=$HOME/recomp"
    body = (f"cd ~/recomp && {env} && mkdir -p check && rm -rf cport/build && ./build.sh > /tmp/{tag}-build.log 2>&1 && "
            f"tools/verify/suite.sh -j 14 --tag {tag} {('--routes ' + routes) if routes else ''} cport/build/bn6f_lifted.gba "
            f"> /tmp/{tag}-suite.log 2>&1; echo $? > check/{tag}.exit")
    # one suite at a time: a lock on the spare serializes our runs; a manual suite in ~/recomp is looked for by its
    # bash line (one in another copy, ~/recomp-NAME, does not hold the loop: 2026-12-21, sprint agents' suites)
    script = f"/tmp/{tag}-run.sh"
    while True:     # wait for a manual suite to end
        busy = ssh("ps -eo pid=,args= | grep -E '^ *[0-9]+ (/bin/)?bash [^ ]*suite[.]sh' | while read -r p _; do "
                   "[ \"$(readlink /proc/$p/cwd)\" = \"$HOME/recomp\" ] && echo x; done | grep -c .").stdout.strip()
        if busy in ("0", ""):
            break
        say("a suite is running on the spare; waiting")
        time.sleep(60)
    sync = sh(f"rsync -a --delete {stg}/ {SPARE}:recomp/{GAME}/", 1800)
    sh(f"rm -rf {stg}")
    if sync.returncode:
        raise Stop("rsync to the spare failed: " + sync.stderr[-300:])
    # the build's headers and linker scripts (bn6f_structs.h, bn6f_globals.ld) change outside the batches, and so do
    # the suite's scripts (the sound check of 2026-12-21 was missing on the spare until they were sent along)
    sync = sh("git ls-files -z cport/include cport/gba.ld cport/bn6f_globals.ld cport/Makefile tools/verify | "
              f"rsync -a --from0 --files-from=- ./ {SPARE}:recomp/", 600)
    if sync.returncode:
        raise Stop("rsync of cport/include, the linker scripts and tools/verify to the spare failed: " + sync.stderr[-300:])
    sh(["ssh", "-n", "-o", "ConnectTimeout=10", SPARE,
        f"cat > {script} <<'EOS'\n{body}\nEOS\nnohup bash -c 'exec 9>/tmp/claude-batch-suite.lock; flock 9; bash {script}' "
        f"> /dev/null 2>&1 &"], 60)
    waited = 0
    while waited < 4 * 3600:
        time.sleep(30)
        waited += 30
        try:
            r = ssh(f"test -f ~/recomp/check/{tag}.exit && cat ~/recomp/check/{tag}.exit", 60)
        except subprocess.TimeoutExpired:
            continue
        if r.returncode == 0 and r.stdout.strip():
            break
    else:
        raise Stop(f"suite {tag} did not end in 4 hours")
    done = ssh(f"cat ~/recomp/check/{tag}/DONE 2>/dev/null; echo ===; "
               f"awk -F'\\t' '$2 != 0 {{print $1}}' ~/recomp/check/{tag}/summary.tsv 2>/dev/null").stdout
    head, _, tail = done.partition("===")
    if not head.strip():
        log = ssh(f"tail -25 /tmp/{tag}-build.log").stdout
        raise Stop(f"suite {tag}: no DONE file (the build failed?):\n{log}")
    failed = [l.strip() for l in tail.splitlines() if l.strip()]
    ok = bool(re.search(r"\b0 failed", head)) and not failed
    say("suite", tag, "ok" if ok else f"failed {failed}", head.strip())
    return ok, failed, tag


def route_frames(route: str) -> int:
    """Game frames a route runs: its end frame minus its section start (tools/traces/routes.tsv, columns 2 and 4)."""
    for line in (ROOT / "tools/traces/routes.tsv").read_text().splitlines():
        f = line.split("\t")
        if f[0] == route and len(f) > 1 and f[1].isdigit():
            return int(f[1]) - (int(f[3]) if len(f) > 3 and f[3].isdigit() else 0)
    return 10 ** 9


_GLOBAL_DEF = re.compile(r"^(?!static\b)(?:[A-Za-z_][\w ]*?[\s*]+)(\w+)\s*\([^;{]*\)\s*\{", re.M)


def deps_first(pool: list[str], installed: list[str] | None = None) -> list[str]:
    """POOL ordered so that a part comes after every pool part whose non-static functions it uses: the bisect installs
    prefixes, and a prefix that holds a caller without its callee does not link (batch 167: unwrapped callers of
    set_coordinates_from_panels kept, object.c's typed function taken out; 'no DONE file', the loop stopped).
    INSTALLED parts outside POOL that use a pool part's functions join the pool (after it): they would otherwise stay
    installed while the bisect takes their callee out."""
    import layout
    universe = list(dict.fromkeys(list(pool) + list(installed or [])))
    text: dict[str, str] = {}
    for file, body in layout.read_game(game_dir=str(ROOT / "cport/src/game")).items():
        if layout.PART.search(body):
            for part in layout.parts_of(file, body)[1]:
                if part.owner in universe:
                    text[part.owner] = part.text
    defs = {n: set(_GLOBAL_DEF.findall(text.get(n, ""))) for n in universe}
    uses = lambda n, m: n != m and any(re.search(rf"\b{re.escape(f)}\s*\(", text.get(n, "")) for f in defs[m])
    pool = list(pool)
    grew = True
    while grew:                     # dependents of pool parts, transitively
        grew = False
        for q in universe:
            if q not in pool and any(uses(q, m) for m in pool):
                pool.append(q)
                grew = True
    needs = {n: {m for m in pool if uses(n, m)} for n in pool}
    out: list[str] = []
    seen: set[str] = set()

    def visit(n: str, stack: frozenset[str]) -> None:
        if n in seen or n in stack:
            return
        for m in pool:              # pool order among the dependencies
            if m in needs[n]:
                visit(m, stack | {n})
        seen.add(n)
        out.append(n)

    for n in pool:
        visit(n, frozenset())
    return out


def suite_routes() -> set[str]:
    """The routes tools/verify/suite.sh runs."""
    rows = (ROOT / "tools/traces/routes.tsv").read_text().splitlines()
    return {r.split("\t")[0] for r in rows if r and not r.startswith("#")}


def part_bisect(batch: list[str], routes: list[str]) -> list[str]:
    """tools/part_bisect.py over all ROUTES: every installed function of the batch without which they pass, four trees
    at a time and no install in between (batch 420: 90 minutes for two culprits of 905 on three routes, two of them
    beastsp sections). Empty when it cannot say (then bisect() runs)."""
    r = sh([sys.executable, "tools/part_bisect.py", "--routes", ",".join(routes), "-w", "4"], 6 * 3600)
    m = re.search(r"^LEAVE OUT (.+)$", r.stdout, re.M)
    names = m[1].split() if r.returncode == 0 and m else []
    if not names or any(n not in batch or not res(n)["installed"] for n in names):
        say("part_bisect gave no usable answer:", names, (r.stdout[-300:] + r.stderr[-300:]).replace("\n", " | "))
        return []
    return names


def bisect(st: dict[str, Any], batch: list[str], routes: list[str], blocked: str) -> str | None:
    """Halve the installed functions that the failing routes run until one is left."""
    import coverage
    import funcindex
    maps = coverage.load_maps(str(ROOT / "build/intervene/exec-maps-spare"))
    # a failing route with no execution map says nothing about its functions: use the ones with a map if there are any
    # (batch 417: beastsp_r2c has none, and the pool was all 494 functions instead of the 289 beastsp_r2b runs)
    by_cost = sorted([r for r in routes if r in maps] or routes, key=route_frames)   # a step lasts as long as its slowest route: keep the cheap ones
    shorts = [r for r in by_cost if route_frames(r) <= 2 * route_frames(by_cost[0])][:3]
    find = funcindex.unit_finder(funcindex.unit_ranges(funcindex.LIFTED_DIR))
    hit: set[str] = set()
    unknown = False
    for r in shorts:
        if r in maps:
            hit |= {find(pc) for pc in maps[r]}
        else:
            unknown = True
    inst = [n for n in batch if res(n)["installed"]]
    pool = deps_first(inst if unknown else ([n for n in inst if n in hit] or inst), inst)
    say("bisect over", len(pool), "of", len(inst), "routes", shorts)

    def only_first(k: int) -> bool:
        """Install pool[:k], uninstall pool[k:], run the short routes; whether they passed."""
        uninstall([n for n in pool[k:] if res(n)["installed"]], "bisect", blocked)
        reinstall([n for n in pool[:k] if not res(n)["installed"]], blocked)
        ok, _, _ = run_suite(st, "bis", blocked, ",".join(shorts))
        return ok

    # Smallest k for which installing pool[:k] fails: pool[k-1] is a culprit even when the batch holds
    # several (halving with the other half put back blames the last name whenever two culprits exist).
    try:
        # first the functions that only failing routes run: every other route passed without telling on them
        clean = {r for r in maps if r not in routes and r in suite_routes()}
        seen = {find(pc) for r in clean for pc in maps[r]}
        rare = [n for n in pool if n in hit and n not in seen]
        if rare and 2 * len(rare) < len(pool):
            say("bisect: first the", len(rare), "functions only the failing routes run:", *rare[:12])
            whole, pool = pool, rare
            if only_first(0):
                lo, hi = 0, len(pool)
                while hi - lo > 1:
                    mid = (lo + hi) // 2
                    lo, hi = (mid, hi) if only_first(mid) else (lo, mid)
                return pool[hi - 1]
            reinstall([n for n in pool if not res(n)["installed"]], blocked)
            pool = whole
        if not only_first(0):
            say("the routes fail with none of the pool installed: the cause is outside the pool")
            return None
        lo, hi = 0, len(pool)          # pool[:lo] passes, pool[:hi] fails
        while hi - lo > 1:
            mid = (lo + hi) // 2
            if only_first(mid):
                lo = mid
            else:
                hi = mid
        return pool[hi - 1] if pool else None
    finally:
        reinstall([n for n in pool if not res(n)["installed"]], blocked)


# ── the commit ────────────────────────────────────────────────────────────────────────────────────────────

def stats_line() -> str:
    out = sh("python3 tools/project_stats.py", 1800).stdout
    m = re.search(r"register form\s+\d+\s+\d+\s+(\d+)", out)
    n = re.search(r"lifted only\s+\d+\s+\d+\s+(\d+)", out)
    return f"executed register-form bodies now {m[1] if m else '?'}, executed lifted-only {n[1] if n else '?'}"


def tokens_text(n: int) -> str:
    return f"{n / 1e6:.2f}M" if n >= 1_000_000 else f"{n // 1000}k"


def commit(st: dict[str, Any], p: dict[str, Any], tag: str, blocked: str) -> str:
    batch = p["names"]
    rows = [res(n) for n in batch if rfile(n).exists()]
    att, pas = len(rows), sum(1 for r in rows if r.get("winner"))
    ins = [n for n in batch if res(n)["installed"]]
    tok = sum(r.get("tokens", 0) for r in rows)
    cc("finish", blocked=blocked)
    s, w, _ = usage()
    after = stats_line()
    n_rt = sum(1 for n in ins if res(n).get("retype"))
    n_id = sum(1 for n in ins if n in IDIOM)
    n_un = sum(1 for n in ins if n in UNWRAP)
    n_st = sum(1 for n in ins if n in STRUCTS)
    n_sg = sum(1 for n in ins if n in SIGS)
    n_ca = sum(1 for n in ins if n in CASTS)
    n_pt = sum(1 for n in ins if n in PTRS)
    n_co = sum(1 for n in ins if n in CONSTS)
    kind = "ptrs" if n_pt == len(ins) else "convert+ptrs" if n_pt else "constants" if n_co == len(ins) else "convert+constants" if n_co else "casts" if n_ca == len(ins) else "convert+casts" if n_ca else "struct-sig" if n_sg and n_sg == len(ins) else "convert+struct-sig" if n_sg else "structs" if n_st == len(ins) else "convert+structs" if n_st else \
        "unwrap" if n_un == len(ins) else "convert+unwrap" if n_un else \
        ("idiomatic" if n_id == len(ins) else "convert+idiomatic") if n_id else \
        "convert+retype" if 0 < n_rt < len(ins) else ("retype" if n_rt else "convert")
    row = (f"| {time.strftime('%Y-%m-%d')} | {p['desc']} | {att} | {pas} | {len(ins)} | {tokens_text(tok)} | "
           f"{p['quota_before']} -> {s}% / {w}% | {tag}: 123 of 123 | PENDING-{p['N']} |\n")
    txt = CONV_LOG.read_text()
    txt = txt.replace("\nNotes\n", "\n" + row.rstrip("\n") + "\nNotes\n", 1) if "\nNotes\n" in txt else txt.rstrip("\n") + "\n" + row
    CONV_LOG.write_text(txt)
    paths = []
    for line in sh("git status --porcelain").stdout.splitlines():
        f = line[3:].strip().strip('"')
        if f.startswith(GAME + "/") and f[len(GAME) + 1:] not in blocked.split(","):
            paths.append(f)
    for hf in ("cport/include/bn6f_structs.h", "cport/include/typed_calls.h", "cport/bn6f_globals.ld"):       # tools/header_sync.py's output
        if sh(["git", "status", "--porcelain", "--", hf]).stdout.strip():
            paths.append(hf)
    paths += ["tools/abi/retype_queue.tsv", "tools/abi/lint_baseline.json", str(CONV_LOG.relative_to(ROOT))]
    paths = [f for f in dict.fromkeys(paths) if (ROOT / f).exists()]
    flips = (f" Pointer fields typed by this batch (tools/header_sync.py, from the installed tree, every file compiled for the GBA and "
             f"the -m32 host): {', '.join(FLIPS['typed'])}." if FLIPS["typed"] else "") + \
            (f" Back to u32: {', '.join(FLIPS['u32'])}." if FLIPS["u32"] else "") + \
            (f" Held (the flip did not compile): {', '.join(FLIPS['held'])}." if FLIPS["held"] else "")
    what = (f"{n_pt} typed parts take the numeric uses off struct pointer fields now "
            f"({sum(sum(res(n).get('converted', {}).values()) for n in ins if n in PTRS)} edits: NULL stores and (uintptr_t) wraps, GBA object code identical per part; "
            f"no model, tools/ptr_pass.py)" if n_pt and n_pt == len(ins) else
            f"{n_co} typed parts name their numbers now "
            f"({sum(sum(res(n).get('converted', {}).values()) for n in ins if n in CONSTS)} literals replaced by constants of bn6f "
            f"or symbols/constants, same values; no model, tools/constants_pass.py)" if n_co and n_co == len(ins) else
            f"{n_ca} typed parts lose casts and conversions that change nothing "
            f"({sum(sum(res(n).get('converted', {}).values()) for n in ins if n in CASTS)} edits, GBA object code identical per part; "
            f"no model, tools/cast_pass.py)" if n_ca and n_ca == len(ins) else
            f"{n_sg} parts take and pass struct pointers instead of u32 addresses now "
            f"({sum(len(res(n).get('functions', [])) for n in ins if n in SIGS)} functions, parameters retyped to T * with their prototypes, "
            f"wrappers and callers; {sum(res(n).get('converted', {}).get('caller: register (R<n>)', 0) for n in ins if n in SIGS)} adapter calls "
            f"convert with G(T, R<n>); no model, tools/struct_sig.py)" if n_sg and n_sg == len(ins) else
            f"{n_st} typed parts read and write memory as struct fields, typed globals and REG_ registers now "
            f"({sum(sum(res(n).get('converted', {}).values()) for n in ins if n in STRUCTS)} LD/ST accesses converted, "
            f"{sum(sum(res(n).get('left', {}).values()) for n in ins if n in STRUCTS)} stay as they are; "
            f"no model, tools/struct_pass.py)" if n_st == len(ins) else
            f"{n_un} typed parts call their typed callees directly now ({sum(len(res(n).get('callees', [])) for n in ins if n in UNWRAP)} "
            f"wrappers became direct calls, {sum(1 for n in ins if n in UNWRAP and not res(n).get('left'))} parts have no GUEST_CALL left; "
            f"no model, tools/unwrap.py)" if n_un == len(ins) else
            f"{n_id} typed parts rewritten as idiomatic C (north_star.rewritten() passes; {len(ins) - n_id} more "
            f"are typed C with thin adapters)" if n_id else f"{len(ins)} more functions are typed C with thin adapters")
    note = os.environ.get("BATCH_NOTE", "").strip()     # a one-off batch's own numbers (goal 7a's before/after count)
    what += f" ({note})" if note else ""
    msg = (f"{kind.capitalize()} batch {p['N']}: {what}{flips} " +
           (f"(no model call: the callees' adapters are the call; their typed functions were tested by their own batches); " if n_un == len(ins) else
           f"(no model call: each part passed farm.py's test on the rewritten text before it was installed); " if n_st == len(ins) or n_sg == len(ins) or n_ca == len(ins) or n_co == len(ins) or n_pt == len(ins) else
           f"({pas} of {att} passed farm.py's test; ladder {', '.join(p.get('ladder', 'haiku,sonnet').split(','))}, "
           f"the first rung that passes ends it); ") +
           f"route suite on the spare, "
           f"clean build, tools/verify/suite.sh -j 14 --tag {tag}: 123 of 123 routes passed; {after}\n\n{ATTRIBUTION}")
    mf = STATE_DIR / "msg.txt"
    mf.write_text(msg)
    sh(["git", "add", "--"] + paths)
    r = sh(["git", "commit", "-q", "-F", str(mf), "--"] + paths, 3600)
    say("commit", r.returncode, r.stdout[-300:], r.stderr[-600:], "files", len(paths))
    if r.returncode:
        raise Stop("the commit failed (gate hook?):\n" + (r.stdout + r.stderr)[-1500:])
    sha = sh("git rev-parse --short HEAD").stdout.strip()
    CONV_LOG.write_text(CONV_LOG.read_text().replace(f"PENDING-{p['N']}", sha))   # goes in with the next commit
    st["last_commit"] = sha
    return sha


# ── names: the queued renames, applied between batches ─────────────────────────────────────────────────────

NAMES_DIR = OUT / "_names"
RENAME_CHUNK = 300


def _record(pairs: list[tuple[str, str]]) -> tuple[bool, str]:
    """One `./wf record` run over PAIRS (bn6f rename, ROM identical, port rebuilt, commit); (ok, why not)."""
    mf = NAMES_DIR / "msg.txt"
    mf.write_text(f"Name {len(pairs)} symbols from build-claude-convert/_names/queue.tsv (tools/name_data.py: Claude "
                  f"Haiku proposals, symbols/db entries with evidence and a repro): "
                  + ", ".join(f"{o} -> {n}" for o, n in pairs[:6]) + (", ..." if len(pairs) > 6 else "")
                  + f"\n\n{ATTRIBUTION}")
    args = ["./wf", "record", "--message-file", str(mf)]
    for o, n in pairs:
        args += ["--rename", o, n]
    r = sh(args, 7200)
    out = r.stdout
    try:   # "RUN finished:" then {"report": {"verdict": ..., "commit": ...}, ...}
        report = json.loads(out[out.index("{"):]).get("report") or {}
    except ValueError:
        return False, f"no report (exit {r.returncode}): {(r.stderr or out)[-300:]}"
    if report.get("verdict") == "recorded and committed" and report.get("commit"):
        return True, report["commit"]
    why = "; ".join(str(m.get("text", m)) if isinstance(m, dict) else str(m) for m in report.get("problems", []))
    return False, (report.get("verdict", "?") + (": " + why if why else ""))[:300]


def _apply(pairs: list[tuple[str, str]], applied: list[tuple[str, str]], failed: list[tuple[str, str, str]]) -> None:
    """Record PAIRS; when the run fails, halve and retry, so one bad name does not hold back the rest."""
    if not pairs:
        return
    ok, what = _record(pairs)
    say("record", len(pairs), "renames:", "ok" if ok else "FAILED", what)
    if not ok and sh("git diff --cached --quiet").returncode:
        # the run renamed, rebuilt and committed bn6f, then its own commit stopped at the gate; the one cause seen
        # that the tree can fix is a missing build-snapshots link: make the links and commit again through the gate
        sh([sys.executable, "tools/snapshot_names.py", "--quiet"], 600)
        r = sh(["git", "commit", "-q", "-F", str(NAMES_DIR / "msg.txt")], 1800)
        if r.returncode:
            raise Stop("a record run failed after staging its renames (bn6f has its commit), and committing them "
                       "again failed: " + what + " / " + (r.stdout + r.stderr)[-300:])
        ok, what = True, sh("git rev-parse HEAD").stdout.strip()
        say("record", len(pairs), "renames: committed after tools/snapshot_names.py", what)
    if not ok and sh("git status --porcelain -- bn6f").stdout.strip():
        # bn6f and symbols/db already have the new names, only a later step failed: smaller groups cannot work, the old
        # names are gone (2026-12-22: 300 renames retried for an hour, because the host test program did not link)
        raise Stop("a record run failed after it renamed (bn6f moved, nothing committed here); fix the cause, then commit "
                   "its changes: " + what)
    if ok:
        applied += pairs
    elif len(pairs) == 1:
        failed.append((*pairs[0], what))
    else:
        _apply(pairs[: len(pairs) // 2], applied, failed)
        _apply(pairs[len(pairs) // 2:], applied, failed)


def apply_renames() -> None:
    """Between batches, with the tree clean: apply up to RENAME_CHUNK queued renames (NAMES_DIR/queue.tsv,
    "OLD<TAB>NEW", written by tools/name_data.py with an entry symbols/db/OLD.yaml each) through the record
    workflow, move a renamed function's results to its new name, and re-record the lifter's golden manifest and
    symbols/imported_symbols.tsv, which pin bn6f's build. NO_RENAMES=1 skips it once (a restarted batch)."""
    queue = NAMES_DIR / "queue.tsv"
    if not queue.exists() or os.environ.get("NO_RENAMES"):
        return
    seen = {l.split("\t")[0] for f in ("applied.tsv", "failed.tsv") if (NAMES_DIR / f).exists()
            for l in (NAMES_DIR / f).read_text().splitlines() if l}
    pairs = [(o, n) for o, n in (l.split("\t")[:2] for l in queue.read_text().splitlines() if l.count("\t") >= 1)
             if o not in seen and (ROOT / "symbols/db" / f"{o}.yaml").exists()][:RENAME_CHUNK]
    if not pairs:
        return
    commit_new_entries()
    applied: list[tuple[str, str]] = []
    failed: list[tuple[str, str, str]] = []
    # a renamed entry is a changed file, which the commit gate checks in full: an old entry whose repro names a
    # path that is gone (tools/vidsync, archived) would stop the record run after bn6f's commit
    sys.path.insert(0, str(ROOT / "tools"))
    import symdb
    es = symdb.load_full([f"symbols/db/{o}.yaml" for o, _ in pairs])
    gone = symdb.missing_paths([{**e, "_reproduce_paths": symdb.reproduce_paths(e)} for e in es])
    for o, n in [(o, n) for o, n in pairs if f"symbols/db/{o}.yaml" in gone]:
        failed.append((o, n, "entry repro names missing paths: " + ", ".join(gone[f"symbols/db/{o}.yaml"])))
    pairs = [(o, n) for o, n in pairs if f"symbols/db/{o}.yaml" not in gone]
    # rename_symbol.py rewrites the word everywhere, also in the path of an included file, and the build then misses the file
    in_paths = set(re.findall(r"\w+", " ".join(re.findall(r'(?:incbin|include)\s+"([^"]+)"', "\n".join(
        p.read_text(errors="replace") for p in (ROOT / "bn6f").rglob("*.s")))))) if pairs else set()
    for o, n in [(o, n) for o, n in pairs if o in in_paths]:
        failed.append((o, n, "a file bn6f includes has the label's name: its path would change with the rename"))
    pairs = [(o, n) for o, n in pairs if o not in in_paths]
    # wf record refuses the whole run when one entry is a hypothesis (hypotheses get comments only, not renames)
    status = {f"symbols/db/{o}.yaml": None for o, _ in pairs}
    for e in es:
        status[e.get("_path") or f"symbols/db/{e.get('name')}.yaml"] = e.get("status")
    for o, n in [(o, n) for o, n in pairs if status.get(f"symbols/db/{o}.yaml") == "hypothesis"]:
        failed.append((o, n, "entry status hypothesis: hypotheses get comments only, not renames"))
    pairs = [(o, n) for o, n in pairs if status.get(f"symbols/db/{o}.yaml") != "hypothesis"]
    _apply(pairs, applied, failed)
    with (NAMES_DIR / "applied.tsv").open("a") as f:
        f.writelines(f"{o}\t{n}\n" for o, n in applied)
    with (NAMES_DIR / "failed.tsv").open("a") as f:
        f.writelines(f"{o}\t{n}\t{why}\n" for o, n, why in failed)
    after_renames(applied)
    say("names:", len(applied), "renamed,", len(failed), "failed")


def name_converted(names: list[str]) -> None:
    """The batch's newly converted functions that still have a placeholder name get a proposed name and a
    symbols/db entry (tools/name_data.py functions, Claude Haiku); probable ones join the queue that the next
    batch boundary renames (apply_renames). A failure here only logs: naming never holds back conversion."""
    todo = [n for n in names if re.match(r"(sub|loc|thumb)_[0-9A-Fa-f]{6,8}$", n)]
    if not todo:
        return
    model = next((r for r in LADDER.split(",") if r.startswith("codex:")), NAMING_MODEL)
    if not model.startswith("codex:") and wait_quota_claude_out():
        say("names: skipped,", len(todo), "converted functions wait for Claude room (the naming model is", model + ")")
        return
    r = sh([sys.executable, "tools/name_data.py", "functions", *todo, "--model", model], 3600)
    say("names: proposed for", len(todo), "converted functions:", (r.stdout.strip().splitlines() or [r.stderr[-200:]])[-1][:200])


def commit_new_entries() -> None:
    """Commit the symbols/db entries tools/name_data.py wrote (probable ones queued, hypotheses for comments) before
    the record run: it leaves out of its commit whatever was uncommitted when it began."""
    done = {l.split("\t")[0] for l in (NAMES_DIR / "processed.tsv").read_text().splitlines() if l} \
        if (NAMES_DIR / "processed.tsv").exists() else set()
    paths = [f for f in (l[3:].strip() for l in sh("git status --porcelain --untracked-files=all -- symbols/db").stdout.splitlines())
             if f.endswith(".yaml") and Path(f).stem in done]
    if not paths:
        return
    mf = NAMES_DIR / "msg.txt"
    mf.write_text(f"symbols/db: {len(paths)} data-label entries from tools/name_data.py (Claude Haiku proposals with "
                  f"evidence and a grep repro; probable ones are queued for renaming, hypotheses get comments only)"
                  f"\n\n{ATTRIBUTION}")
    sh(["git", "add", "--"] + paths)
    r = sh(["git", "commit", "-q", "-F", str(mf), "--"] + paths, 3600)
    if r.returncode:
        raise Stop("committing the new symbols/db entries failed:\n" + (r.stdout + r.stderr)[-1500:])
    say("names: committed", len(paths), "new entries")


def rewrite_results(new: dict[str, str]) -> None:
    """Every stored result names the new symbols: its C (the attempt files install reads) and result.json, with the
    A_OLD/L_OLD constants, the call_OLD wrappers and their call_OLD_result types included."""
    word = re.compile(r"\b(call_|[AL]_)?(" + "|".join(re.escape(o) for o in sorted(new, key=len, reverse=True))
                      + r")(_result)?\b")
    for f in [*OUT.glob("*/result.json"), *OUT.glob("*/*.attempt*.c"),
              *OUT.glob("_idiomatic/*/result.json"), *OUT.glob("_idiomatic/*/*.attempt*.c")]:
        text = f.read_text()
        # a function whose own name looks like a wrapper's (call_sub_3005EBA) keeps it
        changed = word.sub(lambda m: m[0] if m[1] and (ROOT / "symbols/db" / f"{m[0]}.yaml").exists()
                           else (m[1] or "") + new[m[2]] + (m[3] or ""), text)
        if changed != text:
            f.write_text(changed)


def after_renames(applied: list[tuple[str, str]]) -> None:
    """What renames in bn6f leave to do here: results follow the names; golden and the symbol export re-recorded."""
    for o, n in applied:   # a function's results follow its name (install looks results up by name)
        if (OUT / o).is_dir() and not (OUT / n).exists():
            (OUT / o).rename(OUT / n)
        if (OUT / "_idiomatic" / o).is_dir() and not (OUT / "_idiomatic" / n).exists():
            (OUT / "_idiomatic" / o).rename(OUT / "_idiomatic" / n)
    if applied:
        rewrite_results(dict(applied))
    if not applied:
        return
    # the suite stage sends only cport/src/game; the renames also changed bn6f and the other paths rename_symbol.py
    # edits. The spare's build.sh starts with `git submodule update --init bn6f`, which checks out the commit the
    # spare's index records: push bn6f's new commit there, record it in that index and check it out
    sha = sh("git -C bn6f rev-parse HEAD").stdout.strip()
    r = sh(f"git -C bn6f push -f {SPARE}:recomp/bn6f HEAD:refs/heads/claude-sync", 1800)
    if r.returncode:
        raise Stop("pushing bn6f to the spare failed after the renames: " + r.stderr[-300:])
    r = ssh(f"cd ~/recomp && git update-index --cacheinfo 160000,{sha},bn6f && git -C bn6f checkout -q -f {sha} "
            f"&& rm -f bn6f/*.o && git -C bn6f rev-parse HEAD", 600)   # bn6f's make does not see included .s files change
    if sha not in r.stdout:
        raise Stop("checking out bn6f on the spare failed after the renames: " + (r.stdout + r.stderr)[-300:])
    for d in ("cport/src/gba/", "cport/src/runtime/", "cport/host/", "tools/lifter/", "tools/abi/", "symbols/"):
        r = sh(f"rsync -a --exclude=.git --exclude=__pycache__ {d} {SPARE}:recomp/{d}", 1800)
        if r.returncode:
            raise Stop(f"rsync of {d} to the spare failed after the renames: {r.stderr[-300:]}")
    for cmd in ("python3 tools/lifter/golden.py update", "python3 tools/sym/export_imported_symbols.py"):
        r = sh(cmd, 3600)
        if r.returncode:
            raise Stop(f"{cmd} failed after the renames:\n" + (r.stdout + r.stderr)[-800:])
    paths = [f for f in ("tools/lifter/golden/manifest.tsv", "tools/lifter/golden/overrides.txt",
                         "symbols/imported_symbols.tsv") if sh(["git", "diff", "--quiet", "--", f]).returncode]
    if paths:
        mf = NAMES_DIR / "msg.txt"
        mf.write_text(f"tools/lifter/golden and symbols/imported_symbols.tsv: re-recorded for bn6f after {len(applied)} "
                      f"renames ({st_last_record()})\n\n{ATTRIBUTION}")
        r = sh(["git", "commit", "-q", "-F", str(mf), "--"] + paths, 3600)
        if r.returncode:
            raise Stop("the golden/export commit failed:\n" + (r.stdout + r.stderr)[-1500:])


def st_last_record() -> str:
    return sh("git -C bn6f log -1 --format=%h").stdout.strip()


# ── mechanical steps: reuse of earlier results, candidates prepared in parallel ───────────────────────────

@dataclasses.dataclass
class Cand:
    """One candidate of a mechanical step: its parts, their text before the pass, the store of its results, and a
    function that rewrites and tests it (writes new_part.c and result.json for every part) and says if it passed."""
    parts: list[str]
    olds: list[str]
    store: Path
    run: Callable[[], bool]

    def reusable(self) -> bool:
        """Every part has a passed, not installed result made from the part's current text."""
        import struct_pass
        for part, old in zip(self.parts, self.olds):
            f = self.store / part / "result.json"
            try:
                r = json.loads(f.read_text())
            except (OSError, ValueError):
                return False
            if not (r.get("passed") and not r.get("installed") and not r.get("taken_out")
                    and r.get("input_hash") == struct_pass.input_hash(old) and (self.store / part / "new_part.c").exists()):
                return False
        return True


def simple_cand(mod: Any, x: Any) -> Cand:
    """A candidate that is one part, for a pass module with stub(name) and prepare([name]) (x: its Plan)."""
    def run() -> bool:
        mod.stub(x.part)
        return bool(mod.prepare([x.part]).get(x.part, {}).get("passed"))
    return Cand([x.part], [x.old], mod.OUT, run)


_JOBS: list[Cand] = []


def _run_job(i: int) -> bool:
    return _JOBS[i].run()


def plan_workers(a: Any) -> int:
    n = getattr(a, "plan_workers", 0)
    return n if n > 0 else max(1, (os.cpu_count() or 4) - 2)


def prepare_all(cands: list[Cand], workers: int, reuse: bool = True) -> list[bool]:
    """Whether each candidate passed: a reusable result counts without a test; the others are prepared in
    WORKERS forked processes (each test works in its own temp dir)."""
    ok: list[bool | None] = [True if reuse and c.reusable() else None for c in cands]
    todo = [i for i, v in enumerate(ok) if v is None]
    if workers > 1 and len(todo) > 1:
        import claude_convert as cc
        if not cc._LIFTED:
            cc.index_sources()
            cc.farm._units()
        import concurrent.futures as cf
        import multiprocessing
        _JOBS[:] = cands
        with cf.ProcessPoolExecutor(min(workers, len(todo)), mp_context=multiprocessing.get_context("fork")) as ex:
            for i, v in zip(todo, ex.map(_run_job, todo)):
                ok[i] = v
    else:
        for i in todo:
            ok[i] = cands[i].run()
    return [bool(v) for v in ok]


def pick_ranked(cands: Iterable[Cand], usable: Callable[[Cand], bool], take: Callable[[Cand], None],
                full: Callable[[], bool], workers: int, reuse: bool = True, label: str = "") -> None:
    """Walk CANDS in rank order and TAKE the passing ones until FULL. Candidates are prepared a chunk at a time
    (in parallel), but taken in rank order, so the picks are those of a one-by-one walk."""
    it = iter(cands)
    size = max(1, workers) * 2
    done = False
    while not done and not full():
        chunk: list[Cand] = []
        new = 0
        for c in it:
            if not usable(c):
                continue
            chunk.append(c)
            new += 0 if reuse and c.reusable() else 1
            if new >= size:
                break
        else:
            done = True
        if not chunk:
            break
        for c, passed in zip(chunk, prepare_all(chunk, workers, reuse)):
            if full():
                break
            if not usable(c):
                continue
            if passed:
                take(c)
            else:
                say(label, " ".join(c.parts), "failed farm.py's test on the rewritten text: skipped")


# ── one batch ─────────────────────────────────────────────────────────────────────────────────────────────

def plan(a: Any, st: dict[str, Any]) -> dict[str, Any]:
    """Choose the batch's functions (new picks are converted later; stock and named ones may already be)."""
    s, w, ladder = (0, 0, a.models) if PLAN_ONLY else wait_quota(a)
    global LADDER
    a.ladder = LADDER = ladder
    if getattr(a, "schedule", False):
        schedule(a)
    p: dict[str, Any] = {"N": st["next_batch"], "quota_before": f"{s}% / {w}%", "ladder": ladder, "names": [], "retype_n": 0, "new_n": 0,
                         "convert_retype": [], "convert_new": [], "convert_idiomatic": [], "parts": []}
    if a.names or a.names_file:
        names = list(a.names)
        if a.names_file:
            names += [l.split()[0] for l in Path(a.names_file).read_text().splitlines() if l.strip() and not l.startswith("#")]
        names = reuse(names)
        p["convert_new"] = [n for n in names if not (OUT / n / "result.json").exists()]
        p["names"] = names
        p["parts"].append(f"{len(names)} named functions")
    if a.stock:
        stock = []
        refused_n = gone_n = 0
        import claude_convert
        claude_convert.register_parts.cache_clear()   # the tree has changed since the last batch
        reg = claude_convert.register_parts()
        for pth in sorted(OUT.glob("*/result.json")):
            r = json.loads(pth.read_text())
            if r.get("passed") and not r.get("installed") and r["name"] not in p["names"]:
                if still_refused(r):
                    refused_n += 1
                    continue
                if r.get("retype") and r["name"] not in reg:   # typed since by another step: nothing to replace
                    gone_n += 1
                    continue
                stock.append(r["name"])
        # new functions first (they are what the progress table counts), retype after
        stock.sort(key=lambda n: (bool(res(n).get("retype")), n))
        take = stock[:a.stock]
        p["names"] += take
        p["parts"].append(f"{len(take)} earlier results ({refused_n} skipped: install refused, files unchanged; {gone_n} retypes of parts no longer in register form)")
    if a.retype:
        rows = pick(["--retype", "--limit", str(a.retype), "--max-bytes", str(a.max_bytes)], a.blocked)
        p["convert_retype"] = [n for n, _, _ in rows]
        p["names"] += p["convert_retype"]
        p["parts"].append(f"retype {len(rows)}")
    if getattr(a, "idiomatic", 0) and getattr(a, "idiomatic_names", None):
        done = {n for n in (x.parent.name for x in (OUT / "_idiomatic").glob("*/result.json"))
                if json.loads((OUT / "_idiomatic" / n / "result.json").read_text()).get("installed")}
        wanted = [l.split()[0] for l in Path(a.idiomatic_names).read_text().splitlines() if l.strip() and not l.startswith("#")]
        wanted = [n for n in wanted if n not in done and n not in p["names"] and not idiom_failed(n)]
        import north_star
        blocked_ptr = {n: f for n in wanted if (f := north_star.ptr_field_blockers(n))}     # only G() through u32 pointer fields left
        north_star.note_ptr_blocked(blocked_ptr, set(wanted))
        if blocked_ptr:
            say(f"idiomatic: {len(blocked_ptr)} named parts wait for a typed pointer field, not rewritten "
                f"(build-claude-convert/_idiomatic/blocked-ptr-fields.tsv)")
        wanted = [n for n in wanted if n not in blocked_ptr][:a.idiomatic]
        p["convert_idiomatic"] = wanted
        IDIOM.update(wanted)
        p["names"] += wanted
        p["parts"].append(f"idiomatic {len(wanted)} named (unwrap blockers)")
    elif getattr(a, "idiomatic", 0):
        rows = [r for r in pick(["--idiomatic", "--limit", str(a.idiomatic), "--max-bytes", str(a.max_bytes),
                         "--order", a.order], a.blocked)
                if r[0] not in p["names"]]
        p["convert_idiomatic"] = [n for n, _, _ in rows]
        IDIOM.update(p["convert_idiomatic"])
        p["names"] += p["convert_idiomatic"]
        p["parts"].append(f"idiomatic {len(rows)}")
    if getattr(a, "unwrap", 0):
        import unwrap
        skip = {pth.parent.name for pth in (OUT / "_unwrap").glob("*/result.json")
                if json.loads(pth.read_text()).get("taken_out")}
        rows = [x for x in unwrap.ranked() if x.part not in skip and x.part not in p["names"]][:a.unwrap]
        for x in rows:
            unwrap.stub(x.part)
        p["convert_unwrap"] = [x.part for x in rows]
        UNWRAP.update(p["convert_unwrap"])
        p["names"] += p["convert_unwrap"]
        p["parts"].append(f"unwrap {len(rows)} parts ({sum(len(x.unwrap) for x in rows)} wrappers, "
                          f"{sum(1 for x in rows if not x.left)} end with no GUEST_CALL)")
    if getattr(a, "ptr_pass", 0):
        import ptr_pass
        skip = set()
        for pth in (OUT / "_ptrs").glob("*/result.json"):
            r = json.loads(pth.read_text())
            if r.get("taken_out") or r.get("installed") or (r.get("report") and not r.get("passed")):
                skip.add(pth.parent.name)       # taken out, installed, or its rewrite failed farm.py's test
        picked, sizes = [], {}

        def ptr_cand(g: list) -> Cand:
            def run(g: list = g) -> bool:
                for x in g:
                    ptr_pass.stub(x.part)
                done = ptr_pass.prepare([x.part for x in g])
                return all(done.get(x.part, {}).get("passed") for x in g)
            return Cand([x.part for x in g], [x.old for x in g], ptr_pass.OUT, run)

        # a group (the parts of the fields that share a part) is all or nothing: one failed part drops the group
        pick_ranked((ptr_cand(g) for g in ptr_pass.ranked()),
                    lambda c: not set(c.parts) & (skip | set(p["names"])),
                    lambda c: picked.extend(c.parts), lambda: len(picked) >= a.ptr_pass,
                    plan_workers(a), not getattr(a, "no_reuse", False), "ptr-pass")
        p["convert_ptrs"] = picked
        PTRS.update(picked)
        p["names"] += picked
        p["parts"].append(f"ptr-pass {len(picked)} parts ({sum(sum(sres('_ptrs', n)['converted'].values()) for n in picked)} edits)")
    if getattr(a, "structs", 0):
        import struct_pass
        skip = set()
        for pth in (OUT / "_structs").glob("*/result.json"):
            r = json.loads(pth.read_text())
            if r.get("taken_out") or r.get("installed") or (r.get("report") and not r.get("passed")):
                skip.add(pth.parent.name)       # taken out, installed, or its rewrite failed farm.py's test
        picked: list[str] = []
        pick_ranked((simple_cand(struct_pass, x) for x in struct_pass.ranked()),
                    lambda c: c.parts[0] not in skip and c.parts[0] not in p["names"],
                    lambda c: picked.append(c.parts[0]), lambda: len(picked) >= a.structs,
                    plan_workers(a), not getattr(a, "no_reuse", False), "structs")
        p["convert_structs"] = picked
        STRUCTS.update(picked)
        p["names"] += picked
        p["parts"].append(f"structs {len(picked)} parts ({sum(sum(sres('_structs', n)['converted'].values()) for n in picked)} accesses converted, "
                          f"{sum(sum(sres('_structs', n)['left'].values()) for n in picked)} left)")
    if getattr(a, "struct_sig", 0):
        import struct_sig
        skip = set()
        for pth in (OUT / "_structsig").glob("*/result.json"):
            r = json.loads(pth.read_text())
            if r.get("taken_out") or r.get("installed") or (r.get("report") and not r.get("passed")):
                skip.add(pth.parent.name)       # taken out, installed, or failed farm.py's test
        picked, functions = [], 0
        sizes: dict[tuple[str, ...], int] = {}

        def sig_cand(g: dict) -> Cand:
            def run(g: dict = g) -> bool:
                struct_sig.stub(g)
                return bool(struct_sig.prepare(g, g["tree"]))
            sizes[tuple(g["parts"])] = len(g["ops"])
            return Cand(list(g["parts"]), [g["tree"].old[o] for o in g["parts"]], struct_sig.OUT, run)

        def sig_take(c: Cand) -> None:
            nonlocal functions
            picked.extend(c.parts)
            functions += sizes[tuple(c.parts)]

        pick_ranked((sig_cand(g) for g in struct_sig.ranked()),
                    lambda c: not set(c.parts) & (skip | set(p["names"])) and functions + sizes[tuple(c.parts)] <= a.struct_sig + 10,
                    sig_take, lambda: functions >= a.struct_sig, plan_workers(a), not getattr(a, "no_reuse", False), "struct-sig")
        p["convert_sigs"] = picked
        SIGS.update(picked)
        p["names"] += picked
        p["parts"].append(f"struct-sig {functions} functions in {len(picked)} parts")
    if getattr(a, "casts", 0):
        import cast_pass
        skip = set()
        for pth in (OUT / "_casts").glob("*/result.json"):
            r = json.loads(pth.read_text())
            if r.get("taken_out") or r.get("installed") or (r.get("report") and not r.get("passed")):
                skip.add(pth.parent.name)       # taken out, installed, or its rewrite failed farm.py's test
        picked = []
        # one step per part per batch: rfile() finds a result by the step sets
        pick_ranked((simple_cand(cast_pass, x) for x in cast_pass.ranked()),
                    lambda c: not (c.parts[0] in skip or c.parts[0] in p["names"] or c.parts[0] in IDIOM | UNWRAP | STRUCTS | SIGS),
                    lambda c: picked.append(c.parts[0]), lambda: len(picked) >= a.casts,
                    plan_workers(a), not getattr(a, "no_reuse", False), "casts")
        p["convert_casts"] = picked
        CASTS.update(picked)
        p["names"] += picked
        p["parts"].append(f"casts {len(picked)} parts ({sum(sum(json.loads((OUT / "_casts" / n / "result.json").read_text())['converted'].values()) for n in picked)} edits)")
    if getattr(a, "constants", 0):
        import constants_pass
        skip = set()
        for pth in (OUT / "_constants").glob("*/result.json"):
            r = json.loads(pth.read_text())
            if r.get("taken_out") or r.get("installed") or (r.get("report") and not r.get("passed")):
                skip.add(pth.parent.name)       # taken out, installed, or its rewrite failed farm.py's test
        picked = []
        # one step per part per batch: rfile() finds a result by the step sets
        pick_ranked((simple_cand(constants_pass, x) for x in constants_pass.ranked()),
                    lambda c: not (c.parts[0] in skip or c.parts[0] in p["names"] or c.parts[0] in IDIOM | UNWRAP | STRUCTS | SIGS | CASTS | PTRS),
                    lambda c: picked.append(c.parts[0]), lambda: len(picked) >= a.constants,
                    plan_workers(a), not getattr(a, "no_reuse", False), "constants")
        p["convert_constants"] = picked
        CONSTS.update(picked)
        p["names"] += picked
        p["parts"].append(f"constants {len(picked)} parts ({sum(sum(json.loads((OUT / "_constants" / n / "result.json").read_text())['converted'].values()) for n in picked)} literals named)")
    if a.new:
        sources = [x for x in (a.source or "auto").split(",") if x]
        rows = []
        if sources == ["auto"]:
            every = pick(["--max-bytes", str(a.max_bytes), "--order", a.order], a.blocked)
            if a.order == "unlock":      # pick's order is the unlock order: take it as it is
                rows = [(n, src) for n, _, src in every[:a.new]]
            else:
                by: dict[str, list[str]] = {}
                for n, _, src in every:
                    by.setdefault(src, []).append(n)
                for src, ns in sorted(by.items(), key=lambda kv: -len(kv[1])):
                    if len(rows) >= a.new:
                        break
                    rows += [(n, src) for n in ns[:a.new - len(rows)]]
        else:
            for src in sources:
                rows += [(n, src) for n, _, _ in pick(["--source", src, "--max-bytes", str(a.max_bytes),
                                                        "--order", a.order, "--limit", str(a.new - len(rows))], a.blocked)]
                if len(rows) >= a.new:
                    break
        retry = retry_on_codex(a, a.new - len(rows), {n for n, _ in rows}) if len(rows) < a.new else []
        p["convert_new"] += [n for n, _ in rows] + [n for n, _ in retry]
        p["names"] += [n for n, _ in rows] + [n for n, _ in retry]
        p["parts"].append("new " + ", ".join(f"{s} {sum(1 for _, x in rows if x == s)}" for s in dict.fromkeys(x for _, x in rows))
                          + (f"; retried on {LADDER.split(',')[0]} {len(retry)} (failed before on other rungs)" if retry else ""))
    p["names"] = list(dict.fromkeys(p["names"]))
    p["retype_n"] = len(p["convert_retype"])
    p["new_n"] = len(p["convert_new"]) or sum(1 for n in p["names"] if n not in IDIOM | UNWRAP | STRUCTS | SIGS | CASTS | CONSTS | PTRS and rfile(n).exists() and not res(n).get("retype"))
    p["desc"] = "; ".join(p["parts"]) or "nothing picked"
    return p


def schedule(a: Any) -> None:
    """--schedule (tools/scheduler.py): the model tokens that --new, --retype and --idiomatic would spend go to the
    tasks with the most C levels per token instead of those fixed counts. The counts are set for this batch from the
    plan (the flags stay the budget), the idiomatic parts are named (no part a hard blocker holds is sent to a model),
    and an earlier failure the plan retries (its code changed since, nothing hard blocks it now) has its result set
    aside as result.retry-<time>.json so the rewrite runs again."""
    import scheduler
    if not hasattr(a, "sched_base"):
        a.sched_base = (a.new, a.retype, a.idiomatic)
    new, retype, idiomatic = a.sched_base
    sp = scheduler.batch_plan(new, retype, idiomatic, a.max_bytes, a.order)
    for n in ([] if PLAN_ONLY else sp["retry"]):
        f = OUT / "_idiomatic" / n / "result.json"
        if f.exists():
            f.rename(f.with_name(f"result.retry-{time.strftime('%Y%m%d-%H%M%S')}.json"))
    names = scheduler.SCHED / "idiomatic.names"
    names.write_text("".join(f"{n}\n" for n in sp["idiomatic"]))
    # new conversions and retypes rank above every idiomatic rewrite (more C levels per token), so the plan gives them
    # their whole pools: --new and --retype keep their counts (and --new still fills from retry_on_codex when the open
    # pool is short); the plan decides which idiomatic parts get the rest and how many
    a.idiomatic = len(sp["idiomatic"])
    a.idiomatic_names = str(names) if sp["idiomatic"] else None
    say(f"schedule: budget {sp['budget'] / 1e6:.2f}M tokens -> new {sp['new']} open, retype {sp['retype']}, idiomatic "
        f"{len(sp['idiomatic'])} ({len(sp['retry'])} retries, kinds {sp['kinds']}); pools {sp['pools']}; idiomatic skipped {sp['skipped']}; "
        f"predicted {sp['predicted_levels']:.0f} C levels")


def retry_on_codex(a: Any, want: int, taken: set[str]) -> list[tuple[str, str]]:
    """When the new pool is short (executed, captured, never tried: tools/claude_convert.py candidates) and the
    batch's ladder starts with a Codex or OpenCode rung: up to WANT functions that failed on every rung tried so far
    but never on this one. Their old result moves to result.prev-N.json, so convert() runs them again with the full ladder.
    Without a Codex rung nothing is retried: the Claude rungs already failed them."""
    rung = LADDER.split(",")[0] if LADDER else ""
    if want <= 0 or not rung.startswith(SUBSCRIPTION_PREFIXES) or PLAN_ONLY:
        return []
    out = []
    for n, _, src in pick(["--max-bytes", str(a.max_bytes), "--order", a.order, "--retry-failed"], a.blocked):
        if len(out) >= want:
            break
        f = OUT / n / "result.json"
        if n in taken or not f.exists():
            continue
        r = json.loads(f.read_text())
        if r.get("passed") or r.get("skipped") or any(x.get("model") == rung for x in r.get("attempts", [])):
            continue
        k = 1
        while (f.parent / f"result.prev-{k}.json").exists():
            k += 1
        f.rename(f.parent / f"result.prev-{k}.json")
        out.append((n, src))
    return out


def one_batch(a: Any, st: dict[str, Any]) -> bool:
    """Run one batch; False when there was nothing to do."""
    if st["pending"] is None:
        dirty = sh(f"git status --porcelain -- {GAME}").stdout.strip()
        if dirty:
            raise Stop("cport/src/game has uncommitted changes; commit or restore them first:\n" + dirty[:500])
        apply_renames()
        reconcile()
        p = plan(a, st)
        if not p["names"]:
            say("nothing to do")
            return False
        st["pending"] = p
        save_state(st)
    p = st["pending"]
    IDIOM.clear()
    IDIOM.update(p.get("convert_idiomatic", []))
    UNWRAP.clear()
    UNWRAP.update(p.get("convert_unwrap", []))
    STRUCTS.clear()
    STRUCTS.update(p.get("convert_structs", []))
    SIGS.clear()
    SIGS.update(p.get("convert_sigs", []))
    CASTS.clear()
    CASTS.update(p.get("convert_casts", []))
    PTRS.clear()
    PTRS.update(p.get("convert_ptrs", []))
    for v in FLIPS.values():
        v.clear()
    CONSTS.clear()
    CONSTS.update(p.get("convert_constants", []))
    say(f"batch {p['N']}: {p['desc']} ({len(p['names'])} functions)")
    blocked = a.blocked
    if not p.get("converted"):
        convert(p["convert_retype"], True, a)
        convert(p.get("convert_idiomatic", []), False, a)
        convert([n for n in p["names"] if n not in p["convert_retype"] and n not in IDIOM | UNWRAP | STRUCTS | SIGS | CASTS | CONSTS | PTRS and not rfile(n).exists()], False, a)
        p["names"] = [n for n in p["names"] if rfile(n).exists()]
        p["converted"] = True
        save_state(st)
    batch = [n for n in p["names"] if res(n).get("winner") and not res(n).get("taken_out", None) or res(n).get("installed")]
    if not p.get("prefiltered"):
        stock = [n for n in batch if res(n)["passed"] and not res(n)["installed"] and n not in p["convert_retype"]
                 and n not in p["convert_new"] and n not in IDIOM | UNWRAP | STRUCTS | SIGS | CASTS | CONSTS | PTRS]
        keep = set(preserves_prefilter(stock)) | (set(batch) - set(stock))
        batch = [n for n in batch if n in keep]
        p["prefiltered"] = True
        p["batch"] = batch
        save_state(st)
    batch = p["batch"]
    install(batch, blocked)
    n_inst = sum(1 for n in batch if res(n)["installed"])
    say("installed", n_inst, "of", len(batch))
    if n_inst == 0:
        say("nothing installed: no suite, no commit")
    else:
        settle(batch, blocked)
        for attempt in range(8):
            ok, failed, tag = run_suite(st, "cc", blocked)
            if ok:
                break
            if not ok:
                culprits = part_bisect(batch, failed)
                if not culprits:
                    one = bisect(st, batch, failed, blocked)
                    culprits = [one] if one else []
                say("culprits", *culprits, "on", failed)
                if not culprits:
                    raise Stop("failing routes with nothing left to take out: " + ",".join(failed))
                take_out(culprits, {n: "hangs or differs on routes " + ",".join(failed) for n in culprits}, batch, blocked)
                settle(batch, blocked)
        else:
            raise Stop("the batch did not pass in 8 full suites")
        if sum(1 for n in batch if res(n)["installed"]):
            commit(st, p, tag, blocked)
            name_converted([n for n in batch if res(n)["installed"]])
    st["next_batch"] = p["N"] + 1
    st["pending"] = None
    save_state(st)
    return True


def plan_only(a: Any) -> None:
    """Plan one batch and print it; no lock, log or state is written (the mechanical steps still write their own
    results under build-claude-convert/_structs etc., which is what a real plan does too)."""
    global PLAN_ONLY
    PLAN_ONLY = True
    t = time.time()
    p = plan(a, load_state())
    print(json.dumps({k: v for k, v in p.items() if k.startswith("convert_") or k == "parts"}, indent=1))
    print(f"planned in {time.time() - t:.0f} s")


def main(a: Any) -> None:
    if getattr(a, "plan_only", False):
        return plan_only(a)
    STATE_DIR.mkdir(parents=True, exist_ok=True)
    lock = open(STATE_DIR / "lock", "w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except OSError:
        raise SystemExit("another batch run holds build-claude-convert/_batch/lock")
    st = load_state()
    done = 0
    try:
        while done < a.batches or st["pending"] is not None:
            if st["pending"] is None and (STATE_DIR / "stop").exists():   # touch it to stop between batches
                (STATE_DIR / "stop").unlink()
                say("stop file: stopping between batches")
                break
            if not one_batch(a, st):
                break
            done += 1
    except Stop as e:
        say("STOP:", e)
        raise SystemExit(f"batch stopped: {e}")
    say(f"{done} batches done")
