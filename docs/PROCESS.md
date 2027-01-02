# How this project is run

The decisions behind the project, the conventions for readable code, what
each check proves, and the lessons learned. **The steps themselves live in
typed workflows** (`tools/wf`, run as `./wf ...` from the repo root, which is
`python -m wf` with tools/wf's venv): their pages and diagrams are in [docs/workflows](workflows/README.md),
generated from the code, and every run can be followed in the Burr UI
(`tools/wf/.venv/bin/burr --no-open --no-copy-demo_data --host 0.0.0.0`,
port 7241). `./wf status` says where every run is.

| Workflow | Does |
|---|---|
| [verify](workflows/verify.md) | lift and build, difftest (random and captured calls), CPU oracle, lockstep on the 16 short routes (`beastsp`'s 16 sections and the scenarios run through `tools/verify/suite.sh`, §3), battle sweep (§3) |
| [capture](workflows/capture.md) | the original's own calls of functions, on as few routes as possible, in parallel |
| [record](workflows/record.md) | symbols/db, renames and comments into bn6f, re-verify, commit (§6) |
| [discover](workflows/discover.md) | one whole symbol-discovery batch (§6, "Discovery batches"): pick, draft (Claude), intervene on the spare box, judge (Claude), stage bn6f and the recomp commit on branches, suite on the spare box, land by fast-forward; nothing moves master or bn6f's recomp-fixes before the last step ([notes](workflows/discover-notes.md)) |
| [scenario](workflows/scenario.md) | scripted test routes (`wf scenario build`, `map`): start mid-route just before a battle, poke one thing, play deterministic input; run by suite.sh with the RAM handoff, mapped for [from, to] only, so code no recorded route runs is compared and pickable by intervene |

What running them taught about cost and speed: [EFFICIENCY.md](workflows/EFFICIENCY.md).

The project is the **GBA C port** (`cport/`): the game as C, compiled back to a GBA ROM. First
*lifted* C (a mechanical translation of every function, done), then *typed* C that replaces it
function by function, each verified against the original game. The PC port (`gbarecomp`) was
dropped in October; its leftovers were deleted from the disk (plan step 7); the tag `archive-2026-12` has the tracked code.

## 1. Decisions and preferences (from the user)

| What | Detail |
|---|---|
| Goal | Since 2026-12-07 (the assessment, adopted by the user): typed C for every function a route or scenario executes; named lifted C for the rest, with the reason it can't be tested. Conversion comes before check tooling, which is frozen unless a conversion batch needs it. |
| Git | Public on GitHub (alex-berliner/bn6f-recomp). Commit on master; land with `tools/land.py`, which pushes too (`tools/push.py`; user, 2026-12-29). Commits go through the gate, without `--no-verify`. Never commit ROMs, BIOS, keys, `.sav` files or memory dumps; the exception (2026-12-07) is a route's start and end saves in tools/traces (`NAME.sav`, `NAME.end.sav`), which `tools/common.sh` and `tools/verify/check_recording.sh` read. |
| BIOS | Use the real GBA BIOS (`roms/gba_bios.bin`, `GBA_BIOS` in `tools/paths.env`) for both ports and all tests. |
| Disassembly | Fix bn6f defects on its local branch `recomp-fixes`; the built ROM must stay byte-identical (bn6f's `make` checks `bn6f.sha1`). |
| Evidence | Wants a reliable test method, not "does the title screen boot" (the verify workflow). |
| Tools | Results over originality: reuse existing tools before writing new ones. |
| Recordings | The user records gameplay sessions; ask for recordings rather than scripting inputs blindly (`tools/traces/SESSIONS.md`). |
| Symbols | **Every discovery about a symbol goes back into the disassembly (names, comments) and into the symbol database with evidence and reproduction steps** (section 6; the record workflow). |
| Coverage | Prefer converting functions the recorded routes execute, so lockstep checks them; mark exceptions "oracle only". |
| Models | Claude and Codex (user, 2026-12-16). OpenCode Go was added on 2026-12-20 and disabled the same day after its pilot (user: "disable opencode go"; `OPENCODE_ENABLED = False` in tools/models.py refuses `opencode:` rungs; set it to True to use it again; key ~/.opencodego_key2); every call goes through tools/models.py (rungs `haiku`, `sonnet`, `codex:MODEL:EFFORT`, `opencode:MODEL`; `python3 tools/models.py usage` reads all meters). OpenCode Go: OpenAI-style chat completions at https://opencode.ai/zen/go/v1 (an `x-opencode-session` header is required), its meters from `GET https://opencode.ai/zen/go/v1/usage` (rolling 5-hour, weekly, monthly percent and resets; not in the docs, anomalyco/opencode#31084), paced like the others plus its month: under I/D by the end of day I of the D-day period that ends at the monthly reset (user: "the monthly meter should approach 100% like how the weekly budget approaches 100%"; `opencode_room()` in tools/claude_batch.py). `--codex` takes a comma list of subscription rungs, each joining while its own meters have room; a 429 moves a function to the next rung (RungOut). Pilot of 2026-12-20 (the same 20 functions of the new pool on each; build-claude-convert/_pilot-opencode, `python3 build-claude-convert/_pilot-opencode/stats.py kimi-k3.1-pro-direct glm-5.4 deepseek-v4-pro-direct`): kimi-k3.1-pro passed 19 of 20 (125 s and $0.092 list cost per pass), deepseek-v4-pro 13 of 15 ($0.060), glm-5.4 15 of 17 ($0.107; through the pacer, about 7 minutes per function); the pilot used the whole 5-hour window and 22% of the month (the meter counts about 3 times the replies' list cost), so OpenCode Go adds about 200 to 250 conversions a month. The loop runs `--codex codex:gpt-6.3-astra:low,opencode:deepseek-v4-pro` (the most passes per list dollar), then haiku and sonnet. The batch loop runs `--codex codex:gpt-6.3-astra:low` first while Codex has room under the same rules (80% of its 5-hour window, I/7 of its week), then haiku, then sonnet; with Claude out of room it runs on Codex alone, and it waits only when both are out. Converted functions are named by the batch's Codex rung. Pilots of 2026-12-16 (repro: build-claude-convert/_pilot-ladder/pilot.log): on 40 functions astra:low passed 38 (haiku then sonnet: 38; 34 in its first round against haiku's 33); naming on 30 data labels, astra:low promoted 5 (each checked against the assembly) and haiku 1. From 2026-12-03 to 2026-12-16, Claude only. Claude subagents (or `claude -p`) with the cheapest model that fits; pause at 80% of the 5-hour quota; the weekly quota is paced (user, 2026-12-15): by the end of day I of the quota week at most I/7 is used (`WEEKLY_PACE=1` in tools/claude_batch.py; `tools/claude_usage.sh`). Until then outside models wrote all the code (§4, history). Prompt cache (2026-12-21): `claude -p` caches only its system prompt, so claude_convert.system_prompt() carries farm.SYSTEM, the conventions and (idiomatic) the rules, the same text for every call of a mode, and a repair round sends the first prompt as a separate content block; haiku runs at `--effort medium` (models.CLAUDE_EFFORT). `CC_PROMPT_LAYOUT=v1` restores the old layout. Check: the `cache_read` column of a usage.jsonl. Pacing (user, 2026-12-21: "try and hit the weekly quota as late in the timeframe as possible to make sure you don't hit 100% during the day while I'm also using it"): every meter stays under the elapsed share of its period by the hour minus PACE_RESERVE (2) points, `models.period_budget()`; before, a whole day's I/7 share opened at the day's first minute. Exception: from 2026-12-21 16:40 until the user applies the free holiday reset (by 2026-12-25 02:59), Claude's line is 98% (its 5-hour pause is 80% at every hour again since 2026-12-22, user), `models.sprint_on()` (user, 2026-12-21). |
| C semantics | Models move each function out of its registers-as-arguments origin: typed C functions with real parameters and results, `Next NAME(void)` only as a thin register adapter. Where C cannot work they say so in a `/* register form: why */` comment, which review and symbols/db carry forward (future work: `docs/C_CALLING_CONVENTION.md`). |
| Workflows | The process lives in small typed Burr graphs (pydantic models, NewTypes, readable step names), observable in the Burr UI on the LAN; not in prose. |
| Model cost | Cost per converted function is the most important factor; measure it in Claude quota points and tokens per function. |
| Heavy runs | All work runs on the spare PC (hostname `3070`, user, 2026-12-22): main checkout `~/Code/recomp`, suite tree `~/recomp-mt`. |
| Flash cart | Paused ("done with flash cart stuff for now"); speed is to be looked at holistically later (section 8). |
| Secrets | Never print API keys. |

## 2. The C port

### Build

The verify workflow builds in its own directories (`cport/build-wf`,
`cport/build-wf-host`). By hand:

```sh
tools/build_lifted.sh               # lift bn6f into cport/src/lifted (+ headers) and build the ROM
make -C cport -j$(nproc)            # rebuild only: cport/build/bn6f_lifted.gba (13.5 MB, entry 0x08800000)
make -C cport/host -j$(nproc)       # host difftest build: cport/build-host/difftest
```

An install rebuilds little: `lifted.h` declares only the plain names, so it
stays the same when a function is installed (the lifted originals' `L_NAME`
declarations are in `lifted_originals.h`, which only the host difftest reads);
large modules are split into parts at fixed addresses (`tools/lifter/splits.txt`),
so an install changes only the part that held the function; and both Makefiles
use real header dependencies (`-MMD`). An install recompiles 3 files for the ROM
(the LTO link then takes most of the time) and 4 for the host difftest, instead of
all 149. ccache holds 20 GB (`ccache -M 20G`); workflow builds log how many files
they compiled and how many ccache answered (the build log, and
`build-wf-state/ccache.tsv`). When the lifter warns that a part has grown too big
(`difftest_lifted` grows with every install), add an address to `splits.txt`.

Variants: `make BUILD=dir`, `OPT=` (hand-written/runtime code, default `-Os`),
`LIFTED_OPT=` (lifted code, default `-O2`; `-Os` was measured slower at both
cart timings because executed instructions dominate), `-DBOOT_DIAG` (coloured
boot stages for hardware debugging), `LTO=0`.

The lifter's analysis switches are flags (`python3 tools/lifter/lift.py --help`;
the old `LIFT_*` environment variables still work). One default rests on an
unproven assumption: no call through a pointer unwinds past its caller (true on
every recorded route; `LIFT_TRACE` builds log any return-address mismatch).
`--indirect-calls-may-unwind` drops it.

**Names in lifted code.** The lifter writes each constant as bn6f's source
writes it (`tools/lifter/srcnames.py`, review R1-A22), checked against the
instruction's value: a literal-pool load as its `.word` (`A_eOWPlayerObjectEnd`,
`(A_sub_80F6FEC + 1)`), an immediate as its operand (`oObjectSprite_Unk_06`,
`(OBJECT_FLAG_ACTIVE | OBJECT_FLAG_STOP_SPRITE_UPDATE)`), and a bare offset whose
comment names the field as that field (`(A_byte_200A00B - 0x200A008)`). A number
the source writes stays a number. Labels and address-valued constants (I/O
registers) are `A_NAME`, other constants keep their names; `bn6f_syms.h` defines
the ones lifted code uses. Readable code uses the name its lifted original uses.
`bn6f_equates.h` (hand-written code only) also keeps the names lifts before
2026-10-11 gave these addresses (the first label at each), so code and farm
candidates written against them still compile.

**Golden test.** `python3 tools/lifter/golden.py check` lifts into a temporary
directory and compares every generated file with `tools/lifter/golden/manifest.tsv`
(hashes; the inputs are pinned: the bn6f build, and the readable functions listed
in `golden/overrides.txt`, so installs don't move it). `golden.py diff` shows what
a lifter change changes, against the committed lifter on the same inputs;
`golden.py update` records an intended change, and re-records after a bn6f rename
or comments (check exits 2 then).

### Layout

| Path | What |
|---|---|
| `tools/lifter/lift.py` | The lifter: bn6f (assembly + ELF) to C. Each function's header comment gives its register contract (`inputs`, `outputs`, `clobbers`). |
| `cport/src/lifted/` | Generated lifted C (not committed). |
| `cport/src/game/` | Readable C, in folders named by purpose (`battle/`, `overworld/`, `menu/`, `net/`, `text/`, `engine/`, `minigames/`). A `Next NAME(void)` here replaces the lifted function; the lifted original stays as `L_NAME` for testing. `tools/layout.tsv` gives each range of the original's addresses a file, because the original was compiled module by module; `tools/layout.py` moves the functions there, in address order, and `tools/layout.py --where NAME` tells the file. A subsystem converted as a whole has its own file without a row (`engine/m4a_mixer.c`). No two files share a last name, and the tools name a file by its path inside this folder. New functions go through an inbox file (`inbox_*.c`), which the layout empties. The commit gate checks that laying out the tree gives back the same tree. |
| `cport/include/game.h`, `cpu.h` | Macros readable code uses (below). `bn6f_syms.h`, `bn6f_equates.h`, `lifted.h` and (for the difftest) `lifted_originals.h` and `difftest_pairs.h` are generated. |
| `cport/src/gba/` | Boot (`boot.c`), IRQ entry, debug (`rt_fatal` turns the screen magenta). |
| `cport/src/runtime/swi.c` | BIOS services: the GBA build calls the **real BIOS**; the host test build uses C versions that follow the BIOS routines register for register. |
| `tools/lifter/iwram.txt` | Lifted functions placed in IWRAM. |
| `tools/lifter/splits.txt` | Where large lifted modules are split into parts (fixed addresses). |
| `tools/lifter/golden/` | The golden test's reference (`golden.py`). |

### Formatting

The C in `cport/src/game` has one layout, made by clang-format 21.1.2 with the style file
`cport/src/game/.clang-format` (120 columns, braces around every body). The version is pinned, because
another version lays code out differently. Install it with `uv tool install clang-format==21.1.2`.

- `python3 tools/cformat.py check` lists the files that are not formatted. `python3 tools/cformat.py apply
  [FILES]` formats them.
- The gate has a `format` check for the staged files. `python3 tools/gate.py --all` checks every file.
- Generated and lifted C, the headers and `cport/src/gba` are not formatted.

Many tools read this C with regular expressions that expect a statement or a function head on one line.
They do not read the files directly. `cformat.read(path)` gives the *reading layout*: the file with every
wrapped statement and function head joined to one line. A tool edits that text and saves it with
`cformat.write(path, text)`, which formats it. `cformat.reading(text)` does the same for C from outside the
tree (a stored rewrite, a model's answer), so a rewrite saved in an older layout still installs. A new
tool that matches this C with patterns uses these three functions.

A layout change must not change the ROM. `./build.sh && sha1sum cport/build/bn6f_lifted.gba` in a clean clone
shows it: the folder in the old and in the new layout gives the same hash.

### Writing readable code

- Registers: `R0`..`R12`, `SP`, `LR`; memory: `LD8/16/32`, `ST8/16/32`,
  `LDS16`/`LDS8` (sign-extending). **Use `LDS16` where the original uses
  `ldrsh`**: the ARM7 turns a misaligned `ldrsh` into a sign-extended byte
  load; `(s16)LD16(...)` differs there (the oracle caught this).
- Flags: `SET_FLAGS_NZ(x)`, `SET_FLAGS_CMP(a, b)`, `SET_FLAGS_ADD(a, b)`,
  `cpu.c`, `cpu.v`. Reproduce the flags the original leaves whenever the
  lifted contract lists them as outputs (callers may branch on them).
- Calls into guest code: `GUEST_CALL(fn)`, `GUEST_CALL_ADDR(addr)` (through a
  table); return with `RETURN_TO_CALLER()`.
- **Register mirroring rule.** Until a whole call tree is readable, a
  readable function calls lifted functions whose contracts list (often
  conservatively, because of jump tables) many registers as inputs. Make the
  same calls in the same order, set exactly the registers each callee's
  contract lists as inputs the way the original sets them, touch nothing else
  in between, and restore what the original restores. Mark such lines "as the
  original". Contracts are in the lifted header comments: the lifter's
  analysis refined by the call edges the routes showed (`abi_export.REFINED`;
  `lift.py --static-contracts` writes the lifter's own).
  Models are shown them, the difftest compares them (`difftest_pairs.h`), stamps
  record them, and `tools/abi/leftovers.py` checks readable callers against them.
- Struct offsets the generated header does not export: local `enum`s taken
  from `bn6f/include/structs/*.inc` (not `#ifndef` fallbacks).
- A hand-written function may promise less than its lifted contract only with
  a justification; record the promise in `cport/host/difftest.cfg`
  (`compare=rA,...,nz,c,v`).

### IWRAM, boot, speed

- IWRAM: port code and bss from 0x03005700; one shared host stack (top
  0x03007970); IRQ-mode area to 0x030079D0; guest stack 0x030079D4-0x03007E00.
  About 1.4 KB free. The guest-visible game RAM below 0x03005700 is the
  original's.
- Boot (`boot.c`) follows the original's own store instructions for WAITCNT
  and the IRQ vector (`orig_store`), so firmware patches to them apply.
- Speed (mGBA, real BIOS): 97-99% of the original on fast carts
  (WAITCNT 0x45B4); 64-71% with the Supercard's 4/2 timing (the original keeps
  99.8% there). In mGBA, 4/1 timing would give 94-97%.

## 3. Verification

The [verify](workflows/verify.md) workflow runs the first five in this
order, each only after the earlier ones pass, and **says so when a check
compared nothing** (all trials out of domain: verdict "passed, but some
functions were never compared"). What each proves, and what it cannot see:

| Check | What it proves | Limits |
|---|---|---|
| Host difftest, random | Readable vs lifted original (`L_NAME`) on random inputs: memory, return target, SP, contract registers/flags (every r0-r12 the contract does not leave free and the flags callers read, or the function's `compare=` line; before 2026-10-10 only functions with a `compare=` line had registers compared) | Random RAM makes functions that follow pointers through game structures **out of domain** (the original faults, or returns elsewhere though the lifter proves it never unwinds: the input overwrote its own frame): then it compares nothing (`difftest_gen.c` has structured inputs for some: a list with a terminator, a block size the game uses, and for every function that jumps through a table on a selector byte, listed by `tools/abi/jump_tables.py` (rerun it after installs), a selector the table has; a random walk or copy that runs into the guest stack reads the original's pushed registers, which the port's frames are not, so it needs one too). A random input on which the original made a misaligned halfword or word load and the two differ is out of domain too, as on the CPU oracle (the ARM7 rotates the value; typed C reads its type); so is one where the original's own stack frame took part (the oracle's free-stack rule: an input register points into the free stack below SP, or the original's result changes when its stack moves to the top of EWRAM: a random destination with a huge count that ran over its saved count, a search that found its pushed registers); captured calls stay compared. Each function's random inputs come from its own stream, seeded from its name (`-s` seeds them all), so an install or a take-out elsewhere leaves them as they were. Host builds publish every return target (`RETURN_NR` is `RETURN` under `DIFFTEST`), or a wrong return target would go unseen. |
| Host difftest, captured calls | Same, on the original's own calls ([capture](workflows/capture.md)) | The best per-function check for pointer-heavy code, but only for the paths the captured calls take; a snapshot mutator in `difftest_gen.c` (`-m N`) reaches the others (e.g. `mut_npc_secondary`). A store below 0x02000000 on a captured call (a field of a null pointer the game really had) is dropped, as the GBA ignores it (since 2026-12-19, `g_flat_low_stores` in `cpu.h`; before, 162 functions compared nothing because one callee, `battleObject_clearAIDataUnknown_80E1662`, stores through a null target pointer), and so is a store to ROM. A load through such a pointer is answered since 2026-12-21: below 0x4000 with the BIOS's last word (`FLAT_BIOS_WORD`), from any other unused address with a fixed word (`FLAT_OPEN_WORD`), the same for the original and the port; typed C that dereferences the pointer itself faults and is answered by the difftest's handler (`low_access`). 48 functions that had compared nothing passed with the code already written (`python3 tools/claude_convert.py recheck`, which tests the stored attempts of failed functions again; run it after a harness fix). See why a call is out of domain: `cd cport && DIFFTEST_VERBOSE=1 BN6F_ROM=ORIGINAL.gba build-wf-host/difftest -L CAND.so -R r0 -S ../build-snapshots/NAME NAME` prints the wild address. |
| Host difftest, synthetic calls | Same as captured calls, for functions no route runs: `build-snapshots/NAME/snap_synth_N.bin`, made by `tools/synth_calls.py` (since 2026-12-21) from real states of table siblings, callers, nested calls or neighbours in the source file; the original ran each one in the emulator to its return with only valid memory accesses. Never mixed with captured calls | A pass says the C does what the original does on those states. It does not say the game ever makes such a call, that the blocks left uncovered (13%) are right, or that callers get along with it: **no route runs these functions, so the suite does not check them**. 83 of 102 injected bugs were caught in the pilot. A route or scenario that reaches one later should capture real calls and re-test it. Make and install: `synth_calls.py plan P.json`, `run P.json --snaps DIR --out DIR` (then again with `--neighbours`), `check DIR`, `install DIR`; list: `ls -d build-snapshots/*/snap_synth_0.bin`. |
| Host difftest, filled-in calls | Same, on states made from a function's own calls (captured or synthetic) for what those leave untested: `build-snapshots-fill/calls/NAME/snap_fill_N.bin`, made by `tools/synth_calls.py fill` or, for a function that has none yet, by the first test that needs them (`filled()`, a fraction of a second, no model). Since 2026-12-22. The original runs every state in the emulator to a clean return. Kept is what adds (1) a block or one outcome of a conditional branch no own call has (`mgba_run --call-trace` reports both outcomes; an `if` without an else has a path no block shows), (2) a second value for a word the function loads that never varied, or (3) a new whole path (up to 4). Registers the original does not read hold garbage in all of them | Finds C that is right on every recorded call and wrong in the game: of 19 idiomatic rewrites a route had failed, 18 fail it (`strh` written as a byte field, in a branch no call took), and it separates them from the correct conversion of the same function. On the installed functions about 3% differ, most of them in a register or flag of the contract only. It cannot see what needs an interrupt or a real caller: `farm.unsafe_reads()` refuses memory below SP without lowering SP (`shellSortByKey`) and r1-r3 taken from a callee that only restores them (`custMenu_matchChipComboPattern`). `FARM_FILL=0` tests without them. On captured and filled-in calls alike the test also compares what a call through an address hands its handler (`DIFFTEST_HANDLERS`, from the contracts: the registers and flags the handler reads): a handler can branch on the Z its dispatcher's `lsl` left (`battle_dispatchSpriteAction_81196A0`, 7 routes), and 77 more installed dispatchers hand over something else than the original. |
| CPU oracle | The **original** (mGBA, real BIOS) vs the port from the same entry states built from real game memory, the return target included (since 2026-10-11) | Holds hand-written functions to their `difftest.cfg` contract. Known artifact classes: `tools/verify/oracle_triage.md` (differences give the verdict "needs triage"). `--lifted` runs the lifted originals instead: a difference there too comes from a callee. |
| Lockstep | The whole game replayed by the game's frame counter on a route (`tools/traces/routes.tsv`, read by `wf/routes.py`; `wf verify` replays the 16 short ones, `tools/verify/suite.sh` all of them, `beastsp`'s 11 soft-reset sections included): palette, VRAM, OAM identical at every checkpoint G, sampled right after the store that makes the counter read G + 1 (frame G's work done; the point `--dump-mem-at-when G+1` dumps at, found by the counter write in both ROMs, `mgba_run --digest-point end`, since 2026-11-01), so the port's speed does not move it and every difference fails; save memory at the end | **Does not compare sound state or EWRAM** (sound: the battles1 route also runs `tools/verify/soundcheck.sh ROM`, 2026-12-21: driver lock word, the song of each of the 32 players and the loudness of the mixed buffers at 8 frames against the original), and cannot see a wrong return target on functions only called directly. `LOCKSTEP_DIGEST=start` gives the old sampling (start of the hardware frame in which the counter reads G), which needs `timing_only()` to accept one-game-frame skew (on the c20d9d18 port it excuses all 11 beastsp blips of `docs/reviews/beastsp-blips.md`). |
| Battle sweep | 116 battle records via pokes | Run when battle code changes (`--battle-code`). |
| Other sweeps (not in a workflow yet) | 108 maps, every chip, random play | `tools/mapsweep.py` + `tools/tracesweep.sh`, `tools/chipsweep.py`, `tools/fuzzsweep.sh` |
| Static sweeps (current, run by hand) | the asm against the C: call arguments, live registers, return flags, shift carry, signedness; readable blocks no route runs; code nothing reaches | `tools/verify/check_call_args.py`, `check_live_regs.py`, `check_return_flags.py`, `check_shift_carry.py`, `check_signedness.py` (shared parser `tools/asmparse.py`; write-ups in `docs/reviews/*-sweep.md`), `tools/blockcov/uncovered.py`, `tools/find_hidden_code.py` |

**Host builds are 32-bit** (2026-12-11, user: struct pointers are real C pointers, so a pointer is 4 bytes as on the GBA).
Every host build of game C is `-m32`: `cport/host/Makefile` (difftest, the wf builds, mutate, blockcov), farm.py's
candidate library (`tools/convert/farm.py` CFLAGS) and `tools/abi/gen.py --test`; it needs `gcc-multilib`
(`sudo apt install gcc-multilib`), also on the spare. Guest memory is mapped at its GBA addresses as before (`mmap`
at fixed addresses works in a 32-bit process). One difference had to be closed: a random 32-bit address is
unmapped on a 64-bit host (a fault: the input is out of domain) but may be the difftest's own stack or heap on a
32-bit one, so `flat_chk` in `cport/include/cpu.h` makes an LD/ST outside 0x02000000-0x0EFFFFFF fault in the host build
(the same abort the 64-bit host got from the missing mapping). Farm.py also pins r10 to the toolkit when the
candidate names `eToolkit` (it did for `A_eToolkit` only: with a typed global the original ran with a random r10 and
the port with the real toolkit, which only looked equal while a 64-bit host faulted on the random r10).
Proof that no verdict changed: `tools/farm_sample.py -n 500 -j 10 --out FILE` runs farm.test over a seeded sample of
the installed parts; 500 parts, 64-bit host: 434 pass, 66 fail; 32-bit host, three runs: the same 434/66 and no part
differs (`tools/farm_sample.py --compare A B`). Before `flat_chk` two parts flipped between runs on a wild list walk.
A host build dir from before this change rebuilds on the next `make` (the Makefile is a prerequisite of every object).

By hand, for triage: `(cd cport && BN6F_ROM=../bn6f/bn6f.gba build-host/difftest -n 2000 NAME)`,
`build-host/difftest -S DIR/NAME NAME`, `tools/verify/oracle.py --base SNAPDIR --states 24 --out OUT NAME...`,
`tools/verify/lockstep.sh ROM tools/traces/ROUTE.trace N`, `JOBS=6 tools/battlesweep.sh ROM`.
Lockstep caches the original game's side of each replay (digests and end save, in
`build-wf-cache/lockstep`, keyed by the hashes of the original ROM, `mgba_run`, the
BIOS, the trace with its `.sav`/`.poke`, the frame counts and the digest point), so after the first
run only the tested ROM is replayed and verify runs the 16 short routes at once;
`LOCKSTEP_CACHE=off` replays both.
The original there is a copy of bn6f.gba in which the faults are repaired that the C repairs too and that show along whole routes
(`tools/verify/repaired_rom.py`, docs/ORIGINAL_BUGS.md; since 2027-01-02). bn6f and its ROM stay as they are.

Lockstep samples each checkpoint at the end of the game frame (`LOCKSTEP_DIGEST=end`, the
default since 2026-11-01); `LOCKSTEP_DIGEST=start` gives the old point, at the start of the
first hardware frame that reads the counter as G. Section mode,
`tools/verify/lockstep.sh --from G [--to G2] ROM [TRACE] [FRAMES] [EVERY]`, starts the port cold,
hands it the original's state at game frame G and compares only G to G2 (the original's side is
cached too); `--cached TRACE` exits 0 when the original's side of a replay is cached.

**The handoff save.** Until 2026-12-06 a section run's result could depend on where the tested ROM
file sat: on the spare, one port ROM failed `scn_vm_1` with "save memory differs at the end of
section" from `~/lo/cport/build-lo/` and passed from `~/recomp/build-wf-*/` and from `/tmp`, and the
log showed `handoff: save savedataRestore(32768) failed, falling back` in the failing runs only. Two
bugs in `tools/mgba_run.c` made it:

- Wrong struct layout. libmgba's headers lay out `struct mCore` by the library's build flags
  (`USE_DEBUGGERS` adds 7 function pointers before `savedataRestore`), but they do not include the
  `mgba/flags.h` that records those flags, and mgba_run was built without it: its `struct mCore` was
  5424 bytes against the library's 5480, and `core->savedataRestore` (offset 5360 instead of 5416)
  called the library's `cliDebuggerSystem`. The "success" it returned was the low byte of the
  pointer that function returns, which varied with the run's earlier allocations, the ROM path's
  among them (not traced further: the fix removes the call). On a "success" nothing was restored and the port kept its own save, which matched; on a
  "failure" mgba_run wrote the dumped save in byte by byte. `savedataRestore` was the only field past
  the shifted block that mgba_run used (`tools/record.c` uses none).
- A corrupt dump. `--dump-mem-at-when` (the original's state for the handoff) read the save region
  with 32-bit loads. BN6's save is 32 KB of SRAM on an 8-bit bus, where a 32-bit load returns one byte
  four times: the boot save's `bb 0e c0 c9` at 0x0E000154 was dumped as `bb bb bb bb`. So whenever
  the restore did run, it wrote a wrong save, and the end-of-section check (which reads bytes) failed.

Fixes: `tools/Makefile` compiles mgba_run and record with `-include mgba/flags.h`; the
save dump reads bytes; the restore calls `savedataRestore` with writeback 1 (`GBASavedataLoad`, a copy
into the cart's save buffer) and stops the run if it fails instead of falling back. Since every
handoff before this restored a corrupt save or none, sections that pass now are the first to check
the port against the original's real save at the handoff. The regression check is
`tools/verify/handoff_location_test.sh ROM DIR1 DIR2 DIR3`: it copies one ROM into each directory (use one
`cport/build-*` directory outside the repo), runs the suite on `scn_vm_1` from each, and passes when
every copy passed, restored the save, and left identical port digests and end saves. To see a
layout mismatch directly, compile `printf("%zu", sizeof(struct mCore))` with and without
`-include mgba/flags.h` and compare with the last offset `GBACoreCreate` stores to
(`objdump -d libmgba.so.0.10`).

**Early handoff.** In section mode the port used to replay the route from its cold boot up to G and
only then take the original's state, so a scenario 4312 frames long at game frame 370680 of beastsp_r2b
(`scn_w4m_ncs`) cost the port 375000 frames, 862 s of a 19-minute suite, and a section could not be cut
from a route without a save to start from. Since 2026-12-07 lockstep passes `mgba_run --handoff DIR G
--handoff-at 30`: the port takes the state at its first frame-counter increment after its hardware frame
30 (already in `main_`'s loop; the increment is the program point the original's state was dumped at),
and mgba_run rebases its unwrapped game counter on the restored one (the original's at G), consumes the
trace's keys up to G-1 for the rest of that frame and goes on by G's timeline (keys, pokes, digests), so
the port runs only the frames it is compared on. H counts hardware frames, not counter values: the first
version (2026-12-06, `--handoff-at 10` as a counter value) never fired on routes that start from a save,
whose `.poke` sets the counter in frame 0 (0 -> 63709 on beastsp_r9's sections), so those runs replayed
from frame 0 as before, matched, and passed without the speed-up (beastsp_r6b/r6c 886 and 944 s, each r9
scenario about 300 s of a 1004-s suite). mgba_run now exits 3 when a `--handoff` was never applied, which
fails the section. Checked with the hardware-frame trigger (the port rebased at hardware frame 31 in each),
0 mismatches and equal end saves: scn_vm_1 (722 checkpoints), scn_bo_r9_1 (451, from a save whose
`.poke` sets the counter) and beastsp_r6c (10107). The port's IWRAM runtime and stacks are kept as before (`do_handoff`); the I/O
registers it does not restore were set by the port's own cold boot. `LOCKSTEP_HANDOFF_AT=off` gives the
old replay, any other number another hardware frame. A port digest missing in the compared window (at
the multiples of EVERY) now fails the section too.

It lets a long route be cut at any game frame: a section is a line in `routes.tsv` with a `from`, whose
`NAME.trace` is a symlink to the route's trace (`poke_args`, lockstep and the suite follow the link to the
route's `.poke` and `.sav`; `tools/verify/coverage.py` counts the route's execution map for its sections, once).
The original's side replays from the route's start to the section's end once and is cached. beastsp_r6 is
`beastsp_r6a` (cold boot to 225000), `beastsp_r6b` (225000 to 248000) and `beastsp_r6c` (248000 to
450132): uncut, r6b (225000 to 450132) took 886 s of a 995-s suite, since its first 23,000 game frames lag
(262,614 of its 525,199 hardware frames come before game frame 248260); beastsp_r2b keeps its name
(scenarios are based on it) and ends at 190000, then `beastsp_r2c` (190000 to 363000) and `beastsp_r2d`
(363000 to 536203).

Measured 2026-12-07 on the spare, port 0dd5e558 rebuilt from master (73ac33dc), `tools/verify/suite.sh -j 14`:
`check/hw-cold` (original replayed, cache empty) 123 of 123 routes passed; `check/hw-warm` 123 of 123 in
573 s (9.6 min, against 1004 s before the hardware-frame trigger and 19.4 min before early handoff), the
longest beastsp_r1 573 s, r9 494, r6c 483; every route with a `from` logged its rebase. The scenarios
based on beastsp_r2 were re-based on beastsp_r2b, the section with a save nearest before them (which took
196,600 frames off each); a scenario's base must be a route without a `from`, and with early handoff the
port starts at the scenario's own `from` whatever its base, so cutting r2b and r6 further at plain frames
shortens none of them (no scenario is based on beastsp_r6).

**The whole grid, `tools/verify/suite.sh`.** It runs `tools/verify/lockstep.sh` on all 27 routes of
`tools/traces/routes.tsv` (name, end frame, long flag: the one list that `wf/routes.py`,
`tools/mutate/mutate.py`, `tools/blockcov/uncovered.py` and the suite read; a new route is a
line there). `beastsp` is listed as its soft-reset sections `beastsp_r1`, `beastsp_r2a`, `beastsp_r2b`, `beastsp_r3`..`beastsp_r11` (see
"Soft-reset split" below), which replay side by side: with `-j 11` or more the long routes take
as long as the longest section, r2 (17 min), instead of 43.5 min. They start from saves that
`split_route.py sav` makes from the original (git-ignored): each section's `.poke` names that
command on a `# needs-sav:` line, `poke_args` stops with it when the `.sav` is missing (rather than
replay from no save, where the title has no Continue), and the suite runs it once before the
replays when any is missing (beastsp: about 36 min on the build host, then never again on that
checkout). Measured 2026-12-04 on the build host from no section saves, port 9a362d54,
`tools/verify/suite.sh -j 11 --routes beastsp_r1,...,beastsp_r11`: saves made in 36 min (all 11 byte for byte
the ones made before), then the 11 lockstep replays with a cold cache in 17.2 min, every one exit 0;
53.6 min in all, 17.2 min on later runs:

    tools/verify/suite.sh [-j N] [--routes a,b] [--short] [--tag TAG] [--out DIR] [--dry-run] ROM

`-j` is how many replays run at once (default 4, longest first), `--short` leaves out
the long ones, `beastsp`'s sections (the 16 routes `wf verify` replays), `--dry-run` prints the commands. The output
goes to `check/TAG/` (git-ignored; TAG defaults to the date and time): `ROUTE.log` and
`ROUTE.exit` per route, `summary.tsv` (route, exit, lockstep's result line), and `DONE` when
every replay has ended. The exit status is non-zero if any route failed. It is a shell script,
not a `wf` command, because lockstep is one and the suite then runs on a bare compute host
without the workflow environment; the paths come from `tools/common.sh` like lockstep's.

**Split routes, `tools/verify/split_route.py`.** A long route can be cut at its in-game save
prompts into sections that each start from a cold boot and a `.sav`, so they replay on different
machines at once. `beastsp` is split once, at its first bedtime prompt ("Do you want to save what
happened today?" in Lan's room, route game frame 83612, found with screenshots of the original and the
text script `CompText87565E8_unk21`): `beastsp_s1` is the route up to the prompt with the answer changed
to Yes (the recorded player said No: the edit releases Right in frames 83624-83629 so A lands on Yes),
the game saves (the save is written within two game frames, "OK! ... All saved!" is on screen from
frame 83636 to about 83648) and the section ends at 83700; `beastsp_s2` is a cold boot with that save,
Continue, then the route's own inputs and writes from route frame 83558 (`resume`) on. The load puts
Lan back in his room before sleeping, so section 2 plays the bedtime and the rest again; route frame f
is section frame f - 65536. Everything is in `tools/traces/beastsp.split.toml`; it is not in
`routes.tsv`.

    tools/verify/split_route.py write SPEC          # trace and poke of every section (pure; committed)
    tools/verify/split_route.py sav SPEC             # run section 1 on the original: beastsp_s2.sav (git-ignored)
    tools/verify/split_route.py seed SPEC 2          # the .fix file (game variables only, committed); then `write`
    tools/verify/split_route.py check SPEC 2 ORIG.txt [--until G]   # digest test against the unsplit run
    tools/verify/lockstep.sh ROM tools/traces/beastsp_s1.trace 83700
    tools/verify/lockstep.sh ROM tools/traces/beastsp_s2.trace 1789464     # needs beastsp_s2.sav: run `sav` first

The `.sav` of section 2 is made by the original game and never committed (`.gitignore`); `sav` remakes
it byte for byte. Choices that make the digest test work: the shift is 65536, the game's frame counter (a u16)
wraps there, so both runs have the same counter value at matching frames (the RNG and every
menu blink mix it in: with a shift of 82840 the first Zenny mystery data differed, 1000 against
800, at section frame 30380); the cost is that section digests at multiples of 20 fall on route
frames 16 mod 20, so the unsplit reference is made with `--digest-every 4` (a superset), not the
every-20 lockstep cache. `resume` is the route frame at which the section's Lan stands as he did when the
recorded player started walking into the bed, and the section's frame `l` (18022, idle) is where that input starts.

Landing. A write in a `.poke` lands at main_awaitFrame's entry; the original goes by its game frame G,
other ROMs by the LANDED frame measured on the unsplit original (`G:LANDED`, see `poke_args` in
`tools/common.sh`). A section after the first starts from a save, so its lag frames do not fall where
the unsplit run's did, and the original's G-based landing moves: on beastsp_s2 the route's teleport
write `435999:435999` (route frame 435999 lagged in the unsplit run) landed at section frame 370464
on the original and at 370463 on the port, and lockstep failed there. The seed writes had the same
fault: a plain `18022` line landed at the end of frame 18023 on the original and of 18022 on the port,
which put the RNG one step back on the original only (its mystery data then rolled other contents at
the next jack-in, and the Zenny text tiles at 0x060157B9-0x060160E0 differed from section frame 46760:
the first lockstep failure). So `write` starts the `.poke` of every section after the first with a
`# poke-live` line, and `poke_args` then lands every write by LANDED in every ROM, the original
included (where the unsplit original's write landed); `seed` writes `l-1:l` lines (the state at the
end of frame `l`). Check where writes landed with the `at=` of `mgba_run`'s `poke` lines. Neither
divergence was a port bug: up to the write both ROMs' palette, VRAM, OAM and game RAM were equal
(all but the sound engine's state and one word at 0x0200A234, 0 on the original and 0x3DEF on the
port, which nothing visible followed).

Seed (`seed` in the spec, copied from the unsplit run at the end of route frame `resume`). Game
variables the save does not bring back: the five RNG words, the play time
(`eStruct2001c04_GameTimeFrames`), the random-encounter step counter, the build string the save writes
and the event flag byte 0x2E0. `seed` puts them in the `.fix` file and `write` merges them into the
committed `beastsp_s2.poke`. To set up section 2 on a host: `split_route.py sav SPEC` then
`split_route.py seed SPEC 2`; `write` is only needed after a change to the spec, and regenerates the
committed files byte for byte (it reads the committed `.fix`; `seed` remakes it from the unsplit run).

Key-repeat phase (`key_repeat_phase = true` in the spec). `main_updateJoypad_80003E4` steps
`eJoypad_LowSensitivityTimer` (0-4) once per game frame, with the frame counter, and nothing else
writes it (watched on the original: route frames 0-260000, section frames 0-195000), so from a cold
boot it reads (game frame) mod 5 in every run. The shift 65536 keeps the u16 counter equal but leaves
the phase 65536 mod 5 = 1 behind for good, and a held direction then repeats a frame apart: the menu
cursor that landed on entry 6 instead of 5 at section frame 116960, the event flags and folder that
followed, the different battles from 192320. `write` adds `18021:18022 0x200a283=0x3/1` (resume mod 5,
landing at the end of frame `l`). Copying the byte with `seed` does not work: the dump is taken after
that frame's joypad update, one step late (4, not 3); that was the earlier "copying it drifts" result.

Not copied: VRAM, palette RAM and the palette buffers. A cold boot and Continue leave the section's
VRAM, where the game has not written since, as the title screen left it, and the unsplit run's as New
Game and section 1's play left it. The rest of the joypad state is not copied either: at `resume` the
unsplit run holds B+Up and its Lan is still running, 24 pixels from where the section's stands, which
moves the camera until the first fade (18040-18260) and nothing after it.

Stale VRAM, region by region (dumps of palette/VRAM/OAM of section frame f against route frame
f + 65536 on the original, `--dump-at-game` at 44 frames from 18030 to 250000, the last frame at which
each 32-byte block differs; BG0 tiles at 0x06008000, BG1/BG2 8bpp tiles at 0x06000000, maps at
0x0600E000-0x0600FFFF, OBJ tiles from 0x06010000):

- BG tiles and maps (14817 bytes at 0x06008000-0x0600BFFF, 7798 at 0x06000000-0x06007FFF, 4435 at
  0x0600C000-0x0600DFFF at section frame 18030): tiles past the end of the room's tileset, the section's
  zero or title screen, the unsplit run's from earlier maps. The bedtime cutscene and the morning's map
  loads write over them: equal by 18300 (BG maps), 22000 (most tiles), 23000 (0x0600CC00-0x0600CEFF).
- Palettes (from the IWRAM palette buffers): OBJ palettes equal by 22000, BG palette 13
  (0x050001A0-0x050001BF) by 38000.
- The other OBJ tiles (0x06010000-0x06017FFF outside the rows below; 15145 bytes at 18030): sprite slots
  whose last writer differs (the room, the unsplit run's battles and menus, the title screen): equal by
  18300-38000, as the route's sprites upload their animation frames there.
- OBJ tiles 0x06013F00-0x0601416F, 0x06014C80-0x06014F5F: the title screen's sprite graphics.
  `startScreen_initGfx_802FCC0` (title screen start, section frame 232 on every boot) decompresses
  `comp_87F36A0` to 0x06013000-0x0601516F. Choosing New Game runs `load_game_802F756`'s new-game branch,
  whose `resetOverworldScene_800260C` zero-fills OAM and all OBJ tiles 0x06010000-0x06017FFF (route frame
  617 in the unsplit run); Continue takes the other branch, which clears nothing. After that, in the
  unsplit run, only battles and town cutscenes ever write these rows (route frames 0-83700 watched:
  writes at 618, the clear, and 11548 only, the latter `setupNaviDisplay_802C34E` putting the Navi emblem at
  0x06014000-0x0601407F in the tutorial battle). In the section the route writes over them through the
  sprite frame queue (`ProcessGFXTransferQueue`): 0x06014000-0x0601407F at 62221 (a battle; equal by
  60000-65000), 0x06014C80-0x06014F5F at 75928 (a fade to a map; equal by 75000-80000),
  0x06013F00-0x06013F9F and 0x06014100-0x0601417F at 101658 (the chip trader cutscene, "Whir-whir...
  Clunk!"; equal by 104000).
- OBJ tiles 0x06014080-0x060140FF (104 bytes differ): title graphics in the section, zero in the
  unsplit run since its New Game. Nothing in the route writes them until the recorded player's soft reset
  (A+B+Select+Start at section frame 247085, route 312621): `main_initToolkitAndOtherSubsystems` calls
  `resetOverworldScene_800260C` again (both runs zero there at 247086), the title screen reloads its
  graphics and the player picks Continue, so both runs have the same history from then on. That, not the
  game writing over the bytes, is why the digest test is equal from section frame 247100.

Why no input before `l` fixes it (the section's frames 464-18021 are free, Lan idle in his room at
night). The only code that clears OBJ tiles is `resetOverworldScene_800260C`, called from the boot/soft
reset path, New Game and `ow_initCreditsOverworld`; `zeroFillVRAM` stops at 0x0600DFFF, and no other
writer of 0x06013F00-0x0601416F is reachable from the room. A soft reset clears them but the title
screen then writes them again (every path to Continue passes `startScreen_initGfx_802FCC0`); New Game
clears them after the title but also runs `initNewGameData_8004DF0`, which resets the loaded game (event
flags, key items, GameState); poking the title menu choice to take that branch is the same thing. Tried
on the original (variants of beastsp_s2.trace with extra inputs at section frames 1000-2904, the
region 0x06013F00-0x060155FF watched to frame 4000, then the digest test against `~/split/ref4full.txt`
from `l` to section frame 250100; the committed section gives 151 of 11604 checkpoints equal, one window
18040-247080, palette at 916, VRAM at all):
  - PET menu opened and closed (Start, B): writes only 0x06015000-0x060155FF (the menu's sprites); 151
    of 11604, window 18040-247080; game RAM at `l` differs in 1753 EWRAM and 516 IWRAM bytes (menu work
    areas)
  - Chip Folder opened from the PET menu: writes 0x06014800-0x06014CFF; 151 of 11604, same window; RAM at
    `l` differs in 13182 EWRAM and 4008 IWRAM bytes
  - L (MegaMan speaks), Select: no write to the region; 151 of 11604, same window (L: 2019 EWRAM bytes
    differ at `l`)
  So the window cannot shrink from this side: its end is the 104 bytes at 0x06014080 that only the soft
  reset at 247085 rewrites, and every earlier region is as long-lived as the first battle (62221), map
  change (75928) and cutscene (101658) of the route that write over it. A split that starts a section
  right after a soft reset of the route (here at route frame 312621, the route's own title and Continue)
  would have no stale VRAM at all: both runs boot through the title screen and load a save there.

Measured 2026-12-04 on the build host (the port is the 9a362d54 build, unchanged). Unsplit reference:
`beastsp` 43.5 min lockstep.

- Section 1 on the port: `tools/verify/lockstep.sh` exit 0, 4185 checkpoints, 121 s (the original cached).
  Its dumped save is byte for byte what a run from the blank `beastsp.sav` dumps.
- Section 2 on the port: `tools/verify/lockstep.sh` exit 0, palette, VRAM and OAM identical at all 89474
  checkpoints to game frame 1789460, 2515 s with four other replays on the host (2033 s alone, the
  run before this change; before the landing fix: exit 1 at 46760, then at 370480 with only the seed
  lines fixed).
- Section 2, digest test (original only, against the unsplit run's digests at route frame = section
  frame + 65536, every 4 frames: `split_route.compare_digests`), from `l` = 18022 to the end:
  - committed (game variables and the key-repeat phase, nothing else; from lockstep's `orig.txt`):
    77119 of 88572 checkpoints equal; the 11453 that differ are one window, 18040-247080 (VRAM at all
    of them, palette at 916: the stale VRAM above); equal at every checkpoint from 247100 (after the
    route's soft reset at 247085) to 1789460
  - the same plus VRAM and the palette buffers copied from the unsplit run at `l` (the old seed, for
    comparison only): 88560 of 88572 equal; only 18040-18260 differ (12, the camera above), equal
    from 18280 to the end, so nothing but the stale VRAM and the camera window is left
  - before this change (the old seed, no key-repeat phase): 8391 of 88572 equal (first drift of the
    menus at 116960); with only the game variables and no key-repeat phase, 0.
- Wall time: section 1 alone about 2 min plus section 2 about 34 min (alone) against 43.5 min unsplit.
  Splitting once this early saves little (section 1 is 2 minutes); the point is that sections can
  run on different hosts at once.

Soft resets (`split_route.py resets TRACE [--verify]`). `main_static_screen_fade_8000454` reboots the
game (`entryRomInit_800023C`, `main_initToolkitAndOtherSubsystems`) when A+B+Select+Start are all held
and one of them is newly pressed, a screen fade is active and the main mode `i_joGameSubsysSel`
(0x0200A480) is not 0x10; after the reboot the main mode is 0x10 (title screen) and the u16 frame
counter `iCurrFrame` keeps running. Without the fade the combo does nothing, so `resets` lists the key
presses and `--verify` replays the route on the original and reads the main mode 3 frames before and
after each one. beastsp, the only route with the combo (none of the other 18 traces has it), route
frames (section frames of `beastsp_s2` are 65536 less):

    route frame   main mode -3 -> +3   gap from the previous split point
       312621     0x04 -> 0x10 reset    312621
       994953     0x04 -> 0x10 reset    682332
      1000242     0x04 -> 0x04 none     (no fade: B joined A+Select+Start in the overworld)
      1000263     0x04 -> 0x10 reset      5310
      1079124     0x04 -> 0x10 reset     78861
      1088172     0x04 -> 0x10 reset      9048
      1498706     0x04 -> 0x10 reset    410534
      1515960     0x04 -> 0x10 reset     17254
      1571036     0x04 -> 0x10 reset     55076
      1811035     0x04 -> 0x10 reset    239999
      1816273     0x04 -> 0x10 reset      5238   (route end 1855000: 38727 more)

So 10 resets. As split points they need no save prompt and no input edit (the recorded player already
goes through the title and Continue). (The reboot clears the OBJ tiles that made the stale-VRAM window
above, but not BG VRAM: see the soft-reset split below.) The longest piece is 312621-994953 (682332 frames, 37% of the route), so splitting at every
reset bounds a section at about 16 of the 43.5 minutes; the bedtime prompts inside that piece would cut
it further. Measured 2026-12-04 on the build host with the original: the dumps of
`--dump-mem-at-when` at each press -3, +3 and +40 (40 frames after 1000242 shows 0x10, from the press
at 1000263); `resets --verify` itself printed the same, 29 min on the build host.

Soft-reset split (`tools/traces/beastsp.resets.toml`, sections `beastsp_r1`..`beastsp_r11`; `reset = true`
in `split_route.py`). Section 1 is the route from power-on to the first reset; each later section starts
right after a reset and ends with the next one, so the 11 sections cover the whole route and replay side
by side:

    tools/verify/split_route.py write tools/traces/beastsp.resets.toml   # .trace/.poke (pure; committed)
    tools/verify/split_route.py sav tools/traces/beastsp.resets.toml     # the 11 .sav (git-ignored), 36 min
    tools/verify/split_route.py seed tools/traces/beastsp.resets.toml    # the 10 .fix (committed), 31 min
    tools/verify/split_route.py check SPEC K REF4.txt                    # digest test of section K
    tools/verify/split_route.py stale SPEC [K ...]                       # where it differs, and why
    tools/verify/lockstep.sh ROM tools/traces/beastsp_rK.trace END              # END = the section's `end`

How a section after the first starts. Keys drive the work of the frame after the one they are read in, so
the reboot runs in the work of route frame press + 1 (`resume`; dumps on the original: main mode 0x04 at
press + 1, 0x10 and the cooldown 0x0A at press + 2). The section is a cold boot with the unsplit run's save
memory at the reset, nothing pressed in frame 0 (the cold boot's init: the reboot's
`main_initToolkitAndOtherSubsystems` plus `SeedRNG`), and at the end of frame 0 (main_awaitFrame's first
entry, `0:0` lines of the `# poke-live` .poke) writes that make it the unsplit run's state after the reboot
frame:

- the u16 frame counter `iCurrFrame` (0x0200A210) = l = resume mod 65536: the reboot does not clear it, and
  the RNG and blinks mix it in. mgba_run's unwrapped counter takes the jump 0 -> l as a forward step, so
  section frame f is route frame f + shift, shift = resume - l, a multiple of 65536 (16, 12, 8, 4 or 0 mod
  20, all covered by the every-4 reference).
- `seed` (copied from the unsplit run by `split_route.py seed`, one replay for all ten): the five RNG words
  (0x020013F0, 0x02001120, 0x02001064, 0x0203CBE4, 0x0203F4A4; a cold boot runs `SeedRNG`, the reboot keeps
  them running); the reset cooldown byte 0x0200A484 (0x0A after a reboot, 0 after a cold boot); and
  `eJoypad` 0x0200A270-0x0200A283 from the dump at `resume` itself (`@0`: right after that frame's joypad
  update). The reboot does not touch the joypad state, and the route still holds A+B+Select+Start there;
  without it those keys are fresh presses on the title's first frame. It carries the key-repeat phase,
  which reads resume mod 5 at all 10 resets (the reboot does not reset it either).

Then the route's keys of `resume`, its inputs and writes after it, shifted: the recorded player's own Start
presses and Continue. Not copied: VRAM, palettes, the rest of EWRAM (on r2's title 68216 EWRAM bytes
differ from the unsplit run's, 55110 of them in sound and decompression buffers by `tools/handoff_diff.py`). The `.sav` is made with a replay of the route to each
reset (`--dump-save`), not from `--dump-mem-at-when`'s `save` region: that one is read 32 bits at a time
and SRAM's 8-bit bus repeats the first byte of each word, so the earlier `~/rsplit/d_*.save.bin` are not
saves; a section started from one had no Continue on the title and played New Game.

Results, 2026-12-04 on the build host (the original for the digest test; the port is the 9a362d54 build,
unchanged; the 11 lockstep runs started at once, 22 replays on the host's 16 threads next to the `stale`
replay and two `check` runs, so the times include that contention):

    section  route frames       frames   digest test: equal / compared; last diff  stale differing bytes   lockstep
    r1             0-312622     312623   15632 of 15632                            -                       exit 0, 15632 checkpoints, 499 s
    r2        312623-994954     682332   24390 of 34117: VRAM 245000, pal 57760  109 at 186945, 0 at the end   exit 0, 34117, 1037 s
    r3        994955-1000264      5310   0 of 266: VRAM at end, pal 13040          15573 -> 1642           exit 0, 266, 28 s
    r4       1000265-1079125     78861   0 of 3943: VRAM at end, pal 18680         1627 -> 607             exit 0, 3943, 162 s
    r5       1079126-1088173      9048   0 of 452: VRAM at end, pal 32120          4648 -> 1725            exit 0, 452, 25 s
    r6       1088174-1498707    410534   0 of 20527: VRAM at end, pal 40000         114 (from 121704 on)    exit 0, 20527, 694 s
    r7       1498708-1515961     17254   0 of 863: VRAM at end, pal 58280          1854                    exit 0, 863, 57 s
    r8       1515962-1571037     55076   0 of 2754: VRAM at end, pal 9220          2328 -> 1762            exit 0, 2754, 142 s
    r9       1571038-1811036    239999   0 of 12000: VRAM at end, pal 66380        1762 -> 223             exit 0, 12000, 445 s
    r10      1811037-1816274      5238   0 of 262: VRAM at end, pal 41960          14241 -> 2309           exit 0, 262, 20 s
    r11      1816275-1854999     38725   0 of 1936: VRAM at end, pal 48240         2386 -> 223             exit 0, 1936, 82 s

(Section frames in the digest columns; route frame = section frame + shift: 262144 for r2, 983040 r3-r4,
1048576 r5-r6, 1441792 r7, 1507328 r8-r9, 1769472 r10-r11.) OAM is equal at every checkpoint of every
section, the palette from the end of the title and the save's first map on (400-7300 frames after the
reset: palette entries the title does not set keep the old game's colours in the unsplit run, r2 at section
frames 50556 and 50656: 764 bytes differ, all unchanged in both runs since the reset; the title's fades act
on them, so a few differ without being byte-for-byte stale), and VRAM differs at every
checkpoint of r3-r11 and of r2 until section frame 245000 (route 507144), after which r2 is equal to its
end. Why VRAM: the reboot does not clear BG VRAM, so after a reset the unsplit run keeps there what
earlier maps loaded and the cold boot has zero (on r2's title 46429 bytes differ, all in
0x06000000-0x0600DFFF); the save's maps write over most of it, and the rest stays until a later map
loads tiles there (r2 at 245000). At
the end of r4, for example, 607 bytes: 0x0600CD00-0x0600CFFF (498) and 0x0600DF00-0x0600DFFF (109).
`split_route.py stale --samples 6` (palette, VRAM and OAM of every section and of the unsplit run at 6
frames spread over each section, 1914 s) shows that every differing byte is stale: at all 50 frames after
the first, each byte that differs is unchanged in both runs since the section's first frame ("0 differing
bytes that are not stale"; the counts above are the first sample after the title -> the last). So the
sections replay the unsplit run's game: the only difference is VRAM nobody wrote since the reset, which
only a VRAM write (not allowed: graphics are never copied from the unsplit run) could remove.

Wall time: the 11 lockstep runs together took 17.3 min (11:24-11:41), set by the longest section, r2
(1037 s), against 43.5 min unsplit; the next longest are r6 (694 s), r1 (499 s) and r9 (445 s). r2 is 37% of
the route; the bedtime prompts inside it would cut it further.

r2 cut at its bedtime prompt (2026-12-06; `beastsp_r2a`, `beastsp_r2b` in `beastsp.resets.toml`, replacing
`beastsp_r2` in `routes.tsv`; the `beastsp_r2` files stay for the symbol database's `--route beastsp_r2`
reproduce lines and `boss_owned.tsv`). The soft-reset section r2a (route frames 312623-475925, section frames
50479-213781, shift 262144) runs to the first bedtime prompt in Lan's room, "Do you want to save what happened
today?" (route frame ~475830, section frame 213690 of the old r2), with the answer changed to Yes by an
`[[section.edit]]` (Right released in 475843-475848; `edit` now works on a `reset = true` section too) and ends
after "All saved!". `split_route.py sav SPEC --only beastsp_r2b` runs r2a on the original and dumps the save
as r2b's `.sav` (4 min), `seed SPEC 3` copies the game variables at `resume` (7.5 min: one replay of the unsplit
route), `check SPEC 3 REF4.txt` is the digest test (reference: `mgba_run --digest-every 4` of the unsplit route
to 995000). r2b is the bedtime-split kind (`beastsp.split.toml`'s section 2: cold boot, START, Continue,
`bringup`; `resume` 475774 = the route frame the walk to the bed starts, 12 frames before the A press, as in
s2, found by the same pattern of keys; l = 17022 = resume mod 65536, shift 458752 = 7 * 65536), then the route's
inputs to the next reset (cut 994955, `end` 536203), with the s2 seed list and `key_repeat_phase`. r2b's section
frame f is route frame f + 458752 (old r2 frame f + 196608). Digest test of r2b against the unsplit run
(25959 checkpoints at every 20th section frame, 17040-536200): OAM equal at all of them, palette from 36480 on,
VRAM never (stale tiles that nothing writes before r3's reset, as in s2). Not every save prompt works as a cut:
r2 has a second one at route frame ~569240, but it is a save point in Undernet 2, not Lan's room. The section
loads there (the game restores the net position), but its palette and sprites never match the unsplit run's
(OAM and palette differ at every checkpoint: 184 of 184 compared for resume 568620, 79 of 79 for 569211): net palette animation state and similar
timers are not in the save and not seeded. r6 has no bedtime prompt (a screenshot template of the prompt text,
checked every 2 hardware frames over the whole section); its saves are the post-battle autosaves of the net
(`battle_endBattleSave`), whose loads put MegaMan back in the net at the saved spot, with the same stale-state
problem.

Suite wall time with r2a/r2b (spare box, 16 cores, port 656320a9 from master, `tools/verify/suite.sh -j 14`, 119 routes, every
one exit 0): the cold-cache run took about 54 min (the mgba_run hash had just changed, so the original cache
was empty), the second run 1337 s with the old scenario order and 1165 s (19.4 min) after the order change
below. Per route in that run (s): r2b 1164, r2a 887, r6 834, r1 688, r9 540, scenarios 545-862. So the 16 min
target is not met: r2b (519k frames) and r6 (410k) are the two longest routes, and with 14 lockstep
jobs (two emulators each) on 16 cores each runs about 1.25 times slower than alone. The second bedtime
prompt of r2 cannot cut r2b and r6 has none (above); r6 stays whole. Order: `tools/verify/suite.sh` used to start
scenarios by the frames after `from`, but the port (and an uncached original) replays from a cold boot to
`from`, so scn_w4m_ncs (from 370680) started at 795 s and ended the run at 1337 s; it now sorts every route by
its end frame. Coverage: execution maps made on the spare for beastsp_r2a (6 min) and beastsp_r2b (18 min incl. states) and
for the five re-based scenarios; `tools/verify/coverage.py target --spare` reads 724 never-run target functions, the same as
before the cut (goal 3: at most 734).

Game RAM (`tools/verify/ramcheck_sections.py run`, then `analyze`; original only, dumps in
$RAMCHECK_DIR, default ~/ramcheck): each section's EWRAM and IWRAM at route frame P - 3 (P the press that
ends it; r11 at 1854990), plus 650000, 1300000 and 1700000 inside r2, r6 and r9, against the unsplit run at
the same route frame. A differing byte is stale when the unsplit run has the same value at the section's
start (reset + 3) as at the compare frame and so has the section. Measured 2026-12-04 on the build host
(one unsplit replay to 1854990 and the 11 sections side by side, about 30 min; a second run from scratch
gave the same output):

    section  route frame  EWRAM differ / real  IWRAM differ / real
    r1         312618          0 / 0              0 / 0
    r2         994950         43 / 0              0 / 0     (650000: 44 / 0, 0 / 0)
    r3        1000260       5010 / 0             68 / 2
    r4        1079121        351 / 0              0 / 0
    r5        1088169      22734 / 0             63 / 3
    r6        1498703        298 / 0              0 / 0     (1300000: 315 / 0, 0 / 0)
    r7        1515957      17159 / 0            189 / 2
    r8        1571033        814 / 0             83 / 0
    r9        1811032       1038 / 0             36 / 0     (1700000: 1517 / 0, 113 / 0)
    r10       1816270       2693 / 0             41 / 2
    r11       1854990       2229 / 0             42 / 3

eEventFlags (0x5A8 bytes), the map, GameProgress, zenny and bugfrags are equal at every compare frame;
palette and OAM too. The real IWRAM bytes are single bytes past `end_file_3007B00`, at 0x03007F37,
0x03007F4C, 0x03007F5C and 0x03007C38-0x03007C39: stack, where what is left depends on where interrupts
fell; not traced to a writer, and nothing that follows differs. So every section ends in the unsplit run's
game state.

New recordings: `tools/record.sh NAME START.sav` (the user plays; inputs and a
frame counter are shown on screen; start/end saves are stored), checked with
`tools/verify/check_recording.sh NAME`, logged in `tools/traces/SESSIONS.md`.

Other tools: `tools/speed.sh` (speed vs the original), `tools/profile.sh`
(cycle profile per function), `tools/stackuse.sh`, `build-tools/mgba_run`
(headless runner; `--bios-intro` boots through the BIOS logo as hardware does,
`--call-snaps` runs captured calls, `--dump-at-game`, `--stall-frames`).

## 4. Converting functions

**Now (from 2026-12-07):** one Claude conversion path, plan step 1 of the assessment. Claude writes each
function from farm.py's prompt (conventions, contract, callee wrappers, assembly, lifted C); farm.py's
test decides (compile, register contract, difftest on captured and random calls, leftovers lint), with
one repair round. Batches go by subsystem, executed functions first, and each batch runs the static
sweeps, then the suite on the spare box. The register-form bodies the routes execute (1,852) are typed
before new code is converted, starting with `tools/abi/retype_queue.tsv`. The pilot that measured the
cost (9 of 10 passed, about 12k tokens per function) is `docs/reviews/2026-12-07-claude-pilot/`.

- **Command:** `python3 tools/claude_convert.py run --source FILE.s --install` (one bn6f source file per
  batch; `pick` lists the candidates, `report` gives tokens and failures, `uninstall NAME...` takes a function
  out after a failed route). The model is `claude -p` with no tools: haiku first, sonnet when haiku fails,
  one repair round each. Then the sweeps and the full suite on the spare.
- **Measured on the first batch** (ow_player.s, 2026-12-07, commits 00313061 and 3cb54fc3): 28 attempted,
  25 passed farm.test, 21 installed (haiku 17, sonnet 4), suite check/claude-ow2 123 of 123 in 571 s.
  1.05M tokens in all (input, cache writes and output), 37.6k per function; weekly meter 54% -> 55%:

  | Size | Functions | Tokens per function |
  |---|---|---|
  | 32 bytes or less | 7 | 7.0k |
  | 33-100 bytes | 13 | 16.2k |
  | 101-200 bytes | 3 | 78.7k |
  | over 200 bytes | 5 | 111.3k |

- **Captures for the new pool** (2026-12-19): the `--new` pool was empty while 294 executed lifted-only functions
  had no captured calls. 69 run in IWRAM (mgba_run `--snap-funcs` takes ROM addresses only); 11 never run their
  entry (the maps have PCs inside the unit only); the other 214 had a `wf capture` that saved 0 calls, because it
  steps the window of the first route its execution map names, and three scenario maps (scn_hp_r4_bass,
  scn_hp_r11_ai18, scn_tier_r11_1) list code their current recordings never run (made before the recordings were
  rebuilt; the map JSON holds no fingerprint of the recording). Whole-route captures, every route whose map
  names the function, shortest first, filled 188 of them (the other 26: 25 named only by those three maps, 1 by none): `KEEP_INTERRUPTED=1 tools/convert/capture.sh
  build-snapshots tools/traces/ROUTE.trace 0 END 40 NAME...`. Check that a map is stale: the same command on
  scn_hp_r4_bass for `aiAttack_windupAndCollectTargetPanels_81023C0` saves 0 calls, while
  `build/intervene/exec-maps-spare/scn_hp_r4_bass.json` has its entry 0x081023C0. Count:
  `python3 tools/claude_convert.py pick --max-bytes 400 | wc -l` (0 before, 187 after).
- **Retype** (plan step 3): `python3 tools/claude_convert.py run --retype --limit 40 --install` types
  executed register-form bodies (queue rows in `tools/abi/retype_queue.tsv` first, then bn6f order; one laid-out
  part, at most 400 bytes, captured calls, one entry). Always pass names to `install`: a bare `install` installs
  every passed result in build-claude-convert. `finish` drops the queue rows and lowers the lint baseline.
  14 batches on 2026-12-07 (log: `docs/reviews/2026-12-conversion-log.md`): 600 attempted, 596 passed farm.test,
  539 installed, every batch 123 of 123 routes on a clean build; 9.24M tokens, 15.4k per function; weekly
  meter 55% -> 65%:

  | Size | Functions | Tokens per function |
  |---|---|---|
  | 32 bytes or less | 275 | 9.2k |
  | 33-100 bytes | 287 | 19.4k |
  | 101-200 bytes | 30 | 30.6k |
  | over 200 bytes | 8 | 27.6k |

  Taken out after installing: 9 that leave r4-r7 or the v flag changed (the gate's preserves check sees them,
  farm.test does not), 1 that hangs beastsp_r1 at game frame 62720 (`chatbox_80416F0`) and 4 that failed the
  batch-2 suite. Run suites on a clean build (`rm -rf cport/build` first): incremental builds on the spare kept
  stale objects and misled a bisect.
- **Idiomatic rewrite** (2026-12-10): `python3 tools/claude_convert.py pick --idiomatic --reasons` lists typed parts
  that fail `tools/north_star.py` `idiomatic()` and that a route executes (captured calls, one function in the
  part, at most 400 bytes): register-names-only first, then offsets-only, then the rest, smallest first.
  `run --idiomatic [--limit N]` gives the model the installed part, the places that fail (`north_star.snippets`),
  the symbols/db summaries of the function and its callees, and the `o<Struct>_<Field>` names that have each bare
  offset's value (`cport/include/bn6f_syms.h`). It renames register-named values, replaces a bare offset by a named
  one only when the struct is known (else the number stays and the result fails), and renames the `.r0` fields of a
  generated `call_X_result` typedef. A result passes only when `farm.test` passes (as for a typed conversion) AND
  `idiomatic_text()` accepts the code as it would be installed; a repair round gets the list of places left.
  Results live in `build-claude-convert/_idiomatic/NAME` (a typed part keeps its own conversion result, and the
  stock of new conversions never sees these). `install --idiomatic NAMES` replaces the whole part like retype
  (old part in `_idiomatic/NAME/old_part.c`); `uninstall --idiomatic NAMES` puts it back. `batch --idiomatic N`
  takes N candidates into a batch (a restart of a running batch loop is needed to pick the option up; the commit
  message says "idiomatic batch"). Pilot, 20 parts (10 register-names-only stubs, 10 offsets-only), nothing
  installed: 20 of 20 passed both checks.
- **Struct access rule** (2026-12-11, user): idiomatic C reads and writes memory as C struct fields, typed globals and
  arrays, never with LD*/ST* and never as a base plus an `o<Struct>_<Field>` offset. `A_eToolkit + oToolkit_RenderInfoPtr`
  read with LD32 is `eToolkit.RenderInfoPtr`; `ST16(render_info + oRenderInfo_BGScrollXOffset, v)` is
  `eToolkit.RenderInfoPtr->BGScrollXOffset = v` (2026-12-11, user: a pointer field is a real C pointer where its
  pointee is a struct, `RenderInfo *RenderInfoPtr`; see "Typed pointer fields" below for what keeps one a u32). Hardware registers are `REG_DISPCNT` and the other GBATEK names, not addresses. Memory with no
  struct yet (a table at `A_byte_2011860`) cannot be level 1 until symbol work gives it one. `north_star.failures()`
  has three more criteria for it (memory macro, offset constant, hardware by address); the Next adapter and the
  generated wrappers are not judged. The count 725 idiomatic parts fell to 100 (`rewritten()` 1,710 to 391) on the
  commit that added them: the rewrite pass (a later task) converts the rest.
  **The header** is generated: `python3 tools/abi/gen_structs.py` writes `cport/include/bn6f_structs.h` (tracked;
  game.h includes it) and `cport/bn6f_globals.ld` (tracked; `gba.ld` INCLUDEs it). Rerun it after a change to
  `bn6f/include/structs/*.inc`, `bn6f_syms.h` or the RAM labels; it fails when an offset differs from `bn6f.elf` or from
  `bn6f_syms.h`. Every field has `_Static_assert(offsetof(...))`; each struct with a `Size` marker has one on sizeof;
  u0 names that share a byte with a sized field (`Type`, `TypeAndSpriteOffset`) are members of a union with it;
  `ObjectHeader` is the common prefix of BattleObject and the overworld objects (asserted per struct; a function that
  only touches the header takes `ObjectHeader *`, its callers pass `(ObjectHeader *)obj`). A RAM instance
  (`eToolkit`, 362 of them from `ewram.s`, `iwram.s`, `iwram_data.s`) is `extern` on the GBA, placed by absolute
  linker symbols (no allocation: `.text` and the ROM are byte-identical with and without the header), and a `*G(T, addr)`
  macro in the host build. A struct a game file still defines for itself (`StartScreen` in menu/start_screen.c) is left to
  that file until its copy is deleted; a register the file defines itself is skipped; `LCDControl` and `MosaicSize`
  (bn6f_equates.h constants that are also field names) are `#undef`ed. Check: `make -C cport` (full build, `./build.sh`
  to relift), then compare `arm-none-eabi-objcopy -O binary -j .text` of the elf before and after.
  **Typed pointer fields** (2026-12-11, user: `G(T, x)` is not idiomatic outside the Next adapter; the host builds are
  -m32, see "Host builds are 32-bit"): `gen_structs.py` writes a `ptr` field as `T *Name` when its pointee is a struct
  in the header (`PTR_OVERRIDES` and the `...Ptr` naming rule), 4 bytes on both targets (`_Static_assert(sizeof(void *)
  == 4)`; every offset assert is unchanged), and as a `u32` with `-> void` or `-> T` in its comment when it is not. A
  field is typed only if no code in `cport/src` and `cport/include` uses it as a number: `p->F + 0xA0` would scale
  by `sizeof(*F)` (a silent change of behaviour), `u32 x = p->F` and `p->F = x` stop compiling. A use is safe when it
  is `G(T, path.F)`, `path.F->member`, a cast to an integer type, `!path.F` or a comparison with 0, and a name shared by
  several structs is typed only if every use of the name is safe (`python3 tools/abi/gen_structs.py --ptr-uses` lists
  each field with its unsafe uses: the places a rewrite has to change before the field can be typed). Regenerate the
  header (`python3 tools/abi/gen_structs.py`) after batches: a field flips to `T *` by itself when its last unsafe use
  is gone, and the struct pass then drops the cast at every `G(T, ...Field)` (next entry). Counts, 2026-12-11: 79
  pointer fields, 8 typed (Joypad, Camera, CutsceneState, Chatbox, SubMenu, S200A220, BattleState, BattleObject), 71 u32:
  16 have a known pointee and keep unsafe uses (GameStatePtr 4, RenderInfoPtr 1, BattleStatePtr 7,
  OverworldPlayerObjectPtr 3, NaviStatsPtr 5, CollisionDataPtr 30, AIDataPtr 27, RelatedObject1Ptr 169 ...), 55 have no
  struct to point to. GBA proof (a
  full `make -C cport` of a scratch copy before and after, `objcopy -O binary -j .text`): 69 of 5,279,124 bytes differ, in 4
  functions of unchanged size. `object_lobbedObjectUpdate`, `sub_80DAABC` and `NPCCommand_jump_if_cutscene_var_equals`
  get another register allocation or instruction order (same instructions once registers are ignored);
  `chatbox_storeWord_8045EDC` folds an `adds` into the store offset (`str r,[r,#0x4c]`, plus a nop). LTO inlines code
  whose operand is a pointer now, and the compiler schedules it differently. A header whose pointer fields are all
  `u32` (the same file otherwise) gives a byte-identical `.text`. The route suite on the spare is the proof for these 4.
- **Pointer pass and header sync** (2026-12-11, user: `G(T, x)` is not idiomatic, so a part that follows a still-`u32` pointer
  field can never reach level 1; `tools/ptr_pass.py`, `tools/header_sync.py`, `batch --ptr-pass N`; no model). Of the 79 pointer
  fields, 55 have no struct to point to and 8 were typed; the other 16 have a known pointee and keep numeric uses.
  `python3 tools/ptr_pass.py stats` lists, per field, its uses by kind and what is left in the way:
  - **null** `p->F = 0;` becomes `p->F = NULL;` (NULL is the constant 0 of bn6f_equates.h, so both field types take it);
  - **wrap** `u32 x = p->F + 4;` becomes `u32 x = (uintptr_t)p->F + 4;`: the number is made from the pointer on purpose,
    and an integer cast before the field is a use `gen_structs` accepts whatever follows it (it casts the field first, so
    there is no scaling by `sizeof(*F)`); a local that struct_infer types (`u32 g = eToolkit.GameStatePtr;`) is not wrapped:
    it becomes `GameState *g` by struct_infer and the struct pass;
  - left, counted: `store: u32 parameter` (`obj->F = parent_addr;`: struct_sig retypes the parameter, the store is a pointer
    store then), `store: u32 value` (a register or a result field), `store: pointer value` (`p->F = (uintptr_t)q;`) and
    `store: global address` (`p->F = A_eName;`): these two need the typed field to compile, so they are the next step
    after a flip, `infer`, `compound` (`p->F += 4`), `address-of`, `outside part` (a file head or a header).
  A field is READY when only null and wrap uses are left; every edit stays only if the part's GBA object code (cast_pass's
  compare) is identical with it, and each part passes farm.py's test (`batch --ptr-pass N` takes groups of ready fields'
  parts, a group is the parts that share a field, all or nothing; results in `build-claude-convert/_ptrs/NAME`, reused by input
  hash; the commit message says "Ptrs batch").
  **Header sync.** The generator reads uses by their text, and a typed use (`Joypad *j = toolkit->JoypadPtr;`) looks unsafe to
  that rule (a regeneration in this state un-typed Joypad, Camera, Chatbox, SubMenu and S200A220 and broke 12 files). So
  `tools/header_sync.py sync` writes the proposed header to a scratch include directory, compiles every file of the tree
  (GBA and -m32 host, `-fsyntax-only`, int-conversion and incompatible-pointer errors on: about 8 s) and keeps a field as it was
  when its change does not compile (`gen_structs.py --hold-typed/--hold-u32`). The batch runs it after every install and
  every take-out, on the tree it is going to build and suite (blocked files from HEAD), so a field flips exactly when the
  last use that needed a `u32` is gone, in the same batch as the edit, and the header goes into the batch's commit with
  `cport/bn6f_globals.ld`. A take-out that brings back a numeric use un-flips the field. cast_pass's cache is keyed by the
  header too (a cast that was removable with a `u32` field is needed with a `T *` one).
  **Prompt and picker.** Rule 3 of the idiomatic prompt says a `T *` field is followed directly (`obj->RenderInfoPtr->X`), and a
  field still `u32` means the part cannot reach level 1 yet (keep the G, stop). `north_star.ptr_field_blockers(NAME)` finds
  the parts whose rewrite needs such a field (only G() through it left, or LD/ST still to rewrite that names it);
  `batch --idiomatic` and `--idiomatic-names` skip them and list them with the field names in
  `build-claude-convert/_idiomatic/blocked-ptr-fields.tsv`. Tests: `python3 -m pytest tools/test_ptr_pass.py -q`.
  Pilot (2026-12-11, scratch copy of cport/src/game, -m32 host; `python3 tools/ptr_pass.py stats` and `list` reproduce the
  first line, `python3 tools/header_sync.py sync --game DIR --header H --linker L` the flips): of the 16 `u32` fields with a
  known pointee, 9 are ready (GameStatePtr, BattleStatePtr, RenderInfoPtr, NaviStatsPtr, OverworldPlayerObjectPtr,
  S2001c04_Ptr, Unk200f3a0_Ptr, BattleObjectPtr, Warp2011bb0_Ptr): 34 wrap edits in 33 parts (9 groups), 33 of 33 pass
  `farm.test`, GBA object identical for every edit; header_sync typed all 9 and the whole tree compiles for the GBA and the
  host: typed pointer fields 8 -> 17 of 79. Blockers left by field after the pass (and after struct_sig and struct_infer):
  RelatedObject1Ptr 140 (130 u32 parameters, 9 u32 values, 1 pointer value; 10), CollisionDataPtr 15 (3 parameters, 12 values; 12),
  RelatedObject2Ptr 9 (8), Unk2009740_Ptr 7 (all `infer`: 0 once the struct pass has typed the locals), Next 2, Prev 1,
  AIDataPtr 1. Struct pass over the scratch copy with its header: `G(T, field)` casts it can drop 81 -> 533, parts it makes
  idiomatic 8 -> 32 (+24 unlocked). The route suite on the spare is the proof for the GBA code of the flipped fields (a typed
  pointer is scheduled differently by LTO in a few functions, see above).
  **Flip** (2026-12-21; `python3 tools/ptr_pass.py flip`): a field that code stores into cannot be typed one part at a time
  (`p->F = q;` needs the typed field), so `flip` types the fields in the header and rewrites every use in the tree in one step
  (pointer stores, `&eName`, `G(T, number)`, `(uintptr_t)p->F` for reads); header_sync keeps them typed afterwards. All fields
  with a known pointee are typed since (`python3 tools/ptr_pass.py stats` lists none): the last nine and the seven object
  pointers of AIData, AIAttackVars and CollisionData, which captured calls hold battle-object addresses or 0 in.
  **Two widths** (2026-12-21): a struct file gives the bytes that the game also reads as a word or halfword a second name in a
  `union` (`XCoord` over X and X16, `ExtraWord64` over the extra variables, `HitElementAndAttackElement`), and the struct pass
  takes the member that has the width of the access: `LD32(obj + oBattleObject_X)` is `obj->XCoord`.
- **Struct pass** (2026-12-11; `tools/struct_pass.py`, `batch --structs N`; no model): rewrites the typed functions of
  a part from `LDn(A_eX + oX_F)`, `STn(p + oX_F, v)` and `LD16(A_<io label>)` to `eX.F`, `p->F = v;`, `REG_DISPCNT`,
  and a pointer field chain to `G(GameState, eToolkit.GameStatePtr)->MapGroup`. It reads the header
  (`cport/include/bn6f_structs.h`) and `bn6f_syms.h`, never changes a signature, and leaves an access as it is, with
  the reason, when the field's width is not the access width, the base has no struct (no offset names one), the struct
  has no such member, the offsets name another struct than the base's (ObjectHeader and the BattleObject family are
  allowed), the address is not a sum, a store is used as an expression, or the access is in a wait loop (a loop that
  only reads memory; hardware registers are `volatile` and are converted there). A `u32` parameter or local used as a
  struct address becomes `T *p`: a parameter keeps its type in the signature (callers, generated wrappers, prototypes
  in other parts and the Next adapter stay as they are), is renamed `p_addr` and the body starts with
  `T *p = G(T, p_addr);`; a local becomes `T *p = G(T, <value>);`; an address used as a number reads
  `(u32)(uintptr_t)p`. A local `u32 x = A_eName;` that never changes is dropped. LDn returns a u32 and the field read
  has the type int: the pass adds `(u32)`, `(u8)` and so on only where a comparison or a shift could differ.
  Why not retype parameters: an exported typed function is called from other parts and generated wrappers, so a
  changed signature changes every one of them; the local form changes one part and that part's test proves it.
  **Pointer casts** (2026-12-11, user): in a typed function the pass also drops `G(T, x)` where x is a field path
  (`eToolkit.GameStatePtr`, `obj->RelatedObject1Ptr`) whose last field is a typed pointer to T in the header (see
  "Typed pointer fields"): `Camera *camera = G(Camera, toolkit->CameraPtr);` becomes `Camera *camera = toolkit->CameraPtr;`
  and `G(Joypad, eToolkit.JoypadPtr)->Held` becomes `eToolkit.JoypadPtr->Held`. A field that is still a u32, a pointee that
  differs from T, a value that is not a plain field path (`G(T, LD32(x))`) and the Next adapter keep their casts; the
  count is "pointer cast" in `stats`. A part whose only change is a dropped cast is a candidate like any other (`batch
  --structs N`, results in `_structs/NAME`, farm.test per part, results reused as for the other no-model steps). A
  `G(T, p_addr)` on a parameter is struct_sig's job. The loop must be restarted to pick the change up.
  A rewritten part is installed only after `farm.test` passes on its text (the test every typed conversion passes:
  captured calls, random inputs, the register, leftover and preserves checks) and the layout check accepts it
  (`tools/struct_pass.py check NAME...` runs the test; `show NAME` is the diff; `stats [--list FILE]` counts what
  changes and what is left, by reason, and how many parts end idiomatic; `list` is the batch's order).
  `batch --structs N` takes the first N parts of that order that pass (results in `build-claude-convert/_structs/NAME`,
  the old part in `old_part.c`, installs and take-outs through `claude_convert.py install|uninstall --structs`; the
  commit message says "Structs batch"). Rewriting makes the accesses plain loads and stores: the compiler may merge or
  reorder them, so the GBA code changes (34 functions of the pilot survive as symbols: 13 identical, 21 different, 136 bytes smaller overall);
  the route suite on the spare is the proof for what the test cannot see. A part whose rewrite loads a wild pointer
  that `flat_st8` (video memory byte stores) ignored fails the random-input test and stays as it is. Tests:
  `python3 -m pytest tools/test_struct_pass.py -q`; the pass is idempotent (a second pass over the rewritten game
  changes nothing).
- **Data types** (2026-12-18, goal item 7a, user; `tools/data_types.py`, `cport/include/bn6f_data.h`, `struct_pass`; no model).
  Typed C read data tables and scalars with `LD32(A_off_80F2EE8 + i * 4)` and `ST8(A_byte_2001802, 1)`. Those labels
  have no C type, so a part cannot drop the macro until a shared header declares one. `python3 tools/data_types.py scan`
  lists every label the typed C and the failed idiomatic attempts read this way and sorts it by shape: **array** (one
  width; every offset is an index or a constant multiple of the width), **jump table** (a u32 array whose ROM words are
  Thumb code addresses), **scalar** (no offset, one width), **record** (mixed widths, an `o<Struct>_<Field>` offset,
  constant offsets with no index: left for the struct stage), **refused** (video memory, I/O or SRAM, which the host maps
  specially; a name `bn6f_equates.h` or `bn6f_syms.h` already `#define`s; no such symbol at that address in `bn6f.elf`; a
  table whose reads feed a call but whose ROM words are not code addresses). `python3 tools/data_types.py show LABEL`
  prints one label with its accesses and ROM check. The element count is the gap to the next symbol of `bn6f/bn6f.elf`,
  cut to the leading run of code addresses for a jump table (a table followed by unlabelled data).
  - **Header.** `python3 tools/data_types.py header --write` writes `cport/include/bn6f_data.h` (committed; game.h includes
    it after bn6f_structs.h): `#define off_80F2EE8 ((const u32 *)(uintptr_t)A_off_80F2EE8)` and
    `#define byte_2001802 (*(u8 *)(uintptr_t)A_byte_2001802)`. Data stays at its original address on the GBA and in the host
    build, so a declaration is a cast, like `eToolkit` on the host; ROM data is `const`. Clashes with a bare constant of
    bn6f_equates.h are not declared (the label stays `LDn(A_label ...)`). Rerun it after a part adds a table.
  - **Local pointers** (2026-12-21, `data_types.label_pointers()`). `u32 e = A_t + i * 8; LD32(e + 4)` is an access of the
    label too, also after `e += 8` or through a second local. One width with a wider stride is a table of records, and a
    table whose offsets name a bn6f struct of the stride's size has that struct as its type. `struct_pass` makes the local
    a pointer: `const Rec_t *e = &t[i]`, `e->unk_04`, `e += 1`; when one value or access does not fit, the local stays.
    Rerun `header --write` and `symdb --write` when `python3 tools/scheduler.py held` shows `table` blockers: the batch
    does not.
  - **symbols/db.** `python3 tools/data_types.py symdb --write` adds a `data-inspection` evidence item to the entry of every
    declared label (or creates the entry: kind `data` in ROM, `ram` in RAM, status `probable`) with
    `reproduce: python3 tools/data_types.py show LABEL`. `python3 tools/symdb.py check` stays at 0 problems.
  - **Rewrite.** `struct_pass` reads the header: `LDn(A_t + i * W)`, `LDn(A_t + (i << k))`, `LD8(A_t + i)`,
    `LDn(A_t + i * sizeof(u16))` and `LDn(A_t + c)` (c a multiple of W) become `t[i]` / `t[c / W]`, `LDn(A_s)` becomes
    `s`, `STn(A_s, v);` becomes `s = v;`. An index that is already a byte offset (a state or step kept as the table
    offset: `LD32(A_t + state)`, 239 of the first 250 attempts the tool could not rewrite) becomes
    `t[state / sizeof(*t)]`, only for a table of code addresses or an offset the function itself scales
    (`off = kind << 2`, `off += 4`): anywhere else it can be a byte table read with `ldr`, where an unaligned read
    rotates the word and `t[i / 4]` is another value (`off_81190F4`; `beastsp_r6a` failed on it on 2026-12-21, the farm
    test did not: a misaligned random input counts as out of domain).
    `python3 tools/verify/check_byte_offsets.py --check` proves each such index in the tree from the C of its function, or
    from a traced reason in `tools/verify/byte_offsets.tsv`; the part test (`claude_convert.check`) refuses a part it
    cannot prove. Left, with a reason in `stats`: an index scaled by something else than the
    width, a width that is not the label's, an offset that is not a multiple of the width, more than one index term, a
    wait loop. `python3 tools/struct_pass.py stats` prints the parts with a data label converted. Tests:
    `python3 -m pytest tools/test_struct_pass.py tools/test_data_types.py -q` (3 older struct_pass tests fail before and
    after this change: they expect `G(GameState, ...)` where the header now types the pointer fields).
  - **Measure and recover.** `python3 tools/data_types.py count` prints how many failed idiomatic attempts
    (`build-claude-convert/_idiomatic/*/result.json`, the last attempt `not idiomatic`) have no other blocker than reads of
    data labels. `python3 tools/data_types.py stock` rewrites each such attempt and runs the idiomatic step's own check
    (`claude_convert.check`, idiomatic mode: farm.test, exports, idiomatic criteria); with `--write` a passing one is
    recorded in its result directory as a passed result (winner `datatypes`, round 1, file `datatypes.attempt1.c`, the old
    result kept as `result.before-data-types.json`), so the idiomatic install takes it with the normal gate and suite.
  - **Prompt.** An idiomatic prompt lists the declared tables and scalars the part reads (`claude_convert.data_hint`), as
    it lists the shared constants of the fields the part touches.
- **Struct inference** (2026-12-11; `tools/struct_infer.py`, runs inside `batch --structs N`; no model, no new loop
  option): the struct pass names a `u32` base from the offset constants used on it or the pointer field it was loaded
  from, so `LD8(beast + 7)` stayed "base has no struct type". The inference types such a parameter or local from the
  code around it and writes `build-claude-convert/_infer/types.json` (function, var, type, sources, evidence, fits);
  `struct_pass.plans()` loads it (`use_infer`, recomputed when a game file changes; `STRUCT_INFER=0` turns it off) and
  `function_pass` uses it only when the pass found no type of its own: the base becomes `T *p = G(T, value)` (a
  parameter `T *p = G(T, p_addr)`, which struct_sig then retypes) and its numeric offsets become fields. Sources
  (at least one direct, never offsets alone): a caller passes a `T *` variable, `G(T, ..)`, a typed global's address or a
  pointer field read (`/* -> T */`), also through a `call_` wrapper and through the `R5 = x;` before a `GUEST_CALL`
  or `GUEST_CALL_ADDR` (the handlers of the asm tables the dispatcher names); b callee whose every `return` is one
  `T *`; c load of a pointer field, or a `G(T, ..)` or global address; e (2026-12-21) captured calls: every captured value
  of an entry register (`build-snapshots/NAME`, `entry_registers()`) is the address of a typed global of one struct (any battle
  object counts as `BattleObject`). A register entry value (`R5` of a Next function) has a type only when a caller passes one or
  the captured calls show it, and not when the function wrote it first. Check d: every access
  on the base is one field of T (offset and width); conflicting sources reject it. Commands: `python3 tools/struct_infer.py
  stats|show NAME|run`; `python3 -m pytest tools/test_struct_infer.py -q`. Counts on a snapshot of cport/src/game
  (2026-12-11, `struct_pass.py stats --game DIR` with `STRUCT_INFER=0` and without): 152 bases in 136 functions (25
  parameters, 127 locals; sources a 25, b 0, c 127); accesses converted 10,808 -> 10,854, "no struct type" 11,701 ->
  11,655, parts that change 1,803 -> 1,819, parts that would end idiomatic 15 -> 16. Rejected: no source 4,446 (mostly
  buffers, copy loops and handlers reached through a pointer stored in data, not through an asm table), 99 offsets
  that do not fit, 54 indexes, 6 conflicts. Pilot on a scratch copy: 22 parts differ with the inference; with 28
  others, 50 parts through farm.test: 46 passed; the 4 failures are random-input crashes of a wild pointer (the pass's
  known case) or fail before the pass.
- **Cast pass** (2026-12-11, user; `tools/cast_pass.py`, `batch --casts N`; no model): removes the casts and
  conversions that change nothing from the typed functions (not the Next adapter, call_ wrappers or `register form: why`
  functions), see "Redundant casts" in the C level section. Edits (kinds plain, double, roundtrip, zext, temp) are tried
  all at once per part and one by one when that differs, in rounds until nothing more is accepted; an edit stays only
  when the GBA object (arm-none-eabi-gcc, cport/Makefile flags, -Os, one object per part with `-ffunction-sections
  -fkeep-static-functions`, `-Werror=int-conversion -Werror=incompatible-pointer-types`) is identical. An idiom whose
  code differs is counted ("differs") and not applied. The compare does not see LTO inlining across files or the 64-bit
  host build: `check NAME...` runs farm.test on the new text as for every installed part (a part that fails farm.test
  before the pass too is accepted on the identical object alone and says so), and the route suite on the spare is the
  last proof. `python3 tools/cast_pass.py stats` counts (all typed parts, 1.5 minutes on 16 cores), `show NAME` is the diff,
  `list` the batch order (executed parts, most edits first), `apply NAME...` writes without a test. `batch --casts N`
  takes the first N parts of that order that pass (results in `build-claude-convert/_casts/NAME`, install and take-out
  through `claude_convert.py install|uninstall --casts`; the commit message says "Casts batch"). Stats on 5,568 typed
  parts: 4,044 casts found, 2,851 edits accepted with identical code (plain 2,675, double 138, zext 24, roundtrip 10,
  temp 4) in 1,266 parts; 543 zext and 44 temp candidates left because their code differs (a signed or wide value).
  Pilot on a scratch copy, 50 parts (battle_objectFlinchStep first; its `if (--obj->Timer == 0)` has the same object):
  all 50 whole files that changed (26 files) compile to identical objects; farm.test: 46 pass, 4 fail the same way
  before the pass. Tests: `python3 -m pytest tools/test_cast_pass.py -q`.
- **Constants pipeline** (2026-12-11, user: magic numbers are not idiomatic; `tools/constants.py`, `tools/constants_pass.py`,
  `batch --constants N`; the rule is in the C level scale above). Four steps, each a command:
  1. `python3 tools/constants.py inventory` lists every magic literal of the typed functions with its context (what it
     is assigned to or compared with: `field:BattleObject.CurAction`, also through a local that holds the field and
     through `ST8(p + oBattleObject_CurAction, 4)`; `arg:NAME#K`; `ret:NAME`; or var/idx/scale/add/other, which are
     counted and not named) and, for field contexts, the numbers the assembly stores or compares
     (`mov r0, #4; strb r0, [r5, #oBattleObject_CurAction]`). Output: `build/constants-inventory.tsv`; `top N` ranks the
     groups, `show KEY` prints every use.
  2. Existing names first (`map`): a `struct_const` of the same field in the same struct (OBJECT_FLAG_*), or a bn6f
     constant that starts with the field's own words (CUR_STATE_DESTROY). A name that only shares a word (GFX_ANIM_LOOP
     for CurAnim, MOVEMENT_FLAG_* of another struct's CurAction) is not a candidate.
  3. New names (`propose KEY...`, Claude Haiku via name_data.ask): the reply is refused unless the prefix is UPPER_SNAKE_,
     the name is not only the digits, is not an identifier of cport/src, cport/include or bn6f.elf, the value is used in
     that context, and a cited function really uses it there. Result: `symbols/constants/GROUP.yaml` (hypothesis).
     `generate` turns the group files into `bn6f/constants/enums/recomp_constants.inc` (`.equiv`, constants only),
     `cport/include/bn6f_constants.h` and one `symbols/db/NAME.yaml` per constant (kind constant, address = value,
     assembly count with a reproduce command). `generate --check` exits 1 when a file is stale. bn6f takes the .inc on
     `recomp-fixes`; prove the ROM: `make -C bn6f ...` prints `bn6f.gba: OK`, sha1 0676ecd4...
  4. `batch --constants N` (`tools/constants_pass.py`, no model, like --structs): a literal becomes the one name its
     context has; farm.py's test runs on each part first; results in `build-claude-convert/_constants/NAME`; install
     and take-out through `claude_convert.py install|uninstall --constants`; the commit says "Constants batch".
     `list`, `show NAME`, `check NAME...` as in struct_pass. Needs `#include "bn6f_constants.h"` in `cport/include/game.h`
     (commit the header and the include together: the suite rsyncs tracked files only).
  Tests: `python3 -m pytest tools/test_constants.py -q`.
- **Shared enums** (2026-12-31, plan step 12; `tools/shared_enums.py`, no model). `cport/include/battle_object_enums.h` has one
  named enum per field whose values mean the same for every object; the `fields:` line above an enum ties it to its fields.
  `apply` replaces the local names used with those fields (also the wrong names of `bn6f_constants.h`), `check` finds new ones,
  `report FIELD` shows the names per value, `evidence` what the original stores. A local name or comment that says more than the
  shared name stays as a comment at its first use. The gate runs `check` as "shared enums", and the conversion prompt lists the
  shared names of the fields a function uses (`claude_convert.constants_hint()`). `C_NAMES` in `tools/abi/gen_structs.py` gives a
  C member another name than bn6f's field, until bn6f is renamed too. CurAction, CurPhase and CurAnim stay local:
  277 and 117 handler tables of 1 to 10 entries, one per object, and animation numbers of one sprite. Proof of a run: the
  ROM of `make -C cport BUILD=DIR` before and after has the same sha1. Tests: `python3 -m pytest tools/test_shared_enums.py -q`.
- **Parameter types** (2026-12-21; `tools/param_types.py`, `struct_pass.py ... --params`; no model). A function that reads
  `LD32(owner + 0x10)` through a `u32` parameter cannot become idiomatic until `owner` has a type, and the prompt lets a
  model add none (it was the main cause of the 289 rewrites that failed with no hard blocker). The tool follows the value
  through calls, adapters (`g_body(R5)`) and wrappers (`R5 = r5; GUEST_CALL(g);`): all parameters one value reaches are a
  flow and get one type. A known struct anywhere in the flow wins, if it has every member the flow uses; one width read
  as elements is `u8 *`, `u16 *` ...; else the flow gets a record in `bn6f_records.h` (`Rec_<function>_<parameter>`, fields
  `unk_<offset>`: the layout the code shows, not a meaning). A byte copy or fill does not join its callers' flows (they pass
  `(u8 *)obj`), and a parameter added to another address is a number. No type: two structs in one flow, an unscaled index,
  a member the struct lacks (`python3 tools/param_types.py stats`). `struct_sig` then moves the types into the signatures.
  Over the whole tree: `param_types.py header --write`, `param_pass.py apply`, `param_pass.py test`, `param_pass.py objects`; the parts in
  `tools/param_pass_skip.tsv` keep their body.
- **Value types** (2026-12-23; `tools/value_types.py`, `tools/value_pass.py`; no model; after the parameter types). The same for
  every other `u32` that holds an address: locals, results, members of result structs, elements of ROM tables, data labels.
  libclang follows each value through the whole tree and its declaration becomes a pointer (a known struct, an element
  pointer, or a record). `tools/address_macros.py` opens the macros that name an address and closes them again; then
  struct_pass turns the accesses into fields and cast_pass takes out the casts nothing needs. An address made from a hardware
  register's keeps its volatile accesses wherever the value goes (`timer + 2` in AgbRFU_checkID: the ROM hung at its start,
  and only the routes showed it). Needs the libclang bindings (`PYTHONPATH`, `LIBCLANG`; see the docstring). Run:
  `value_pass.py apply`, `value_pass.py test --before TREE` (TREE: a worktree with the C before the pass, built), then
  `retest.py --all`, `gate.py --all` and the route suite; `tools/value_pass_skip.tsv` lists the parts that keep their body.
  Tests: `python3 -m pytest tools/test_value_pass.py -q`.
- **Struct signatures** (2026-12-11; `tools/struct_sig.py`, `batch --struct-sig N`; no model): the struct pass keeps
  `u32 p_addr` and starts the body with `T *p = G(T, p_addr);` so that no caller changes. This step changes the
  signature: the parameter is `T *p`, the conversion line goes, and the same step updates every use site, so typed
  functions pass pointers to each other and only the register adapters convert (`f(G(T, R5))` from a guest register,
  `(u32)(uintptr_t)p` back into one). A parameter is retyped when every use of the `u32 w` in the body is `G(T, w)` (one
  struct T), or the body starts with `T *p = G(T, w);` and the other uses of w read it as a number (they become
  `(u32)(uintptr_t)p`). Use sites: the Next adapter and any caller holding a `u32` get `G(T, x)`; a caller holding a `T *`
  passes it (`f((u32)(uintptr_t)q)` becomes `f(q)`); prototypes in other parts change their parameter type; a generated
  call_ wrapper over a retyped function (or any function whose `u32` is only handed on as `G(T, w)`) is retyped the same
  way, until nothing changes, so its callers are updated too. The generator needs no change: it writes the register-form
  wrappers (`R5 = r5; GUEST_CALL(X)`), whose parameters are guest register values and stay `u32`; the register-free
  wrappers are the ones unwrap.py writes, and it now accepts a struct-pointer parameter (`G(T, name)` at the call,
  `exports_of` and `keeps_exports` already read `T *` parameters). `preserves.py` reads `G(T, e)` as the value of `e`
  (it is a cast), so a typed pointer that goes back into a register-form wrapper is still seen to be the entry's R5.
  Left as they are, with the reason (`stats` counts them): the parameter is assigned, is used as a number with no
  `T *p = G(T, w)`, names two structs, the name is defined twice (two static functions), its address is taken or it is in
  a macro, or a caller passes another struct than T. Return values that are object addresses (27 functions return
  `(u32)(uintptr_t)p`) are not retyped yet.
  2026-12-21: a static function is retyped in its own file, so a name that several files define no longer blocks it; a use of
  the parameter as a number no longer needs the prologue line; functions that return a `struct X` are read; `f(obj->F)` passes a
  typed field and `f(&eName)` a typed global without a cast; unwrap.py takes callees with struct-pointer parameters.
  **ObjectHeader decision**: a function that only touches the header takes `ObjectHeader *` and a caller holding a
  `BattleObject *` (or another struct that starts with the header, asserted per struct in the header) passes
  `(ObjectHeader *)obj`: the cast the header file documents. No helper or macro; any other pair of structs is not
  converted and leaves the callee as it is.
  **Groups**: the parts one retype touches (its own, its callers', every part with its prototype, then the forwarders
  among them) are a group; a group installed alone builds. `list` gives them smallest first; the batch takes whole
  groups (about N functions, a group of at most 6 parts), tests every part with farm.test on the new text (a caller part
  whose old text cannot load because it calls another part's typed function directly is compile-checked instead, and
  recorded as such), installs the group together, and takes the group out together when a suite fails. Results are in
  `build-claude-convert/_structsig/NAME` (one per part, `group` names the rest).
  Counts (`python3 tools/struct_sig.py stats`, 2026-12-11): 431 parameters retypable in 403 functions (397 with the
  prologue line, 34 forwarders), 489 call sites updated (395 adapter or register values, 65 `u32` variables, 29
  expressions; 0 held a `T *` yet, typed callers still pass registers), 412 parts in 363 groups (342 groups of one part,
  the largest 9), 57 parameters left (22 duplicate names, 19 assigned, 12 used as a number, 4 other). Pilot, scratch
  copy of cport, 30 functions in 15 groups (24 parts, 4 groups of 2 to 6 parts): all 15 groups pass farm.test on every
  part (one part compile-checked); full relift and clean `make` with LTO links; host `-fsyntax-only` of the 6 changed
  files is clean; the symbol table has 24,956 symbols before and 24,955 after: 27 of the 30 functions are inlined and
  identical, three symbols differ only by LTO inlining choices (`.text` +40 bytes of 13,689,940). The route suite on the
  spare is the proof for the group as a whole. Tests: `python3 -m pytest tools/test_struct_sig.py -q`; the step is
  idempotent. `G(` is still needed in non-adapter code for the pointer fields that are
  still a `u32` in the header (see "Typed pointer fields") and for callers that hold a `u32`.
- **Call-graph order** (2026-12-10; `--order unlock`, the default for `--new` and `--idiomatic`): a part is level 1
  only when it makes no GUEST_CALL, so converting a callee frees its callers. `north_star.unlock_counts()` gives, per
  callee, the typed parts that lose their last wrapper if it gets a typed interface, then the 1/k share of the parts
  with k untyped callees; `pick --reasons` prints it. `--idiomatic` puts the parts that end at level 1 on their own
  first. Check: `python3 tools/claude_convert.py pick --reasons --limit 10`.
- **Unwrap** (2026-12-10; `tools/unwrap.py`, `batch --unwrap N`; no model): a generated `call_X` wrapper runs
  `GUEST_CALL(X)`. When X is a thin adapter over a typed function (`R0 = f(R0, R1); RETURN_TO_CALLER();`) the wrapper
  becomes a direct call with C values only: `static inline u32 call_X(u32 index) { return f(index); }`, no R0..R12 or
  flags (`north_star.guest_state()` is empty), a result struct that no caller reads becomes void, parameters are
  named as the callee's. It stays a register wrapper, with the reason in `Plan.limits`, when: a caller reads the
  result's fields (`.r2`), the typed function reads a register the wrapper does not set, the typed function uses
  guest registers itself, a register the wrapper wrote (arguments, the adapter's destination) is not free in the
  lifted contract of a `Next` entry of the part (`clobbers`) and the entry does not set it (it would reach the
  entry's caller), or `return R0` hands back an R0 the callee's contract outputs. Parts unwrapped in the older
  register form are rewritten again (`stub()` reopens their record). The typed function loses `static` and the
  caller's part gets its prototype (`tools/layout.py` reads a prototype line as a declaration, not a use of the
  neighbour's definition). `tools/unwrap.py stats` counts what changes and the limits by kind, `list` ranks (parts
  that end with no GUEST_CALL and no limit first). The batch installs, gates, runs the suite, bisects and commits it
  like any other step (results in `build-claude-convert/_unwrap/NAME`, the old part in `old_part.c`). A rewrite of
  a part whose functions are called from other files has to keep them (name, types, not static):
  `unwrap.keeps_exports` is part of `check()`. Check: `python3 tools/unwrap.py stats`.
  Blocked wrappers (2026-12-11): `python3 tools/unwrap.py stats --list build-claude-convert/_unwrap/blocked.tsv` lists every wrapper with a typed
  callee that stays in register form (about 10 minutes), writes per-part prompt hints to `build-claude-convert/_idiomatic/hints.tsv` (read by
  the idiomatic prompt), the parts to rewrite (callees first) to `_unwrap/rewrite-first.names`, and the honest limits to `blocked.limits.tsv`.
  Run `batch --idiomatic N --idiomatic-names build-claude-convert/_unwrap/rewrite-first.names`, then `--unwrap N`. A wrapper whose typed
  function reads R10 passes `A_eToolkit` (r10 is pinned). A rewrite may not remove, rename, make static or change the parameters of a typed
  function that any other part (same file too) names; a toolkit parameter that callers pass stays until they change too (part stays level 2).
  The idiomatic prompt also asks for `A_eToolkit` instead of an r10 parameter (the test pins r10 to it,
  `farm.pinned_cfg`) and for `o<Struct>_<Field>` names in place of a local `#define X_OFFSET n`.
  Unchanged registers (2026-12-18, ROADMAP stage 4b/4c): a register a wrapper writes that the entry's original
  leaves unchanged (it never writes it, or pushes and pops it: lifted outputs and clobbers minus preserved,
  `contract_outputs.may_change`) no longer blocks. The entry's caller sees the entry value there, and dropping a
  write cannot change that; the gate's preserves check still proves the C leaves it unchanged. It still blocks when
  the part calls through a code address, the adapter reads the register after its first call, or the callee's typed
  function changes guest state itself (`unwrap.touches_guest`: a GUEST_CALL in a register-form wrapper it calls;
  preserves found 13 such parts in a trial without this rule). A wrapper parameter renamed by hand (`R5 = obj;`)
  is the generated shape. A result struct whose fields callers read keeps only those fields, each a C value (the
  typed result, the argument in that register, a flag the adapter's SET_FLAGS computes); one field becomes a plain
  value and an `rN` field is renamed (`result` or the parameter's name). A field from an argument needs a callee
  that leaves guest state alone. A prototype that disagrees with another declaration in the file blocks.
  Callers' reads: `tools/contract_outputs.py stats` and `show NAME` work out from bn6f's assembly what callers
  read after each function returns. It is conservative: an address used anywhere (in the source, or as bytes in
  bn6f.gba), a return that may unwind, or no call site means all registers. It knows the callers of 2,939
  functions. Against the lifted outputs it is narrower for 3 and wider for 1,100 (mostly c, v, r1 to r3 through
  unknown callers' callers). So the lifted contracts stay the basis. Dropping what no caller reads
  (`unwrap.py --real-outputs`) stayed off until 2026-12-22 (below): farm.py's test compared every register its
  contract does not leave free. Numbers (snapshot of cport/src/game, 2026-12-18): blocked wrapper rows 3,078 before, 1,996 after
  ("register it leaves reaches the entry's caller" 1,342 to 891, "caller reads result fields" 720 to 409, "body
  not the generated shape" and the rest 382 to 32; "typed function reads a register the wrapper does not set"
  41 to 79, because those wrappers now get past the earlier checks). `unwrap.py stats` would change 710 parts
  (792 wrappers), all run by a route; 18 of them become `north_star.idiomatic()`. Check:
  `python3 -c "import sys; sys.path[:0]=['tools','tools/abi','tools/verify']; import unwrap, collections;
  print(collections.Counter(unwrap.limit_kind(r[4]) for r in unwrap.blocked()).most_common())"`.
- **Direct calls past any adapter** (2026-12-22; no model): until then unwrap understood only `[R0 =] typed(R0, ...);`, and
  about 1,500 of 1,900 clean parts stayed below level 3 for one other callee. Four changes:
  - `tools/adapters.py` reads a straight-line adapter as expressions over the entry's registers and the typed result
    (`adapters.py show NAME`), so a wrapper returns the field, argument or flag its callers read, whatever the adapter's
    shape. A result struct moves from the callee's part to `cport/include/typed_calls.h`; a part must keep it and the
    signature (`unwrap.keeps_exports`). A static name used twice gets `_ENTRY` when it is exported.
  - Hand-written `register form: calls X ...` helpers become direct calls too (`unwrap.helper`; they get a `call_` name).
  - Proof of the callers' reads (2026-12-23): `python3 tools/verify/check_reads.py -j 8` plays the routes on the original ROM
    in a watching mGBA (`tools/read_check.h`, `make -C tools mgba_check`). (a) every branch through a register goes where the
    analysis says it can; (b) no caller reads an output the analysis calls unread before it is written. Exit status 1 with a
    counterexample. Run it after a change of the rules in contract_outputs.py or asmparse.py (about 90 minutes); when the new
    rules call fewer outputs unread, `--recorded KEY` judges the results already there.
  - Results nobody reads go from the C: `tools/dead_results.py` (a stage of `tools/direct_calls.py run`). It deletes the
    register and flag results of a typed function that no caller reads, with the code that only computed them.
  - Direct calls over the whole tree: `nice python3 tools/direct_calls.py -j 12 run` (about 2 hours, no model). A direct call
    whose typed function does not give back a register that the callee's original does keeps the register form
    (`not_given_back()`, build-claude-convert/_unwrap/refused.json); a jump table's handler of that kind holds its dispatcher back.
  - `tools/contract_outputs.py` follows jump tables, shared tails and falling through: callers' reads are known for
    11,378 of 13,501 functions (2,939 before). What no caller reads is free (`unread()`, cached in
    `build/real-outputs.json`): `farm.contract_of()` and unwrap use it, so a conversion need not reproduce it.
    leftovers.py keeps the lifted outputs. `contract_outputs.py pairs` narrows difftest_pairs.h after a lift.
  - Whether a callee's own guest calls may be reached directly is no longer guessed: `preserves.py` on the whole tree
    names the entries that break, and those are left out (`UNWRAP_STRICT=1` then converts their safe wrappers).
  - Direct interfaces for callees that block others (2026-12-24). A typed function that still makes guest calls can be called
    directly when what it and the functions below it take from guest registers is no input of the original
    (`unwrap.self_contained()`). Such a function stays non-idiomatic itself; its callers no longer need registers.
    `python3 tools/close_interfaces.py stats` counts the functions that miss this rule, by reason. `apply [NAMES]` closes
    them: the function sets the registers from its own parameters (`entry_rN` for one it did not have), gives back r4 to r11
    as the original does, and gets a `register form:` note. `results [NAMES]` returns registers that callers read. `tidy`
    takes the settings out again when no guest call needs them. No model. Order: `apply`, `results`, function tests,
    `direct_calls.py run`, `tidy`, function tests. Tests: `python3 -m pytest -q tools/test_close_interfaces.py tools/test_unwrap.py`.
  - Adapters read in part (2026-12-25). `tools/adapters.py` no longer drops an adapter for one register it cannot follow: that
    register is unknown, and only a caller that needs it keeps the guest call. An input that the original only saves and gives
    back is no input (`contract_outputs.real_inputs()`). `tools/dispatch_direct.py` hands no register on as `argN` or `valueN`:
    such a dispatcher stays. `close_interfaces.py apply --named` makes no `entry_rN`. Count and reasons:
    `python3 tools/dispatch_direct.py stats`. The difftest leaves out a filled-in call whose selector is past the jump table
    (`cport/host/jump_tables.h`, rewritten by `python3 tools/abi/jump_tables.py`).
  Refused: a callee that reads a register around its typed function (`reads_around`), and a register or flag that
  reaches a caller who reads it. After a landing rebuild the host difftest (`python3 tools/model_tasks.py program`):
  farm.py's candidates link against the exported functions.
- **Model tasks** (2026-12-23; `tools/model_tasks.py`): idiomatic rewrites the scheduler never offers. Its candidates must be executed
  by a route and have no blocker "a model cannot clear"; most typed parts fail one of the two. Two tasks, both with Sonnet 5.6
  and one repair round, tested by `claude_convert.check()` plus stricter refusals (`tricks()`, `overlays()`):
  - `own`: every call is direct already, only the part's own code fails. Parts with synthetic calls only are in it.
    Memory without a header struct gets a struct in the part, laid out as the code uses it; a member the header struct
    already has is refused.
  - `call`: the part still calls typed functions through guest registers. The prompt gives each callee's prototype, adapter,
    result type and changed registers, and the entries of a ROM jump table (which becomes a `switch`).
  Guards (2026-12-30; `tools/run_guard.py`, `tools/joint_test.py`; audit problems 1, 3, 4, 8, 12):
  - `run` refuses to start when a callee does not link or the host program is older than the tree, and names the repair.
  - It stops after 20 parts when none passed or a pass costs over 80,000 tokens; later when two checks in a row are that bad.
  - `held [TASK]` lists every open part that is not offered, with the reason, and ranks the types, fields and callees that block most.
    Work on those before another round: a model may not change them.
  - A result that passes alone is tested with its typed callers in one library; one that breaks a caller does not count as passed, and
    `install` refuses one that was never tested so (`joint` tests stored results).
  - `report LOG|STORE` prints passes, tokens per pass and the reasons for failure. Quote it; do not count by hand.
  - Before a round that will cost over 2M tokens an agent that did not plan it reads the plan and the last `report`.
  - Each big goal starts in a new session with a handoff note: a long one rereads its whole history every turn.
  Order: `exports` (the callees' functions become callable from every file), `run TASK --stop N` (reads the meter before every 40
  parts; the file `build-claude-convert/_blockers/stop` changes N while it runs, `--wait` waits for the next window), `coverage`, `install`, `settle`.
  - `coverage`: a result waits while no call takes some branch of it, unless the compiled code is the same as before the
    rewrite. More calls are searched first. Reading it against the assembly does not free it.
  - `install` refuses a result whose part, contract, called prototypes, exports or callee types changed since. `recheck`
    tests such results on the tree as it is and keeps those that pass.
  - `settle` compiles the tree, runs `preserves.py` and `tools/retest.py`, takes out what breaks, then runs the cast pass. Parts pass
    alone and still clash: a typed function whose adapter restores r5 no longer does so for its direct callers.
  - `install` also holds back the caller when another result changes a function's signature; after the install, `recheck` gives
    the caller the new prototype and tests it, and a second `install` takes it. `retest` tests failed attempts again without a
    model, after a repair of the test program.
  - Refused though the test passes: a BIOS call replaced by its routine written out in C (the port calls the real BIOS), and a
    union over a callee's result that only renames its register members. The BIOS
    services are C functions in `cport/include/bios.h`; `bios_calls()` counts them.
  - Refused too: a copy of a ROM table in a const array of the part, unless its index is bounded there. `read_ai_tier_byte` reads past
    its table when the AI version is above the last tier. Such tables are `const u8 NAME[]` in `bn6f_structs.h` (`ROM_BYTE_TABLES` in
    `tools/abi/gen_structs.py`), at the game's address.
  - All of this in one command: `tools/batch.py run NAME --from STORE` (see "Batches and landings" below).
  - `settle` skips a register violation that HEAD has too, and takes out only the result that causes a new one. `verify` must
    pass for every installed result. When a route of the suite fails, `take-out NAME --why REASON` puts the part before the rewrite back.
  - A part taken out goes to STORE/refused.tsv with a digest of its text, and `run` offers it only by name: rewritten again it fails again.
    `tools/batch.py` and `tools/land.py` refuse the same text (also those of `tools/known_bad.tsv`, taken out by hand before that).
  - An address that exists only as a number in a header field (`ExtraWord60`) cannot be typed by a rewrite of the part: such
    parts are not offered. `addresses` lists the sources, most parts first: the next work for the headers.
- **Batches and landings** (2026-12-30; audit problems 7, 11, 14, 15). No step needs a script outside the repository:
  1. `tools/tree.py sync` brings a work tree to master and builds its test program. It refuses a tree with work that master never had;
     `--keep` or `--replace` says what to do with it. `tools/tree.py list` shows what each work tree and copy holds only there.
  2. `tools/batch.py run NAME --from STORE...` takes the passed results of model runs to installed, settled C and ends with one screen:
     how many wait, fail, went in, and the share taken out after the joint test (goal: under 10%).
  3. `tools/land.py --subject ... --text ... [--experiment ...] [--new FILE...]` checks the tree, tests it (retest, gate, clean build and
     every route in the suite tree), writes the log rows, commits through the gate, fast-forwards master and pushes. `--check` only checks;
     `--dry` stops before the commit.
  4. Beside a long job, in the background: `tools/watch.py --pid PID --log FILE`. It ends with an alarm after 2 hours without a pass, install or
     landing while quota is free, or when the log stands still for 45 minutes.
  A step that failed is repeated with `tools/batch.py resume NAME` or `tools/land.py --resume TAG`; the logs and times are in `build/batch/NAME/`
  and `build/land/TAG/`. After a landing `--recheck STORE` tests the stored results that no longer fit. Old test runs:
  `tools/old_checks.py ~/recomp/check` packs and compares those older than 5 days, and removes them only with `--remove`.
  Tests: `python3 -m pytest -q tools/test_tree.py tools/test_land.py tools/test_batch.py tools/test_watch.py tools/test_old_checks.py`.
- **Toolkit pass** (2026-12-23; `tools/toolkit_pass.py stats|apply|test`, no model): takes the `Toolkit *` parameter out of a typed
  function and all its callers at once; the body reads `eToolkit`. A rewrite of one part cannot do it. After `apply` build the
  host difftest again before `test`: candidates link against the changed signatures. Parts that write R10 stay as they are.
- **Batch** (2026-12-08; `tools/claude_batch.py`, called as `python3 tools/claude_convert.py batch`): one batch end
  to end, so a batch is one command and not a set of scratch scripts. Steps: wait while `tools/claude_usage.sh` shows the
  5-hour or weekly meter at 80% or more (the weekly one ends the run); pick and convert; install by name (retype
  names and new names in separate calls; a wrapper-name clash is renamed or the function dropped; since 2026-12-19 any
  C name the layout cites, defined twice in one file or a neighbour's name a part would see, is renamed
  `NAME_FUNCTION` in the batch's part, which must pass `claude_convert.check` again, by `claude_convert.declash`: the
  32 passed conversions refused for that all lay out, `install` prints each `renamed in F: X -> X_F`); `tools/gate.py
  --all` and take out what its preserves and lint checks fail; stage `cport/src/game` and rsync it to the spare; there
  `rm -rf cport/build && ./build.sh`, then `tools/verify/suite.sh -j 14 --tag TAG` (one suite at a time, a fresh tag
  every run); on failing routes halve the batch's functions that those routes run until a culprit is found, take it
  out, and run the whole suite again under a new tag; commit with explicit paths only after a full suite says
  "0 failed" under its own tag, with a row in `docs/reviews/2026-12-conversion-log.md` (date, source, attempted,
  passed, installed, tokens, quota before -> after, suite tag, commit). Nothing is committed when 0 functions are
  installed, and nothing is pushed. State is `build-claude-convert/_batch/state.json` (next batch number, the tags
  used, the pending batch), the log is `build-claude-convert/_batch/batch.log`; a restart resumes the pending batch.
  Options:

  | Option | Meaning |
  |---|---|
  | `--retype N` | convert N executed register-form bodies (queue rows first) |
  | `--idiomatic N` | rewrite N executed typed parts that fail `rewritten()` (see Idiomatic rewrite) |
  | `--unwrap N` | make N typed parts call their typed callees directly (see Unwrap); no model call |
  | `--struct-sig N` | retype about N functions' `u32 p_addr` parameters to `T *p` with every caller, prototype and wrapper (see Struct signatures); no model call |
  | `--casts N` | remove casts and conversions that change nothing from N typed parts (see Cast pass); no model, the GBA object stays identical |
  | `--constants N` | replace the literals of N typed parts by the one constant their context has (see Constants pipeline); no model, same values |
  | `--order unlock\|address` | for `--new` and `--idiomatic`: `unlock` (default) puts the functions whose conversion frees the most callers first (see Call-graph order); `address` is the old order |
  | `--new N`, `--source A.s,B.s` or `auto`, `--max-bytes 400` | convert N executed lifted-only functions; `auto` takes the sources with the most candidates first |
  | `--stock N` | install N results that passed an earlier run and were never installed (new functions first); they get farm.test's preserves check again before install |
  | `--names NAME...`, `--names-file FILE` | named functions: a passing result is reused, a taken-out one is put back |
  | `-j 8`, `--models haiku,sonnet` | calls at once; models in order |
  | `--batches K` | K batches in a row (stops at the weekly LIMIT, a suite that will not pass, or a failed commit; with WEEKLY_PACE=1 it waits at the day's budget, I/7 by the end of day I) |
  | `--blocked a.c,b.c` | laid-out files nothing is installed into (the suite gets them from HEAD) |

  Run it in the background (`... batch --stock 100 --batches 5 > build-claude-convert/_batch/run.out 2>&1 &`) and
  read `batch.log`. The tree's `cport/src/game` must be clean when a batch starts.
- **Naming step** (2026-12-09; in `tools/claude_batch.py`): every batch also names what it can, so conversion and the
  symbol database grow together (`python3 tools/north_star.py` measures both).
  - After a batch commits, its converted functions that still have a placeholder name (`sub_`/`loc_`/`thumb_` +
    address) get a proposed name and a symbols/db entry: `python3 tools/name_data.py functions NAME...` (Claude
    Haiku; context: the readable C and its comment, the assembly, callers and callees with their meanings).
  - `tools/name_data.py run --limit N` does the same for placeholder data labels in `bn6f/data` (most referenced
    first), and `document` writes entries for functions that have a name but no entry.
  - Every proposal is checked mechanically (a valid, unused identifier; the cited functions really reference the
    symbol; otherwise dropped, with the reason in `build-claude-convert/_names/dropped.tsv`). Each entry
    (`symbols/db/OLD.yaml`) has evidence items whose `reproduce` is a grep over bn6f with its actual result; a
    function's entry also names the commit whose full route suite passed with its readable C. Status is probable
    at most (nothing has run to confirm it); hypotheses get an entry and bn6f comments but no rename (§6).
  - Probable names go to `build-claude-convert/_names/queue.tsv` (`OLD<TAB>NEW`). At the start of the next batch,
    with the tree clean, the loop commits the new entries, then applies up to 300 queued renames through
    `./wf record --rename OLD NEW ...` (bn6f rebuilt and the ROM identical, or nothing changes; a failing run is
    halved and retried so one bad name does not hold back the rest; results in `_names/applied.tsv` and
    `failed.tsv`).
  - Then: stored results follow the new names (`build-claude-convert/OLD` moves, every result's C is rewritten,
    `A_`/`L_` forms too); the spare gets the new bn6f commit (pushed to `refs/heads/claude-sync`, recorded in its
    index and checked out, because the spare's `build.sh` runs `git submodule update --init bn6f`) and the other
    renamed paths; `tools/lifter/golden.py update` and `tools/sym/export_imported_symbols.py` re-record what pins
    bn6f's build, in their own commit. The batch's full suite then runs on the renamed tree.
  - Repro: `grep -c . build-claude-convert/_names/applied.tsv` and `git log --oneline --grep='Name [0-9]* symbols'`.
- **Data-label levels, and the two catch-up commands** (2026-12-11; `tools/name_data.py`). Why a data label is a
  hypothesis: `fill` asked Haiku to name each placeholder label and to say probable (the uses agree) or
  hypothesis (thin evidence); the mechanical checks (valid unused name, cited functions really reference the
  label, evidence present) can only lower that. `promote` then raises a hypothesis entry to probable when Haiku
  says "yes" about the meaning against the uses, at least half of the referencing functions have a probable or
  confirmed entry, a referencing function's name or summary shares a word with the meaning, and the size agrees
  (`promote-kept.tsv`: "partly" and "no" stay hypothesis). A named label with no entry also counts as
  hypothesis (1/3) in `north_star.py`.
  - `fill-rest [--limit N] [--dry]`: placeholder labels of bn6f/data that `fill` skipped (local `:` labels,
    `sub_` code labels the disassembler left in data files, skipped globals; no `loc_`: a branch target) get a mechanical hypothesis
    entry (no model; definition grep, enclosing routine, referencers). Repro: `python3 tools/name_data.py fill-rest --dry`
    prints 0 left.
  - `document-data [--limit N] [--skip N] [-j 8] [NAME...]`: named labels of bn6f/data with no entry (code labels
    are left out). Haiku checks the name against the definition and uses ("yes", "partly", "no"). Probable only on
    "yes" with cited functions that really reference the label, evidence items, no circular citation of a `// symdb:`
    comment, and a word shared by name and meaning; everything else gets a hypothesis entry with the reason in its
    open questions and in `build-claude-convert/_names/document-data-kept.tsv`. No rename (the names exist);
    `document-data-tried.tsv` stops a rerun from asking again.
  - `promote-data [--limit N] [--skip N] [-j 6] [NAME...]` (2026-12-11): every hypothesis data entry (placeholder or named)
    with at least two referencing functions, one of them probable or confirmed (or a pointer table to two probable
    functions), is re-judged with the readable C uses, the users' statuses, the block size, typed declarations and the
    probable targets of a pointer table. Probable needs "yes", at least two cited real referencers (a table of probable
    functions counts as one use), a probable cited user whose name or summary shares a word with the meaning, a size
    that fits, and a meaning that is not a guess. A placeholder gets its proposed name (or the name that failed to apply)
    queued in `queue.tsv`; a label in `failed.tsv` is taken out of it, so the loop retries the rename now that the entry is
    probable. Kept ones with reasons: `promote-data-kept.tsv`; `promote-data-tried.tsv` stops a rerun.
    Repro: `python3 tools/name_data.py promote-data --dry`; `python3 tools/north_star.py`.
- **Data formats** (2026-12-22; `tools/data_walk.py`, no model). Most data labels are records of a format the game's code
  walks: random encounter tables, battle settings, m4a songs, tracks, voice groups and waves, graphics animation
  scripts, sprite lists, chip data, mystery data, navi effects, map backgrounds, cutscene, camera and map scripts. The
  tool walks each format in bn6f.gba from its root, as the reading function does. A label is explained when every pointer to
  it in the ROM (any alignment, bit 31 ignored) is one a walk followed, all give it one role, and the record parsed there
  fits before the next symbol. `promote` makes such a hypothesis entry probable, with the reading function, the parent and
  `why NAME` as the repro; a placeholder's new name goes to `queue.tsv`; the model's earlier reading moves to `details`,
  marked as not checked (many were wrong: 806 encounter records were called battle terminate data). 313 labels in the sound data
  turned out to be no labels at all: samples or unused leftovers whose bytes only look like pointers. Branch labels of the code
  in bn6f/data (loc_, locret_) are explained too, but `promote` leaves them out: their text only restates the branch. A label whose name says
  more than the walk (npcSpriteDex) is left alone. Since the third round it also follows labels that code
  loads from a literal pool or a pointer table and hands to a copy, LZ77, transfer list or background routine (straight-line code
  only), the map text archives, the coordinate event data and the panel palettes. Repro: `python3 tools/data_walk.py report`, `python3 -m pytest
  tools/test_data_walk.py`.
- **Struct-field entries and levels** (2026-12-11; `tools/name_data.py field-judge [--mode new|rejudge|all] [--limit N]
  [--skip N] [-j 6] [NAME...]`). An entry is named for the bare field (`Name`, a name only one struct uses) or for the struct
  field (`oStruct_Name`: names shared by several structs, and placeholder `Unk_xx` fields, whose entry says "Proposed name: X"
  and is hypothesis at most). `tools/north_star.py` takes, per field, the higher of the two entries. Haiku judges each
  field against its assembly uses and the readable C that names it (`p->Field`, `oStruct_Field`; that C passed the route
  suite). Probable needs verdict "yes", at least two cited functions that really use the field, a word shared by name and
  meaning, and a C use or three assembly users; a hypothesis entry is promoted by the same rule (`rejudge`). Kept ones
  and reasons: `build-claude-convert/_names/field-judge-kept.tsv`; names the uses contradict (not renamed, for review):
  `field-contradictions.tsv`; proposed names for placeholders: `field-placeholder-names.tsv`; `field-judge-tried.tsv`
  stops a rerun asking again. Confirmed stays out of reach here: runtime evidence needs a watch tool and none is kept.
  Repro: `python3 tools/name_data.py field-judge --dry` prints 0 fields; `python3 tools/north_star.py`.
- **Function entries: lifted-only names and promotion** (2026-12-11; `tools/name_data.py`).
  - `functions --lifted [--limit N]`: placeholder functions with no readable C and no entry (2,749 on 12-11). Haiku sees the
    assembly, callers and callees with their meanings; same mechanical checks as `functions` (valid unused name, cited
    functions really neighbours, evidence). Status is capped at hypothesis (no C, nothing run), so the entry holds
    "Proposed name: X" and no rename is queued. Rejects with reasons: `build-claude-convert/_names/dropped.tsv`.
  - `promote-functions [--limit N] [--skip N] [-j 3] [NAME...]`: hypothesis function entries are re-judged with the
    readable C and the neighbours' statuses. Probable needs: verdict "yes", the name fits, cited functions are real
    neighbours, evidence present, a name that does not say Maybe/Unknown, and (without readable C) two probable
    neighbours that share a word with the meaning. A placeholder with a proposed name is queued for renaming
    (`queue.tsv`). Kept ones with reasons: `promote-functions-kept.tsv`; `promote-functions-tried.tsv` stops a rerun.
  - `rewrite [NAME...|--names-file F] [--model sonnet]` (2026-12-22): a hypothesis entry that a judge called partly right gets
    a new meaning and name written from the code; the status stays, the old reading moves to `details`. Then
    `promote-functions NAMES --retry --model sonnet` judges it in a call of its own by the rules above. On 2,188 functions:
    1,411 promoted, 32 of 32 checked by hand against the assembly were right. For data labels it was dropped (10 of 100).
  - Repro: `python3 tools/name_data.py functions --lifted --dry` and `promote-functions --dry`; `python3 tools/north_star.py`.
- **Stale reads** (2026-12-21): `tools/abi/stale_regs.py` finds a register that the C reads as its caller left it
  where the original had set it itself (c67cb7547: no sound since batch 21). It runs inside `preserves.py`, so in the
  gate and in `farm.test`; it adds about 8 s. The function test alone cannot see these: it starts from the
  original's registers, where the caller often holds the same value, and skips calls that wait for hardware. Repro:
  `python3 tools/abi/stale_regs.py --test` and `python3 tools/abi/stale_regs.py` (0 reads).
- **Retest in the finished program** (2026-12-23; `tools/retest.py`, `claude_batch.settle()`): farm.test runs a part
  alone, against the neighbours of the test program built last, and the unwrap step had no function test at all. Batch 420
  passed 123 of 123 routes with 13 functions that differ from the original, 4 of them on calls recorded from the game;
  each came from a direct call that no longer leaves a register the old register call left. After the gate the batch now
  builds a test program from the whole tree (in `build-retest/`) and runs its installed parts and everything that calls
  them directly on their recorded and filled-in calls. A new failure (not in `tools/retest_known.tsv`, or more calls
  than there) is taken out; when an unwrap is the cause, only the calls that break the part go back to the register form
  (`unwrap.narrow()`, `build-claude-convert/_unwrap/refused.json`) and the part stays. A clean program becomes the one
  farm.test uses. A function of which no call was compared fails as kind `nothing`
  (2026-12-30): `ok` needs at least one call, here, in farm.test and for the callers in `tools/joint_test.py`. Those that have none are in
  the known list with the reason, nearly all of them dead code. By hand: `python3 tools/retest.py --all`. Tests: `python3 -m pytest tools/test_retest.py -q`.
- **farm.test and the preserves check** (2026-12-08): `farm.test` now also runs `tools/abi/preserves.py` on the
  candidate (`farm.preserves_problems`, the section "leaves a register or flag changed"): a result that may leave
  r4-r7, a register the original never writes, or the v flag changed fails with the register, the line and the
  fix, and the repair round gets that text. Before this, the gate took such results out after the install (9 in
  the first 14 retype batches).
- **Lessons:** farm.test passed `owMapObject_handlePlayerInteract_809D9E0` on 40 of 40 captured calls, and
  the suite failed 21 routes on it (check/claude-ow1): the suite is the gate, not farm.test. A unit
  with several entry points needs every entry defined (lift.py refuses the override otherwise). Since 2026-12-21:
  a label is an entry only when something can enter it (an exported label whose address is nowhere in the ROM is not,
  nor are the proven chance matches in `tools/lifter/not_entries.txt`), a label only its own unit's jump table
  reaches (`/* internal */` in the lifted C) need not be defined, and for the rest, tails that other functions jump
  into, the prompt asks for an adapter per entry (`RETURN_POP_FRAME(mask)` in `game.h` pops the frame the jumping
  function pushed) and the test runs each entry on its own captured calls (`./wf capture --function LABEL`). On the spare, sync `bn6f/` as a directory: `git ls-files` lists only its gitlink.

**History: outside models, 2026-10-07 to 2026-12-03.** Everything below describes the tooling that wrote
the 3,347 readable functions. It calls outside providers, which are no longer used; plan step 6
archived it (`archive-2026-12`).

- **Archived:** the drivers of that era (the `farm`, `queue`, `drafts`, `convert`, `investigate`,
  `runtime-evidence`, `check-names` and `vidsync-*` workflows, `tools/sig`, `tools/llm.py`, most of
  `tools/convert`, `tools/vidsync`) were removed in plan step 6 and are in the git tag `archive-2026-12`;
  `git checkout archive-2026-12 -- PATH` restores any of them. What stays: `tools/convert/farm.py`
  (the prompts and the acceptance test) and `tools/convert/capture.sh`, used by `tools/claude_convert.py`.
- Cost history: `tools/convert/usage.jsonl` and `tools/convert/log/` are ignored files, still on disk
  (`tools/never_delete.txt`); the scripts that read them are in the archive tag.

Providers (config in `~/.pi/agent`, client `tools/llm.py`, which logs tokens
to `tools/convert/usage.jsonl`): Hyper (charm.land; no pacer; resets daily),
MiniMax, Z.ai, OpenCode Go (through the user's pacers; reset weekly).
Each costs about $20/month, so a function's cost is the share of a reset
period's quota it uses (weekly about $4.60, Hyper about $0.66 per day);
unused quota expires. OpenRouter is prepaid and nearly empty.

Results when written (`scorecard.py`):

| Model | Converted | Requests | Median s | Notes |
|---|---|---|---|---|
| hyper/glm-5.3-flash | 27/34 | 79 | 75 | about $0.002 per converted function (8 of 250 daily units for 13) |
| zai/glm-5.3 | 8/10 | 26 | 184 | Z.ai quota: about 200 credits per batch of ~20 calls |
| minimax/MiniMax-M3 | 8/19 | 84 | 10 | fastest |
| opencode/deepseek-v4-pro, qwen3.7-plus, kimi-k3 | 6/6, 6/6, 6/7 | 11-15 | 280-380 | pilot only |
| zai/glm-5.3-flash | 5/7 | 21 | 458 | slow through the pacer |
| minimax/MiniMax-M2.7-highspeed | 4/11 | 41 | 262 | |

No model converted `CopyByEightWords`, `battle_findPlayer`, `sub_800C01C`,
`sub_800C5E0` or `GetBattleNaviStatsAddr`.

Claude's recommendation to the user (not yet acted on): let deterministic
tooling do the mechanical first pass for every function (control-flow
structuring, struct field names from `bn6f/include/structs`, named
constants), resolve static jump tables in the lifter so register contracts
narrow (most of the "as the original" noise disappears), run cheap models for
volume, escalate failures to stronger models, and keep Claude for subsystem
design, hard cases and review.

### The scheduler (tools/scheduler.py)

The scheduler decides how a batch spends its model tokens. It makes no model calls.

- Blockers: for every LD/ST in a typed part it asks what the base pointer is. The kinds are
  `ok` (a typed pointer with a member at the offset; a model can fix it), `param` (a `u32` parameter;
  tools/struct_sig.py can fix it), `ptrfield` (a `u32` pointer field; tools/ptr_pass.py), `table`
  (an untyped data label), `slot` (a generic `u32` slot such as `AIAttackVars.ScratchVar`),
  `nomember` (a known struct with no member at the offset), `nostruct` (an `o<Struct>_<Field>`
  offset with no C struct) and `unknown`.
- Rates: each kind's install rate is measured on the idiomatic rewrites of the last 48 h, judged on
  the code the prompt showed. A kind below 20% is never sent to a model.
- Plan: the tokens that `--new`, `--retype` and `--idiomatic` would spend go to the tasks with the
  most C levels per token. New conversions and retypes rank first and keep their counts. The rest of
  the budget goes to idiomatic parts, the highest-rate kinds first.
- Retries: a failed rewrite records its blockers in `blockers.json` beside its result. It is tried
  again once its code has changed and no blocked kind is left.

Run it:

```
python3 tools/scheduler.py costs                 # tokens per attempt, install rate per blocker kind
python3 tools/scheduler.py plan                  # what the next scheduled batch would take
python3 tools/scheduler.py why NAME              # one part's blockers
python3 tools/scheduler.py split --hours 36      # failed rewrites by worst blocker
python3 tools/scheduler.py held                  # what holds lifted-only units and typed parts
python3 tools/claude_convert.py batch --schedule ...   # the loop with the scheduler (opt-in)
```

## 5. Readable code so far

Counted, not listed: `tools/project_stats.py` prints readable functions split into thin adapters over
typed C and register-form bodies (from `tools/abi/lint.py`), and how many of them the routes execute.
Each function's evidence is in symbols/db; the State section below has the latest numbers.

## 6. The symbol database and the disassembly

- `symbols/db/NAME.yaml`, one per symbol (format: `symbols/db/README.md`):
  meaning, interface, status (confirmed / probable / hypothesis), evidence
  with exact reproduce commands and actual results, changes, open questions.
- The [record](workflows/record.md) workflow does the rest: checks the entries
  (`tools/symdb.py check`), renames only confirmed/probable meanings
  (`tools/rename_symbol.py`: bn6f sources and the port's hand-written code,
  bn6f rebuilt and everything undone unless the ROM is identical), refreshes
  the PC port's symbols, writes `// symdb:` comments into bn6f
  (`tools/symdoc.py`; before the renames, so one bn6f build checks both),
  renders `symbols/SYMBOLS.md`, re-verifies the port after renames (only when
  the renamed port's ROM differs from the one built before them: renames
  normally leave it byte-identical), and commits. Keep the address suffix when the game-level meaning
  is partly inferred; hypotheses get comments only.
- `symbols/imported_symbols.tsv` (every function name and mode of bn6f's ELF; read by `tools/names.py` and
  the archived `tools/sig/rank_meaning.py`) is generated: after bn6f renames or new disassembly, run
  `python3 tools/sym/export_imported_symbols.py` on the build host (`--check` exits 1 when it is out of date).
- Build bn6f by hand: `make -C bn6f AS=$PWD/toolchain/bin/arm-none-eabi-as LD=$PWD/toolchain/bin/arm-none-eabi-ld OBJCOPY=$PWD/toolchain/bin/arm-none-eabi-objcopy OBJDUMP=$PWD/toolchain/bin/arm-none-eabi-objdump`
  (toolchain from `tools/build_toolchain.sh`; bn6f's default path
  `bn6f/tools/binutils` is not built here). Prints `bn6f.gba: OK` when identical.

### Discovery batches

Meaning score (how well the records say what each symbol is): `python3 tools/sig/rank_meaning.py`
rewrites `symbols/meaning_scores.tsv` (Claude Haiku via `claude -p`, 0 to 5 per symbol; 50 per call, 8 calls
in parallel; cached in `build-rank/cache.jsonl`, so unchanged symbols cost nothing). Haiku scores lower than
the October glm scores; check the offset with `--offset-check`.

Naming route-run placeholders goes in batches of about 25, and every batch runs
the same seven stages in order (the tally and per-batch notes are in
`symbols/discovery-progress.md`):

1. **pick**: placeholders the routes run (coverage `.prof` hits) with no symbols/db entry.
2. **draft (static)**: entries written from the assembly, callers and callees; at most
   probable, because nothing has run yet.
3. **intervene**: `./wf intervene-pilot --only NAME@ROUTE ...` (or `./wf intervene` for one)
   on the spare box: null (the determinism control), skip, return:0 and return:1, on the
   shortest route whose execution map enters the function; how it works and what it can
   miss: [intervene-notes](workflows/intervene-notes.md).
4. **judge**: each result against the name. The effect matches -> `confirmed`; no anchor
   changed -> stays `probable` (the anchors are hardware state, so a RAM-only effect is
   invisible); the effect contradicts the name -> a new name or `hypothesis`. Every entry
   gets a `runtime` evidence item whose `reproduce` is the exact `./wf intervene` command.
5. **record**: `tools/symdb.py check`, then `./wf record` (§6 above).
6. **golden/export**: `tools/lifter/golden.py update` and
   `tools/sym/export_imported_symbols.py`, since the renames moved bn6f.
7. **suite**: the full `tools/verify/suite.sh` (27 routes) on the spare box on the port ROM.

A batch is landed only when all seven are done; a stage that fails stops the batch
where it is. `./wf discover` ([discover](workflows/discover.md)) runs the whole batch as one graph:
pick, draft (a pause point, answered by Claude), intervene on the spare box, judge (a pause point), the
record stages in worktrees on branches `discover/RUN_ID` (bn6f's from `recomp-fixes`, recomp's from
`master`), golden/export, suite on the spare box, and a last step that fast-forwards `recomp-fixes` and
`master`. A run that stops earlier leaves both refs where they were; details, answer formats and timings:
[discover-notes](workflows/discover-notes.md).

### Struct fields: blind claims, tested on recorded play

Raises the struct fields of `tools/north_star.py`. The tools keep their data in `build/field-flow` and `build/field-claims`.

1. **Record** the original game: `python3 tools/field_flow.py run -j 6` (all routes: every struct byte that changes, per game frame;
   one field: `python3 tools/field_flow.py show oStruct_Field`).
2. **Claim, blind**: `python3 tools/field_claims.py ask`. The model reads the C code with the field's name replaced by F1, F2. It gives the
   meaning, the lines that show it, and predictions `when` / `then` about recorded values. It sees no value.
3. **Test**: `python3 tools/field_claims.py test`. A prediction is *held* when it was true on 99.5% of at least 30 frames, the field took at
   least 2 values, and at most a fifth of the other fields pass in its place. Otherwise it is failed, weak or unseen.
4. **Revise and review**: `revise` shows the results on half the routes; the corrected prediction counts on the other half only.
   `review` gives a second reader all uses of the field: do they fit, is the old name right, do the predictions test the meaning.
5. **Decide**: `python3 tools/field_claims.py decide`. *Probable*: a quoted line really stands in the code, no use contradicts the claim, and
   its predictions did not all fail. *Confirmed*: also a prediction that held in 2 routes and on 100 frames, that the reviewer calls a test of
   the meaning, and none that failed. What a reading by hand took out is in `symbols/field-claims-by-hand.tsv`.
6. **Rename**: `python3 tools/rename_fields.py apply build/field-claims/renames.tsv` (STRUCT, old, new). It keeps bn6f's ROM and the
   compiled code of every C file of the port the same, or undoes everything.
7. **Write**: `python3 tools/field_claims.py promote --map build/field-claims/renames.tsv`. Each entry gets a `predict` command that runs alone.

`Size` and `End` markers: `python3 tools/field_sizes.py --write` confirms a size when the game's own clear or copy starts at an instance
and stops exactly there. Tests: `python3 -m pytest -q tools/test_fields.py`.

### Functions: predictions tested on recorded calls

Raises functions from probable to confirmed. `confirmed` here means: the documented meaning made predictions that the original
game's own calls could have refuted, and they did not. Data: `build/func-claims`.

1. **Record**: `python3 tools/func_claims.py record -j 6`. Replays all routes twice on the original (45 minutes with 6 workers). The
   first pass finds, for every function, calls that took different ways through its own code; the second saves the state at up
   to 24 of them. The first calls of a route, which the port's tests use, are mostly in the same phase: with them 18% of a
   sample was confirmed, with these 34%. All start saves must be there first (the command says which are missing).
2. **Run**: `python3 tools/func_claims.py effects` runs each call once more in the emulator without interrupts and keeps registers,
   changed bytes and every function entered with its arguments. (244 of 245 calls ended in the state the game itself had.)
3. **Predict, blind**: `ask`. The model reads the name, the summary and the interface alone and writes `when` / `then` predictions.
4. **Test**: `test`. Each set also runs on 24 other functions: the 8 with the most similar entry, 8 neighbours, 8 at random. A set
   that more than a quarter of the similar ones pass, or a sixth of all, is *vacuous* and proves nothing. `BattleObject(r0)` is no value
   when r0 is no object, so it cannot hold by luck.
5. **Revise**: `revise` shows the model how its set did on half the calls. It says whether the summary or the prediction was wrong; the new
   set counts on the other half alone, and no call of either half may contradict it.
6. **Review**: `review` gives a second reader the summary, what held, what was never tested and what the calls did. `extra` asks for
   predictions for the statements it found untested (blind again), then `test` and `review` once more.
7. **Compare**: `compare` shows a model the text and the assembly. This step can only refuse. It is needed: it found an error in 22 of
   the first 77 corrected summaries (a register value, a store size, a condition left out).
8. **Decide**: *confirmed* needs a set that held on every call, is not vacuous, has 2 different calls or more, a reader who says that
   every statement left in the summary was tested, and no error in the comparison. Side remarks that no call showed move from the
   summary to `details`, the ones the assembly contradicts are dropped.
9. **Write**: `promote`. Each entry gets the predictions, the calls they were tested on, and `python3 tools/func_claims.py check NAME`,
   which records those calls again when they are not there. An entry that is gone or whose summary changed since is left alone. A
   summary the assembly contradicts gets an open question. `symbols/func-claims-by-hand.tsv` holds back what a reading by hand refused.

After each new recording: `effects --again`, then `python3 tools/func_claims.py recheck`. It tests every confirmed function on the new calls
and lowers those that one contradicts (2027-01-02: 4,438 tested).

What is still not confirmed gets two more rounds, each once per function: `third`, then `third --again`. Here the model sees the
assembly, half of the calls and why the last set failed; it corrects the text and writes a new set, and steps 4 and 6 to 8 follow.
Only the other half of the calls counts. The last round splits the calls anew (`in_a()`), so half of the calls that count were in
no half shown before. Yield: `python3 tools/func_claims.py report`; 48 to 62% per group of 300 in the third round, 42% of the first 458 in the last.

Made-up calls (`snap_synth_*`, `build-snapshots-fill`) are never read. `--stop N` ends the model calls at N percent of the 5-hour
window; every reply is stored as it comes, so the same command goes on later. Tests: `python3 -m pytest -q tools/test_func_claims.py`.

## 7. Lessons and pitfalls

- A background `&` on a chain that sets a shell variable backgrounds the
  assignment too: set variables on their own line first.
- `pgrep -f`/`pkill -f` can match the calling shell's own command line; use
  `[x]yz` patterns or wait on PIDs.
- The system `awk` is mawk (no `strtonum`); use Python for hex parsing.
- Address-range filters: ROM addresses (0x08...) are also `>= 0x03000000`;
  test IWRAM as `0x03000000 <= a < 0x04000000`.
- libmgba 0.10's `savedataClone` returns garbage; read SRAM through the bus.
- mgba_run skips the BIOS intro by default; hardware does not
  (`--bios-intro`).
- The CPU oracle's artifact classes (BIOS leftovers, live sound/serial I/O,
  documented narrower contracts, misaligned random pointers, IWRAM data read
  from its ROM copy): `tools/verify/oracle_triage.md`. Its one real finding was
  `sprite_queueOamEntry` not leaving the original's flags (fixed).
- Lockstep can be fooled by a run where both games crash early (now
  reported) and cannot see wrong return targets on direct calls; the host
  difftest can, and the CPU oracle since 2026-10-11 (it saw none of 150
  such mutants before: docs/reviews/2026-10-11-mutation-survey.md).
- The model farm's style filter must ignore comments; a stale difftest build
  accepted bad candidates (fixed: the farm rebuilds first).
- The farm also accepted two drafts that returned to the wrong place
  (`sprite_update`, `npc_runSecondaryScriptMaybe_809ebf8`): the lifted
  originals returned with `RETURN_NR`, which did not publish `cpu.ret` (fixed
  for host builds), and the second one's bad path never ran in the captured
  calls (fixed with a mutator).
- A byte counter in mgba_run wrapped after 256 calls and captured again forever;
  a lifter "entry" made of NPC script bytes made a conversion impossible to
  pass; labels with a trailing comment hid 536 functions from the farm. Each
  is in [EFFICIENCY.md](workflows/EFFICIENCY.md) with its cost.
- A background job reports only when it ends: watch long ones for progress
  (and match the process, not the shell wrapper whose command line repeats
  the pattern).
- A narrow `compare=` contract in `difftest.cfg` must hold for every caller.
  `palette_addOrSubtractColor` promised only r5/r7 because one caller needs
  no more, but two other callers exist; it now leaves every register as the
  original. Prefer exact registers over a narrow contract when cheap.
- Passing every check is not enough for farm code. On 2026-10-11 review agents
  read 444 farm functions that had passed the quick test, full verify and
  lockstep against their bn6f assembly: about 1 in 7 differed on paths no
  captured call or route ran (a callee's input register left unset, a value
  not re-read after a call, an inverted condition, a mistyped table, a
  missing store). 56 installed ones were taken out (51d348b); candidates the
  review rejects went to `tools/convert/rejected/` (ignored, on disk) with a `.review.txt` saying
  why. Review reads each function against its assembly (the review sheet's
  checklist), before the commit.
- The lifter's contract refinement (abi_export `pass_through`) counted a push of a
  register the function restores as no use of it, so a function that saves an
  argument around a call and reads it after the pop lost that input:
  `GetCurPETNaviStatsByte`'s r1 (its generated wrapper took only r0, and two farm
  candidates passed no stat index). Fixed on 2026-10-12 (`_restore_reads`): 519
  functions gained inputs, 34 outputs (a first version counted callees' saved
  registers as reads and widened 104 outputs, which failed two NPC commands on r4);
  regenerate `build-abi/graph.json` after a
  lifter change (the leftover lint and the farm's wrappers read it).

## 8. Flash cart (paused)

The user plays on a "flashgbacart plus+" (Supercard SD clone) running
SuperFW. SuperFW recognises the original's game code (BR6E), patches the ROM
from its database (WAITCNT store at 0x108 NOPed, 0x03007FF4 written at 0x1F8)
and installs its in-game menu; the standard port ROM then shows a white
screen on that cart. What works: `tools/flashcart/mkrom_supercard.py IN OUT [WAITCNT]`
(game code B6CP, WAITCNT literal 0x4000), loaded with **"No patching"**. A ROM
with SuperFW's current-source patch path baked in also works
(`tools/flashcart/superfw_sim.py --as BR6E`, now in the archive tag), so the user's SuperFW build likely differs
from current source (version unknown). Hardware probes: `tools/flashcart/probe/` (archive tag)
(`mkprobe.py`: reads/calls above 8 MB; `mkromcheck.py`: whole-ROM integrity
grid, then boots the port; `mktiming.py`: which WAITCNT settings the cart
handles; results never reported, work paused).

## 9. Recurring prompts

Session crons are made only when the user asks for one (an hourly status during a goal, for example)
and are deleted when the goal ends. The October keep-working loop is retired: it assumed outside model
farms and a local-only repository.

## State

Numbers: `tools/project_stats.py --suite-spare TAG` (lifted, readable, names, coverage, suite, history);
`python3 tools/north_star.py --dry` (the north star); `python3 tools/sig/rank_meaning.py` (the meaning score);
the assessment of 2026-12-07 is `docs/reviews/2026-12-07-project-assessment.md`.

Dead code (user, 2026-12-20): the 1,160 functions symbols/coverage-exclude.tsv marks unused (278), unreachable (592) or
Gregar-only (290) can never run, so no test can check them. Their level 3 is the interface only: typed C (a typed
function with a signature behind a thin adapter) counts as idiomatic whatever its body (`north_star.dead_code()`).
Link functions stay live code (482 then; 391 since the wireless split below). Repro: `python3 -c "import sys; sys.path[:0]=['tools','tools/verify',
'tools/convert']; import north_star; print(len(north_star.dead_code()))"` prints 1160.

Branch targets (user, 2026-12-24): the 729 `loc_` and `locret_` labels of code in bn6f/data are jump points inside one
routine, not data, so they no longer count as data labels (`north_star.BRANCH_TARGET`). 643 of them had an entry that
only named the routine; those entries are gone. North star 77.6% -> 78.1% from the count alone (symbols 73.5 -> 74.6). The
routines themselves still count. **Future work:** document the branch targets (21,585 in all of bn6f), after the functions.
Repro: `grep -rhoE '^loc(ret)?_\w+::?' bn6f/data --include='*.s' | wc -l`.

Dead-code interfaces (2026-12-20, no model calls): `python3 tools/dead_interface.py --install` gave 1,150 of the 1,158
dead lifted-only units one part each: the lifted body kept as a static `L_NAME` (the lifter's name for the lifted
original of a readable function; tools/abi/leftovers.py and preserves.py give a call of it NAME's contract), a typed
`NAME_typed` whose parameters are the contract's input registers and flags (r10 and lr are read where they are) and
whose result is r0 when the contract lists r0, and the thin adapter, which returns DONE because the body has set
cpu.ret. Behaviour is unchanged: the body runs on the same guest state. Left: 6 units with more than one entry and 2
that read arguments from the caller's stack frame. North star 52.2% -> 56.4% (C 46.7% -> 55.1%); suite dead-0-804 on the spare: 123 of 123 routes.
Repro: `python3 tools/dead_interface.py --dry` prints "the scheme handles 0; left 8".

North star scope (user, 2026-12-20): wireless-adapter code is out of scope. 91 of the 482 `link` lines of
symbols/coverage-exclude.tsv are now class `wireless` (only a GBA wireless adapter session runs them; method and
groups: docs/reviews/never-run-roots.md, "Wireless-only link functions"). Their 91 lifted units count in neither half
(`north_star.out_of_scope()`); they stay in the refactor work, and link cable code still counts. North star 56.45% ->
56.64% from the scope alone (symbols 57.78 -> 57.79, C 55.12 -> 55.49; rows 2026-12-20 09:09 and 09:11 of
build/north-star-levels.tsv). Repro: `python3 tools/wireless_reach.py --check` prints "0 lines whose class and verdict
disagree"; `python3 -c "import sys; sys.path[:0]=['tools']; import north_star; print(len(north_star.out_of_scope()))"`
prints 91.

- **End of the goal of 2026-12-22 (2026-12-29 01:47, before the weekly reset 2026-12-29 02:00): north star 86.9%, from
  68.5% (2026-12-22 20:59).** Repro: `python3 tools/north_star.py --dry`; the start is the row
  `2026-12-22 20:59  68.52  66.63  70.40` of build/north-star-levels.tsv. State: 83652e2bf, suite mt-land-0134, 123 of
  123 routes on the spare.
  - **North star:** symbols 81.3% (functions 84.4%: none 0, hypothesis 179, probable 5,990, confirmed 7,431; struct
    fields 57.7%: none 11, hypothesis 436, probable 610, confirmed 137; data labels 79.8%: none 6, hypothesis 636,
    probable 5,103, confirmed 4,816); C conversion 92.6% (lifted only 65, register form 33, typed 2,748, idiomatic
    10,754). Past 24 h: north star +0.69, symbols +0.23, C +1.16 against 2026-12-28 01:18 (86.25%).
  - **By day** (last row of each day in build/north-star-levels.tsv): 12-22 69.5%, 12-23 76.4%, 12-24 79.8%, 12-25
    82.5%, 12-26 84.9%, 12-27 86.2%, 12-28 86.9%. The pace fell from 6.9 to 0.7 points a day.
  - **Not all of it is work:** leaving out the 729 branch targets (2026-12-24, above) gave +0.58 by the count alone.
  - **What raised it:** Sonnet 5.6 rewrites one function at a time against direct typed interfaces
    (tools/model_tasks.py); function meanings proven by predictions on recorded calls (tools/func_claims.py); data labels
    proven by who reads them (tools/confirm_data.py); direct calls in place of register helpers (tools/direct_calls.py);
    and, in the last days, true shared types for what stuck rewrites cast from, the cheapest per function. Every
    experiment with its gain and tokens: docs/reviews/2026-12-experiments.md.
  - **What is left:** the 2,748 typed functions are the hard rest. Many hand a register on to their caller, so they need
    their callers changed with them. A rewrite can pass its own test and still break a caller, so stored rewrites are
    tested installed together before the routes. The final cleanup starts when a full day adds under about 0.3 points
    (user, 2026-12-28).
  - **Meaning score** (Claude Haiku, `python3 tools/sig/rank_meaning.py`): 38.05% at the end of the previous goal, now
    43.88% (2026-12-28 22:45; functions 72.03%, data 22.12%; 31,369 of 31,419 symbols rated, 50 have no score because
    their request failed; written to symbols/meaning_scores.tsv).
  - **bn6f**: 1f9f7d48 on recomp-fixes; bn6f.gba sha1 0676ecd4d58a976af3346caebb44b9b6489ad099 (`sha1sum
    bn6f/bn6f.gba`). `python3 tools/symdb.py check`: 28,476 entries, 0 problems; it now also refuses two entry files
    whose names differ only in case.
- **End of the goal of 2026-12-19 (2026-12-21 21:48, before the weekly reset 2026-12-22 02:00): north star 58.0%, target
  51.5%.** Repro: `python3 tools/north_star.py --dry` (the working tree then held batch 416's 39 functions, whose
  suite cc-416-925 was still running).
  - **North star:** symbols 57.8% (functions 68.5%: none 0, hypothesis 2,257, probable 8,349, confirmed 2,994; struct
    fields 48.7%: none 0, hypothesis 619, probable 522, confirmed 2; data labels 45.8%: none 6, hypothesis 7,048,
    probable 4,229, confirmed 7); C conversion 58.1% (lifted only 2,642, register form 200, typed 8,754, idiomatic
    2,004). Past 24 h: north star +0.36, symbols -0.00, C +0.72 against 2026-12-20 22:07 (57.60%).
  - **Where the gain came from:** the rules, not only the work. Dead code by its interface gave +4.2 and the wireless
    scope +0.2 (both 2026-12-20, above); counting 29 title-screen functions that were already typed C gave about +0.4
    to the C half (aa39a53e1, 2026-12-21).
  - **Strict idiomatic check:** 4 of 865 parts that pass the other criteria fail the cast criterion (idiomatic 861).
    The earlier measure ("before levels" line): 72.9% (symbols 66.7%, C 79.1%). Same command.
  - **Meaning score** (Claude Haiku, `python3 tools/sig/rank_meaning.py`): start 37.73% (2026-12-15 20:02), 38.01%
    (2026-12-19 18:10), now 38.05% (functions 60.76%, data 20.54%; 4 model calls, 156 changed texts rescored, 31,419
    symbols; written to symbols/meaning_scores.tsv). These 156 were scored with Haiku at medium effort
    (models.CLAUDE_EFFORT, since 31394a806), the cached ones at the CLI's default.
- **Goal of 2026-12-19 (start 50.7%: symbols 57.1%, C 44.3%; target 51.5%; deadline the weekly reset 2026-12-22
  02:00):** the north star reached 51.5% at 2026-12-19 16:37, row `2026-12-19 16:37  51.54  57.78  45.30` of
  build/north-star-levels.tsv. Repro: `awk -F'\t' '$2>=51.5 && $1>"2026-12-19"{print; exit}' build/north-star-levels.tsv`.
  - **North star** (`python3 tools/north_star.py --dry`, 2026-12-19 18:08, after batch 294, 8a9beeaf3): overall
    51.8%; symbols 57.8% (functions 68.4%: none 0, hypothesis 2,291, probable 8,406, confirmed 2,994; struct fields
    48.7%: none 0, hypothesis 619, probable 522, confirmed 2; data labels 45.8%: none 6, hypothesis 7,048, probable
    4,229, confirmed 7); C conversion 45.9% (lifted only 4,493, register form 203, typed 8,342, idiomatic 653). Past
    24 h: north star +1.22, symbols +0.71, C +1.72 against 2026-12-18 17:00 (50.61%). Strict idiomatic check: 25 of
    680 parts that pass the other criteria fail the cast criterion (idiomatic 655). The earlier measure ("before
    levels" line): 66.2% (symbols 66.7%, C 65.7%).
  - **Experiments** (item 2): each lever, its north-star effect and its tokens are in
    docs/reviews/2026-12-experiments.md. Kept: the idiomatic pick takes only parts a passing rewrite lifts to level 3
    (afa804c31); the harness compares captured calls whose stores fall below 0x02000000 (6adcc1865; 152 functions
    typed with no model call, batch 288); fact-only entries for the 277 functions with none (8c0716095, +0.18); Haiku
    `promote-functions` over the new and the typed hypothesis entries (260 promoted, 3.3M tokens, about 0.045 per
    million); install renames name clashes (`declash`, c18fb393d) and captures for 188 functions reopened the `--new`
    pool (0 to 187), and `--new 100` gave +0.26 in batch 294 for 4.31M tokens. Dropped: a re-check that ignored suite
    take-outs. The "confirmed" status stays runtime evidence only: a difftest match is already the C level.
  - **Meaning score** (Claude Haiku, `python3 tools/sig/rank_meaning.py`): start 37.73% (2026-12-15 20:02, the end
    of the previous goal); now 38.01% (2026-12-19 18:10; 17 model calls, 810 changed texts rescored; 31,369 of
    31,419 rated: functions 60.76%, data 20.42%; written to symbols/meaning_scores.tsv).
  - **bn6f**: bf6a4c7b on recomp-fixes; bn6f.gba sha1 0676ecd4d58a976af3346caebb44b9b6489ad099 (`sha1sum
    bn6f/bn6f.gba`). `python3 tools/symdb.py check`: 28,312 entries, 0 problems.
- **Goal of 2026-12-15 (start 46.6%: symbols 55.2%, C 38.0%; deadline the weekly reset 2026-12-22 02:00):** the
  north star reached 48.0% at 2026-12-15 19:57, row `2026-12-15 19:57  48.04  57.07  39.02` of
  build/north-star-levels.tsv (north star, symbols, C). Repro: `awk -F'\t' '$2>=48.0 && $1>"2026-12-15"{print; exit}'
  build/north-star-levels.tsv`. The batch loop keeps running after this (`WEEKLY_PACE=1 LIMIT=99 LIMIT_5H=80`).
  - **North star** (`python3 tools/north_star.py --dry`, 2026-12-15 20:02, after batch 207, bf6b4c9f7): overall
    48.0%; symbols 57.1% (functions 67.1%: none 277, hypothesis 2,274, probable 8,146, confirmed 2,994; struct fields
    48.7%: none 0, hypothesis 619, probable 522, confirmed 2; data labels 45.8%: none 6, hypothesis 7,069, probable
    4,208, confirmed 7); C conversion 39.0% (lifted only 5,795, register form 198, typed 7,266, idiomatic 432). Past
    24 h: north star +1.63, symbols +1.88, C +1.38 against 2026-12-14 19:35 (46.41%). Strict idiomatic check: 15 of
    448 parts that pass the other criteria fail the cast criterion (idiomatic 433). The earlier measure ("before
    levels" line): 61.0% (symbols 65.8%, C 56.2%).
  - **Conversion** (item 2): batches 188 to 207 committed, each after a full suite on the spare and with a row in
    docs/reviews/2026-12-conversion-log.md (`git log --oneline 7dfb5c66..HEAD | grep -cE "batch [0-9]+:"` is 20).
    Two batches failed routes and were bisected: 197 (saveMenuTextGfx_8132F4C, 26 routes; its direct call reached a
    callee whose typed function passes r2 to r7 on through GUEST_CALL_ADDR; tools/unwrap.py now follows the calls
    of the typed function, e5d4caf8b) and 206 (battleObject_dispatchFreezeStateVariant_80E7280 on scn_w5b_r11_life).
    From batch 188 to 203 the loop ran without `--new`, so C stayed at 38.26%; from batch 204 (2026-12-15 16:20) it
    converts 40 executed lifted-only functions a batch (`--new 40 --source auto`), +0.20 C per batch.
  - **Install and unwrap** (item 3): replace_parts gives installed rewrites the unwrap step's direct calls
    (e263331fb), and install() gives them to new conversions too (a1666e2e7; batch 205 had left 4 wrappers). Batch
    208's unwrap step found 0 parts after batch 207 installed 40 new functions (`grep "batch 208:"
    build-claude-convert/_batch/batch.log`).
  - **Symbols** (item 4, 55.2% to 57.07%): 643 function entries promoted to probable (76256806f; its message says
    data-label entries, but all 643 are kind function), 458 function entries from naming retries (b6208960f), runtime
    evidence (tools/runtime_judge.py: `./wf intervene-pilot` null, skip, return:0 and return:1 on a route, Claude
    Haiku judges the compare PNGs, the orchestrator checks every confirmed one; a35e27d8a, 8959d6f57, 6d892f088,
    8e1f2ed3b, c23df5333, a4df27df0: 3 confirmed and about 70 probable; scenario routes rarely show a difference, so
    pick prefers short plain routes), 34 struct-field entries from a field-judge rejudge with the C written since
    2026-12-11 (791ed2bec), and 82 function entries from promote-functions over entries not tried before (48dad6cc5).
    The data-label pass with one referencing function (4fc66ec16) promoted 0 of 201. Repro: `git log
    --since="2026-12-15 02:37" --format="%h %s" -- symbols/db`.
  - **Shared constants** (item 6): idiomatic prompts list bn6f's struct_const names, the OR of its bit names and the
    recomp groups for the fields a part assigns or compares (a65713a80, 007a88c27, 076a8ab02); tools/dedup_constants.py
    replaced 88 duplicate local names on single-meaning fields with the shared name, 0 left, suite dedup-0-529 123 of
    123 (98bed6bb9; `python3 tools/dedup_constants.py count`). AI attack step ids wait for evidence from the AI state
    table (6c).
  - **Meaning score** (Claude Haiku, `python3 tools/sig/rank_meaning.py`): start 36.51% (2026-12-15 02:37; functions
    57.76%, data 20.08%); end 37.73% (2026-12-15 20:02; 31 model calls, 1,504 changed texts rescored; 31,319 of 31,419
    rated: functions 60.43%, data 20.13%; written to symbols/meaning_scores.tsv).
  - **bn6f**: master's bn6f is 0f5ca2a2 on recomp-fixes; bn6f.gba sha1 0676ecd4d58a976af3346caebb44b9b6489ad099
    (`sha1sum bn6f/bn6f.gba`). `python3 tools/symdb.py check`: 26,121 entries, 0 problems.
- **Goal of 2026-12-11 (set 07:15; target reached 2026-12-11 14:42; conversion stopped at the weekly 80% meter on
  2026-12-12 23:07 after batch 169; the user raised the stop to 95% on 2026-12-14, and the run ended when that week's
  meter reset at 2026-12-15 02:00 with it at 91%, after batch 187, 7dfb5c66):** baseline 38.45% (recounted under the
  criteria of 07:15), target 41.45%, reached: row 131 of build/north-star-levels.tsv,
  `2026-12-11 14:42  41.49  51.26  31.72  51.79  60.51  43.07` (north star, symbols, C, then the three "before"
  columns). End: 46.6%, 8.2 points over the baseline. Repro: `awk -F'\t' '$2>=41.45 && $1>"2026-12-11"{print; exit}' build/north-star-levels.tsv`.
  - **North star at the end** (`python3 tools/north_star.py --dry`, 2026-12-15 02:37): overall 46.6%; symbols 55.2%
    (functions 63.6%: none 710, hypothesis 2,835, probable 7,155, confirmed 2,991; struct fields 47.7%: none 0,
    hypothesis 654, probable 487, confirmed 2; data labels 45.8%: none 6, hypothesis 7,076, probable 4,201,
    confirmed 7); C conversion 38.0% (lifted only 5,951, register form 197, typed 7,209, idiomatic 334).
    Past 24 h: north star +0.32, symbols +0.00, C +0.64 against 2026-12-13 16:47 (46.28%). The earlier measure
    ("before levels" line): 58.6% (symbols 62.1%, C 55.1%). Batches 111 to 187 ran in the goal, each with a full
    suite on the spare ("0 of 123 routes failed") and a row in docs/reviews/2026-12-conversion-log.md
    (`git log --oneline 95c2ffb83..HEAD | grep -cE "batch [0-9]+:"` is 69 batch commits; batches 136 to 148 installed
    nothing and made no commit, see 1b4d91d6; batches 174 to 176 committed only their log rows, see 04eabbe7).
    Idiomatic parts went from 172 (2026-12-12 23:08) to 334, 157 of the 162 in batches 177 to 187 (177 at 2026-12-14 19:34).
  - **Symbol work in the goal** (rule 4, weakest kind first; all on 2026-12-11, so the symbols half stayed at 55.2%
    from 2026-12-12 on): data labels first: c9f0a180 (887 placeholder labels get mechanical hypothesis entries, 08:54),
    c8d7bc3d and 3f131cfa (938 and 1,839 named labels get Haiku-checked entries, 09:02 and 09:20); then struct fields:
    a0e41c48 (331 new field entries, 09:44) and 4ff2d6ac (95 promoted to probable by their uses, 09:45), so every field
    has an entry (struct fields: none 0, hypothesis 654, probable 487, confirmed 2); new structs for memory without one
    went into bn6f: e0ead14b (12 RAM structs, 142 fields, 15:17); then functions: 2708b806 (2,262 lifted-only
    placeholders get hypothesis entries, 15:56). Later commits are data-label proposals and their renames (9dd33f3e,
    2d7b9502, cfc31e2f, d16bec79, 20394d1f, f53fc2b7, 7f1b5654, 7ba0faee, 6a57e670). No entry was set to confirmed in
    the goal (confirmed counts unchanged: functions 2,991, fields 2, data 7). Every entry carries its evidence and a
    repro (`python3 tools/symdb.py check`: 25,685 entries, 0 problems). Repro: `git log --since="2026-12-11 07:15"
    --format="%h %ci %s" -- symbols/db`.
  - **Strict idiomatic check** (`north_star.CRITERIA`, 12 criteria, plus the cast and strict-callee rules): a typed
    function has no (1) guest register or flag, (2) GUEST_CALL (and the part calls no wrapper:
    `untyped_callees()`), (3) bare numeric offset in LD/ST, (4) goto, (5) register-named value (r0..r12, entry_rN,
    lr, sp, pc), (6) hidden offset in LD/ST, (7) toolkit parameter (r10 is the global A_eToolkit), (8) LD/ST macro,
    (9) `o<Struct>_<Field>` offset arithmetic, (10) hardware register by address, (11) magic number, (12) `G(T, x)`
    cast outside the adapter; and the part has no removable cast (`cast_clean()`) and no guest state outside the
    adapter (`guest_state()`). At the end 6 of 340 parts that pass the other criteria fail the cast criterion.
    Repro: `python3 -c "import sys;sys.path.insert(0,'tools');import north_star as n;print(n.CRITERIA)"`.
  - **Meaning score** (Claude Haiku, `python3 tools/sig/rank_meaning.py`): 36.57% on 2026-12-11 21:50 (90 model
    calls; 31,169 of 31,419 rated: functions 57.95%, data 19.96%) and 36.51% at the end, 2026-12-15 02:37 (6 model
    calls, 251 changed texts rescored; 31,369 of 31,419 rated: functions 57.76%, data 20.08%; written to
    symbols/meaning_scores.tsv). Before that: 29.4% (2026-12-09 start), 31.6% (2026-12-09 end), 31.5% (2026-12-10 15:25).
  - **bn6f** (2026-12-15): master's bn6f is bcb3bfa0 on recomp-fixes; a fresh clone of it builds `bn6f.gba: OK`,
    sha1 0676ecd4d58a976af3346caebb44b9b6489ad099 (the `make` line in §6; the clone needs the generated
    data/textscript/compressed files of the working tree).
  - **Structs and pointers** (generated `cport/include/bn6f_structs.h`): 58 structs
    (`grep -c '^typedef struct' cport/include/bn6f_structs.h`); 1,400 fields asserted
    (`grep -c '_Static_assert(offsetof' ...`); 373 typed globals (`grep -c '^extern' ...`); typed pointer fields 15 of
    79 (`python3 tools/header_sync.py status`; `grep -cE '^\s+[A-Z][A-Za-z0-9_]* \*[A-Za-z0-9_]+;' ...` is 15). An
    object's sprite block is `object_sprite(header)` (cport/include/game.h, f9b9d311): its offset is the high nibble of
    TypeAndSpriteOffset and differs by object kind, so no struct field fits.
  - **Wrappers** (`python3 tools/unwrap.py stats`, 2026-12-15 02:52): 6 parts have a wrapper that passes the
    register-free check, and each is listed in build-claude-convert/_unwrap/blocked.limits.tsv as taken out (5 hang or
    differ on beastsp routes, 1 failed the gate's preserves check); 2,516 blocked wrappers with a typed callee, by
    reason: 1,449 a register it leaves reaches the entry's caller, 784 the caller reads result fields, 103 the typed
    function uses guest registers, 43 flags reach the caller, the rest other. Every one of them has a row with its
    reason in blocked.limits.tsv (2,524 rows: 577 honest limits, the rest marked "a rewrite can lift it" with the kind,
    whose part's idiomatic prompt gets the hint; untracked: `build-*` is ignored). Check: every wrapper of
    blocked.tsv is listed for its part (0 missing, 2026-12-15 03:09). An idiomatic rewrite made before an unwrap can bring the register-form wrapper
    back (object_setAnimation in batch 178); the next batch's unwrap step restores the direct call (batch 179). Repro:
    `timeout 1800 python3 tools/unwrap.py stats --list build-claude-convert/_unwrap/blocked.tsv`.
- **North star levels** (user, 2026-12-10; `python3 tools/north_star.py`, history in
  build/north-star-levels.tsv). Each item is worth 0, 1/3, 2/3 or 1; each half is the mean over its items:
  - symbols (functions, struct fields, data labels): 0 a placeholder with no symbols/db entry; 1/3 a hypothesis
    entry, or a real name with no entry (nobody recorded evidence); 2/3 probable; 1 confirmed (runtime evidence,
    §6). The entry is symbols/db/NAME.yaml; its status decides the level.
  - C conversion (lifted functions): 0 lifted only; 1/3 register form; 2/3 typed C (a thin adapter over a typed
    function); 1 idiomatic, decided by `idiomatic()` = `rewritten()` and no GUEST_CALL in the part. `rewritten()`:
    the part has a typed function, and no typed function in it uses guest registers or flags, GUEST_CALL, goto, a
    bare numeric offset in an LD/ST address, a hidden offset (below), a value named like a register (r0..r12,
    entry_rN, lr, sp, pc), or (2026-12-11, Struct access rule) any LD/ST macro, `o<Struct>_<Field>` offset or hardware address,
    or (2026-12-11, user) a `G(T, x)` cast (criterion 13, below);
    the adapter, call_ wrappers and functions with a `register form: why` comment are not judged. Magic numbers
    (2026-12-11, user): an integer literal other than 0, 1 and -1 fails (`north_star.magic_numbers()`, criterion 11):
    `obj->CurAction = 4; obj->Timer = 15;` needs `ACTION_FLINCH` and a named frame count. Exceptions, kept few on
    purpose: the right operand of a shift, a naming statement (enum body, #define, `static const`/`const`
    declaration) and a whole-width truncation mask (`v & 0xFF`, 0xFFFF, 0xFFFFFFFF). Array sizes, indices, loop
    bounds, strides, field masks and the 0x80000000/0x7FFFFFFF flag sentinels are not excepted (evidence: 935 literals
    in 718 rewritten parts, 5 of them array sizes/indices, 22 strides, 57 masks; sampled 60). It moved idiomatic
    from 330 to 221 parts (recorded row 41.44% to 41.31%; repro `python3 tools/north_star.py --dry`). The path to
    meet it is `tools/constants.py` (Constants pipeline, section 4). Strict part
    (2026-12-10): the part may not call through a generated wrapper either (`untyped_callees()`; `reasons()` adds
    "calls an untyped callee: X, Y"), so every callee is a direct typed call (Unwrap). The strict rule moved the
    recorded row from 35.3% (idiomatic 1,356) to 34.2% (idiomatic 438; 10:48).
    Redundant casts (2026-12-11, user; `north_star.cast_clean()`, criterion 12): a part at level 1 has no cast or
    clumsy conversion that changes nothing. The proof is mechanical (`tools/cast_pass.py`): the part compiled alone
    with cport/Makefile's GBA flags gives the same `objdump -d -r -s` after the edit as before it. Kinds: a plain cast
    (`(u32)count` into an s32), a double cast (`(u32)(uintptr_t)x` on a u32), a widen-narrow round trip
    (`(u16)((u32)x - 1)`), a signed compare of a zero-extended value (`(s32)u16v <= 0` is `u16v == 0`) and a temp that
    only round-trips a field (`t = f - 1; f = t; if (t == 0)` is `if (--f == 0)`). A cast the compare shows to change the
    code stays (`(u32)(u16)a`, `(s32)s32v <= 0`). The criterion reads the cache `build-claude-convert/_casts/cache`
    for the part's current text; a part with no entry is compared then (about 0.5 s; `conversion()` fills the cache for
    all candidates in parallel first, so north_star.py's run time is unchanged: 0.3 s warm). `reasons()` says
    "redundant cast (N removable, tools/cast_pass.py show NAME)". Effect: of 226 parts that pass the other criteria 45
    fail this one (idiomatic parts 226 to 181; functions 221 to 178 incl. new batches). Repro:
    `python3 tools/north_star.py --dry` (the "redundant casts" line).
  Hidden offsets (2026-12-10; `north_star.hidden_offsets()`): an offset that is a constant in disguise fails like
  a bare one: `(slot + 2) * 4` or `7 * 2` in an LD/ST address (or in the expression of a variable used there),
  `+ sizeof(u8)`, and a local non-static array built from scalars that a `for` loop with LD/ST indexes
  (`u32 w[4] = {a, b, c, d}; for (...) ST32(p + i * 4, w[i])`). `p + i * 4` over a real table, `i * sizeof(T)` and
  `(n - 1) * size` pass. When bn6f has no `o<Struct>_<Field>` name, keep the plain number with a comment (the part
  then stays at level 2); the prompt says so and `check()` refuses the hiding. Rewrites that fail it: list in
  `build-claude-convert/_idiomatic/revert-offset-hiding.names`. Backlog for symbol work:
  `python3 tools/north_star.py --unnamed-offsets` writes `build/unnamed-offsets.tsv` (base, offset, size, uses,
  parts; bases are an `A_` label, `oStruct_Field +`, `via oStruct_Field` for a pointer loaded from a field, or
  `? var` for an unknown local).
  Toolkit parameter (2026-12-10, 7f087022): r10 is pinned to A_eToolkit, so a typed function reads the toolkit as
  that global; a parameter named toolkit*, tk or r10 fails (`north_star.parameters()` reads the definition). 656
  typed functions took one; 87 parts left level 1 (544 to 457 idiomatic; recorded row 37.24% to 37.14%).
  Repro: `python3 tools/north_star.py --dry`.
  Guest state outside the adapter (2026-12-10, `north_star.guest_state()`): a level-1 part touches guest
  registers only in its `Next` adapter. It fails when a call_ wrapper still moves values through R0..R12, SP,
  LR or flags (an unwrapped wrapper `R0 = r0; R0 = typed(R0); return R0;` is still the register convention),
  when an excepted `register form: why` helper uses them (a BIOS `swi_call`, a stack read), or when R10 appears
  anywhere. 52 parts left level 1 (481 to 429; recorded row 37.28% to 37.21%). Repro:
  `python3 -c "import sys;sys.path.insert(0,'tools');import north_star as n;print(n.reasons('calcAngle_800117C'))"`.
  Guest address cast (2026-12-11, user; `north_star.GUEST_CAST`, criterion 13): a typed function has no `G(T, x)`: a
  pointer to a struct is a real C pointer (a `T *` field in the header, a `T *` parameter or local; the host builds are
  -m32 so that it is 4 bytes), and the Next adapter alone casts a guest register. A snippet says `guest address cast
  G(T, x)` with the line. Effect: see "Typed pointer fields" and the struct pass, struct_sig and the typed-field header
  for what removes the cast (field pointers that are still a u32 cannot lose it yet). Repro: `python3 tools/north_star.py
  --dry`; `python3 -c "import sys;sys.path.insert(0,'tools');import north_star as n;print(n.reasons('NAME'))"`.
  The earlier measure (binary: named with an entry, typed) is printed as "before levels". First rows: 33.0%
  with levels before `idiomatic()` existed (2026-12-10 10:01; symbols 40.9%, C 25.1%), 35.1% with it (10:14;
  symbols 41.7%, C 28.4%: 1,340 of 4,642 typed functions idiomatic).
- **Goal of 2026-12-10 (levels, strict check):** baseline 34.18% (10:48, right after the strict check, f910c4e0;
  symbols 41.95%, C 26.41%) -> 37.28% (15:22, after batch 91, 8a445135; symbols 47.13%, C 27.42%), +3.10 points,
  with the toolkit-parameter criterion added at 14:16 (it took 0.10 off) and the guest-state criterion at 16:25
  (0.07 off): 37.21% at 16:25, +3.03 points. The earlier measure moved 45.0% -> 47.5%
  (symbols 55.8% -> 59.5%, C 34.2% -> 35.6%). Symbols at the end: functions 55.6%, struct fields 39.5% (622 new
  field entries: 349 probable, 273 hypothesis; 63 names shared by several structs left out,
  build-claude-convert/_names/fields-duplicates.tsv), data labels 37.6% (every global placeholder has an entry:
  893 with no entry are local or not ELF symbols; 8,078 hypothesis, 2,312 probable, 7 confirmed). C at the end:
  lifted only 7,781, register form 1,036, typed 4,448, idiomatic 426 (16:25). Repro: `tail -40 build/north-star-levels.tsv`.
- **North star, before levels** (the mean of symbols documented and C conversion; history in
  build/north-star.tsv): 35.8% on 2026-12-09 18:28 (symbols 45.1%, C 26.5%) -> 40.1% on 2026-12-09 23:48
  (symbols 52.2%, C 27.9%). Symbols: functions with a real name and an entry 66.4% at 23:21, struct fields 83.7%,
  data labels the weakest part.
- **Meaning score** (`tools/sig/rank_meaning.py`, Claude Haiku, 0 to 5 per symbol; cache build-rank/cache.jsonl):
  start 29.4% (2026-12-09 ebc43a8b; 30,860 rated: functions 43.8%, data 18.1%) -> end 31.6% (2026-12-09 23:50,
  ff32d65c; 31,069 of 31,419 rated: functions 49.1%, data 17.9%). Haiku rates data about 1.4 points stricter
  than the October model; data stays flat because most data proposals are hypotheses (entry and comment, no
  rename) and the 555 renamed labels are a small share of 11,290. 2026-12-10 goal: start 31.6% (the end above) ->
  end 31.5% (2026-12-10 15:25 after 8a445135; 31,369 of 31,419 rated: functions 49.2%, data 17.8%; 773 texts
  rescored). The meaning score covers functions and RAM labels (symbols/imported_symbols.tsv,
  imported_data_symbols.tsv), not ROM data labels in bn6f/data, so the data-label entries and renames of this goal
  do not show in it; the north star's data-label level does. Repro: `python3 tools/sig/rank_meaning.py`.
- **Readable C:** 5,910 of 13,691 lifted functions (43.2%) on 2026-12-10 15:22: 4,874 typed C with thin adapters
  (426 of them idiomatic under the strict check at 16:25), 1,036 register-form bodies. Batches 24 to 91 (2026-12-08 to 10) are
  in docs/reviews/2026-12-conversion-log.md; from batch 88 a batch also carries idiomatic rewrites (`--idiomatic`)
  and from batch 89 unwrapped parts (`--unwrap`). Repro: `python3 tools/north_star.py --dry`.
- **Progress** (`tools/project_stats.py`, 119 route maps): executed functions are 3,821 typed C, 999 register
  form and 4,968 lifted only (6,335 on 2026-12-08); 3,874 lifted functions no route runs.
- **Names (bn6f f71d1d03):** of 13,428 function labels, 5,663 named, 3,254 named with an address suffix, 4,511
  placeholders (33.6%); 555 data labels renamed from tools/name_data.py proposals (5b256e20, bb11c32a);
  symbols/db has 18,734 entries on 2026-12-10 (`python3 tools/symdb.py check` 0 problems). The naming step (§4)
  has about 290 queued renames left (2,699 queued, 2,412 applied or failed: `build-claude-convert/_names/queue.tsv`
  against `applied.tsv` and `failed.tsv`), applied 300 per batch boundary (about 35 minutes each).
- **Coverage:** the 119 route maps enter 9,788 lifted functions (71.5%); 724 battle-object and menu functions
  no route runs (`tools/verify/coverage.py target --spare`), with 1,642 more excluded as unreachable for a
  single Falzar player (`symbols/coverage-exclude.tsv`). Captures for claude_convert's `pick` now come from every
  route (6e4b5754).
- **Suite:** 123 routes in tools/traces/routes.tsv (16 long, 95 starting from a section or scenario base);
  `tools/verify/suite.sh -j 14` on the spare (`ssh alex@10.67.1.167`, repo `~/recomp`, arm-none-eabi-gcc 13.2.1
  in `~/arm13`), clean build, passed all 123 at batch 65 (`/tmp/cc-65-307-suite.log` on the spare, commit 3dce2da2).
- **Running:** `python3 tools/claude_convert.py batch --stock 50 --batches 40` (log
  build-claude-convert/_batch/batch.log), with the naming step at each boundary.
- **Open:**
  - `tools/abi/preserves.py` over-approximates indirect calls (a table call made batch 54 fail a committed
    caller); `claude_batch.reached()` now takes out batch functions within 4 calls of a gate failure.
  - `symbols/pending_renames.txt` is a stale October list; nothing reads it for the naming step.
  - Old entries whose repro names archived paths (tools/vidsync) cannot be renamed until their repro is fixed;
    the naming step lists them in `_names/failed.tsv`.
  - 12 captured functions were never called on any route.
  - The NPC script actions no route runs; the lifter improvements in §4's history.

Last updated: 2026-12-31 04:10 EST
