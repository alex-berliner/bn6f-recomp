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


HUB = """/* ── X ── */
static inline u32 call_teardown(u32 r4, u32 r5, u32 r9) {
    R4 = r4;
    R5 = r5;
    R9 = r9;
    GUEST_CALL(teardown);
    return R9;
}

void step_object(Obj *object, u32 r4, u32 carried, u32 mode) {
    if (object->state == 0 ? mode : 0) {
        call_teardown(r4, (uintptr_t)object, carried);
    }
}

Next X(void) {
    step_object(G(Obj, R5), R4, R9, R0);
    RETURN_TO_CALLER();
}

/* ── Y ── */
void step_object(Obj *object, u32 r4, u32 carried, u32 mode);

static void step_other(Obj *object, u32 kept_a, u32 kept_b) {
    step_object(object, kept_a, kept_b, 1);
}

Next Y(void) {
    step_other(G(Obj, R5), R4, R9);
    RETURN_TO_CALLER();
}
"""


@pytest.fixture
def narrowed(monkeypatch):
    """narrow()'s steps on one file, for a teardown that uses r5 and saves r9."""
    import contract_outputs
    monkeypatch.setattr(unwrap, "contract_inputs", lambda: {"teardown": {"r5", "r9", "lr"}})
    monkeypatch.setattr(ci, "lifted_inputs", lambda: {"teardown": {"r5", "r9", "lr"}})
    monkeypatch.setattr(contract_outputs, "used_inputs", lambda n: {"r5"})
    monkeypatch.setattr(contract_outputs, "all_real_outputs", lambda: {"X": [], "Y": []})
    monkeypatch.setattr(contract_outputs, "may_change", lambda n: {"r0", "r1", "r4"})
    monkeypatch.setattr(unwrap, "reads_below", lambda t, by_name: set())

    def run(text):
        texts = {"a.c": text}
        texts.update(ci.without_results(ci.Tree(texts))[0])
        t = ci.Tree(texts)
        for x, y, _ in sorted(ci.unread_sets(t, ci.Registers(t, {("a.c", n): n for n in t.defs}))["a.c"], reverse=True):
            texts["a.c"] = texts["a.c"][:x] + texts["a.c"][y:]
        t = ci.Tree(texts)
        texts.update(ci.without_params(t, ci.unread_params(t)))
        return texts["a.c"]
    return run


def test_narrow_takes_carried_registers_out_of_the_whole_chain(narrowed):
    t = narrowed(HUB)
    assert "static inline void call_teardown( u32 r5) {" in t and "return R9;" not in t
    assert t.count("void step_object(Obj *object, u32 mode)") == 2         # the definition and the prototype
    assert "call_teardown( (uintptr_t)object);" in t and "R5 = r5;" in t   # the one the original uses stays
    assert "step_object(object, 1);" in t
    assert "step_other(G(Obj, R5));" in t


def test_narrow_keeps_a_value_the_register_does_not_hold(narrowed):
    t = narrowed(HUB.replace("step_object(object, kept_a, kept_b, 1);", "step_object(object, kept_a, 7, 1);"))
    assert "R9 = r9;" in t and "u32 carried" in t and "u32 r4" not in t


def test_narrow_keeps_what_puts_a_register_back(narrowed, monkeypatch):
    """r4 is not among what the original changes, and the adapter does not restore it: this set may be what does."""
    import contract_outputs
    monkeypatch.setattr(contract_outputs, "may_change", lambda n: {"r0", "r1"})
    part = HUB.replace("    call_teardown(r4, (uintptr_t)object, carried);\n", "    R4 = 1;\n        call_teardown(r4, (uintptr_t)object, carried);\n")
    assert "R4 = r4;" in narrowed(part)


def test_unread_parameter_in_a_conditional_is_read():
    t = ci.Tree({"a.c": "static u32 pick(u32 a, u32 b) {\n    return a ? b : 0;\n}\n\nNext X(void) {\n    R0 = pick(R0, R1);\n}\n"})
    assert ci.unread_params(t) == {}


def test_a_copy_to_save_a_high_register_is_no_use():
    import asmparse
    import contract_outputs
    from types import SimpleNamespace as Ins
    fn = Ins(ins=[Ins(op="mov", args="r1, r8"), Ins(op="push", args="{r1}"), Ins(op="mov", args="r8, r0"), Ins(op="mov", args="r2, r9"), Ins(op="add", args="r2, r1")])
    assert contract_outputs.saves_high(fn) == [0]


def test_narrow_keeps_the_arguments_of_a_callback_behind_a_stub(narrowed, monkeypatch):
    """`bx r2` reads only r2 itself; the callback it enters may take r0-r3."""
    text = """/* ── X ── */
static void call_back(u32 a, u32 callback) {
    R0 = a;
    R2 = callback;
    GUEST_CALL(teardown);
}

Next X(void) {
    call_back(7, R1);
    RETURN_TO_CALLER();
}
"""
    assert "R0 = a;" not in narrowed(text)
    monkeypatch.setattr(ci, "call_stubs", lambda: {"teardown"})
    assert "R0 = a;" in narrowed(text)
