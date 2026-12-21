#!/usr/bin/env python3
"""A full transcript of one idiomatic conversion, as the batch loop runs it, with the model's thinking.

The loop (tools/claude_convert.py convert) keeps the prompt, each attempt's code, the checker's report and the
usage, but not the model's thinking: `claude -p` hides it unless the setting showThinkingSummaries is on. This
replays a part through the same convert(), the same prompt, checker and ladder, with each call streamed
(stream-json, thinking summaries on), and writes:

  build-claude-convert/_audit/NAME/            the run's files (prompt.txt, MODEL.attemptN.c, MODEL.reportN.txt,
                                               result.json, usage.jsonl) and MODEL.roundN.stream.jsonl (the raw
                                               event stream of each call)
  build-claude-convert/_audit/NAME/transcript.md   everything in reading order

Nothing is installed and the loop's own results (build-claude-convert/_idiomatic) are not touched.

  python3 tools/audit_attempt.py NAME [NAME ...] [--models haiku,sonnet]
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parent / "convert")]
import claude_convert as cc  # noqa: E402
import farm  # noqa: E402
import models  # noqa: E402

AUDIT = cc.OUT / "_audit"
CALLS: list[dict] = []       # one per model call, in order: rung, round, events, thinking, text, usage


def ask_streamed(r: models.Rung, system: str, prompt: str, timeout: int) -> models.Reply:
    """models.ask_claude with the event stream kept and thinking summaries shown; the same flags otherwise."""
    cmd = [models.CLAUDE, "-p", "--model", r.model, "--tools", "", "--disable-slash-commands", "--no-session-persistence",
           "--setting-sources", "", "--settings", json.dumps({"showThinkingSummaries": True}),
           "--system-prompt", system, "--output-format", "stream-json", "--verbose"]
    started = time.monotonic()
    with tempfile.TemporaryDirectory() as cwd:
        run = subprocess.run(cmd, input=prompt, capture_output=True, text=True, cwd=cwd, timeout=timeout)
    seconds = round(time.monotonic() - started, 1)
    events = [json.loads(line) for line in run.stdout.splitlines() if line.startswith("{")]
    result = next((e for e in events if e.get("type") == "result"), None)
    if result is None or result.get("is_error"):
        raise RuntimeError(f"claude -p failed (exit {run.returncode}): {(run.stderr or run.stdout)[:300]}")
    blocks = [c for e in events if e.get("type") == "assistant" for c in e["message"].get("content", [])]
    u = result.get("usage", {})
    usage = {"model": str(r), "input": u.get("input_tokens", 0), "cache_write": u.get("cache_creation_input_tokens", 0),
             "cache_read": u.get("cache_read_input_tokens", 0), "output": u.get("output_tokens", 0),
             "cost_usd": result.get("total_cost_usd"), "seconds": seconds}
    CALLS.append({"rung": str(r), "events": events, "usage": usage,
                  "thinking": "\n\n".join(b.get("thinking", "") for b in blocks if b.get("type") == "thinking"),
                  "thinking_blocks": sum(b.get("type") == "thinking" for b in blocks),
                  "text": result.get("result", "")})
    return models.Reply(result.get("result", ""), usage, seconds)


def fence(text: str, lang: str = "") -> str:
    ticks = "````" if "```" in text else "```"
    return f"{ticks}{lang}\n{text.rstrip()}\n{ticks}"


def transcript(name: str, directory: Path, result: dict, current: str) -> str:
    first = (directory / "prompt.txt").read_text()
    out = [f"# Idiomatic conversion audit: {name}", "",
           f"Run {time.strftime('%Y-%m-%d %H:%M')} with `python3 tools/audit_attempt.py {name}`. Ladder: "
           f"{', '.join(result['ladder'])}; each rung gets a first prompt and one repair round (tools/claude_convert.py "
           "convert). Thinking is the CLI's thinking summary (showThinkingSummaries), not the raw chain of thought.", "",
           "## Outcome", "",
           f"- Passed: **{result['passed']}**" + (f", by {result['winner'][0]} in round {result['winner'][1]}" if result["winner"] else ""),
           f"- Calls: {len(result['attempts'])}; cost (API-equivalent) ${sum(a.get('cost_usd') or 0 for a in result['attempts']):.4f}; "
           f"tokens (no cache reads) {result['tokens']}", ""]
    out += ["| Call | Model | Round | Input | Cache write | Cache read | Output | Cost | Seconds | Passed | Failure |",
            "|---|---|---|---|---|---|---|---|---|---|---|"]
    for i, a in enumerate(result["attempts"], 1):
        out.append(f"| {i} | {a['model']} | {a['round']} | {a['input']} | {a['cache_write']} | {a['cache_read']} | {a['output']} | "
                   f"${a.get('cost_usd') or 0:.4f} | {a['seconds']} | {a['passed']} | {a['failure'] or '-'} |")
    out += ["", "## The part before the rewrite (as installed now)", "", fence(current, "c"), "",
            "## System prompt (claude_convert.system_prompt(), the same for every call of this mode)", "",
            fence(cc.system_prompt()), "",
            "## First prompt (sent as the user message of round 1)", "", fence(first), ""]
    for i, (a, call) in enumerate(zip(result["attempts"], CALLS), 1):
        m, n = a["model"], a["round"]
        out += [f"## Call {i}: {m}, round {n}", ""]
        if n == 2:
            sent = cc.repair_prompt(first, prev_report, prev_code)
            out += ["### Prompt sent", "", "The first prompt above, followed by this repair section:", "",
                    fence(sent[len(first):].lstrip("\n")), ""]
        out += [f"### Thinking ({call['thinking_blocks']} thinking block(s))", "",
                fence(call["thinking"]) if call["thinking"].strip() else "_No thinking text was returned for this call._", "",
                "### Reply (full text)", "", fence(call["text"], "markdown"), ""]
        code_file, report_file = directory / f"{m}.attempt{n}.c", directory / f"{m}.report{n}.txt"
        prev_code = code_file.read_text().rstrip("\n") if code_file.exists() else ""
        prev_report = report_file.read_text().rstrip("\n")
        out += [f"### Checker report ({'passed' if a['passed'] else 'failed: ' + str(a['failure'])})", "",
                "tools/claude_convert.py check(): farm.py's test against the captured calls, then the idiomatic check "
                "(tools/north_star.py) and the shared-constant check.", "", fence(prev_report), ""]
        (directory / f"{m}.round{n}.stream.jsonl").write_text("".join(json.dumps(e) + "\n" for e in call["events"]))
    if result["passed"]:
        w = result["winner"]
        out += ["## The passing code", "", fence((directory / f"{w[0]}.attempt{w[1]}.c").read_text(), "c"), ""]
    out += ["## Raw files", "", f"`{directory.relative_to(cc.ROOT)}/`: prompt.txt, the attempts, the reports, usage.jsonl and "
            "MODEL.roundN.stream.jsonl (every event of each call, as the CLI streamed it).", ""]
    return "\n".join(out)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="+")
    ap.add_argument("--models", default="haiku,sonnet")
    a = ap.parse_args()
    cc.IDIOMATIC = True
    cc.rdir = lambda name: AUDIT / name
    models.ask_claude = ask_streamed
    ladder = tuple(a.models.split(","))
    for name in a.names:
        CALLS.clear()
        directory = AUDIT / name
        if directory.exists():
            for f in directory.iterdir():
                f.unlink()
        _, part = cc.typed_file_parts()[name]
        result = cc.convert(name, ladder)
        result["ladder"] = list(ladder)
        (directory / "transcript.md").write_text(transcript(name, directory, result, part.text))
        print(f"{name}: passed {result['passed']} winner {result['winner']} calls {len(result['attempts'])} "
              f"-> {(directory / 'transcript.md').relative_to(cc.ROOT)}")


if __name__ == "__main__":
    main()
