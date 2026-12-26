"""Tests of the typed pointer fields of tools/abi/gen_structs.py: python3 -m pytest tools/test_gen_structs_ptrs.py -q"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools" / "abi"))
import gen_structs as gs  # noqa: E402

HEADER = (ROOT / "cport" / "include" / "bn6f_structs.h").read_text()


def test_header_asserts_four_byte_pointers():
    assert '_Static_assert(sizeof(void *) == 4' in HEADER


def test_typed_pointer_fields_name_their_pointee():
    typed = re.findall(r"^    (\w+) \*(\w+)(?:\[\d+\])?;\s*/\* 0x[0-9A-F]+ -> (\w+) \*/$", HEADER, re.M)
    assert typed
    assert all(t == pointee for t, _, pointee in typed)


def test_unknown_pointees_stay_u32():
    assert not re.search(r"^    void \*", HEADER, re.M)
    assert re.search(r"^    u32 \w+;\s*/\* 0x[0-9A-F]+ -> void \*/$", HEADER, re.M)


def test_use_classes():
    before, after = gs.SAFE_USE_BEFORE, gs.SAFE_USE_AFTER
    assert before.search("x = G(Joypad, ") and after.match(")->Held")
    assert before.search("y = (u32)") and after.match(";")
    assert before.search("if (") and after.match(" == 0)")
    assert not before.search("u32 a = ")                       # `u32 a = eToolkit.F;` makes an integer of a pointer
    assert not before.search("x = ")
    assert not after.match(" + 0xA0")                          # pointer arithmetic would scale by sizeof(*F)


def test_a_field_with_an_unsafe_use_is_not_typed(monkeypatch):
    class F:
        def __init__(self, name):
            self.name, self.ctype = name, "ptr"

    class E:
        fields = [F("GoodPtr"), F("BadPtr")]

    class T:
        exp = E()

    monkeypatch.setattr(gs, "pointer_uses", lambda names, game=None: {"GoodPtr": [(True, "a.c:1 x")], "BadPtr": [(True, "a.c:2 x"), (False, "a.c:3 y")]})
    assert gs.typable_pointer_fields([T()]) == {"GoodPtr"}


def test_held_fields_override_the_rule(monkeypatch):
    class F:
        def __init__(self, name):
            self.name, self.ctype = name, "ptr"

    class E:
        fields = [F("A"), F("B")]

    class T:
        exp = E()

    monkeypatch.setattr(gs, "pointer_uses", lambda names, game=None: {"A": [(True, "a.c:1 x")], "B": [(False, "a.c:2 x")]})
    monkeypatch.setattr(gs, "HOLD_U32", {"A"})
    monkeypatch.setattr(gs, "HOLD_TYPED", {"B"})
    assert gs.typable_pointer_fields([T()]) == {"B"}


def test_named_field_types_and_views_are_in_the_header():
    for field, pointee in gs.FIELD_TYPES.items():
        struct, name = field.split(".")
        body = re.search(rf"^(?:typedef )?struct {struct} \{{\n(.*?)^\}}", HEADER, re.M | re.S)
        assert body and re.search(rf"^\s+{pointee} \*{name}(?:\[\w+\])?;", body[1], re.M), field
    for field, views in gs.FIELD_VIEWS.items():
        struct, name = field.split(".")
        for pointee, view in views:                            # a view is the same word: same offset as the field
            at = {m[1]: m[2] for m in re.finditer(rf"offsetof\({struct}, (\w+)\) == (0x[0-9A-Fa-f]+)", HEADER)}
            assert at[view] == at[name], f"{field}: {pointee} *{view}"
