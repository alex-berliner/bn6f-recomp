# Conversion log, December 2026

One row per batch of the Claude conversion path (tools/claude_convert.py; plan steps 1 and 3 of
docs/reviews/2026-12-07-project-assessment.md). Quota is `tools/claude_usage.sh`: session (5 hours) % / week %,
before and after the batch's model calls. Tokens are input + cache writes + output, cache reads not counted.
"passed" is farm.py's test (captured calls, 300 random inputs, register and leftover checks). Retype batches
replace an executed register-form body with typed C and a thin `Next` adapter; the whole route suite (123 routes)
runs on the spare after each batch.

| date | source / chunk | attempted | passed | installed | tokens | quota before -> after | suite | commit |
|---|---|---|---|---|---|---|---|---|
| 2026-12-07 | ow_player.s (new functions) | 28 | 25 | 21 | 1.05M | n/a | claude-ow2: 123 of 123 | 00313061, 3cb54fc3 |
| 2026-12-07 | retype: queue rows 1-40 (asm03_1_1, asm03_2, asm00_0, npc and others) | 40 | 40 | 40 | 526k | 8% / 55% -> 11% / 55% | retype-1: 123 of 123 | 88c2352b (the install, swept into another agent's archive commit) and the commit that holds this row (queue, lint baseline, log) |

Notes
- The ow_player pilot: owMapObject_handlePlayerInteract_809D9E0 passed its 40 captured calls and failed 21 routes; it was taken out.
- Retype batch 1: 120 of 120 of the first three batches passed so far; 118 by haiku, 2 by sonnet. The lint baseline went
  down by 40 keys and 40 rows left tools/abi/retype_queue.tsv.
