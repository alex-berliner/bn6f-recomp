"""Tests of tools/struct_sig.py: python3 -m pytest tools/test_struct_sig.py -q

The step is text to text over a tree of parts, so each test gives it parts and reads what comes out. The struct
model is the real cport/include/bn6f_structs.h (BattleObject, ObjectHeader, GameState)."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import struct_sig as ss  # noqa: E402

CALLEE = """/* ── a ── */
u32 hit(u32 obj_addr, u32 n) {
    BattleObject *obj = G(BattleObject, obj_addr);
    obj->Flags = (u8)n;
    return obj->Index;
}

Next hit_8000000(void) {
    R0 = hit(R5, R0);
    RETURN_TO_CALLER();
}
"""


def tree(**parts: str) -> ss.Tree:
    return ss.run(ss.Tree({k: v for k, v in parts.items()}))


def test_prologue_parameter_is_retyped_and_the_adapter_converts():
    t = tree(a=CALLEE)
    assert "u32 hit(BattleObject *obj, u32 n) {" in t.text["a"]
    assert "G(BattleObject, obj_addr)" not in t.text["a"]
    assert "R0 = hit(G(BattleObject, R5), R0);" in t.text["a"]
    assert [op["fn"] for op in t.ops] == ["hit"]


def test_a_typed_pointer_is_passed_as_it_is():
    caller = """/* ── b ── */
static void again(BattleObject *o) {
    hit((u32)(uintptr_t)o, 1);
}
"""
    callee = CALLEE.replace("u32 hit(", "u32 hit(").replace("Next hit_8000000", "Next hit_8000000")
    t = tree(a=callee, b="u32 hit(u32 obj, u32 n);\n" + caller)
    assert "u32 hit(BattleObject *obj, u32 n);" in t.text["b"]       # prototype
    assert "    hit(o, 1);" in t.text["b"]
    assert t.ops[0]["callers"].get("typed pointer passed", 0) == 1


def test_a_u32_variable_is_converted_at_the_caller():
    caller = """/* ── b ── */
u32 hit(u32 obj, u32 n);
static void again(u32 x) {
    u32 y = x + 4;
    hit(y, 1);
}
"""
    t = tree(a=CALLEE, b=caller)
    assert "hit(G(BattleObject, y), 1);" in t.text["b"]
    assert t.ops[0]["callers"]["u32 variable"] == 1


def test_a_forwarder_wrapper_is_retyped_and_so_are_its_callers():
    wrapper = """/* ── b ── */
u32 hit(u32 obj, u32 n);
static inline u32 call_hit(u32 battle_obj, u32 n) {
    return hit(battle_obj, n);
}

static void use(void) {
    BattleObject *o = G(BattleObject, eToolkit.BattleObjectPtr);
    call_hit((u32)(uintptr_t)o, 2);
}
"""
    t = tree(a=CALLEE, b=wrapper)
    assert "static inline u32 call_hit(BattleObject *battle_obj, u32 n) {\n    return hit(battle_obj, n);" in t.text["b"]
    assert "call_hit(o, 2);" in t.text["b"]
    assert {op["fn"] for op in t.ops} == {"hit", "call_hit"}


def test_address_used_as_a_number_reads_as_a_cast():
    code = """/* ── a ── */
u32 next_addr(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    return obj_addr + obj->Index;
}
"""
    t = tree(a=code)
    assert "u32 next_addr(BattleObject *obj) {" in t.text["a"]
    assert "return (u32)(uintptr_t)obj + obj->Index;" in t.text["a"]


def test_a_forwarder_without_a_prologue():
    code = """/* ── a ── */
static void poke(u32 s) {
    G(GameState, s)->MapGroup = 1;
}
"""
    t = tree(a=code)
    assert "static void poke(GameState *s) {" in t.text["a"]
    assert "G(GameState, s)" not in t.text["a"]


def test_object_header_takes_the_documented_cast():
    header = """/* ── a ── */
void touch(u32 h_addr) {
    ObjectHeader *h = G(ObjectHeader, h_addr);
    h->Flags = 1;
}
"""
    caller = """/* ── b ── */
void touch(u32 h);
static void go(BattleObject *obj) {
    touch((u32)(uintptr_t)obj);
}
"""
    t = tree(a=header, b=caller)
    assert "touch((ObjectHeader *)obj);" in t.text["b"]
    assert t.ops[0]["callers"]["ObjectHeader cast"] == 1


def test_another_struct_is_not_converted():
    caller = """/* ── b ── */
u32 hit(u32 obj, u32 n);
static void go(GameState *s) {
    hit((u32)(uintptr_t)s, 1);
}
"""
    t = tree(a=CALLEE, b=caller)
    assert "u32 hit(u32 obj_addr, u32 n)" in t.text["a"]
    assert t.left["caller holds a GameState *, the parameter is BattleObject *"] == 1
    assert t.text["b"] == t.old["b"]


def test_left_as_they_are():
    cases = {
        "assigned": "u32 f(u32 p_addr) {\n    BattleObject *p = G(BattleObject, p_addr);\n    p_addr = 3;\n    return p->Index;\n}\n",
        "its address is taken": "u32 f(u32 p) {\n    G(BattleObject, p)->Index = 1;\n    return g(&p);\n}\n",
        "two struct types": "u32 f(u32 p) {\n    G(BattleObject, p)->Index = 1;\n    return G(GameState, p)->MapGroup;\n}\n",
    }
    for why, code in cases.items():
        t = tree(a="/* ── a ── */\n" + code)
        assert t.text["a"] == t.old["a"], why
        assert t.left[why] == 1, (why, t.left)


def test_a_use_as_a_number_is_written_as_one():
    t = tree(a="/* ── a ── */\nu32 f(u32 p) {\n    G(BattleObject, p)->Index = 1;\n    return p + 1;\n}\n")
    assert "u32 f(BattleObject *p) {\n    p->Index = 1;\n    return (u32)(uintptr_t)p + 1;" in t.text["a"]


def test_a_static_name_in_two_files_is_retyped_in_each():
    part = "/* ── {0} ── */\nstatic u32 f(u32 p) {{\n    return G({1}, p)->{2};\n}}\nNext n_{0}(void) {{\n    R0 = f(R5);\n}}\n"
    t = ss.run(ss.Tree({"a": part.format("a", "BattleObject", "Index"), "b": part.format("b", "GameState", "MapGroup")},
                       {"a": "a.c", "b": "b.c"}))
    assert "f(BattleObject *p)" in t.text["a"] and "R0 = f(G(BattleObject, R5));" in t.text["a"]
    assert "f(GameState *p)" in t.text["b"] and "R0 = f(G(GameState, R5));" in t.text["b"]


def test_a_function_that_returns_a_struct_and_a_field_argument():
    t = tree(a="/* ── a ── */\nstatic struct pair f(u32 p) {\n    struct pair r = { G(CollisionData, p)->CounterTimer, 0 };\n    return r;\n}\n"
               "static struct pair g(BattleObject *o) {\n    return f((uintptr_t)o->CollisionDataPtr);\n}\n")
    assert "static struct pair f(CollisionData *p)" in t.text["a"]
    assert "f(o->CollisionDataPtr)" in t.text["a"]


def test_a_name_defined_twice_and_an_address_taken_stay():
    one = "/* ── a ── */\nstatic u32 f(u32 p) {\n    return G(BattleObject, p)->Index;\n}\n"
    two = "/* ── b ── */\nstatic u32 f(u32 p) {\n    return G(BattleObject, p)->Index;\n}\n"
    t = tree(a=one, b=two)
    assert t.text["a"] == t.old["a"] and t.left["the name is defined more than once"] == 2
    taken = "/* ── c ── */\nstatic u32 g(u32 p) {\n    return G(BattleObject, p)->Index;\n}\nstatic u32 (*table[1])(u32) = { g };\n"
    t = tree(c=taken)
    assert t.text["c"] == t.old["c"] and t.left["the function's address is taken"] == 1


def test_groups_are_the_parts_one_retype_touches():
    t = tree(a=CALLEE, b="/* ── b ── */\nu32 hit(u32 obj, u32 n);\nstatic void x(void) { hit(R5, 1); }\n",
             c="/* ── c ── */\nstatic u32 lone(u32 p) {\n    return G(BattleObject, p)->Index;\n}\n")
    gs = ss.groups_of(t)
    assert sorted(g["parts"] for g in gs) == [["a", "b"], ["c"]]


def test_idempotent():
    t = tree(a=CALLEE)
    again = ss.run(ss.Tree(t.text))
    assert again.text == t.text and not again.ops


HIDE = """/* ── callee ── */
void hide(u32 object_address) {
    G(BattleObject, object_address)->Flags = 0;
}
"""


def with_caller(caller: str) -> ss.Tree:
    return ss.Tree({"callee": HIDE, "caller": "/* ── caller ── */\nvoid hide(u32 object_address);\n" + caller})


def test_a_pointer_passed_as_a_number_in_each_form_is_passed_as_it_is():
    for cast in ("(u32)(uintptr_t)", "(uintptr_t)", "(u32)"):
        t = ss.run(with_caller(f"static void step(BattleObject *object) {{\n    hide({cast}object);\n}}\n"))
        assert "hide(object);" in t.text["caller"], cast
        assert "void hide(BattleObject *object_address);" in t.text["caller"]


def test_keep_clean_refuses_a_parameter_that_puts_a_conversion_into_a_clean_part():
    caller = "static void step(u32 *slots) {\n    hide(slots[0]);\n}\n"
    assert "G(BattleObject, slots[0])" in ss.run(with_caller(caller)).text["caller"]
    t = with_caller(caller)
    kept = ss.keep_clean(t.old, t.file)
    assert kept.text == t.old and not kept.lost
