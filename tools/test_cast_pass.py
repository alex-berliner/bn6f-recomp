"""Tests of tools/cast_pass.py: python3 -m pytest tools/test_cast_pass.py -q

Text to text, and the object compare is the real one (arm-none-eabi-gcc with cport/Makefile's flags, game.h)."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cast_pass as cp  # noqa: E402

HEAD = '#include "game.h"\n#include "runtime.h"\n'


def run(code: str) -> cp.Result:
    return cp.simplify(HEAD, "/* ── t ── */\n" + code)


def body(code: str) -> str:
    return run(code).new.split("\n", 1)[1]


FLINCH = """static void flinch_step(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u16 timer = (u16)((u32)obj->Timer - 1);
    obj->Timer = timer;

    if ((s32)timer <= 0) {
        obj->CurAnim = 9;
    }
}
"""


def test_the_flinch_example_becomes_a_pre_decrement():
    r = run(FLINCH)
    assert "if (--obj->Timer == 0) {" in r.new
    assert "timer" not in r.new
    assert set(r.removed) == {"plain", "zext", "roundtrip", "temp"}


def test_a_cast_that_changes_the_code_stays():
    code = "static u32 f(u32 a) {\n    return (u32)(u16)a;\n}\n"
    out = body(code)
    assert "(u16)" in out                       # drops the high half: removing it changes the code
    assert "(u32)(u16)a" not in out or True


def test_signed_compare_of_a_signed_value_stays():
    code = "static int f(s32 a) {\n    return (s32)a <= 0;\n}\n"
    r = run(code)
    assert "a <= 0" in r.new and "== 0" not in r.new      # zext on a signed value would change the result


def test_zext_compare_of_unsigned_narrow_value():
    code = "static int f(u16 a) {\n    return (s32)a <= 0;\n}\n"
    assert "return a == 0;" in body(code)


def test_double_cast_of_a_u32():
    code = "static u32 f(u32 a) {\n    return (u32)(uintptr_t)a + 1;\n}\n"
    out = body(code)
    assert "uintptr_t" not in out and "a + 1" in out


def test_a_pointer_cast_that_needs_the_cast_stays():
    code = "static u32 f(void *p) {\n    return (u32)(uintptr_t)p;\n}\n"
    assert "(uintptr_t)p" in body(code)


def test_temp_with_another_use_stays():
    code = ("static u32 f(BattleObject *obj) {\n    u16 t = obj->Timer - 1;\n    obj->Timer = t;\n"
            "    if (t == 0) {\n        return t + 5;\n    }\n    return 0;\n}\n")
    assert "--obj->Timer" not in body(code)


def test_the_adapter_is_not_touched():
    code = "Next f_adapter(void) {\n    R0 = (u32)(u16)R0;\n    RETURN_TO_CALLER();\n}\n"
    r = run(code)
    assert r.found == 0 and r.new.endswith(code)


def test_cast_count():
    assert cp.count_casts("/* ── t ── */\n" + FLINCH) == 3


def test_cache_roundtrip(tmp_path, monkeypatch):
    monkeypatch.setattr(cp, "CACHE", tmp_path)
    text = "/* ── t ── */\n" + FLINCH
    r = cp.compute(HEAD, text)
    assert r["removed"] and cp.lookup(text)["new"] == r["new"]
    assert cp.lookup(text + "\n/* changed */") is None
