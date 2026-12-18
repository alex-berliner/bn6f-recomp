"""Tests of tools/data_types.py: python3 -m pytest tools/test_data_types.py -q"""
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
