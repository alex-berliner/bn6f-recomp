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
| 2026-12-19 | Re-check the stored attempts of 171 functions whose test differed, on the fixed harness | none | 141 passed, but 140 of them had been taken out by the route suite earlier; those 140 were put back as they were, 1 kept (object_setAttack1) | about +0.002 | 0 model tokens | dropped (a re-check must skip results the suite took out) |
| 2026-12-19 | Fact-only hypothesis entries for the 277 functions with no symbols/db entry (199 sub_, 78 nullsub_) | 8c0716095, 6529a2102 | 277 entries, `python3 tools/symdb.py check`: 0 problems | +0.18 (symbols +0.35) | 0 model tokens | kept |
| 2026-12-19 | Install refusals for name clashes renamed mechanically (`declash`), captures for 188 functions that had none | c18fb393d, 4213c957c | `--new` pool 0 -> 187 (`python3 tools/claude_convert.py pick --max-bytes 400 \| wc -l`); batch 293 installed 23 of the 32 refused | pool for later batches; loop `--new` raised 40 -> 100 | 0 model tokens; one Claude subagent (0.28M) | kept |
| 2026-12-19 | Haiku naming pass (`promote-functions`) on the 277 new entries | 0f9809f5e | 30 of 277 promoted | +0.019 | 0.48M (0.04 per M) | kept |
| 2026-12-19 | Same pass on the 818 hypothesis functions whose C is now typed (120 pilot, then 698) | loop names commit, latest commit | 34 of 120 and 196 of 698 promoted | +0.15 | 3.3M (0.045 per M) | kept |
| 2026-12-19 | Loop `--new` 40 -> 100 on the reopened pool (batch 294) | 8a9beeaf3 | 209 of 247 passed, 187 installed, suite cc-294-783: 0 failed | +0.26 (C +0.53) | 4.31M (0.06 per M) | kept |
| 2026-12-20 | Dead code reaches level 3 by its interface (user rule, 05879cf7c); `tools/dead_interface.py` types 1,150 of 1,158 dead lifted-only units over their kept lifted body | f552053a0 | suite dead-0-804: 123 of 123; 8 skipped (6 multi-entry, 2 stack arguments) | +4.21 (C +8.42) | 0 model tokens; one Claude subagent (0.26M) | kept |
| 2026-12-20 | Two-GBA link sessions: `mgba_run --link` runs a second core in lockstep over SIO multiplayer mode; 9 sessions in tools/traces/links.tsv (NetBattle practice, counted, triple, random and two-sided fights, chip and folder trade, library and record compare), maps and captured calls through `tools/verify/link_session.py` | cd135838c, 58f7745e0, 39489bc55, 2f7ac577a, this commit | link functions entered 142 of 391 (wireless reclassed out); 318 functions only the sessions run, 273 with captured calls; `--new` pool 134 (`python3 tools/claude_convert.py pick --max-bytes 400 \| wc -l`); the sessions found 2 port bugs: sio_linkStateUpdate (2f7ac577a) and battle_exchangeLinkPackets_801FF18 r2 (`link_session.py check link_trade ROM`; difftest -G on the sessions' calls) | none until the loop converts the pool (about +0.0024 per function made typed) | 0 model tokens (agent context only) | kept |
| 2026-12-20 | OpenCode Go rung for new conversions: the same 20 pool functions on opencode:kimi-k3.1-pro, glm-5.4 and deepseek-v4-pro (`build-claude-convert/_pilot-opencode`, stats.py) | 7c31170df | kimi 19/20 (15 in round 1, 125 s, $0.092 list per pass); deepseek 13/15 ($0.060); glm 15/17 ($0.107, slow through the pacer); 4 glm and deepseek calls hit the 5-hour limit. Codex astra:low over the last 3 days: 171/230 (74%), 15 s per function | none yet (the converted functions were a trial, not installed); capacity about 200 to 250 conversions a month | OpenCode Go: 5-hour 100%, weekly 44%, monthly 4% to 26% (list cost 4.29 USD recorded) | dropped (user, 2026-12-20: "disable opencode go"): the loop never ran it; `OPENCODE_ENABLED = False` in tools/models.py |

## Next levers, ranked by expected gain per token

1. The 158 functions whose stored attempts differ: re-check with the fixed harness, then a model only for near misses.
2. 4c, extra register outputs: `sub_800FE28` alone keeps 109 parts at level 2 (mechanical).
3. Callee first: convert the callee that blocks the most passing rewrites, then batch its callers.
4. Codex for data-label naming: its pilot promoted 5 of 30 against Haiku's 1, and its weekly meter has room.
5. Null guard in `clear_ai_target_fields` before it is rewritten with struct pointers (162 callers' captured calls
   depend on its stores staying through ST macros); no gain now, protects the harness gain.
