"""Put what was learnt about symbols into the symbol database and the
disassembly (docs/PROCESS.md §6, and the user's rule: every discovery goes
into bn6f and symbols/db with evidence and how to reproduce it).

Claude writes or updates the symbols/db entries first; this workflow checks
the database, writes the `// symdb:` comments into bn6f, renames symbols in
bn6f (only confirmed or probable meanings), renders SYMBOLS.md, and commits.
bn6f is built once per run: by the rename when there is one (it checks the
comments too), else after the comments. Renames change names, not code: the
port is built before and after them, and re-verified only when its ROM bytes
changed."""
import hashlib
from enum import Enum
from pathlib import Path

from pydantic import BaseModel

from wf.burr_typed import Finished, Graph, Transition, Workflow, current_run_id
from wf.graphs.verify import Verdict, VerifyReport, VerifyState, run_verify
from wf.repo import REPO
from wf.routes import ALL_ROUTES
from wf.tools.build import lift_and_build
from wf.tools.git import changed_files, commit_files
from wf.tools.locks import MAIN_TREE, held
from wf.tools.symbols import (DATABASE, check_database, entry, refresh_pc_port_symbols, rename_symbols, render_database,
                              write_bn6f_comments)
from wf.types import BuiltRom, CommitHash, LogPath, Rename, Result, SymbolName, SymbolStatus, ToolMessage

PROJECT = "recomp-record"
RENAMEABLE = (SymbolStatus.CONFIRMED, SymbolStatus.PROBABLE)
ACCEPTED_VERDICTS = (Verdict.PASSED, Verdict.PASSED_WITH_UNCHECKED_FUNCTIONS)
# what the record tools change: the database and the PC port's symbol files, the bn6f pointer, and the
# port's hand-written code, test files, lifter lists and lint baseline that rename_symbol.py renames in
# (nothing else is ever committed). src/gba and src/runtime belong here for the same reason src/game
# does: rename_symbol.py renames in all three (cport/src/gba's boot code calls the game's entry points
# by name), and a bn6f rename committed without the port file it renamed leaves `wf queue`, which
# builds the last commit, compiling a name bn6f no longer has (cport/src/runtime/reloc.c's sub_814D994,
# gone since record-20261020-005646's rename, Oct 2026: review R2-A13).
RECORDED_PATHS = (REPO / "symbols", REPO / "bn6f", REPO / "cport/src/game", REPO / "cport/src/gba",
                  REPO / "cport/src/runtime", REPO / "cport/host/difftest.cfg",
                  REPO / "cport/host/difftest_gen.c", REPO / "tools/lifter/iwram.txt",
                  REPO / "tools/lifter/not_entries.txt", REPO / "tools/abi/lint_baseline.json",
                  REPO / "tools/abi/retype_queue.tsv")


def record_graph() -> Graph["RecordState"]:
    return workflow.graph(
        first=check_entries,
        ends=[write_report],
        transitions=[
            Transition(after=check_entries, go_to=build_port_before_renames, when=clean_with_renames),
            Transition(after=check_entries, go_to=write_comments_into_bn6f, when=clean_without_renames),
            Transition(after=check_entries, go_to=write_report, when=problems_found),
            Transition(after=build_port_before_renames, go_to=write_comments_into_bn6f),
            Transition(after=write_comments_into_bn6f, go_to=rename_in_bn6f, when=renames_requested),
            Transition(after=write_comments_into_bn6f, go_to=render_symbols, when=no_renames_requested),
            Transition(after=rename_in_bn6f, go_to=refresh_pc_port_symbols_after_renames),
            Transition(after=refresh_pc_port_symbols_after_renames, go_to=render_symbols),
            Transition(after=render_symbols, go_to=build_port_after_renames, when=symbols_were_renamed),
            Transition(after=render_symbols, go_to=commit_records, when=nothing_was_renamed),
            Transition(after=build_port_after_renames, go_to=commit_records, when=port_rom_unchanged),
            Transition(after=build_port_after_renames, go_to=reverify_port, when=port_rom_changed),
            Transition(after=reverify_port, go_to=commit_records, when=port_still_verified),
            Transition(after=reverify_port, go_to=write_report, when=port_no_longer_verified),
            Transition(after=commit_records, go_to=write_report),
        ],
    )


def run_record(start: "RecordState", run_id: str, tracked: bool = True) -> "RecordReport":
    outcome = record_graph().start(start, run_id, tracked=tracked)
    if not isinstance(outcome, Finished) or outcome.state.report is None:
        raise RuntimeError(f"record run {run_id} finished without a report")
    return outcome.state.report


# ── the run's state ────────────────────────────────────────────────────

class RecordVerdict(Enum):
    RECORDED = "recorded and committed"
    DATABASE_PROBLEMS = "the database has problems; nothing was changed"
    PORT_BROKE = "renamed, but the port no longer verifies; nothing was committed"


class RecordReport(Result):
    verdict: RecordVerdict
    problems: tuple[ToolMessage, ...]
    renamed_in_bn6f: CommitHash | None
    comments_in_bn6f: CommitHash | None
    verification: VerifyReport | None
    commit: CommitHash | None
    port_rom_unchanged: bool = False     # renamed, but the port ROM stayed byte-identical: not re-verified


class RecordState(BaseModel):
    run_dir: Path
    symbols: tuple[SymbolName, ...]          # entries Claude wrote or updated
    renames: tuple[Rename, ...] = ()
    commit_message: str                      # in full, attribution lines included
    problems: tuple[ToolMessage, ...] = ()
    changed_before: tuple[Path, ...] = ()    # uncommitted already when the run began: not this run's to commit
    pending_renames: Path | None = None      # the deferred renames this run makes: emptied in its commit
    renamed_in_bn6f: CommitHash | None = None
    comments_in_bn6f: CommitHash | None = None
    port_before: str | None = None           # SHA-1 of the port ROM before the renames (None: it did not build)
    port_after: str | None = None            # and after them
    verification: VerifyReport | None = None
    commit: CommitHash | None = None
    report: RecordReport | None = None


workflow = Workflow[RecordState](RecordState, project=PROJECT)


# ── steps ──────────────────────────────────────────────────────────────

class CheckInput(Result):
    symbols: tuple[SymbolName, ...]
    renames: tuple[Rename, ...]
    run_dir: Path


class CheckOutput(Result):
    problems: tuple[ToolMessage, ...]
    changed_before: tuple[Path, ...]


@workflow.step
def check_entries(given: CheckInput) -> CheckOutput:
    """Check the database, that each symbol has an entry, and that renames have a confirmed or probable meaning;
    note what is uncommitted already (other work in the tree is never swept into this run's commit)."""
    changed_before = tuple(path for path in changed_files(RECORDED_PATHS)
                           if not (path.is_relative_to(DATABASE) and SymbolName(path.stem) in given.symbols))
    problems = list(check_database(LogPath(given.run_dir / "symdb.log")))
    for symbol in given.symbols:
        if entry(symbol) is None:
            problems.append(ToolMessage(f"{symbol}: no symbols/db entry"))
    for rename in given.renames:
        found = entry(rename.old)
        if found is None:
            problems.append(ToolMessage(f"{rename.old}: no symbols/db entry to rename"))
        elif found.status not in RENAMEABLE:
            problems.append(ToolMessage(f"{rename.old}: status {found.status.value}; "
                                        "hypotheses get comments only, not renames"))
    return CheckOutput(problems=tuple(problems), changed_before=changed_before)


class RenameInput(Result):
    renames: tuple[Rename, ...]
    run_dir: Path


class RenameOutput(Result):
    renamed_in_bn6f: CommitHash


class PortBuildInput(Result):
    run_dir: Path


class PortBeforeOutput(Result):
    port_before: str | None


@workflow.step
def build_port_before_renames(given: PortBuildInput) -> PortBeforeOutput:
    """Lift and build the port as it is, to compare the renamed one with byte for byte."""
    return PortBeforeOutput(port_before=port_rom_hash(given.run_dir / "port-before"))


class PortAfterOutput(Result):
    port_after: str | None


@workflow.step
def build_port_after_renames(given: PortBuildInput) -> PortAfterOutput:
    """Lift and build the renamed port; when its ROM is byte-identical to the one before, it behaves the same."""
    return PortAfterOutput(port_after=port_rom_hash(given.run_dir / "port-after"))


def port_rom_hash(log_dir: Path) -> str | None:
    """SHA-1 of the port ROM lifted and built from the main checkout now (None if it did not build)."""
    log_dir.mkdir(parents=True, exist_ok=True)
    built = lift_and_build(log_dir)
    return hashlib.sha1(built.rom.read_bytes()).hexdigest() if isinstance(built, BuiltRom) else None


@workflow.step
def rename_in_bn6f(given: RenameInput) -> RenameOutput:
    """Rename in bn6f (built once, ROM stays identical, bn6f commit) and in the port's code."""
    return RenameOutput(renamed_in_bn6f=rename_symbols(given.renames, LogPath(given.run_dir / "rename.log"),
                                                       run=current_run_id()))


class RefreshInput(Result):
    run_dir: Path


class RefreshOutput(Result):
    pass


@workflow.step
def refresh_pc_port_symbols_after_renames(given: RefreshInput) -> RefreshOutput:
    """Refresh the PC port's symbol overlay from the renamed bn6f (tools/import_symbols.sh, without building
    bn6f again)."""
    refresh_pc_port_symbols(LogPath(given.run_dir / "import_symbols.log"), build=False)
    return RefreshOutput()


class CommentsInput(Result):
    run_dir: Path
    renames: tuple[Rename, ...]


class CommentsOutput(Result):
    comments_in_bn6f: CommitHash | None


@workflow.step
def write_comments_into_bn6f(given: CommentsInput) -> CommentsOutput:
    """Write each entry's `// symdb:` block at its definition in bn6f (bn6f commit). bn6f is built here
    (ROM stays identical) unless renames follow: their build checks the comments too."""
    return CommentsOutput(comments_in_bn6f=write_bn6f_comments(LogPath(given.run_dir / "symdoc.log"),
                                                               build=not given.renames))


class RenderInput(Result):
    run_dir: Path


class RenderOutput(Result):
    pass


@workflow.step
def render_symbols(given: RenderInput) -> RenderOutput:
    """Regenerate symbols/SYMBOLS.md and symbols/symdb.sqlite."""
    render_database(LogPath(given.run_dir / "render.log"))
    return RenderOutput()


class ReverifyInput(Result):
    run_dir: Path


class ReverifyOutput(Result):
    verification: VerifyReport


@workflow.step
def reverify_port(given: ReverifyInput) -> ReverifyOutput:
    """Renames change the port's layout, not its behaviour: replay every route to make sure (a child verify run)."""
    run_id = f"{current_run_id()}-verify"
    run_dir = given.run_dir / run_id
    run_dir.mkdir(parents=True, exist_ok=True)
    start = VerifyState(run_dir=run_dir, functions=(), snapshots=None, routes=ALL_ROUTES, battle_code=False)
    return ReverifyOutput(verification=run_verify(start, run_id))


class CommitInput(Result):
    commit_message: str
    changed_before: tuple[Path, ...]
    pending_renames: Path | None


class CommitOutput(Result):
    commit: CommitHash


@workflow.step
def commit_records(given: CommitInput) -> CommitOutput:
    """Commit the database, the bn6f submodule pointer and the renamed port code locally (and the emptied
    list of deferred renames, when that is where this run's renames came from), holding the main tree's
    lock: convert runs commit there too, and an install freeze holds commits."""
    with held(MAIN_TREE):
        if given.pending_renames is not None:
            _ = given.pending_renames.write_text("")
        mine = tuple(path for path in changed_files(RECORDED_PATHS) if path not in given.changed_before)
        return CommitOutput(commit=commit_files(mine, given.commit_message))


class ReportInput(Result):
    problems: tuple[ToolMessage, ...]
    renamed_in_bn6f: CommitHash | None
    comments_in_bn6f: CommitHash | None
    port_before: str | None
    port_after: str | None
    verification: VerifyReport | None
    commit: CommitHash | None


class ReportOutput(Result):
    report: RecordReport


@workflow.step
def write_report(given: ReportInput) -> ReportOutput:
    """Say what was recorded, or why nothing was."""
    if given.problems:
        verdict = RecordVerdict.DATABASE_PROBLEMS
    elif given.commit is None:
        verdict = RecordVerdict.PORT_BROKE
    else:
        verdict = RecordVerdict.RECORDED
    return ReportOutput(report=RecordReport(verdict=verdict, problems=given.problems,
                                            renamed_in_bn6f=given.renamed_in_bn6f,
                                            comments_in_bn6f=given.comments_in_bn6f,
                                            verification=given.verification, commit=given.commit,
                                            port_rom_unchanged=given.port_before is not None
                                            and given.port_after == given.port_before))


# ── decisions ──────────────────────────────────────────────────────────

def problems_found(state: RecordState) -> bool:
    return bool(state.problems)


def clean_with_renames(state: RecordState) -> bool:
    return not state.problems and bool(state.renames)


def clean_without_renames(state: RecordState) -> bool:
    return not state.problems and not state.renames


def renames_requested(state: RecordState) -> bool:
    return bool(state.renames)


def no_renames_requested(state: RecordState) -> bool:
    return not state.renames


def symbols_were_renamed(state: RecordState) -> bool:
    return state.renamed_in_bn6f is not None


def nothing_was_renamed(state: RecordState) -> bool:
    return state.renamed_in_bn6f is None


def port_rom_unchanged(state: RecordState) -> bool:
    """The renamed port's ROM is byte-identical to the one before: the same program, nothing to re-verify."""
    return state.port_before is not None and state.port_after == state.port_before


def port_rom_changed(state: RecordState) -> bool:
    return not port_rom_unchanged(state)


def port_still_verified(state: RecordState) -> bool:
    return state.verification is not None and state.verification.verdict in ACCEPTED_VERDICTS


def port_no_longer_verified(state: RecordState) -> bool:
    return not port_still_verified(state)
