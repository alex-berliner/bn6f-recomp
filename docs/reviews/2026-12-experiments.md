# Experiments toward the north star, December 2026

One row per experiment (goal of 2026-12-19, item 2): what changed, the north-star effect, the tokens it cost,
and whether it stays. North star is `python3 tools/north_star.py`; tokens are model tokens (input + cache
writes + output, as the conversion log counts them) plus the Claude subagent tokens of the experiment itself.
A level-3 part is worth 1/3 of a C level, so one part adds about 0.0012% to the north star; a lifted-only
function that becomes typed adds about 0.0024%.

| date | experiment | commit | result | north-star effect | tokens | verdict |
|---|---|---|---|---|---|---|
| 2026-12-15 | Haiku promotes hypothesis data labels (`tools/name_data.py promote-data --single-user`) | 4fc66ec16 | 0 of 201 promoted (`build-claude-convert/_names/promote-data-single-20261215.log`) | 0 | Haiku, one run | dropped |
| 2026-12-15 | Runtime judge rounds for hypothesis functions (`tools/runtime_judge.py`) | a4df27df0 | about 15 promotions per 30 functions on plain routes, 7 of 32 on scenario routes; 662 candidates left | about +0.1% over all 662, slow on the spare | Haiku judge per round | deferred |
| 2026-12-19 | `--idiomatic` picks only parts a passing rewrite lifts to level 3, and stale passes are retired | afa804c31 | batch 287: 14 rewrites passed, 13 reach `north_star.idiomatic()`; before it, 203 of 205 installed rewrites in 12 h stayed at level 2 | about +0.016% per batch (before: about 0) | 2.04M per batch | kept |
| 2026-12-19 | Harness: a captured call's store below 0x02000000 is dropped as the GBA does (difftest, cpu.h) | 6adcc1865 | 171 of 230 never-compared functions now compared; 163 have a stored attempt that passes the re-check; batch 288 installs 152 | about +0.37% (152 functions, level 0 to 2) | 0 model tokens; one Claude subagent (about 0.21M) | kept (pending batch 288's suite) |

## Next levers, ranked by expected gain per token

1. The 158 functions whose stored attempts differ: re-check with the fixed harness, then a model only for near misses.
2. 4c, extra register outputs: `sub_800FE28` alone keeps 109 parts at level 2 (mechanical).
3. Callee first: convert the callee that blocks the most passing rewrites, then batch its callers.
4. Codex for data-label naming: its pilot promoted 5 of 30 against Haiku's 1, and its weekly meter has room.
5. Null guard in `clear_ai_target_fields` before it is rewritten with struct pointers (162 callers' captured calls
   depend on its stores staying through ST macros); no gain now, protects the harness gain.
