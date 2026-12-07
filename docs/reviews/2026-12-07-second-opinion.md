# Second opinion: /home/alex/Code/recomp (BN6 Falzar port), 2026-12-07

Method: read-only. Every number below has its command next to it; run from /home/alex/Code/recomp.
Helper used in the python one-liners: `sys.path.insert(0,'tools'); import funcindex as f`
(`f.unit_ranges()` = lifted functions, `f.readable_functions(f.GAME_DIR)` = `Next NAME(void)` overrides).

## SUMMARY OF VERDICTS (10 lines)

1. Progress: 13,691 lifted functions; 3,349 (24.5%) have a readable override, but only ~1,470 (10.7%) are typed C behind a thin adapter; ~1,880 are still register-form bodies.
2. Names: 4,288 (31%) lifted functions still `sub_XXXXXXX`; the 9,215 symbols/db entries are 33% confirmed, 63% probable, and a self-checked audit sample judged 83% of the names doubtful (too specific).
3. Pace: readable count jumped 743 -> 3,318 between Oct 8 and Oct 26 (outside-model farm), then +31 in the next 6 weeks. Since Nov 2 the work has been test infrastructure, scenarios, and symbol batches, not conversion.
4. Viability: at the post-Oct-26 rate the port never finishes (about 10,300 functions left at 0.7 per day). At the farm's peak rate it would be 70 days, but that rate came from cheap outside models on leaf functions and is gone.
5. Remaining code is harder and mostly unverifiable: ~68% of all functions are executed by no route; 170 functions over 400 bytes hold 38% of the unconverted bytes.
6. Verdict on the goal: NARROW IT. Make "all functions readable" a non-goal; target the ~4.5-5k functions the routes and scenarios execute (80% of those executed are already readable), finish them as typed C, leave the rest as named lifted C.
7. Verdict on method: CHANGE. Stop adding test machinery (88k lines of Python tools vs 159k lines of readable C); spend Claude quota on typing the existing 1,880 register-form bodies and on sweeps that find real bugs.
8. Methods: keep lifter, difftest, lockstep+suite, scenarios, symdb; change oracle, coverage, handoff-sections (cost now exceeds catch rate); drop the outside-model farm, tools/sig, vidsync repair, flashcart, gbarecomp leftovers.
9. Real danger: "verified" readable code keeps turning out wrong. 51 register-preservation violations (Dec 6, 71b9b3a1), 3+3+5 bugs in Oct 30 - Nov 1 sweeps, an index bug (Dec 3, c249ed7c), all passing the full suite. The mutation survey estimated 60-100 hidden bugs.
10. Structure: root has ~20 entries of which 10 are build dumps (96 GB build-snapshots, 22 GB build-wf-runs, 3.7 GB build); README and PROCESS.md section 1/5/8/9 are stale (say "never push", "46 functions", "16 routes"). Proposed layout at the end.

---

## 1. Progress

### 1.1 Functions

| Metric | Value | Command |
|---|---|---|
| Lifted functions | 13,691 | `python3 -c "import sys;sys.path.insert(0,'tools');import funcindex as f;print(len(f.lifted_units(f.LIFTED_DIR)))"` |
| Readable overrides (`Next NAME(void)` in cport/src/game) | 3,349 (24.5%) | `python3 -c "import sys;sys.path.insert(0,'tools');import funcindex as f;print(len(f.readable_functions(f.GAME_DIR)))"` |
| Readable code | 159,259 lines vs lifted 997,131 lines | `wc -l cport/src/game/*.c \| tail -1; wc -l cport/src/lifted/*.c \| tail -1` |
| Share of code bytes readable | 22.7% (315 KB of 1.39 MB, from the lifter's address ranges) | python: `unit_ranges()`, sum `hi-lo` for names in/out of `readable_functions` |
| Readable that are real typed C (a thin adapter over a typed function) | 1,470 (10.7% of 13,691) | `timeout 100 python3 tools/abi/lint.py 2>&1 >/dev/null \| tail -4` (prints "9424 functions (6071 typed, 1883 next, 1470 adapter)") |
| Readable still register-level (`R0..R12`, `GUEST_CALL`, flags) | 1,883 `next` bodies, 1,867 with register code | same command |
| Register-form exceptions annotated | 4,604 | same command |
| Lint baseline (accepted violations) | 1,909 functions | `python3 -c "import json;print(len(json.load(open('tools/abi/lint_baseline.json'))['functions']))"` |
| Retype queue (installed in register form, waiting) | 479 rows | `wc -l tools/abi/retype_queue.tsv` |

README says "About 1,435 of 14,000 functions are readable C ... 16 routes ... 43%". That is an October figure
and counts differently (`sed -n 20,23p README.md`). The honest headline today is 3,349 overrides / 1,470 typed.

Important reading: the project calls a function "readable" the moment a `Next NAME(void)` override exists. About
56% of those still read and write the emulated register file. The calling-convention document that would fix this
says "Nothing uses them in the build yet" (`sed -n 3,5p docs/C_CALLING_CONVENTION.md`, last touched 2026-12-03 per
`git log -1 --format=%ad -- docs/C_CALLING_CONVENTION.md`).

### 1.2 Names

| Metric | Value | Command |
|---|---|---|
| Lifted functions still named `sub_XXXXXXX` | 4,288 (31.3%) | python: `sum(1 for n in f.lifted_units(f.LIFTED_DIR) if re.fullmatch(r'sub_[0-9A-Fa-f]+',n))` |
| Named by suffix style `name_ADDR` | 3,472 | same, regex `_[0-9A-Fa-f]{6,8}$` |
| bn6f `sub_` labels, HEAD | 4,050 (from 10,903 on Oct 8) | `git -C bn6f grep -hE "^sub_[0-9A-Fa-f]+:" $(git ls-tree HEAD bn6f \| awk '{print $3}') -- asm \| wc -l` |
| symbols/db entries | 9,215: 3,046 confirmed, 5,820 probable, 348 hypothesis | `ls symbols/db \| wc -l; grep -h "^status:" symbols/db/*.yaml \| sort \| uniq -c` |
| Meaning score (campaign doc) | 35.1% of maximum | `grep -n "35.13" docs/reviews/2026-10-21-symbol-campaign.md` |
| Names a model both proposed and checked, audited | 238 of 288 (82.6%) doubtful, 216 "too-specific", 30 "wrong" | `sed -n 12,20p docs/reviews/2026-10-21-minimax-name-audit.md` |

Reading: naming looks like 69% done, but 4,396 of the renames were made in four days by a cheap model checked by
another cheap model (`grep -n 4,396 docs/reviews/2026-10-21-symbol-campaign.md`). Treat probable names as hints.

### 1.3 Execution coverage

The repo has 123 route sections in the suite (`wc -l tools/traces/routes.tsv` = 137 lines; PROCESS.md line 265
says "123 of 123 routes passed").

| Metric | Value | Command |
|---|---|---|
| Functions entered by the 40 execution maps present on this checkout | 4,344 of 13,691 (31.7%) | python: union of keys of `json.load(open(p))['first']` over `build/intervene/exec-maps/*.json`, mapped with `f.unit_finder(f.unit_ranges())` |
| Of the 3,349 readable, entered by those maps | 2,678 (80%) | same |
| Executed but not readable | 1,666 | same (4,344 - 2,678) |
| Never run (the tool's view, local maps incomplete: 41 maps, many scenario maps missing) | 9,333 of 13,590 | `timeout 100 python3 tools/coverage.py target 2>&1 \| tail -8` |
| Never-run target functions with all maps (spare box) | 724 of ~4,579 target functions (battle-object and menu files) | `sed -n 590,593p docs/PROCESS.md` |
| 17 original routes: readable functions with a block no route runs | 547 of 3,345 (16%), 1,151 blocks | `sed -n 20,28p docs/reviews/uncovered-oracle.md` |

Caveat: the "724" measures only the battle/menu source files. For the rest of the game (about 9,000 functions)
the best local number is the 4,344-of-13,691 figure, a lower bound. Whatever the exact value, roughly two thirds
of the unconverted code has no route that executes it, so lockstep cannot check its conversion.

### 1.4 Growth over time (git history covers only 2 months: Oct 7 to Dec 7)

Commits per month: `git log --format='%ad' --date=format:%Y-%m | sort | uniq -c` gives Oct 1,162, Nov 16, Dec 77.

Readable overrides and bn6f `sub_` labels at the last commit of each date:

| Date | Readable overrides | bn6f sub_ labels |
|---|---|---|
| Oct 8 | 743 | 10,903 |
| Oct 12 | 2,561 | 9,916 |
| Oct 19 | 2,561 | 8,798 |
| Oct 26 | 3,318 | 4,099 |
| Nov 2 / Nov 16 / Nov 30 | 3,318 | 4,100 |
| Dec 7 | 3,349 (working tree) | 4,050 |

Command per row: `c=$(git rev-list -1 --before="DATE 23:59" master); git grep -hE "^(IWRAM_\w+ +|ARM_CODE +)*Next +\w+\(void\) *\{" $c -- cport/src/game | wc -l`
and the bn6f line above with `$(git ls-tree $c bn6f | awk '{print $3}')`.

Conversion stopped on Oct 20 (last farm set: `git log --format='%ad %s' --date=short | grep "model farm" | head -1`).
Since then 31 more overrides. Model-farm total: 105 commits, 2,961 functions
(`git log --format=%s | grep "Readable small functions from the model farm" | grep -oE '\(([0-9]+) functions' | grep -oE '[0-9]+' | paste -sd+ | bc`).
Naming stopped moving after Oct 26 apart from 25-function discovery batches (batches 45, 46 in December).

---

## 2. Viability

### 2.1 When would it be all readable C?

- Remaining: 13,691 - 3,349 = 10,342 unconverted, plus 1,880 register-form bodies to type, plus 479 queued retypes.
- Observed rate since the farm ended: 31 functions in 42 days (0.74/day) -> ~38 years. Not a plan.
- Peak rate (Oct 8-26): 2,575 functions in 18 days (143/day) -> 72 days. That rate was 2,961 small, often leaf,
  functions written by cheap outside models (glm-5.3-flash etc.), 1 in 7 of which later proved wrong
  (`grep -n "1 in 7" docs/PROCESS.md`; 56 taken out in 51d348b). The remaining functions are not like those:
  the unconverted code has median 46 bytes but 170 functions over 400 bytes hold 406,802 of 1,072,356 bytes
  (python: `unit_ranges()` filtered by not in `readable_functions`). Those are the big dispatchers, AI, script engines.
- Claude-only estimate (my estimate, not measured): the subsystem pilot cost about 5k Claude tokens per function
  on small functions with a pre-built knowledge layer (`sed -n 162p docs/reviews/2026-10-12-subsystem-pilot.md`) and
  outside models needed 18k-188k tokens per function depending on size (same line). With verification retries, say
  20-60k Claude tokens per remaining function: 10.3k functions -> 200-600M tokens, plus the same again for
  review, plus 10 min of 16-core suite per verification round. That is many months at the quota discipline in
  CLAUDE.md (pause at 80%). A full conversion is not credible on this budget; a scoped one is.
- Verification does not scale with conversion. 1 in 7 farm functions were wrong despite passing everything; the
  mutation survey says the checks catch about 3 in 4 injected bugs (`sed -n 5,12p docs/reviews/2026-10-11-mutation-survey.md`)
  and the estimate is 60-100 hidden bugs in the then-unreviewed 1,503 readable functions. Every later sweep
  found more (see 3.3). Doubling the converted set on unexecuted code means doubling the hidden bugs with no
  detector.

### 2.2 Top 5 blockers (ranked)

1. **No oracle for code no route runs.** ~68% of functions are never executed in any recording
   (1.3). Difftest on random inputs is "out of domain" for pointer-chasing functions
   (`grep -n "out of domain" docs/PROCESS.md | head -3`); the CPU oracle samples 24 states per function. Scenarios
   (wave 5, Dec 6) bring never-run target functions from 1,103 to 724 at the cost of ~40 hand-built scenarios
   per ~30-100 functions (`git log --grep="never-run target functions" --format='%ad %s' --date=short | cut -c1-140`).
2. **"Readable" is still register-level for over half the readable set** (1,883 bodies, 13,267 register hits, 3,145
   `GUEST_CALL`s: `python3 tools/abi/lint.py 2>&1 >/dev/null | tail -3`). The typed convention exists on paper only
   (`sed -n 3,5p docs/C_CALLING_CONVENTION.md`). Without it the end state is "C that emulates ARM registers", which
   does not meet the stated goal and blocks any speed-up goal.
3. **The model supply is gone.** The farm, investigate, sig and convert paths use outside APIs through `tools/llm.py`
   (`git grep -l "llm.py" -- tools | wc -l`); the usage log's last rows are HTTP 402
   (`tail -3 tools/convert/usage.jsonl | cut -c1-300`). Policy now is Claude only. None of the cheap-volume workflows
   has been re-pointed at Claude subagents; the first Claude-only discovery batch (46) named 25 functions.
4. **Big functions and shared state.** The leftover-register bugs come from callers that rely on registers a callee
   leaves behind (5 sweeps: `ls docs/reviews/*sweep*.md`). The bigger the function, the more such contracts. Fixes
   need every caller read (51 violations in 85 functions, 71b9b3a1).
5. **Verification wall-clock and hardware.** Full suite: 573 s at `-j 14` on the spare 16-core Linux box (`sed -n 1,2p`
   of `git show -s --format=%B 19d40330`), 123 routes of user-recorded input (beastsp alone 1.85M frames in 11
   soft-reset sections, `sed -n 252,275p docs/PROCESS.md`). 96 GB of snapshots, 22 GB workflow runs, 3.7 GB build
   (`du -sh build-snapshots build-wf-runs build`). A single contributor, a single spare box, no CI.

### 2.3 Verdict

**Narrow the goal and change the method.** Not "continue as is".

- Redefine done as: every function that a route or scenario executes (about 4.5-5k) is typed C with no register
  use, plus a documented list of the rest. Today 80% of executed functions are already readable, so the real
  remaining work is typing (1,880 + 479) and the ~1,700 executed-but-unconverted, not the other 8.7k.
- Leave unexecuted code as lifted C with names. It plays identically by construction (the lifter is mechanical
  and golden-checked) and cannot be verified any other way. Say so in the README.
- Stop spending on more scenario waves unless a wave finds a bug (the last five waves found functions, not bugs).

---

## 3. Methods

Last-bug evidence is from `git log`; "bug" means a readable function that was wrong, or a tool that was wrong.

| Method | Grade | Proves | Costs | Last real catch |
|---|---|---|---|---|
| Lifter (`tools/lifter`, 4,749 lines) | **Keep**, freeze | Mechanical, byte-matching translation (golden manifest of every file) | Done; only maintenance. Last code change Oct 11 (`git log -1 --format=%h\ %ad -- tools/lifter/lift.py`: c9d49a24) | `5735a015` (Oct 12, restored-register inputs: 519 functions gained inputs); `de674160` (Oct 8) |
| Difftest (cport/host, random + captured calls) | **Keep** | Readable == lifted original on memory, registers, return target for sampled inputs | Seconds per function; out-of-domain on pointer-heavy functions | `ecb95b86` (Nov 1) with the oracle: 3 bugs on paths no route runs |
| CPU oracle (readable vs original on mGBA) | **Change** | Same as difftest but against the real original, 24 states per function | Needs triage doc `tools/oracle_triage.md` for artifact classes; noisy | `6b8a6632` (Oct 12, two functions); `ecb95b86` (Nov 1). PROCESS says "its one real finding was sprite_queueOamEntry". Make it a targeted tool for typed conversions, not a gate |
| Lockstep + route suite (`tools/lockstep.sh`, `suite.sh`) | **Keep** | Palette, VRAM, OAM identical every checkpoint on 123 sections. Does NOT compare sound or EWRAM (`grep -n "Does not compare" docs/PROCESS.md`) | 573 s on 16 cores; needs the user's recordings | `c20d9d18` (Oct 30, beast AI step read the wrong navi) found through a handoff probe; `67673ffe` (Oct 9) earlier. The Dec 6 sweep (51 fixes) passed with 0 of 118 routes failing before and after, i.e. lockstep did not see them |
| Route sections with early handoff (Dec 3-7) | **Change** (stop here) | Lets each section start from a cold boot plus original state | Last 8 days of work (commits 594c47e6, 57803aff, eea0df65, 73ac33dc); 123 sections; "16 min goal is not met" (PROCESS line 585) | Found no port bug: it fixed harness bugs (`eea0df65`: mgba struct size mismatch). Freeze; the 573 s result is good enough |
| Scenarios (`wf scenario`, tools/traces/scenarios, 40+ in wave 5) | **Change** | Poked mid-route states put never-run functions in lockstep | ~40 hand-built TOMLs, 27+83+16 "proven exclusions", each needs a human-sourced insight | Reduced never-run 3,xxx -> 724; no port bug attributed in commit messages (`git log --grep=scenario --format=%s \| grep -i "bug\|fix"`) |
| Coverage / blockcov / mutate (`tools/coverage.py`, `blockcov`, `mutate`) | **Keep coverage; drop mutate unless re-run on typed code** | What no check executes; mutate measured checker strength once (3 in 4) | Mutate last run Oct 11 | `blockcov` fuzzer: 7 real bugs (Oct 12); `ecb95b86` Nov 1 |
| Static sweeps (`check_call_args`, `check_live_regs`, `check_return_flags`, `check_shift_carry`, `check_signedness`, `abi/preserves.py`, `abi/leftovers.py`) | **Keep: best yield per cost** | Cross-check C against asm statically, independent of routes | Seconds; Python | `71b9b3a1` (Dec 6, 51 preservation violations, 125 bad leftover reads); `c249ed7c` (Dec 3, table index bug); `ecb95b86`, `11915f65`, `85e48859` (Oct 30 - Nov 1). These are the only methods still finding bugs in readable code |
| Symbol database (`symbols/db`, `symdb.py`) | **Change** | Each symbol's meaning with evidence and a repro command | 9,215 YAML files, 112 MB `symbols/`; 25-name batches; golden re-record after each rename | The first Claude+intervene batch (46, `951a7e62`) named 25 of 25. Quality is the issue: 83% of a self-checked sample doubtful. Cap `probable` as hints; require runtime evidence for `confirmed` only |
| tools/wf workflows (Burr graphs, 38,941 lines in 121 files) | **Change** | Reproducible orchestration with run tracking | 39k lines of Python is a program larger than the product's convertible core; several of the 19 graphs (farm, farm-batch, convert, drafts, facts, investigate*, vidsync-*) depend on outside APIs or the video sync | Workflow bugs fixed in Dec: `609f2fb9` (three discover faults), `6f9a9fd0`. Keep verify, record, discover, scenario, intervene; archive the rest |
| Model "farm" (`tools/convert`, `tools/sig`, `tools/llm.py`) | **Drop** (archive) | Nothing per se: its output was checked by the other methods | 2,961 functions, but 1 in 7 wrong, 56 taken out; 8 months of PROCESS prose; outside APIs not allowed now | Stopped Oct 20 (`git log -1 --format=%ad --date=short -- tools/convert` = 2026-10-15). Its failure-mode list (`docs/workflows/EFFICIENCY.md`) is worth keeping as lessons |
| vidsync (`tools/vidsync`, 148 files, 9.6k lines Python) | **Drop** now | Rebuilt the 1.85M-frame beastsp route from a speedrun video | Biggest side project in the repo; two compute PCs | Last commit Oct 23. Its output is in tools/traces; the tooling is not needed to run the suite |
| Flash cart (`tools/flashcart`, PROCESS section 8) | **Drop** or archive | Nothing in the test chain | Paused Oct 10 | None |

### 3.1 Notes on the evidence

- "Lockstep proves identical on routes" is true but narrow: Dec 6's 51 register-preservation violations were real
  (found by a static check, `tools/abi/preserves.py`), yet the suite stayed green before and after. The suite
  is a smoke test for visual state on executed paths. It is not a proof of conversion correctness.
- The README says "plays identically to the original on all 16 recorded gameplay routes". True, but the test set is
  the thing that selects which functions get proven; see 1.3.
- 31 commits carry `--no-verify` (`git log --format=%B | grep -ci no-verify`), 15 of them on Dec 3. The gate is
  being bypassed regularly (`c249ed7c` says "not yet built or lockstep-tested; --no-verify").

### 3.2 Recommended method (what to do with the Claude budget)

1. Make the typed-C convention real: a generator for `abi_NAME` adapters, then use Claude subagents to retype the
   479 queue rows first, then the 1,883 register-form bodies, executed ones first.
2. After every batch run the static sweeps (seconds) before the 10-minute suite.
3. For each conversion keep one Claude reviewer reading the C against the assembly (the review found 1 in 7 errors
   when done in Oct; no automated check replaces it).
4. Stop the scenario waves and route-section work unless a function you want typed has no coverage.
5. Report status as: typed / register-form / lifted, by bytes and by executed-ness.

---

## 4. Structure

### 4.1 What is in the root (`ls`)

| Entry | Status | Evidence |
|---|---|---|
| `bn6f/` | Used, essential | `.gitmodules`; 998 commits on `recomp-fixes` |
| `cport/` (931 MB with builds) | Used | Product; `cport/src/game` 73 files, 159k lines |
| `tools/` | Used but oversized | 88k lines of Python, 85 files at the top level (`git ls-files tools \| grep -cE '^tools/[^/]+$'`) |
| `symbols/` | Used | 9,215 yaml, `tools/symdb.py` |
| `docs/` | Partly stale | below |
| `roms/`, `saves/`, `toolchain/`, `generated_bios/`, `recomp_cache/` | Local, ignored | `git check-ignore -v` |
| `gbarecomp/` (80 MB), `recomp-ui/` (16 MB), `generated/` (309 MB), `recomp_coverage_BR6E.json`, `profile.txt`, `wf` stub dir | **Dead**: PC port dropped (memory: "gbarecomp not wanted"), 3 and 2 commits, last Oct 10; ignored but still present | `git log -1 --format=%ad --date=short -- gbarecomp` (2026-10-10); `git ls-files gbarecomp recomp-ui generated \| wc -l` (0) |
| `build*` directories (12) | Build dumps: build-snapshots 96 GB, build-wf-runs 22 GB, build 3.7 GB, build-checkpoints 168 MB | `du -sh build*`; all ignored by `build-*/` |
| `build.sh`, `build.bat`, `Makefile`, `wf` | Used | README; `Makefile` only does `check` and `hooks` |

### 4.2 Stale or dead (evidence: last commit, references)

`for f in $(git ls-files tools | grep -E '^tools/[^/]+$'); do ...` (last commit date and number of other files that
mention the basename) finds 11 root-level tools with 0 references and no change since Oct 7-12:
`bn6f_audit.py fix_func_ends.py fix_ptr_tables.py fix_rfu_blob.py label_data.py ramdiff.py gtsweep.sh play.sh
profcmp.sh rawdis.sh take_out.py` (`git log -1 --format=%ad --date=short -- tools/take_out.py` etc.).

Whole subtrees not touched since mid-October (`git log -1 --format=%ad --date=short -- PATH`):
`tools/flashcart` 10-10, `tools/convert` 10-15, `tools/sig` 10-21, `tools/vidsync` 10-23, `tools/sym` 12-03 (one
file), `docs/orchestration.html` 10-10, `docs/vidsync` 10-23, `docs/handoff_report.md` 10-29.

Stale docs: `docs/PROCESS.md` (842 lines, mixes five jobs):
- Section 1 says "Git: Local only. Never push" (`sed -n 47p`); user preference is public GitHub with pushes at milestones.
- Section 1 "Conversion split" still orders outside models to write all code; policy is Claude-only.
- Section 5 says "46 functions in cport/src/game" (`sed -n 682p`); true count 3,349.
- Section 8 flash cart, section 9 the self-scheduled loop from Oct 8.
- "Two ports share this repository: PC port (gbarecomp)" (`sed -n 36,42p`).
- Table row says `verify` runs "the 16 short routes", while the suite runs 123.
`docs/C_CALLING_CONVENTION.md` status line is from 2026-10-09. `README.md` status is October 2026.
Very long table cells (single lines over 1,500 characters, `awk 'length>1500' docs/PROCESS.md | wc -l`) are unreadable.

`tools/traces` holds 397 tracked files (34 MB) mixing recordings, python tools, scenario TOMLs and coverage edges.
`tools/convert/accepted|rejected|log` are 37 MB of ignored model output.

### 4.3 Proposed layout

```
README.md                  # status auto-generated from one script (tools/status.py)
bn6f/                      # submodule, unchanged
cport/                     # lifter output + readable code + host harness (unchanged)
  src/game/  -> split typed/ (real C) vs regform/ (Next bodies), so progress is a folder count
verify/                    # difftest cfg, oracle, lockstep.sh, suite.sh, sweeps (check_*.py, abi/)
traces/                    # recordings (.trace .poke .sav .fix), routes.tsv, scenarios/, coverage edges; data only
symbols/                   # unchanged
tools/lifter/ tools/wf/ (verify, record, discover, scenario, intervene only)
docs/ PROCESS.md split: DECISIONS.md, VERIFICATION.md (what each check proves), LESSONS.md; reviews/ dated
attic/ (or a tag + branch `archive/oct-2026`): convert/ sig/ vidsync/ flashcart/ gbarecomp/ recomp-ui/ the 11 dead scripts
.local/ (ignored): all build* directories and caches, under one parent, with a cleaner cron
```

Immediately: tag `archive-2026-10` on the current tree, then `git rm` the attic items; the tag keeps them.

---

## 5. What the questions miss

1. **The progress metric is misleading.** README and PROCESS count `Next NAME(void)` as readable. A reader opening
   `cport/src/game/object.c` sees `R1`, `GUEST_CALL`, `RETURN_TO_CALLER()` (`sed -n 14,25p cport/src/game/object.c`).
   Count typed vs register-form and report both, by bytes and by executed-ness.
2. **Tests can only hold what was recorded.** The user's own gameplay recordings and one speedrun video are the
   test oracle. A part of the game the player never entered is never tested. The "proven exclusions" lists (link
   cable, Gregar-only) are reasoned by hand (`wc -l symbols/coverage-exclude.tsv` = 1,645 functions excluded from
   the target). Check those exclusions with a second reader; a wrong exclusion silently shrinks the goal.
3. **Gate bypass.** 31 `--no-verify` commits; lint baseline raised with `GATE_ALLOW_LINT_UP` (71b9b3a1).
4. **Reproducibility.** The suite needs the user's BIOS dump, libmgba, a 16-core spare box at 10.67.1.167 and 96 GB
   of snapshots; a second developer or a future session cannot run it. A short `make smoke` (3 routes, 5 min) and a
   documented minimal-disk mode are missing (`grep -n "Makefile" -n Makefile` shows only `check` and `hooks`).
5. **Speed goal conflicts.** The port runs at 90-99% of the original (README). Typed C could be
   faster, but nothing measures it at function level; the stated "could run faster" goal has no work behind it.
   Also the register-emulation layer is the reason it is slower. Pick one: bit-identical or faster.
6. **Single point of knowledge.** PROCESS.md is the only index; there is no list of what a new Claude session must
   not do (kill by pattern, push, outside APIs). CLAUDE.md in the repo is absent (`ls CLAUDE.md` fails); the rules
   live in the user's home config and memory only.
7. **Legal surface.** The repo is public and ships `symbols/db` and bn6f comments derived from the game; README states
   no ROM/BIOS inside. `git ls-files | grep -iE "\.(gba|sav|bin)$"` should be re-checked before each push; tools/traces
   holds `.sav` files (`git ls-files tools/traces | grep -c "\.sav$"`).
8. **A cheap win:** a Claude-run sweep of "never-run readable code against assembly" returned the highest bug yield
   per token in November and December (uncovered-oracle round, then the call-args/preserves sweeps). Run the
   same style on the 1,883 register-form bodies before they are retyped; each typing pass is also a review.

## What I did not check

I did not run builds, emulators or the suite, so "0 failures" and timings are quoted from commits and PROCESS.md.
The 4,344-function execution figure comes from the 40 maps on this checkout (the spare holds more); it is a lower bound.
The typed share (1,470) comes from `tools/abi/lint.py`'s own adapter definition (at most 8 statements, calls a typed
function); my own heuristic (short Next bodies without GUEST_CALL) gave 1,478, consistent.
