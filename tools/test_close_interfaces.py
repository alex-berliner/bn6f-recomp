"""tools/close_interfaces.py, and the parts of adapters.py and unwrap.py that tell when a function needs nothing from its caller's
registers."""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools/abi", "tools"):
    sys.path.insert(0, str(ROOT / sub))
import pytest

import adapters
import close_interfaces as ci
import unwrap


@pytest.fixture(autouse=True)
def contracts(monkeypatch):
    import contract_outputs
    monkeypatch.setattr(unwrap, "contract_inputs", lambda: {"teardown": {"r5", "lr"}, "X": {"r0", "r5", "lr"}, "spawn": {"r0", "r1"}})
    monkeypatch.setattr(contract_outputs, "may_change", lambda n: {"r0", "r1"} if n in ("teardown", "spawn", "X") else None)


def test_adapter_flags_and_filled_registers():
    a = adapters.read("X", "{ Flip r = f(R0, CARRY_FLAG(), &R1); (R2 = r.a, R3 = r.b); SET_FLAGS_NZ(R2); cpu.c = r.c; cpu.v = r.v; RETURN_TO_CALLER(); }")
    assert a.args == ["R0", "ENTRY_CARRY", "&left_r1"]
    assert a.outs == ["u32 left_r1 = R1;"]
    assert a.out == {"R1": "left_r1", "R2": "result.a", "R3": "result.b"}
    assert a.c == ("is", "result.c") and a.cv == ("is", "result.v")


def test_adapter_does_not_say_what_a_flag_it_has_set_is():
    a = adapters.read("X", "{ u32 r = f(R0); SET_FLAGS_CMP(r, 1); cpu.v = OVERFLOW_FLAG(); RETURN_TO_CALLER(); }")
    with pytest.raises(adapters.Unread):          # only a caller that needs that flag is refused
        adapters.flag(a.cv, "v")


def test_adapter_reads_a_register_it_cannot_say_as_unknown():
    a = adapters.read("X", "{ u32 r = f(R0); R0 = r; R1 = LD32(r + 4); RETURN_TO_CALLER(); }")
    assert a.out == {"R0": "result", "R1": adapters.UNKNOWN}
    a = adapters.read("X", "{ f(R0); return DONE; }")
    assert a.args == ["R0"]


def test_adapter_settles_a_register_read_after_the_call():
    text = "{ R0 = f(R0); R1 = R8; RETURN_TO_CALLER(); }"
    a = adapters.read("X", text)
    a.settle(set())
    assert a.out["R1"] == "R8"
    a = adapters.read("X", text)
    a.settle({"R8"})                              # the typed function may change it: nobody can say
    assert a.out["R1"] == adapters.UNKNOWN and a.out["R0"] == "result"


def test_adapter_notes_what_it_sets_for_the_guest_calls_below():
    a = adapters.read("X", "{ u32 s = R6; R6 = R5 + 4; f(R5); R6 = s; RETURN_TO_CALLER(); }")
    assert "R6" in a.before and "R6" in a.kept


def test_helper_kind():
    assert adapters.helper_kind("static u32 twice(u32 x) { return x * 2; }") == "value"
    assert adapters.helper_kind("static void show(u32 x) { SET_FLAGS_NZ(x); }") == "flags"
    assert adapters.helper_kind("static void put(u32 x) { R3 = x; }") is None
    assert adapters.helper_kind("static void store(Obj *o) { o->a = 1; }") is None
    below = {"put": "static void put(u32 x) { R3 = x; }", "twice": "static u32 twice(u32 x) { return x * 2; }"}.get
    assert adapters.helper_kind("static u32 g(u32 x) { return twice(x); }", below) == "value"
    assert adapters.helper_kind("static u32 g(u32 x) { put(x); return x; }", below) is None


def test_adapter_notes_what_it_reads_after_the_call():
    assert adapters.read("X", "{ R0 = f(R0); R1 = R8; RETURN_TO_CALLER(); }").late == {"R8"}
    assert adapters.read("X", "{ u32 k = R8; R0 = f(R0); R1 = k; RETURN_TO_CALLER(); }").late == set()


def test_left_reads():
    assert unwrap.left_reads("{ GUEST_CALL(teardown); }") == {"R5"}
    assert unwrap.left_reads("{ R5 = obj; GUEST_CALL(teardown); return R0; }") == set()
    assert unwrap.left_reads("{ u32 s = R5; R5 = obj; GUEST_CALL(teardown); R5 = s; }") == set()       # saved and put back
    assert unwrap.left_reads("{ u32 s = R8; R5 = s; GUEST_CALL(teardown); }") == {"R8"}
    assert unwrap.left_reads("{ R0 = a; R1 = b; swi_call(6); return R0; }") == set()
    assert unwrap.left_reads("{ R5 = R5 + 1; GUEST_CALL(teardown); }") == {"R5"}
    assert unwrap.left_reads("{ R0 = 1; GUEST_CALL_ADDR(handler); }") >= {"R4", "R11", "c"}


def test_left_reads_of_the_functions_below():
    below = {"leave": frozenset({"R5", "R6"})}
    assert unwrap.left_reads("{ leave(x); }", None, below) == {"R5", "R6"}
    assert unwrap.left_reads("{ R5 = obj; leave(x); }", None, below) == {"R6"}                  # set on every path before it
    assert unwrap.left_reads("{ if (a) { R5 = obj; } leave(x); }", None, below) == {"R5", "R6"}
    assert unwrap.left_reads("{ GUEST_CALL_ADDR(handler); }", {"R5"}) == {"R5"}                 # what the handlers read


def test_left_reads_a_register_the_guest_call_gives_back():
    # `spawned.r6`: object_spawnType1 leaves r6 alone, so the value is the caller's
    assert unwrap.left_reads("{ R0 = a; R1 = b; GUEST_CALL(spawn); return (Got){ R0, R6 }; }") == {"R6"}


PART = """static void leave(Obj *obj) {
    obj->a = 0;
    GUEST_CALL(teardown);
}

Next X(void) {
    leave(G(Obj, R5));
    RETURN_TO_CALLER();
}
"""


def test_a_register_the_function_has_as_a_parameter_is_set():
    t = ci.with_inputs("X", "leave", {"R5"}, PART, 2)
    assert "    R5 = (u32)(uintptr_t)obj;\n    obj->a = 0;" in t
    assert "u32 kept_r5 = R5;" in t and "GUEST_CALL(teardown);\n    R5 = kept_r5;\n}" in t      # X gives r5 back
    assert "leave(G(Obj, R5));" in t


def test_another_register_becomes_a_parameter_when_only_the_adapter_calls():
    t = ci.with_inputs("X", "leave", {"R0", "R5"}, PART, 2)
    assert "leave(Obj *obj, u32 entry_r0) {" in t and "R0 = entry_r0;" in t and "leave(G(Obj, R5), R0);" in t
    with pytest.raises(ci.No):
        ci.with_inputs("X", "leave", {"R0"}, PART, 3)


def test_a_result_and_several_returns():
    one = PART.replace("static void", "static u32").replace("GUEST_CALL(teardown);", "GUEST_CALL(teardown);\n    return R0;")
    t = ci.with_inputs("X", "leave", {"R5"}, one, 2)
    assert "u32 closed_result = R0;\n    R5 = kept_r5;\n    return closed_result;" in t
    two = one.replace("obj->a = 0;", "if (obj->a) return 1;")
    t = ci.with_inputs("X", "leave", {"R5"}, two, 2)
    assert "static u32 leave_inner(Obj *obj) {" in t and "u32 closed_result = leave_inner(obj);" in t


def test_results_the_callers_read():
    t = ci.with_result("X", "leave", ["R0"], PART)
    assert "static u32 leave(Obj *obj) {" in t and "return R0;\n}" in t and "R0 = leave(G(Obj, R5));" in t
    t = ci.with_result("X", "leave", ["R0", "R1"], PART)
    assert "X_left left = leave(G(Obj, R5));\n    R0 = left.r0;\n    R1 = left.r1;\n    RETURN" in t
    assert "return (X_left){ R0, R1 };" in t


def test_inputs_come_out_again():
    one = PART.replace("static void", "static u32").replace("GUEST_CALL(teardown);", "GUEST_CALL(teardown);\n    return R0;")
    for part in (PART, one):
        assert ci.without_inputs(ci.with_inputs("X", "leave", {"R5"}, part, 2)) == part


def test_a_constant_in_the_first_value_of_a_filled_local():
    text = "enum {\n    SECOND_VALUE = 0x10 /* what the search starts with */\n};\n"
    a = adapters.read("X", "{ R1 = SECOND_VALUE; R0 = f(R0, &R1); RETURN_TO_CALLER(); }")
    assert unwrap.visible(a, text) == "" and a.outs == ["u32 left_r1 = 0x10;"]


def test_named_makes_no_parameter_of_a_register():
    with pytest.raises(ci.No):
        ci.with_inputs("X", "leave", {"R0", "R5"}, PART, 2, named=True)
    assert "R5 = (u32)(uintptr_t)obj;" in ci.with_inputs("X", "leave", {"R5"}, PART, 2, named=True)
