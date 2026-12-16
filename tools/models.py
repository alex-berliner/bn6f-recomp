#!/usr/bin/env python3
"""One text reply from a model, whichever backend runs it (docs/PROCESS.md §4, "Models").

A rung names one model setting:
  haiku | sonnet | opus | claude:MODEL        the Claude Code CLI (`claude -p`, no tools, no settings)
  codex:MODEL:EFFORT                          the Codex CLI (`codex exec`, read-only sandbox in an empty
                                              directory, no user config), e.g. codex:gpt-6-luna:low
A ladder is a comma list of rungs, tried in order (tools/claude_convert.py --models).

  python3 tools/models.py usage               both subscriptions' meters (5-hour and weekly, percent used)
  python3 tools/models.py ask RUNG            one reply to the prompt on stdin (a smoke test)

Every reply carries the same usage record: model (the rung), input (uncached input tokens), cache_write,
cache_read, output (with reasoning tokens), cost_usd (the Claude CLI's figure; None for codex), seconds."""
from __future__ import annotations

import dataclasses
import json
import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from typing import Any

CLAUDE = os.environ.get("CLAUDE_BIN", str(Path.home() / ".local/bin/claude"))
CODEX = os.environ.get("CODEX_BIN", str(Path.home() / ".local/bin/codex"))
CLAUDE_MODELS = ("haiku", "sonnet", "opus")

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
    backend: str            # claude | codex
    model: str
    effort: str | None      # codex reasoning effort

    def __str__(self) -> str:
        return f"codex:{self.model}:{self.effort}" if self.backend == "codex" else self.model


def parse(rung: str) -> Rung:
    """`haiku`, `claude:sonnet` or `codex:gpt-6-luna:low`."""
    parts = rung.strip().split(":")
    if parts[0] == "codex":
        if len(parts) != 3 or not parts[1] or not parts[2]:
            raise ValueError(f"a codex rung is codex:MODEL:EFFORT, not {rung!r}")
        return Rung("codex", parts[1], parts[2])
    if parts[0] == "claude" and len(parts) == 2:
        return Rung("claude", parts[1], None)
    if len(parts) == 1 and parts[0]:
        return Rung("claude", parts[0], None)
    raise ValueError(f"not a rung: {rung!r}")


def ladder(spec: str | tuple[str, ...] | list[str]) -> tuple[str, ...]:
    """A comma list (or sequence) of rungs, each checked, back as their canonical strings."""
    items = spec.split(",") if isinstance(spec, str) else list(spec)
    return tuple(str(parse(r)) for r in items if r.strip())


def ask(rung: str, system: str, prompt: str, timeout: int = 900) -> Reply:
    r = parse(rung)
    return (ask_codex if r.backend == "codex" else ask_claude)(r, system, prompt, timeout)


def ask_claude(r: Rung, system: str, prompt: str, timeout: int) -> Reply:
    cmd = [CLAUDE, "-p", "--model", r.model, "--tools", "", "--disable-slash-commands", "--no-session-persistence",
           "--setting-sources", "", "--system-prompt", system, "--output-format", "json"]
    started = time.monotonic()
    with tempfile.TemporaryDirectory() as cwd:   # outside the repo: no project instructions are read
        run = subprocess.run(cmd, input=prompt, capture_output=True, text=True, cwd=cwd, timeout=timeout)
    seconds = round(time.monotonic() - started, 1)
    try:
        data = json.loads(run.stdout)
    except json.JSONDecodeError:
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
