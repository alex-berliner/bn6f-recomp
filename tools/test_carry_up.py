#!/usr/bin/env python3
"""Tests for tools/carry_up.py: which calls' values reach the return, what a direct call leaves out, the two forms of the repair."""
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import adapters  # noqa: E402
import carry_up as cu  # noqa: E402

CALLEE = """/* ── callee ── */
typedef struct {
    u32 released;
    u32 checkedIndex;
} ReleaseOutcome;

static ReleaseOutcome release_panel(u32 x, u32 y, u32 previous) {
    return (ReleaseOutcome){x, y + previous};
}

/* Release a panel. */
u32 remove_reserve(u32 x, u32 y) {
    return release_panel(x, y, 0).released;
}

Next callee(void) {
    ReleaseOutcome outcome = release_panel(R0, R1, R3);
    R0 = outcome.released;
    R2 = PANEL_MARK;
    R3 = outcome.checkedIndex;
    RETURN_TO_CALLER();
}
"""


class Exported:
    """What unwrap.callees() says of an entry, as far as the repair needs it."""

    def __init__(self, typed, prototype):
        self.typed, self.prototype, self.new_name, self.static, self.types = typed, prototype, "", True, ()
        self.symbolic = adapters.Adapter("callee", typed, [], "", {"R2": "5"}, set())
        self.adapter = None


def tree(**parts):
    t = object.__new__(cu.Tree)
    t.text, t.home, t.defined, t.owner, t.adapters, t.changed, t.called_now = {}, {}, {}, {}, {}, set(), {}
    for name, text in {"callee": CALLEE, **parts}.items():
        t.index(name, text)
        for f in t.defined[name].values():
            if f.ret == "Next":
                t.adapters[f.name] = adapters.read(f.name, text[f.open:f.end])
    t.callees = {"callee": Exported("release_panel", "ReleaseOutcome release_panel(u32 x, u32 y, u32 previous)")}
    return t


@pytest.fixture(autouse=True)
def headers(monkeypatch):
    import unwrap
    monkeypatch.setattr(unwrap, "header_names", lambda: {"u32", "NULL"})


def live(body, *calls):
    """The calls of BODY (by name) whose value reaches the return, and whether a path has none. A name ending in _maybe may keep the value."""
    text = f"void f(void) {{\n{body}\n}}\n"
    f, t = cu.functions(text)["f"], cu.blank(text)
    rows = [(at, not n.endswith("_maybe"), cu.closing(t, t.index("(", at))) for at, n in cu.calls_in(t, f.open, f.end) if n in calls]
    need, before = cu.live_calls(cu.statements(t, f.open + 1, f.end - 1), rows)
    return {cu.name_at(t, at) for at in need}, before


def test_the_last_call_on_a_straight_line():
    assert live("a(); b(); other();", "a", "b") == ({"b"}, False)


def test_a_branch_that_calls_nothing_keeps_the_earlier_value():
    assert live("a(); if (x) { b(); }", "a", "b") == ({"a", "b"}, False)
    assert live("if (x) { b(); }", "b") == ({"b"}, True)
    assert live("a(); if (x) { b(); } else { c(); }", "a", "b", "c") == ({"b", "c"}, False)


def test_an_early_return_and_a_loop():
    assert live("a(); if (x) { return; } b();", "a", "b") == ({"a", "b"}, False)
    assert live("for (i = 0; i < 3; i++) { a(); if (x) { break; } b(); }", "a", "b") == ({"a", "b"}, True)
    assert live("for (;;) { if (x) { return; } a(); }", "a") == ({"a"}, True)


def test_a_switch_with_and_without_default():
    assert live("switch (x) { case 0: a(); break; case 1: b(); break; default: c(); }", "a", "b", "c") == ({"a", "b", "c"}, False)
    assert live("switch (x) { case 0: a(); break; }", "a") == ({"a"}, True)


def test_a_call_that_may_keep_the_value_does_not_hide_the_one_before():
    assert live("a(); b_maybe();", "a", "b_maybe") == ({"a", "b_maybe"}, False)


def test_an_argument_is_worked_out_before_the_call():
    assert live("outer(inner(x), y);", "outer", "inner") == ({"outer"}, False)


def test_effect_reads_the_adapter_through_the_wrapper():
    e = tree().effect("remove_reserve", "R3")
    assert (e.full, e.args, e.ret, e.value) == ("release_panel", ["x", "y", "0"], "result.released", "result.checkedIndex")
    assert e.previous == [2]
    assert not e.always                 # what the register held before goes in
    assert tree().effect("remove_reserve", "R1") is None


def test_a_constant_of_the_callees_part_comes_with_its_number():
    assert tree().effect("remove_reserve", "R2").value == "PANEL_MARK=5"


CALLER = """/* ── caller ── */
u32 remove_reserve(u32 x, u32 y);

/* Leave the panel. */
void leave_panel(Obj *obj) {
    if (obj->busy) {
        remove_reserve(obj->x, obj->y);
    }
}

Next caller(void) {
    leave_panel(G(Obj, R5));
    RETURN_TO_CALLER();
}
"""


def test_a_call_on_one_path_gives_a_parameter():
    t = tree(caller=CALLER)
    done, = cu.repair(t, "caller", {"R3"})
    text = t.text["caller"]
    assert (done.form, done.name, done.plain) == ("parameter", "checked_index", False)
    assert "void leave_panel(Obj *obj, u32 *checked_index) {" in text
    assert "*checked_index = release_panel(obj->x, obj->y, *checked_index).checkedIndex;" in text
    assert "leave_panel(G(Obj, R5), &R3);" in text
    assert "ReleaseOutcome release_panel(u32 x, u32 y, u32 previous);" in text and "u32 remove_reserve(" not in text
    assert " * checked_index is set from the last remove_reserve call; it stays as it is when there is none. */" in text


def test_a_function_that_other_parts_call_keeps_its_signature():
    other = "/* ── other ── */\nvoid leave_panel(Obj *obj);\n\nvoid other_body(Obj *obj) {\n    leave_panel(obj);\n}\n"
    t = tree(caller=CALLER, other=other)
    cu.repair(t, "caller", {"R3"})
    text = t.text["caller"]
    assert "void leave_panel_with_checked_index(Obj *obj, u32 *checked_index) {" in text
    assert "void leave_panel(Obj *obj) {\n    u32 checked_index = 0;\n    leave_panel_with_checked_index(obj, &checked_index);\n}" in text
    assert "leave_panel_with_checked_index(G(Obj, R5), &R3);" in text
    assert t.text["other"] == other


def test_a_constant_every_path_leaves_goes_into_the_adapter():
    t = tree(caller=CALLER.replace("    if (obj->busy) {\n        remove_reserve(obj->x, obj->y);\n    }\n", "    remove_reserve(obj->x, obj->y);\n"))
    done, = cu.repair(t, "caller", {"R2"})
    assert done.plain and "    R2 = PANEL_MARK; " in t.text["caller"] and "PANEL_MARK = 5" in t.text["caller"]
    assert "void leave_panel(Obj *obj) {" in t.text["caller"]


def test_a_result_in_a_condition_is_taken_out_first():
    t = tree(caller=CALLER.replace("    if (obj->busy) {\n        remove_reserve(obj->x, obj->y);\n    }\n",
                                   "    if (remove_reserve(obj->x, obj->y) != 0) {\n        obj->busy = 0;\n    }\n"))
    cu.repair(t, "caller", {"R3"})
    assert ("    ReleaseOutcome release_outcome = release_panel(obj->x, obj->y, *checked_index);\n"
            "    *checked_index = release_outcome.checkedIndex;\n    if (release_outcome.released != 0) {\n") in t.text["caller"]


def test_a_call_after_a_condition_of_its_own_is_refused_and_nothing_changes():
    text = CALLER.replace("if (obj->busy) {\n        remove_reserve(obj->x, obj->y);", "if (obj->busy && remove_reserve(obj->x, obj->y)) {\n        obj->busy = 0;")
    t = tree(caller=text)
    with pytest.raises(cu.No):
        cu.repair(t, "caller", {"R3"})
    assert t.text["caller"] == text and not t.changed


def test_a_void_function_that_always_calls_returns_the_value():
    callee = CALLEE.replace("R1, R3);", "R1, 0);")
    t = tree(callee=callee, caller=CALLER.replace("    if (obj->busy) {\n        remove_reserve(obj->x, obj->y);\n    }\n", "    remove_reserve(obj->x, obj->y);\n"))
    done, = cu.repair(t, "caller", {"R3"})
    assert done.form == "returned"
    assert "u32 leave_panel(Obj *obj) {\n    return release_panel(obj->x, obj->y, 0).checkedIndex;\n}" in t.text["caller"]
    assert "R3 = leave_panel(G(Obj, R5));" in t.text["caller"]


def test_edits_at_one_offset_stay_in_order():
    e = cu.Edit()
    e.add(1, 1, "x")
    e.add(1, 1, "y")
    e.add(1, 2, "B")
    assert e.apply("abc") == "axyBc"


def test_the_value_from_before_goes_into_a_call_that_names_the_full_function_already():
    text = CALLER.replace("u32 remove_reserve(u32 x, u32 y);", "ReleaseOutcome release_panel(u32 x, u32 y, u32 previous);").replace(
        "        remove_reserve(obj->x, obj->y);\n", "        ReleaseOutcome outcome = release_panel(obj->x, obj->y, 0);\n        obj->busy = outcome.released;\n")
    t = tree(callee=CALLEE.replace("static ", ""), caller=text)
    cu.repair(t, "caller", {"R3"})
    assert ("ReleaseOutcome outcome = release_panel(obj->x, obj->y, *checked_index);\n        *checked_index = outcome.checkedIndex;\n"
            in t.text["caller"])
    with pytest.raises(cu.No, match="already"):
        cu.repair(t, "caller", {"R3"})


def test_failing_reads_the_registers_of_a_report():
    report = "  X snap 0: register differs\n   inputs: r0=0 r3=1\n   r2: lifted 0x1 hand 0\n   r3: lifted 0x2 hand 0"
    assert cu.failing({("X", "filled"): report, ("Y", "filled"): "memory differs"}, [("X", "filled"), ("Y", "filled")]) == {"X": {"R2", "R3"}, "Y": set()}


if __name__ == "__main__":
    sys.exit(pytest.main([__file__, "-q"]))


def test_once_drops_a_repeated_run_of_plain_assignments_only():
    pair = "    *a = r.x;\n    b = (u32)r.y;\n"
    assert cu.once("{\n" + pair * 3 + "    c = 1;\n}") == "{\n" + pair + "    c = 1;\n}"
    for kept in ("    a = a + 1;\n" * 2, "    a = next();\n" * 2, "    REG_IME = 0;\n" * 2, "    a = b;\n    b = a;\n" * 2):
        assert cu.once(kept) == kept
