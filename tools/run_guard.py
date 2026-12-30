#!/usr/bin/env python3
"""The guards around a model run that need no tree: when to stop it, and what came of it.

tools/model_tasks.py `run` uses them and prints report() at its end; `model_tasks.py report LOG` and `report STORE` print the same for an
earlier run, so that nobody has to read a log to know whether it paid.

The stop rule (stop_reason) looks at the parts a model worked on, in the order they finished (a part that passes or fails without a model
call says nothing about the model):

  after the first 20      stop when none passed, or a pass cost more than 80,000 tokens
  at 40, 60, 80 ...       the same question about the last 40; stop when the answer is bad twice in a row

One bad check later on is not enough. Replayed on 24 logs, it would have ended a run of 2026-12-30 at 100 of 204 parts; the 104 after
that gave 80 passes at 28k tokens each.
"""
from __future__ import annotations

import dataclasses
import json
import re
from collections import Counter
from collections.abc import Iterable, Sequence
from pathlib import Path
from typing import Any


@dataclasses.dataclass(frozen=True)
class Limits:
    first: int = 20             # parts before the first check
    every: int = 20             # parts between later checks
    window: int = 40            # the last parts a later check looks at
    tokens: int = 80_000        # per pass
    strikes: int = 2            # later checks in a row that have to be bad


@dataclasses.dataclass(frozen=True)
class Row:
    """One finished part."""
    name: str
    passed: bool
    tokens: int
    failure: str = ""
    callers: bool | None = None         # had direct typed callers; None: not recorded


def row_of(r: dict[str, Any]) -> Row:
    """Of a result record. A result taken out later (`why`) had passed: the attempts say so, and that is what the run paid for."""
    attempts = r.get("attempts") or []
    passed = bool(r.get("passed") or attempts and attempts[-1].get("passed"))
    return Row(r["name"], passed, r.get("tokens") or 0, "" if passed or not attempts else str(attempts[-1].get("failure") or "other"),
               r.get("has_callers"))


# "PASS round 1", and until 2026-12-30 "round 1" alone
LINE = re.compile(r"^(\w+) \([\w-]+\): (?:(PASS )?round \d+|FAIL (.*?))(?: \[(no )?callers\])?, (\d+) tokens", re.M)


def line_of(r: dict[str, Any], group: str) -> str:
    """The line `run` prints for a finished part."""
    row = row_of(r)
    callers = "" if row.callers is None else " [callers]" if row.callers else " [no callers]"
    text = f"{row.name} ({group}): " + (f"PASS round {len(r['attempts'])}" if row.passed else f"FAIL {row.failure}") + f"{callers}, {row.tokens} tokens"
    if (joint := r.get("joint")) and joint["breaks"]:
        text += "; passes alone, breaks " + "; ".join(b["text"] for b in joint["breaks"][:4])
    return text


def rows_of_log(text: str) -> list[Row]:
    return [Row(m[1], m[3] is None, int(m[5]), m[3] or "", None if "callers]" not in m[0] else not m[4]) for m in LINE.finditer(text)]


def rows_of(path: Path) -> list[Row]:
    """The finished parts of a run's log, or of a store by time."""
    if path.is_dir():
        records = [json.loads(f.read_text()) for f in path.glob("*/result.json")]
        return [row_of(r) for r in sorted(records, key=lambda r: r.get("time", "")) if r.get("attempts")]
    return rows_of_log(path.read_text(errors="replace"))


def cost(rows: Sequence[Row]) -> tuple[int, float]:
    """(passes, tokens per pass)"""
    n = sum(r.passed for r in rows)
    return n, sum(r.tokens for r in rows) / max(n, 1)


def bad(rows: Sequence[Row], limits: Limits) -> str:
    """Why these parts were not worth it, or nothing."""
    n, each = cost(rows)
    if not n:
        return f"none of {len(rows)} passed ({each / 1e3:.0f}k tokens)"
    return f"{n} of {len(rows)} passed at {each / 1e3:.0f}k tokens per pass (limit {limits.tokens / 1e3:.0f}k)" if each > limits.tokens else ""


def stop_reason(rows: Iterable[Row], limits: Limits = Limits()) -> str:
    """Why the run ends now, or nothing. ROWS: every finished part so far, in order."""
    paid = [r for r in rows if r.tokens]
    if len(paid) < limits.first:
        return ""
    if why := bad(paid[:limits.first], limits):
        return f"the first {limits.first} parts: {why}"
    strikes = 0
    for end in range(limits.first + limits.every, len(paid) + 1, limits.every):
        why = bad(paid[max(0, end - limits.window):end], limits)
        strikes = strikes + 1 if why else 0
        if strikes >= limits.strikes:
            return f"the last {limits.window} parts at {end}, {strikes} bad checks in a row: {why}"
    return ""


def report(rows: Sequence[Row], stopped: str = "") -> list[str]:
    """What came of a run, as lines."""
    def share(title: str, some: Sequence[Row]) -> str:
        n, each = cost(some)
        return f"{title}: {n} of {len(some)} passed" + (f" ({n / len(some):.0%})" if some else "") + f", {each / 1e3:.1f}k tokens per pass"

    out = [share("PASSED", rows) + f", {sum(r.tokens for r in rows) / 1e6:.2f}M tokens in all"]
    why = Counter(r.failure for r in rows if not r.passed)
    out.append(f"FAILED: {sum(why.values())}" + "".join(f"\n  {c:4} {w}" for w, c in why.most_common()))
    for title, value in (("  with direct typed callers", True), ("  without", False), ("  callers not recorded", None)):
        if some := [r for r in rows if r.callers is value]:
            out.append(share(title, some))
    out.append(f"STOPPED: {stopped}" if stopped else "STOPPED: no, it ran to its end")
    if not stopped and (rule := stop_reason(rows)):
        out.append(f"today's stop rule ends such a run: {rule}")
    return out


def stopped_in(text: str) -> str:
    """What a log says about its stop."""
    found = re.findall(r"^(?:STOPPED|stopped): (?!no, )(.*)", text, re.M)
    return found[-1] if found else ""
