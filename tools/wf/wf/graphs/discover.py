"""One symbol-discovery batch, start to landed commit (docs/PROCESS.md section 6, "Discovery batches").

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
"""
from __future__ import annotations

import json
from enum import Enum
from pathlib import Path

from pydantic import BaseModel

from wf.burr_typed import Finished, Graph, Transition, Workflow, current_run_id
from wf.repo import REPO
from wf.tools import discover as d
from wf.tools import discover_remote as remote
from wf.tools.discover import DraftedSymbol, JudgedSymbol, Pick, Trial
from wf.tools.discover_remote import SuiteRow
from wf.tools.errors import ToolOutputError
from wf.tools.locks import BN6F, MAIN_TREE, held
from wf.tools.build import lift_and_build
from wf.types import (BuildFailure, CommitHash, LogPath, Rename, Result, SymbolName, ToolMessage)

PROJECT = "recomp-discover"
DEFAULT_COUNT = 25
DEFAULT_FRAMES = 120


def discover_graph() -> Graph["DiscoverState"]:
    return workflow.graph(
        first=pick_functions,
        ends=[write_report],
        transitions=[
            Transition(after=pick_functions, go_to=open_run_worktrees),
            Transition(after=open_run_worktrees, go_to=draft_entries),
            Transition(after=draft_entries, go_to=check_drafts),
            Transition(after=check_drafts, go_to=intervene_on_spare, when=entries_are_clean),
            Transition(after=check_drafts, go_to=write_report, when=entries_have_problems),
            Transition(after=intervene_on_spare, go_to=judge_results),
            Transition(after=judge_results, go_to=check_judged),
            Transition(after=check_judged, go_to=stage_bn6f, when=entries_are_clean),
            Transition(after=check_judged, go_to=write_report, when=entries_have_problems),
            Transition(after=stage_bn6f, go_to=stage_recomp),
            Transition(after=stage_recomp, go_to=run_suite),
            Transition(after=run_suite, go_to=land_branches, when=suite_passed),
            Transition(after=run_suite, go_to=write_report, when=suite_failed),
            Transition(after=land_branches, go_to=write_report),
        ],
    )


def run_discover(start: "DiscoverState", run_id: str, tracked: bool = True) -> "DiscoverReport | None":
    """Start a batch; None when it stopped at a pause point (answer it with `wf answer`)."""
    outcome = discover_graph().start(start, run_id, tracked=tracked)
    return outcome.state.report if isinstance(outcome, Finished) else None


# ── the run's state ────────────────────────────────────────────────────

class DiscoverVerdict(Enum):
    LANDED = "landed: master and recomp-fixes fast-forwarded"
    DRAFT_PROBLEMS = "the drafted entries have problems; nothing was landed"
    JUDGED_PROBLEMS = "the judged entries have problems; nothing was landed"
    SUITE_FAILED = "the regression suite failed on the new port ROM; nothing was landed"


class DiscoverReport(Result):
    verdict: DiscoverVerdict
    picks: int
    renamed: int
    problems: tuple[ToolMessage, ...]
    bn6f_commit: CommitHash | None
    recomp_commit: CommitHash | None
    port_sha1: str | None
    suite_routes: int
    suite_failed: tuple[str, ...]
    moved: tuple[str, ...]


class DiscoverState(BaseModel):
    run_dir: Path
    repo: Path = REPO                       # the main checkout (a throwaway repository in the tests)
    spare: str = ""                         # user@host of the spare box ("" = WF_SPARE or the default)
    count: int = DEFAULT_COUNT
    exclude: tuple[SymbolName, ...] = ()
    names: tuple[SymbolName, ...] = ()
    message: str = ""                       # the recomp commit's message in full ("" = generated)
    frames: int = DEFAULT_FRAMES
    jobs: int = 16                          # trials at once on the spare
    suite_jobs: int = 16
    picks: tuple[Pick, ...] = ()
    recomp_tree: Path | None = None
    bn6f_tree: Path | None = None
    branch: str = ""
    master_start: CommitHash | None = None
    fixes_start: CommitHash | None = None
    files: tuple[str, ...] = ()
    drafted: tuple[DraftedSymbol, ...] = ()
    problems: tuple[ToolMessage, ...] = ()
    trials: tuple[Trial, ...] = ()
    results_text: str = ""
    judged: tuple[JudgedSymbol, ...] = ()
    runtime_evidence_added: bool = False
    renames: tuple[Rename, ...] = ()
    snapshot_drafts: str | None = None
    snapshot_staged: str | None = None
    bn6f_commit: CommitHash | None = None
    recomp_commit: CommitHash | None = None
    port_sha1: str | None = None
    port_rom: Path | None = None
    port_elf: Path | None = None
    suite: tuple[SuiteRow, ...] = ()
    moved: tuple[str, ...] = ()
    report: DiscoverReport | None = None


workflow = Workflow[DiscoverState](DiscoverState, project=PROJECT)


# ── 1. pick ────────────────────────────────────────────────────────────

class PickInput(Result):
    run_dir: Path
    repo: Path
    count: int
    exclude: tuple[SymbolName, ...]
    names: tuple[SymbolName, ...]


class PickOutput(Result):
    picks: tuple[Pick, ...]


@workflow.step
def pick_functions(given: PickInput) -> PickOutput:
    """The batch: `sub_` placeholders in ROM (Thumb, 16 to 200 bytes) that the beastsp route runs
    (tools/traces/coverage/beastsp.prof, the count at the entry address) and that have no symbols/db entry,
    most counted first; --exclude leaves some out, --names replaces the choice. Writes picks.tsv."""
    repo = given.repo
    picks = d.pick_batch(prof=repo / "tools/traces/coverage/beastsp.prof", symbols=repo / "symbols/imported_symbols.tsv",
                         database=repo / "symbols/db", sizes=d.elf_function_sizes(repo / "bn6f/bn6f.elf"),
                         count=given.count, exclude=tuple(given.exclude), names=tuple(given.names))
    if not picks:
        raise ToolOutputError("no placeholder qualifies: nothing to discover")
    d.write_picks(given.run_dir / "picks.tsv", picks)
    return PickOutput(picks=picks)


# ── worktrees ──────────────────────────────────────────────────────────

class OpenInput(Result):
    run_dir: Path
    repo: Path


class OpenOutput(Result):
    recomp_tree: Path
    bn6f_tree: Path
    branch: str
    master_start: CommitHash
    fixes_start: CommitHash


@workflow.step
def open_run_worktrees(given: OpenInput) -> OpenOutput:
    """The run's two worktrees on new branches discover/RUN_ID (bn6f's from recomp-fixes, built there so its
    ELF is what the entries are checked against; recomp's from master, linked to it); this is where the
    entries are written. Master and recomp-fixes are only read."""
    trees = d.open_worktrees(given.repo, current_run_id())
    d.build_bn6f(given.repo, trees.bn6f, given.run_dir / "bn6f-build.log")
    return OpenOutput(recomp_tree=trees.recomp, bn6f_tree=trees.bn6f, branch=trees.branch,
                      master_start=trees.master_start, fixes_start=trees.fixes_start)


# ── 2. draft (pause point) ─────────────────────────────────────────────

class DraftRequest(Result):
    picks: tuple[Pick, ...]
    recomp_tree: Path
    run_dir: Path

    def describe(self) -> str:
        table = "\n".join(f"  {pick.name}  0x{pick.address:08X}  {pick.size} bytes  {pick.hits} hits" for pick in self.picks)
        return (f"Write one symbols/db entry per pick into the recomp worktree {self.recomp_tree} (a Claude subagent reads "
                f"the assembly, the callers and the callees; nothing has run yet, so status probable at most, or hypothesis):\n"
                f"{table}\n"
                f"Each entry is symbols/db/NAME.yaml in that worktree (format: symbols/db/README.md), its `address` the pick's, "
                f"its `name` the proposed new name (or the placeholder's own to keep it), `previous_names` empty (the rename "
                f"tool adds the old name), evidence: assembly-reading and coverage with reproduce commands. "
                f"Do not commit; do not touch bn6f. Answer with the list of the files.")


class DraftAnswer(Result):
    files: tuple[str, ...]      # the entries written, relative to the recomp worktree: symbols/db/NAME.yaml, one per pick


class DraftOutput(Result):
    files: tuple[str, ...]
    drafted: tuple[DraftedSymbol, ...]


@workflow.pause_point
def draft_entries(given: DraftRequest, answer: DraftAnswer) -> DraftOutput:
    """Waits for the list of symbols/db entries Claude wrote into the recomp worktree, one per pick (status
    probable at most). Each is matched to its pick by address; one that is missing, doubled, malformed or
    named after a symbol bn6f has stops here with the list of what is wrong (answer again once it is fixed)."""
    tree = given.recomp_tree
    existing = d.elf_names(tree / "bn6f/bn6f.elf")
    drafted, problems = d.check_drafts(tree, given.picks, answer.files, existing)
    if problems:
        raise ToolOutputError("the answer does not fit the picks:\n" + "\n".join(f"  {line}" for line in problems))
    return DraftOutput(files=answer.files, drafted=drafted)


# ── 3 and 6. symdb check ───────────────────────────────────────────────

class CheckInput(Result):
    run_dir: Path
    repo: Path
    recomp_tree: Path
    drafted: tuple[DraftedSymbol, ...]


class CheckOutput(Result):
    problems: tuple[ToolMessage, ...]
    renames: tuple[Rename, ...]


@workflow.step
def check_drafts(given: CheckInput) -> CheckOutput:
    """tools/symdb.py check on the recomp worktree, with the renames the entries ask for as pending (bn6f has not had
    them yet). Problems stop the run with a report; nothing is landed."""
    renames = d.pairs_of(given.drafted)
    pending = d.write_pending_renames(given.run_dir / "pending_renames.txt", renames)
    problems = d.check_symdb(given.recomp_tree, given.repo, LogPath(given.run_dir / "symdb-draft.log"), pending)
    return CheckOutput(problems=problems, renames=renames)


# ── 4. intervene ───────────────────────────────────────────────────────

class InterveneInput(Result):
    run_dir: Path
    repo: Path
    spare: str
    picks: tuple[Pick, ...]
    frames: int
    jobs: int


class InterveneOutput(Result):
    trials: tuple[Trial, ...]
    results_text: str


@workflow.step
def intervene_on_spare(given: InterveneInput) -> InterveneOutput:
    """On the spare box: the shortest route whose execution map enters each pick (`wf intervene-routes`), then null,
    skip, return:0 and return:1 on it (`wf intervene-pilot --only ADDRESS@ROUTE`), detached and waited on by
    process id. The pilot's run directory comes back to RUN_DIR/intervene, with a PNG screenshot pair and a
    comparison image at the first differing frame and a few frames after it for each trial that changed the screen."""
    spare = remote.spare_named(given.spare or None)
    run_id = current_run_id()
    outcome = remote.run_interventions(spare, given.repo, given.picks, run_id, given.run_dir, given.frames, given.jobs)
    trials = d.read_trials(outcome.local_dir, given.picks)
    routes = d.read_routes(outcome.routes)
    text = d.results_table(given.picks, trials, routes, given.frames)
    (given.run_dir / "results.txt").write_text(text + "\n")
    return InterveneOutput(trials=trials, results_text=text)


# ── 5. judge (pause point) ─────────────────────────────────────────────

class JudgeRequest(Result):
    picks: tuple[Pick, ...]
    drafted: tuple[DraftedSymbol, ...]
    recomp_tree: Path
    results_text: str
    run_dir: Path

    def describe(self) -> str:
        return (f"Judge each result against its name (screenshots are PNG: Read them). In the recomp worktree {self.recomp_tree}, "
                f"add a runtime evidence item to every entry: method runtime, date, detail, refs (the results directory "
                f"{self.run_dir / 'intervene'}), reproduce = the exact ./wf intervene command below, result. Verdict per "
                f"symbol: confirmed (the effect matches the name), probable (no anchor changed: the anchors are hardware "
                f"state, a RAM-only effect is invisible), hypothesis (the effect contradicts the name and there is no "
                f"better one; the entry goes back to the placeholder's name), or rename with new_name (the effect says "
                f"what it really does). The entry's status line must say the same. Results:\n\n{self.results_text}")


class JudgeAnswer(Result):
    symbols: tuple[JudgedSymbol, ...]    # one per pick: symbol (the placeholder), verdict, new_name for a rename
    runtime_evidence_added: bool         # the runtime items are in the entries of the worktree


class JudgeOutput(Result):
    drafted: tuple[DraftedSymbol, ...]
    judged: tuple[JudgedSymbol, ...]
    runtime_evidence_added: bool


@workflow.pause_point
def judge_results(given: JudgeRequest, answer: JudgeAnswer) -> JudgeOutput:
    """Waits for the verdicts. Checked against the entries in the worktree: every pick has one, each entry's status
    says the verdict, each has a runtime evidence item (detail, refs, a reproduce that is the exact ./wf intervene
    command, result), no new name is a symbol of bn6f. Entries whose final name differs from the draft's (a hypothesis is
    back at the placeholder, a rename has the judge's name) are moved and renamed; a mismatch stops here with the list."""
    if not answer.runtime_evidence_added:
        raise ToolOutputError("runtime_evidence_added is false: add the runtime evidence items to the entries first")
    existing = d.elf_names(given.recomp_tree / "bn6f/bn6f.elf")
    settled, problems = d.apply_judgement(given.recomp_tree, given.drafted, answer.symbols, existing)
    if problems:
        raise ToolOutputError("the verdicts do not fit the entries:\n" + "\n".join(f"  {line}" for line in problems))
    return JudgeOutput(drafted=settled, judged=answer.symbols, runtime_evidence_added=True)


class CheckJudgedInput(Result):
    run_dir: Path
    repo: Path
    recomp_tree: Path
    drafted: tuple[DraftedSymbol, ...]


class CheckJudgedOutput(Result):
    problems: tuple[ToolMessage, ...]
    renames: tuple[Rename, ...]
    snapshot_drafts: str | None


@workflow.step
def check_judged(given: CheckJudgedInput) -> CheckJudgedOutput:
    """tools/symdb.py check again, now on the judged entries (their final names, the renames still pending). Clean: the
    worktree is snapshotted, so the stages after can be run again from here."""
    renames = d.pairs_of(given.drafted)
    pending = d.write_pending_renames(given.run_dir / "pending_renames.txt", renames)
    problems = d.check_symdb(given.recomp_tree, given.repo, LogPath(given.run_dir / "symdb-judged.log"), pending)
    snapshot = None if problems else d.snapshot_worktree(given.recomp_tree, f"{current_run_id()}/judged")
    return CheckJudgedOutput(problems=problems, renames=renames, snapshot_drafts=snapshot)


# ── 7. stage bn6f ──────────────────────────────────────────────────────

class StageBn6fInput(Result):
    run_dir: Path
    repo: Path
    recomp_tree: Path
    bn6f_tree: Path
    fixes_start: CommitHash
    renames: tuple[Rename, ...]
    snapshot_drafts: str


class StageBn6fOutput(Result):
    bn6f_commit: CommitHash
    snapshot_staged: str


@workflow.step
def stage_bn6f(given: StageBn6fInput) -> StageBn6fOutput:
    """In the bn6f worktree, on branch discover/RUN_ID: the renames (tools/rename_symbol.py, which also renames in the recomp
    worktree's hand-written port code and moves the entries), the symdb comments (tools/symdoc.py), a build that must
    say `bn6f.gba: OK`, committed. The live bn6f checkout and recomp-fixes are not touched. Started again after a
    crash, it begins from the judged state."""
    d.restore_worktree(given.recomp_tree, given.snapshot_drafts, given.bn6f_tree)
    staged = d.stage_bn6f(given.recomp_tree, given.bn6f_tree, given.repo, current_run_id(), given.renames,
                          given.fixes_start, LogPath(given.run_dir / "bn6f-stage.log"))
    return StageBn6fOutput(bn6f_commit=staged.commit,
                           snapshot_staged=d.snapshot_worktree(given.recomp_tree, f"{current_run_id()}/staged"))


# ── 8. stage recomp ────────────────────────────────────────────────────

class StageRecompInput(Result):
    run_dir: Path
    repo: Path
    recomp_tree: Path
    bn6f_tree: Path
    master_start: CommitHash
    bn6f_commit: CommitHash
    snapshot_staged: str
    drafted: tuple[DraftedSymbol, ...]
    message: str


class StageRecompOutput(Result):
    recomp_commit: CommitHash
    port_sha1: str
    port_rom: Path
    port_elf: Path


@workflow.step
def stage_recomp(given: StageRecompInput) -> StageRecompOutput:
    """In the recomp worktree, on branch discover/RUN_ID: SYMBOLS.md rendered, the bn6f pointer at the bn6f branch's commit,
    symbols/imported_symbols.tsv exported, the lifter golden re-recorded, the port lifted and built against the bn6f
    worktree (its ROM's SHA-1 is recorded, the ROM and its ELF kept in RUN_DIR/port), then one commit (the message
    given at the start, or a generated one; the commit gate must pass). Started again after a crash, it begins from the
    state the bn6f stage left, or, when the commit exists, returns it."""
    tree, log_dir = given.recomp_tree, given.run_dir
    port_dir = log_dir / "port"
    port_dir.mkdir(exist_ok=True)
    if d.git(tree, "rev-parse", "HEAD") != given.master_start:      # committed before the crash: the commit is the result
        rom, elf = port_dir / "bn6f_lifted.gba", port_dir / "bn6f_lifted.elf"
        return StageRecompOutput(recomp_commit=CommitHash(d.git(tree, "rev-parse", "HEAD")), port_sha1=d.sha1_of(rom),
                                 port_rom=rom, port_elf=elf)
    d.restore_worktree(tree, given.snapshot_staged, given.bn6f_tree)
    log = log_dir / "recomp-stage.log"
    for command in (["python3", "tools/symdb.py", "render"], ["python3", "tools/sym/export_imported_symbols.py"],
                    ["python3", "tools/lifter/golden.py", "update"]):
        done = d.run_tool(tree, command, log, given.repo)
        if done.returncode != 0:
            raise ToolOutputError(f"{' '.join(command[:2])} failed, see {log}")
    leftovers = d.check_symdb(tree, given.repo, LogPath(log_dir / "symdb-staged.log"), None)
    if leftovers:
        raise ToolOutputError("symdb check fails after the renames:\n" + "\n".join(f"  {line}" for line in leftovers))
    built = lift_and_build(log_dir / "port", tree=tree, bn6f=given.bn6f_tree, difftest=False)
    if isinstance(built, BuildFailure):
        raise ToolOutputError(f"the port does not build, see {built.log}:\n" + "\n".join(built.last_lines))
    rom = port_dir / "bn6f_lifted.gba"
    elf = port_dir / "bn6f_lifted.elf"
    rom.write_bytes(Path(built.rom).read_bytes())
    elf.write_bytes(Path(built.rom).with_suffix(".elf").read_bytes())
    message = given.message or d.generated_message(current_run_id(), given.drafted, given.bn6f_commit)
    commit = d.commit_recomp(tree, message, given.bn6f_commit, LogPath(log_dir / "recomp-commit.log"))
    return StageRecompOutput(recomp_commit=commit, port_sha1=d.sha1_of(rom), port_rom=rom, port_elf=elf)


# ── 9. suite ───────────────────────────────────────────────────────────

class SuiteInput(Result):
    run_dir: Path
    repo: Path
    spare: str
    port_rom: Path
    port_elf: Path
    suite_jobs: int


class SuiteOutput(Result):
    suite: tuple[SuiteRow, ...]


@workflow.step
def run_suite(given: SuiteInput) -> SuiteOutput:
    """The whole regression suite (tools/verify/suite.sh, every route of tools/traces/routes.tsv) on the new port ROM, on the
    spare box: the ROM and its ELF copied there (the pokes need main_awaitFrame from the ELF next to the ROM), tools/
    brought up to date (the spare's .sav files are never touched), detached and waited on by process id; summary.tsv
    comes back. Any route that does not pass stops the run before it lands."""
    spare = remote.spare_named(given.spare or None)
    rows = remote.run_suite(spare, given.repo, given.port_rom, given.port_elf, current_run_id(), given.run_dir,
                            given.suite_jobs)
    return SuiteOutput(suite=rows)


# ── 10. land ───────────────────────────────────────────────────────────

class LandInput(Result):
    run_dir: Path
    repo: Path


class LandOutput(Result):
    moved: tuple[str, ...]


@workflow.step
def land_branches(given: LandInput) -> LandOutput:
    """The only step that moves master or recomp-fixes: bn6f's recomp-fixes is fast-forwarded to the bn6f branch, then master
    to the recomp branch (git merge --ff-only in the main checkout, bn6f's checkout following; bn6f rebuilt there). A ref
    that is already there is skipped, so this can be run again; a ref that moved on without the branch refuses the whole
    landing before anything changes (LandRefused: never a merge or a rebase). Then the worktrees and the merged
    branches are removed."""
    with held(MAIN_TREE), held(BN6F):
        landed = d.land(given.repo, current_run_id())
        d.after_landing(given.repo, current_run_id(), LogPath(given.run_dir / "land.log"))
    return LandOutput(moved=landed.moved)


# ── 11. report ─────────────────────────────────────────────────────────

class ReportInput(Result):
    picks: tuple[Pick, ...]
    renames: tuple[Rename, ...]
    problems: tuple[ToolMessage, ...]
    bn6f_commit: CommitHash | None
    recomp_commit: CommitHash | None
    port_sha1: str | None
    suite: tuple[SuiteRow, ...]
    moved: tuple[str, ...]
    drafted: tuple[DraftedSymbol, ...]
    judged: tuple[JudgedSymbol, ...]
    run_dir: Path


class ReportOutput(Result):
    report: DiscoverReport


@workflow.step
def write_report(given: ReportInput) -> ReportOutput:
    """What the batch did, or where and why it stopped (written to RUN_DIR/report.json)."""
    failed = tuple(row.route for row in given.suite if not row.passed)
    if given.problems:
        verdict = DiscoverVerdict.JUDGED_PROBLEMS if given.judged else DiscoverVerdict.DRAFT_PROBLEMS
    elif failed or not given.suite:
        verdict = DiscoverVerdict.SUITE_FAILED
    else:
        verdict = DiscoverVerdict.LANDED
    report = DiscoverReport(verdict=verdict, picks=len(given.picks), renamed=len(given.renames), problems=given.problems,
                            bn6f_commit=given.bn6f_commit, recomp_commit=given.recomp_commit, port_sha1=given.port_sha1,
                            suite_routes=len(given.suite), suite_failed=failed, moved=given.moved)
    (given.run_dir / "report.json").write_text(json.dumps(report.model_dump(mode="json"), indent=2) + "\n")
    return ReportOutput(report=report)


# ── decisions ──────────────────────────────────────────────────────────

def entries_are_clean(state: DiscoverState) -> bool:
    return not state.problems


def entries_have_problems(state: DiscoverState) -> bool:
    return bool(state.problems)


def suite_passed(state: DiscoverState) -> bool:
    return bool(state.suite) and all(row.passed for row in state.suite)


def suite_failed(state: DiscoverState) -> bool:
    return not suite_passed(state)
