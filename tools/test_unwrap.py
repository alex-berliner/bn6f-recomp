"""Tests of tools/unwrap.py's register-free rewrite: python3 -m pytest tools/test_unwrap.py -q

Each test gives register_free()/rewrite_part() one part with a generated wrapper, a callee whose adapter is thin,
and a lifted contract for the part's entry (patched in, so the tests do not depend on the lifted headers)."""
import re
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import adapters  # noqa: E402
import contract_outputs as co  # noqa: E402
import unwrap  # noqa: E402

CALLEE = unwrap.Callee(name="X", typed="x_typed", statements=["R0 = x_typed(R0, R5);", "SET_FLAGS_NZ(R0);"],
                       file="b.c", static=False, prototype="u32 x_typed(u32 value, u32 obj)", writes=False)


@pytest.fixture(autouse=True)
def contracts(monkeypatch):
    """Entry E: outputs r0 r1 r4 nz (callers read them), clobbers r2 r3 c v, preserves r4; never writes r5..r7.
    Callee X: outputs r0."""
    monkeypatch.setattr(unwrap, "_CLOBBERS", {"E": {"r2", "r3", "c", "v"}, "X": set()})
    monkeypatch.setattr(unwrap, "_OUTPUTS", {"E": {"r0", "r1", "r4", "nz"}, "X": {"r0"}})
    monkeypatch.setattr(co, "_CONTRACTS", {"E": {"inputs": set(), "outputs": {"r0", "r1", "r4", "nz"},
                                                 "clobbers": {"r2", "r3", "c", "v"}, "preserved": {"r4"}}})
    monkeypatch.setenv("CONTRACT_OUTPUTS_NO_CACHE", "1")       # these contracts must not end up in build/real-outputs.json
    monkeypatch.setattr(co, "_CACHED", None)
    monkeypatch.setattr(co, "_INPUTS", {})
    monkeypatch.setattr(unwrap, "REAL_OUTPUTS", False)


def part(wrapper_params: str, sets: str, use: str, adapter: str = "    f(R5);\n", result: str = "",
         ret: str = "void") -> str:
    td = f"typedef struct {{ {result} }} call_X_result;\n" if result else ""
    tail = "    return (call_X_result){ R0, R5, ZERO_FLAG() };\n" if result else ""
    return (f"{td}/* register form: generated wrapper: X has no typed C interface yet */\n"
            f"static inline {'call_X_result' if result else ret} call_X({wrapper_params}) {{\n{sets}"
            f"    GUEST_CALL(X);\n{tail}}}\n\n"
            f"static void f(u32 obj) {{\n{use}}}\n\nNext E(void) {{\n{adapter}    RETURN_TO_CALLER();\n}}\n")


def rewrite(text: str) -> tuple[str, list[str]]:
    limits: list[str] = []
    return unwrap.rewrite_part(text, "a.c", {"X": CALLEE}, None, limits), limits


def test_register_the_entry_never_writes_is_not_an_output():
    # the wrapper writes R5 (E never writes r5: its caller sees the entry value) and R0 (an output of E, but the
    # adapter... does not set it): R0 blocks
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n", "    call_X(1, obj);\n")
    out, limits = rewrite(text)
    assert limits == ["call_X: R0 is an output of E: the registers the wrapper leaves reach its caller"]
    # the adapter sets R0 itself: now only r5 and the flags remain, and E leaves r5 unchanged
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n", "    call_X(1, obj);\n",
                adapter="    f(R5);\n    R0 = 0;\n    SET_FLAGS_NZ(R0);\n")
    out, limits = rewrite(text)
    assert limits == []
    assert "x_typed(value, obj);" in out and "GUEST_CALL" not in out


def test_preserved_register_is_not_an_output():
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(R4);"], file="b.c", static=False,
                           prototype="void x_typed(u32 n)", writes=False)
    text = part("u32 r4", "    R4 = r4;\n", "    call_X(obj);\n")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert limits == [] and "x_typed(n);" in out          # E pushes and pops r4


def test_real_output_still_blocks():
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(R1);"], file="b.c", static=False,
                           prototype="void x_typed(u32 n)", writes=False)
    text = part("u32 r1", "    R1 = r1;\n", "    call_X(obj);\n")
    unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert limits == ["call_X: R1 is an output of E: the registers the wrapper leaves reach its caller"]


def test_dead_output_with_real_outputs(monkeypatch):
    # REAL_OUTPUTS: r1 is a lifted output of E, but no caller reads it (contract_outputs.real_outputs)
    monkeypatch.setattr(unwrap, "REAL_OUTPUTS", True)
    monkeypatch.setattr(co, "real_outputs", lambda name: {"r0", "nz"} if name == "E" else None)
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(R1);"], file="b.c", static=False,
                           prototype="void x_typed(u32 n)", writes=False)
    text = part("u32 r1", "    R1 = r1;\n", "    call_X(obj);\n")
    unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert limits == []


def test_adapter_reading_the_register_after_its_call_keeps_the_limit():
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(R5);"], file="b.c", static=False,
                           prototype="void x_typed(u32 n)", writes=False)
    text = part("u32 r5", "    R5 = r5;\n", "    call_X(obj);\n", adapter="    f(R5);\n    R0 = R5;\n")
    unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert limits and "R5 is an output of E" in limits[0]


def test_code_address_call_keeps_the_limit():
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(R5);"], file="b.c", static=False,
                           prototype="void x_typed(u32 n)", writes=False)
    text = part("u32 r5", "    R5 = r5;\n", "    call_X(obj);\n    GUEST_CALL_ADDR(obj);\n")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert out == text and limits and "guest call outside a generated wrapper" in limits[0]


def test_renamed_parameter_is_the_generated_shape():
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(R5);"], file="b.c", static=False,
                           prototype="void x_typed(u32 n)", writes=False)
    text = part("u32 object_addr", "    R5 = object_addr;\n", "    call_X(obj);\n")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert limits == [] and "static inline void call_X(u32 n) {\n    x_typed(n);\n}" in out


def test_one_field_read_becomes_a_value():
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n",
                "    call_X_result res = call_X(1, obj);\n    ST32(obj, res.r0);\n",
                adapter="    f(R5);\n    R0 = 0;\n    SET_FLAGS_NZ(R0);\n", result="u32 r0, r5; bool z;")
    out, limits = rewrite(text)
    assert limits == []
    assert "static inline u32 call_X(u32 value, u32 obj) {\n    return x_typed(value, obj);\n}" in out
    assert "u32 res = call_X(1, obj);" in out and "ST32(obj, res);" in out
    assert "call_X_result" not in out


def test_several_fields_keep_a_narrow_struct_with_plain_names():
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n",
                "    call_X_result res = call_X(1, obj);\n    if (res.z) ST32(res.r5, 0);\n    ST32(obj, call_X(2, obj).r0);\n",
                adapter="    f(R5);\n    R0 = 0;\n    SET_FLAGS_NZ(R0);\n", result="u32 r0, r5; bool z;")
    out, limits = rewrite(text)
    assert limits == []
    assert "typedef struct { u32 result; u32 obj; bool z; } call_X_result;" in out
    assert "u32 result = x_typed(value, obj);\n    return (call_X_result){ result, obj, result == 0 };" in out
    assert "if (res.z) ST32(res.obj, 0);" in out and "call_X(2, obj).result" in out
    assert not re.search(r"\.r\d\b", out)


def test_field_the_wrapper_does_not_set_keeps_the_limit():
    text = part("u32 r0", "    R0 = r0;\n", "    call_X_result res = call_X(1);\n    ST32(obj, res.r5);\n",
                adapter="    f(R5);\n    R0 = 0;\n    SET_FLAGS_NZ(R0);\n", result="u32 r0, r5; bool z;")
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["R0 = x_typed(R0);"], file="b.c", static=False,
                           prototype="u32 x_typed(u32 value)", writes=False)
    unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert len(limits) == 1 and unwrap.limit_kind(limits[0].split(": ", 1)[1]) == "caller reads result fields"


def test_callee_that_changes_guest_state_is_left_to_the_gate():
    # until 2026-12-22 an unchanged register was not enough when the typed function makes a guest call itself; now
    # preserves.py, which follows typed calls into the guest calls below them, decides about such a part
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(R5);"], file="b.c", static=False,
                           prototype="void x_typed(u32 n)", writes=True)
    text = part("u32 r5", "    R5 = r5;\n", "    call_X(obj);\n")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert limits == [] and "x_typed(n);" in out


def test_touches_guest_follows_calls():
    class F:
        def __init__(self, name, text, kind="typed"):
            self.name, self.text, self.kind = name, text, kind
    inner = F("call_Y", "static inline void call_Y(u32 r5) {\n    R5 = r5;\n    GUEST_CALL(Y);\n}", "wrapper")
    t = F("t", "void t(u32 a) {\n    helper(a);\n}")
    helper = F("helper", "static void helper(u32 a) {\n    call_Y(a);\n}")
    clean = F("c", "u32 c(u32 a) {\n    return a + 1;\n}")
    by = {f.name: f for f in (inner, t, helper, clean)}
    assert unwrap.touches_guest(t, by) and not unwrap.touches_guest(clean, by)


def test_touches_guest_follows_a_name_defined_in_several_files():
    # batch 279 (sub_8117AB4): draw_key_item_count runs call_npc_checkKeyItemTrampoline_803D138, which three files
    # define; the name resolves in the caller's own file
    class F:
        def __init__(self, name, text, file, kind="typed"):
            self.name, self.text, self.file, self.kind = name, text, file, kind
    mine = F("call_Y", "static inline void call_Y(u32 r6) {\n    R6 = r6;\n    GUEST_CALL(Y);\n}", "a.c", "wrapper")
    other = F("call_Y", "static inline void call_Y(u32 v) {\n    y_typed(v);\n}", "b.c", "wrapper")
    t = F("t", "u32 t(u32 a) {\n    call_Y(a);\n    return a;\n}", "a.c")
    by = {(f.file, f.name): f for f in (mine, other, t)}      # call_Y is not unique: no plain-name entry
    assert unwrap.touches_guest(t, by)
    t_b = F("t", t.text, "b.c")
    assert not unwrap.touches_guest(t_b, {**by, ("b.c", "t"): t_b})


def test_statement_calls_after_a_comment_become_void():
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n", "    /* note */\n    call_X(1, obj);\n",
                adapter="    f(R5);\n    R0 = 0;\n    SET_FLAGS_NZ(R0);\n", result="u32 r0, r5; bool z;")
    out, limits = rewrite(text)
    assert limits == [] and "static inline void call_X(u32 value, u32 obj) {\n    x_typed(value, obj);\n}" in out
    assert "call_X_result" not in out


def test_field_from_an_argument_needs_a_callee_that_leaves_guest_state():
    # forward_battle_emotion's case: the typed function runs a register-form wrapper, so R5 after the call is
    # whatever that guest callee left, not the argument
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["R0 = x_typed(R0, R5);", "SET_FLAGS_NZ(R0);"],
                           file="b.c", static=False, prototype="u32 x_typed(u32 value, u32 obj)", writes=True)
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n",
                "    call_X_result res = call_X(1, obj);\n    ST32(res.r5, res.r0);\n",
                adapter="    f(R5);\n    R0 = 0;\n    SET_FLAGS_NZ(R0);\n", result="u32 r0, r5; bool z;")
    # through rewrite_part the write of R5 already blocks (unchanged() needs a callee that leaves guest state);
    # narrow_result() on its own blocks the field too
    unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert len(limits) == 1 and unwrap.limit_kind(limits[0].split(": ", 1)[1]) in (
        "caller reads result fields", "register it leaves reaches the entry's caller")
    m = next(unwrap.WRAPPER.finditer(text))
    uses = unwrap.result_uses(m, text)
    with pytest.raises(unwrap.Limit, match="the result's fields: .r5 is guest R5"):
        unwrap.narrow_result(m, uses, {0: "r0", 5: "r5"}, re.match(r"R(\d+) = ", "R0 = "), callee.statements,
                             "x_typed(r0, r5)", "u32", lambda n: n, writes=True)


def test_disagreeing_declaration_elsewhere_in_the_file_blocks():
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(R5);"], file="b.c", static=False,
                           prototype="void x_typed(u32 n)", writes=False)
    text = part("u32 r5", "    R5 = r5;\n", "    call_X(obj);\n")
    other = "u32 x_typed(u32 n);\nstatic void g(void) {\n    u32 v = x_typed(1);\n}\n"
    unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [], others=other)
    assert limits and "another declaration in the file disagrees: `u32 x_typed(u32 n)`" in limits[0]
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [], others="void x_typed(u32 count);\n")
    assert limits == [] and "x_typed(n);" in out


def test_result_narrowing_needs_a_callee_that_leaves_guest_state():
    # batch 274 (battle_applyElementAttackModIfEnabled_80CAD14): the typed function reads, through a nested
    # register-form wrapper's result, a register only the old wrapper set; narrowing is off for such a callee
    writer = unwrap.Callee(name="X", typed="x_typed", statements=["R0 = x_typed(R0, R5);", "SET_FLAGS_NZ(R0);"],
                           file="b.c", static=False, prototype="u32 x_typed(u32 value, u32 obj)", writes=True)
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n",
                "    call_X_result res = call_X(1, obj);\n    ST32(obj, res.r0);\n",
                adapter="    f(R5);\n    R0 = 0;\n    R5 = 0;\n    SET_FLAGS_NZ(R0);\n", result="u32 r0, r5; bool z;")
    out = unwrap.rewrite_part(text, "a.c", {"X": writer}, None, limits := [])
    assert out == text and len(limits) == 1 and "touches_guest" in limits[0]
    assert unwrap.limit_kind(limits[0].split(": ", 1)[1]) == "caller reads result fields"
    out, limits = rewrite(text)                            # the same callee leaving guest state alone: narrowed
    assert limits == [] and "u32 res = call_X(1, obj);" in out


def test_renamed_parameter_needs_a_callee_that_leaves_guest_state():
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(R5);"], file="b.c", static=False,
                           prototype="void x_typed(u32 n)", writes=True)
    text = part("u32 object_addr", "    R5 = object_addr;\n", "    call_X(obj);\n", adapter="    f(R5);\n    R5 = 0;\n")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert out == text and limits and "not the generated shape" in limits[0]


def test_a_raw_guest_call_in_the_part_keeps_its_wrappers():
    # batch 274 (battle_aiDispatchByAIDataBLeftAbility_80A78B8): the part discards a wrapper's register result,
    # then runs a handler through GUEST_CALL_ADDR that reads it; the wrapper stays while such a call is left
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(R5);"], file="b.c", static=False,
                           prototype="void x_typed(u32 n)", writes=False)
    text = part("u32 object_addr", "    R5 = object_addr;\n", "    call_X(obj);\n")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert limits == [] and out != text                      # no raw guest call: unwrapped
    for raw_call in ("GUEST_CALL_ADDR(obj);", "helper_with_guest_call();\n    GUEST_CALL(Y);", "swi_call(8);"):
        raw = text.replace("    call_X(obj);\n", f"    call_X(obj);\n    {raw_call}\n")
        out = unwrap.rewrite_part(raw, "a.c", {"X": callee}, None, limits := [])
        assert out == raw and len(limits) == 1 and "guest call outside a generated wrapper" in limits[0]
    assert unwrap.raw_guest_call("/* GUEST_CALL_ADDR(h) in a comment */\n") is False


def test_a_struct_pointer_parameter_is_converted_in_the_wrapper():
    """2026-12-21: tools/struct_sig.py types a callee's parameters; its wrappers can still go."""
    callee = unwrap.Callee(name="X", typed="x_typed", statements=["x_typed(G(BattleObject, R5));"], file="b.c", static=False,
                           prototype="void x_typed(BattleObject *obj)", writes=False)
    text = part("u32 r5", "    R5 = r5;\n", "    call_X(obj);\n")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, [])
    assert "void x_typed(BattleObject *obj);" in out
    assert "static inline void call_X(u32 obj) {\n    x_typed(G(BattleObject, obj));\n}" in out


# ── callees whose adapter is more than one plain call (tools/adapters.py) ──

def general(adapter: str, prototype: str, typed: str = "x_typed", **more) -> "unwrap.Callee":
    a = adapters.read("X", "{" + adapter + " RETURN_TO_CALLER(); }")
    return unwrap.Callee(name="X", typed=typed, statements=[], file="b.c", static=False, prototype=prototype,
                         **({"writes": False} | more), adapter=a, symbolic=a)


PAIR = "Pair p = x_typed(R0, G(BattleObject, R5)); R0 = p.sum; R1 = p.count; SET_FLAGS_CMP(p.count, 0);"
CLEAN_ENTRY = "    f(R5);\n    R0 = 0;\n    R1 = 0;\n    SET_FLAGS_NZ(R0);\n"


def test_struct_result_becomes_a_value():
    callee = general(PAIR, "Pair x_typed(u32 value, BattleObject *object)")
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n", "    call_X_result v = call_X(1, obj);\n    use(v.r0);\n",
                adapter=CLEAN_ENTRY, result="u32 r0, r5; bool z;")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert limits == []
    assert "return x_typed(value, G(BattleObject, object)).sum;" in out and "u32 v = call_X(1, obj);" in out and "use(v);" in out


def test_flags_come_from_the_result():
    callee = general(PAIR, "Pair x_typed(u32 value, BattleObject *object)")
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n", "    if (call_X(1, obj).z)\n        use(0);\n",
                adapter=CLEAN_ENTRY, result="u32 r0, r5; bool z;")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert limits == [] and "return result.count == 0;" in out and "if (call_X(1, obj))" in out


def test_register_written_by_the_adapter_reaches_the_caller():
    callee = general(PAIR, "Pair x_typed(u32 value, BattleObject *object)")
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n", "    call_X(1, obj);\n",
                adapter="    f(R5);\n    R0 = 0;\n    SET_FLAGS_NZ(R0);\n")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert out == text and "R1 is an output of E" in limits[0]


def test_an_edit_goes_only_with_its_wrapper():
    callee = general(PAIR, "Pair x_typed(u32 value, BattleObject *object)")
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n", "    use(call_X(1, obj).r0);\n",
                adapter=CLEAN_ENTRY, result="u32 r0, r5; bool z;")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [], others="u32 x_typed(u32 value);\n")
    assert out == text and "another declaration" in limits[0]


def test_hand_written_helper(monkeypatch):
    monkeypatch.setattr(unwrap, "_INPUTS", {"X": {"r0", "r5"}})
    callee = general(PAIR, "Pair x_typed(u32 value, BattleObject *object)")
    text = ("/* register form: calls X outside this file, which has no typed C interface yet */\n"
            "static bool step(u32 n, BattleObject *object, u32 *count) {\n    u32 saved = R5;\n    R0 = n + 1;\n"
            "    R5 = (u32)(uintptr_t)object;\n    GUEST_CALL(X);\n    *count = R1;\n    R5 = saved;\n    return !ZERO_FLAG();\n}\n\n"
            "static void f(BattleObject *obj) {\n    u32 c;\n    if (step(1, obj, &c))\n        use(c);\n}\n\n"
            "Next E(void) {\n" + CLEAN_ENTRY.replace("f(R5)", "f(G(BattleObject, R5))") + "    RETURN_TO_CALLER();\n}\n")
    out, used = unwrap.convert_part(text, {"X": callee}, "", limits := [])
    assert limits == [] and used == ["X"]
    assert "static inline bool call_step(u32 n, BattleObject *object, u32 *count) {" in out
    assert "Pair result = x_typed(n + 1, object);" in out and "*count = result.count;" in out
    assert "return !(result.count == 0);" in out and "if (call_step(1, obj, &c))" in out and "R5 = " not in out


def test_adapters_refuse_what_they_cannot_say():
    for body, why in (("if (R0) x(R0);", "branch"), ("R0 = LD32(R5); x(R0);", "memory"), ("x(R0); y(R1);", "more than one"),
                      ("u32 a = x(R0); R1 = z(&a);", "address of a local|more than one")):
        with pytest.raises(adapters.Unread, match=why):
            adapters.read("X", "{" + body + " RETURN_TO_CALLER(); }")


def test_a_local_with_a_first_value_that_the_call_may_change():
    a = adapters.read("X", "{ u32 frozen = R2; x(R0, &frozen); R2 = frozen; RETURN_TO_CALLER(); }")
    assert a.args == ["R0", "&frozen"] and a.outs == ["u32 frozen = R2;"] and a.out == {"R2": "frozen"}


def test_flag_constants():
    a = adapters.read("X", "{ x(R0); SET_FLAGS_ADD(0, 0); cpu.c = 1; RETURN_TO_CALLER(); }")
    assert [adapters.flag(a.nz, "z"), adapters.flag(a.nz, "n"), adapters.flag(a.cv, "v"), adapters.flag(a.c, "c")] == ["true", "false", "false", "true"]


def test_a_register_a_later_call_hands_back_keeps_its_wrapper(monkeypatch):
    # battle_ai_findEnemyTargets_80E1670: Y leaves r4 alone, so the r4 read after it is the one call_X had set
    callee = general("R0 = x_typed(R0);", "u32 x_typed(u32 list)")
    co._CONTRACTS["Y"] = {"inputs": {"r0"}, "outputs": {"r0"}, "clobbers": set(), "preserved": {"r4"}}
    monkeypatch.setattr(unwrap, "_OWN", {"E": frozenset({"r0", "r4"})})
    text = ("/* register form: generated wrapper: X has no typed C interface yet */\n"
            "static inline void call_X(u32 r0, u32 r4) {\n    R0 = r0;\n    R4 = r4;\n    GUEST_CALL(X);\n}\n\n"
            "typedef struct { u32 r0, r4; } call_Y_result;\n"
            "/* register form: generated wrapper: Y has no typed C interface yet */\n"
            "static inline call_Y_result call_Y(u32 r0) {\n    R0 = r0;\n    GUEST_CALL(Y);\n"
            "    return (call_Y_result){ R0, R4 };\n}\n\n"
            "static void f(u32 obj) {\n    call_X(1, obj);\n    call_Y_result y = call_Y(2);\n    use(y.r4);\n}\n\n"
            "Next E(void) {\n" + CLEAN_ENTRY + "    RETURN_TO_CALLER();\n}\n")
    out, _ = unwrap.convert_part(text, {"X": callee}, "", limits := [])
    assert out == text and "R4: Y hands back what this wrapper leaves there" in limits[0]
    # nobody reads the field, or the original E never sets r4 (then it is what E's caller left, for both)
    out, used = unwrap.convert_part(text.replace("use(y.r4)", "use(y.r0)"), {"X": callee}, "", limits := [])
    assert used == ["X"] and not any("hands back" in x for x in limits)
    monkeypatch.setattr(unwrap, "_OWN", {"E": frozenset({"r0"})})
    out, used = unwrap.convert_part(text, {"X": callee}, "", limits := [])
    assert used == ["X"] and not any("hands back" in x for x in limits)


def test_a_register_the_adapter_puts_back_and_callers_read():
    # object_destroySelfAndRemove: the original changes r6 on some path, its callers read it, and X's guest calls change it
    callee = general("u32 s = R6; x_typed(R0); R6 = s;", "void x_typed(u32 attrs)", writes=True)
    text = part("u32 r0", "    R0 = r0;\n", "    call_X(1);\n", adapter=CLEAN_ENTRY)
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert limits == [] and "x_typed(attrs);" in out                 # E never changes r6: preserves.py's to check
    unwrap._OUTPUTS["E"].add("r6")
    co._CONTRACTS["E"]["outputs"].add("r6")
    out = unwrap.rewrite_part(text, "a.c", {"X": callee}, None, limits := [])
    assert out == text and "puts registers back after guest calls: R6 is an output of E" in limits[0]


def test_a_set_that_reads_the_register_back_is_no_set():
    # sub_811D6F4 (batch 420): on one path the adapter passes on what the calls left
    masked = "    f(R5);\n    R0 = (R0 & ~early) | (1u & early);\n    SET_FLAGS_NZ(R0);\n"
    text = part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n", "    call_X(1, obj);\n", adapter=masked)
    assert rewrite(text)[1] == ["call_X: R0 is an output of E: the registers the wrapper leaves reach its caller"]
    assert unwrap.adapter_sets("R0 = f(R0, R5); RETURN_TO_CALLER();", 0)
    assert not unwrap.adapter_sets("f(R5); RETURN_TO_CALLER();", 0)


def test_narrowed_keeps_every_direct_call_that_passes():
    bad = {"b", "d"}
    passes = lambda refused: not bad - set(refused)
    assert unwrap.narrowed(["a", "b", "c", "d"], passes) == ["b", "d"]
    assert unwrap.narrowed(["a", "b"], lambda refused: False) is None      # the unwrap is not the cause
    # two calls that break the part only together: one of them stays direct
    assert unwrap.narrowed(["a", "b"], lambda refused: bool(refused)) == ["b"]


def test_refused(tmp_path):
    f = tmp_path / "refused.json"
    assert unwrap.refused(f) == {}
    f.write_text('{"E": ["X"]}')
    assert unwrap.refused(f) == {"E": ["X"]}


def test_narrow_stores_the_call_that_breaks_the_part(tmp_path):
    game, store = tmp_path / "game", tmp_path / "store"
    game.mkdir()
    (store / "applied").mkdir(parents=True)
    before = "/* ── E ── */\n" + part("u32 r0, u32 r5", "    R0 = r0;\n    R5 = r5;\n", "    call_X(1, obj);\n",
                                    adapter="    f(R5);\n    R0 = 0;\n    SET_FLAGS_NZ(R0);\n").strip()
    cs = {"X": CALLEE}
    after = unwrap.convert_part(before, cs, "", [])[0]
    assert "GUEST_CALL" not in after
    (game / "a.c").write_text('#include "game.h"\n\n' + after + "\n")
    (store / "applied" / "E.json").write_text(unwrap.json.dumps({"before": before, "after": after, "callees": ["X"]}))
    works = lambda text: "GUEST_CALL(X)" in text
    assert unwrap.narrow("E", lambda text: False, cs, game, store) is None          # it fails without the unwrap too
    assert unwrap.narrow("E", works, cs, game, store) == ["X"]
    assert unwrap.refused(store / "refused.json") == {"E": ["X"]}
    assert unwrap.narrow("E", works, cs, game, store) == ["X"]                      # stored before, but the tree has the old text
    (game / "a.c").write_text('#include "game.h"\n\n' + before + "\n")
    assert unwrap.narrow("E", works, cs, game, store) is None                       # the tree has another text by now


def test_a_direct_call_that_leaves_a_saved_register_changed_goes_back(tmp_path, monkeypatch):
    game, store = tmp_path / "game", tmp_path / "store"
    game.mkdir()
    store.mkdir()
    before = "/* ── E ── */\ntext"
    (game / "a.c").write_text('#include "game.h"\n\n' + before + "\n")
    monkeypatch.setattr(unwrap, "OUT", store)
    monkeypatch.setattr(unwrap, "callees", lambda g: {"X": CALLEE, "Y": CALLEE})
    applied = []

    def apply(names, g, s):
        calls = [c for c in ("X", "Y") if c not in unwrap.refused().get("E", [])]
        applied.append(calls)
        (store / "applied").mkdir(exist_ok=True)
        (store / "applied/E.json").write_text(unwrap.json.dumps({"before": before, "after": "direct", "callees": calls}))
        unwrap.put_back({"E": "/* ── E ── */\ndirect " + " ".join(calls)}, g)
        return {"E": {"callees": calls}}
    monkeypatch.setattr(unwrap, "apply", apply)
    leaving = lambda names, direct, g: {"E": ["X"]} if "X" in direct["E"] else {}
    assert unwrap.apply_checked(["E"], game, None, leaving) == {"E": {"callees": ["Y"]}}
    assert applied == [["X", "Y"], ["Y"]] and unwrap.refused(store / "refused.json") == {"E": ["X"]}
    assert (game / "a.c").read_text().endswith("direct Y\n")


def test_a_compound_assignment_of_any_operator_is_read() -> None:
    short, long = ("{ R0 = x(R1); %s RETURN_TO_CALLER(); }" % x for x in ("R0 *= 3; R0 ^= 1;", "R0 = R0 * (3); R0 = R0 ^ (1);"))
    assert vars(adapters.read("X", short)) == vars(adapters.read("X", long))


def test_a_type_with_inner_unions_is_found_whole() -> None:
    first = "typedef struct {\n    u8 a;\n} First;\n"
    union = "typedef union {\n    u32 word;\n    struct {\n        u8 x, y;\n    } at;\n} Both;\n"
    text = "\n" + first + "\n" + union + "\nstruct Tagged {\n    union {\n        u8 b;\n        u16 h;\n    };\n};\n"
    assert unwrap.result_type("First", text) == first
    assert unwrap.result_type("Both", text) == union
    assert (tagged := unwrap.result_type("struct Tagged", text)) and tagged.count("{") == 2
    assert unwrap.result_type("Missing", text) is None


def test_move_type_sizes_and_twice() -> None:
    """Array sizes are written as numbers, also inside an expression; a type that is parameter and result moves once."""
    from types import SimpleNamespace
    text = "enum { COUNT = 3, SIZE = 0x58 };\n\ntypedef struct {\n    u32 a[COUNT];\n    u8 pad[SIZE - sizeof(u32)];\n} MoveMe;\n"
    out: list = []
    for what in ("parameter", "result"):
        unwrap.move_type("MoveMe", what, SimpleNamespace(file="x.c", name="f"), text, {"u32", "u8"}, {}, unwrap.GAME, out)
    assert len(out) == 1 and "a[3]" in out[0][2] and "pad[0x58 - sizeof(u32)]" in out[0][2]
