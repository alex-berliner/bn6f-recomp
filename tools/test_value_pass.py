"""tools/value_pass.py: casts of an address to a number's pointer, as loads and back."""
import value_pass as v

PART = "/* ── t ── */\nstatic u32 f(u32 row, u32 i) {\n    %s\n    return 1;\n}\nNext t(void) {\n    f(G(u8, R0), 1);\n}\n"


def test_only_typed_functions_change():
    out = v.as_loads(PART % "u8 *p = G(u8, row + i);")
    assert "u8 *p = &/*G u8*/LD8(row + i);" in out and "f(G(u8, R0), 1);" in out


def test_what_no_field_was_found_for_is_the_cast_again():
    for body in ("u8 *p = G(u8, row + i);", "u16 x = G(u16, row)[i];", "u16 x = G(u16, tab[row])[i];", "u32 x = G(u32, *G(u32, A_x))[i];", "*G(u32, g(row) + 4) = 1;"):
        t = PART % body
        assert v.as_casts(v.as_loads(t)) == t


def test_addresses_read_as_c():
    m = "&/*G u8*/"
    assert v.as_casts(f"g({m}tab[0]);") == "g(tab);"
    assert v.as_casts(f"g({m}tab[i]);") == "g(&tab[i]);"
    assert v.as_casts(f"x = ({m}tab[0])[i];") == "x = tab[i];"
    assert v.as_casts(f"x = *{m}tab[0];") == "x = tab[0];"
    assert v.as_casts(f"g({m}tab[0].k);") == "g(&tab[0].k);"
    assert v.as_casts("g(&/*G u32*/(u32)(uintptr_t)obj->Ptr, &/*G u32*/(u32)obj->Z, &/*G u8*/(u32)obj->B);") \
        == "g((u32 *)&obj->Ptr, (u32 *)&obj->Z, &obj->B);"


def test_a_call_keeps_its_parentheses():
    t = PART % "x = owner_of(G(BattleObject, obj))->HP;"
    assert v.as_casts(v.as_loads(t)) == t


def test_a_whole_object_is_handed_on_as_itself():
    assert v.as_loads(PART % "g(G(u8, row));").count("&/*G u8**/LD8(row)") == 1
    assert v.as_casts("g(&/*G u8**/row->idx_00);") == "g((u8 *)row);" and v.as_casts("x = *&/*G u8**/row->idx_00;") == "x = row->idx_00;"
    assert v.as_casts("g(&/*G u8**/tab[0]);") == "g(tab);" and v.as_casts("g(&/*G u8**/LD8(row));") == "g(G(u8, row));"


def test_hardware_registers_stay_volatile():
    t = PART % "g(G(u16, A_Timer0Control), G(u16, A_Timer0Control + i), G(u32, 0x040000B0));"
    assert v.as_loads(t) == t


def test_the_address_of_a_register_stays_a_number_through_sums_and_calls(tmp_path):
    import pytest
    pytest.importorskip("clang.cindex")
    import value_types as vt
    (tmp_path / "x.c").write_text(
        '#include "game.h"\nstatic void wait(u32 timer, u32 obj) {\n    u32 control = timer + 2;\n    ST16(control, 0);\n    ST16(control, 0x83);\n'
        "    ST16(obj, 1);\n}\nstatic void start(u32 n, u32 obj) {\n    u32 timer = A_Timer0Counter_Reload + n * 4;\n    wait(timer, obj);\n}\n")
    s = vt.Solution(vt.gather(tmp_path, vt.INCLUDE, 1), tmp_path)
    got = {d["name"]: s.type.get(n) for n, d in s.decl.items() if n[0] in "pv" and "wait" in (d["fn"] or ("", ""))[1]}
    assert got == {"timer": None, "control": None, "obj": "u16"}, got
