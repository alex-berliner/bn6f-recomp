"""Tests of the magic-number rule and the constants pipeline: python3 -m pytest tools/test_constants.py -q"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import constants as cs  # noqa: E402
import north_star as ns  # noqa: E402


def lits(text):
    return [lit for _, lit in ns.magic_numbers(text)]


def test_zero_one_shift_and_naming_statements_are_not_magic():
    assert lits("a = 0; b = 1; c = -1; d = x << 8; e = y >> 4;") == []
    assert lits("enum { A = 4, B = 8 };\nstatic const u32 T[2] = {5, 6};\n#define X 7\n") == []
    assert lits("v = w & 0xFF; u = 0xFFFF & w;") == []


def test_everything_else_is_magic():
    assert lits("obj->CurAction = 4; obj->Timer = 15; u8 b[16]; k = m & 0xF; i = 3u;") == ["4", "15", "16", "0xF", "3u"]
    assert lits("x = y * 0x64;") == ["0x64"]


def classify(code, literal):
    s = code.index(literal)
    return cs.classify(code, s, s + len(literal), "f")


def test_contexts():
    assert classify("o->CurAction = 4;", "4") == "field:?.CurAction" or classify("o->CurAction = 4;", "4").endswith("CurAction")
    assert classify("ST8(p + oBattleObject_CurAction, 4);", "4") == "field:BattleObject.CurAction"
    assert classify("set_event_flag(a, 9);", "9") == "arg:set_event_flag#1"
    assert classify("return 5;", "5") == "ret:f"
    assert classify("u32 a = obj->CurAction; if (a == 8) {}", "8").endswith("CurAction")
    assert classify("x = y[3];", "3") == "idx"


def test_proposals_are_checked():
    values = {4: {"c": [{"function": "flinch"}], "asm": []}}
    ok, why = cs.check_proposal("field:S.F", values, {"prefix": "S_F_", "constants": [
        {"value": 4, "suffix": "FLINCH", "meaning": "m", "cited_functions": ["flinch"]}]}, set())
    assert ok and not why and ok["constants"][0]["name"] == "S_F_FLINCH"
    for bad in ({"value": 4, "suffix": "4", "cited_functions": ["flinch"]},
                {"value": 4, "suffix": "FLINCH", "cited_functions": ["other"]},
                {"value": 9, "suffix": "FLINCH", "cited_functions": ["flinch"]}):
        assert cs.check_proposal("field:S.F", values, {"prefix": "S_F_", "constants": [bad]}, set())[0] is None
    assert cs.check_proposal("field:S.F", values, {"prefix": "S_F_", "constants": [
        {"value": 4, "suffix": "FLINCH", "cited_functions": ["flinch"]}]}, {"S_F_FLINCH"})[0] is None


def test_a_record_is_its_own_family():
    """bn6f_records.h types have no bn6f struct (batch 421 stopped planning on the first one)."""
    import struct_pass
    m = struct_pass.model()
    name, rec = next((n, r) for n, r in m.records.items() if n not in m.structs and r.members)
    assert cs.family(name) == rec.name
    field = next(iter(rec.members))
    assert cs.owner(f"void f({name} *p) {{ p->{field} = 1; }}", "p", 0, field).endswith(f"{rec.name}.{field}")
