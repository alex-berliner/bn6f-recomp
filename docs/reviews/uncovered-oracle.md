# Readable code no route runs: difftest and CPU oracle on synthetic inputs

Goal: find port bugs in the readable functions' paths that none of the 17 recorded routes executes (so
lockstep never checks them), with the existing dynamic tools: the block-coverage build and fuzzer
(`tools/blockcov`), the host difftest (readable vs lifted original) and the CPU oracle (readable vs the
original on mGBA). No asm was re-reviewed by reading to find candidates; reading was used only to explain
the differences the tools reported.

Tool: `tools/blockcov/uncovered.py` (new; built on `tools/blockcov/blockcov.py`):
`uncovered.py routes` maps the route profiles onto the readable functions' blocks, `uncovered.py run` puts each
such function through the checks and the fuzzer. Local, 4 jobs; desktop-ubuntu was not needed.

## What no route runs

The route profiles `tools/traces/coverage/*.prof` (PCs the original executes; made 2026-10-08 to 10-24,
after the last re-recording of each trace, so current) cover 16 routes; `title_mash_a` had none, so it was
made (`mgba_run --profile-game 0 8000` on its trace, 30 s). Blocks are the lifted originals' basic blocks
(`tools/blockcov/instrument.py`: entry, branch targets, fall-through after a conditional branch).

| | count |
|---|---|
| readable functions (with a lifted original) | 3345, 12490 blocks |
| functions with at least one block no route runs | **547**, 1151 blocks |
| of these, functions no route runs at all | 4: ToggleEventFlagRange, ToggleEventFlagRangeFromImmediate, npc_doDiagonalMovement_809E878, npc_doVerticalMovement_809e84e |

Most blocks per function: battleTutorial_first_checkTextStep_8029B1C 16, hiveBlockHappensHere_802CEF4 15,
battle_naviAI_tick_8013DA0 14, battle_object_collisionPhase_80C4F02 13.

## What ran

For each of the 547 functions:

1. The existing check inputs, through the coverage build: 300 random trials, the original game's captured
   calls (`build-snapshots/NAME`, with the difftest's mutators) and the oracle's 24 entry states (seed 1000,
   counted when mGBA returns and the state is in domain). Each run also compares (difftest; oracle `-G`
   readable vs mGBA, differences filtered through `oracle.explained`).
2. For the blocks still not reached: `blockcov.fuzz_one` (6 rounds of 32 inputs, mutating the input
   registers and the bytes the original loads with values from the function's own constants), the inputs
   that reach a target block on the host validated on mGBA (the original must return cleanly, no
   misaligned or open-bus load, no input register into the free stack), then compared by `difftest -S`
   and the oracle `-G`.

| | count |
|---|---|
| route-uncovered blocks reached by the existing check inputs | 336 of 1151 (5045 oracle states counted) |
| blocks left for the fuzzer | 815, in 403 functions |
| fuzz inputs run on the host | 59168 |
| target blocks reached on the host | 281 |
| target blocks reached by inputs mGBA validated, compared on both sides | 262 (209 inputs kept, 19 rejected by mGBA) |
| functions with at least one route-uncovered block compared / all of them compared | 342 / 264 |

Plus one hand-made set (below): 800 states for battle_pickChipAttr_80AA910's mode C.

### A harness bug found first (fixed in the tool commit)

The first pass showed oracle and difftest differences in every function that decompresses text
(RunLMessageTextScript, chatbox_uncompMapTextArchives_803FD3C: the decompressed archive one byte off). Cause:
the coverage build's `blockcov.h` redefined `LD8/LD16/LD32/LDS8/LDS16` as macros that name the address twice
(once to log the load, once to read), and `cport/src/runtime/swi.c` reads `LD8(src++)` in the LZ77/RLE loops, so
`src` stepped twice. The normal builds pass the same states. `blockcov.h` now uses inline functions; with the
rebuilt coverage build both functions pass all 24 oracle states, readable and lifted. (Earlier blockcov
results, e.g. the 2026-10-12 pilot, could carry this artifact for functions that decompress.)

## Differences and verdicts

All re-checked with the normal host build (`make -C cport/host`, not the coverage build).

### BUG (fixed in the second commit)

| function | C | route-uncovered block | evidence | verdict |
|---|---|---|---|---|
| ai_updateDiveAttack | asm32.c:1295 (the dive-finished path) | 0x08110A3E | fuzz input (validated on mGBA): readable vs lifted `guest memory differs` at 0x0203864C (05 vs 00), readable vs original MEM the same | **BUG.** The asm's dive-finished path (loc_8110A3E) ends at `locret_8110A8C`; the readable code fell through into the shared tail (`object_setPanelsFromCoordinates`, `object_updateCollisionPanels`), which the asm runs only on the other two paths, and recomputed the panels from the stale coordinates. Fixed: `return obj;` at the end of that path. Fuzz state, captured calls and 300 random trials pass. |
| battle_pickChipAttr_80AA910 | asm29.c:6620 (mode C backward scan) | in a covered block, a sub-path | 800 states made from its captured calls with mode C forced (stats byte 0x26 = 2) and random scan parameters; 41 of the first 60 validated on mGBA: before the fix 3 of the 41 differ from the original (MEM: the RNG state, 0x020013F0), after it 41 of 41 match | **BUG.** The asm scans a column, then `sub r2, #4; bge`, so the last column (0..3) is scanned too; the C looped `for (col = offset; col >= 4; col -= 4)` (its comment misread the `bge`) and never scanned it, so when only that column held a valid attribute the C returned -1 (no RNG call) where the original picked one. Fixed: `s32 col; col >= 0`. |
| battleObject_advanceMoveStep_811339A | asm32.c:5289 | 0x081133E0 (the spawn path) | fuzz input: readable vs lifted and vs original: r4 = 0x14 instead of the caller's r4 | **BUG** (a preserved register clobbered). The asm brackets the function with `push {r4,lr}` / `pop {r4,pc}`; its spawn path sets `r4 = 0x14` for spawn_t1_0x0_EffectObject. The readable code never restored R4, so the caller got 0x14 in a register the lifter's contract does not
leave free (outputs r1 r3 r5, clobbers r0 r2), i.e. one its callers may keep a value in. Fixed: the adapter saves and restores R4. |

### LATENT (wrong value, no observable effect; one fixed)

| function | where | difference | verdict |
|---|---|---|---|
| ai_beastStrikeStep_80EC5EC | asm31_80EBE00.c:518 | oracle state 15 (StepTimer = 0xFFFF): asm `ldrh; add #1; cmp #4` on 32 bits writes HitElement = 4, the C's `(u16)` timer wrapped to 0 | Only for a StepTimer of 0xFFFF; the step counts 0..5. **Fixed** anyway (32-bit timer), one line. |
| battle_setupAIAttack0_810F44C | asm32.c:563 | captured calls (beastsp) 38/40 FAIL, random 41/300, oracle 2 states: r3 left as the caller's where the asm leaves r3 = AI version (early exit) | Leftover register (the lifter lists r3 as an output because the dispatcher ai_dispatchStateScript returns it, but no reader was found). Pre-existing: these captured-call snapshots fail on the current tree without any change of mine. |
| battle_findForwardUsableAttackPanel | asm31_80EBE00.c | captured calls 4/4 FAIL: r3 (asm 2, C the caller's) | Leftover register, pre-existing. |
| ow_periodicObjectSpawner | asm28_0.c | captured calls 22/26 FAIL: r1 (asm 7, C the caller's) | Leftover register, pre-existing. |
| sub_810DA4C | asm32.c | captured call 1/1 FAIL: r3 (asm 4, C the caller's) | Leftover register, pre-existing. |
| battleObject_computePuppeteerSwitchElement_802A220 | asm03_0_80299B6.c | oracle states 1, 2: r1 (0x10 vs 0x200000) | Leftover register. |

### Harness artifacts

| function | difference | why |
|---|---|---|
| RunLMessageTextScript, chatbox_uncompMapTextArchives_803FD3C | text archive one byte off | The coverage build's double-evaluating load macros (above); gone after the fix. |
| battle_objectDispatchPanelChange_80C6CFC | fuzz input, oracle MEM at 0x02039C95/97; lifted the same | The fuzzer put 0xFFFF in r2 (a panel type): object_setPanelType indexes its tables with it, out of domain; the lifted original differs from mGBA the same way. |
| battle_pickChipAttr_80AA910 | random trial 5 (r10 = 0x03003B80, random pointers): r4/r5 differ, memory equal; and 19 of the 60 hand-made states | Every callee preserves r4/r5 by its asm; the random pointers overlap the callees' saved registers on the guest stack, where the lifted caller's 0x40-byte frame puts them elsewhere (the free-stack class). The 19 states made the original do misaligned halfword loads (odd scan offsets; mGBA rejects them as out of domain). |

## Not reached

553 of the 1151 blocks were reached by no compared input: the fuzzer's mutations (input registers and
loaded bytes from the function's constants) did not get there in 6 rounds, or the inputs that did were
rejected by mGBA (19) or ran out of domain on the host. They need structured inputs (model-written specs:
`blockcov.py synth`) or new recordings. The 4 functions no route runs at all have every block reached by the existing check
inputs (oracle states and random trials) and pass.
