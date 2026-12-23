"""Tests of tools/param_types.py: python3 -m pytest tools/test_param_types.py -q"""
import sys
from pathlib import Path
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import param_types as pt  # noqa: E402
import struct_pass as sp  # noqa: E402


def flows(monkeypatch, **parts):
    monkeypatch.setattr(sp, "game_parts", lambda game: [("t.c", SimpleNamespace(owner=o, text=f"/* ── {o} ── */\n{t}")) for o, t in parts.items()])
    return {n: f for f in pt.Flows().flows() for n in f.nodes}


BODY = "static u32 %s(u32 obj) {\n    return LD32(obj + %s) + LD8(obj + %s);\n}\n"


def test_one_flow_through_call_adapter_and_wrapper(monkeypatch):
    f = flows(monkeypatch,
              g=BODY % ("g_body", "0x10", "4") + "Next g(void) {\n    R0 = g_body(R5);\n    RETURN_TO_CALLER();\n}\n",
              h="static inline void call_g(u32 r5) {\n    R5 = r5;\n    GUEST_CALL(g);\n}\n"
                "static void h_body(u32 owner) {\n    ST16(owner + 8, 1);\n    call_g(owner);\n}\n")
    a, b = f["g_body", "obj"], f["h_body", "owner"]
    assert a is b and a.kind == "record"
    assert [(m.offset, m.width) for m in a.record.members] == [(4, 8), (8, 16), (0x10, 32)]


def test_a_known_struct_in_the_flow_wins(monkeypatch):
    f = flows(monkeypatch, g=BODY % ("g_body", "0x24", "0") + "static void k(BattleObject *o) {\n    g_body((u32)(uintptr_t)o);\n}\n"
              "static void h(u32 x) {\n    g_body(x);\n    BattleObject *o = G(BattleObject, x);\n}\n")
    assert f["g_body", "obj"].type == "BattleObject"


def test_elements(monkeypatch):
    f = flows(monkeypatch, g="static void fill(u32 dst, u32 n) {\n    while (n--)\n        ST8(dst + n, 0);\n}\n"
              "static u32 word(u32 at) {\n    return LD32(at);\n}\nstatic u32 half(u32 t, u32 i) {\n    return LDS16(t + i * 2);\n}\n")
    assert (f["fill", "dst"].kind, f["fill", "dst"].type) == ("element", "u8")
    assert (f["word", "at"].type, f["half", "t"].type) == ("u32", "s16")


def test_a_byte_copy_does_not_join_its_callers(monkeypatch):
    f = flows(monkeypatch, g="static void fill(u32 dst, u32 n) {\n    while (n--)\n        ST8(dst + n, 0);\n}\n"
              + BODY % ("a", "4", "0") + "static void b(u32 x) {\n    ST16(x + 2, 0);\n    fill(x, 8);\n}\nstatic void c(u32 y) {\n    a(y);\n    fill(y, 8);\n}\n")
    assert f["b", "x"] is not f["a", "obj"]
    assert f["fill", "dst"].type == "u8"


def test_no_type_for_an_unscaled_word_index(monkeypatch):
    f = flows(monkeypatch, g="static u32 word_at(u32 t, u32 off) {\n    return LD32(t + off);\n}\n")
    assert f["word_at", "t"].kind == "none"


def test_the_pass_writes_the_pointer(monkeypatch):
    monkeypatch.setitem(sp.PARAMS, ("fill", "dst"), ("u8", 1))
    out = sp.rewrite_part("/* ── t ── */\nstatic void fill(u32 dst, u32 n) {\n    while (n--)\n        ST8(dst + n, 0);\n    g(dst);\n}\n")[0]
    assert "static void fill(u32 dst_addr, u32 n)" in out and "u8 *dst = G(u8, dst_addr);" in out
    assert "dst[n] = 0;" in out and "g(dst_addr);" in out


def test_a_number_added_to_an_address_is_no_pointer(monkeypatch):
    f = flows(monkeypatch, g="static u32 id(u32 group, u32 number) {\n    u32 row = LD32(A_off_80F2EE8 + group * 4);\n    return LD8(row + number);\n}\n")
    assert ("id", "number") not in f


def test_static_functions_of_one_name_are_apart(monkeypatch):
    f = flows(monkeypatch, a="static u32 get(u32 p) {\n    return LD32(p + 8) + LD8(p);\n}\nstatic u32 a_body(u32 x) {\n    return get(x) + LD16(x + 4);\n}\n",
              b="static u32 get(u32 p) {\n    return LD16(p + 2) + LD32(p + 0x20);\n}\n")
    assert f["a:get", "p"] is f["a_body", "x"] and f["b:get", "p"] is not f["a:get", "p"]
    assert f["a:get", "p"].type != f["b:get", "p"].type


def test_a_parameter_added_to_an_address_constant_is_a_number(monkeypatch):
    f = flows(monkeypatch, g="u32 lookup(u32 code) {\n    return LD8(0x0800FCBC + code);\n}\nstatic u32 h(u32 c) {\n    return lookup(c) + LD8(c - 4);\n}\n"
              "static u32 fade(u32 slot) {\n    u32 at = slot + 0x0200A440;\n    return LD8(at) + LD16(at + 4);\n}\n",
              k="static u32 back(u32 obj) {\n    return LD8(obj - 4) + LD32(obj + 8);\n}\n")
    assert ("lookup", "code") not in f and ("h", "c") not in f and ("fade", "slot") not in f
    assert ("back", "obj") in f


def test_a_parameter_next_to_an_address_is_a_number(monkeypatch):
    f = flows(monkeypatch, g="u32 cell(u32 index, u32 row) {\n    Row r = find(row);\n    return LD8(index + r.row_address);\n}\n"
              "void set(u32 offset, u32 v) {\n    Found navi = find(1);\n    ST8(offset + navi.r0, v);\n}\n"
              "static u32 at(u32 obj, u32 step) {\n    u32 i = step & 3;\n    return LD8(obj + i);\n}\n")
    assert ("cell", "index") not in f and ("set", "offset") not in f
    assert f["at", "obj"].type == "u8"


def test_a_parameter_that_gets_a_small_constant_is_a_number(monkeypatch):
    f = flows(monkeypatch, g="#define STATE_AT 2\nstatic u32 mode(u32 comm, u32 at) {\n    return LD8(comm + 1) + LD8(at);\n}\n"
              "static u32 head(u32 comm) {\n    return mode(comm, STATE_AT);\n}\nstatic u32 none(u32 comm) {\n    return mode(0, 2);\n}\n")
    assert ("mode", "at") not in f and ("mode", "comm") in f
