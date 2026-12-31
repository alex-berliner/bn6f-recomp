# Working rules for this repository

Readable-C port of Mega Man Battle Network 6 Falzar (GBA). The process, decisions and checks are in
`docs/PROCESS.md`; the current direction is `docs/reviews/2026-12-07-project-assessment.md` (adopted
2026-12-07). Numbers: `tools/project_stats.py`.

## Goal
- Finish the port (user, 2026-12-30), in this order: the audit's problems (`docs/reviews/2026-12-30-audit.md`), conversion until a full
  day adds under about 0.3 points of `tools/north_star.py`, plan steps 11 to 13, the final cleanup, then battle speed.
- New routes and scenarios only for plan step 11, sound coverage, or coverage that a conversion batch lacks.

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
  (user, 2026-12-21; `models.period_budget()`). The holiday sprint is over: the user applied the free
  reset on 2026-12-24 about 20:00, and this line holds again. Exception (user, 2026-12-29): the Claude week from
  2026-12-29 02:00 aims at 95% by 2027-01-03 19:00, when the 2x promotion ends (`models.HOLIDAY_WEEK`). My own
  subagents follow the same line:
  `python3 tools/models.py usage`.

## Machines
- Everything runs on the spare PC (hostname `3070`; user, 2026-12-22): the main checkout is `~/Code/recomp` there, the suite tree
  `~/recomp-mt`. Run nothing for this project on `il`.
- Every shell command gets a timeout. Kill by PID; never `pkill -f`.

## Git
- Commit on master through the gate (`tools/gate.py`); never `--no-verify`. Stage only the work's files.
- `python3 tools/symdb.py check` stays at 0 problems.
- Push after each landing without asking (user, 2026-12-29), always with `python3 tools/push.py`: it redraws the README picture,
  checks what goes out, and pushes bn6f `recomp-fixes`, then master. Fast-forward only, no other branches, never force.
- The bn6f submodule takes fixes only on its `recomp-fixes` branch; its ROM must stay byte-identical.
- Never commit ROMs, BIOS dumps, keys, `.sav` files or memory dumps. Never print keys.
  Exception (user, 2026-12-07): a route's start save `tools/traces/NAME.sav` and end save
  `tools/traces/NAME.end.sav` are tracked; tools find them by the route name.
- Do not copy or edit `.credentials.json`.

## Symbols
- Every discovery about a symbol goes into bn6f (names, comments) and `symbols/db` with evidence and a
  repro (`docs/PROCESS.md` §6).

## Original bugs
- Undefined behaviour of the original is not copied: the C does what was meant, and `docs/ORIGINAL_BUGS.md` logs each fix
  (user, 2026-12-31). A strange but well-defined rule stays.

## Writing
- No em-dashes. Plain, short sentences. Every claim in a doc comes with a command that reproduces it.
