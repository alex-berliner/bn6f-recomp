"""tools/layout.py export_conflicts: a global C name defined in two files (the link fails)."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import layout  # noqa: E402

A = "/* ── fa ── */\nstatic void helper(void) {}\nvoid fa(void) { helper(); }\n"
B_STATIC = "/* ── fb ── */\nstatic void helper(void) {}\nvoid fb(void) { helper(); }\n"
B_GLOBAL = "/* ── fb ── */\nvoid helper(void) {}\nvoid fb(void) { helper(); }\n"
A_GLOBAL = "/* ── fa ── */\nvoid helper(void) {}\nvoid fa(void) { helper(); }\n"


def test_static_helpers_do_not_clash():
    assert layout.export_conflicts({"a.c": A, "b.c": B_STATIC}, {"a.c": A, "b.c": B_STATIC}) == []


def test_a_new_global_helper_is_refused():
    c = layout.export_conflicts({"a.c": A_GLOBAL, "b.c": B_STATIC}, {"a.c": A_GLOBAL, "b.c": B_GLOBAL})
    assert len(c) == 1 and c[0].blame == ("fb",) and c[0].name == "helper"
    assert "defined in a.c too (a global C name defined in two files)" in c[0].text


def test_an_old_duplicate_blocks_nothing():
    both = {"a.c": A_GLOBAL, "b.c": B_GLOBAL}
    assert layout.export_conflicts(both, both) == []


def test_declarations_macros_and_comments_are_not_definitions():
    b = ("/* ── fb ── */\nextern int helper(void);\nvoid helper(void);\nextern int x;\n"
         "/* void helper(void) {} */\n#define helper2 1\nvoid fb(void) {}\n")
    assert layout.export_conflicts({}, {"a.c": A_GLOBAL, "b.c": b}) == []


def test_static_inline_and_objects():
    a = "static inline int g(void) { return 1; }\nint table[4] = {0};\n"
    b = "static inline int g(void) { return 2; }\nint table[4] = {1};\n"
    c = layout.export_conflicts({}, {"a.c": a, "b.c": b})
    assert {x.name for x in c} == {"table"}


def test_a_member_named_like_a_neighbours_function_is_no_use():
    a = "/* ── fa ── */\nstatic int flags(void) { return 1; }\nvoid fa(void) { flags(); }\n"
    b = "/* ── fb ── */\nint fb(T *p) { return get(p).flags + p->flags; }\n"
    parts = layout.parts_of("x.c", a + "\n" + b)[1]
    assert layout.part_problems("x.c", parts) == []
    parts = layout.parts_of("x.c", a + "\n" + b.replace("p->flags", "flags()"))[1]
    assert len(layout.part_problems("x.c", parts)) == 1
    macro = a.replace("static int flags(void) { return 1; }", "#define flags() 1")
    assert len(layout.part_problems("x.c", layout.parts_of("x.c", macro + "\n" + b)[1])) == 1
