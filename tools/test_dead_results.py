"""tools/dead_results.py: what a function returns and no caller reads goes, and what is read stays."""
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import dead_results as dr  # noqa: E402

PART = """/* ── f ── */
typedef struct {
    u32 r0;    /* also the N/Z flags */
    u32 r1;
} Result;

/* Counts the timer down. r1 is returned unchanged while waiting. */
static Result tick(BattleObject *obj, u32 r1) {
    Result result;

    if (obj->Timer != 0) {
        result.r0 = obj->Timer;
        result.r1 = r1;
        return result;
    }
    result.r0 = 0;
    result.r1 = play(3);
    return result;
}

Next f(void) {
    Result result = tick(G(BattleObject, R5), R1);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}
"""
ALL = {"r0", "r1", "nz"}


def test_nothing_is_read():
    t = dr.rewrite(PART, "f", set(), ALL)
    assert "Result" not in t and "R0" not in t and "SET_FLAGS" not in t
    assert "static void tick(BattleObject *obj) {" in t and "    tick(G(BattleObject, R5));\n" in t
    assert "    play(3);\n" in t                       # the call stays, its value goes
    assert "/* Counts the timer down. */" in t
    assert "if (obj->Timer != 0) {\n        return;\n    }" in t


def test_one_result_is_a_plain_value():
    t = dr.rewrite(PART, "f", {"r0"}, ALL)
    assert "static u32 tick(BattleObject *obj) {" in t and "Result" not in t
    assert "result = obj->Timer;" in t and "    R0 = result;\n" in t and "R1" not in t


def test_all_read_is_left():
    with pytest.raises(dr.Left):
        dr.rewrite(PART, "f", ALL, ALL)


def test_flags_read_keep_their_operand():
    t = dr.rewrite(PART, "f", {"nz"}, ALL)
    assert "SET_FLAGS_NZ(result);" in t and "R0 =" not in t


def test_a_register_put_back_after_a_guest_call_stays():
    part = "/* ── f ── */\nNext f(void) {\n    u32 saved = R4;\n    GUEST_CALL(g);\n    R4 = saved;\n    R1 = 2;\n    RETURN_TO_CALLER();\n}\n"
    t = dr.rewrite(part, "f", set(), {"r1"})
    assert "R4 = saved;" in t and "R1 = 2;" not in t


def test_a_register_put_back_around_any_callee_stays():
    part = PART.replace("    Result result = tick", "    u32 saved = R4;\n    Result result = tick").replace("    RETURN_TO", "    R4 = saved;\n    RETURN_TO")
    assert "R4 = saved;" in dr.rewrite(part, "f", set(), ALL)                # play() may use r4 inside


def test_a_hardware_read_is_not_dropped():
    part = "/* ── f ── */\nNext f(void) {\n    R1 = LD16(0x04000006);\n    RETURN_TO_CALLER();\n}\n"
    with pytest.raises(dr.Left):
        dr.rewrite(part, "f", set(), {"r1"})


def test_the_same_name_in_another_function_is_another_variable():
    part = PART.replace("static Result tick", "static u32 other(void) {\n    Pair result = pair();\n    return result.r0 + result.r1;\n}\n\nstatic Result tick") \
               .replace("result.r1 = play(3);", "result.r1 = other();")
    assert "return result.r0 + result.r1;" in dr.rewrite(part, "f", {"r1"}, ALL)


def test_comments_keeps_a_register_form_note_in_any_case():
    import dead_results
    note = "/* Calls the handler. Its address is in r0. Register form: the arguments live in r0 and r5. */"
    assert dead_results.comments(note, {"r0"}) == note
