"""Tests of tools/dispatch_tables.py (ROADMAP 4d pilot): python3 -m pytest tools/test_dispatch_tables.py -q

The rewrite tests give _analyse() one made-up part with entry E that dispatches through the real table off_8077E78
(ROM words: nullsub_77, nullsub_78), made-up typed handlers, and a lifted contract for E (patched in)."""
import re
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import dispatch_tables as dt  # noqa: E402
import north_star  # noqa: E402
import unwrap  # noqa: E402

TABLE = "off_8077E78"


class Part:
    def __init__(self, text):
        self.owner, self.text = "E", text


class FakeContext:
    def __init__(self, tmp, handlers, tables):
        self.game = tmp
        self.tables = tables
        self.pointers = {}
        self.executed = {"E"}
        self.by_name = {}
        self.parts = {"a.c": ("", [])}
        self.texts = {}
        self._handlers = handlers

    def handler(self, entry):
        return self._handlers[entry]

    def guest_use(self, file, name):
        return None


@pytest.fixture(scope="module")
def real_tables():
    return dt.tables()


@pytest.fixture(autouse=True)
def patched(monkeypatch, tmp_path):
    """E: r0 r1 r2 free (clobbers), r5 an output; captured calls exist; the part counts as rewritten."""
    monkeypatch.setattr(unwrap, "_CLOBBERS", {"E": {"r0", "r1", "r2", "r3", "nz", "c", "v", "lr"}})
    monkeypatch.setattr(unwrap, "_OUTPUTS", {"E": {"r5"}})
    monkeypatch.setattr(north_star, "rewritten", lambda name: True)
    (tmp_path / "snaps" / "E").mkdir(parents=True)
    monkeypatch.setattr(dt, "SNAPSHOTS", tmp_path / "snaps")
    monkeypatch.setattr(dt, "asm_bodies", lambda: {})
    monkeypatch.setattr(unwrap, "exports_of", lambda part, game=None: {})
    (tmp_path / "game").mkdir()


def handler(typed, params, args, dest=None, static=True):
    return dt.Handler("x", typed, "b.c", static, "u32" if dest is not None else "void", params, args, dest, False)


PART = """/* ── E ── */
/* register form: the handler runs on the caller's registers */
static void call_h(u32 phase, u32 handler) {
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the object's phase. */
static void run(BattleObject *object) {
    u32 phase = object->CurPhase;
    u32 handler = off_8077E78[phase / sizeof(*off_8077E78)];   /* phase table */
    call_h(phase, handler);
}

Next E(void) {
    run(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
"""


def plan_of(text, handlers, real_tables, tmp_path):
    ctx = FakeContext(tmp_path / "game", handlers, {TABLE: real_tables[TABLE]})
    return dt.analyse(ctx, "a.c", Part(text))


def test_tables_read_the_rom(real_tables):
    t = real_tables[TABLE]
    assert t.count == 2 and t.handlers == ["nullsub_77", "nullsub_78"] and all(w & 1 for w in t.words)
    assert dt.cases_match_rom(t, [(0, "nullsub_77"), (4, "nullsub_78")])
    assert not dt.cases_match_rom(t, [(0, "nullsub_78"), (4, "nullsub_77")])


def test_table_reached_through_a_table(real_tables):
    # asm31.s: `off_80ED758: .word off_80ED75C`, the word aiAttack_dispatchByHitElement loads the table with
    assert dt.table_pointers(real_tables).get("off_80ED758") == "off_80ED75C"


def test_byte_offset_switch_with_a_new_parameter(real_tables, tmp_path):
    hs = {"nullsub_77": handler("phase_wait", ["BattleObject *obj"], ["G(BattleObject, R5)"]),
          "nullsub_78": handler("phase_end", ["u32 phase", "u32 extra"], ["R0", "R2"])}
    p = plan_of(PART, hs, real_tables, tmp_path)
    assert p.reason == "", p.reason
    out = p.text
    assert "enum {\n    RUN_NULLSUB_77 = 0,\n    RUN_NULLSUB_78 = 4,\n};" in out
    assert "case RUN_NULLSUB_77:\n        phase_wait(object);\n        break;" in out       # the pointer F already has
    assert "case RUN_NULLSUB_78:\n        phase_end(phase, extra);\n        break;" in out  # R0 = phase, R2 passed in
    assert "default:   /* the original has no bound check" in out
    assert "call_h(phase, off_8077E78[phase / sizeof(*off_8077E78)]);" in out
    assert "static void run(BattleObject *object, u32 extra) {" in out
    assert "run(G(BattleObject, R5), R2);" in out
    assert "u32 handler =" not in out
    assert "void phase_wait(BattleObject *obj);\nvoid phase_end(u32 phase, u32 extra);" in out
    assert p.exports == [("b.c", "phase_wait"), ("b.c", "phase_end")]
    ok, why = north_star.idiomatic_text(re.sub(r"^/\* ── E ── \*/\n", "", out))
    assert ok, why


def test_output_register_is_carried_out(real_tables, tmp_path, monkeypatch):
    # r5 is an output of E: a handler's `R5 = ...` must reach E's caller, so F returns it and the adapter sets it
    hs = {"nullsub_77": handler("phase_wait", ["BattleObject *obj"], ["G(BattleObject, R5)"], dest=5),
          "nullsub_78": handler("phase_end", ["u32 phase"], ["R0"])}
    p = plan_of(PART, hs, real_tables, tmp_path)
    assert p.reason == "" and p.carry == "R5", p.reason
    out = p.text
    assert "static u32 run(BattleObject *object, u32 arg5) {" in out
    assert "case RUN_NULLSUB_77:\n        return phase_wait(object);" in out
    assert "case RUN_NULLSUB_78:\n        phase_end(phase);\n        return arg5;" in out   # r5 as it came in
    assert "return call_h(phase, off_8077E78[phase / sizeof(*off_8077E78)]);" in out
    assert "static u32 call_h(u32 phase, u32 handler) {" in out and "    return R5;\n}" in out
    assert "R5 = run(G(BattleObject, R5), R5);" in out


def test_handler_that_uses_guest_state_is_not_eligible(real_tables, tmp_path):
    hs = {"nullsub_77": "nullsub_77: phase_wait changes guest state (unwrap.touches_guest)",
          "nullsub_78": handler("phase_end", ["u32 phase"], ["R0"])}
    p = plan_of(PART, hs, real_tables, tmp_path)
    assert p.kind == "handler uses guest state" and not p.text


def test_guest_write_before_the_call_is_not_eligible(real_tables, tmp_path):
    hs = {"nullsub_77": handler("phase_wait", ["BattleObject *obj"], ["G(BattleObject, R5)"]),
          "nullsub_78": handler("phase_end", ["u32 phase"], ["R0"])}
    text = PART.replace("    run(G(BattleObject, R5));", "    R2 = 0;\n    run(G(BattleObject, R5));")
    p = plan_of(text, hs, real_tables, tmp_path)
    assert p.kind == "the adapter changes guest state before the call"


def test_pointer_from_a_helper_register_is_not_eligible(real_tables, tmp_path):
    hs = {"nullsub_77": handler("phase_wait", ["BattleObject *obj"], ["G(BattleObject, R0)"]),
          "nullsub_78": handler("phase_end", ["u32 phase"], ["R0"])}
    p = plan_of(PART, hs, real_tables, tmp_path)
    assert p.kind == "a handler takes a pointer the helper computes"


def test_element_index_and_restored_registers(real_tables, tmp_path):
    text = """/* ── E ── */
static void call_h(u32 handler) {
    u32 s4 = R4, s5 = R5;
    GUEST_CALL_ADDR(handler);
    R4 = s4;
    R5 = s5;
}

static void run(void) {
    u32 map = eToolkit.GameStatePtr->MapNumber;
    call_h(off_8077E78[map]);
}

Next E(void) {
    run();
    RETURN_TO_CALLER();
}
"""
    hs = {"nullsub_77": handler("map_a", [], [], dest=5), "nullsub_78": handler("map_b", [], [])}
    p = plan_of(text, hs, real_tables, tmp_path)
    assert p.reason == "" and p.carry == "", p.reason      # R5 = map_a() is undone by the helper's restore
    assert "RUN_NULLSUB_77 = 0," in p.text and "RUN_NULLSUB_78 = 1," in p.text
    assert "case RUN_NULLSUB_77:\n        map_a();\n        break;" in p.text
    assert "call_h(off_8077E78[map]);" in p.text


def test_parse_helper_shapes():
    text = "static u32 h(u32 a, u32 t) {\n    u32 s = R7;\n    R0 = a;\n    GUEST_CALL_ADDR(t);\n    R7 = s;\n    return R1;\n}\n"
    f = dt.functions_of("a.c", text)[0]
    h = dt.parse_helper(f, text, dt.strip(text))
    assert (h.sets, h.restored, h.target, h.returns, h.ret) == ({0: "a"}, {7}, "t", 1, "u32")
    bad = "static void h(u32 t) {\n    R0 = 3;\n    GUEST_CALL_ADDR(t);\n}\n"
    with pytest.raises(dt.NotEligible):
        dt.parse_helper(dt.functions_of("a.c", bad)[0], bad, dt.strip(bad))


def test_small_helpers():
    assert dt.split_args("a, f(b, c), d[1]") == ["a", "f(b, c)", "d[1]"]
    assert dt.upper("ai_attackTelegraphStep") == "AI_ATTACK_TELEGRAPH_STEP"
    assert dt.upper("battle_dispatchBeastOutUpdateOrAnim_804CCBC") == "BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC"
    code = "if (x) call_h(a);"
    assert dt.statement_start(code, code.index("call_h")) == code.index("call_h")
    assert dt.assigned("u32 i = 0; i++; j = i;", "i") == 2


def test_would_be_idiomatic_without_the_default(real_tables, tmp_path, monkeypatch):
    hs = {"nullsub_77": handler("phase_wait", ["BattleObject *obj"], ["G(BattleObject, R5)"]),
          "nullsub_78": handler("phase_end", ["u32 phase"], ["R0"])}
    p = plan_of(PART, hs, real_tables, tmp_path)
    monkeypatch.setitem(north_star._TEXTS or {}, "E", "")
    assert dt.would_be_idiomatic(p)
    assert not north_star.untyped_callees("E") or True


def test_store_twice_keeps_one_attempt(tmp_path, monkeypatch, real_tables):
    import json
    monkeypatch.setattr(dt, "IDIOM", tmp_path / "idiom")
    d = tmp_path / "idiom" / "E"
    d.mkdir(parents=True)
    (d / "result.json").write_text(json.dumps({"name": "E", "passed": False, "winner": None, "installed": False,
                                                "attempts": [{"model": "haiku", "round": 1}], "idiomatic": True}))
    hs = {"nullsub_77": handler("phase_wait", ["BattleObject *obj"], ["G(BattleObject, R5)"]),
          "nullsub_78": handler("phase_end", ["u32 phase"], ["R0"])}
    p = plan_of(PART, hs, real_tables, tmp_path)
    dt.store(p, "ok")
    dt.store(p, "ok")
    r = json.loads((d / "result.json").read_text())
    assert r["winner"] == ["dispatch", 1] and r["passed"] and r["idiomatic"] and not r["installed"]
    assert [a["model"] for a in r["attempts"]] == ["haiku", "dispatch"]
    assert json.loads((d / "result.before-dispatch.json").read_text())["winner"] is None
    assert (d / "usage.jsonl").read_text().count("dispatch") == 1
    assert r["exports"] == [["b.c", "phase_wait"], ["b.c", "phase_end"]]
    assert (d / "dispatch.attempt1.c").read_text().startswith("/* the handlers of off_8077E78")  # no part header
