"""Tests of tools/ptr_pass.py, tools/header_sync.py and the use classes of gen_structs: python3 -m pytest tools/test_ptr_pass.py -q"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "abi"))
import gen_structs as gs  # noqa: E402
import header_sync  # noqa: E402
import ptr_pass  # noqa: E402

PART = """/* ── f ── */
u32 f(u32 obj_addr, u32 count) {
    u32 game_state = eToolkit.GameStatePtr;
    u32 slot = eToolkit.BattleStatePtr + oBattleState_Drop;
    G(BattleObject, obj_addr)->RelatedObject1Ptr = 0;
    G(BattleObject, obj_addr)->RelatedObject2Ptr = obj_addr;
    G(BattleObject, obj_addr)->AIDataPtr += 4;
    ST32(G(BattleObject, obj_addr)->CollisionDataPtr + 4, 1);
    G(GameState, eToolkit.GameStatePtr)->ProtectedZenny = (u32)eToolkit.RenderInfoPtr;
    return game_state + slot;
}
"""
FIELDS = {"GameStatePtr", "BattleStatePtr", "RelatedObject1Ptr", "RelatedObject2Ptr", "AIDataPtr", "CollisionDataPtr", "RenderInfoPtr"}


def uses(infer=None):
    return [(u.field, u.kind) for u in ptr_pass.part_uses(PART, FIELDS, infer or {})]


def test_classes():
    got = uses()
    assert ("GameStatePtr", "wrap") in got                    # `u32 game_state = eToolkit.GameStatePtr;`
    assert ("BattleStatePtr", "wrap") in got                  # pointer + offset
    assert ("RelatedObject1Ptr", "null") in got               # `= 0`
    assert ("RelatedObject2Ptr", "store: u32 parameter") in got
    assert ("AIDataPtr", "compound") in got
    assert ("CollisionDataPtr", "wrap") in got                # the use starts at the G( of `G(T, obj)->F`
    assert ("GameStatePtr", "safe") in got                    # G(T, path.F)
    assert ("RenderInfoPtr", "safe") in got                   # an integer cast before the field


def test_a_local_that_struct_infer_types_is_left_to_it():
    assert ("GameStatePtr", "infer") in uses({("f", "game_state"): "GameState"})


def test_edits():
    by = {(u.field, u.kind): u for u in ptr_pass.part_uses(PART, FIELDS, {})}
    lo, hi, new = by[("RelatedObject1Ptr", "null")].edit
    assert (PART[lo:hi], new) == ("0", "NULL")
    lo, hi, new = by[("GameStatePtr", "wrap")].edit
    assert lo == hi and PART[lo:].startswith("eToolkit.GameStatePtr;") and new == "(uintptr_t)"
    lo, hi, new = by[("CollisionDataPtr", "wrap")].edit
    assert PART[lo:].startswith("G(BattleObject, obj_addr)->CollisionDataPtr")


def test_the_wrapped_uses_are_safe_for_the_generator():
    lo, _, new = {(u.field, u.kind): u for u in ptr_pass.part_uses(PART, FIELDS, {})}[("BattleStatePtr", "wrap")].edit
    text = PART[:lo] + new + PART[lo:]
    assert not [u for u in ptr_pass.part_uses(text, {"BattleStatePtr"}, {}) if u.kind != "safe"]


def test_safe_use_rule():
    assert gs.safe_use("x = (uintptr_t)", "+ 4;")             # a cast first: integer arithmetic
    assert gs.safe_use("\n    ", " = 0;")                      # a null store compiles for u32 and for T *
    assert gs.safe_use("\n    ", " = NULL;")
    assert not gs.safe_use("\n    ", " = other;")
    assert not gs.safe_use("u32 a = ", ";")
    assert gs.safe_use("G(T, ", ")->X")
    assert not gs.safe_use("G(T, ", " + 4)")


def test_uses_start_at_the_call_of_a_path():
    text = "    ST32(G(BattleObject, obj)->RelatedObject1Ptr + 4, 1);"
    (name, start, at, end), = gs.field_uses(text, {"RelatedObject1Ptr"})
    assert text[start:].startswith("G(BattleObject, obj)->RelatedObject1Ptr")


def test_header_sync_reads_typed_fields():
    text = ("    Joypad *JoypadPtr;                       /* 0x04 -> Joypad */\n"
            "    u32 GameStatePtr;                        /* 0x3C -> GameState */\n"
            "    u32 Other;                               /* 0x40 -> void */\n")
    assert header_sync.typed_fields(text) == {"JoypadPtr"}
    assert header_sync.known_pointee_fields(text) == {"JoypadPtr", "GameStatePtr"}


FLIP = """/* ── f ── */
static void f(BattleObject *obj, BattleObject *other, u32 value) {
    obj->RelatedObject1Ptr = (uintptr_t)other;
    obj->RelatedObject2Ptr = value;
    obj->AIDataPtr = other->AIDataPtr;
    obj->CollisionDataPtr = 0;
    use(obj->RelatedObject1Ptr);
    G(BattleObject, obj->RelatedObject1Ptr)->Flags = 1;
}
"""


def test_flip_rewrites_every_use(tmp_path, monkeypatch):
    (tmp_path / "f.c").write_text(FLIP)
    fields = {"RelatedObject1Ptr": "BattleObject", "RelatedObject2Ptr": "BattleObject", "AIDataPtr": "AIData", "CollisionDataPtr": "CollisionData"}
    monkeypatch.setattr(ptr_pass, "target_fields", lambda header=None: fields)
    monkeypatch.setattr(gs, "source_files", lambda game=None: [str(tmp_path / "f.c")])
    monkeypatch.setattr(header_sync, "generate", lambda *a, **k: None)
    done, edits, left = ptr_pass.flip(tmp_path)
    out = (tmp_path / "f.c").read_text()
    assert done == fields and not left
    assert "obj->RelatedObject1Ptr = other;" in out
    assert "obj->RelatedObject2Ptr = G(BattleObject, value);" in out
    assert "obj->AIDataPtr = other->AIDataPtr;" in out
    assert "obj->CollisionDataPtr = NULL;" in out
    assert "use((uintptr_t)obj->RelatedObject1Ptr);" in out
    assert "G(BattleObject, obj->RelatedObject1Ptr)->Flags = 1;" in out


def test_flip_leaves_a_field_with_a_compound_assignment(tmp_path, monkeypatch):
    (tmp_path / "f.c").write_text("static void f(BattleObject *obj) {\n    obj->AIDataPtr += 4;\n}\n")
    monkeypatch.setattr(ptr_pass, "target_fields", lambda header=None: {"AIDataPtr": "AIData"})
    monkeypatch.setattr(gs, "source_files", lambda game=None: [str(tmp_path / "f.c")])
    done, edits, left = ptr_pass.flip(tmp_path)
    assert not done and "compound" in left["AIDataPtr"]
