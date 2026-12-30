#!/usr/bin/env python3
"""Watch a long job and end with a message when it gets nowhere. Start it beside the job, in the background; its end is the alarm.

  tools/watch.py --pid PID [--log FILE ...] [--model sonnet] [--hours 2] [--minutes 45]

It ends (exit 3) when
  - for HOURS nothing came of the work while quota was free: no stored result that passed, no install, no landing, in any work tree. Time in
    which the subscription of --model is at --stop percent of its 5-hour window, or over the pace of its week, does not count;
  - a --log has not changed for MINUTES although the process still lives.
It ends with exit 0 when the process has ended. Without --pid it watches until an alarm.
"""
from __future__ import annotations

import argparse
import dataclasses
import json
import sys
import time
from collections.abc import Iterable, Sequence
from pathlib import Path

import steps
import tree as trees

ROOT = Path(__file__).resolve().parent.parent


@dataclasses.dataclass
class Watch:
    """The decision, without the clock or the disk."""
    since: float                    # the last sign of progress, or of a spent quota, or the start
    hours: float = 2
    minutes: float = 45

    def look(self, now: float, progress: float, quota_free: bool, alive: bool, logs: dict[str, float]) -> tuple[int, str] | None:
        """(exit code, message) when the watch is over. PROGRESS and LOGS are times of the last change."""
        if not alive:
            return 0, "the job has ended"
        self.since = max(self.since, progress, now if not quota_free else 0)
        for name, at in logs.items():
            if now - at >= self.minutes * 60:
                return 3, f"ALARM: {name} has not changed for {(now - at) / 60:.0f} minutes, and the job still runs"
        if now - self.since >= self.hours * 3600:
            return 3, f"ALARM: no pass, install or landing for {(now - self.since) / 3600:.1f} hours while quota is free"
        return None


def started(pid: int) -> str:
    """When the process PID started, in the kernel's count ("" when it is gone or a zombie): another process with its number is not it."""
    try:
        fields = Path(f"/proc/{pid}/stat").read_text().rsplit(")", 1)[1].split()
    except (OSError, IndexError):
        return ""
    return "" if fields[0] == "Z" else fields[19]


def progress(places: Iterable[Path], after: float) -> float:
    """The last time after AFTER at which a result passed or something was installed in PLACES, or master moved (0: none)."""
    last = 0.0
    for t in places:
        mark = t / "build/model-tasks-installed.txt"
        if mark.exists() and mark.stat().st_size:
            last = max(last, mark.stat().st_mtime)
        for store in (t / "build-claude-convert").glob("*/"):
            for f in store.glob("*/result.json"):
                try:
                    at = f.stat().st_mtime
                    if at > max(last, after) and json.loads(f.read_text()).get("passed"):
                        last = at
                except (OSError, ValueError):          # being written, or a folder just moved
                    continue
    return last if last > after else 0.0


def landed(main: Path) -> float:
    return float(trees.git(main, "log", "-1", "--format=%ct", trees.MASTER))


def quota_free(model: str, stop: float) -> bool:
    """Below STOP percent of the window and under the pace of the week (tools/model_tasks.py session())."""
    import model_tasks
    try:
        return model_tasks.session(model) < stop
    except (SystemExit, Exception) as e:        # noqa: BLE001  an unread meter must not hide a job that stands still
        print(f"{time.strftime('%H:%M')} the meter cannot be read, taken as free: {str(e)[:150]}", flush=True)
        return True


def main(argv: Sequence[str] | None = None) -> int:
    steps.environment()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--pid", type=int)
    ap.add_argument("--log", type=Path, action="append", default=[])
    ap.add_argument("--model", default="sonnet")
    ap.add_argument("--stop", type=float, default=72, help="percent of the 5-hour window from which quota is not free (as in model_tasks.py run)")
    ap.add_argument("--hours", type=float, default=2)
    ap.add_argument("--minutes", type=float, default=45)
    ap.add_argument("--every", type=float, default=300, help="seconds between looks")
    a = ap.parse_args(argv)
    if missing := [str(f) for f in a.log if not f.exists()]:
        ap.error(f"no log {', '.join(missing)}")
    first = started(a.pid) if a.pid else "none"
    if not first:
        ap.error(f"no process {a.pid}")
    repo = trees.main_checkout(ROOT)
    w = Watch(time.time(), a.hours, a.minutes)
    while True:
        alive = not a.pid or started(a.pid) == first
        places = [p for p, is_git in trees.copies(repo).items() if is_git]
        done = w.look(time.time(), max(progress(places, w.since), landed(repo)), not alive or quota_free(a.model, a.stop), alive, {str(f): f.stat().st_mtime for f in a.log})
        if done:
            print(f"{time.strftime('%Y-%m-%d %H:%M')} {done[1]}", flush=True)
            return done[0]
        time.sleep(a.every)


if __name__ == "__main__":
    sys.exit(main())
