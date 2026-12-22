"""Tests of tools/verify/check_byte_offsets.py: python3 -m pytest tools/verify/test_byte_offsets.py -q"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_byte_offsets as c  # noqa: E402

T = "math_cosTable"          # a declared s16 table


def mult(body: str, params: str = "u32 x", rest: str = "") -> int:
    text = f"/* ── t ── */\nstatic u32 f({params}) {{\n{body}\n    return {T}[off / sizeof(*{T})];\n}}\n{rest}"
    return next(u[6] for u in c.uses(text) if u[0] == "f")


def test_scaled_values_are_proved():
    assert mult("    u32 off = x << 1;") == 2
    assert mult("    u32 off = ((x >> 8) & 0xFF) * sizeof(u16);") == 2
    assert mult("    u32 off = x & 6;") == 2
    assert mult("    u32 off = x ? 4 : 0;") == 4
    assert mult("    u32 off = 0;\n    while (x--)\n        off += 2;") == 2
    assert mult("    u32 off = 8 + x * 4;") == 4


def test_other_values_are_not():
    assert mult("    u32 off = LD8(x + 4);") == 1
    assert mult("    u32 off = x;") == 1
    assert mult("    u32 off = x << 1;\n    off += 1;") == 1
    assert mult("    u32 off = x << 1;\n    off++;") == 1
    assert mult("    u32 off = x << 1;\n    g(&off);") == 1
    assert mult("    u32 off = (x << 1) >> 1;") == 1
    assert mult("    u32 off = x << 1;\n    if (x)\n        off = x;") == 1


def test_a_parameter_is_what_the_calls_pass():
    call = "Next t(void) {\n    R0 = f(%s);\n    RETURN_TO_CALLER();\n}\n"
    assert mult("", "u32 off", call % "R0 * 2") == 2
    assert mult("", "u32 off", call % "R0") == 1
    assert mult("", "u32 off") == 1


def test_byte_table_read_as_words_is_a_problem():
    code = """/* ── t ── */
static u32 f(u32 entry) {
    u32 table_index = LD8(entry + 4);
    return off_81190F4[table_index / sizeof(*off_81190F4)];
}"""
    assert len(c.problems(code)) == 1
    assert not c.problems(code.replace("LD8(entry + 4)", "LD8(entry + 4) << 2"))


def test_every_reason_is_for_a_table_and_a_power_of_two():
    for (fn, table), (m, why) in c.reasons().items():
        assert m & (m - 1) == 0 and len(why) > 20, (fn, table)
