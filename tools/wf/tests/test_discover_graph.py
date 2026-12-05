"""`wf discover`: the batch graph on throwaway repositories (a fake recomp with a fake bn6f repository whose commit
the fake recomp points at), the heavy steps (builds, the spare box, the symdb tool) stubbed. What matters is the
git: a run that stops anywhere before `land_branches` leaves master and recomp-fixes where they were, landing
fast-forwards both and can be run again, and it refuses when either moved."""
import subprocess
import zlib
from pathlib import Path

import pytest
import yaml

from wf.burr_typed import Finished, Paused
from wf.graphs import discover as graph
from wf.graphs.discover import (DiscoverState, DiscoverVerdict, DraftAnswer, JudgeAnswer, discover_graph)
from wf.tools import discover as d
from wf.tools import discover_remote as remote
from wf.tools.discover import JudgedSymbol
from wf.tools.discover_remote import RemoteIntervene, SuiteRow
from wf.tools.errors import ToolOutputError
from wf.types import BuiltRom, CommitHash, GuestAddress, LogPath, RomPath, SymbolName, ToolMessage

PROFILE = """# game 0..100 cycles 1 (a fake route profile)
08000100 500
08000200 900
08000300 900
08000400 5
08000500 0
08000600 700
08000700 700
"""
SYMBOLS = """# addr\tmode\tname
0x08000100\tthumb\tsub_8000100
0x08000200\tthumb\tsub_8000200
0x08000300\tthumb\tsub_8000300
0x08000400\tthumb\tsub_8000400
0x08000500\tthumb\tsub_8000500
0x08000600\tarm\tsub_8000600
0x08000700\tthumb\tnamed_8000700
0x08000800\tthumb\tsub_8000800
"""
SIZES = {0x08000100: 40, 0x08000200: 30, 0x08000300: 100, 0x08000400: 12, 0x08000500: 40, 0x08000600: 40,
         0x08000700: 40, 0x08000800: 40}


def git(path: Path, *arguments: str) -> str:
    done = subprocess.run(["git", "-C", str(path), *arguments], capture_output=True, text=True, check=True)
    return done.stdout.strip()


def commit_file(path: Path, relative: str, text: str, message: str) -> str:
    (path / relative).parent.mkdir(parents=True, exist_ok=True)
    (path / relative).write_text(text)
    git(path, "add", relative)
    git(path, "commit", "-q", "-m", message)
    return git(path, "rev-parse", "HEAD")


@pytest.fixture(autouse=True)
def git_identity(monkeypatch: pytest.MonkeyPatch) -> None:
    for name, value in (("NAME", "test"), ("EMAIL", "test@example.com")):
        monkeypatch.setenv(f"GIT_AUTHOR_{name}", value)
        monkeypatch.setenv(f"GIT_COMMITTER_{name}", value)


@pytest.fixture
def repo(tmp_path: Path) -> Path:
    """A recomp repository on master whose bn6f is a repository of its own on recomp-fixes (the commit the
    recomp's gitlink names), like the real pair."""
    main = tmp_path / "main"
    main.mkdir()
    git(main, "init", "-q", "-b", "master")
    bn6f = main / "bn6f"
    bn6f.mkdir()
    git(bn6f, "init", "-q", "-b", "recomp-fixes")
    bn6f_commit = commit_file(bn6f, "asm/code.s", "sub_8000100:\n", "bn6f first")
    commit_file(main, "tools/traces/coverage/beastsp.prof", PROFILE, "profile")
    commit_file(main, "symbols/imported_symbols.tsv", SYMBOLS, "symbols")
    commit_file(main, "symbols/db/existing.yaml", "name: existing\n", "an entry")
    commit_file(main, ".gitignore", "/roms\n", "ignore the BIOS directory (a worktree links it)")
    (main / "roms").mkdir()
    (main / "roms/gba_bios.bin").write_bytes(b"bios")
    git(main, "update-index", "--add", "--cacheinfo", f"160000,{bn6f_commit},bn6f")
    git(main, "commit", "-q", "-m", "bn6f pointer")
    return main


# ── pick ───────────────────────────────────────────────────────────────

def test_pick_is_deterministic_and_filters(repo: Path) -> None:
    def pick(**options: object) -> tuple[str, ...]:
        return tuple(item.name for item in d.pick_batch(prof=repo / "tools/traces/coverage/beastsp.prof",
                                                        symbols=repo / "symbols/imported_symbols.tsv",
                                                        database=repo / "symbols/db", sizes=SIZES, count=25,
                                                        **options))  # pyright: ignore[reportArgumentType]

    # most counted first (900, 900 by address, 700 is ARM so out, 500); 12 bytes, 0 hits, no sub_ name are out
    assert pick() == ("sub_8000200", "sub_8000300", "sub_8000100")
    assert pick() == pick()
    assert pick(exclude=("sub_8000200",)) == ("sub_8000300", "sub_8000100")
    assert tuple(item.name for item in d.pick_batch(prof=repo / "tools/traces/coverage/beastsp.prof",
                                                    symbols=repo / "symbols/imported_symbols.tsv",
                                                    database=repo / "symbols/db", sizes=SIZES, count=1)) == ("sub_8000200",)


def test_pick_skips_placeholders_with_an_entry_and_names_override(repo: Path) -> None:
    commit_file(repo, "symbols/db/sub_8000200.yaml", "name: sub_8000200\n", "a hypothesis entry")
    kwargs = dict(prof=repo / "tools/traces/coverage/beastsp.prof", symbols=repo / "symbols/imported_symbols.tsv",
                  database=repo / "symbols/db", sizes=SIZES, count=25)
    assert [item.name for item in d.pick_batch(**kwargs)] == ["sub_8000300", "sub_8000100"]  # pyright: ignore[reportArgumentType]
    chosen = d.pick_batch(names=("sub_8000100", "sub_8000200"), **kwargs)  # pyright: ignore[reportArgumentType]
    assert [item.name for item in chosen] == ["sub_8000100", "sub_8000200"]
    with pytest.raises(ToolOutputError, match="never enters"):
        _ = d.pick_batch(names=("sub_8000500",), **kwargs)  # pyright: ignore[reportArgumentType]
    with pytest.raises(ToolOutputError, match="not symbols"):
        _ = d.pick_batch(names=("sub_nothing",), **kwargs)  # pyright: ignore[reportArgumentType]


def test_picks_round_trip_through_the_tsv(repo: Path, tmp_path: Path) -> None:
    picks = d.pick_batch(prof=repo / "tools/traces/coverage/beastsp.prof", symbols=repo / "symbols/imported_symbols.tsv",
                         database=repo / "symbols/db", sizes=SIZES, count=2)
    d.write_picks(tmp_path / "picks.tsv", picks)
    assert d.read_picks(tmp_path / "picks.tsv") == picks


# ── the graph, stubbed ─────────────────────────────────────────────────

class Stubs:
    def __init__(self) -> None:
        self.suite_error: str | None = None
        self.suite_rows: tuple[SuiteRow, ...] = (SuiteRow(route="wander", status="0", result="OK"),)


def entry_text(name: str, address: int, status: str, runtime: bool = False, reproduce: str = "./wf intervene --function 0x1") -> str:
    evidence: list[dict[str, object]] = [{"method": "assembly-reading", "date": "2026-12-05", "detail": "read it"}]
    entry: dict[str, object] = {"name": name, "address": f"0x{address:08X}", "kind": "function", "previous_names": [],
                                "status": status, "summary": "does a thing",
                                "evidence": evidence}
    if runtime:
        evidence.append({"method": "runtime", "date": "2026-12-05", "detail": "skip changed OAM", "refs": ["build-wf-runs/x"],
                         "reproduce": reproduce, "result": "oam differs"})
    return yaml.safe_dump(entry, sort_keys=False)


@pytest.fixture
def stubs(monkeypatch: pytest.MonkeyPatch, repo: Path) -> Stubs:
    stub = Stubs()

    def elf_function_sizes(elf: Path) -> dict[int, int]:
        return SIZES

    def build_bn6f(repo: Path, bn6f: Path, log: Path) -> None:
        return None

    def elf_names(elf: Path) -> set[str]:
        return set()

    def check_symdb(tree: Path, repo: Path, log: Path, pending: Path | None) -> tuple[ToolMessage, ...]:
        return ()

    def refresh_main(repo: Path, log: Path) -> None:
        return None

    monkeypatch.setattr(d, "elf_function_sizes", elf_function_sizes)
    monkeypatch.setattr(d, "build_bn6f", build_bn6f)
    monkeypatch.setattr(d, "elf_names", elf_names)
    monkeypatch.setattr(d, "check_symdb", check_symdb)
    monkeypatch.setattr(d, "refresh_main", refresh_main)

    def stage_bn6f(tree: Path, bn6f: Path, repo: Path, run_id: str, renames: object, start: str, log: Path) -> d.Bn6fStage:
        _ = commit_file(bn6f, "asm/code.s", "sub_8000100:\n// symdb: comments\n", "comments and renames")
        return d.Bn6fStage(commit=CommitHash(git(bn6f, "rev-parse", "HEAD")), comments=None, renamed=None)

    def run_tool(tree: Path, command: list[str], log: Path, repo: Path | None = None) -> subprocess.CompletedProcess[str]:
        if "export_imported_symbols.py" in command[1]:
            (tree / "symbols/imported_symbols.tsv").write_text(SYMBOLS + "# exported\n")
        return subprocess.CompletedProcess(command, 0, "", "")

    def lift_and_build(log_dir: Path, tree: Path, bn6f: Path | None = None, difftest: bool = True) -> BuiltRom:
        out = tree / "cport/build-wf"
        out.mkdir(parents=True, exist_ok=True)
        _ = (out / "bn6f_lifted.gba").write_bytes(b"rom")
        _ = (out / "bn6f_lifted.elf").write_bytes(b"elf")
        return BuiltRom(rom=RomPath(out / "bn6f_lifted.gba"), difftest=out / "none", seconds=0.0, log=LogPath(log_dir / "build.log"))

    def run_interventions(spare: remote.Spare, repo: Path, picks: tuple[d.Pick, ...], run_id: str, run_dir: Path,
                          frames: int, jobs: int) -> RemoteIntervene:
        (run_dir / "intervene").mkdir()
        (run_dir / "routes.tsv").write_text("".join(f"0x{pick.address:08X}\tbeastsp_r3\t4\t\n" for pick in picks))
        return RemoteIntervene(pilot_run="intervene-pilot-x", local_dir=run_dir / "intervene", routes=run_dir / "routes.tsv")

    def run_suite(spare: remote.Spare, repo: Path, rom: Path, elf: Path, run_id: str, run_dir: Path, jobs: int) -> tuple[SuiteRow, ...]:
        assert rom.read_bytes() == b"rom" and elf.read_bytes() == b"elf" and rom.with_suffix(".elf") == elf
        if stub.suite_error:
            raise ToolOutputError(stub.suite_error)
        return stub.suite_rows

    monkeypatch.setattr(d, "stage_bn6f", stage_bn6f)
    monkeypatch.setattr(d, "run_tool", run_tool)
    monkeypatch.setattr(graph, "lift_and_build", lift_and_build)
    monkeypatch.setattr(remote, "run_interventions", run_interventions)
    monkeypatch.setattr(remote, "run_suite", run_suite)
    return stub


def tree_of(paused: Paused) -> Path:
    assert isinstance(paused.request, graph.DraftRequest)
    return paused.request.recomp_tree


def start(repo: Path, tmp_path: Path, run_id: str) -> Paused:
    (tmp_path / run_id).mkdir()
    outcome = discover_graph().start(DiscoverState(run_dir=tmp_path / run_id, repo=repo, count=2, spare="local"), run_id)
    assert isinstance(outcome, Paused)
    return outcome


def answer_draft(run_id: str, tree: Path) -> Paused:
    """What Claude does at the draft pause point: write one entry per pick into the worktree and list them."""
    (tree / "symbols/db/screen_drawThing_8000200.yaml").write_text(entry_text("screen_drawThing_8000200", 0x08000200, "probable"))
    (tree / "symbols/db/sub_8000300.yaml").write_text(entry_text("sub_8000300", 0x08000300, "hypothesis"))
    outcome = discover_graph().resume(run_id, DraftAnswer(files=("symbols/db/screen_drawThing_8000200.yaml",
                                                                 "symbols/db/sub_8000300.yaml")))
    assert isinstance(outcome, Paused)
    return outcome


def answer_judge(run_id: str, tree: Path) -> Finished[DiscoverState] | Paused:
    (tree / "symbols/db/screen_drawThing_8000200.yaml").write_text(
        entry_text("screen_drawThing_8000200", 0x08000200, "confirmed", runtime=True))
    (tree / "symbols/db/sub_8000300.yaml").write_text(entry_text("sub_8000300", 0x08000300, "hypothesis", runtime=True))
    return discover_graph().resume(run_id, JudgeAnswer(symbols=(
        JudgedSymbol(symbol=SymbolName("sub_8000200"), verdict="confirmed"),
        JudgedSymbol(symbol=SymbolName("sub_8000300"), verdict="hypothesis")), runtime_evidence_added=True))


def refs(repo: Path) -> tuple[str, str]:
    return git(repo, "rev-parse", "master"), git(repo / "bn6f", "rev-parse", "recomp-fixes")


def test_draft_and_judge_are_pause_points_with_their_answer_types(repo: Path, stubs: Stubs, tmp_path: Path) -> None:
    paused = start(repo, tmp_path, "discover-t1")
    assert paused.step == "draft_entries" and paused.answer_type is DraftAnswer
    request = paused.request
    assert isinstance(request, graph.DraftRequest)
    assert request.recomp_tree == repo / "build-wf-worktrees/discover-t1"
    assert str(request.recomp_tree) in request.describe() and "symbols/db/NAME.yaml" in request.describe()
    assert [pick.name for pick in request.picks] == ["sub_8000200", "sub_8000300"]
    assert (tmp_path / "discover-t1/picks.tsv").exists()
    judge = answer_draft("discover-t1", request.recomp_tree)
    assert judge.step == "judge_results" and judge.answer_type is JudgeAnswer
    assert isinstance(judge.request, graph.JudgeRequest)
    assert "0x08000200" in judge.request.results_text and "beastsp_r3" in judge.request.results_text


def test_a_draft_that_misses_a_pick_is_refused_with_the_list(repo: Path, stubs: Stubs, tmp_path: Path) -> None:
    paused = start(repo, tmp_path, "discover-t2")
    tree = tree_of(paused)
    (tree / "symbols/db/screen_drawThing_8000200.yaml").write_text(entry_text("screen_drawThing_8000200", 0x08000200, "confirmed"))  # pyright: ignore[reportUnknownArgumentType]
    with pytest.raises(ToolOutputError, match="sub_8000300 .*no entry listed|status confirmed"):
        _ = discover_graph().resume("discover-t2", DraftAnswer(files=("symbols/db/screen_drawThing_8000200.yaml",)))
    assert discover_graph().waiting("discover-t2") is not None   # still waiting: answer again


def test_a_judge_answer_that_does_not_fit_its_entries_is_refused(repo: Path, stubs: Stubs, tmp_path: Path) -> None:
    paused = start(repo, tmp_path, "discover-t3")
    tree = tree_of(paused)
    _ = answer_draft("discover-t3", tree)
    # the entries still have no runtime evidence
    with pytest.raises(ToolOutputError, match="no evidence item with method runtime"):
        _ = discover_graph().resume("discover-t3", JudgeAnswer(symbols=(
            JudgedSymbol(symbol=SymbolName("sub_8000200"), verdict="probable"),
            JudgedSymbol(symbol=SymbolName("sub_8000300"), verdict="hypothesis")), runtime_evidence_added=True))
    with pytest.raises(ToolOutputError, match="runtime_evidence_added is false"):
        _ = discover_graph().resume("discover-t3", JudgeAnswer(symbols=(), runtime_evidence_added=False))


def test_a_judged_rename_moves_the_entry_and_a_hypothesis_goes_back_to_its_placeholder(repo: Path, stubs: Stubs,
                                                                                       tmp_path: Path) -> None:
    paused = start(repo, tmp_path, "discover-t4")
    tree = tree_of(paused)
    _ = answer_draft("discover-t4", tree)
    (tree / "symbols/db/screen_drawThing_8000200.yaml").write_text(entry_text("screen_drawThing_8000200", 0x08000200, "probable", runtime=True))
    drafted_hypothesis = entry_text("sub_8000300", 0x08000300, "hypothesis", runtime=True)
    (tree / "symbols/db/sub_8000300.yaml").write_text(drafted_hypothesis)
    outcome = discover_graph().resume("discover-t4", JudgeAnswer(symbols=(
        JudgedSymbol(symbol=SymbolName("sub_8000200"), verdict="rename", new_name=SymbolName("screen_fadeIn_8000200")),
        JudgedSymbol(symbol=SymbolName("sub_8000300"), verdict="hypothesis")), runtime_evidence_added=True))
    assert isinstance(outcome, Finished)               # the stubbed stages ran on to the landing
    assert not (repo / "symbols/db/screen_drawThing_8000200.yaml").exists()
    moved = d.read_entry(repo / "symbols/db/screen_fadeIn_8000200.yaml")
    assert moved["name"] == "screen_fadeIn_8000200" and moved["status"] == "probable"
    kept = d.read_entry(repo / "symbols/db/sub_8000300.yaml")
    assert kept["name"] == "sub_8000300" and kept["status"] == "hypothesis"
    assert (tmp_path / "discover-t4/pending_renames.txt").read_text() == "sub_8000200 screen_fadeIn_8000200\n"


def test_a_rename_the_judge_already_moved_to_its_new_file_is_taken_as_it_is(repo: Path, stubs: Stubs,
                                                                             tmp_path: Path) -> None:
    # batch 46: the judge renamed sub_804AA58's entry file itself, and judge_results stopped with
    # FileNotFoundError on the drafted file
    paused = start(repo, tmp_path, "discover-t4b")
    tree = tree_of(paused)
    _ = answer_draft("discover-t4b", tree)
    (tree / "symbols/db/screen_drawThing_8000200.yaml").unlink()
    (tree / "symbols/db/screen_fadeIn_8000200.yaml").write_text(entry_text("screen_fadeIn_8000200", 0x08000200, "probable", runtime=True))
    (tree / "symbols/db/sub_8000300.yaml").write_text(entry_text("sub_8000300", 0x08000300, "probable", runtime=True))
    outcome = discover_graph().resume("discover-t4b", JudgeAnswer(symbols=(
        JudgedSymbol(symbol=SymbolName("sub_8000200"), verdict="rename", new_name=SymbolName("screen_fadeIn_8000200")),
        JudgedSymbol(symbol=SymbolName("sub_8000300"), verdict="probable")), runtime_evidence_added=True))
    assert isinstance(outcome, Finished)
    moved = d.read_entry(repo / "symbols/db/screen_fadeIn_8000200.yaml")
    assert moved["name"] == "screen_fadeIn_8000200" and moved["status"] == "probable"
    assert not (repo / "symbols/db/screen_drawThing_8000200.yaml").exists()


def run_to_the_suite(repo: Path, tmp_path: Path, run_id: str) -> Path:
    paused = start(repo, tmp_path, run_id)
    tree = tree_of(paused)
    _ = answer_draft(run_id, tree)
    return tree


def test_a_run_stopped_before_land_leaves_master_and_recomp_fixes_where_they_were(repo: Path, stubs: Stubs,
                                                                                    tmp_path: Path) -> None:
    before = refs(repo)
    tree = run_to_the_suite(repo, tmp_path, "discover-t5")
    stubs.suite_error = "the spare is unreachable"
    with pytest.raises(ToolOutputError, match="unreachable"):
        _ = answer_judge("discover-t5", tree)
    assert refs(repo) == before
    assert git(repo, "rev-parse", "discover/discover-t5") != before[0]      # the work is on the branch
    assert git(repo / "bn6f", "rev-parse", "discover/discover-t5") != before[1]
    # the commit has the entries, the bn6f pointer at the bn6f branch, and not the links or the worktree's own bn6f
    changed = git(repo, "diff", "--name-status", "master", "discover/discover-t5").splitlines()
    assert "A\tsymbols/db/screen_drawThing_8000200.yaml" in changed and "M\tbn6f" in changed
    assert "M\tsymbols/imported_symbols.tsv" in changed
    assert git(repo, "ls-tree", "discover/discover-t5", "bn6f").split()[0] == "160000"
    assert git(repo, "ls-tree", "discover/discover-t5", "bn6f").split()[2] == git(repo / "bn6f", "rev-parse", "discover/discover-t5")


def test_a_failing_suite_ends_the_run_with_a_report_and_lands_nothing(repo: Path, stubs: Stubs, tmp_path: Path) -> None:
    before = refs(repo)
    stubs.suite_rows = (SuiteRow(route="wander", status="0", result="OK"), SuiteRow(route="story1", status="1", result="FAIL"))
    tree = run_to_the_suite(repo, tmp_path, "discover-t6")
    outcome = answer_judge("discover-t6", tree)
    assert isinstance(outcome, Finished)
    report = outcome.state.report
    assert report is not None and report.verdict is DiscoverVerdict.SUITE_FAILED and report.suite_failed == ("story1",)
    assert refs(repo) == before and report.moved == ()


def test_land_fast_forwards_both_refs_and_a_rerun_after_a_stop_finishes_the_job(repo: Path, stubs: Stubs, tmp_path: Path) -> None:
    before = refs(repo)
    tree = run_to_the_suite(repo, tmp_path, "discover-t7")
    stubs.suite_error = "the spare is unreachable"
    with pytest.raises(ToolOutputError):
        _ = answer_judge("discover-t7", tree)
    stubs.suite_error = None
    outcome = discover_graph().retry("discover-t7")           # resumes at the suite, the last finished step was stage_recomp
    assert isinstance(outcome, Finished)
    report = outcome.state.report
    assert report is not None and report.verdict is DiscoverVerdict.LANDED
    assert report.moved == ("bn6f recomp-fixes", "master")
    master, fixes = refs(repo)
    assert master == report.recomp_commit and fixes == report.bn6f_commit
    assert master != before[0] and fixes != before[1]
    assert git(repo, "ls-tree", "master", "bn6f").split()[2] == fixes
    assert git(repo / "bn6f", "rev-parse", "HEAD") == fixes                          # the live checkout followed
    assert (repo / "symbols/db/screen_drawThing_8000200.yaml").exists()
    assert not (repo / "build-wf-worktrees/discover-t7").exists() and not (repo / "build-wf-worktrees/discover-t7-bn6f").exists()
    assert git(repo, "branch", "--list", "discover/*") == "" and git(repo / "bn6f", "branch", "--list", "discover/*") == ""


def test_land_twice_is_a_no_op_the_second_time(repo: Path, stubs: Stubs, tmp_path: Path) -> None:
    tree = run_to_the_suite(repo, tmp_path, "discover-t8")
    stubs.suite_error = "stop before land"
    with pytest.raises(ToolOutputError):
        _ = answer_judge("discover-t8", tree)
    first = d.land(repo, "discover-t8")
    second = d.land(repo, "discover-t8")
    assert first.moved == ("bn6f recomp-fixes", "master") and second.moved == ()
    assert first.master == second.master and first.bn6f == second.bn6f


def test_land_with_only_bn6f_moved_finishes_master(repo: Path, stubs: Stubs, tmp_path: Path) -> None:
    """A land that stopped between the two fast-forwards: the rerun does the one that is left."""
    tree = run_to_the_suite(repo, tmp_path, "discover-t9")
    stubs.suite_error = "stop before land"
    with pytest.raises(ToolOutputError):
        _ = answer_judge("discover-t9", tree)
    git(repo / "bn6f", "merge", "--ff-only", "-q", "discover/discover-t9")
    assert d.land(repo, "discover-t9").moved == ("master",)


def test_land_refuses_when_master_moved_and_changes_nothing(repo: Path, stubs: Stubs, tmp_path: Path) -> None:
    tree = run_to_the_suite(repo, tmp_path, "discover-t10")
    stubs.suite_error = "stop before land"
    with pytest.raises(ToolOutputError):
        _ = answer_judge("discover-t10", tree)
    _ = commit_file(repo, "notes.txt", "someone else's work\n", "master moved")
    before = refs(repo)
    with pytest.raises(d.LandRefused, match="master is not an ancestor"):
        _ = d.land(repo, "discover-t10")
    assert refs(repo) == before


def test_land_refuses_when_recomp_fixes_moved_even_if_master_is_fine(repo: Path, stubs: Stubs, tmp_path: Path) -> None:
    tree = run_to_the_suite(repo, tmp_path, "discover-t11")
    stubs.suite_error = "stop before land"
    with pytest.raises(ToolOutputError):
        _ = answer_judge("discover-t11", tree)
    _ = commit_file(repo / "bn6f", "asm/other.s", "x\n", "recomp-fixes moved")
    before = refs(repo)
    with pytest.raises(d.LandRefused, match="recomp-fixes is not an ancestor"):
        _ = d.land(repo, "discover-t11")
    assert refs(repo) == before            # master was not fast-forwarded either


def test_a_stage_run_again_begins_from_the_judged_state(repo: Path, stubs: Stubs, tmp_path: Path) -> None:
    trees = d.open_worktrees(repo, "discover-t12")
    (trees.recomp / "symbols/db").mkdir(parents=True, exist_ok=True)
    (trees.recomp / "symbols/db/a.yaml").write_text("name: a\n")
    snapshot = d.snapshot_worktree(trees.recomp, "discover-t12/judged")
    (trees.recomp / "symbols/db/a.yaml").write_text("name: a, edited by a stage that died\n")
    (trees.recomp / "symbols/imported_symbols.tsv").write_text("garbage\n")
    (trees.recomp / "cport.c").write_text("half done\n")
    d.restore_worktree(trees.recomp, snapshot, trees.bn6f)
    assert (trees.recomp / "symbols/db/a.yaml").read_text() == "name: a\n"
    assert (trees.recomp / "symbols/imported_symbols.tsv").read_text() == SYMBOLS
    assert not (trees.recomp / "cport.c").exists()
    assert (trees.recomp / "bn6f").is_symlink() and (trees.recomp / "bn6f").resolve() == trees.bn6f.resolve()
    assert (trees.recomp / "roms").is_symlink()           # linked to the main checkout's, ignored, never staged
    assert (trees.bn6f / "asm/code.s").exists()          # reset --hard did not follow the link into bn6f


# ── the spare box, on this machine ─────────────────────────────────────

def test_wait_for_asks_the_process_and_reports_its_exit_status(monkeypatch: pytest.MonkeyPatch, tmp_path: Path) -> None:
    monkeypatch.setenv("HOME", str(tmp_path))
    (tmp_path / "recomp").mkdir()
    def no_sleep(seconds: float) -> None:
        return None

    monkeypatch.setattr(remote.time, "sleep", no_sleep)
    spare = remote.Spare(host="local")
    pid = remote.start_detached(spare, "sleep 1; exit 3", "work/job.log")
    assert remote.wait_for(spare, pid, "work/job.log") == "3"
    ok = remote.start_detached(spare, "echo hello", "work/ok.log")
    remote.wait_for_success(spare, ok, "work/ok.log")
    assert (tmp_path / "recomp/work/ok.log").read_text().strip() == "hello"
    with pytest.raises(ToolOutputError, match="status 3"):
        remote.wait_for_success(spare, pid, "work/job.log")


def test_the_suite_summary_is_read_as_rows() -> None:
    rows = remote.parse_summary("wander\t0\tOK 8000 frames\nstory1\t1\tFAIL at 400\n")
    assert [(row.route, row.passed) for row in rows] == [("wander", True), ("story1", False)]


def test_the_intervention_script_picks_routes_then_runs_the_pilot_on_those_that_got_one() -> None:
    picks = (d.Pick(name=SymbolName("sub_8000100"), address=GuestAddress(0x08000100), size=40, hits=1),)
    script = remote.remote_intervene_script(picks, 120, 16, "build-wf-runs/discover-x")
    assert "./wf intervene-routes 0x08000100 > build-wf-runs/discover-x/routes.tsv" in script
    assert "--only %s@%s" in script and "--random 0" in script and "--jobs 16" in script and '[ -n "$only" ] || exit 0' in script


# ── screenshots ────────────────────────────────────────────────────────

def test_the_first_differing_frames_are_kept_as_png_and_the_ppms_go(tmp_path: Path) -> None:
    from wf.tools import intervene as it
    base, patched = tmp_path / "base", tmp_path / "patched"
    base.mkdir()
    patched.mkdir()
    for frame in (2, 4, 6, 8, 16, 36, 64, 66, 70):
        pixels = bytes([frame % 250, 0, 0]) * 4
        other = pixels if frame < 6 else bytes([9, 9, 9]) + pixels[3:]
        for folder, data in ((base, pixels), (patched, other)):
            (folder / f"frame_{frame:06d}.ppm").write_bytes(b"P6\n2 2\n255\n" + data)
    first = it.AnchorDiff(name="screen", kind="screen", first_frame=6, differing_frames=5, size=5, unit="pixels")
    it._prune_shots(base, patched, (first,))  # pyright: ignore[reportPrivateUsage]
    assert list(base.glob("*.ppm")) == [] and list(patched.glob("*.ppm")) == []
    assert sorted(path.name for path in base.glob("*.png")) == ["baseline_000006.png", "baseline_000016.png",
                                                                 "baseline_000036.png", "baseline_000066.png"]  # +0, +10, +30, +60
    assert sorted(path.name for path in patched.glob("compare_*.png")) == [
        "compare_000006.png", "compare_000016.png", "compare_000036.png", "compare_000066.png"]
    png = (patched / "compare_000006.png").read_bytes()
    assert png[:8] == b"\x89PNG\r\n\x1a\n"
    width, height = int.from_bytes(png[16:20], "big"), int.from_bytes(png[20:24], "big")
    assert (width, height) == (6, 2)                                       # baseline | patched | difference
    body = png[png.index(b"IDAT") + 4:png.index(b"IDAT") + 4 + int.from_bytes(png[png.index(b"IDAT") - 4:png.index(b"IDAT")], "big")]
    assert len(zlib.decompress(body)) == height * (1 + width * 3)


def test_a_run_whose_screen_never_differs_keeps_no_images(tmp_path: Path) -> None:
    from wf.tools import intervene as it
    base, patched = tmp_path / "base", tmp_path / "patched"
    base.mkdir()
    patched.mkdir()
    for folder in (base, patched):
        (folder / "frame_000002.ppm").write_bytes(b"P6\n1 1\n255\n\x00\x00\x00")
    it._prune_shots(base, patched, ())  # pyright: ignore[reportPrivateUsage]
    assert list(base.iterdir()) == [] and list(patched.iterdir()) == []


# ── symdb --pending-renames ────────────────────────────────────────────

def test_symdb_check_accepts_an_entry_named_for_a_rename_bn6f_has_not_had_yet() -> None:
    import symdb  # tools/symdb.py (wf.repo puts tools/ on the path)

    class NoTree:
        def exists(self, path: str) -> bool:
            return True

    def entry(name: str, previous: list[str]) -> dict[str, object]:
        return {"_file": f"symbols/db/{name}.yaml", "name": name, "address": "0x08000100", "kind": "function",
                "status": "probable", "previous_names": previous, "_has": list(symdb.REQUIRED), "_evidence": [("runtime", True)]}

    syms = {"sub_8000100": 0x08000100}
    wanted = [entry("screen_fadeIn_8000100", [])]
    assert [p.message for p in symdb.problems(wanted, syms, NoTree(), {})] == ["screen_fadeIn_8000100 is not a symbol of bn6f.elf"]  # pyright: ignore[reportArgumentType]
    assert symdb.problems(wanted, syms, NoTree(), {"screen_fadeIn_8000100": "sub_8000100"}) == []  # pyright: ignore[reportArgumentType]
    again = [entry("screen_fadeIn_8000100", ["sub_8000100"])]
    assert symdb.problems(again, syms, NoTree(), {"screen_fadeIn_8000100": "sub_8000100"}) == []  # pyright: ignore[reportArgumentType]
    wrong = {"sub_8000100": 0x08000999}
    assert "which becomes" in symdb.problems(wanted, wrong, NoTree(), {"screen_fadeIn_8000100": "sub_8000100"})[0].message  # pyright: ignore[reportArgumentType]
    _ = ToolMessage
