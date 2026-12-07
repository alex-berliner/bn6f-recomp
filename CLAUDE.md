# Working rules for this repository

Readable-C port of Mega Man Battle Network 6 Falzar (GBA). The process, decisions and checks are in
`docs/PROCESS.md`; the current direction is `docs/reviews/2026-12-07-project-assessment.md` (adopted
2026-12-07). Numbers: `tools/project_stats.py`.

## Goal
- Typed C for every function a route or scenario executes; named lifted C for the rest, with the reason
  it can't be tested.
- Conversion comes first. Check tooling (routes, scenarios, sections, handoff) is frozen unless a
  conversion batch needs coverage it lacks.

## Models and quota
- Claude only: no outside model APIs (`tools/llm.py` and its providers are archived: tag `archive-2026-12`).
- Use the cheapest Claude model that fits the task.
- Pause at 80% of the 5-hour or weekly quota: `tools/claude_usage.sh`.

## Machines
- Heavy runs (suites, intervene, captures) go to the spare box: `ssh alex@10.67.1.167`, repo `~/recomp`,
  synced with rsync; run with `export ROOT=$HOME/recomp PATH=$HOME/arm13/usr/bin:$PATH WF_REPO=$HOME/recomp`.
- Every shell command gets a timeout. Kill by PID; never `pkill -f`.

## Git
- Commit on master through the gate (`tools/gate.py`); never `--no-verify`. Stage only the work's files.
- `python3 tools/symdb.py check` stays at 0 problems.
- Never push unless the user says "push"; then
  `git -c credential.helper='!gh auth git-credential' push origin master`.
- The bn6f submodule takes fixes only on its `recomp-fixes` branch; its ROM must stay byte-identical.
- Never commit ROMs, BIOS dumps, keys, `.sav` files or memory dumps. Never print keys.
  Exception (user, 2026-12-07): a route's start save `tools/traces/NAME.sav` and end save
  `tools/traces/NAME.end.sav` are tracked; tools find them by the route name.
- Do not copy or edit `.credentials.json`.

## Symbols
- Every discovery about a symbol goes into bn6f (names, comments) and `symbols/db` with evidence and a
  repro (`docs/PROCESS.md` §6).

## Writing
- No em-dashes. Plain, short sentences. Every claim in a doc comes with a command that reproduces it.
