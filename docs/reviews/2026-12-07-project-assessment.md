# Project assessment (2026-12-07)

Where the port stands, whether it can reach its goal, which methods earn their cost, and how the repo
is laid out. Written for the user to approve the plan at the end; this pass changed no code, deleted
nothing and changed no method. Every number has the command that produced it; run them from the repo
root. `S` below means `tools/project_stats.py --suite-spare hw-warm` (new in this pass, about 10 s).

Evidence files next to this one:
- `2026-12-07-inventory.tsv`: every top-level entry, every entry in tools/ and every doc, with its
  status, git tracking, last commit and referencing files (215 rows);
- `2026-12-07-second-opinion.md`: the independent review of §5, unedited;
- `2026-12-07-claude-pilot/`: the Claude conversion pilot of §2.2, with its candidates, test reports
  and rerun scripts. `cd` there and run
  `DIFFTEST=../../../cport/build-wf-host/difftest python3 runtest.py ply_goto ply_goto/attempt2.c`;
  it prints PASS, and attempt1.c prints FAIL.

## Verdicts in short

1. **Progress:** 3,347 of 13,691 functions (24.4%) are readable, but only 1,470 of those are typed C.
   The other 1,883 are register-form bodies that still use R0..R12, GUEST_CALL and flags. All of this
   was written by outside models from 10-07 to 10-26; since then the count has not moved (S).
2. **Viability:** at the post-October rate (about 0 functions per week) the port never finishes. With
   Claude only, the measured pilot (§2.2: 9 of 10 functions passed, about 12k tokens each) puts the
   executed code at 8 to 24 weeks of half the weekly quota, and the whole port at 12 to 36. The
   verdict is **change method and narrow the goal**: finish typed C for the executed code subsystem by
   subsystem, and accept named lifted C for code no route can test.
3. **Methods:** keep the lifter, difftest, lockstep and suite, the static sweeps and the symbol DB.
   Change scenarios, coverage, the CPU oracle and tools/wf. Drop (archive) the outside-model farm.
   Freeze route sections and early handoff now that the suite takes 573 s.
4. **Structure:** of 215 entries, 112 are used, 61 stale and 42 dead. Untracked build output takes 122 GiB.
   96 GiB of that is build-snapshots, which the conversion test reads, and 22 GiB is old workflow runs.
   Dead items include the PC port's leftovers, 12 one-off scripts and the farm workflows' docs.
5. **Second opinion:** it agrees on the verdicts. It found that the typed share is the honest measure; I
   had missed that. It underestimates coverage (it had 40 of the 119 maps), so its narrowed goal is too
   small.

## 1. Progress

All from `S` unless another command is given.

| Measure | Value |
|---|---|
| Lifted functions (lifter headers in cport/src/lifted) | 13,691 |
| Readable (`Next NAME(void) {` override in cport/src/game) | 3,347 (24.4%) |
| ... of which a thin adapter over typed C (`python3 tools/abi/lint.py 2>&1 >/dev/null`) | 1,470 (10.7% of all) |
| ... of which a register-form body | 1,883 |
| Typed C functions in cport/src/game, adapters' targets and helpers | 6,071 |
| bn6f function labels | 13,430 |
| ... named | 5,663 |
| ... named with an address suffix (`sound_dispatchSoundRequest_8000642`) | 3,241 |
| ... placeholder (`sub_8001234`, `sound_80006A2`, `*Unk*_ADDR`) | 4,526 (33.7%) |
| symbols/db entries (`grep -h "^status:" symbols/db/*.yaml \| sort \| uniq -c`: 3,046 confirmed, 5,820 probable, 348 hypothesis) | 9,214 |
| Lifted functions some route executes (119 maps from the build box) | 9,788 (71.5%) |
| ... readable among them | 3,318 (1,466 adapters, 1,852 register bodies) |
| ... not readable | 6,470 (746 KB of code; 106 over 400 bytes) |
| Battle-object and menu functions no route runs (`tools/coverage.py target --spare`) | 724, plus 1,642 excluded as unreachable |
| Suite routes (tools/traces/routes.tsv) | 123 (16 long, 95 start from a section) |
| Last full suite (check/hw-warm, port 0dd5e558 from master 19d40330, `-j 14`) | 573 s wall, 0 failed |

Small mismatches between the counters:
- lint counts 3,353 `Next` functions (1,470 + 1,883), because it also counts `Next` helpers that
  aren't overrides.
- The bn6f label count (13,430) is 261 below the lifted count. The label parser skips starts it
  can't pair with a label.
Neither changes a conclusion.

The byte split of the uncovered and unconverted code comes from a one-off computation over
`funcindex.unit_ranges` and the maps. Its result: executed but not readable 746 KB, neither 326 KB,
total 1,387 KB.

### History (`tools/project_stats.py --weekly`)

| Before | Readable | Named | Named+addr | Placeholder | symbols/db |
|---|---|---|---|---|---|
| 10-08 | 3 | 947 | 1,032 | 11,487 | 0 |
| 10-12 | 2,277 | 946 | 2,099 | 10,401 | 2,346 |
| 10-19 | 2,566 | 1,213 | 2,929 | 9,299 | 5,167 |
| 10-26 | 3,349 | 5,662 | 3,192 | 4,575 | 9,134 |
| 11-02 to 11-30 | 3,349 | 5,662 | 3,192 | 4,576 | 9,134 |
| 12-08 (today) | 3,349 | 5,663 | 3,241 | 4,526 | 9,214 |

Per month (without `--weekly`):
- October: readable went from 3 to 3,349, and 6,911 functions left placeholder status.
- November: nothing changed.
- December: no new readable functions, and 50 functions left placeholder status (discovery batches
  45 and 46).

The readable column counts every override (3,349), including the 2 that have no lifted function. Commits per month:
`git log --format=%cs | cut -c1-7 | sort | uniq -c` gives 1,162, 16 and 77.

**Reading:** all conversion and most naming happened in three weeks of outside-model farming. Since
10-26 the work has gone into verification: beastsp end to end, sweeps, the 123-route suite, scenarios,
sections and early handoff. That work made the checks faster and stronger, but it converted nothing.

## 2. Viability

### 2.1 What is left

| Work | Functions | Source |
|---|---|---|
| Executed, not readable | 6,470 | §1 |
| Never executed, not readable | 3,874 | 13,691 - 3,347 - 6,470 |
| Register-form bodies to type | 1,883 (1,852 executed) | lint |
| Retype queue rows | 478 | `grep -cv "^#\|^function" tools/abi/retype_queue.tsv` |

### 2.2 Claude cost per function (measured)

No Claude conversion had been measured before. Earlier conversions all used outside models, and
their token counts don't carry over. A Sonnet subagent acted as the model:
- It picked 10 unconverted functions with captured calls: 3 of at most 10 lifted lines, 4 of 11-30
  and 3 of 31-60. Seven of them had been rejected by the farm before.
- It built the farm's own prompt (farm.SYSTEM and the template) and wrote candidates from that alone.
- It ran farm.py's acceptance test, with one repair allowed.
- It installed nothing.

The full table and the rerun commands are in `2026-12-07-claude-pilot/README.md`, summarized here.

| Measure | Value |
|---|---|
| Passed | 9 of 10: 3/3 at 10 lines or fewer, 3/4 at 11-30, 3/3 at 31-60. One needed the repair. |
| The one failure | Harness, not the candidate: all 40 captured calls were out of domain, so nothing was compared |
| Weak passes | 2. One had all random trials out of domain and a GUEST_CALL helper; one had a single captured call. |
| Prompt and reply text | 87,239 characters in, 7,622 out, over 11 attempts (about 22k and 2k tokens) |
| Subagent tokens, as the harness reports them | 124,133 for the whole pilot. About a quarter of the session went to harness setup. |
| Per function | about 12k tokens with setup, about 9k without |
| Quota (`tools/claude_usage.sh` before and after this pass's 3 subagents, 326k subagent tokens in all) | 5-hour meter 3% -> 6%, weekly 53% -> 54% |

Harness problems the pilot hit; these feed plan step 1:
- `cport/build-host/difftest` is from 10-10 and lacks newer functions. `cport/build-wf-host/difftest`
  (12-06) works.
- No single call builds the prompt. `wf models.first_prompt` needs the wf package, so the pilot rebuilt
  it in 10 lines.
- The assembly in the prompt includes trailing data tables. A function that tail-jumps into shared
  code shows only its own stub.
- When every captured call is out of domain, the test fails with no way forward.

Limits:
- 10 functions, all of 60 lines or fewer, so the cost is a lower bound for big functions.
- The weekly meter moves in whole points, so one point of it is somewhere between about 0.3M and
  1M tokens.

### 2.3 Rate and finish date

- **Observed rate since 10-26:** 0 readable functions per week. That is not a plan.
- **October farm rate:** about 140 per day. That came from cheap outside models on small functions,
  and about 1 in 7 later proved wrong (`grep -n "1 in 7" docs/PROCESS.md`). Outside APIs are not
  allowed since 12-03.
- **Claude only:**
  - The executed work is 6,470 new functions plus 1,852 retypes: about 8,300 functions.
  - At the pilot's 12k tokens each, that's about 100M tokens. Double it for big functions, repairs and
    one independent review per batch: about 200M.
  - At 0.3M to 1M tokens per weekly point, that is 200 to 670 points. With half the weekly quota (about
    40 points under the 80% cap) going to conversion, that's 5 to 17 weeks. Allowing for the pilot's
    small sample, call it **8 to 24 weeks**.
  - The whole port adds 3,874 functions no route runs and 31 unexecuted retypes: **12 to 36 weeks**.
  - The real rate is unknown until a Claude batch runs end to end. Plan step 1 measures it with
    `tools/claude_usage.sh` before and after a 30-function batch.

### 2.4 Top 5 blockers

1. **No conversion path runs on Claude.** Every conversion workflow (wf farm, convert, the subsystem
   farm) calls outside models through `tools/llm.py` (`git grep -l "llm" -- tools/wf/wf | wc -l`), and
   none has been pointed at Claude subagents. Until one exists, the rate stays at zero.
2. **Half of "readable" is register-level.** 1,883 bodies still emulate the CPU (lint above). The goal
   says readable typed C, so these count as unfinished work. The adapter generator that the calling
   convention plans (`sed -n 3,5p docs/C_CALLING_CONVENTION.md`) does not exist yet.
3. **About 3,900 unconverted functions have no route that runs them.** For those, only difftest and the
   oracle on synthetic inputs check a conversion, and these miss pointer-heavy code ("out of domain",
   `grep -n "out of domain" docs/PROCESS.md`). Scenarios close the gap slowly: waves 2 to 5 took the
   target from 1,103 to 724 over 12-05 and 12-06, and there are 91 scenario files in all
   (`ls tools/traces/scenarios/*.toml | wc -l`; `git log --grep="never-run target functions" --format="%cs %s"`).
4. **Passing checks still hides bugs.** 71b9b3a1 (12-06) fixed 51 register-preservation violations and
   c249ed7c (12-03) a table-index bug, while every route kept passing. The October mutation survey
   estimated that the checks catch about 3 in 4 injected bugs (`sed -n 5,12p docs/reviews/2026-10-11-mutation-survey.md`).
5. **Big functions.** The unconverted executed code has a median of 50 bytes, but 106 functions over
   400 bytes hold a large share of it. Those are the dispatchers, AI and script engines, and every cheap
   model gave up on that size band (benchmark: `sed -n 377,388p docs/reviews/2026-10-10-benchmark.md`).

### 2.5 Verdict: change method, narrow the goal

- **Change method:** build one Claude conversion path, the convert workflow with Claude subagents in
  place of `tools/llm.py`, and spend the quota on typing executed code subsystem by subsystem. Each
  batch runs the static sweeps (seconds), then the suite (10 min).
- **Narrow the goal:** "typed C for every function a route or scenario executes; named lifted C for
  the rest, with the reason it can't be tested". That covers 76% of the code bytes and is the part the
  checks can prove.
- **Not "continue as is":** the current loop (more scenarios, more route tooling) improves the checks
  but converts nothing.

## 3. Methods

"Last real catch" means a bug in the port or the game code that the method found. A harness bug
doesn't count.

| Method | Grade | Proves | Costs | Last real catch |
|---|---|---|---|---|
| Lifter (`tools/lifter`) | Keep, frozen | Exact C for every function; golden manifest per bn6f commit | Re-record golden after renames; last code change 10-11 (`git log -1 --format=%cs -- tools/lifter/lift.py`) | 5735a015 (10-12, restored-register inputs) |
| Difftest (`cport/build-host/difftest`) | Keep | Readable equals lifted on captured and random calls: memory, registers, return target | Seconds per function; blind to pointer-heavy code on random inputs; the binary is from 10-10 | ecb95b86 (11-01, 3 bugs on paths no route runs, with the oracle) |
| CPU oracle (`tools/oracle.py`) | Change: on demand, not a gate | Readable equals the original on sampled states | Triage of artifact classes (`tools/oracle_triage.md`) | c249ed7c (12-03, the choose_ai_attack index) and ecb95b86 (11-01) |
| Lockstep and suite (`tools/lockstep.sh`, `tools/suite.sh`) | Keep | Palette, VRAM and OAM identical at every checkpoint on 123 routes (not sound, not RAM) | 573 s on the spare at `-j 14`; needs the user's recordings | c20d9d18 (10-30, beast AI read the wrong navi's stat) |
| Route sections and early handoff | Keep, frozen | Same as lockstep, from cold boot plus the original's state | The work of 12-03 to 12-07 (594c47e6 to 73ac33dc) | None in the port; it found harness bugs (eea0df65: libmgba struct size) |
| Scenarios (`wf scenario`, tools/traces/scenarios) | Change: only for code a conversion batch needs | Puts never-run functions under lockstep | 91 scenario files, plus the hand-proven exclusions (1,642 in `symbols/coverage-exclude.tsv`), for 1,103 -> 724 | None found (`git log --grep=scenario --format=%s \| grep -ci "port bug"` = 0) |
| Coverage (`tools/coverage.py`, blockcov) | Keep; mutate only on typed code | Which functions and blocks no check runs | Maps need a full route run on the spare | uncovered-oracle round with blockcov inputs: ecb95b86 (11-01, 3 bugs) |
| Static sweeps (`check_*.py`, `tools/abi/preserves.py`, `leftovers.py`) | Keep: best yield per cost | C against the assembly, independent of routes | Seconds | 71b9b3a1 (12-06, 51 violations), 11915f65 (11-01, 3 call-argument bugs) |
| Symbol DB (`symbols/db`, `tools/symdb.py`) | Change: treat probable as hints | Each name's evidence and repro | 9,214 YAML files; golden re-record per rename batch | Not a bug catcher. Quality: a self-checked audit judged 82.6% of a 288-name sample doubtful (`sed -n 12,20p docs/reviews/2026-10-21-minimax-name-audit.md`) |
| tools/wf workflows | Change: keep verify, record, discover, scenario, intervene; archive the outside-model graphs | Repeatable runs with state in the Burr UI | 112 Python files (`git ls-files tools/wf \| grep -c "\.py$"`) | Workflow bugs only (609f2fb9, 12-05) |
| Model farm (`tools/convert`, `tools/sig`, `tools/llm.py`) | Drop (archive) | Nothing by itself; other checks verified its output | Outside APIs not allowed since 12-03; about 1 in 7 of 444 reviewed farm functions differed on untested paths, and 56 were taken out (`sed -n 784,789p docs/PROCESS.md`) | Its last conversion commit: 10-20 |

Not in the list but worth naming:
- **The commit gate is bypassed often:** 31 commits carry `--no-verify`, 15 of them on 12-03
  (`git log --format=%B%x00 | tr '\0' '\n' | grep -ci no-verify`).
- **vidsync and the flash cart are paused:** last commits 10-23 and 10-10. Their output (beastsp, the
  cart probe) is kept; their tooling isn't needed for any check.

## 4. Structure

Full table: `2026-12-07-inventory.tsv`. Its status column is a judgment from two facts per row:
the last commit (`git log -1 --format=%cs -- PATH`) and what references it
(`git grep -lF NAME -- . ':!bn6f' ':!PATH'`). Two rows the inventory agent got wrong were corrected by
hand:
- `build.bat` is used: it is README's Windows build.
- README is stale because of its October status, not because it mentions the PC port.
- build-snapshots is used: it holds the captured calls that farm.test and the difftest read
  (`grep -n SNAPSHOTS tools/wf/wf/repo.py`). The pilot found this.

| Kind | Used | Stale | Dead |
|---|---|---|---|
| Top level (42) | 24 | 6 | 12 |
| tools/ (101) | 69 | 19 | 13 |
| docs (72) | 19 | 36 | 17 |

### Dead or stale, grouped

1. **PC port leftovers, dead:** gbarecomp (80 MB), generated (309 MB), generated_bios, recomp-ui,
   recomp_cache, recomp_coverage_BR6E.json, build-gbarecomp. All are ignored, all last changed 10-07.
2. **Build output:**
   - build-snapshots (96 GiB, 10-15) is in use; see above.
   - Stale: build-wf-runs (22 GiB), build-abi, build-blockcov and build-checkpoints.
   - cport has 15 build directories of its own (`du -sh cport/build*`).
3. **One-off scripts, dead:** in tools/, bn6f_audit.py, fix_func_ends.py, fix_ptr_tables.py,
   fix_rfu_blob.py, label_data.py, lineprof.py, play.sh, profcmp.sh, ramdiff.py, rawdis.sh, take_out.py
   and gtsweep.sh. Nothing references them, and the last change was 10-07 to 10-12.
4. **The outside-model pipeline, stale:** tools/convert (150 MB with logs), tools/sig, tools/llm.py,
   the farm, farm-batch, queue, drafts and convert workflow docs, and the early-handoff scripts that
   lockstep.sh replaced (pre_handoff.sh, pre_handoff_diff.py, handoff_summary.py, dump_in_section.sh,
   ramdump.sh, with docs/handoff_report.md).
5. **Stale docs:**
   - README's status paragraph is from October: 1,435 readable, 16 routes.
   - In PROCESS.md, §1 still says "Never push" and "Outside models write all the code".
   - §5 says 46 readable functions.
   - §8 (flash cart) and §9 (the October loop) describe stopped work.
   - The workflows table says verify runs "the 16 short routes".
   - The dated reviews in docs/reviews are history, not dead. They need an index, not deletion.

### Proposed layout

```
README.md            status line generated by tools/project_stats.py
bn6f/                submodule, unchanged
cport/               lifter output, readable code, host harness; builds under build/ (one parent)
symbols/             unchanged
tools/
  lifter/ abi/ wf/   as now, wf without the outside-model graphs
  verify/            lockstep.sh, suite.sh, oracle.py, coverage.py, check_*.py, handoff_location_test.sh
  traces/            data only: recordings, routes.tsv, scenarios/; its Python tools move to tools/verify or tools/routes
  (top level)        build and shared helpers only (common.sh, paths.env, gate.py, project_stats.py, symdb.py ...)
docs/
  PROCESS.md         decisions, verification, lessons (sections 1-7), current
  reviews/README.md  an index of the dated reviews
build/               every build-* directory, one parent, ignored, with a size limit
archive tag          `archive-2026-12` on today's master keeps everything removed from the tree
```

## 5. Second opinion

A fresh Sonnet subagent got the repo and these questions, without my numbers or conclusions. Its
report is `2026-12-07-second-opinion.md`.

**Agrees with this report:**
1. The verdict: narrow the goal and change the method, not "continue as is".
2. Conversion stopped on 10-26, and all of it came from outside models.
3. Keep the lifter, difftest, lockstep, the sweeps and the symbol DB; drop the farm; freeze sections and
   early handoff; scenarios only on demand.
4. The static sweeps give the best yield per cost, and the suite passing does not prove a conversion.
5. Structure: the same dead groups, the 96 GiB snapshot folder, and stale README and PROCESS sections.

**Where it found what I missed, now in this report:**
- The typed share is the honest progress measure: 1,470 thin adapters against 1,883 register-form bodies
  (`tools/abi/lint.py`). My first heuristic, body length plus register hits, had put the register-form
  count at about 90. project_stats.py now prints lint's split.
- 27 `.sav` files are tracked and pushed (`git ls-files | grep -c "\.sav$"`; added 10-08 to 10-12 with
  the routes). They break the rule "never commit .sav files". Removing them from history is a user
  decision (plan step 2).
- There is no CLAUDE.md in the repo, so the working rules live only in the user's home config.

**Where I disagree:**
- **Coverage.** It counted 40 local maps and concluded that about 68% of functions run on no route. With
  the 119 maps from the build box, 71.5% of functions run (S). So the narrowed goal is 9,788 functions,
  6,470 of them unconverted, not "about 4.5 to 5k". Narrowing still removes 3,874 functions and 326 KB.
- **"The 16 min goal is not met."** It quoted an older PROCESS.md line. The goal was met: 573 s at
  `-j 14` (check/hw-warm).
- **Claude cost.** It estimated 20k to 60k tokens per function, 200M to 600M in all, with no measurement.
  §2.2 measures it.
- **Cost of the snapshots.** It counts build-snapshots among the build dumps. The conversion test
  needs it.
- **Drop vidsync now.** I'd archive it with the farm, since it is the only way to rebuild beastsp from
  the video. But that's step 6 of the plan, not urgent.

## 6. Plan for approval (ranked)

1. **Build a Claude conversion path.** The convert workflow gets Claude subagents in place of
   `tools/llm.py`, with farm.py's test unchanged. Pilot it on one executed subsystem of about 30
   functions, gated by the sweeps and the suite. (About half a day.)
2. **Decide on the 27 tracked `.sav` files.** Either keep them (the rule then gets an exception for
   route saves) or remove them from the tree and history. Rewriting history needs a force push.
3. **Retype the executed register-form bodies (1,852) before converting new code.** Start with the
   478-row retype queue. This also reviews them, which the sweeps say is where bugs hide.
4. **Report progress as typed, register-form and lifted, by bytes and by executed-ness.** Use
   project_stats.py in the README status line and in PROCESS.md State.
5. **Fix the stale docs:** PROCESS.md §1 (push policy, Claude only), §5, §8 and §9, the workflows table,
   and the README status. Add a repo CLAUDE.md with the working rules that apply to any session.
6. **Archive in one tagged commit (`archive-2026-12`):** the PC port leftovers, the 12 dead scripts,
   tools/convert, tools/sig, tools/llm.py, the outside-model workflow graphs and docs, the replaced
   early-handoff scripts, vidsync and flashcart.
7. **Free the disk:** delete the old build-wf-runs (22 GiB) and the stale build folders after checking
   that nothing reads them. Keep build-snapshots, which the test needs, but find out whether it can be
   recaptured smaller. Move all build directories under one ignored parent.
8. **Make the gate hard to bypass:** count `--no-verify` commits in project_stats.py and add a reason
   line to the commit template when it is used.
9. **Tidy the layout:** tools/verify for the check scripts, data only in tools/traces, and an index for
   docs/reviews.
10. **Freeze the checks:** no new route or scenario tooling unless a conversion batch needs coverage it
    lacks.
11. **Run the unrun code in the real game** (added 2026-12-23, approved by the user; starts after 2026-12-29).
    2,292 of 12,440 live functions (no dead code, no wireless) are entered by no route or session
    (`tools/scheduler.py executed()` against `north_star.dead_code()` and `out_of_scope()`). Generated calls test
    2,257 of them alone, but only a running game shows timing, interrupt and wrong-memory bugs. Pilot on 50
    functions that are reached only through a table (2,022 of the 2,292): scenarios that set the chip, enemy, command
    number or story flag, each with its reason. Measure how many are entered and the time per function, then scale
    or stop. Link cable code (about 335 by name) comes last. This lifts step 10 for this work only, and goes before
    the final cleanup (adapters, folders, explicit state) and the speed work, which touch almost every function.
    Round 3 (2026-12-31, 284k tokens): 199 more functions run, by battle objects, menu sprites and overworld sprites written
    into free slots (`tools/object_scenarios.py`; routes `scn_u3_objects`, `scn_u3_menu`, `scn_u3_ghost`); 1,457 live functions
    are left, 613 of them link and wireless. Two more scenarios set attack steps (`scn_u3_actors`, `scn_u3_cross`): they found a
    bug of the original (`docs/ORIGINAL_BUGS.md`, 1) and three made-up steps that load a palette through an invalid pointer.
12. **Shared named enums** (added 2026-12-26, approved by the user; starts after 2026-12-29). Each function is
    rewritten alone, so each names its constants in its own enum: 4,657 anonymous enums against 6 named ones on
    2026-12-26 (`git grep -hE '^enum \{' cport/src/game | wc -l`). Two functions can give one value two names, and
    nothing links them. Group the constants by the struct field they are compared with or stored in (object states,
    phases, panel flags), give each group one named enum in a shared header, with evidence for each name as for any
    symbol, and replace the local ones. Values only one function uses stay local. The proof is the same machine code
    before and after. Pilot: the `BattleObject` state and phase fields; then scale or stop. The north star does not
    measure this.
    **Done 2026-12-31.** `cport/include/battle_object_enums.h` has six shared enums, with the evidence for each name
    (`python3 tools/shared_enums.py evidence`):
    - `BattleObject.CurState`, `PhaseInitialized` = 4 and `CurAnimCopy` = 0xFF: the pilot (commit f6b045350).
    - `AIAttackVars.StepInitialized` = 4. bn6f calls it AttackElement, but the original tests it for zero in 679 of 687
      loads and stores 4 in 626 places. It says that an attack step has done its setup. `HitElement` is the step itself,
      an offset into the attack's handler table, so the C calls the two `StepInitialized` and `AttackStep`
      (`C_NAMES` in `tools/abi/gen_structs.py`; `symbols/db/oAIAttackVars_AttackElement.yaml`). bn6f is not renamed yet.
    - `BattleState.SubPhaseInitFlag` = 4: tested for zero in all 42 loads.
    - `BattleObject.Flags` and `ObjectHeader.Flags`: five of bn6f's `OBJECT_FLAG_*` bits. The loops over all objects read them.
      Bits 0x20, 0x40 and 0x80 are left out: bn6f calls them UNK (0x20 is set by object_reservePanel).

    Not done, and why: the values of `CurAction`, `CurPhase`, `CurAnim` and `AttackStep` are offsets into one object's own
    table or animations of its own sprite, so one name would be wrong for most objects
    (`python3 tools/shared_enums.py report AIAttackVars.AttackStep`). Values 1, 2 and 8 of the three "initialized" bytes
    keep local names, because some functions count steps there. Fields outside battle were not examined.
    The second run gave 819 uses in 756 functions a shared name; `python3 tools/shared_enums.py apply --dry` finds none now.
    The C went from 7,039 to 7,021 anonymous enums, so step 12 makes names agree, it does not make the C much shorter
    (`python3 tools/shared_enums.py count`). The ROM is the same before and after
    (`make -C cport BUILD=DIR && sha1sum DIR/bn6f_lifted.gba`: 4c1556df7fce69c68c2eac63905a973d1043be0c). The gate refuses a
    local name for a shared value (`python3 tools/shared_enums.py check`), and the conversion prompt offers the shared names.
13. **Style formatter and linter** (added 2026-12-26, approved by the user; the first step after 2026-12-29, before
    steps 11 and 12, so that their changes are checked too). Not sooner: a reformat changes the text of almost every
    function, and the stored rewrites are matched by that text. First a `clang-format` style and one commit that
    reformats `cport/src/game`, proven by the same machine code before and after. Then rules for naming, function
    length and unused code in the gate, beside `tools/abi/lint.py` (register-level code) and with a baseline like
    its own, so that only new violations fail. After step 12, also reject a local enum that repeats a shared one.
    On 2026-12-26, 39,119 lines are over 120 characters (`git grep -hE '.{121,}' -- 'cport/src/game/*.c' | wc -l`).
    **Done 2026-12-31.** The layout: `python3 tools/cformat.py check`. The rules: `tools/style_rules.py` (`report`, `apply`, `check`, `--test`),
    in the gate with `tools/style_rules_baseline.tsv`, so only new violations fail. Repaired on 2026-12-31 (`python3 tools/style_rules.py apply`):

    | Rule | Repaired | Left (`report`) |
    |---|---|---|
    | a comment claims a result that the adapter does not set | 559 | 233 |
    | a constant that nothing uses (a complete set of a field's values stays) | 819 | 0 |
    | a comment names a function by an old name | 99 | 1 |
    | a comment says that an address is passed as a number, and it is not | 28 | 0 |
    | "hit element" or "attack element" for the attack step or its flag | 559 | 518 |
    | a constant or type that starts with a small letter | 0 | 42 |
    | a function of more than 128 lines (a warning for new ones) | 0 | 30 |

    The 233 are claims where the original changes the register and the caller analysis says that a caller may read it. They may be
    defects of the code, so the comments stay (`python3 tools/style_rules.py report claim`). No rule for function names and none for locals and
    parameters: they would only make noise (see the docstring). The ROM is the same before and after
    (`make -C cport BUILD=DIR && sha1sum DIR/bn6f_lifted.gba`: 1ae95c6f5e8bcf8891f5d86f3ee188b9c4659a77).

Last updated: 2026-12-31 05:57 EST
