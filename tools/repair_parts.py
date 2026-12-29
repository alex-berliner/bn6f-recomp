#!/usr/bin/env python3
"""Repair installed typed parts that fail the function test as it is now.

  tools/repair_parts.py run NAME... | --names FILE [--models sonnet] [-j 4] [--rounds 3]
  tools/repair_parts.py apply [NAME...]          put the repaired parts into cport/src/game
  tools/repair_parts.py report

A stricter test (the filled-in calls of tools/synth_calls.py, 2026-12-22) finds bugs in parts that passed the one they
were installed with. Each such part goes to the model as it stands with the failing report, like a conversion's repair
round, and the reply must pass claude_convert.check(), keep every function other parts call, and stay idiomatic when the
part was (when only that fails after the last round, the correct code is taken all the same, and the record says so: the
idiomatic step can rewrite it again). A part that passes as it is needs nothing and is recorded so. Results: build-claude-convert/_repair/NAME."""
from __future__ import annotations

import argparse
import concurrent.futures as futures
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/convert"), str(ROOT / "tools/verify")]
import cformat  # noqa: E402
import claude_convert as cc  # noqa: E402
import farm  # noqa: E402
import layout  # noqa: E402

OUT = cc.OUT / "_repair"
TASK = """

This function is already converted: the code below is what is installed in the port, with its generated wrappers. It fails
the test. Find where it differs from the assembly and correct that, and change nothing else: keep its names, its helper
functions and its comments, except a comment that says the wrong thing. A wrapper that calls a typed function directly
stays so, whatever wrapper of that callee is listed above; use the register form (GUEST_CALL) only where the correction
needs a register or flag the typed function does not return. Reply with the whole corrected code.
"""


def parts() -> dict[str, tuple[str, layout.Part]]:
    files = layout.read_game(game_dir=str(cc.GAME))
    return {p.owner: (f, p) for f, t in files.items() if layout.PART.search(t) for p in layout.parts_of(f, t)[1]}


def body(text: str) -> str:
    return text.split("\n", 1)[1] if text.startswith("/* ──") else text


def repair(name: str, text: str, models: list[str], rounds: int) -> dict:
    import north_star
    import unwrap
    code = body(text)
    d = OUT / name
    d.mkdir(parents=True, exist_ok=True)
    (d / "old_part.c").write_text(text + "\n")
    idiom = north_star.idiomatic_text(code)[0]

    correct = ""            # passes the test, but is not idiomatic any more

    def test(new: str) -> tuple[bool, str]:
        nonlocal correct
        ok, report = cc.check(name, new)
        exports = unwrap.exports_of(name)
        before = unwrap.keeps_exports(body(text), exports)      # a namesake in another file: the installed part does not export it either
        if ok and (lost := [x for x in unwrap.keeps_exports(new, exports) if x not in before]):
            return False, "other parts call functions of this part directly; keep them as they are:\n" + "\n".join(f"- {x}" for x in lost)
        if ok and idiom and not (now := north_star.idiomatic_text(new))[0]:
            correct = new
            return False, "the part was idiomatic and is not any more:\n" + "\n".join(f"- {w}" for w in now[1][:8])
        return ok, report
    ok, report = test(code)
    rec = {"name": name, "passed": ok, "installed": False, "needed": not ok, "attempts": [], "tokens": 0, "first_report": report[:3000]}
    first = cc.first_prompt(name) + TASK
    for model in models if not ok else []:
        for k in range(rounds):
            reply = cc.ask(model, cc.system_prompt(), [first, farm.REPAIR.format(failure=report[:3000], code=code, whose="the installed code" if not k else "your last attempt", history="")])
            new = farm.extract_code(reply.text)
            if new:
                ok, report = test(new)
                code = new
            else:
                report = "no ```c code block in the reply"
            rec["attempts"].append({"model": model, "round": k + 1, **reply.usage, "tokens": cc.tokens(reply.usage), "passed": ok})
            if ok:
                break
        if ok:
            break
    if not ok and correct:
        ok, code, rec["not_idiomatic"] = True, correct, True
    rec["tokens"] = sum(a["tokens"] for a in rec["attempts"])
    rec["passed"], rec["report"] = ok, "" if ok else report[:3000]
    if ok and rec["needed"]:
        (d / "new_part.c").write_text(f"/* ── {name} ── */\n{farm.finished(name, code).strip()}\n")
    (d / "result.json").write_text(json.dumps(rec, indent=1) + "\n")
    return rec


def apply(names: list[str]) -> list[str]:
    files, done = layout.read_game(game_dir=str(cc.GAME)), []
    where = parts()
    for n in names or sorted(p.name for p in OUT.iterdir() if (p / "new_part.c").exists()):
        r = json.loads((OUT / n / "result.json").read_text())
        if not r["passed"] or n not in where:
            continue
        file = where[n][0]
        head, ps = layout.parts_of(file, files[file])
        old = next(p for p in ps if p.owner == n)
        if old.text.rstrip() != cformat.reading((OUT / n / "old_part.c").read_text()):
            print(f"not applied {n}: the part changed since")
            continue
        others = set().union(*(cc.defined_names(p.text) for p in ps if p.owner != n))
        code = cc.kept_apart([(n, body(cformat.reading((OUT / n / "new_part.c").read_text())))], others)[0][1]
        new = f"/* ── {n} ── */\n{code.strip()}"
        trial = files | {file: head + "\n\n".join(new if p.owner == n else p.text for p in ps) + "\n"}
        plan = layout.plan(trial, base=files)
        if plan.problems or plan.files:
            print(f"not applied {n}: {'; '.join(plan.problems)[:200] or 'the layout would move parts'}")
            continue
        files = trial
        cformat.write(cc.GAME / file, files[file])
        r["installed"] = True
        (OUT / n / "result.json").write_text(json.dumps(r, indent=1) + "\n")
        done.append(n)
    print(f"{len(done)} parts repaired in the tree")
    return done


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("run")
    p.add_argument("names", nargs="*")
    p.add_argument("--names", dest="file")
    p.add_argument("--models", default="sonnet")
    p.add_argument("--rounds", type=int, default=3)
    p.add_argument("-j", "--jobs", type=int, default=4)
    p = sub.add_parser("apply")
    p.add_argument("names", nargs="*")
    sub.add_parser("report")
    a = ap.parse_args()
    if a.cmd == "apply":
        apply(a.names)
        return
    if a.cmd == "run":
        cc.index_sources()
        farm._units()
        where = parts()
        names = a.names or open(a.file).read().split()
        todo = [n for n in names if n in where and not (OUT / n / "result.json").exists()]
        with futures.ThreadPoolExecutor(a.jobs) as ex:
            for f in futures.as_completed([ex.submit(repair, n, where[n][1].text, a.models.split(","), a.rounds) for n in todo]):
                r = f.result()
                print(f"{r['name']}: {'fine as it is' if not r['needed'] else 'repaired' if r['passed'] else 'STILL FAILS'} "
                      f"({r['tokens']} tokens)", flush=True)
    rows = [json.loads(p.read_text()) for p in OUT.glob("*/result.json")]
    print(f"{len(rows)} parts: {sum(not r['needed'] for r in rows)} fine as they are, {sum(r['needed'] and r['passed'] for r in rows)} repaired, "
          f"{sum(not r['passed'] for r in rows)} still fail; {sum(r['tokens'] for r in rows) / 1e6:.2f}M tokens")


if __name__ == "__main__":
    main()
