#!/usr/bin/env python3
"""One text reply from a model, whichever backend runs it (docs/PROCESS.md §4, "Models").

A rung names one model setting:
  haiku | sonnet | opus | claude:MODEL        the Claude Code CLI (`claude -p`, no tools, no settings)
  codex:MODEL:EFFORT                          the Codex CLI (`codex exec`, read-only sandbox in an empty
                                              directory, no user config), e.g. codex:gpt-6-luna:low
  opencode:MODEL                              OpenCode Go (user, 2026-12-20): OpenAI-style chat completions at
                                              opencode.ai/zen/go/v1 (OPENCODE_API), key from ~/.opencodego_key2
                                              (OPENCODE_KEY_FILE), e.g. opencode:kimi-k3.1-pro
A ladder is a comma list of rungs, tried in order (tools/claude_convert.py --models).

  python3 tools/models.py usage               the subscriptions' meters (5-hour and weekly, percent used; OpenCode
                                              Go also monthly)
  python3 tools/models.py ask RUNG            one reply to the prompt on stdin (a smoke test)

Every reply carries the same usage record: model (the rung), input (uncached input tokens), cache_write,
cache_read, output (with reasoning tokens), cost_usd (the Claude CLI's figure, OpenCode's list cost; None for codex),
seconds. A rung whose subscription answers that its limit is spent raises RungOut (the caller moves on)."""
from __future__ import annotations

import dataclasses
import json
import os
import subprocess
import sys
import tempfile
import time
import urllib.error
import urllib.request
from pathlib import Path
from typing import Any

CLAUDE = os.environ.get("CLAUDE_BIN", str(Path.home() / ".local/bin/claude"))
CODEX = os.environ.get("CODEX_BIN", str(Path.home() / ".local/bin/codex"))
CLAUDE_MODELS = ("haiku", "sonnet", "opus")
# the model a rung name runs when the CLI's own alias is not the one wanted: the CLI's `sonnet` is still
# claude-sonnet-5-5 (2.1.349); user, 2026-12-21: use Sonnet 5.6. Logs and ladders keep the rung name.
CLAUDE_MODEL_IDS = {"sonnet": os.environ.get("ANTHROPIC_DEFAULT_SONNET_MODEL", "claude-sonnet-5-6")}
OPENCODE_ENABLED = False   # user, 2026-12-20: "disable opencode go" (after the pilot); the code stays for later
OPENCODE_KEY_FILE = os.environ.get("OPENCODE_KEY_FILE", str(Path.home() / ".opencodego_key2"))
# direct: the local pacer (pi-pacer@opencode, http://127.0.0.1:8792/v1) lets 2 calls through at a time, which held
# the 2026-12-20 pilot's glm-5.4 at about 10 minutes per function; the batch runs -j 8 (a 429 is RungOut)
OPENCODE_API = os.environ.get("OPENCODE_API", "https://opencode.ai/zen/go/v1")
OPENCODE_USAGE = "https://opencode.ai/zen/go/v1/usage"     # not in the docs (anomalyco/opencode#31084); answers since 2026-12-20
OPENCODE_MAX_TOKENS = int(os.environ.get("OPENCODE_MAX_TOKENS", "32000"))


class RungOut(RuntimeError):
    """The rung's subscription says its limit is spent (HTTP 429): try the next rung."""

# codex exec is an agent; the prompt asks for text only, and the sandbox (read-only, an empty directory) keeps
# any command it still runs harmless
CODEX_PREAMBLE = ("Answer in text only. Do not run commands, read files or use any tool: everything you need is "
                  "below.\n\n")


@dataclasses.dataclass
class Reply:
    text: str
    usage: dict[str, Any]
    seconds: float


@dataclasses.dataclass(frozen=True)
class Rung:
    backend: str            # claude | codex | opencode
    model: str
    effort: str | None      # codex reasoning effort

    def __str__(self) -> str:
        if self.backend == "codex":
            return f"codex:{self.model}:{self.effort}"
        return f"opencode:{self.model}" if self.backend == "opencode" else self.model


def parse(rung: str) -> Rung:
    """`haiku`, `claude:sonnet`, `codex:gpt-6-luna:low` or `opencode:glm-5.4`."""
    parts = rung.strip().split(":")
    if parts[0] == "codex":
        if len(parts) != 3 or not parts[1] or not parts[2]:
            raise ValueError(f"a codex rung is codex:MODEL:EFFORT, not {rung!r}")
        return Rung("codex", parts[1], parts[2])
    if parts[0] == "opencode":
        if len(parts) != 2 or not parts[1]:
            raise ValueError(f"an opencode rung is opencode:MODEL, not {rung!r}")
        if not OPENCODE_ENABLED:
            raise ValueError(f"{rung}: OpenCode Go is disabled (user, 2026-12-20); set OPENCODE_ENABLED = True to use it")
        return Rung("opencode", parts[1], None)
    if parts[0] == "claude" and len(parts) == 2:
        return Rung("claude", parts[1], None)
    if len(parts) == 1 and parts[0]:
        return Rung("claude", parts[0], None)
    raise ValueError(f"not a rung: {rung!r}")


def ladder(spec: str | tuple[str, ...] | list[str]) -> tuple[str, ...]:
    """A comma list (or sequence) of rungs, each checked, back as their canonical strings."""
    items = spec.split(",") if isinstance(spec, str) else list(spec)
    return tuple(str(parse(r)) for r in items if r.strip())


def ask(rung: str, system: str, prompt: str | list[str], timeout: int = 900) -> Reply:
    """PROMPT is one text, or a list of blocks sent in order (Claude: separate content blocks of one user message, so
    a later call that repeats the first blocks reads them from the prompt cache; the others join them)."""
    r = parse(rung)
    if r.backend != "claude" and not isinstance(prompt, str):
        prompt = "\n\n".join(prompt)
    return {"codex": ask_codex, "opencode": ask_opencode}.get(r.backend, ask_claude)(r, system, prompt, timeout)


# Claude Code's effort level per Claude model (`claude -p --effort`); a model not listed runs at the CLI's default.
# haiku medium (2026-12-21 pilot, docs/reviews/2026-12-experiments.md): the same passes on 12 conversions as the
# default with about a quarter fewer tokens per pass (low lost 2 of 10). CLAUDE_EFFORT_<MODEL>=level overrides.
CLAUDE_EFFORT: dict[str, str] = {"haiku": "medium"}
CLAUDE_EFFORT.update({m: os.environ[f"CLAUDE_EFFORT_{m.upper()}"] for m in CLAUDE_MODELS
                      if os.environ.get(f"CLAUDE_EFFORT_{m.upper()}")})


def ask_claude(r: Rung, system: str, prompt: str | list[str], timeout: int) -> Reply:
    """The system prompt is cached by the CLI (identical text across calls is read back at a tenth of the price);
    a list PROMPT goes in as stream-json content blocks, so a repeated leading block is a cache read too."""
    cmd = [CLAUDE, "-p", "--model", CLAUDE_MODEL_IDS.get(r.model, r.model), "--tools", "", "--disable-slash-commands", "--no-session-persistence",
           "--setting-sources", "", "--system-prompt", system]
    if r.model in CLAUDE_EFFORT:
        cmd += ["--effort", CLAUDE_EFFORT[r.model]]
    if isinstance(prompt, str):
        cmd += ["--output-format", "json"]
        stdin = prompt
    else:
        cmd += ["--input-format", "stream-json", "--output-format", "stream-json", "--verbose"]
        stdin = json.dumps({"type": "user", "message": {"role": "user", "content": [
            {"type": "text", "text": b} for b in prompt if b]}}) + "\n"
    started = time.monotonic()
    with tempfile.TemporaryDirectory() as cwd:   # outside the repo: no project instructions are read
        run = subprocess.run(cmd, input=stdin, capture_output=True, text=True, cwd=cwd, timeout=timeout)
    seconds = round(time.monotonic() - started, 1)
    data = None
    try:
        if isinstance(prompt, str):
            data = json.loads(run.stdout)
        else:
            for line in run.stdout.splitlines():
                try:
                    e = json.loads(line)
                except json.JSONDecodeError:
                    continue
                if e.get("type") == "result":
                    data = e
    except json.JSONDecodeError:
        pass
    if data is None:
        raise RuntimeError(f"claude -p gave no JSON (exit {run.returncode}): {(run.stderr or run.stdout)[:300]}")
    if data.get("is_error"):
        raise RuntimeError(f"claude -p error: {str(data.get('result'))[:300]}")
    u = data.get("usage", {})
    usage = {"model": str(r), "input": u.get("input_tokens", 0), "cache_write": u.get("cache_creation_input_tokens", 0),
             "cache_read": u.get("cache_read_input_tokens", 0), "output": u.get("output_tokens", 0),
             "cost_usd": data.get("total_cost_usd"), "seconds": seconds}
    return Reply(data.get("result", ""), usage, seconds)


def ask_codex(r: Rung, system: str, prompt: str, timeout: int) -> Reply:
    cmd = [CODEX, "exec", "--json", "--ephemeral", "--skip-git-repo-check", "--ignore-user-config", "--ignore-rules",
           "--sandbox", "read-only", "-m", r.model, "-c", f"model_reasoning_effort={r.effort}",
           "-c", 'approval_policy="never"', "-"]
    text = f"{CODEX_PREAMBLE}{system}\n\n---\n\n{prompt}"
    started = time.monotonic()
    with tempfile.TemporaryDirectory() as cwd:
        run = subprocess.run(cmd, input=text, capture_output=True, text=True, cwd=cwd, timeout=timeout)
    seconds = round(time.monotonic() - started, 1)
    answer, u, error = None, {}, None
    for line in run.stdout.splitlines():
        try:
            e = json.loads(line)
        except json.JSONDecodeError:
            continue
        item = e.get("item") or {}
        if e.get("type") == "item.completed" and item.get("type") == "agent_message":
            answer = item.get("text", "")           # the last agent message is the answer
        elif e.get("type") == "turn.completed":
            u = e.get("usage") or {}
        elif e.get("type") in ("error", "turn.failed"):
            error = json.dumps(e)[:300]
    if answer is None:
        raise RuntimeError(f"codex exec gave no answer (exit {run.returncode}): "
                           f"{error or (run.stderr or run.stdout)[-300:]}")
    cached = u.get("cached_input_tokens", 0)
    usage = {"model": str(r), "input": max(0, u.get("input_tokens", 0) - cached), "cache_write": 0,
             "cache_read": cached, "output": u.get("output_tokens", 0) + u.get("reasoning_output_tokens", 0),
             "cost_usd": None, "seconds": seconds}
    return Reply(answer, usage, seconds)


def opencode_key() -> str:
    return Path(OPENCODE_KEY_FILE).read_text().strip()


def _opencode_get(url: str, body: dict[str, Any] | None, timeout: int) -> dict[str, Any]:
    req = urllib.request.Request(url, data=json.dumps(body).encode() if body is not None else None,
                                 headers={"Content-Type": "application/json", "Authorization": "Bearer " + opencode_key(),
                                          "User-Agent": "recomp-models",
                                          # the upstream refuses a call without one (HTTP 400 MissingSessionID)
                                          "x-opencode-session": "recomp"})
    try:
        with urllib.request.urlopen(req, timeout=timeout) as r:
            return json.load(r)
    except urllib.error.HTTPError as e:
        text = e.read().decode(errors="replace")[:300]
        if e.code == 429:
            raise RungOut(f"opencode limit (HTTP 429): {text}")
        raise RuntimeError(f"opencode HTTP {e.code}: {text}")


def ask_opencode(r: Rung, system: str, prompt: str, timeout: int) -> Reply:
    body = {"model": r.model, "max_tokens": OPENCODE_MAX_TOKENS,
            "messages": [{"role": "system", "content": system}, {"role": "user", "content": prompt}]}
    started = time.monotonic()
    data = _opencode_get(f"{OPENCODE_API}/chat/completions", body, timeout)
    seconds = round(time.monotonic() - started, 1)
    if data.get("error"):
        raise RuntimeError(f"opencode error: {str(data['error'])[:300]}")
    choice = (data.get("choices") or [{}])[0]
    text = (choice.get("message") or {}).get("content") or ""
    u = data.get("usage") or {}
    cached = (u.get("prompt_tokens_details") or {}).get("cached_tokens", 0) or 0
    oc = u.get("opencode") or {}
    usage = {"model": str(r), "input": max(0, u.get("prompt_tokens", 0) - cached), "cache_write": 0,
             "cache_read": cached, "output": u.get("completion_tokens", 0),   # reasoning tokens are inside it
             "cost_usd": oc.get("list_cost", u.get("cost")), "seconds": seconds}
    return Reply(text, usage, seconds)


def opencode_usage(timeout: int = 30) -> dict[str, Any]:
    """OpenCode Go's meters: rolling (5-hour), weekly and monthly percent used and when each resets (unix seconds).
    Raises when the endpoint does not answer."""
    import datetime
    u = _opencode_get(OPENCODE_USAGE, None, timeout)["usage"]
    out: dict[str, Any] = {}
    for key, name in (("rolling", "five_hour"), ("weekly", "weekly"), ("monthly", "monthly")):
        m = u[key]
        out[name] = float(m["percent"])
        out[name + "_resets"] = datetime.datetime.fromisoformat(m["resetsAt"].replace("Z", "+00:00")).timestamp()
        out[name + "_status"] = m.get("status")
    return out


def month_start(reset: float) -> float:
    """The start of the monthly period that ends at RESET (unix seconds): one calendar month before it."""
    import datetime
    r = datetime.datetime.fromtimestamp(reset, datetime.timezone.utc)
    y, mo = (r.year, r.month - 1) if r.month > 1 else (r.year - 1, 12)
    import calendar
    return r.replace(year=y, month=mo, day=min(r.day, calendar.monthrange(y, mo)[1])).timestamp()


# Pacing (user, 2026-12-21: "try and hit the weekly quota as late in the timeframe as possible to make sure you
# don't hit 100% during the day while I'm also using it"): a meter may be used up to the elapsed share of its
# period, measured by the hour (not by whole days, which allowed a day's whole share at its first minute), minus
# PACE_RESERVE points kept for the user's own use; the line reaches 100 - PACE_RESERVE only at the reset.
PACE_RESERVE = float(os.environ.get("PACE_RESERVE", "2"))


# The holiday week (user, 2026-12-29: "Anthropic's 2x holiday usage promotion ends on Sunday, January 3, 2027, at 4:00
# PM PT (7:00 PM ET). Try to hit 95% of that week's usage by then"): the Claude week that ends on 2027-01-05 02:00 has
# its own line, from 0 at its start to HOLIDAY_CAP six hours before the promotion ends (work trails the line), and it
# stays there until the normal line is higher. Codex's week ends at another time and keeps the normal line.
HOLIDAY_WEEK = time.mktime((2027, 1, 5, 2, 0, 0, 0, 0, -1))      # when the meter's week ends
HOLIDAY_FULL = time.mktime((2027, 1, 3, 13, 0, 0, 0, 0, -1))
HOLIDAY_CAP = 95.0


def period_budget(reset: float, days: float, now: float | None = None) -> float:
    """Percent of a meter allowed by now when it is paced over its period of DAYS ending at RESET: the elapsed share
    of the period (hourly, continuous) minus PACE_RESERVE (weekly rule, user 2026-12-15; monthly, 2026-12-20; late
    and continuous, 2026-12-21)."""
    now = time.time() if now is None else now
    start = reset - days * 86400
    share = min(1.0, max(0.0, (now - start) / (days * 86400)))
    line = max(0.0, 100.0 * share - PACE_RESERVE)
    if days == 7 and abs(reset - HOLIDAY_WEEK) < 3600:
        line = max(line, HOLIDAY_CAP * min(1.0, max(0.0, (now - start) / (HOLIDAY_FULL - start))))
    return line


# The sprint (user, 2026-12-21: "after the 2:00 reset i think we should just use the quota as fast as possible and
# then slow back down to normal after we use the free reset"): Claude's holiday reset (Anthropic, one per account,
# applied by the user by 2026-12-25 02:59) clears the meters and keeps the reset times, so from the weekly reset of
# 12-22 02:00 (moved up to 12-21 16:40, and 2% left: user, 2026-12-21, "You can start burning. Leave only 2%
# weekly left") the weekly line is SPRINT_CAP, until the reset is seen (the meter falls by SPRINT_DROP points inside
# the same week) or the deadline passes; then period_budget() again. Codex keeps its own line.
SPRINT = (time.mktime((2026, 12, 21, 16, 40, 0, 0, 0, -1)), time.mktime((2026, 12, 25, 2, 59, 0, 0, 0, -1)))
SPRINT_CAP = 99.0          # the rest is for the user and for the message that asks for the reset
SPRINT_DROP = 10
SPRINT_STATE = Path(__file__).resolve().parent.parent / "build" / "claude-sprint.json"


def sprint_on(week_reset: float, weekly: float | None = None, now: float | None = None,
              state: Path = SPRINT_STATE) -> bool:
    """Is Claude's weekly pacing off now? WEEK_RESET is when the meter's week ends; WEEKLY, its percent, is recorded
    so that the free reset is noticed."""
    now = time.time() if now is None else now
    if not SPRINT[0] <= now < SPRINT[1] or week_reset < now:   # a meter of a week that is over
        return False
    try:
        seen = json.loads(state.read_text())
    except (OSError, ValueError):
        seen = {"max": 0, "reset_used": None}
    if abs(seen.get("week", week_reset) - week_reset) > 3600:   # the normal weekly reset is not the free one
        seen["max"] = 0
    seen["week"] = week_reset
    if weekly is not None and not seen["reset_used"]:
        if weekly <= seen["max"] - SPRINT_DROP:
            seen["reset_used"] = time.strftime("%Y-%m-%d %H:%M", time.localtime(now))
        seen["max"] = max(seen["max"], weekly)
        state.parent.mkdir(exist_ok=True)
        tmp = state.with_suffix(f".{os.getpid()}.tmp")
        tmp.write_text(json.dumps(seen))
        tmp.replace(state)
    return not seen["reset_used"]


# ── the meters ────────────────────────────────────────────────────────────────────────────────────────────

def codex_usage(timeout: int = 30) -> dict[str, Any]:
    """The Codex subscription's meters through its app server (account/rateLimits/read): five_hour and weekly
    percent used and when each resets (unix seconds). Raises when the app server does not answer."""
    msgs = [{"jsonrpc": "2.0", "id": 1, "method": "initialize", "params": {"clientInfo": {"name": "recomp-usage", "version": "1"}}},
            {"jsonrpc": "2.0", "method": "initialized"},
            {"jsonrpc": "2.0", "id": 2, "method": "account/rateLimits/read"}]
    proc = subprocess.Popen([CODEX, "app-server"], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                            stderr=subprocess.DEVNULL, text=True)
    assert proc.stdin and proc.stdout
    try:
        for m in msgs:
            proc.stdin.write(json.dumps(m) + "\n")
        proc.stdin.flush()
        deadline = time.monotonic() + timeout
        while time.monotonic() < deadline:
            line = proc.stdout.readline()
            if not line:
                break
            try:
                e = json.loads(line)
            except json.JSONDecodeError:
                continue
            if e.get("id") == 2:
                if "error" in e:
                    raise RuntimeError(f"codex rate limits: {e['error']}")
                rl = e["result"]["rateLimits"]
                return {"five_hour": rl["primary"]["usedPercent"], "five_hour_resets": rl["primary"]["resetsAt"],
                        "weekly": rl["secondary"]["usedPercent"], "weekly_resets": rl["secondary"]["resetsAt"],
                        "plan": rl.get("planType")}
        raise RuntimeError("codex app-server gave no rate limits")
    finally:
        proc.kill()
        proc.wait()


def main() -> None:
    if len(sys.argv) >= 2 and sys.argv[1] == "usage":
        c = codex_usage()
        print(f"codex: 5-hour {c['five_hour']}%, weekly {c['weekly']}% "
              f"(resets {time.strftime('%Y-%m-%d %H:%M', time.localtime(c['weekly_resets']))}; plan {c['plan']})")
        try:
            if not OPENCODE_ENABLED:
                raise RuntimeError("disabled (user, 2026-12-20)")
            o = opencode_usage()
            days = round((o["monthly_resets"] - month_start(o["monthly_resets"])) / 86400)
            fmt = lambda t: time.strftime("%Y-%m-%d %H:%M", time.localtime(t))
            print(f"opencode: 5-hour {o['five_hour']:g}%, weekly {o['weekly']:g}% (resets {fmt(o['weekly_resets'])}; "
                  f"budget {period_budget(o['weekly_resets'], 7):.0f}%), monthly {o['monthly']:g}% "
                  f"(resets {fmt(o['monthly_resets'])}; budget {period_budget(o['monthly_resets'], days):.0f}% of a "
                  f"{days}-day month)")
        except Exception as e:   # noqa: BLE001
            print(f"opencode: meter unreadable ({str(e)[:120]})")
        claude = Path(__file__).with_name("claude_usage.sh")
        if claude.exists():
            print("claude:", subprocess.run([str(claude)], capture_output=True, text=True, timeout=120).stdout.strip())
    elif len(sys.argv) == 3 and sys.argv[1] == "ask":
        reply = ask(sys.argv[2], "You are a helpful assistant.", sys.stdin.read())
        print(reply.text)
        print(json.dumps(reply.usage), file=sys.stderr)
    else:
        print(__doc__)
        sys.exit(2)


if __name__ == "__main__":
    main()
