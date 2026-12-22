"""Tests of tools/struct_pass.py: python3 -m pytest tools/test_struct_pass.py -q

The pass is text to text, so each test gives it a part and reads what comes out. The header model is the real
cport/include/bn6f_structs.h (Toolkit, Joypad, GameState, RenderInfo, BattleObject, ObjectHeader)."""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import struct_pass as sp  # noqa: E402


def run(code: str) -> tuple[str, sp.Report]:
    return sp.rewrite_part("/* ── t ── */\n" + code)


def body(code: str) -> str:
    return run(code)[0].split("\n", 1)[1]


def test_model_offsets_and_pointees():
    m = sp.model()
    toolkit = m.struct("Toolkit")
    leaf = toolkit.members["RenderInfoPtr"]
    assert (leaf.offset, leaf.ctype, leaf.pointee) == (8, "u32", "RenderInfo")
    assert m.offsets["oToolkit_RenderInfoPtr"] == ("Toolkit", "RenderInfoPtr", 8)
    assert m.globals["eToolkit"] == "Toolkit"
    assert m.struct("BattleObject").members["SpriteData"] == "ObjectSprite"          # a nested struct
    assert any(lf.path.startswith("SpriteData.") for lf in m.struct("BattleObject").leaves)


def test_every_offset_constant_matches_the_header_leaf():
    """oS_F in bn6f_syms.h is the offset of S.F in the header: the model's leaves agree for the whole header."""
    m = sp.model()
    bad = []
    for name, (s, f, v) in m.offsets.items():
        st = m.struct(s)
        leaf = st.members.get(f) if st else None
        if isinstance(leaf, sp.Leaf) and leaf.offset != v:
            bad.append((name, v, leaf.offset))
    assert not bad, bad[:5]


def test_prefix_and_family_compatibility():
    m = sp.model()
    assert m.compatible("ObjectHeader", "BattleObject")
    assert m.compatible("BattleObject", "T1BattleObject")
    assert not m.compatible("Toolkit", "BattleObject")


def test_global_read_and_write():
    out = body("""static void f(u32 v) {
    u32 held = LD16(A_eToolkit + oToolkit_RenderInfoPtr + 0);
}""")
    assert "LD" in out          # a 16-bit read of a 32-bit field is left
    out = body("""static u32 f(u32 v) {
    ST32(A_eToolkit + oToolkit_RenderInfoPtr, v);
    return LD32(A_eToolkit + oToolkit_RenderInfoPtr);
}""")
    # RenderInfoPtr is a typed pointer field (`RenderInfo *`) since the pointer pass: a u32 parameter stored into it is
    # left for struct_sig (docs/PROCESS.md, "store: u32 parameter"), and the read is the pointer as a number
    assert "ST32(A_eToolkit + oToolkit_RenderInfoPtr, v);" in out
    assert "return (u32)(uintptr_t)eToolkit.RenderInfoPtr;" in out
    assert "LD32" not in out


def test_pointer_field_chain():
    out = body("""static u32 f(void) {
    return LD8(LD32(A_eToolkit + oToolkit_GameStatePtr) + oGameState_MapGroup);
}""")
    assert "eToolkit.GameStatePtr->MapGroup" in out      # GameStatePtr is a typed pointer field: no G() cast
    assert "G(" not in out


def test_local_becomes_typed_pointer():
    out = body("""static u32 f(void) {
    u32 gs = LD32(A_eToolkit + oToolkit_GameStatePtr);
    u32 a = LD8(gs + oGameState_MapGroup);
    u32 b = LD8(gs + oGameState_MapNumber);
    call_x(gs);
    return a + b;
}""")
    assert "GameState *gs = eToolkit.GameStatePtr;" in out    # a typed pointer field needs no G() cast
    assert "u32 a = gs->MapGroup;" in out
    assert "call_x((u32)(uintptr_t)gs);" in out


def test_parameter_keeps_its_signature():
    out = body("""static u32 f(u32 joy, u32 x) {
    ST16(joy + oJoypad_Held, x);
    return joy;
}""")
    assert "static u32 f(u32 joy_addr, u32 x) {" in out
    assert "Joypad *joy = G(Joypad, joy_addr);" in out
    assert "joy->Held = x;" in out
    assert "return joy_addr;" in out


def test_reassigned_parameter_uses_the_pointer(monkeypatch):
    monkeypatch.setattr(sp.model().struct("Toolkit").members["JoypadPtr"], "typed", False)   # a u32 field: the cast stays
    out = body("""static u32 f(u32 joy) {
    joy = LD32(A_eToolkit + oToolkit_JoypadPtr);
    return LD16(joy + oJoypad_Held);
}""")
    assert "joy = G(Joypad, eToolkit.JoypadPtr);" in out
    assert "return joy->Held;" in out
    assert "G(Joypad, joy_addr)" in out


def test_constant_alias_of_a_global_is_dropped():
    out = body("""static u32 f(void) {
    u32 tk = A_eToolkit;
    u32 p = LD32(tk + oToolkit_JoypadPtr);
    call_x(tk);
    return p;
}""")
    assert "u32 tk" not in out
    assert "call_x(A_eToolkit);" in out
    assert "eToolkit.JoypadPtr" in out


def test_hardware_register():
    out = body("""static void f(u32 v) {
    ST16(0x04000000, v);
    u32 d = LD16(A_LCDControl);
    ST16(A_LCDControl, d | 0x100);
}""")
    assert "REG_DISPCNT = v;" in out
    assert "u32 d = REG_DISPCNT;" in out
    assert "REG_DISPCNT = d | 0x100;" in out


def test_width_mismatch_is_left_and_reported():
    code = """static u32 f(u32 joy) {
    return LD8(joy + oJoypad_Held);
}"""
    new, rep = run(code)
    assert "LD8(" in new
    assert any("8-bit access of a 16-bit field" in r for _, r, _ in rep.left)


def test_wait_loop_is_left_but_not_a_loop_with_a_store():
    wait = """static void f(void) {
    while (LD8(A_eToolkit + oToolkit_RenderInfoPtr) == 0) {
    }
}"""
    new, rep = run(wait)
    assert "LD" in new                     # a 32-bit read of a 32-bit field would convert; the loop is left
    assert any("wait loop" in r for _, r, _ in rep.left) or "while (LD8" in new
    wait32 = wait.replace("LD8", "LD32")
    new, rep = run(wait32)
    assert "LD32(" in new and any("wait loop" in r for _, r, _ in rep.left)
    busy = """static void f(u32 n) {
    while (LD32(A_eToolkit + oToolkit_RenderInfoPtr) == 0) {
        ST32(A_eToolkit + oToolkit_RenderInfoPtr, n);
    }
}"""
    new, _ = run(busy)
    assert "eToolkit.RenderInfoPtr == 0" in new
    tail = """static void f(void) {
    u32 i = 0;
    do {
        i++;
    } while (LD32(A_eToolkit + oToolkit_RenderInfoPtr) == 0 && i < 5);
}"""
    new, _ = run(tail)
    assert "eToolkit.RenderInfoPtr" in new                 # the `while` that closes a do-while is not a spin loop


def test_hardware_in_a_wait_loop_is_converted():
    out = body("""static void f(void) {
    while (LD16(A_LCDControl) != 160) {
    }
}""")
    assert "REG_DISPCNT != 160" in out


def test_store_used_as_an_expression_is_left():
    new, rep = run("""static u32 f(u32 v) {
    u32 x = (ST32(A_eToolkit + oToolkit_RenderInfoPtr, v), 1);
    return x;
}""")
    assert "ST32(" in new and any("expression" in r for _, r, _ in rep.left)


def test_value_casts_keep_the_u32_semantics():
    out = body("""static u32 f(u32 joy, u32 n) {
    u32 a = LD16(joy + oJoypad_Held);
    u32 b = LD16(joy + oJoypad_Held) - n;
    u32 c = LD16(joy + oJoypad_Held) < n;
    return a + b + c + (LD16(joy + oJoypad_Pressed) & 3);
}""")
    assert "u32 a = joy->Held;" in out
    assert "(u32)joy->Held - n" in out
    assert "(u32)joy->Held < n" in out
    assert "(joy->Pressed & 3)" in out


def test_signed_reads_of_unsigned_fields_and_back():
    m = sp.model()
    s8 = [(s, n) for s, st in m.structs.items() for n, lf in st.members.items() if isinstance(lf, sp.Leaf) and lf.ctype == "s8"]
    assert s8 or True                                      # the header may have none; the cast rule is unit tested here
    fw = sp.FunctionRewriter.__new__(sp.FunctionRewriter)
    fw.lo = 0
    fw.b = " " * 30 + "x = LDS16(a)"
    u16 = sp.Leaf("F", 0, "u16", 0, None, False)
    assert fw.value_text("p->F", u16, "LDS", 16, 34, 34 + 8) == "(s16)p->F"
    fw.b = " " * 30 + "x + LDS16(a)"
    assert fw.value_text("p->F", u16, "LDS", 16, 34, 34 + 8) == "(u32)(s16)p->F"
    s16 = sp.Leaf("F", 0, "s16", 0, None, False)
    fw.b = " " * 30 + "(s32)LDS16(a)"
    assert fw.value_text("p->F", s16, "LDS", 16, 35, 35 + 8) == "p->F"
    fw.b = " " * 30 + "x >> LDS16(a)"
    fw.b = " " * 30 + "LDS16(a) >> 2"
    assert fw.value_text("p->F", s16, "LDS", 16, 30, 38) == "(u32)p->F"
    fw.b = " " * 30 + "LD16(a) >> 2"
    assert fw.value_text("p->F", u16, "LD", 16, 30, 37) == "p->F"
    fw.b = " " * 30 + "x = LD16(a)"
    assert fw.value_text("p->F", s16, "LD", 16, 34, 41) == "(u16)p->F"


def test_literal_offset_on_a_typed_base():
    out = body("""static u32 f(u32 joy) {
    ST16(joy + oJoypad_Held, 1);
    return LD16(joy + 2);
}""")
    assert "joy->Pressed" in out


def test_mixed_structs_keep_the_variable_a_number():
    new, rep = run("""static u32 f(u32 p) {
    ST16(p + oJoypad_Held, 1);
    return LD32(p + oToolkit_RenderInfoPtr);
}""")
    assert "*p" not in new
    assert "G(Joypad, p)->Held = 1;" in new and "G(Toolkit, p)->RenderInfoPtr" in new


def test_object_header_prefix_on_an_object():
    out = body("""static u32 f(u32 o) {
    u32 a = LD8(o + oObjectHeader_Flags);
    u32 b = LD8(o + oBattleObject_PanelX);
    return a + b;
}""")
    assert "BattleObject *o = G(BattleObject, o_addr);" in out
    assert "o->Flags" in out and "o->PanelX" in out


def test_array_member_index_scaled_by_the_element_size():
    m = sp.model()
    arrays = [(s, f) for s, st in m.structs.items() for f, lf in st.members.items()
              if isinstance(lf, sp.Leaf) and lf.count and lf.width == 8 and f"o{s}_{f}" in m.offsets]
    assert arrays
    s, f = arrays[0]
    out = body(f"""static u32 f(u32 p, u32 i) {{
    return LD8(p + o{s}_{f} + i);
}}""")
    assert f"p->{f}[i]" in out


def test_idempotent():
    code = """static u32 f(u32 joy, u32 x) {
    u32 gs = LD32(A_eToolkit + oToolkit_GameStatePtr);
    ST16(joy + oJoypad_Held, x);
    call_x(gs);
    return LD16(joy + 2) + LD8(gs + oGameState_MapGroup) + LD8(joy + 3);
}"""
    once = body(code)
    twice = sp.rewrite_part("/* ── t ── */\n" + once)[0].split("\n", 1)[1]
    assert once == twice


def test_functions_that_are_not_judged_are_not_touched():
    code = """static inline u32 call_foo(u32 joy) {
    return LD16(joy + oJoypad_Held);
}
Next t(void) {
    R0 = LD16(R0 + oJoypad_Held);
    RETURN_TO_CALLER();
}
static u32 g(u32 joy) {
    /* register form: why */
    return LD16(joy + oJoypad_Held);
}"""
    assert body(code) == code


def test_no_capture_of_member_names():
    out = body("""static u32 f(u32 joy) {
    u32 x = LD16(joy + oJoypad_Held);
    return x + other.joy + other->joy;
}""")
    assert "other.joy + other->joy" in out


def test_local_define_as_offset():
    out = body("""#define HELD_OFFSET 0x0
static u32 f(u32 joy) {
    u32 a = LD16(joy + oJoypad_Pressed);
    return a + LD16(joy + HELD_OFFSET);
}""")
    assert "joy->Held" in out and "joy->Pressed" in out


def test_typed_pointer_field_loses_its_cast(monkeypatch):
    """A field that is `T *` in the header (2026-12-11, user): G(T, path.Field) is the path itself; a u32 field, a
    pointee that differs, and anything that is not a plain field path keep their cast."""
    monkeypatch.setattr(sp, "pointer_pointees", lambda: {"JoypadPtr": {"Joypad"}, "RenderInfoPtr": {"RenderInfo"}})
    out = body("""static u32 f(Toolkit *toolkit) {
    Joypad *a = G(Joypad, eToolkit.JoypadPtr);
    Joypad *b = G(Joypad, toolkit->JoypadPtr);
    RenderInfo *c = G(GameState, eToolkit.RenderInfoPtr);
    Joypad *d = G(Joypad, LD32(x));
    Joypad *e = G(Joypad, eToolkit.Other);
    return G(Joypad, eToolkit.JoypadPtr)->Held;
}""")
    assert "Joypad *a = eToolkit.JoypadPtr;" in out
    assert "Joypad *b = toolkit->JoypadPtr;" in out
    assert "G(GameState, eToolkit.RenderInfoPtr)" in out          # the field points to another struct: left
    assert "G(Joypad, LD32(x))" in out and "G(Joypad, eToolkit.Other)" in out
    assert "return eToolkit.JoypadPtr->Held;" in out


def test_adapter_keeps_its_cast(monkeypatch):
    monkeypatch.setattr(sp, "pointer_pointees", lambda: {"JoypadPtr": {"Joypad"}})
    out = body("""static u32 f(void) { return G(Joypad, eToolkit.JoypadPtr)->Held; }
Next f_entry(void) {
    R0 = G(Joypad, eToolkit.JoypadPtr)->Held;
    RETURN_TO_CALLER();
}""")
    assert "return eToolkit.JoypadPtr->Held;" in out
    assert "R0 = G(Joypad, eToolkit.JoypadPtr)->Held;" in out


def test_model_reads_typed_pointer_fields():
    m = sp.model()
    typed = [lf for st in m.structs.values() for lf in st.leaves if lf.typed]
    assert typed and all(lf.ctype == "u32" and lf.pointee for lf in typed)


def test_typed_pointer_field_as_a_number(monkeypatch):
    """LD32 of a field that is a `T *` now: read as a number it stays a number (no scaling by the pointee's size),
    and a store of a number into it is left as it is (a pointer field is assigned a pointer)."""
    leaf = sp.model().struct("Toolkit").members["RenderInfoPtr"]
    monkeypatch.setattr(leaf, "typed", True)
    out = body("""static u32 f(u32 x) {
    u32 end = LD32(A_eToolkit + oToolkit_RenderInfoPtr) + 4;
    ST32(A_eToolkit + oToolkit_RenderInfoPtr, x);
    return end;
}""")
    assert "u32 end = (u32)(uintptr_t)eToolkit.RenderInfoPtr + 4;" in out
    assert "ST32(A_eToolkit + oToolkit_RenderInfoPtr, x);" in out


# ── typed data labels (cport/include/bn6f_data.h, tools/data_types.py) ─────────────────────────────────────

def _data(monkeypatch, **decls):
    import data_types as dt
    table = {n: dt.Decl(n, t, c, 0x08000000, s, k) for n, (t, c, s, k) in decls.items()}
    monkeypatch.setattr(sp.model(), "data", table)


def test_table_index_scaled_by_width(monkeypatch):
    _data(monkeypatch, tbl32=("u32", True, "array", 4), tbl16=("u16", True, "array", 8), tbl8=("u8", True, "array", 8))
    out = body("""static u32 f(u32 i) {
    u32 a = LD32(A_tbl32 + i * 4);
    u32 b = LD16(A_tbl16 + (i << 1));
    u32 c = LD8(A_tbl8 + i);
    return a + b + c;
}""")
    assert "tbl32[i]" in out and "tbl16[i]" in out and "tbl8[i]" in out
    assert "LD" not in out


def test_table_constant_offsets_and_literal_with_index(monkeypatch):
    _data(monkeypatch, tbl16=("u16", True, "array", 8))
    out = body("""static u32 f(u32 i) {
    u32 a = LD16(A_tbl16);
    u32 b = LD16(A_tbl16 + 6);
    u32 c = LD16(A_tbl16 + i * 2 + 4);
    return a + b + c;
}""")
    assert "tbl16[0]" in out and "tbl16[3]" in out and "tbl16[i + 2]" in out


def test_byte_offset_index_becomes_an_element_index(monkeypatch):
    _data(monkeypatch, tbl32=("u32", True, "jump table", 4), tbl16=("u16", True, "array", 8))
    out = body("""static u32 f(u32 state, u32 n) {
    u32 a = LD32(A_tbl32 + state);
    u32 b = LD16(A_tbl16 + (state + n));
    u32 c = LD32(A_tbl32 + state + 4);
    return a + b + c;
}""")
    assert "tbl32[state / sizeof(*tbl32)]" in out
    assert "tbl16[(state + n) / sizeof(*tbl16)]" not in out     # two index terms: left
    assert "tbl32[state / sizeof(*tbl32) + 1]" in out


def test_a_byte_offset_into_a_data_table_must_be_scaled(monkeypatch):
    """`ldr` at an unaligned address rotates the word: `t[off / 4]` is another value (off_81190F4, a byte table)."""
    _data(monkeypatch, tbl32=("u32", True, "array", 4))
    out = body("""static u32 f(u32 kind, u32 raw) {
    u32 off = kind << 2, sum = 0;
    u32 walk = 0;
    u32 mine = LD8(raw);
    while (walk < 16) {
        sum += LD32(A_tbl32 + walk);
        walk += 4;
    }
    return sum + LD32(A_tbl32 + off) + LD32(A_tbl32 + mine) + LD32(A_tbl32 + raw);
}""")
    assert "tbl32[off / sizeof(*tbl32)]" in out and "tbl32[walk / sizeof(*tbl32)]" in out
    assert "LD32(A_tbl32 + mine)" in out and "LD32(A_tbl32 + raw)" in out


def test_scale_forms_sizeof_and_named_constants(monkeypatch):
    _data(monkeypatch, tbl16=("u16", True, "array", 8), tbl32=("u32", True, "array", 4))
    out = body("""#define ENTRY_SIZE 4
static u32 f(u32 i) {
    u32 a = LD16(A_tbl16 + i * sizeof(u16));
    u32 b = LD32(A_tbl32 + i * ENTRY_SIZE);
    u32 c = LD32(A_tbl32 + (i << 2));
    return a + b + c;
}""")
    assert "tbl16[i]" in out and out.count("tbl32[i]") == 2 and "LD" not in out


def test_table_left_when_scaled_by_something_else_or_wrong_width(monkeypatch):
    _data(monkeypatch, tbl32=("u32", True, "array", 4))
    out, rep = run("""static u32 f(u32 off) {
    u32 a = LD32(A_tbl32 + off * 8);
    u32 b = LD16(A_tbl32 + 2);
    u32 c = LD32(A_tbl32 + 6);
    return a + b + c;
}""")
    assert out.count("LD") == 3
    assert any("not scaled" in r for _, r, _ in rep.left)
    assert any("16-bit access of a 32-bit data label" in r for _, r, _ in rep.left)
    assert any("not a multiple" in r for _, r, _ in rep.left)


def test_scalar_read_write_and_signed(monkeypatch):
    _data(monkeypatch, byte_2001802=("u8", False, "scalar", None), shalf=("s16", False, "scalar", None))
    out = body("""static u32 f(u32 v) {
    ST8(A_byte_2001802, 1);
    ST8(A_byte_2001802, v);
    u32 a = LD8(A_byte_2001802);
    u32 b = LDS16(A_shalf);
    return a + b;
}""")
    assert "byte_2001802 = 1;" in out and "byte_2001802 = v;" in out
    assert "LD" not in out and "ST" not in out.replace("static", "")
    assert "shalf" in out


def test_scalar_with_an_offset_is_left(monkeypatch):
    _data(monkeypatch, byte_2001802=("u8", False, "scalar", None))
    out, rep = run("""static u32 f(u32 i) {
    return LD8(A_byte_2001802 + i);
}""")
    assert "LD8" in out and any("past the scalar" in r for _, r, _ in rep.left)


def test_data_read_in_a_wait_loop_stays(monkeypatch):
    _data(monkeypatch, byte_2001802=("u8", False, "scalar", None))
    out = body("""static void f(void) {
    while (LD8(A_byte_2001802) == 0) {
    }
}""")
    assert "LD8(A_byte_2001802)" in out


def test_undeclared_label_is_left(monkeypatch):
    _data(monkeypatch)
    out = body("""static u32 f(u32 i) {
    return LD32(A_off_80F2EE8 + i * 4);
}""")
    assert "LD32(A_off_80F2EE8" in out


# ── record labels (cport/include/bn6f_records.h, tools/data_types.py stage B) ───────────────────────────────

def _record(monkeypatch, label, accesses, shape, addr=0x02001800, rom=False, size=64, stride=None):
    """Declare LABEL as the record the ACCESSES (data_types.infer_record arguments) show, with the struct parsed from its typedef text."""
    import re
    import data_types as dt
    rec = dt.infer_record(label, accesses, addr, rom, size)
    assert not isinstance(rec, str), rec
    text = dt.typedef_text(rec, addr)
    m = sp.model()
    st = sp.Struct(rec.type, rec.type)
    m._parse(st, re.search(r"^typedef struct \w+ \{\n(.*?)^\} \w+;", text, re.S | re.M)[1])
    monkeypatch.setattr(m, "records", {**m.records, rec.type: st})
    monkeypatch.setattr(m, "data", {**m.data, label: dt.Decl(label, rec.type, rom, addr, shape, None, rec.stride)})
    return rec


def _acc(op, width, full=0, scale=None, indexed=False, label="rec"):
    import data_types as dt
    return dt.Access(label, op, width, full, indexed or scale is not None, False, "t", 1, "", False, full,
                     ((("i", scale),) if indexed or scale is not None else ()), "", False)


def test_single_record_fields_by_offset_and_width(monkeypatch):
    _record(monkeypatch, "rec", [_acc("LD", 8, 0), _acc("ST", 8, 1), _acc("LD", 32, 4), _acc("LDS", 16, 8)], "record")
    out = body("""static u32 f(u32 v) {
    ST8(A_rec + 1, v);
    u32 a = LD8(A_rec);
    u32 b = LD32(A_rec + 4);
    u32 c = LDS16(A_rec + 8);
    return a + b + c;
}""")
    assert "rec.unk_01 = v;" in out and "rec.unk_00" in out and "rec.unk_04" in out and "rec.unk_08" in out
    assert "LD" not in out and "ST" not in out.replace("static", "")


def test_record_table_index_and_field(monkeypatch):
    _record(monkeypatch, "rec", [_acc("LD", 32, 4, 12), _acc("LD", 8, 0, 12), _acc("LD", 16, 8, 12)], "record array", stride=12)
    out = body("""#define ROW 12
static u32 f(u32 i, u32 j) {
    u32 a = LD32(A_rec + i * 12 + 4);
    u32 b = LD8(A_rec + (j << 2) * 3);
    u32 c = LD16(A_rec + ROW * j + 8);
    u32 d = LD8(A_rec);
    return a + b + c + d;
}""")
    assert "rec[i].unk_04" in out and "rec[j].unk_08" in out and "rec[0].unk_00" in out
    assert "LD16" not in out and "LD32" not in out


def test_record_byte_array_and_union_members(monkeypatch):
    _record(monkeypatch, "rec", [_acc("ST", 32, 0), _acc("LD", 8, 0, indexed=True), _acc("LD", 8, 1), _acc("LD", 16, 2)], "record", size=8)
    out = body("""static u32 f(u32 i) {
    ST32(A_rec, 0);
    u32 a = LD8(A_rec + i);
    u32 b = LD8(A_rec + 1);
    u32 c = LD16(A_rec + 2);
    return a + b + c;
}""")
    assert "rec.unk_00_u32 = 0;" in out or "rec.unk_00 = 0;" in out
    assert "[i]" in out and "[1]" in out and "rec.unk_02" in out
    assert "LD" not in out


def test_record_reads_it_cannot_place_stay(monkeypatch):
    _record(monkeypatch, "rec", [_acc("LD", 32, 0), _acc("LD", 8, 4)], "record")
    out, rep = run("""static u32 f(u32 i) {
    u32 a = LD16(A_rec);
    u32 b = LD32(A_rec + 2);
    u32 c = LD32(A_rec + i);
    u32 d = LD8(A_rec + 5);
    return a + b + c + d;
}""")
    assert out.count("LD") == 4
    assert sum("field" in r or "index" in r for _, r, _ in rep.left) == 4


def test_record_signed_field_read_unsigned_and_wait_loop(monkeypatch):
    _record(monkeypatch, "rec", [_acc("LDS", 16, 0), _acc("LD", 8, 2)], "record")
    out = body("""static u32 f(void) {
    u32 a = LDS16(A_rec);
    while (LD8(A_rec + 2) == 0) {
    }
    return a;
}""")
    assert "rec.unk_00" in out and "LD8(A_rec + 2)" in out


def test_the_committed_records_header_parses_into_the_model():
    m = sp.model()
    for d in m.data.values():
        if d.shape.startswith("record"):
            st = m.data_struct(d.ctype)
            assert st and st.leaves, d.name


def test_a_local_pointer_into_a_record_table(monkeypatch):
    import data_types as dt
    label = "byte_80E36EC"            # a real address label: label_pointers() follows A_ names of bn6f_syms.h
    rec = _record(monkeypatch, label, [_acc("LD", 32, 0, 8, label=label), _acc("LD", 32, 4, 8, label=label)], "record array",
                  dt.label_addresses()[label], True, 64, 8)
    monkeypatch.setattr(dt, "record_sizes", lambda *a: {rec.type: 8})
    out = body("""static u32 f(BattleObject *obj, u32 n) {
    u32 e = A_byte_80E36EC + (u32)obj->Alliance * 8;
    u32 sum = LD32(e) + LD32(e + 4);
    while (n--) {
        e += 8;
        sum += LD32(e + 12);
    }
    g(e);
    return sum;
}""")
    assert "const Rec_byte_80E36EC *e = &byte_80E36EC[" in out
    assert "e->unk_00 + e->unk_04" in out and "e[1].unk_04" in out
    assert "e += 1;" in out and "g((u32)(uintptr_t)e)" in out and "LD32" not in out


def test_a_local_pointer_that_does_not_fit_stays_a_number(monkeypatch):
    import data_types as dt
    label = "byte_80E36EC"
    rec = _record(monkeypatch, label, [_acc("LD", 32, 0, 8, label=label)], "record array", dt.label_addresses()[label], True, 64, 8)
    monkeypatch.setattr(dt, "record_sizes", lambda *a: {rec.type: 8})
    for use in ("LD16(e)", "LD32(e + 4)"):            # another width, a field the record does not have
        out = body("static u32 f(u32 i) {\n    u32 e = A_byte_80E36EC + i * 8;\n    return %s;\n}" % use)
        assert "u32 e = A_byte_80E36EC + i * 8;" in out and use in out


def test_a_member_access_in_an_index_is_not_a_minus():
    b = "A_x + (u32)obj->Param1 * 2"
    assert len(sp.sum_terms(b, 0, len(b))) == 2
    assert sp.sum_terms("a - b", 0, 5) is None


def test_the_address_of_a_typed_global_needs_no_cast():
    out = body("u32 f(void) {\n    u32 x = G(Toolkit, A_eToolkit)->UnusedGarbage;\n    g(G(Toolkit, A_eToolkit));\n    return x;\n}\n")
    assert "u32 x = eToolkit.UnusedGarbage;" in out and "g(&eToolkit);" in out


def test_a_name_with_two_declarations_is_left():
    code = "u32 f(u32 v) {\n    if (v) {\n        BattleObject *t = G(BattleObject, v);\n        return LD8(t + 1);\n    }\n    {\n        u32 a, t;\n        t = LD8(v);\n        a = t;\n        return a;\n    }\n}\n"
    out, rep = run(code)
    assert "u32 a, t;" in out and any("two declarations" in r for _, r, _ in rep.left)


def test_a_byte_index_into_an_array_is_left():
    """2026-12-21: `LD32(A_off_81190F4 + index)` with an index that is no multiple of 4 is a rotated load; `[index / 4]` is not
    (beastsp_r1 failed: a palette read). Only a jump table's index is known to be a whole entry."""
    code = "u32 f(u32 index) {\n    return LD32(A_off_81190F4 + index);\n}\n"
    out, rep = run(code)
    assert "LD32(A_off_81190F4 + index)" in out and any("byte offset" in r for _, r, _ in rep.left)
    assert "off_810EDAC[state / sizeof(*off_810EDAC)]" in body("u32 f(u32 state) {\n    return LD32(A_off_810EDAC + state);\n}\n")


def test_a_named_offset_read_with_another_width():
    out = body("""u32 f(BattleObject *obj) {
    ST32(obj + oBattleObject_ExtraVars + 4, 0);
    ST16((uintptr_t)obj + oBattleObject_ExtraVars + 8, 1);
    return LD32((u32)(uintptr_t)obj + oBattleObject_X);
}
""")
    assert "obj->ExtraWord64 = 0;" in out and "obj->ExtraHalf68 = 1;" in out and "return obj->XCoord;" in out
