"""Tests of the mechanical steps' reuse and parallel preparation in tools/claude_batch.py:
python3 -m pytest tools/test_claude_batch_plan.py -q"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import claude_batch as cb  # noqa: E402
import struct_pass  # noqa: E402


def put(store: Path, part: str, old: str | None, **rec) -> None:
    (store / part).mkdir(parents=True)
    (store / part / "new_part.c").write_text("new\n")
    r = {"name": part, "passed": True, "installed": False, **rec}
    if old is not None:
        r["input_hash"] = struct_pass.input_hash(old)
    (store / part / "result.json").write_text(json.dumps(r))


def cand(store: Path, part: str, old: str, ran: list, ok: bool = True) -> cb.Cand:
    def run() -> bool:
        ran.append(part)
        return ok
    return cb.Cand([part], [old], store, run)


def test_reuse_needs_passed_not_installed_and_same_text(tmp_path):
    put(tmp_path, "a", "text a")
    put(tmp_path, "b", "text b", installed=True)
    put(tmp_path, "c", "text c", passed=False)
    put(tmp_path, "d", "text d")
    put(tmp_path, "e", None)                                  # an older result without the hash
    put(tmp_path, "f", "text f", taken_out=True)
    ran: list = []
    cs = [cand(tmp_path, p, "text " + p, ran) for p in "abcdef"]
    cs[3] = cand(tmp_path, "d", "text d changed", ran)       # the part's text changed since
    assert [c.reusable() for c in cs] == [True, False, False, False, False, False]
    assert cb.prepare_all(cs, 1) == [True] * 6
    assert ran == ["b", "c", "d", "e", "f"]                   # only "a" was not prepared again


def test_no_reuse_prepares_everything(tmp_path):
    put(tmp_path, "a", "x")
    ran: list = []
    cb.prepare_all([cand(tmp_path, "a", "x", ran)], 1, reuse=False)
    assert ran == ["a"]


def test_group_is_reused_only_when_every_part_is(tmp_path):
    put(tmp_path, "a", "x")
    put(tmp_path, "b", "y")
    g = cb.Cand(["a", "b"], ["x", "y"], tmp_path, lambda: True)
    assert g.reusable()
    assert not cb.Cand(["a", "b"], ["x", "y2"], tmp_path, lambda: True).reusable()
    assert not cb.Cand(["a", "z"], ["x", "y"], tmp_path, lambda: True).reusable()


def test_pick_order_is_ranked_order_in_parallel(tmp_path):
    ran: list = []
    names = [f"p{i}" for i in range(20)]
    bad = {"p1", "p4", "p5"}
    cs = [cb.Cand([n], ["t"], tmp_path, (lambda n=n: n not in bad)) for n in names]
    for w in (1, 4):
        picked: list[str] = []
        cb.pick_ranked(iter(cs), lambda c: True, lambda c: picked.append(c.parts[0]), lambda: len(picked) >= 6, w, False, "t")
        assert picked == ["p0", "p2", "p3", "p6", "p7", "p8"]


def test_pick_skips_unusable_and_stops_at_the_end(tmp_path):
    cs = [cb.Cand([f"p{i}"], ["t"], tmp_path, lambda: True) for i in range(5)]
    picked: list[str] = []
    cb.pick_ranked(iter(cs), lambda c: c.parts[0] != "p1", lambda c: picked.append(c.parts[0]), lambda: False, 1, False, "t")
    assert picked == ["p0", "p2", "p3", "p4"]


def test_prepare_hash_matches_text():
    assert struct_pass.input_hash("a") == struct_pass.input_hash("a") != struct_pass.input_hash("b")


def test_a_run_is_split_without_losing_a_function():
    names = [f"f{i}" for i in range(40)]
    parts = cb.split_run(names)
    assert len(parts) == cb.RUN_PROCESSES and sorted(sum(parts, [])) == sorted(names)
    assert cb.split_run(["one"]) == [["one"]]


def test_the_owner_of_a_parts_other_entry(tmp_path):
    (tmp_path / "a.c").write_text("/* ── A ── */\nNext A(void) {}\nNext loc_1(void) {}\n\n/* ── B ── */\nNext B(void) {}\n")
    assert cb.part_owners({"loc_1", "B", "elsewhere"}, tmp_path) == {"A", "B", "elsewhere"}
