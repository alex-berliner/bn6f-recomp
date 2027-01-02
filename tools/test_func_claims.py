"""tools/func_claims.py: the expressions over one call, the verdicts and what each rule refuses. No model, no game files
except the last test, which is skipped without the recorded calls."""
import ast
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import func_claims as fc  # noqa: E402

OBJ = 0x02036870
SOUND, SPAWN = 0x08000100, 0x08000200


@pytest.fixture(autouse=True)
def small_world(monkeypatch):
    monkeypatch.setattr(fc, "structs", lambda: {"Obj": {"Timer": (0x20, 2), "Action": (9, 1), "Ptr": (0x4C, 4)}, "Game": {"Mode": (0, 1)}})
    monkeypatch.setattr(fc, "singles", lambda: {"Game": 0x02001B80})
    monkeypatch.setattr(fc, "bases", lambda s: frozenset({OBJ, OBJ + 0x100}) if s == "Obj" else frozenset())
    monkeypatch.setattr(fc, "symbols", lambda: {"Sound": SOUND, "Spawn": SPAWN, "eEventFlags": 0x02001C88})


def call(before=(), after=(), regs=(), calls=(), out=(), flags=0):
    c = fc.Call("x", {"regs": [*regs, *[0] * (15 - len(regs))], "out": [*out, *[0] * (13 - len(out))], "calls": list(calls), "mem": [], "flags": flags, "path": ""})
    mem, new = dict(before), dict(after)
    c._after = new
    c.byte = lambda a, phase: new.get(a, mem.get(a, 0)) if phase else mem.get(a, 0)
    return c


def val(text, c):
    return fc.value(ast.parse(text, mode="eval"), c)


R5 = (0, 0, 0, 0, 0, OBJ)


def test_memory_before_and_after():
    c = call({OBJ + 0x20: 5, OBJ + 9: 4}, {OBJ + 0x20: 4}, R5)
    assert val("after(Obj(r5).Timer) == Obj(r5).Timer - 1", c)
    assert val("changed(Obj(r5).Timer) and unchanged(Obj(r5).Action)", c)
    assert val("only(Obj(r5), Timer)", c) and not val("only(Obj(r5), Action)", c)
    assert val("stores()", c) == 1


def test_calls_arguments_results():
    c = call(regs=R5, calls=[[SOUND, 0, 0, [0x8B] + [0] * 7, [1] * 8, 0], [SOUND, 0, 0, [7] + [0] * 7, None, 0]])
    assert val("calls(Sound) == 2 and arg(Sound, 0) == 0x8B and any_arg(Sound, 0, 7) and result(Sound, 0) == 1", c)
    with pytest.raises(fc.Undefined):
        val("result(Spawn, 0)", c)


def test_a_wrong_name_is_an_error_also_when_nothing_was_called():
    for bad in ("calls(NoSuch) == 0", "arg(NoSuch, 0) == 1", "1 == 2 and Obj(r5).NoField == 1", "nothing", "Obj.Timer == 1", "open(1)"):
        assert "error" in fc.run("x", [{"when": "1", "then": bad}])[0], bad


def test_a_register_that_is_no_object_proves_nothing():
    c = call({}, {}, (0x1234, 0, 0, 0, 0, OBJ))
    when, then = ast.parse("1", mode="eval"), ast.parse("Obj(r0).Timer == 0", mode="eval")
    assert fc.holds(when, then, c) == 0             # false, not true by luck
    assert fc.holds(then, when, c) == -1            # and as a condition never met


def test_negative_numbers_and_flags():
    c = call({OBJ + 9: 0xFF}, {}, R5, flags=0b0100)
    assert val("Obj(r5).Action == -1 and signed(Obj(r5).Action, 8) == -1 and s8(r5 + 9) == -1", c)
    assert val("out(Z)", c) == 1 and val("out(N)", c) == 0


def record(n=4, ok=4, rnd=1, others=(8, 0), b=None):
    return {"when": "1", "then": "1", "claim": 0, "round": rnd, "A": [n, ok], "B": b or [n, ok], "miss": [], "others": list(others)}


def a_test(recs, like=0, anyone=0):
    return {"predictions": recs, "calls": 8, "sources": 2, "tried": {"like": 8, "near": 8, "any": 8}, "pass": {"like": ["a"] * like, "near": [], "any": ["b"] * anyone}}


def test_verdicts():
    assert fc.verdict(record()) == "held" and fc.verdict(record(ok=3)) == "failed" and fc.verdict(record(0, 0)) == "unseen"
    assert fc.verdict(record(4, 1, rnd=2, b=[4, 4])) == "failed"        # a contradicting call of either half refutes
    assert fc.verdict(record(4, 4, rnd=2, b=[0, 0])) == "unseen"        # a corrected prediction needs calls of half B


def test_outcomes():
    assert fc.outcome(a_test([record()])) == "held"
    assert fc.outcome(a_test([record(), record(ok=3)])) == "refuted"
    assert fc.outcome(a_test([record()], like=3)) == "vacuous"
    assert fc.outcome(a_test([record()], like=2, anyone=3)) == "vacuous"
    assert fc.outcome(a_test([record(others=(8, 8))])) == "vacuous"
    assert fc.outcome(a_test([record(0, 0)])) == "nothing"


def test_decide_needs_the_reader_and_two_calls():
    c = {"summary": "Ends the attack.", "outcome": "held", "test": a_test([record()]), "review": {"covers": "yes", "untested": [], "contradicted": ""}, "wrong": [], "wrong_remarks": []}
    assert fc.decide("x", c)[0] == "confirmed"
    assert fc.decide("x", {k: v for k, v in c.items() if k != "wrong_remarks"})[1] == "text not compared"
    assert fc.decide("x", {**c, "wrong": ["r2 is 1, not 4"]})[0] == "probable"
    assert fc.decide("x", {**c, "review": {"covers": "yes", "untested": ["a tail call"]}})[0] == "probable"
    ai = {**c, "predictions": [{"when": "1", "then": "after(AIAttackVars(r7).AttackElement) == 4"}]}
    assert fc.decide("x", {**ai, "summary": "Attack step: sets AttackElement to 4 and a timer."})[0] == "confirmed"
    assert fc.decide("x", {**ai, "summary": "Stages an attack of element 4."})[0] == "probable"
    assert fc.decide("x", {**c, "review": {"covers": "mostly", "summary": "Sets the byte at r7+6 to 0 when the byte at r7+2 is zero."}})[0] == "probable"
    assert fc.decide("x", {**c, "test": {**c["test"], "calls": 1}})[0] == "probable"
    assert fc.decide("x", {**c, "review": {"covers": "no"}})[0] == "probable"
    assert fc.decide("x", {**c, "review": {"covers": "yes", "contradicted": "it writes Timer"}})[0] == "probable"
    assert fc.decide("x", {**c, "review": {"covers": "mostly", "summary": ""}})[0] == "probable"
    assert fc.decide("x", {**c, "outcome": "refuted"})[0] == "probable"


def test_damaged_reply_keeps_the_whole_objects():
    assert [x["function"] for x in fc.rows_of('[{"function": "a", "predictions": []}, {"function": "b", "pred')] == ["a"]


def test_made_up_calls_are_not_play(tmp_path, monkeypatch):
    monkeypatch.setattr(fc, "SNAPS", tmp_path)
    (tmp_path / "f").mkdir()
    for n in ("snap_synth_0.bin", "snap_fill_1.bin", "snap_story2_0.bin", "snap_story2_0.exit.bin", "snap_menus3_4.bin"):
        (tmp_path / "f" / n).write_bytes(b"")
    assert [p.name for p in fc.captured("f")] == ["snap_menus3_4.bin", "snap_story2_0.bin"]


def test_the_fourth_round_splits_the_calls_anew():
    old_b = {k for k in range(40) if not fc.in_a(k, 2)}
    new_b = {k for k in range(40) if not fc.in_a(k, 3)}
    assert len(new_b) == len(old_b) == 20 and len(new_b & old_b) == 10


def test_a_lowered_entry_retires_its_refuted_set():
    e = {"open_questions": ["Calls recorded by X contradict a prediction (...)", "other"], "evidence": [{"method": "runtime", "predictions": [1]}, {"method": "x"}]}
    fc.retire(e)
    assert e["open_questions"] == ["other"] and e["evidence"] == [{"method": "runtime", "refuted_predictions": [1]}, {"method": "x"}]
    same = {"open_questions": ["other"], "evidence": [{"predictions": [1]}]}
    fc.retire(same)
    assert same["evidence"] == [{"predictions": [1]}]
