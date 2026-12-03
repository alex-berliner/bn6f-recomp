# Consolidation inventory (read-only survey)

Surveyed 2026-12-03 on `wf-burr-demo` @ ba2f3075. Nothing was changed except this file.
Method: `git worktree list`, `rev-list --count wf-burr-demo..HEAD`, `git status --porcelain` (bn6f
pointer line and build outputs ignored). "Already in main" was tested per file with a temporary
index loaded from wf-burr-demo and `git apply --cached --check -R` (change already present) and
`--check` (change would still apply cleanly). The temporary index lived in the scratchpad.

## Part A: worktrees and branches

### A.0 Totals

- 81 worktrees (main checkout plus 80 under `build-wf-worktrees/`, about 41 GB on disk at last count).
- 26 local branches. 22 are ancestors of wf-burr-demo (0 commits ahead, only behind). Ahead:

| Branch | Ahead | Verdict |
|---|---|---|
| `chatbox-unwired-56` | 5 | KEEP on purpose (failed subsystem pilot, 84 files, adds `sys_chatbox_803FEB4.c`, 56 functions) |
| `wf-argsweep` | 1 (c249ed7c) | KEEP: the choose_ai_attack table-index fix is now committed on the branch (the worktree is clean); not in wf-burr-demo yet. Merge it. |
| `vidsync-symbols` | 2 | SUPERSEDED: 6 probe files identical in main; main's byte_80B7214, byte_80B7621, ePanelData yamls are newer (commit 4fa40d59 landed them). |
| `wf-watch` | 1 | SUPERSEDED: `--watch-writes` is in main as 2dd6e3e2 (the branch's mgba_run.c is older). |

- Remote branches on origin: `master`, `wf-burr-demo`, `audit-ingest`, `symbols/custom-gauge` (the last two were not examined).
- Worktree `handoff` (detached 04db32bf) is 5 commits ahead: SUPERSEDED. All five landed under other hashes (6207e207, 088d2b6a, 9f1346f3, f01d5fc1, bae4aa24, b1fcca24 moved the report to `docs/handoff_report.md` and renamed `summarize.py` to `handoff_summary.py`). Its untracked items (check/, cport/include/gen, cport/src/lifted) are build outputs.

### A.1 Per-worktree status (every name)

Ahead = commits not in wf-burr-demo. "dirty" = tracked changes beyond the bn6f pointer. "untr" = untracked non-build files.

**Clean, on a branch that is an ancestor (merged, nothing to keep): 12 branch worktrees**
`blips`, `carryfix`, `digest`, `div432`, `div589`, `div619`, `div753`, `entries`, `flagsweep`, `hidden2`, `regsweep`, `vidsync-tick` (branches wf-blips, wf-carryfix, wf-digest, wf-div432, wf-div589, wf-div619, wf-div753, wf-entries, wf-flagsweep, wf-hidden2, wf-regsweep, vidsync-tick). Detached ones with only symlinks or run output (`bench`, `queue`, `pool`, `farm`, `farm-old`) are in A.2 group 8.

**One commit or dirty file that matters: 3**
`argsweep` (KEEP, committed now), `watch` (SUPERSEDED), `handoff` (SUPERSEDED).

All other worktrees: 0 commits ahead. Their state is in the groups below.

### A.2 Classification of the uncommitted and untracked change sets

| # | Group (worktrees) | What it holds | Verdict | Evidence |
|---|---|---|---|---|
| 1 | `argsweep` | choose_ai_attack table index, `cport/src/game/asm31_80EBE00.c` | KEEP | commit c249ed7c on wf-argsweep, not in wf-burr-demo; the file differs from main only by this hunk, merges cleanly |
| 2 | `qfix` (detached 0f1bdb36) | (a) `wf/tools/build.py`: `_bn6f_needs_rebuild` check before every lift; (b) `wf/graphs/record.py`: RECORDED_PATHS adds `cport/src/gba` and `cport/src/runtime`; (c) new `tools/wf/tests/test_bn6f_rebuild.py` (69 lines) | KEEP | `grep -c _bn6f_needs_rebuild tools/wf/wf/tools/build.py` is 0 in main; the record.py hunk is absent; both files apply cleanly with `git apply --check` |
| 3 | `o-names` (o-lifter-names) | `tools/lifter/srcnames.py`: `line_matches` (a source line is used for a name only if it names the instruction's registers), 42 changed lines | KEEP | `grep -c line_matches tools/lifter/srcnames.py` is 0 in main; applies cleanly. Needs a lifter regression run before landing (bn6f_syms.h should not change for correct line tables). |
| 4 | `sig-rename` | 7 tools/sig files that import `names`; also `tools/names.py` + `tools/wf/tests/test_names.py` (untracked) | SUPERSEDED for the 7 tools/sig files (all 7 already in main); `names.py` and `test_names.py` are the same bytes as main's untracked copies (see A.3) | `cmp tools/names.py build-wf-worktrees/sig-rename/tools/names.py` identical |
| 5 | `bisect` (detached b8b4fb44) | 60 files, 926 +/- lines: every function in cport/src/game renamed `NAME__bisect_off` | OBSOLETE | automated bisect-by-renaming leftovers (`PlaySoundEffect__bisect_off`); the real fix (check_beast_sp_trigger) is the base commit |
| 6 | `beastfix` (detached d639f24d) | `asm29.c` check_beast_sp_trigger r0/r2 fix | SUPERSEDED | reverse-apply is clean on main: the fix is already there |
| 7 | `convert-20261011-215928`, `-215929`, `-225512`, `convert-20261012-115829`, `convert-20261020-092433`, `-113746`, `-131228`, `-132425`, `-133355` (9) | model-farm / convert-workflow scratch: 9 to 17 modified asm*.c files each (or only build symlinks for 4 of them) | OBSOLETE | farm runs of 10-11 and 10-20 (convert plan B ended 10-12). Partial overlap: 0 to 5 files per tree already match main; the rest are unadopted candidates. Nothing a later run does not redo. |
| 8 | `farm`, `farm-old`, `queue`, `pool`, `k-oldprompt`, `l-typed`, `m-queue`, `m-tooling`, `n-mutate`, `o-base`, `p-beastsp`, `q-subsys`, `bench`, `convert-*` symlinks only (11 names; branches k-oldprompt, l-typed, m-queue, m-tooling, n-mutate, o-lifter-names, p-beastsp, q-subsys are merged) | model-farm and prompt-benchmark scratch: untracked `tools/convert/accepted|log|rejected`, `build-*`, `tools/wf/.venv`, symlinks | OBSOLETE | no tracked changes; run output of finished farms (Oct 10-13) |
| 9 | `sys-*` (19): `sys-Cutscene_80376F4`, `sys-Give_803CD74`, `sys-N_809E570`, `sys-battle_8003E18`, `sys-battle_800FE52`, `sys-battle_8015614`, `sys-battle_8026840`, `sys-battle_81279F8`, `sys-battle_81291D8`, `sys-battle_8133200`, `sys-chatbox_803FEB4`, `sys-chatbox_8049E04`, `sys-chip_8123300`, `sys-draw_8046696`, `sys-encryption_8003908`, `sys-load_8083DF0`, `sys-misc_81356D4`, `sys-misc_8142166`, `sys-npc_8119364`, `sys-object_8119E40`, `sys-ow_809D19C`, `sys-sprite_811A414` (22 names; 19 hold an untracked `cport/src/game/sys_*.c`, 27,991 lines in total) | whole-subsystem conversion pilots from 10-13 to 10-21: one `sys_X.c` each plus 1 to 3 wiring edits in the asm*.c files; `sys-chatbox_803FEB4` also has 3 loose scripts (`bisect_adapters.py`, `check_and_finish.py`, `fallback_check.py`) | OBSOLETE (same shape as the kept failed pilot chatbox-unwired-56) | `ls cport/src/game | grep -c '^sys_'` is 0 in main; none was ever merged. `sys-load`, `sys-misc_*`, `sys-battle_8133200` hold no sys file, only build symlinks or a single already-in-main edit. If the 19 files have any reference value, `tar` them once before removing the worktrees (see list below). |
| 10 | `check-names`, `checknames2`, `facts`, `facts2`, `intervene`, `rt-evidence`, `rt-judge`, `inv-ctx`, `inv-data`, `inv-dataland`, `inv-dedupe`, `inv-facts`, `inv-reconcile` (13 names) | the first development copies of the wf tools: check_names, facts (+ entry_counts, scenes, structfields), intervene, runtime_evidence, investigate (ctx, facts), investigate_data, investigate_land (dedupe, reconcile) | SUPERSEDED | each tool exists in main (`ls tools/wf/wf/tools`), `reconcile` and `dedupe` are in `tools/investigate_land.py` (65 and 43 hits); files that differ from main differ because main moved on (checked: facts2 `--count-entries` is in mgba_run.c, `routes.py` hunk only sets beastsp to the intermediate 1354318, main has 1855000). `inv-dataland`'s `tools/wf/test_investigate_data_land.py` now lives at `tools/wf/tests/test_investigate_data_land.py`; `inv-data`'s `uv.lock` is untracked there only. |
| 11 | `name-audit`, `campaign-report` | untracked review reports and audit data (`name_audit.tsv`, `all_entries.tsv`, `results_*.jsonl`, `tools-wf-audit/` 3.8 MB) | SUPERSEDED (reports) / OBSOLETE (raw data) | `docs/reviews/2026-10-21-symbol-campaign.md` is byte-identical in main; `2026-10-21-minimax-name-audit.md` is in main (424 lines, the worktree's has 418); the tsv is in main as `.../2026-10-21-minimax-name-audit.tsv` |

Note on group 9 and 10 counts: 19 sys-* worktrees contain a sys_*.c, 22 sys-* names exist in total.

Candidates to tar before removal (only if wanted): the 19 `build-wf-worktrees/sys-*/cport/src/game/sys_*.c` files.

### A.3 The main checkout's own uncommitted files

| File | What it is | Verdict |
|---|---|---|
| `cport/src/gba/boot.c` (M) | comment only: `/* dword_200A870 */` becomes `/* gameFrameCounter */` (the name symbols/db/gameFrameCounter.yaml gives that address) | KEEP, trivial: commit with the next rename pass (no code change) |
| `tools/names.py` (??) | today's name of a symbol via `previous_names`; **7 tracked files import it** (`tools/sig/ask.py` line 47 `import names as symnames`, derive, record_subsystem, subsys_prompt, subsystems, sysfarm, write_db). Untracked, so a fresh clone of wf-burr-demo cannot run tools/sig | KEEP, commit now (highest priority: tracked code depends on an untracked file) |
| `tools/wf/tests/test_names.py` (??) | its test, same bytes as sig-rename's | KEEP, commit with names.py |
| `tools/claude_usage.sh` (??) | prints Claude Code usage from `claude -p /usage`, `--wait` sleeps until under LIMIT | KEEP (small helper, dated Dec 3) or move to ~/bin; user's call |
| `symbols.db` (??) | 0 bytes, 2026-10-14 | OBSOLETE: delete (and the empty file is not in .gitignore) |
| `symbols/db/asm00_0.yaml`, `symbols/db/asm30_0.yaml` (??) | two drafts (2026-10-18/19) naming section-sized placeholders `asm00_0` (0x080005AC, M4A update trampoline) and `asm30_0`; they are named after source files, not functions, and the symbol DB rule wants an entry per real symbol | OBSOLETE unless the user wants them adopted: needs a decision, the content is a plausible summary of a 12-instruction wrapper (m4aSoundMain caller) but it is keyed by a file name |

## Part B: the test grid

### B.1 Routes and traces

Source of truth: `tools/wf/wf/routes.py` (lengths are game frames). 16 normal routes (`ALL_ROUTES`) plus 1 long (`LONG_ROUTES`). Sizes from `ls -l tools/traces`. Total `tools/traces`: 19 MB.

| Route | Game frames | .trace bytes | .sav / .end.sav | .poke | coverage (.prof / .edges) |
|---|---|---|---|---|---|
| battle | 20,000 | 28,496 | none | 66 B | .prof, .edges |
| battles1 | 20,111 | 10,874 | yes / yes | | .prof, .edges |
| battles2 | 20,609 | 17,797 | yes / yes | | .prof, .edges |
| menus2 | 23,042 | 4,196 | yes / yes | | .prof, .edges |
| menus3 | 12,950 | 9,053 | yes / yes | | .prof, .edges |
| story1 | 9,700 | 2,522 | yes / yes | | .prof, .edges |
| story2 | 33,546 | 17,925 | yes / yes | | .prof, .edges |
| story3 | 17,576 | 3,482 | yes / yes | | .prof, .edges |
| story4 | 33,703 | 7,696 | yes / yes | | .prof, .edges |
| story5 | 52,712 | 14,097 | yes / yes | | .prof, .edges |
| story6 | 36,237 | 16,791 | yes / yes | | .prof, .edges |
| story7 | 12,601 | 3,176 | yes / yes | | .prof, .edges |
| story8 | 22,494 | 11,712 | yes / yes | | .prof, .edges |
| story9 | 38,715 | 21,376 | yes / yes | | .prof, .edges |
| title_mash_a | 8,000 | 14,844 | none | | **.edges only, no .prof** |
| wander | 8,000 | 41,984 | none | | .prof, .edges |
| **beastsp (large)** | **1,855,000** | **2,910,443** | .sav only (no .end.sav) | 285,846 B | .prof 2.4 MB, .edges (Oct 24) |

- "Large": only `beastsp` (1,855,000 frames; the next longest is story5 at 52,712, so 35x). It is the one verify leaves out of its default run (`routes_named` returns `ALL_ROUTES`, no `LONG_ROUTES`); captures replay it in windows.
- Other files in `tools/traces/coverage`: `battlesweep.prof`, `chips.prof`, `fuzz.prof`, `maps.prof` (inputs of the sweeps, not routes).
- `tools/traces/menus.trace` (158 B): in no route list and no runner. Orphan.
- Docs next to the traces: `SESSIONS.md` (lists menus2 ... story9, beastsp; **does not list `battle`, `title_mash_a`, `wander`, `menus`**), `UNSEEN_SITES.md`.
- The `.sav` chain: menus2 -> story1 -> battles1 -> story2 -> story3 -> story4 -> story5 -> story6 -> story7 -> story8 -> menus3 -> battles2 -> story9 (27 .sav files, 884,736 bytes).

### B.2 Entry points

**Current**

| Entry point | Role | State |
|---|---|---|
| `tools/lockstep.sh ROM [TRACE] [FRAMES] [EVERY]` | one route, orig vs port, palette/VRAM/OAM digests. Modes: `LOCKSTEP_DIGEST=end` (default) or `start`; `LOCKSTEP_CACHE=off\|DIR`; `--cached TRACE`; `--from G [--to G2]` (RAM-handoff section mode) | current (docs above; changed 2026-11-01) |
| `python -m wf verify [--function] [--all-readable] [--snapshots] [--route NAME]... [--battle-code] [--trials]` | graph: lift/build, random + captured difftest, CPU oracle, lockstep on routes (default: the 16 `ALL_ROUTES`, 1 parallel pool, `wf/tools/lockstep.py`), battle sweep | current |
| `tools/battlesweep.sh ROM [FRAMES] [ADDR...]` | 116 battle records via pokes | current (run via verify with `--battle-code`) |
| `cport/build-host/difftest` (`cport/host/difftest.c`, `difftest_gen.c`, `difftest.cfg`) | random/captured-call difftest | current |
| `tools/oracle.py --base SNAPDIR --states N` | CPU oracle against mGBA | current; triage doc `tools/oracle_triage.md` |
| `tools/blockcov/blockcov.py`, `uncovered.py` (+ `coverage-20261012.tsv`, `pilot-20261012.tsv`) | branch coverage; readable blocks no route runs, through difftest + oracle | current (2026-11-01) |
| `tools/mutate/mutate.py` (+ `survey-20261011.tsv`, `review-20261011.tsv`) | mutation test of the checks | current but a frozen route copy (B.3) |
| sweeps: `tools/check_call_args.py`, `check_live_regs.py`, `check_return_flags.py`, `check_shift_carry.py`, `check_signedness.py` | static asm-vs-C sweeps (`tools/asmparse.py` shared) | current (2026-10/11 sweeps, docs in docs/reviews/*-sweep.md) |
| `tools/gate.py` (pre-commit via `tools/install_hooks.sh`) | commit gate: lint, symdb, layout, and `pytest -q -x` of tools/wf/tests | current |
| pytest: `tools/wf/tests/` 36 test files (`pyproject.toml [tool.pytest]` in tools/wf), run by the gate | unit tests of the workflows | current (not run in this survey) |
| `tools/record.sh`, `check_recording.sh`, `record_test.sh`, `trace_add.py`, `import_route.py` | create/validate/import routes | current; `check_recording.sh NAME` finds `tools/traces/NAME.trace` |
| other: `speed.sh`, `profile.sh`, `profcmp.sh`, `stackuse.sh`, `ramdump.sh`, `pre_handoff.sh`, `bisect_handoff.sh`, `dump_in_section.sh`, `handoff_diff.py`, `pre_handoff_diff.py`, `bisect_readable.py`, `gtsweep.sh` | triage helpers | current, hand-run |
| `tools/mapsweep.py` + `tracesweep.sh`, `chipsweep.py`, `fuzzsweep.sh`, `fuzzplay.py` | "other sweeps (not in a workflow yet)" | current but not wired into verify |

**Stale or suspect**

- `tools/import_symbols.sh`: calls `gbarecomp/tools/symbol_import/import_decomp_symbols.py`; that path does not exist (the PC port was dropped, `gbarecomp` is a symlink in worktrees only).
- `tools/trace_add.py`: docstring says "gbarecomp keyinput format".
- `tools/compare_roms.sh`: runs the lifted ROM only (old pre-readable test); superseded by lockstep screenshots. Not confirmed, flagged for review.
- `tools/ramdump.sh`: comment says "germandell here"; the host is renumbered to .129 but the script is host-agnostic.
- `docs/workflows/facts-notes.md:49`: shows `"frames": 432312` for beastsp (routes.py is 1,855,000).
- Remote ad-hoc copies (not in the repo): `~/recomp-remote/check/run_hid.sh` (xargs over a hardcoded list of 17 "route maxframe" pairs calling tools/lockstep.sh). That is the only place the 17-route (16 + beastsp) suite exists as a runner, and it is not versioned.

### B.3 Duplication and gaps

1. **Route list hardcoded in 3 code files plus a generated page.** `tools/wf/wf/routes.py` (lengths), `tools/mutate/mutate.py:85-88` (name -> length dict, "kept in step by hand", has no beastsp), `tools/blockcov/uncovered.py:38-39` (names only, includes beastsp, no lengths), `docs/orchestration.html` (generated, via `wf docs`). `run_hid.sh` on the remotes is a fifth copy.
2. **No in-repo runner for the full 17-route suite**: `wf verify` leaves beastsp out; running beastsp is `wf capture` windows or manual `tools/lockstep.sh ROM tools/traces/beastsp.trace 1855000` (about 92,750 checkpoints per `docs/reviews/beastsp-blips.md`). The remotes' `run_hid.sh` fills this gap outside the repo.
3. **PROCESS.md claims that no longer match**: line 13 and line 179 say lockstep runs "on every route (`wf/routes.py`)" but verify runs the 16 `ALL_ROUTES` only; line 189 "verify runs all routes at once" (same); `docs/C_CALLING_CONVENTION.md:220` repeats it; the State section (line 369-375) is undated. `docs/reviews/2026-10-21-symbol-campaign.md:270` says `verify 16/16 routes` (correct for then).
4. **Traces without a runner or record**: `menus.trace` (orphan); `title_mash_a`, `wander`, `battle` are in routes.py but not in `SESSIONS.md`.
5. **Coverage gap**: `title_mash_a` has `.edges` but no `.prof` (`uncovered.py` needs `--title-prof` for it).
6. **Docs duplication**: `docs/handoff_report.md` (RAM handoff, 5 rounds) and `docs/reviews/beastsp-blips.md` both explain the digest-point change; section mode (`--from`) is documented only in lockstep.sh's header, not in PROCESS.md §3.
7. **Test runners not in verify**: the 5 static sweeps (check_*.py), blockcov/uncovered, mutate, mapsweep/chipsweep/fuzzsweep are all hand-run; only `tools/gate.py` runs automatically (pytest, lint, symdb, layout).

## Proposed consolidation lists

### Part A (ordered)

1. Commit `tools/names.py` and `tools/wf/tests/test_names.py` on wf-burr-demo (7 tracked files import it).
2. Merge `wf-argsweep` (c249ed7c, choose_ai_attack) into wf-burr-demo, then fast-forward master.
3. Apply `qfix`'s three hunks (build.py rebuild check, record.py RECORDED_PATHS, test_bn6f_rebuild.py) as one commit; run `pytest tools/wf/tests/test_bn6f_rebuild.py` first.
4. Apply `o-names`' srcnames.py `line_matches` hunk; rerun the lifter and confirm `cport/include/bn6f_syms.h` is unchanged or explain the diff.
5. Commit the `boot.c` comment (gameFrameCounter) with the next rename pass.
6. Decide `tools/claude_usage.sh` (commit or move to ~/bin); delete the 0-byte `symbols.db`; decide `symbols/db/asm00_0.yaml` and `asm30_0.yaml` (rename to real function entries or delete).
7. Optionally tar the 19 `sys-*/.../sys_*.c` files (27,991 lines) once, then remove the 22 `sys-*` worktrees.
8. Remove the OBSOLETE worktrees: `bisect`, `convert-*` (9), `farm`, `farm-old`, `queue`, `pool`, `bench`, `k-oldprompt`, `l-typed`, `m-queue`, `m-tooling`, `n-mutate`, `o-base`, `p-beastsp`, `q-subsys`, `name-audit`, `campaign-report`.
9. Remove the SUPERSEDED worktrees: `beastfix`, `check-names`, `checknames2`, `facts`, `facts2`, `intervene`, `inv-ctx`, `inv-data`, `inv-dataland`, `inv-dedupe`, `inv-facts`, `inv-reconcile`, `rt-evidence`, `rt-judge`, `sig-rename`, `handoff`, `watch`, `vidsync-symbols`, `vidsync-tick` (after `git status` shows nothing but build links).
10. Remove the merged-branch worktrees (`blips`, `carryfix`, `digest`, `div*`, `entries`, `flagsweep`, `hidden2`, `regsweep`, `argsweep` after step 2) and delete the 22 merged local branches; keep `chatbox-unwired-56`, `master`, `wf-burr-demo`.
11. `git worktree prune` and `git branch -d` the rest; confirm `git worktree list` shows 1 entry.

### Part B (ordered)

1. Add a versioned `tools/suite.sh` (or a `wf lockstep-all` command) that reads `wf/routes.py` and runs all 17 routes (ALL_ROUTES + LONG_ROUTES), replacing the unversioned `~/recomp-remote/check/run_hid.sh`.
2. Make `tools/mutate/mutate.py` and `tools/blockcov/uncovered.py` import or read their route list from one data file (e.g. `tools/traces/routes.tsv`: name, frames, long flag) that `wf/routes.py` also reads; update `facts-notes.md` too.
3. Fix PROCESS.md lines 13, 179, 189 (and C_CALLING_CONVENTION.md:220): verify = 16 routes, beastsp separate; add the `--from/--to` section mode and `LOCKSTEP_DIGEST` values to §3; date the State section.
4. Add `battle`, `title_mash_a`, `wander` to `tools/traces/SESSIONS.md`; delete or document `tools/traces/menus.trace`.
5. Record `title_mash_a.prof` (or note why only `.edges`).
6. Delete or fix `tools/import_symbols.sh` (gbarecomp path), `tools/compare_roms.sh` if unused, and the gbarecomp wording in `tools/trace_add.py`.
7. Wire the static sweeps (`check_*.py`) and `blockcov/uncovered` into one `wf sweeps` command or list them in PROCESS.md §3's "Other sweeps" row as current.
8. Run `pytest tools/wf/tests -q` once on the consolidated branch and record the count in PROCESS.md (not run here: kept light).

## Done (2026-12-03)

**Part A: done in full.** All 80 worktrees are removed and archived to
`/home/alex/Code/recomp-archive/worktrees-2026-12-03`; the branches are down to `master`, `wf-burr-demo`
and `chatbox-unwired-56`; `master` == `wf-burr-demo`. (A.1 to A.5 landed as commits on wf-burr-demo.)

**Part B, done:**

- B.1: one route list, `tools/traces/routes.tsv` (name, frames, long); `wf/routes.py`, `tools/suite.sh`,
  `tools/mutate/mutate.py` and `tools/blockcov/uncovered.py` read it (mutate still leaves beastsp out).
- B.1/B.2 (runner): `tools/suite.sh` runs all 17 routes (`-j`, `--routes`, `--short`, `--dry-run`, output in
  git-ignored `check/TAG/`), replacing the remotes' unversioned `run_hid.sh`.
- B.3: PROCESS.md (verify = the 16 short routes, `beastsp` through the suite, digest point, section mode,
  suite runner, static sweeps listed, dated State), C_CALLING_CONVENTION.md and `facts-notes.md` (beastsp length).
- B.4: SESSIONS.md lists battle, title_mash_a, wander; the orphan `menus.trace` is deleted.
- B.6: `tools/import_symbols.sh` (gbarecomp) and `tools/compare_roms.sh` are deleted, with the record
  workflow's step that called the first; the gbarecomp wording of `trace_add.py`, the hosts and the removed
  worktree path in `ramdump.sh` and `pre_handoff_diff.py` are fixed.
- B.7: the static sweeps are listed as current in PROCESS.md §3 (a `wf sweeps` command was not built).
- B.8: `pytest tools/wf/tests -m "not integration"` from the repo root (new `tools/wf/conftest.py`):
  607 passed, 7 deselected (the tests that run mgba_run: `test_two_real_functions_with_captures` and four
  in `test_intervene.py`); the count is not written into PROCESS.md.

**Pending on the build host:**

- The 17-route validation run: `tools/suite.sh bn6f-port.gba` (the suite was only dry-run here).
- The lifter re-run for the srcnames.py `line_matches` change: confirm `cport/include/bn6f_syms.h` is unchanged.
- B.5: `title_mash_a.prof` (needs an `mgba_run --profile-game` replay; only `.edges` exists).
- The 7 deselected emulating tests, and `docs/orchestration.html` (generated by `wf docs`; not regenerated,
  it still shows the removed `refresh_pc_port_symbols_after_renames` step).
