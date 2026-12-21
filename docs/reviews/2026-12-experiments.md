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
| 2026-12-20 | Scheduler (`tools/scheduler.py`, `batch --schedule`): idiomatic parts whose base pointer a model cannot type are not sent; the rest go first by their measured install rate; failed parts are retried when their code changes | see git log | offline on the last 24 h of idiomatic rewrites: 230 of 369 attempts would be sent, 105 of the 111 installs kept, 7.24M of 13.37M tokens (14.5 levels per M against 8.3); `python3 tools/scheduler.py costs` | same levels, 6.1M fewer tokens a day (whole loop 35.8 -> 47.4 C levels per M, about 0.044 -> 0.058 north-star points per M) | 0 model tokens (offline) | kept |
| 2026-12-20 | Scheduler live window, batches 337 to 340 (`batch --schedule`, the loop's flags) | d9a6381a7..6d59fbe6b | 19 idiomatic rewrites ran, 5 installed (0.66M tokens, 7.6 levels per M; the loop's last 24 h: 8.3). 16 were retries of failures with no hard blocker: 3 passed. Batches 338 to 340 named the same 8 taken-out parts and ran none. Fixed after: retry only when a recorded hard blocker cleared; skip passed and taken-out parts. The model pool is now empty (`python3 tools/scheduler.py plan`: 0 of 0; 280 blocked, 291 failed with no hard blocker) | north star 57.6 -> 57.6 (C 57.50 -> 57.43): 32 functions fell from level 3 to 2 on redundant casts the struct-sig batches left (`python3 tools/north_star.py`), not the scheduler; the loop now runs `--casts 300` | 0.90M model tokens in result files | kept as the loop |
| 2026-12-21 | Prompt cache and haiku effort: the conventions (and, for idiomatic rewrites, the numbered rules) move into the system prompt, which `claude -p` caches; a repair round sends the first prompt as its own content block (stream-json), so round 2 reads round 1's prompt from the cache; haiku runs at `--effort medium`. Cause checked first: the CLI's working directory does not matter (same 0 cache reads with a fixed one); only text in the system prompt is reused (the CLI writes about 550 tokens of its own after it on every call). Pilot (`/tmp` scratch, 12 recent functions per kind, same names both ways) | see git log | new conversions: sonnet 11 to 12 of 12 passed, cache-read share 0% to 33%, 6.8k tokens per pass (was 14.9k); haiku 12 to 10 of 12 (medium effort: 10 of 12, 68% cache reads, 16.0k per pass, was 24.3k; low effort lost 4 of 12 and was dropped). Idiomatic rewrites (12 blocked parts, 0 passes either way): model tokens per function 25k to 14k (haiku) and 20k to 11k (sonnet); cache-read share 0% to 56% (haiku), 15% to 53% (sonnet). Pilot stats: `python3 /tmp/claude-1000/s/180945448036/scratchpad/cachepilot/stats.py` (scratch) | none directly | pilot about 1.5M model tokens | kept; the loop's runs use it from the commit on (claude_convert runs as a subprocess). Measure: the loop's tokens per install over the 12 h before and after the commit |

## Why idiomatic rewrites fail (2026-12-20)

`python3 tools/scheduler.py split --hours 36` sorts the 589 failed rewrites of the last 36 h by the worst
LD/ST base in their current code. `python3 tools/scheduler.py costs` gives the install rate of each kind over
48 h, judged on the code each prompt showed.

| worst blocker | failed parts (36 h) | install rate (48 h) | who clears it |
|---|---|---|---|
| (a) unknown base type: `param` (a `u32` parameter) | 188 | 23% | tools/struct_sig.py, no model |
| (a) unknown base type: `unknown` | 122 | 14% | symbol work |
| (a) unknown base type: `table` (untyped data label) | 108 | 6% | tools/data_types.py |
| (a) unknown base type: `slot` (generic `u32` slot) | 15 | 0% | type the slot |
| (b) known type, no member at the offset: `nomember` | 30 | 11% | name the member |
| (b) offset names a struct with no C type: `nostruct` | 11 | 8% | tools/abi/gen_structs.py |
| (c) model-fixable: `ok` | 52 | 62% | the model |
| (c) model-fixable: no LD/ST left (other criteria) | 63 | 74% | the model |

So (a) is 433, (b) 41, (c) 115 of 589. Only (c) is worth a model call.

## Next levers, ranked by expected gain per token

1. The 158 functions whose stored attempts differ: re-check with the fixed harness, then a model only for near misses.
2. 4c, extra register outputs: `sub_800FE28` alone keeps 109 parts at level 2 (mechanical).
3. Callee first: convert the callee that blocks the most passing rewrites, then batch its callers.
4. Codex for data-label naming: its pilot promoted 5 of 30 against Haiku's 1, and its weekly meter has room.
5. Null guard in `clear_ai_target_fields` before it is rewritten with struct pointers (162 callers' captured calls
   depend on its stores staying through ST macros); no gain now, protects the harness gain.
