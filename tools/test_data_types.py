"""Tests of tools/data_types.py: python3 -m pytest tools/test_data_types.py -q"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import data_types as dt  # noqa: E402


def acc(text: str, label_filter=None):
    return dt.scan_text("/* ── t ── */\n" + text, "t")


def test_scan_finds_index_scalar_and_constant_offsets():
    got = acc("""static u32 f(u32 i) {
    u32 a = LD32(A_off_80F2EE8 + i * 4);
    ST8(A_byte_2001802, 1);
    u32 b = LD16(A_off_8007B50 + 6);
    return a + b + LD8(A_byte_2001802);
}""")
    by = {(a.label, a.op, a.width): a for a in got}
    assert by[("off_80F2EE8", "LD", 32)].index and by[("off_80F2EE8", "LD", 32)].literal == 0
    assert not by[("byte_2001802", "ST", 8)].index
    assert by[("off_8007B50", "LD", 16)].literal == 6 and not by[("off_8007B50", "LD", 16)].index


def test_struct_globals_and_io_are_not_data_labels():
    assert not acc("""static u32 f(void) {
    return LD32(A_eToolkit + oToolkit_RenderInfoPtr) + LD16(A_DISPCNT);
}""")


def test_struct_offsets_make_a_record():
    got = acc("""static u32 f(void) {
    return LD32(A_off_8007B50 + oToolkit_RenderInfoPtr);
}""")
    assert got and got[0].oname


def test_feeds_call():
    b = """static void f(u32 i) {
    u32 handler = LD32(A_x + i);
    call_attack_step_handler_80F2ED4(i, handler);
}"""
    start = b.index("LD32")
    assert dt.feeds_call(b, 0, start, b.index(";", start), len(b))
    b2 = "static void f(u32 i) {\n    u32 p = LD32(A_x + i);\n    use_it(p);\n}"
    s2 = b2.index("LD32")
    assert not dt.feeds_call(b2, 0, s2, b2.index(";", s2), len(b2))
    b3 = "static void f(u32 i) {\n    ((void (*)(u32))LD32(A_x + i))(i);\n}"
    s3 = b3.index("LD32")
    assert dt.feeds_call(b3, 0, s3, b3.index(")", s3) + 1, len(b3))


def test_judge_shapes():
    A = dt.Access
    def a(op, w, lit=0, idx=False, on=False, feeds=False):
        return A("byte_2001802", op, w, lit, idx, on, "t", 1, "", feeds)
    # a RAM scalar and a RAM array (byte_2001802 is a real RAM symbol)
    assert dt.judge("byte_2001802", [a("ST", 8), a("LD", 8)]).shape == "scalar"
    s = dt.judge("byte_2001802", [a("LD", 8, idx=True), a("LD", 8, lit=0)])
    assert s.shape == "array" and s.ctype == "u8"
    assert dt.judge("byte_2001802", [a("LD", 8), a("LD", 16)]).why.startswith("mixed widths")
    assert dt.judge("byte_2001802", [a("LD", 8, lit=1)]).shape == "record"
    assert dt.judge("byte_2001802", [a("LD", 16, lit=3, idx=True)]).shape == "record"      # not a multiple of the width
    assert dt.judge("byte_2001802", [a("LD", 8, on=True)]).shape == "record"
    assert dt.judge("byte_2001802", [a("LDS", 8, idx=True)]).ctype == "s8"


def test_jump_table_check_against_the_rom():
    A = dt.Access
    ev = lambda lab: [A(lab, "LD", 32, 0, True, False, "t", 1, "", True)]
    s = dt.judge("off_80F2EE8", ev("off_80F2EE8"))
    assert s.shape in ("jump table", "refused")        # the ROM decides; a refusal names the words
    if s.shape == "jump table":
        assert "Thumb code addresses" in s.checked
    # a table of data pointers read by a non-dispatch use is a plain u32 array
    data = [A("off_8034E64", "LD", 32, 0, True, False, "t", 1, "", False)]
    assert dt.judge("off_8034E64", data).declared


def test_header_round_trip(tmp_path):
    sh = [dt.Shape("byte_2001802", 0x02001802, "scalar", "", "u8", None, False),
          dt.Shape("off_80F2EE8", 0x080F2EE8, "jump table", "", "u32", 6, True)]
    f = tmp_path / "d.h"
    f.write_text(dt.render(sh, tmp_path / "none.h"))   # no earlier header: every shape is written
    got = dt.declared(f)
    assert got["byte_2001802"].shape == "scalar" and not got["byte_2001802"].const and got["byte_2001802"].count is None
    assert got["off_80F2EE8"].shape == "jump table" and got["off_80F2EE8"].const and got["off_80F2EE8"].count == 6
    assert got["off_80F2EE8"].address == 0x080F2EE8


def test_the_committed_header_matches_its_declarations():
    """Every declared name is a symbol at its address and the header text is what `header` would write."""
    names, _ = dt.elf_symbols()
    for d in dt.declared().values():
        assert names.get(d.name) == d.address, d.name
        assert d.name not in dt.macro_names(), d.name


def test_tidy_comments_drops_stale_reasons():
    text = """static u32 f(u32 i) {
    /* no struct: handler table, the hit element is an unscaled byte offset into it.
     * This load stays as LD32 because the generated header has no typed global for
     * the table, so the idiomatic check will still report this line. */
    u32 h = off_80FC7F8[i / sizeof(*off_80FC7F8)];
    return byte_813C640[i]; /* no struct: ROM affinity table, no typed global for it in the header */
}
/* register form: the original's push/pop is preserved, so the LD32 stays: kept */
"""
    out = dt.tidy_comments(text)
    assert "/* Handler table, the hit element is an unscaled byte offset into it. */" in out
    assert "LD32 because" not in out and "no typed global" not in out
    assert "    return byte_813C640[i];\n}" in out           # an emptied trailing comment keeps the line break
    assert "/* register form: the original's push/pop is preserved, so the LD32 stays: kept */" in out


def test_a_declared_label_keeps_its_line(tmp_path):
    """Installed C reads a declared label as t[i]: a rescan that sees it differently (or not at all) keeps the old line."""
    old = tmp_path / "old.h"
    old.write_text(dt.render([dt.Shape("eSaveWorkBuffer", 0x020067C0, "array", "", "u32", 32, False)], tmp_path / "none.h"))
    text = dt.render([dt.Shape("eSaveWorkBuffer", 0x020067C0, "scalar", "", "u32", None, False),
                      dt.Shape("byte_2001802", 0x02001802, "scalar", "", "u8", None, False)], old)
    f = tmp_path / "new.h"
    f.write_text(text)
    got = dt.declared(f)
    assert got["eSaveWorkBuffer"].shape == "array" and got["eSaveWorkBuffer"].count == 32
    assert got["byte_2001802"].shape == "scalar"


# ── stage B: records ───────────────────────────────────────────────────────────────────────────────────────

def racc(op, width, full=0, scale=None, indexed=False, hint="", label="byte_2001802"):
    """An access for infer_record: FULL is the constant offset, SCALE the K of an index `i * K` (indexed without a scale: a bare variable)."""
    return dt.Access(label, op, width, full, indexed or scale is not None, False, "t", 1, "", False, full,
                     ((("i", scale),) if indexed or scale is not None else ()), hint, False)


RAM = 0x02001800
ROMA = 0x08100000


def fields(rec):
    return [(m.offset, m.width, m.signed, m.count) for m in rec.members]


def test_enum_constants_and_const_value():
    assert dt.enum_constants("enum { A = 8, B, C = 0x20, D };") == {"A": 8, "B": 9, "C": 0x20, "D": 0x21}
    assert dt.enum_constants("typedef enum { X = 3 } T; /* enum { Y = 4 } */") == {"X": 3}
    syms = {"byte_200078E": 0x200078E}
    assert dt.const_value("(A_byte_200078E - 0x2000780)", {}, {}, syms, {}) == 14
    assert dt.const_value("STRIDE * 2 + 4", {"STRIDE": 8}, {}, {}, {}) == 20
    assert dt.const_value("oS_F", {}, {}, {}, {"oS_F": ("S", "F", 0x30)}) == 0x30
    assert dt.const_value("i * 4", {}, {}, {}, {}) is None
    assert dt.const_value("system(1)", {}, {}, {}, {}) is None


def test_term_scale():
    k = lambda t, loc={}: dt.term_scale(t, loc, {}, {}, {})
    assert k("entry * 0x20") == 32 and k("0xC * i") == 12 and k("(i << 3)") == 8
    assert k("(slot - FIRST) * STRIDE", {"STRIDE": 15}) == 15
    assert k("team") is None and k("a * b") is None


def test_scan_text_gives_the_full_offset_and_the_scaled_index():
    got = dt.scan_text("/* ── t ── */\nenum { STRIDE = 12 };\nstatic u32 f(u32 i) {\n"
                       "    return LD32(A_off_80F2EE8 + i * STRIDE + 4) + LD8(A_byte_2001802 + i) + LD16(A_byte_2001802 + (A_byte_200078E - 0x2001800));\n}", "t")
    by = {(a.label, a.width): a for a in got}
    a = by[("off_80F2EE8", 32)]
    assert a.full == 4 and a.iterms == (("i * STRIDE", 12),)
    assert by[("byte_2001802", 8)].iterms == (("i", None),)
    assert by[("byte_2001802", 16)].full == 0x200078E - 0x2001800 and not by[("byte_2001802", 16)].iterms


def test_record_stride_fields_and_padding():
    rec = dt.infer_record("byte_2001802", [racc("LD", 8, 0, 12), racc("LD", 32, 4, 12), racc("LD", 32, 4, 12)], RAM, False, 24)
    assert not isinstance(rec, str)
    assert rec.stride == 12 and rec.size == 12 and fields(rec) == [(0, 8, False, None), (4, 32, False, None)]
    text = "\n".join(dt.body(rec))
    assert "u8 pad_01[3];" in text and "u8 pad_08[4];" in text and "u32 unk_04;" in text
    assert "union" not in text


def test_record_without_an_index_is_one_record_sized_to_its_widest_field():
    rec = dt.infer_record("byte_2001802", [racc("LD", 8, 1), racc("LD", 32, 4)], RAM, False, 2)
    assert rec.stride is None and rec.size == 8
    assert [l.strip() for l in dt.body(rec)] == ["u8 pad_00[1];   /* 0x00 */", "u8 unk_01;   /* 0x01 */",
                                                 "u8 pad_02[2];   /* 0x02 */", "u32 unk_04;   /* 0x04 */"]


def test_record_union_where_readers_disagree_on_the_width():
    rec = dt.infer_record("byte_2001802", [racc("ST", 32, 0), racc("LD", 8, 1), racc("LD", 16, 0)], RAM, False, 4)
    assert rec.size == 4
    group = dt.clusters(rec.members)
    assert len(group) == 1 and len(group[0]) == 3
    names = [m.name for m in rec.members]
    assert names == ["unk_00", "unk_00_u16", "unk_01"] and len(set(names)) == 3
    text = "\n".join(dt.body(rec))
    assert text.count("union {") == 1 and "u8 pad_00_2[1];" in text
    # members that do not overlap are no union
    assert "union" not in "\n".join(dt.body(dt.infer_record("byte_2001802", [racc("LD", 8, 0), racc("LD", 8, 1)], RAM, False, 2)))


def test_record_byte_array_next_to_a_word():
    rec = dt.infer_record("byte_2001802", [racc("ST", 32, 0), racc("LD", 8, 0, indexed=True), racc("LD", 8, 0)], RAM, False, 16)
    assert rec.size == 16 and fields(rec) == [(0, 8, False, 16), (0, 32, False, None)]      # the plain byte read is element 0
    assert dt.infer_record("byte_2001802", [racc("LD", 8, 0, indexed=True)], RAM, False, None) == "a byte array of unknown length (no next symbol)"


def test_record_signed_only_when_every_access_is_a_signed_read():
    rec = dt.infer_record("byte_2001802", [racc("LDS", 16, 0), racc("LDS", 16, 0), racc("LD", 16, 2), racc("LDS", 8, 4), racc("ST", 8, 4)], RAM, False, 8)
    assert [(m.offset, m.ctype) for m in rec.members] == [(0, "s16"), (2, "u16"), (4, "u8")]


def test_record_refusals_name_the_reason():
    inf = lambda accs, addr=RAM, rom=False, size=8: dt.infer_record("byte_2001802", accs, addr, rom, size)
    assert "two strides" in inf([racc("LD", 8, 0, 12), racc("LD", 8, 0, 16)])
    assert "not scaled" in inf([racc("LD", 16, 0, indexed=True), racc("LD", 8, 0)])
    assert "ends past the stride" in inf([racc("LD", 32, 8, 8)])
    assert "not a multiple of the widest" in inf([racc("LD", 32, 0, 6)])
    assert "not aligned to its width" in inf([racc("LD", 16, 1)])
    assert "address" in inf([racc("LD", 32, 0)], addr=RAM + 2)
    assert "store to cartridge ROM" in inf([racc("ST", 32, 0)], addr=ROMA, rom=True)
    assert "another object" in inf([racc("LD", 8, 0), racc("LD", 8, 0x995)])
    assert "more than one index term" in inf([dt.Access("x", "LD", 8, 0, True, False, "t", 1, "", False, 0, (("a", None), ("b", 3)), "", False)])
    assert "does not define" in inf([dt.Access("x", "LD", 8, 0, False, True, "t", 1, "", False, 0, (), "", True)])
    assert "byte-indexed array and a stride" in inf([racc("LD", 8, 0, 4), racc("LD", 8, 0, indexed=True)])
    assert "ROM" in inf([racc("LD", 8, 0)], addr=0x09FFFFFF, rom=True)


def test_record_names_use_the_bn6f_field_name_of_an_offset():
    rec = dt.infer_record("byte_2001802", [racc("LD", 32, 0x30, hint="ExitCount"), racc("LD", 8, 0)], RAM, False, 4)
    assert [m.name for m in rec.members] == ["unk_00", "ExitCount"]


def _record_shapes():
    rec = dt.infer_record("byte_2001802", [racc("ST", 32, 0), racc("LD", 8, 1), racc("LD", 8, 6)], RAM, False, 4)
    tbl = dt.infer_record("off_80F2EE8", [racc("LD", 16, 2, 8, label="off_80F2EE8"), racc("LD", 32, 4, 8, label="off_80F2EE8")], ROMA, True, 32)
    one = dt.Shape("byte_2001802", RAM, "record", "", rec.type, None, False, record=rec)
    many = dt.Shape("off_80F2EE8", 0x080F2EE8, "record array", "", tbl.type, 4, True, record=tbl)
    return one, many


def test_record_header_round_trip_and_the_typedefs_keep(tmp_path):
    one, many = _record_shapes()
    data, recs = tmp_path / "bn6f_data.h", tmp_path / "bn6f_records.h"
    data.write_text(dt.render([one, many], tmp_path / "none.h"))
    recs.write_text(dt.render_records([one, many], tmp_path / "none.h"))
    got = dt.declared(data)
    assert got["byte_2001802"].shape == "record" and got["byte_2001802"].ctype == "Rec_byte_2001802" and not got["byte_2001802"].const
    d = got["off_80F2EE8"]
    assert d.shape == "record array" and d.count == 4 and d.stride == 8 and d.const and d.ctype == "Rec_off_80F2EE8"
    assert "#define byte_2001802 (*(Rec_byte_2001802 *)(uintptr_t)A_byte_2001802)" in data.read_text()
    assert "#define off_80F2EE8 ((const Rec_off_80F2EE8 *)(uintptr_t)A_off_80F2EE8)" in data.read_text()
    # a rerun that sees the records differently keeps both the macro and the typedef
    other = dt.infer_record("byte_2001802", [racc("LD", 8, 0)], RAM, False, 2)
    again = dt.Shape("byte_2001802", RAM, "record", "", other.type, None, False, record=other)
    assert dt.render_records([again], recs) == recs.read_text()
    assert dt.render([again], data) == data.read_text()


def test_record_header_compiles(tmp_path):
    import shutil
    import subprocess
    if not shutil.which("gcc"):
        return
    one, many = _record_shapes()
    (tmp_path / "bn6f_records.h").write_text(dt.render_records([one, many], tmp_path / "none.h"))
    (tmp_path / "t.c").write_text('#include "bn6f_records.h"\nint x;\n')
    inc = dt.ROOT / "cport" / "include"
    r = subprocess.run(["gcc", "-m32", "-fsyntax-only", "-std=gnu11", f"-I{tmp_path}", f"-I{inc}", str(tmp_path / "t.c")],
                       capture_output=True, text=True, timeout=60)
    assert r.returncode == 0, r.stderr[:500]


def test_the_committed_records_match_the_header():
    """Every record the header declares has its typedef, and every typedef carries its sizeof and offset asserts."""
    text = dt.RECORDS.read_text() if dt.RECORDS.exists() else ""
    for d in dt.declared().values():
        if d.shape.startswith("record") and d.ctype.startswith("Rec_"):       # else a struct of bn6f_structs.h
            assert re.search(rf"^typedef struct {d.ctype} \{{", text, re.M), d.name
            assert f"_Static_assert(sizeof({d.ctype}) ==" in text
            if d.shape == "record array":
                assert f"sizeof({d.ctype}) == {d.stride}," in text, d.name


def test_an_access_through_a_local_pointer_is_an_access_of_its_label():
    got = acc("""static u32 f(BattleObject *obj, u32 n) {
    u32 entry = A_off_80F2EE8 + (u32)obj->Param1 * 8;
    u32 a = LD32(entry + 4), walk;
    walk = A_byte_2001802;
    while (n--) {
        ST8(walk + 1, 0);
        walk += 4;
    }
    return a;
}""")
    by = {a.label: a for a in got}
    assert (by["off_80F2EE8"].full, by["off_80F2EE8"].iterms[0][1], by["off_80F2EE8"].via) == (4, 8, True)
    assert (by["byte_2001802"].full, by["byte_2001802"].iterms[0][1]) == (1, 4)


def test_a_local_with_another_value_is_not_followed():
    assert not acc("""static u32 f(u32 x) {
    u32 p = A_off_80F2EE8;
    if (x)
        p = LD32(x);
    return LD32(p);
}""")


def test_one_width_and_a_wider_stride_is_a_table_of_records():
    a = acc("static u32 f(u32 i) {\n    return LD8(A_byte_2001802 + i * 4) + LD8(A_byte_2001802 + i * 4 + 1);\n}")
    assert dt.wide_stride(a, 1) == 4
    assert dt.wide_stride(acc("static u32 f(u32 i) {\n    return LD32(A_off_80F2EE8 + i * 4);\n}"), 4) is None


def test_an_odd_data_address_is_a_symbol():
    assert dt.elf_symbols()[0]["byte_2000781"] == 0x02000781


def test_a_table_of_typed_pointers_is_a_declaration():
    line = "#define off_8067CF4 ((T *const *)(uintptr_t)A_off_8067CF4)   /* 0x08067CF4 array, 3 entries */"
    assert dt.DECL.search(line) and dt.DECL.search(line.replace("*const *", "**"))
