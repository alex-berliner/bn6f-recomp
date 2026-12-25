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
- Two subscriptions in use: Claude and Codex (user, 2026-12-16). OpenCode Go is disabled (user, 2026-12-20,
  after its pilot): its `opencode:MODEL` rung stays in `tools/models.py` behind `OPENCODE_ENABLED = False`, key
  `~/.opencodego_key2` (never printed), monthly meter paced I/D like the week. No other outside APIs
  (`tools/llm.py` and its providers are archived: tag `archive-2026-12`). Every model call goes through
  `tools/models.py` (rungs: `haiku`, `sonnet`, `codex:MODEL:EFFORT`).
  `sonnet` means Sonnet 5.6, `claude-sonnet-5-6` (user, 2026-12-21; `models.CLAUDE_MODEL_IDS`): the CLI's own alias
  still runs 5.5.
- The batch loop's ladder is `codex:gpt-6.3-astra:low,haiku,sonnet` (`--codex`); a subscription joins it only
  while its meters have room. Use the cheapest rung that fits the task.
- Each subscription pauses at 80% of its 5-hour window and paces its week late and continuously: under the
  elapsed share of the week by the hour, minus 2 points kept for the user, so it nears 100% only at the reset
  (user, 2026-12-21; `models.period_budget()`). Exception (user, 2026-12-21): from 2026-12-21
  16:40, use Claude's week as fast as possible, up to 99% (user, 2026-12-24), until the user applies the free holiday reset (deadline
  2026-12-25 02:59), then the normal line again (`models.sprint_on()`). The 80% stop per 5-hour window holds in that time too. My own subagents follow the same line:
  `python3 tools/models.py usage`.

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
