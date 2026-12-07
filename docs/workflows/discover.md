# discover

One symbol-discovery batch, start to landed commit (docs/PROCESS.md section 6, "Discovery batches").

The seven stages of a batch run in this order and none can be skipped: pick the placeholders the beastsp
route runs, draft their symbols/db entries from the assembly (Claude), run null/skip/return:0/return:1 on
each on the spare box, judge the results against the names (Claude), stage bn6f (comments, renames,
`bn6f.gba: OK`), stage the recomp commit (entries, SYMBOLS.md, bn6f pointer, imported symbols, lifter golden,
port build), run the whole regression suite on the spare box, and land.

Nothing outside the run's own worktrees changes until the last step. Both repositories get a worktree on a
new branch discover/RUN_ID (bn6f's cut from recomp-fixes, recomp's from master); the entries are written in
the recomp one, the stages commit on the branches, and `land_branches` alone fast-forwards bn6f's
recomp-fixes and then master (never a merge or a rebase: a ref that moved since the run started stops
the run, and `wf retry RUN_ID` lands it once the branches have been put right by hand). A run that stops
anywhere earlier (a failing step, a problem in the entries, a suite failure, a killed process) leaves master
and recomp-fixes exactly where they were; a killed run goes on from its last finished step.

The two pause points are answered by Claude: `draft_entries` with the list of entry files its subagent
wrote into the recomp worktree, `judge_results` with a verdict per symbol once the runtime evidence is in
the entries. The paused message says where the worktree is and what to write. The details, with the
answer schemas and the time of each stage, are in docs/workflows/discover-notes.md.

  python -m wf discover [--count N] [--exclude NAME]... [--names NAME]... [--message-file FILE]
                        [--spare USER@HOST] [--frames N] [--jobs N] [--suite-jobs N]
  python -m wf answer RUN_ID ANSWER.json     # at each pause point
  python -m wf retry RUN_ID                  # after a failure, from the step that failed

![discover](discover.png)

Runs are tracked in the Burr UI under project `recomp-discover`.

## Steps

### `pick_functions` (step)

The batch: `sub_` placeholders in ROM (Thumb, 16 to 200 bytes) that the beastsp route runs
(tools/traces/coverage/beastsp.prof, the count at the entry address) and that have no symbols/db entry,
most counted first; --exclude leaves some out, --names replaces the choice. Writes picks.tsv.

- reads: `run_dir: Path`, `repo: Path`, `count: int`, `exclude: tuple[SymbolName, ...]`, `names: tuple[SymbolName, ...]`
- produces: `picks: tuple[Pick, ...]`
- then: `open_run_worktrees`

### `open_run_worktrees` (step)

The run's two worktrees on new branches discover/RUN_ID (bn6f's from recomp-fixes, built there so its
ELF is what the entries are checked against; recomp's from master, linked to it); this is where the
entries are written. Master and recomp-fixes are only read.

- reads: `run_dir: Path`, `repo: Path`
- produces: `recomp_tree: Path`, `bn6f_tree: Path`, `branch: str`, `master_start: CommitHash`, `fixes_start: CommitHash`
- then: `draft_entries`

### `draft_entries` (pause point)

Waits for the list of symbols/db entries Claude wrote into the recomp worktree, one per pick (status
probable at most). Each is matched to its pick by address; one that is missing, doubled, malformed or
named after a symbol bn6f has stops here with the list of what is wrong (answer again once it is fixed).

- reads: `picks: tuple[Pick, ...]`, `recomp_tree: Path`, `run_dir: Path`
- waits for: `DraftAnswer` (`files: tuple[str, ...]`)
- produces: `files: tuple[str, ...]`, `drafted: tuple[DraftedSymbol, ...]`
- then: `check_drafts`

### `check_drafts` (step)

tools/symdb.py check on the recomp worktree, with the renames the entries ask for as pending (bn6f has not had
them yet). Problems stop the run with a report; nothing is landed.

- reads: `run_dir: Path`, `repo: Path`, `recomp_tree: Path`, `drafted: tuple[DraftedSymbol, ...]`
- produces: `problems: tuple[ToolMessage, ...]`, `renames: tuple[Rename, ...]`
- then: `intervene_on_spare` when `entries_are_clean`; `write_report` when `entries_have_problems`

### `intervene_on_spare` (step)

On the spare box: the shortest route whose execution map enters each pick (`wf intervene-routes`), then null,
skip, return:0 and return:1 on it (`wf intervene-pilot --only ADDRESS@ROUTE`), detached and waited on by
process id. The pilot's run directory comes back to RUN_DIR/intervene, with a PNG screenshot pair and a
comparison image at the first differing frame and a few frames after it for each trial that changed the screen.

- reads: `run_dir: Path`, `repo: Path`, `spare: str`, `picks: tuple[Pick, ...]`, `frames: int`, `jobs: int`
- produces: `trials: tuple[Trial, ...]`, `results_text: str`
- then: `judge_results`

### `write_report` (step)

What the batch did, or where and why it stopped (written to RUN_DIR/report.json).

- reads: `picks: tuple[Pick, ...]`, `renames: tuple[Rename, ...]`, `problems: tuple[ToolMessage, ...]`, `bn6f_commit: typing.Optional[CommitHash]`, `recomp_commit: typing.Optional[CommitHash]`, `port_sha1: str | None`, `suite: tuple[SuiteRow, ...]`, `moved: tuple[str, ...]`, `drafted: tuple[DraftedSymbol, ...]`, `judged: tuple[JudgedSymbol, ...]`, `run_dir: Path`
- produces: `report: DiscoverReport`
- then: the run ends

### `judge_results` (pause point)

Waits for the verdicts. Checked against the entries in the worktree: every pick has one, each entry's status
says the verdict, each has a runtime evidence item (detail, refs, a reproduce that is the exact ./wf intervene
command, result), no new name is a symbol of bn6f. Entries whose final name differs from the draft's (a hypothesis is
back at the placeholder, a rename has the judge's name) are moved and renamed; a mismatch stops here with the list.

- reads: `picks: tuple[Pick, ...]`, `drafted: tuple[DraftedSymbol, ...]`, `recomp_tree: Path`, `results_text: str`, `run_dir: Path`
- waits for: `JudgeAnswer` (`symbols: tuple[JudgedSymbol, ...]`, `runtime_evidence_added: bool`)
- produces: `drafted: tuple[DraftedSymbol, ...]`, `judged: tuple[JudgedSymbol, ...]`, `runtime_evidence_added: bool`
- then: `check_judged`

### `check_judged` (step)

tools/symdb.py check again, now on the judged entries (their final names, the renames still pending). Clean: the
worktree is snapshotted, so the stages after can be run again from here.

- reads: `run_dir: Path`, `repo: Path`, `recomp_tree: Path`, `drafted: tuple[DraftedSymbol, ...]`
- produces: `problems: tuple[ToolMessage, ...]`, `renames: tuple[Rename, ...]`, `snapshot_drafts: str | None`
- then: `stage_bn6f` when `entries_are_clean`; `write_report` when `entries_have_problems`

### `stage_bn6f` (step)

In the bn6f worktree, on branch discover/RUN_ID: the renames (tools/rename_symbol.py, which also renames in the recomp
worktree's hand-written port code and moves the entries), the symdb comments (tools/symdoc.py), a build that must
say `bn6f.gba: OK`, committed. The live bn6f checkout and recomp-fixes are not touched. Started again after a
crash, it begins from the judged state.

- reads: `run_dir: Path`, `repo: Path`, `recomp_tree: Path`, `bn6f_tree: Path`, `fixes_start: CommitHash`, `renames: tuple[Rename, ...]`, `snapshot_drafts: str`
- produces: `bn6f_commit: CommitHash`, `snapshot_staged: str`
- then: `stage_recomp`

### `stage_recomp` (step)

In the recomp worktree, on branch discover/RUN_ID: SYMBOLS.md rendered, the bn6f pointer at the bn6f branch's commit,
symbols/imported_symbols.tsv exported, the lifter golden re-recorded, the port lifted and built against the bn6f
worktree (its ROM's SHA-1 is recorded, the ROM and its ELF kept in RUN_DIR/port), then one commit (the message
given at the start, or a generated one; the commit gate must pass). Started again after a crash, it begins from the
state the bn6f stage left, or, when the commit exists, returns it.

- reads: `run_dir: Path`, `repo: Path`, `recomp_tree: Path`, `bn6f_tree: Path`, `master_start: CommitHash`, `bn6f_commit: CommitHash`, `snapshot_staged: str`, `drafted: tuple[DraftedSymbol, ...]`, `message: str`
- produces: `recomp_commit: CommitHash`, `port_sha1: str`, `port_rom: Path`, `port_elf: Path`
- then: `run_suite`

### `run_suite` (step)

The whole regression suite (tools/verify/suite.sh, every route of tools/traces/routes.tsv) on the new port ROM, on the
spare box: the ROM and its ELF copied there (the pokes need main_awaitFrame from the ELF next to the ROM), tools/
brought up to date (the spare's .sav files are never touched), detached and waited on by process id; summary.tsv
comes back. Any route that does not pass stops the run before it lands.

- reads: `run_dir: Path`, `repo: Path`, `spare: str`, `port_rom: Path`, `port_elf: Path`, `suite_jobs: int`
- produces: `suite: tuple[SuiteRow, ...]`
- then: `land_branches` when `suite_passed`; `write_report` when `suite_failed`

### `land_branches` (step)

The only step that moves master or recomp-fixes: bn6f's recomp-fixes is fast-forwarded to the bn6f branch, then master
to the recomp branch (git merge --ff-only in the main checkout, bn6f's checkout following; bn6f rebuilt there). A ref
that is already there is skipped, so this can be run again; a ref that moved on without the branch refuses the whole
landing before anything changes (LandRefused: never a merge or a rebase). Then the worktrees and the merged
branches are removed.

- reads: `run_dir: Path`, `repo: Path`
- produces: `moved: tuple[str, ...]`
- then: `write_report`
