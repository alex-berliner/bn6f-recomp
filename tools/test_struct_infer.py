"""Tests of tools/struct_infer.py: python3 -m pytest tools/test_struct_infer.py -q

Each test writes a small game directory, infers, and reads types.json's entries. The header model is the real
cport/include/bn6f_structs.h (RenderInfo: LCDControl u16 at 0, DisplayControlBits u16 at 0xA; Toolkit.RenderInfoPtr -> RenderInfo)."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import struct_infer as si  # noqa: E402
import struct_pass as sp  # noqa: E402


def infer(tmp_path: Path, code: str) -> dict:
    (tmp_path / "t.c").write_text(code)
    entries, rejects = si.infer(tmp_path)
    return {(e["function"], e["var"]): e for e in entries} | {"rejects": rejects}


def test_caller_passes_a_cast_pointer(tmp_path):
    r = infer(tmp_path, """
static u32 reader(u32 info) {
    return LD16(info + 0xA);
}
static u32 caller(u32 x) {
    return reader(G(RenderInfo, x));
}
""")
    e = r[("reader", "info")]
    assert e["type"] == "RenderInfo" and e["sources"] == ["a"] and e["kind"] == "param"
    assert "caller" not in {k[0] for k in r if isinstance(k, tuple)}


def test_load_of_a_pointer_field_types_the_local(tmp_path):
    r = infer(tmp_path, """
static u32 f(void) {
    u32 info = LD32(A_eToolkit + oToolkit_RenderInfoPtr);
    return LD16(info + 0xA);
}
""")
    e = r[("f", "info")]
    assert e["type"] == "RenderInfo" and e["sources"] == ["c"]


def test_chain_through_a_local_and_a_second_caller(tmp_path):
    r = infer(tmp_path, """
static u32 inner(u32 p) {
    return LD16(p + 0xA);
}
static u32 outer(u32 q) {
    u32 t = q;
    return inner(t);
}
static u32 top(void) {
    return outer(LD32(A_eToolkit + oToolkit_RenderInfoPtr));
}
""")
    assert r[("inner", "p")]["type"] == "RenderInfo"
    assert r[("inner", "p")]["sources"] == ["a"]


def test_call_result_of_a_function_returning_one_pointer(tmp_path):
    r = infer(tmp_path, """
static u32 getInfo(void) {
    return G(RenderInfo, A_eToolkit);
}
static u32 f(void) {
    u32 info = getInfo();
    return LD16(info + 0xA);
}
""")
    e = r[("f", "info")]
    assert e["type"] == "RenderInfo" and e["sources"] == ["b"]


def test_offsets_alone_are_not_a_source(tmp_path):
    r = infer(tmp_path, """
static u32 f(u32 info) {
    return LD16(info + 0xA);
}
""")
    assert ("f", "info") not in r


def test_offsets_that_do_not_fit_reject(tmp_path):
    r = infer(tmp_path, """
static u32 reader(u32 info) {
    return LD16(info + 0xB);
}
static u32 caller(u32 x) {
    return reader(G(RenderInfo, x));
}
""")
    assert ("reader", "info") not in r and r["rejects"]["offsets do not fit"] == 1


def test_disagreeing_callers_reject(tmp_path):
    r = infer(tmp_path, """
static u32 reader(u32 p) {
    return LD16(p + 0xA);
}
static u32 a(u32 x) {
    return reader(G(RenderInfo, x));
}
static u32 b(u32 x) {
    return reader(G(GameState, x));
}
""")
    assert ("reader", "p") not in r


def test_register_entry_value_comes_from_the_callers_only(tmp_path):
    r = infer(tmp_path, """
static u32 body(u32 obj) {
    return LD16(obj + 0xA);
}
Next handler(void) {
    body(R5);
    RETURN_TO_CALLER();
}
Next noCaller(void) {
    body(R5);
    RETURN_TO_CALLER();
}
Next top(void) {
    R5 = G(RenderInfo, A_eToolkit);
    GUEST_CALL(handler);
    RETURN_TO_CALLER();
}
""")
    assert r[("body", "obj")]["type"] == "RenderInfo"       # handler's R5 is passed by top; noCaller adds nothing


def test_a_register_written_before_the_call_is_not_the_entry_value(tmp_path):
    r = infer(tmp_path, """
static u32 body(u32 obj) {
    return LD16(obj + 0xA);
}
Next handler(void) {
    R5 = A_dword_203CA70;
    body(R5);
    RETURN_TO_CALLER();
}
Next top(void) {
    R5 = G(RenderInfo, A_eToolkit);
    GUEST_CALL(handler);
    RETURN_TO_CALLER();
}
""")
    assert ("body", "obj") not in r


def test_the_pass_uses_the_inferred_type(tmp_path):
    sp.INFER.clear()
    sp.INFER[("reader", "info")] = "RenderInfo"
    try:
        out, rep = sp.rewrite_part("/* ── reader ── */\nstatic u32 reader(u32 info) {\n    return LD16(info + 0xA);\n}\n")
    finally:
        sp.INFER.clear()
    assert "info->DisplayControlBits" in out and "RenderInfo *info = G(RenderInfo, info_addr);" in out
    assert rep.n_converted() == 1


def test_captured_calls_type_an_entry_register(tmp_path):
    """Source e: every captured r5 of the entry is a battle object, so the parameter its adapter fills is one."""
    import struct
    addresses = si.global_addresses()
    objects = [addresses["eT1BattleObject0"], addresses["eT4BattleObject0"]]
    game, snaps = tmp_path / "game", tmp_path / "snaps"
    game.mkdir()
    (snaps / "entry").mkdir(parents=True)
    for i, a in enumerate(objects):
        regs = [0, 0, 0, 0, 0, a] + [0] * 9
        (snaps / "entry" / f"snap_x_{i}.bin").write_bytes(struct.pack("<19I", 0x53364E42, 1, *regs, 0x08000001, 0))
    (game / "t.c").write_text("static u32 reader(u32 obj) {\n    return LD8(obj + 0x12);\n}\nNext entry(void) {\n    R0 = reader(R5);\n    RETURN_TO_CALLER();\n}\n")
    inf = si.Inference(si.load(game))
    inf.build()
    regs = si.entry_registers(["entry"], snaps, tmp_path / "cache.json")
    assert regs["entry"]["calls"] == 2 and regs["entry"]["values"][5] == sorted(objects)
    cache, si.ENTRY_CACHE = si.ENTRY_CACHE, tmp_path / "cache.json"
    try:
        inf.captured(snaps)
    finally:
        si.ENTRY_CACHE = cache
    assert set(si.solve(inf)[("var", "t.c", "reader", "obj")]) == {"BattleObject"}       # one type for every object family
