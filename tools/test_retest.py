"""tools/retest.py: who is tested again, what counts as a new failure, and which batch function is blamed."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import retest  # noqa: E402

FILES = {
    "a.c": """#include "game.h"

/* ── callee ── */
u32 typed_callee(u32 x) {
    return x + 1;
}

Next callee(void) {
    R0 = typed_callee(R0);
    RETURN_TO_CALLER();
}

/* ── direct_caller ── */
u32 typed_callee(u32 x);
static u32 twice(u32 x) {
    return typed_callee(typed_callee(x));
}

Next direct_caller(void) {
    R0 = twice(R0);
    RETURN_TO_CALLER();
}

/* ── guest_caller ── */
Next guest_caller(void) {
    GUEST_CALL(callee);
    RETURN_TO_CALLER();
}

/* ── bystander ── */
/* like typed_callee, but calls nothing */
Next bystander(void) {
    RETURN_TO_CALLER();
}
""",
    "whole.c": "Next loader(void) {\n    GUEST_CALL(direct_caller);\n    RETURN_TO_CALLER();\n}\n",
}


def test_callers_are_tested_again_too():
    assert retest.with_callers({"callee"}, FILES) == {"callee", "direct_caller", "guest_caller"}
    assert retest.with_callers({"direct_caller"}, FILES) == {"direct_caller", "loader"}
    assert retest.with_callers({"not_installed"}, FILES) == set()


def test_blame():
    # the caller outside the batch fails: the batch function it calls goes
    assert set(retest.blame({"direct_caller"}, {"callee"}, FILES)) == {"callee"}
    # both fail and both are new: the callee goes first
    assert set(retest.blame({"direct_caller", "callee"}, {"callee", "direct_caller"}, FILES)) == {"callee"}
    # its callee in the batch is fine: the function itself goes (an unwrap that lost a register)
    assert set(retest.blame({"direct_caller"}, {"callee", "direct_caller"}, FILES)) == {"direct_caller"}
    assert retest.blame({"bystander"}, {"callee"}, FILES) == {}
    # an entry in the middle of a function of the batch fails: that function goes
    two = {"b.c": '#include "game.h"\n\n/* ── first ── */\nNext first(void) {\n    RETURN_TO_CALLER();\n}\n\nNext loc_8000010(void) {\n    RETURN_TO_CALLER();\n}\n'}
    assert set(retest.blame({"loc_8000010"}, {"first"}, two)) == {"first"}


def test_blame_takes_the_callee_that_explains_most():
    part = "/* ── {0} ── */\nu32 t_{0}(u32 x) {{\n    return {1};\n}}\n\nNext {0}(void) {{\n    R0 = t_{0}(R0);\n    RETURN_TO_CALLER();\n}}\n\n"
    files = {"a.c": '#include "game.h"\n\n' + "".join(part.format(n, "+".join(f"t_{c}(x)" for c in cs.split()) or "x") for n, cs in (
        ("low", ""), ("other", ""), ("f1", "low other"), ("f2", "low"), ("f3", "other low"), ("top", "f1 other")))}
    batch = {"low", "other"}
    assert set(retest.blame({"f1", "f2", "f3"}, batch, files)) == {"low"}
    assert set(retest.blame({"f1", "top"}, batch, files)) in ({"low"}, {"other"})      # top waits for f1


def test_failure_counts():
    ok = "f ok (10 snapshots, 10 runs, 0 failures, 0 out-of-domain)\n1 functions, 0 failing"
    bad = "f FAIL (10 snapshots, 10 runs, 3 failures, 0 out-of-domain)\n1 functions, 1 failing"
    assert retest.failures(ok, 0) == 0
    assert retest.failures(bad, 1) == 3
    assert retest.failures("", -11) == retest.CRASH
    assert retest.failures(ok, -11) == retest.CRASH


def test_known_failures(tmp_path):
    f = tmp_path / "known.tsv"
    f.write_text("# head\nold\tcaptured\t2\ta reason\ngone\tfilled\t1\tanother\nuntested\tfilled\t1\tkept\n")
    now = {("old", "captured"): 2, ("new", "filled"): 1}
    assert retest.anew(now, retest.known(f)) == {("new", "filled"): 1}
    assert retest.anew({("old", "captured"): 3}, retest.known(f)) == {("old", "captured"): 3}     # it fails more often
    assert retest.anew({("old", "filled"): 1}, retest.known(f)) == {("old", "filled"): 1}         # on another kind of call
    retest.write_known(now, {"old", "gone", "new"}, f)
    assert f.read_text() == "# head\nnew\tfilled\t1\t?\nold\tcaptured\t2\ta reason\nuntested\tfilled\t1\tkept\n"


def test_the_list_has_reasons():
    for line in retest.KNOWN.read_text().splitlines():
        assert line.startswith("#") or (len(line.split("\t")) == 4 and line.split("\t")[3] not in ("", "?")), line


# ── an `ok` that stands on no call ──────────────────────────────────────────────────────────────────────────

LINE = "f                   ok    ({} snapshots, {} runs, 0 failures, {} out-of-domain)"


def test_calls_compared():
    import farm
    assert farm.compared(LINE.format(3, 6, 2)) == 4 and farm.compared(LINE.format(3, 3, 3)) == 0
    assert farm.compared(LINE.format(0, 0, 0)) == farm.compared("f ok") == 0
    assert retest.compared("\n".join([LINE.format(3, 3, 1), LINE.format(2, 2, 2), "1 functions, 0 failing"])) == 2


def fake_program(tmp_path, monkeypatch, line):
    """A difftest that says LINE for every folder of calls and passes."""
    import farm
    program = tmp_path / "difftest"
    program.write_text(f"#!/bin/sh\necho '{line}'\n[ \"$1\" = -L ] || echo '1 functions, 0 failing'\n")
    program.chmod(0o755)
    calls = tmp_path / "calls"
    (calls / "f").mkdir(parents=True)
    monkeypatch.setattr(retest, "PROGRAM", program)
    monkeypatch.setattr(farm, "DIFFTEST", str(program))
    monkeypatch.setattr(farm, "HOST", str(tmp_path))
    monkeypatch.setattr(farm, "FILL_CALLS", False)
    monkeypatch.setattr(farm, "handler_inputs", lambda: "")
    monkeypatch.setattr(farm, "find_lifted", lambda n: ("lifted", 0))
    monkeypatch.setattr(farm, "contract_of", lambda text: {})
    monkeypatch.setattr(farm, "compare_args", lambda c: (["r0"], []))
    monkeypatch.setattr(retest, "CALLS", {"captured": calls})
    monkeypatch.setattr(retest.layout, "read_game", lambda game_dir: {})
    return calls


def test_a_function_with_nothing_compared_fails_everywhere(tmp_path, monkeypatch):
    import farm
    import joint_test
    calls = fake_program(tmp_path, monkeypatch, LINE.format(2, 2, 2))
    counts, why = retest.test(["f", "no_calls"], 1)
    assert counts == {("f", retest.NOTHING): 1, ("no_calls", retest.NOTHING): 1}
    assert "out of domain" in why["f", retest.NOTHING] and why["no_calls", retest.NOTHING] == "it has no calls"
    assert retest.anew(counts, {("f", retest.NOTHING): 1}) == {("no_calls", retest.NOTHING): 1}
    ok, report = farm._difftest("f", str(calls), {}, str(tmp_path))
    assert not ok and "nothing was compared" in report
    assert set(joint_test.run_one("f", tmp_path / "x.so", "", tmp_path)) == {retest.NOTHING}


def test_a_function_with_a_call_compared_passes(tmp_path, monkeypatch):
    import farm
    import joint_test
    calls = fake_program(tmp_path, monkeypatch, LINE.format(2, 2, 1))
    assert retest.test(["f"], 1) == ({}, {})
    assert farm._difftest("f", str(calls), {}, str(tmp_path))[0]
    assert joint_test.run_one("f", tmp_path / "x.so", "", tmp_path)["captured"][0] == 0
