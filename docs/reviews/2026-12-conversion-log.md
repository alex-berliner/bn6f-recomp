# Conversion log, December 2026

One row per batch of the Claude conversion path (tools/claude_convert.py; plan steps 1 and 3 of
docs/reviews/2026-12-07-project-assessment.md). Quota is `tools/claude_usage.sh`: session (5 hours) % / week %,
before and after the batch's model calls. Tokens are input + cache writes + output, cache reads not counted.
"passed" is farm.py's test (captured calls, 300 random inputs, register and leftover checks). Retype batches
replace an executed register-form body with typed C and a thin `Next` adapter; the whole route suite (123 routes)
runs on the spare after each batch.

| date | source / chunk | attempted | passed | installed | tokens | quota before -> after | suite | commit |
|---|---|---|---|---|---|---|---|---|
| 2026-12-07 | ow_player.s (new functions) | 28 | 25 | 21 | 1.05M | n/a (not read for the first pilot) | claude-ow2: 123 of 123 | 00313061, 3cb54fc3 |
| 2026-12-07 | pilot, part 2: asm03_1_1.s and asm03_1_0.s, up to 100 bytes (new functions) | 25 | 25 | 12 | 410k | 4% / 65% -> 4% / 65% | pilot-2: 123 of 123 (clean build) | this commit |
| 2026-12-07 | retype: queue rows 1-40 (asm03_1_1, asm03_2, asm00_0, npc and others) | 40 | 40 | 40 | 526k | 8% / 55% -> 11% / 55% | retype-1: 123 of 123 | 88c2352b (the install, swept into another agent's archive commit), 483275b8 (queue, lint baseline, log) |
| 2026-12-07 | retype: queue rows 41-80 (asm00_1, asm03_0, asm31 and others) | 40 | 40 | 36 | 541k | 11% / 55% -> 17% / 56% (with batches 3 and 4's calls) | retype-2: 6 of 123 failed; 4 functions taken out; retype-2c, full: 123 of 123 | 1fcfc0ba |
| 2026-12-07 | retype batch 3: queue and source order | 40 | 40 | 40 | 570k | 17% / 56% -> 20% / 56% | retype-3: 123 of 123 | d198dd3b |
| 2026-12-07 | retype batch 4: queue and source order | 40 | 40 | 40 | 880k | 20% / 56% -> 25% / 56% | retype-4: 123 of 123 | f355475f |
| 2026-12-07 | retype batch 5: queue and source order | 40 | 40 | 40 | 294k | 25% / 56% -> 29% / 56% | retype-5: 123 of 123 | 01f4bc7d |
| 2026-12-07 | retype batch 6: queue and source order | 40 | 39 | 39 | 507k | 29% / 56% -> 32% / 57% | retype-6: 123 of 123 | 83dc1d2d |
| 2026-12-07 | retype batch 7: queue and source order | 40 | 39 | 39 | 1017k | 32% / 57% -> 37% / 57% | retype-7: 123 of 123 | 9de76ab0 |
| 2026-12-07 | retype batch 8: queue and source order | 40 | 37 | 36 | 696k | 37% / 57% -> 44% / 64% | retype-8: 123 of 123 | 270af716 |
| 2026-12-07 | retype batch 9: queue and source order | 40 | 39 | 39 | 816k | 44% / 64% -> 46% / 64% | retype-9: 123 of 123 | 925709e5 |
| 2026-12-07 | retype batch 10: queue and source order | 40 | 40 | 39 | 957k | 46% / 64% -> 46% / 64% | retype-10: 123 of 123 | 026b1b4d |
| 2026-12-07 | retype batch 11: queue and source order | 40 | 36 | 34 | 781k | 46% / 64% -> 48% / 64% | retype-11: 123 of 123 | 9fb15b30 |
| 2026-12-07 | retype batch 12: queue and source order | 40 | 38 | 38 | 413k | 48% / 64% -> 49% / 64% | retype-12: 123 of 123 | be5b0816 |
| 2026-12-07 | retype batch 13: queue and source order | 40 | 39 | 39 | 358k | 49% / 64% -> 1% / 64% | retype-13: 123 of 123 | 8dd7bd34 |
| 2026-12-07 | retype batch 14: queue and source order | 40 | 40 | 40 | 436k | 1% / 64% -> 1% / 64% | retype-14: 123 of 123 | 79caf2ac |
| 2026-12-07 | retype batch 15 | 39 | 39 | 39 | 412k | 4% / 65% -> 15% / 66% | cc-15-0: 123 of 123 | 3b8125e4 |
| 2026-12-07 | convert+retype batch 16 | 76 | 76 | 0 | 1631k | 15% / 66% -> 18% / 66% | cc-16-0: 123 of 123 | 13b458f4 |
| 2026-12-07 | convert+retype batch 17 | 38 | 38 | 38 | 343k | 18% / 66% -> 49% / 69% | cc-17-0: 123 of 123 | a9972f09 |
| 2026-12-07 | convert+retype batch 18 | 39 | 39 | 28 | 1047k | 49% / 69% -> 87% / 72% | cc-18-1: 123 of 123 | 2f612dbc |
| 2026-12-07 | convert+retype batch 19 | 44 | 44 | 44 | 437k | 87% / 72% -> 21% / 75% | cc-19-0: 123 of 123 | 9a15a716 |
| 2026-12-07 | convert+retype batch 20 | 66 | 66 | 62 | 1123k | 21% / 75% -> 22% / 75% | cc-20-0: 123 of 123 | da3fdc39 |
| 2026-12-07 | convert+retype batch 21 | 63 | 63 | 57 | 1664k | 22% / 75% -> 24% / 75% | cc-21-0: 123 of 123 | 51c76471 |
| 2026-12-07 | convert+retype batch 22 | 40 | 40 | 39 | 288k | 24% / 75% -> 28% / 76% | cc-22-1: 123 of 123 | d970e919 |
| 2026-12-07 | convert+retype batch 23 | 71 | 71 | 70 | 1273k | 28% / 76% -> 28% / 76% | cc-23-0: 123 of 123 | next commit |

| 2026-12-08 | 48 named functions | 48 | 48 | 47 | 1.30M | 35% / 1% -> 1% / 2% | cc-24-8: 123 of 123 | 5927848f |
| 2026-12-08 | 31 named functions | 31 | 31 | 28 | 1.26M | 2% / 2% -> 3% / 2% | cc-25-20: 123 of 123 | 8c9631ed |
| 2026-12-08 | 150 earlier results; 61 battle-AI attack functions held for small-group retries; 21 Beast-SP and battle-object functions held | 150 | 150 | 58 | 3.95M | 3% / 2% -> 0% / 2% | cc-26-68: 123 of 123 | d9d87420 |
| 2026-12-08 | 150 earlier results | 150 | 150 | 134 | 4.50M | 0% / 2% -> 1% / 3% | cc-27-92: 123 of 123 | ccdac3df |
| 2026-12-08 | 30 earlier results | 30 | 30 | 26 | 725k | 0% / 3% -> 1% / 3% | cc-28-127: 123 of 123 | 56808af4 |
| 2026-12-08 | 30 earlier results | 30 | 30 | 25 | 687k | 1% / 3% -> 2% / 3% | cc-29-134: 123 of 123 | 96741f86 |
| 2026-12-08 | 30 earlier results | 30 | 30 | 26 | 551k | 2% / 3% -> 2% / 3% | cc-30-135: 123 of 123 | 3d9b1e3e |
| 2026-12-08 | 30 earlier results | 30 | 30 | 26 | 568k | 2% / 3% -> 2% / 3% | cc-31-136: 123 of 123 | 12e11b7b |
| 2026-12-08 | 30 earlier results | 30 | 30 | 25 | 1.00M | 2% / 3% -> 2% / 3% | cc-32-143: 123 of 123 | 1fbfd141 |
| 2026-12-08 | 30 earlier results | 30 | 30 | 25 | 454k | 2% / 3% -> 3% / 3% | cc-33-148: 123 of 123 | d96cc83b |
| 2026-12-08 | 30 earlier results | 30 | 30 | 22 | 824k | 3% / 3% -> 3% / 3% | cc-34-154: 123 of 123 | 8d3c8301 |
| 2026-12-09 | 30 earlier results | 30 | 30 | 22 | 790k | 3% / 3% -> 0% / 3% | cc-35-155: 123 of 123 | fdb23bd2 |
| 2026-12-09 | 30 earlier results | 30 | 30 | 19 | 744k | 0% / 3% -> 0% / 3% | cc-36-161: 123 of 123 | 31d062ba |
| 2026-12-09 | 30 earlier results | 30 | 30 | 19 | 515k | 0% / 3% -> 0% / 3% | cc-37-162: 123 of 123 | 1934af8a |
| 2026-12-09 | 30 earlier results | 30 | 30 | 17 | 611k | 0% / 3% -> 1% / 3% | cc-38-167: 123 of 123 | 6e849197 |
| 2026-12-09 | 30 earlier results | 30 | 30 | 17 | 816k | 1% / 3% -> 2% / 3% | cc-39-173: 123 of 123 | 6ab87043 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 36 | 1.12M | 2% / 3% -> 2% / 3% | cc-40-178: 123 of 123 | 8ce8b2c4 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 35 | 1.27M | 2% / 3% -> 3% / 3% | cc-41-186: 123 of 123 | 2074c530 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 35 | 1.01M | 3% / 3% -> 3% / 3% | cc-42-192: 123 of 123 | 31717dfd |
| 2026-12-09 | 50 earlier results | 50 | 50 | 34 | 1.30M | 3% / 3% -> 0% / 3% | cc-43-198: 123 of 123 | be54a566 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 35 | 1.00M | 0% / 3% -> 0% / 3% | cc-44-205: 123 of 123 | b4b6581f |
| 2026-12-09 | 50 earlier results | 50 | 50 | 31 | 1.03M | 0% / 3% -> 0% / 3% | cc-45-212: 123 of 123 | 51171dc6 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 31 | 992k | 0% / 3% -> 2% / 4% | cc-46-220: 123 of 123 | b0c002ee |
| 2026-12-09 | 50 earlier results | 50 | 50 | 31 | 1.33M | 2% / 4% -> 25% / 5% | cc-47-228: 123 of 123 | 4b8d6853 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 33 | 959k | 25% / 5% -> 25% / 5% | cc-48-235: 123 of 123 | a07fbd74 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 32 | 959k | 25% / 5% -> 32% / 6% | cc-48-236: 123 of 123 | a07fbd74 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 32 | 1.22M | 32% / 6% -> 56% / 7% | cc-49-244: 123 of 123 | 27e40e16 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 29 | 1.20M | 57% / 7% -> 1% / 10% | cc-50-269: 123 of 123 | ff133e12 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 38 | 873k | 2% / 10% -> 5% / 10% | cc-51-270: 123 of 123 | f3c6efc9 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 28 | 1.07M | 7% / 10% -> 12% / 11% | cc-52-271: 123 of 123 | 9444c30b |
| 2026-12-09 | 50 earlier results | 50 | 50 | 16 | 784k | 12% / 11% -> 18% / 11% | cc-53-272: 123 of 123 | 478e2c83 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 27 | 1.12M | 18% / 11% -> 33% / 13% | cc-54-279: 123 of 123 | 07c94114 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 27 | 1.02M | 34% / 13% -> 40% / 13% | cc-55-280: 123 of 123 | d7d53ba2 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 30 | 871k | 40% / 13% -> 45% / 14% | cc-56-281: 123 of 123 | ea6a29c6 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 38 | 605k | 46% / 14% -> 50% / 14% | cc-57-282: 123 of 123 | a0b1bb4a |
| 2026-12-09 | 50 earlier results | 50 | 50 | 38 | 649k | 51% / 14% -> 56% / 15% | cc-58-283: 123 of 123 | fb549384 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 38 | 492k | 56% / 15% -> 61% / 15% | cc-59-284: 123 of 123 | ae383884 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 32 | 561k | 62% / 15% -> 68% / 16% | cc-60-285: 123 of 123 | 69866550 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 32 | 671k | 68% / 16% -> 73% / 16% | cc-61-286: 123 of 123 | f8202096 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 31 | 1.13M | 73% / 16% -> 78% / 17% | cc-62-287: 123 of 123 | f78f8d01 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 31 | 798k | 79% / 17% -> 6% / 18% | cc-63-295: 123 of 123 | 21a582d5 |
| 2026-12-09 | 50 earlier results | 50 | 50 | 30 | 912k | 8% / 18% -> 38% / 21% | cc-64-303: 123 of 123 | afdc958c |
| 2026-12-09 | 50 earlier results | 50 | 50 | 45 | 322k | 46% / 22% -> 56% / 23% | cc-65-307: 123 of 123 | 3dce2da2 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 50 | 324k | 4% / 26% -> 11% / 26% | cc-66-309: 123 of 123 | c835493d |
| 2026-12-10 | 50 earlier results | 50 | 50 | 50 | 335k | 35% / 28% -> 39% / 29% | cc-67-310: 123 of 123 | 5943638e |
| 2026-12-10 | 50 earlier results | 50 | 50 | 45 | 526k | 49% / 30% -> 54% / 30% | cc-68-311: 123 of 123 | ad6f38e6 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 43 | 440k | 56% / 30% -> 62% / 31% | cc-69-313: 123 of 123 | e77b6b70 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 42 | 409k | 63% / 31% -> 68% / 31% | cc-70-314: 123 of 123 | f6ac6891 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 39 | 467k | 68% / 31% -> 73% / 32% | cc-71-315: 123 of 123 | e1ff14a7 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 37 | 468k | 74% / 32% -> 78% / 32% | cc-72-316: 123 of 123 | e2ef3b51 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 37 | 525k | 85% / 33% -> 90% / 33% | cc-73-317: 123 of 123 | 67cd0247 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 36 | 575k | 1% / 33% -> 5% / 33% | cc-74-318: 123 of 123 | 791fa5fa |
| 2026-12-10 | 50 earlier results | 50 | 50 | 35 | 611k | 6% / 34% -> 11% / 34% | cc-75-319: 123 of 123 | e5e04158 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 34 | 551k | 12% / 34% -> 17% / 34% | cc-76-320: 123 of 123 | aee4123e |
| 2026-12-10 | 50 earlier results | 50 | 50 | 31 | 643k | 18% / 35% -> 23% / 35% | cc-77-321: 123 of 123 | 4b1a385c |
| 2026-12-10 | 50 earlier results | 50 | 50 | 30 | 674k | 24% / 35% -> 28% / 35% | cc-78-322: 123 of 123 | 141c527b |
| 2026-12-10 | 50 earlier results | 50 | 50 | 29 | 565k | 29% / 35% -> 35% / 36% | cc-79-323: 123 of 123 | 71eaff09 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 48 | 549k | 36% / 36% -> 41% / 36% | cc-80-324: 123 of 123 | 4bc2a2e4 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 48 | 558k | 43% / 37% -> 47% / 37% | cc-81-325: 123 of 123 | 03ed9dee |
| 2026-12-10 | 50 earlier results | 50 | 50 | 48 | 434k | 49% / 37% -> 54% / 37% | cc-82-326: 123 of 123 | f46a02a0 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 48 | 516k | 55% / 37% -> 60% / 38% | cc-83-327: 123 of 123 | 0d25f4e2 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 48 | 429k | 61% / 38% -> 66% / 38% | cc-84-328: 123 of 123 | e92452d6 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 48 | 456k | 68% / 38% -> 72% / 38% | cc-85-329: 123 of 123 | fd007751 |
| 2026-12-10 | 50 earlier results | 50 | 50 | 47 | 406k | 85% / 39% -> 0% / 40% | cc-87-331: 123 of 123 | 27b74d48 |
| 2026-12-10 | 50 earlier results; idiomatic 25 | 75 | 73 | 70 | 646k | 11% / 41% -> 17% / 41% | cc-88-332: 123 of 123 | dcaff98c |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 40 parts (48 wrappers, 40 end with no GUEST_CALL) | 90 | 90 | 87 | 423k | 31% / 42% -> 36% / 42% | cc-89-333: 123 of 123 | d009ff62 |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 40 parts (269 wrappers, 5 end with no GUEST_CALL) | 115 | 110 | 107 | 880k | 51% / 43% -> 57% / 44% | cc-90-334: 123 of 123 | b945fc98 |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 40 parts (179 wrappers, 2 end with no GUEST_CALL) | 115 | 114 | 111 | 710k | 73% / 45% -> 78% / 46% | cc-91-335: 123 of 123 | 8a445135 |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 40 parts (129 wrappers, 1 end with no GUEST_CALL) | 115 | 115 | 89 | 729k | 22% / 49% -> 22% / 49% | cc-92-336: 123 of 123 | 75574af6 |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 40 parts (129 wrappers, 13 end with no GUEST_CALL) | 115 | 113 | 110 | 856k | 22% / 49% -> 23% / 49% | cc-93-337: 123 of 123 | f6137731 |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 40 parts (66 wrappers, 6 end with no GUEST_CALL) | 115 | 106 | 103 | 711k | 23% / 49% -> 24% / 49% | cc-94-338: 123 of 123 | 5abd24d6 |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 123 parts (123 wrappers, 1 end with no GUEST_CALL) | 198 | 185 | 181 | 1.11M | 24% / 49% -> 26% / 50% | cc-95-345: 123 of 123 | 6e839ca8 |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 75 | 64 | 61 | 911k | 26% / 50% -> 0% / 50% | cc-96-346: 123 of 123 | 96f699a1 |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 75 | 63 | 59 | 957k | 0% / 50% -> 2% / 50% | cc-97-354: 123 of 123 | 708c90eb |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 75 | 64 | 61 | 1.00M | 2% / 50% -> 4% / 50% | cc-98-355: 123 of 123 | b43cf0e7 |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 75 | 65 | 62 | 1.07M | 4% / 50% -> 6% / 50% | cc-99-356: 123 of 123 | 6bc94d39 |
| 2026-12-10 | 50 earlier results; idiomatic 25; unwrap 1 parts (1 wrappers, 1 end with no GUEST_CALL) | 76 | 65 | 62 | 1.15M | 6% / 50% -> 8% / 50% | cc-100-357: 123 of 123 | e4dd91c7 |
| 2026-12-11 | 50 earlier results; idiomatic 25; unwrap 7 parts (7 wrappers, 3 end with no GUEST_CALL) | 82 | 80 | 77 | 649k | 8% / 50% -> 9% / 51% | cc-101-358: 123 of 123 | cd6346f1 |
| 2026-12-11 | 50 earlier results; idiomatic 25; unwrap 12 parts (12 wrappers, 2 end with no GUEST_CALL) | 87 | 82 | 79 | 803k | 9% / 51% -> 10% / 51% | cc-102-359: 123 of 123 | acaf2936 |
| 2026-12-11 | 50 earlier results; idiomatic 25; unwrap 7 parts (7 wrappers, 1 end with no GUEST_CALL) | 82 | 77 | 74 | 729k | 10% / 51% -> 11% / 51% | cc-103-360: 123 of 123 | 838ee991 |
| 2026-12-11 | 50 earlier results; idiomatic 25; unwrap 9 parts (18 wrappers, 1 end with no GUEST_CALL) | 84 | 76 | 72 | 817k | 11% / 51% -> 4% / 51% | cc-104-362: 123 of 123 | 99d6513c |
| 2026-12-11 | 50 earlier results; idiomatic 25; unwrap 66 parts (97 wrappers, 8 end with no GUEST_CALL) | 141 | 131 | 128 | 1.07M | 4% / 51% -> 8% / 52% | cc-105-363: 123 of 123 | 0cfcd256 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 31 parts (46 wrappers, 2 end with no GUEST_CALL) | 141 | 126 | 123 | 3.20M | 8% / 52% -> 11% / 53% | cc-106-365: 123 of 123 | ccf17f17 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 43 parts (63 wrappers, 5 end with no GUEST_CALL) | 153 | 137 | 134 | 3.24M | 11% / 53% -> 17% / 54% | cc-107-366: 123 of 123 | fec93fb0 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 46 parts (76 wrappers, 2 end with no GUEST_CALL); structs 150 parts (875 accesses converted, 0 left) | 306 | 288 | 285 | 3.63M | 17% / 54% -> 29% / 55% | cc-108-367: 123 of 123 | b2e7974f5 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 41 parts (70 wrappers, 2 end with no GUEST_CALL); structs 150 parts (792 accesses converted, 127 left) | 301 | 283 | 280 | 3.58M | 30% / 55% -> 33% / 55% | cc-109-368: 123 of 123 | 5d3abded4 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 41 parts (70 wrappers, 2 end with no GUEST_CALL); structs 150 parts (673 accesses converted, 396 left) | 301 | 283 | 280 | 3.60M | 33% / 55% -> 34% / 55% | cc-110-369: 123 of 123 | 524760e34 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 41 parts (70 wrappers, 2 end with no GUEST_CALL); structs 150 parts (398 accesses converted, 341 left) | 301 | 283 | 280 | 3.73M | 34% / 55% -> 37% / 55% | cc-111-370: 123 of 123 | 86fb34c85 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 48 parts (82 wrappers, 2 end with no GUEST_CALL); structs 300 parts (2176 accesses converted, 391 left); struct-sig 40 functions in 30 parts | 488 | 455 | 451 | 5.04M | 37% / 55% -> 60% / 57% | cc-112-372: 123 of 123 | 5b46f4fa0 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 51 parts (89 wrappers, 2 end with no GUEST_CALL); structs 300 parts (953 accesses converted, 510 left); struct-sig 41 functions in 20 parts; casts 300 parts (1485 edits); constants 300 parts (873 literals named) | 1081 | 1029 | 1022 | 5.60M | 12% / 59% -> 34% / 61% | cc-113-373: 123 of 123 | 6acee8792 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 44 parts (80 wrappers, 2 end with no GUEST_CALL); structs 300 parts (594 accesses converted, 411 left); struct-sig 40 functions in 35 parts; casts 300 parts (637 edits); constants 300 parts (324 literals named) | 1089 | 1031 | 1023 | 5.59M | 34% / 61% -> 47% / 62% | cc-114-374: 123 of 123 | 2bc76b990 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 42 parts (71 wrappers, 2 end with no GUEST_CALL); structs 300 parts (1480 accesses converted, 555 left); struct-sig 40 functions in 38 parts; casts 300 parts (565 edits); constants 162 parts (261 literals named) | 952 | 893 | 884 | 5.63M | 2% / 64% -> 3% / 64% | cc-115-375: 123 of 123 | 8b1ec2f0f |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 42 parts (71 wrappers, 2 end with no GUEST_CALL); structs 300 parts (777 accesses converted, 520 left); struct-sig 41 functions in 26 parts; casts 300 parts (302 edits); constants 0 parts (0 literals named) | 778 | 719 | 711 | 5.74M | 4% / 64% -> 7% / 64% | cc-116-376: 123 of 123 | 21f6d52a4 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 41 parts (70 wrappers, 2 end with no GUEST_CALL); structs 300 parts (1706 accesses converted, 664 left); struct-sig 40 functions in 32 parts; casts 300 parts (411 edits); constants 68 parts (116 literals named) | 851 | 797 | 788 | 5.87M | 7% / 64% -> 31% / 67% | cc-117-377: 123 of 123 | e12c889ee |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 4 parts (4 wrappers, 0 end with no GUEST_CALL); ptr-pass 34 parts (35 edits); structs 300 parts (1798 accesses converted, 938 left); struct-sig 41 functions in 24 parts; casts 122 parts (228 edits); constants 27 parts (44 literals named) | 621 | 583 | 569 | 4.48M | 31% / 67% -> 46% / 68% | cc-118-378: 123 of 123 | fa7f30c62 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 4 parts (4 wrappers, 0 end with no GUEST_CALL); ptr-pass 1 parts (1 edits); structs 300 parts (1868 accesses converted, 953 left); struct-sig 41 functions in 21 parts; casts 86 parts (192 edits); constants 13 parts (20 literals named) | 535 | 500 | 474 | 4.05M | 47% / 68% -> 0% / 69% | cc-119-380: 123 of 123 | 0ce4f9353 |
| 2026-12-11 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 3 parts (5 wrappers, 1 end with no GUEST_CALL); ptr-pass 0 parts (0 edits); structs 300 parts (2223 accesses converted, 1179 left); struct-sig 40 functions in 22 parts; casts 70 parts (172 edits); constants 14 parts (30 literals named) | 519 | 479 | 452 | 4.50M | 0% / 69% -> 16% / 71% | cc-120-381: 123 of 123 | 19cde8031 |
| 2026-12-12 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 2 parts (2 wrappers, 0 end with no GUEST_CALL); ptr-pass 0 parts (0 edits); structs 239 parts (2179 accesses converted, 1037 left); struct-sig 40 functions in 31 parts; casts 0 parts (0 edits); constants 0 parts (0 literals named) | 382 | 344 | 317 | 4.43M | 16% / 71% -> 32% / 72% | cc-121-382: 123 of 123 | b8accc902 |
| 2026-12-12 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 5 parts (5 wrappers, 0 end with no GUEST_CALL); ptr-pass 0 parts (0 edits); structs 41 parts (187 accesses converted, 136 left); struct-sig 40 functions in 28 parts; casts 73 parts (204 edits); constants 0 parts (0 literals named) | 257 | 218 | 191 | 4.63M | 32% / 72% -> 49% / 73% | cc-122-383: 123 of 123 | eeaac6ece |
| 2026-12-12 | unwrap 3 parts (3 wrappers, 0 end with no GUEST_CALL) | 3 | 3 | 3 | 0k | 49% / 73% -> 49% / 73% | cc-123-384: 123 of 123 | 9a9e5f298 |
| 2026-12-12 | unwrap 1 parts (1 wrappers, 0 end with no GUEST_CALL) | 1 | 1 | 1 | 0k | 49% / 73% -> 49% / 73% | cc-plynote-1: 123 of 123 | ce0e3c597 |
| 2026-12-12 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 110 | 72 | 62 | 4.39M | 53% / 74% -> 68% / 75% | cc-124-385: 123 of 123 | 67f16611e |
| 2026-12-12 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 5 parts (7 wrappers, 0 end with no GUEST_CALL) | 115 | 72 | 59 | 4.35M | 68% / 75% -> 0% / 76% | cc-125-386: 123 of 123 | ed49c5496 |
| 2026-12-12 | 50 earlier results; idiomatic 60 named (unwrap blockers); unwrap 6 parts (6 wrappers, 1 end with no GUEST_CALL) | 116 | 77 | 64 | 4.28M | 0% / 76% -> 13% / 77% | cc-126-387: 123 of 123 | 12ebf9c43 |
| 2026-12-12 | 50 earlier results; idiomatic 59 named (unwrap blockers); unwrap 12 parts (14 wrappers, 2 end with no GUEST_CALL) | 121 | 88 | 70 | 4.65M | 13% / 77% -> 25% / 78% | cc-127-392: 123 of 123 | 1de455769 |
| 2026-12-12 | 50 earlier results; idiomatic 7 named (unwrap blockers); unwrap 14 parts (17 wrappers, 2 end with no GUEST_CALL) | 71 | 71 | 57 | 669k | 25% / 78% -> 25% / 79% | cc-128-393: 123 of 123 | d300bce98 |
| 2026-12-12 | 50 earlier results; idiomatic 7 named (unwrap blockers); unwrap 1 parts (1 wrappers, 0 end with no GUEST_CALL) | 58 | 58 | 44 | 632k | 25% / 79% -> 25% / 79% | cc-129-394: 123 of 123 | 333d7a5e1 |
| 2026-12-12 | 50 earlier results; idiomatic 7 named (unwrap blockers); unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 57 | 57 | 43 | 606k | 25% / 79% -> 26% / 79% | cc-130-395: 123 of 123 | c570e778e |
| 2026-12-12 | 50 earlier results; idiomatic 7 named (unwrap blockers); unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 57 | 57 | 43 | 604k | 26% / 79% -> 26% / 79% | cc-131-396: 123 of 123 | 6f12affc3 |
| 2026-12-12 | 50 earlier results; idiomatic 7 named (unwrap blockers); unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 57 | 57 | 42 | 597k | 26% / 79% -> 26% / 79% | cc-132-400: 123 of 123 | bdad80312 |
| 2026-12-12 | 50 earlier results; idiomatic 7 named (unwrap blockers); unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 57 | 57 | 38 | 1.36M | 26% / 79% -> 0% / 79% | cc-133-414: 123 of 123 | 3e9b4871e |
| 2026-12-12 | 50 earlier results; idiomatic 7 named (unwrap blockers); unwrap 3 parts (4 wrappers, 0 end with no GUEST_CALL) | 60 | 60 | 27 | 717k | 0% / 79% -> 0% / 79% | cc-134-415: 123 of 123 | c5c4bbbc9 |
| 2026-12-12 | 50 earlier results; idiomatic 7 named (unwrap blockers); unwrap 7 parts (7 wrappers, 1 end with no GUEST_CALL) | 64 | 64 | 7 | 717k | 0% / 79% -> 0% / 79% | cc-135-416: 123 of 123 | 7a5e00a13 |
| 2026-12-12 | 50 earlier results (7 skipped: install refused, files unchanged; 43 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 4 parts (4 wrappers, 3 end with no GUEST_CALL) | 61 | 61 | 54 | 685k | 2% / 79% -> 2% / 79% | cc-150-417: 123 of 123 | df43cd80d |
| 2026-12-12 | 50 earlier results (6 skipped: install refused, files unchanged; 43 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 5 parts (5 wrappers, 0 end with no GUEST_CALL) | 62 | 62 | 5 | 658k | 2% / 79% -> 2% / 79% | cc-151-418: 123 of 123 | 885a6aabe |
| 2026-12-12 | 50 earlier results (7 skipped: install refused, files unchanged; 93 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 4 parts (4 wrappers, 1 end with no GUEST_CALL) | 61 | 61 | 53 | 1.02M | 2% / 79% -> 2% / 79% | cc-152-419: 123 of 123 | 32ffa2f35 |
| 2026-12-12 | 50 earlier results (3 skipped: install refused, files unchanged; 93 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 7 parts (7 wrappers, 0 end with no GUEST_CALL) | 64 | 64 | 9 | 983k | 2% / 79% -> 2% / 79% | cc-153-420: 123 of 123 | 01bc96910 |
| 2026-12-12 | 50 earlier results (51 skipped: install refused, files unchanged; 93 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 2 parts (2 wrappers, 1 end with no GUEST_CALL) | 59 | 59 | 48 | 768k | 2% / 79% -> 2% / 79% | cc-154-421: 123 of 123 | 38f20528b |
| 2026-12-12 | 50 earlier results (49 skipped: install refused, files unchanged; 93 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 9 parts (9 wrappers, 0 end with no GUEST_CALL) | 66 | 66 | 53 | 721k | 2% / 79% -> 3% / 79% | cc-155-422: 123 of 123 | 69fab74c2 |
| 2026-12-12 | 50 earlier results (8 skipped: install refused, files unchanged; 95 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 57 | 57 | 50 | 826k | 3% / 79% -> 3% / 79% | cc-156-423: 123 of 123 | 1689e8e05 |
| 2026-12-12 | 50 earlier results (3 skipped: install refused, files unchanged; 95 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 15 parts (21 wrappers, 1 end with no GUEST_CALL) | 72 | 72 | 60 | 814k | 3% / 79% -> 3% / 79% | cc-157-424: 123 of 123 | 90bbc0586 |
| 2026-12-12 | 50 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 57 | 57 | 49 | 768k | 3% / 79% -> 0% / 79% | cc-158-425: 123 of 123 | 0952da353 |
| 2026-12-12 | 50 earlier results (3 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 23 parts (23 wrappers, 1 end with no GUEST_CALL) | 80 | 80 | 68 | 786k | 0% / 79% -> 0% / 79% | cc-159-426: 123 of 123 | cd7c4e342 |
| 2026-12-12 | 50 earlier results (6 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 19 parts (21 wrappers, 1 end with no GUEST_CALL) | 76 | 76 | 66 | 969k | 0% / 79% -> 0% / 79% | cc-160-427: 123 of 123 | 5cc459b6e |
| 2026-12-12 | 50 earlier results (2 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 8 parts (9 wrappers, 2 end with no GUEST_CALL) | 65 | 65 | 52 | 804k | 0% / 79% -> 0% / 79% | cc-161-428: 123 of 123 | 788cc3897 |
| 2026-12-12 | 50 earlier results (7 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 3 parts (3 wrappers, 0 end with no GUEST_CALL) | 60 | 60 | 52 | 734k | 1% / 79% -> 1% / 79% | cc-162-429: 123 of 123 | 21428da19 |
| 2026-12-12 | 50 earlier results (6 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 17 parts (17 wrappers, 0 end with no GUEST_CALL) | 74 | 74 | 63 | 785k | 1% / 79% -> 1% / 79% | cc-163-430: 123 of 123 | 803b89764 |
| 2026-12-12 | 50 earlier results (7 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 15 parts (16 wrappers, 4 end with no GUEST_CALL) | 72 | 72 | 61 | 766k | 1% / 79% -> 1% / 79% | cc-164-439: 123 of 123 | e0d7cbda9 |
| 2026-12-12 | 50 earlier results (6 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 6 parts (7 wrappers, 0 end with no GUEST_CALL) | 63 | 63 | 52 | 803k | 2% / 79% -> 2% / 79% | cc-165-440: 123 of 123 | c7d7b173c |
| 2026-12-12 | 50 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 11 parts (12 wrappers, 2 end with no GUEST_CALL) | 68 | 68 | 59 | 924k | 2% / 79% -> 2% / 79% | cc-166-441: 123 of 123 | d82b91481 |
| 2026-12-12 | 50 earlier results (3 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 35 parts (35 wrappers, 4 end with no GUEST_CALL) | 92 | 92 | 77 | 892k | 2% / 79% -> 0% / 79% | cc-167-454: 123 of 123 | 8b823a57d |
| 2026-12-12 | 50 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 56 parts (59 wrappers, 4 end with no GUEST_CALL) | 113 | 113 | 103 | 788k | 0% / 79% -> 0% / 79% | cc-168-455: 123 of 123 | 69a14ad29 |
| 2026-12-12 | 50 earlier results (5 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 18 parts (19 wrappers, 7 end with no GUEST_CALL) | 75 | 75 | 56 | 892k | 0% / 79% -> 2% / 80% | cc-169-491: 123 of 123 | abb3a5241 |
| 2026-12-14 | 50 earlier results (6 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 26 parts (30 wrappers, 5 end with no GUEST_CALL) | 83 | 83 | 69 | 766k | 5% / 87% -> 5% / 87% | cc-170-492: 123 of 123 | d2a0a00c3 |
| 2026-12-14 | 50 earlier results (7 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 4 parts (4 wrappers, 0 end with no GUEST_CALL) | 61 | 61 | 49 | 792k | 5% / 87% -> 5% / 87% | cc-171-493: 123 of 123 | 8555a7be8 |
| 2026-12-14 | 28 earlier results (7 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 9 parts (10 wrappers, 2 end with no GUEST_CALL) | 44 | 44 | 32 | 574k | 5% / 87% -> 5% / 87% | cc-172-494: 123 of 123 | 14d68f50d |
| 2026-12-14 | 4 earlier results (11 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 5 parts (5 wrappers, 0 end with no GUEST_CALL) | 16 | 16 | 8 | 376k | 5% / 87% -> 7% / 87% | cc-173-495: 123 of 123 | 9fa77655b |
| 2026-12-14 | 5 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 12 | 12 | 3 | 379k | 7% / 87% -> 7% / 87% | cc-174-496: 123 of 123 | 3100cd5a4 |
| 2026-12-14 | 3 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 10 | 10 | 3 | 343k | 7% / 87% -> 7% / 87% | cc-175-497: 123 of 123 | bb2213eb7 |
| 2026-12-14 | 3 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); idiomatic 7 named (unwrap blockers); unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 10 | 10 | 3 | 343k | 7% / 87% -> 8% / 88% | cc-176-498: 123 of 123 | c4ac0b0d0 |
| 2026-12-14 | 3 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 1 parts (1 wrappers, 0 end with no GUEST_CALL) | 44 | 20 | 17 | 1.13M | 9% / 88% -> 12% / 88% | cc-177-499: 123 of 123 | a95e6197e |
| 2026-12-14 | 2 earlier results (13 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 42 | 11 | 9 | 1.21M | 12% / 88% -> 17% / 88% | cc-178-500: 123 of 123 | 867741cdc |
| 2026-12-14 | object_sprite() pass (no model): cport/include/game.h gets object_sprite() and object_sprite_offset(); 17 functions of sprite.c and sprite_8002F2C.c reach the sprite block through them instead of casting object + (TypeAndSpriteOffset & 0xF0); sprite_setSubEntryPaletteBank_800304A names byte 0x15 ObjectSprite.OamAttributes (batch 178 had BattleObject.FuturePanelY) | 0 | 0 | 17 | 0 | 18% / 89% | objspr-1: 123 of 123 | the commit that adds this row |
| 2026-12-14 | 4 earlier results (11 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 1 parts (1 wrappers, 1 end with no GUEST_CALL) | 45 | 21 | 17 | 1.00M | 0% / 89% -> 4% / 89% | cc-179-501: 123 of 123 | ef606172d |
| 2026-12-14 | 7 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 47 | 19 | 12 | 1.15M | 4% / 89% -> 7% / 89% | cc-180-502: 123 of 123 | 14e44454c |
| 2026-12-14 | 1 earlier results (14 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 1 parts (1 wrappers, 1 end with no GUEST_CALL) | 42 | 16 | 15 | 1.11M | 7% / 89% -> 11% / 89% | cc-181-503: 123 of 123 | 15598d2fc |
| 2026-12-14 | 7 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 47 | 23 | 16 | 1.10M | 11% / 89% -> 14% / 90% | cc-182-504: 123 of 123 | 3112357b9 |
| 2026-12-15 | 2 earlier results (13 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 42 | 19 | 17 | 1.04M | 14% / 90% -> 17% / 90% | cc-183-505: 123 of 123 | 30c294ce1 |
| 2026-12-15 | 3 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 43 | 18 | 15 | 1.08M | 17% / 90% -> 21% / 90% | cc-184-506: 123 of 123 | 2f3dedd11 |
| 2026-12-15 | 4 earlier results (11 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 44 | 25 | 21 | 1.06M | 21% / 90% -> 24% / 91% | cc-185-507: 123 of 123 | d4811fdc2 |
| 2026-12-15 | 7 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 47 | 23 | 16 | 1.12M | 24% / 91% -> 27% / 0% | cc-186-508: 123 of 123 | 51f0fe9f6 |
| 2026-12-15 | 5 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 45 | 16 | 11 | 1.37M | 27% / 0% -> 31% / 0% | cc-187-509: 123 of 123 | 7dfb5c669 |
| 2026-12-15 | 6 earlier results (9 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 46 | 23 | 17 | 1.29M | 3% / 1% -> 7% / 2% | cc-188-510: 123 of 123 | 22194d7c5 |
| 2026-12-15 | 5 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 1 parts (1 wrappers, 1 end with no GUEST_CALL) | 46 | 29 | 23 | 1.09M | 7% / 2% -> 10% / 2% | cc-189-515: 123 of 123 | 2d1d35981 |
| 2026-12-15 | 7 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 47 | 30 | 22 | 1.13M | 10% / 2% -> 13% / 2% | cc-190-522: 123 of 123 | 505ac48af |
| 2026-12-15 | 1 earlier results (14 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 1 parts (1 wrappers, 1 end with no GUEST_CALL) | 42 | 25 | 24 | 996k | 13% / 2% -> 16% / 2% | cc-191-523: 123 of 123 | 012b3aa29 |
| 2026-12-15 | 4 earlier results (11 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 44 | 18 | 14 | 1.30M | 16% / 2% -> 0% / 3% | cc-192-524: 123 of 123 | 9d8f5a781 |
| 2026-12-15 | 1 earlier results (14 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 41 | 14 | 12 | 1.31M | 0% / 3% -> 5% / 3% | cc-193-525: 123 of 123 | 6c1c630c3 |
| 2026-12-15 | 4 earlier results (11 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 44 | 8 | 4 | 1.84M | 5% / 3% -> 22% / 4% | cc-194-526: 123 of 123 | 33de6f59c |
| 2026-12-15 | 7 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 47 | 21 | 14 | 1.80M | 22% / 4% -> 32% / 5% | cc-195-527: 123 of 123 | a8d264ca3 |
| 2026-12-15 | 7 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 47 | 17 | 9 | 2.19M | 33% / 5% -> 47% / 6% | cc-196-528: 123 of 123 | 15089939e |
| 2026-12-15 | Shared-constants dedup batch (tools/dedup_constants.py apply, goal item 6b): duplicate local names on single-meaning fields 88 -> 0 (67 duplicated a shared name, 21 a value other parts named differently); 4 new groups, 2 groups retired for bn6f's OBJECT_FLAG_* bits | 88 | 88 | 88 | 0 | 47% / 6% | dedup-0-529: 123 of 123 | (this commit) |
| 2026-12-15 | 10 earlier results (5 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 50 | 25 | 14 | 2.09M | 53% / 7% -> 2% / 8% | cc-197-536: 123 of 123 | 48c011056 |
| 2026-12-15 | 4 earlier results (11 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 44 | 20 | 16 | 1.75M | 2% / 8% -> 10% / 9% | cc-198-537: 123 of 123 | 7f5c34190 |
| 2026-12-15 | 1 earlier results (14 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 41 | 28 | 27 | 1.28M | 10% / 9% -> 17% / 9% | cc-199-538: 123 of 123 | dac2b37d1 |
| 2026-12-15 | 7 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 47 | 42 | 35 | 819k | 17% / 9% -> 19% / 10% | cc-200-539: 123 of 123 | e3b803c41 |
| 2026-12-15 | 3 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 43 | 38 | 35 | 945k | 19% / 10% -> 21% / 10% | cc-201-540: 123 of 123 | 989a829b7 |
| 2026-12-15 | 8 earlier results (7 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 48 | 43 | 35 | 814k | 22% / 10% -> 25% / 10% | cc-202-541: 123 of 123 | e440f09d1 |
| 2026-12-15 | 3 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL) | 43 | 42 | 38 | 677k | 25% / 10% -> 27% / 10% | cc-203-542: 123 of 123 | c727fe666 |
| 2026-12-15 | 8 earlier results (7 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 34, asm32.s 4, reqBBS.s 1, asm37_1.s 1 | 88 | 85 | 77 | 1.88M | 27% / 10% -> 31% / 11% | cc-204-543: 123 of 123 | cc1261ab8 |
| 2026-12-15 | 7 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 2 parts (2 wrappers, 0 end with no GUEST_CALL); new asm32.s 1, asm31.s 39 | 89 | 75 | 66 | 2.95M | 31% / 11% -> 0% / 11% | cc-205-544: 123 of 123 | c7692c0a5 |
| 2026-12-15 | 5 earlier results (11 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 4 parts (4 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 89 | 85 | 78 | 2.03M | 0% / 11% -> 5% / 12% | cc-206-550: 123 of 123 | 6d3df583f |
| 2026-12-15 | 7 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 87 | 82 | 75 | 2.56M | 5% / 12% -> 10% / 12% | cc-207-551: 123 of 123 | bf6b4c9f7 |
| 2026-12-15 | 5 earlier results (11 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 85 | 71 | 66 | 3.07M | 10% / 12% -> 17% / 13% | cc-208-552: 123 of 123 | f310ec31e |
| 2026-12-15 | 6 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm37_0.s 1, asm31.s 39 | 86 | 70 | 63 | 3.49M | 17% / 13% -> 25% / 14% | cc-209-553: 123 of 123 | 67d9dfb08 |
| 2026-12-15 | 5 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 85 | 65 | 58 | 3.28M | 26% / 14% -> 34% / 14% | cc-210-554: 123 of 123 | 809262316 |
| 2026-12-15 | 9 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 89 | 76 | 64 | 3.10M | 34% / 14% -> 9% / 15% | cc-211-555: 123 of 123 | 1e2f120f2 |
| 2026-12-16 | 6 earlier results (14 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm32.s 1, asm31.s 39 | 86 | 64 | 58 | 3.42M | 11% / 15% -> 20% / 16% | cc-212-556: 123 of 123 | 7a5f91521 |
| 2026-12-16 | 6 earlier results (14 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 86 | 70 | 61 | 3.28M | 20% / 16% -> 0% / 17% | cc-213-563: 123 of 123 | 1cc64b324 |
| 2026-12-16 | 12 earlier results (9 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 92 | 66 | 55 | 3.68M | 0% / 17% -> 10% / 18% | cc-214-564: 123 of 123 | 815acb4d8 |
| 2026-12-16 | 2 earlier results (17 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 82 | 58 | 56 | 2.64M | 10% / 18% -> 20% / 19% | cc-215-565: 123 of 123 | d238b75a5 |
| 2026-12-16 | 9 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 89 | 74 | 64 | 1.94M | 21% / 19% -> 25% / 19% | cc-216-566: 123 of 123 | cdd60a827 |
| 2026-12-16 | 8 earlier results (11 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 88 | 62 | 53 | 2.79M | 25% / 19% -> 31% / 20% | cc-217-567: 123 of 123 | c37fe5de7 |
| 2026-12-16 | 9 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 89 | 65 | 56 | 2.38M | 31% / 20% -> 0% / 20% | cc-218-568: 123 of 123 | 85c8e44c5 |
| 2026-12-16 | 5 earlier results (14 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 85 | 63 | 58 | 2.94M | 0% / 20% -> 11% / 21% | cc-219-569: 123 of 123 | ba55114b1 |
| 2026-12-16 | 11 earlier results (8 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm32.s 1, asm31.s 39 | 91 | 62 | 50 | 2.81M | 11% / 21% -> 23% / 22% | cc-220-576: 123 of 123 | a6177a905 |
| 2026-12-16 | 7 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 87 | 55 | 47 | 2.97M | 23% / 22% -> 37% / 22% | cc-221-585: 123 of 123 | 6ab9e0647 |
| 2026-12-16 | 6 earlier results (13 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 86 | 58 | 52 | 2.64M | 0% / 22% -> 10% / 23% | cc-222-586: 123 of 123 | ebd107b2a |
| 2026-12-16 | 9 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 89 | 64 | 54 | 2.97M | 10% / 23% -> 19% / 24% | cc-223-594: 123 of 123 | 782a239c5 |
| 2026-12-16 | 9 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 89 | 52 | 42 | 3.10M | 19% / 24% -> 28% / 25% | cc-224-596: 123 of 123 | 6267dd9ab |
| 2026-12-16 | 8 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm31.s 40 | 88 | 48 | 39 | 3.30M | 28% / 25% -> 0% / 25% | cc-225-602: 123 of 123 | 171d2f90e |
| 2026-12-16 | 8 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new dat31.s 6, asm32.s 34 | 88 | 60 | 51 | 2.81M | 0% / 25% -> 8% / 26% | cc-226-603: 123 of 123 | ff2c378e1 |
| 2026-12-16 | 4 earlier results (16 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm32.s 40 | 84 | 62 | 52 | 2.38M | 8% / 26% -> 14% / 27% | cc-227-604: 123 of 123 | 6d2e5a02d |
| 2026-12-16 | 6 earlier results (20 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm32.s 40 | 86 | 56 | 49 | 2.65M | 14% / 27% -> 21% / 27% | cc-228-605: 123 of 123 | daaab0e96 |
| 2026-12-16 | 17 earlier results (10 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm32.s 40 | 97 | 84 | 67 | 2.06M | 21% / 27% -> 24% / 27% | cc-229-606: 123 of 123 | d5fff726c |
| 2026-12-17 | 5 earlier results (22 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm32.s 40 | 85 | 74 | 68 | 1.40M | 24% / 27% -> 0% / 28% | cc-230-616: 123 of 123 | 8e97a00d8 |
| 2026-12-17 | 15 earlier results (12 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm32.s 21, asm33.s 19 | 95 | 61 | 44 | 2.72M | 0% / 28% -> 8% / 28% | cc-231-617: 123 of 123 | 763d0b4b9 |
| 2026-12-17 | 4 earlier results (25 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 1 parts (1 wrappers, 0 end with no GUEST_CALL); new asm33.s 5, asm36.s 35 | 85 | 56 | 52 | 2.37M | 8% / 28% -> 14% / 29% | cc-232-618: 123 of 123 | dcadcd651 |
| 2026-12-17 | 6 earlier results (23 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new asm37_1.s 1, asm36.s 2, asm37_0.s 10, reqBBS.s 27 | 86 | 55 | 49 | 2.16M | 14% / 29% -> 20% / 29% | cc-233-619: 123 of 123 | 64b47b094 |
| 2026-12-17 | 0 earlier results (29 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 3 parts (3 wrappers, 0 end with no GUEST_CALL); new reqBBS.s 10, asm37_1.s 30 | 83 | 51 | 51 | 2.18M | 20% / 29% -> 26% / 30% | cc-234-620: 123 of 123 | 4a7f10195 |
| 2026-12-17 | 3 earlier results (26 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 3 parts (3 wrappers, 0 end with no GUEST_CALL); new asm37_1.s 17 | 63 | 30 | 27 | 1.76M | 26% / 30% -> 32% / 31% | cc-235-621: 123 of 123 | a4298e65b |
| 2026-12-17 | 0 earlier results (29 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 40 | 10 | 10 | 1.29M | 32% / 31% -> 6% / 31% | cc-236-622: 123 of 123 | d4c73f8c4 |
| 2026-12-17 | 5 earlier results (24 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 45 | 18 | 13 | 1.69M | 6% / 31% -> 11% / 31% | cc-237-623: 123 of 123 | ab4161d47 |
| 2026-12-17 | 11 earlier results (18 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 51 | 18 | 7 | 1.96M | 11% / 31% -> 17% / 32% | cc-238-624: 123 of 123 | 1ff3af373 |
| 2026-12-17 | 0 earlier results (29 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 40 | 12 | 12 | 1.57M | 17% / 32% -> 23% / 32% | cc-239-625: 123 of 123 | 4bcbc8ce6 |
| 2026-12-17 | 1 earlier results (28 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 41 | 22 | 21 | 1.36M | 23% / 32% -> 27% / 33% | cc-240-626: 123 of 123 | 93c03312c |
| 2026-12-17 | 7 earlier results (22 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 47 | 26 | 19 | 1.84M | 27% / 33% -> 34% / 33% | cc-241-627: 123 of 123 | ea46b11e4 |
| 2026-12-17 | 3 earlier results (26 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 43 | 11 | 7 | 1.68M | 34% / 33% -> 0% / 34% | cc-242-633: 123 of 123 | 09f737ab2 |
| 2026-12-17 | 1 earlier results (28 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 41 | 8 | 7 | 1.69M | 0% / 34% -> 10% / 34% | cc-243-634: 123 of 123 | 627e55734 |
| 2026-12-17 | 0 earlier results (29 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 40 | 11 | 11 | 1.71M | 10% / 34% -> 19% / 35% | cc-244-635: 123 of 123 | 52ac6db2b |
| 2026-12-17 | 2 earlier results (27 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 42 | 9 | 7 | 1.77M | 19% / 35% -> 28% / 35% | cc-245-636: 123 of 123 | a3ea98387 |
| 2026-12-17 | 0 earlier results (29 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 40 | 6 | 6 | 1.65M | 28% / 35% -> 36% / 36% | cc-246-637: 123 of 123 | 84f6d729a |
| 2026-12-17 | 1 earlier results (28 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 41 | 22 | 21 | 1.28M | 36% / 36% -> 44% / 37% | cc-247-638: 123 of 123 | 022381590 |
| 2026-12-17 | 4 earlier results (25 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 44 | 37 | 32 | 1.24M | 44% / 37% -> 0% / 37% | cc-248-643: 123 of 123 | 76eb2b3f6 |
| 2026-12-17 | 4 earlier results (25 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 44 | 11 | 7 | 1.94M | 0% / 37% -> 9% / 38% | cc-249-644: 123 of 123 | 23d250fd1 |
| 2026-12-17 | 13 earlier results (16 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 53 | 30 | 17 | 1.93M | 9% / 38% -> 15% / 38% | cc-250-645: 123 of 123 | 31b5eb3f5 |
| 2026-12-17 | 0 earlier results (29 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 40 | 15 | 15 | 1.66M | 15% / 38% -> 23% / 39% | cc-251-646: 123 of 123 | 4f8360384 |
| 2026-12-17 | 4 earlier results (25 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 44 | 21 | 17 | 1.67M | 23% / 39% -> 28% / 39% | cc-252-647: 123 of 123 | 648370b1d |
| 2026-12-17 | 16 earlier results (13 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new ; retried on codex:gpt-6.3-astra:low 40 (failed before on other rungs) | 96 | 57 | 40 | 4.30M | 28% / 39% -> 39% / 40% | cc-253-648: 123 of 123 | 193d2150f |
| 2026-12-17 | 4 earlier results (25 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new ; retried on codex:gpt-6.3-astra:low 40 (failed before on other rungs) | 34 | 21 | 17 | 1.33M | 39% / 40% -> 43% / 41% | cc-254-649: 123 of 123 | 53e03cf60 |
| 2026-12-17 | 4 earlier results (25 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 44 | 20 | 14 | 1.65M | 43% / 41% -> 0% / 41% | cc-255-652: 123 of 123 | 3f45e223e |
| 2026-12-17 | 4 earlier results (25 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 44 | 18 | 14 | 2.13M | 0% / 41% -> 8% / 42% | cc-256-653: 123 of 123 | 8698f2f69 |
| 2026-12-17 | 11 earlier results (18 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 51 | 29 | 18 | 1.96M | 8% / 42% -> 14% / 42% | cc-257-654: 123 of 123 | 9dbf454b7 |
| 2026-12-17 | 3 earlier results (26 skipped: install refused, files unchanged; 0 retypes of parts no longer in register form); retype 0; idiomatic 40; unwrap 0 parts (0 wrappers, 0 end with no GUEST_CALL); new  | 43 | 15 | 12 | 1.72M | 14% / 42% -> 20% / 43% | cc-258-655: 123 of 123 | PENDING-258 |
Notes
- Quota (5-hour / weekly, `tools/claude_usage.sh`): from retype batch 3 on the meter was read once per batch, at its commit; "before" is the reading at the commit of the batch run just before it (for batch 15, pilot part 2).
- The ow_player pilot: owMapObject_handlePlayerInteract_809D9E0 passed its 40 captured calls and failed 21 routes; it was taken out.
- Retype batch 1: haiku passed all 40 (the first 120 retype functions: 118 by haiku, 2 by sonnet). The lint baseline went
  down by 40 keys and 40 rows left tools/abi/retype_queue.tsv.
- Retype batch 2: the first suite (retype-2, 40 installed) failed beastsp_r1, r2b, r2c, r6a, story1 and scn_w4m_mail.
  The route maps show story1 and scn_w4m_mail enter only four of the 40 (battle_checkSubFlags_8128280, sub_8127FE4,
  fieldEntityTileAnimTick_8127F54, replaySpriteFrames_811F24C, all passing their captured calls); they were taken out
  (`uninstall` puts the register-form part back), story1, scn_w4m_mail and beastsp_r2b then passed (retype-2b), and the
  full suite on the final tree passed (retype-2c, 123 of 123, 0 failed). The other 36 rows left the queue.
- Retype batch 8 (270af716): three functions were taken out. The gate's preserves check (tools/abi/preserves.py) failed on
  sub_811A4DC and sub_811A640, whose typed forms leave r4/r6/r7 changed (farm.py's test does not see it); and
  chatbox_80416F0 hangs beastsp_r1 at game frame 62720 (also beastsp_r2c, beastsp_r2d), found by halving the 22
  batch-8 functions that route runs, with a clean build at each step (bis8-1 to bis8-5). Early suite and bisect runs of this batch were done
  on incremental builds on the spare and some on game files extracted from git (old file times), so a stale object file was
  possible; from then on every suite starts with `rm -rf cport/build`. Committed HEAD (batch 7) passed those routes on a clean
  build (clean-head), and retype-8 (clean build, full, 123 of 123) is also the clean-build full run of everything through batch 8.
- Commit 55086a9d ("Retype batch 9") holds only a wrong log row: the install step had crashed (a result reset marked failed conversions as passed),
  nothing was installed and the suite ran on batch 8's tree. The row is removed; batch 9 is committed again below.
- Retype batch 11: the gate's preserves check failed on battle_main_8007800, chatbox_event163Progress_81273B4,
  paintMapEventTileBlock_81273F0 and sub_813CBCC (typed forms that leave r4 to r6 changed, which farm.py's test does not
  see); they were taken out and the batch ran again (clean build, full suite).
- Retype batch 12: the gate's preserves check failed on CopyWords and CopyByEightWords (the typed forms may leave the v flag
  changed where the original never writes it); they were taken out and the batch ran again (clean build, full suite).
- Retype batch 13: the gate's preserves check failed on event_runArmedCallback_80024AE (r4, r6, r7 may change); taken out,
  the batch ran again (clean build, full suite).
- Pilot, part 2: 12 of the 25 passing functions were not installed: 11 define a callee wrapper (`call_NAME`) that
  another part of the same file already defines, which the layout check refuses; startScreen_AnimatePressStart_803E938
  failed the gate's preserves check (r4). The pilot now has 33 installed functions (21 + 12).
- Commit 13b458f4 ("Convert+retype batch 16") holds only a wrong log row: its install call raised on a wrapper-name clash
  (a C name defined twice in one file) before installing anything, and the batch counted as passed. Its row says 0 installed. The
  clash is fixed in tools/claude_convert.py (names get a suffix against the parts already in the file; a remaining clash drops the
  cited names instead of raising) and the consumer now installs retype and new names in separate calls and does not run a suite or commit
  when nothing was installed. The next batch is 17.
- Batch 24 (last night's 78 results; the run stopped at 02:00 before it committed). Taken out, one line each:
  - rfu_STC_REQ_callback: the gate's preserves check (may leave a callee-saved register changed), 2026-12-08 01:44.
  - ai_spawnPatternObjects: broke scn_w4b_bxa_tom, scn_w4b_bxa_tengu, scn_w4b_bxa_dustf3 and scn_n_r4_ai18 (bisect, 02:17).
  - aiAttack_walkForwardThenAttack_80ED7A2: broke beastsp_r2b (bisect bis-24-3 to bis-24-7, 03:54).
  - The 78 were ready/rt-116 (40 retype) and ready/cv-6 (38 new), now in build-claude-convert/_batch/batch24-78.names.
    47 are in 5927848f (45 of them still marked installed, with SWI_Div and STWI_init_timer).
  - SWI_CpuSet and SWI_CpuFastSet passed farm.test and are not installed: they are in the stock that `batch --stock` installs.
  - The 28 chatbox, link and timer functions (chatbox_F3_control and others) did not fail: the wind-down at 02:00 uninstalled
    them with `claude_convert.py uninstall`, whose result note always reads "the route suite failed with it installed".
    On 2026-12-08 05:35 they went back to the stock (passed, not installed); a stock batch installs them or takes them out.
- Batch 25 (the 31 cust-screen functions, 0x8026000 to 0x8029FFF). Taken out, one line each:
  - battle_customScreenConfirmSelectedChip: farm.test's preserves check (may leave r6 changed) before install.
  - custMenuSomeHandler_8028B74: hangs or differs on beastsp_r1, r9, r6a, r2a and most long and scenario routes (bisect, 04:25).
  - battle_custMenuTickPlayerChipCursor_8026F1A: hangs or differs on beastsp_r1, r9, r6a and others (bisect, 04:45).
- Batch 26 (2026-12-08): the old bisect put each half back after its run, so with two culprits it blamed the last name;
  ai_checkAttackTargetPanelState, ai_chargeShotAttackStep and battleObject_beastSpInit_811E18C were blamed that way and
  went back in. Fixed in bb331dc5. Real culprits: MapScriptCmd_call_native_function and
  StoreMapScriptsThenRunOnInitMapScript (they broke beastsp_r1, r2a, r2b and r2c). 61 ai_* and 21 battleObject_* results
  are held for small-group retries (build-claude-convert/_batch/held-ai-attack.names, held-beast-battleobject.names).
- Batch 27: culprits battleObject_dispatchActionHandler_801B394, battleObject_spawnHitEffectAtPanel_801A100 and
  battleObject_landOnDestinationPanel_8016D8C (beastsp and scenario routes).
- Batch 28 (141 results, not committed): four named culprits (battleObject_updateHPMeters_801C168,
  battle_drawChipCountsOAM_801C082, battleObject_updateDispatcher_8118BA4, battle_beastOutApplyCrossChanges_813C06C), yet
  beastsp_r1 kept failing at the same checkpoint (game frame 87000, same hashes in check/cc-28-116 and cc-28-125), so
  the bisect's single-cause assumption did not hold for it. The 141 went back to the stock and the loop restarted with
  30 functions per batch; the four are on build-claude-convert/_batch/retry-old-culprits.names.
- Retype batches 174 (3100cd5a), 175 (bb2213eb) and 176 (c4ac0b0d) hold only their log rows: their "3 installed"
  (SWI_CpuSet, SWI_CpuFastSet, battle_endTurnMarkActed_8017888) were stored results identical to the parts already in
  the tree, so the install changed no file and reconcile marked them not installed again before the next batch. The
  install now refuses such a result ("the passing attempt is the part as it is in the tree"), and the stock step
  skips it from then on. Repro: `git show --stat 3100cd5a bb2213eb c4ac0b0d` lists only this file.
- The object_sprite() pass: the build links with -flto, so its .o files hold no machine code; compared without LTO (-Os), sprite_8002F2C.c is byte-identical and sprite.c differs only where `(x >> 4) << 4` became `x & 0xF0` on a byte, and in register choice. The suite objspr-1 ran on the tree before the palette-bank naming fix; the tree with it builds the same ROM (sha1 7e20ff5a17896d276e704bc193395550db24e2b0). Repro: `./build.sh && sha1sum cport/build/bn6f_lifted.gba` on the spare.
- The shared-constants dedup batch: `python3 tools/dedup_constants.py count` printed 67 shared + 21 multi duplicates before and 0 + 0 after. Per-object fields (CurAction, CurAnim, Timer, CurPhase, Param1 ...; 698 local names) keep their local names: a value there means something different per object (user decision 2026-12-15). Retired: symbols/constants/BattleObject_Flags.yaml and ObjectHeader_Flags.yaml, whose names contradicted bn6f (BattleObject.Flags is ObjectHeader.Flags, bn6f/include/structs/BattleObject.inc:24; 0x02 is OBJECT_FLAG_VISIBLE, not a wait flag); their 32 uses became bn6f's bit names. bn6f recomp_constants.inc changed only in .equiv lines no assembly uses: `make` prints `bn6f.gba: OK`.
- Guest direct calls, checked one by one (2026-12-16): after e5d4caf8b made `uses_guest` follow a typed function's
  callees, 56 installed calls went to a callee now marked guest. 15 already go through a register-form wrapper, 1 is a
  renamed duplicate, 33 keep their direct call (the old wrapper set no register, the contract input is only a
  `push {r4-r7}` save, or the read is a `swi_call` result or a saved-and-restored register) and 7 got their register-form
  wrapper back: apply_hit_modifiers (2), battleObject_markUsedAction (3), update_paused_object_sprite (1) and
  detach_related_object_dispatch (1). In all 7 the callee's tree reads R5, the object, through a GUEST_CALL or
  GUEST_CALL_ADDR, and the direct call no longer set it. Suite guest-calls-0-1 on the spare: 123 of 123 routes passed. Each pair, its verdict and
  the reason: `build-claude-convert/_unwrap/guest-direct-calls-20261216.tsv`; repro of the counts:
  `cut -f5 build-claude-convert/_unwrap/guest-direct-calls-20261216.tsv | sort | uniq -c`.
