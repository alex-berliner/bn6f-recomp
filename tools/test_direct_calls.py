"""tools/direct_calls.py and its two passes: the texts they write, on small inputs."""
import sys
import types
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    if str(ROOT / sub) not in sys.path:
        sys.path.insert(0, str(ROOT / sub))
import direct_call_interfaces as di  # noqa: E402
import direct_calls as dc  # noqa: E402
import dispatch_direct as dd  # noqa: E402


def callee(name, prototype, typed, new_name="", kinds=()):
    return types.SimpleNamespace(name=name, prototype=prototype, typed=typed, new_name=new_name, types=kinds)


def test_expand_fills_in_calls_prototypes_and_types():
    cs = {"load": callee("load", "Res_load do_load(ObjectSprite *sprite, u32 r2)", "load", "do_load", (("Res", "Res_load", ""),))}
    used = set()
    text = "@<proto load>@;\nstatic @<type load>@ f(ObjectHeader *o) { return @<load: base + 4; 7>@; }\n@<load: =sprite(o); 0>@"
    assert di.expand(text, cs, used) == (
        "Res_load do_load(ObjectSprite *sprite, u32 r2);\nstatic Res_load f(ObjectHeader *o) "
        "{ return do_load(G(ObjectSprite, base + 4), 7); }\ndo_load(sprite(o), 0)")
    assert used == {"load"}


def test_part_text_is_one_part():
    t = "/* ── a ── */\nint a;\n\n/* ── b ── */\nint b;\n"
    assert di.part_text("a", t) == "int a;"
    assert di.part_text("b", t) == "int b;"
    assert di.part_text("c", t) is None


def test_every_interface_is_in_one_group():
    names = [n for g in di.GROUPS for n in g]
    assert sorted(names) == sorted(di.EDITS)


def test_hoisted_moves_the_table_read_to_the_call():
    text = """static void run_state(u32 state) { /* register form: a jump table */
    GUEST_CALL_ADDR(LD32(A_off_1 + state));
}
"""
    assert dd.hoisted(text, {"off_1": None}) == text          # no local that holds the handler: left alone
    text = """static void run_state(u32 state) {
    u32 handler = LD32(A_off_1 + state);
    GUEST_CALL_ADDR(handler);
}
static void f(u32 s) {
    run_state(s);
}
"""
    new = dd.hoisted(text, {"off_1": None})
    assert "run_state(u32 state, u32 handler_entry)" in new and "GUEST_CALL_ADDR(handler_entry)" in new
    assert "run_state(s, off_1[s / sizeof(*off_1)]);" in new
    assert dd.hoisted(text, {}) == text                       # a table nobody knows


def test_search_halves_to_the_part(tmp_path, monkeypatch):
    new = {n: f"/* ── {n} ── */\nnew {n}\n\n" for n in "abcde"}
    before = tmp_path / "before" / "game"
    game = tmp_path / "game"
    before.mkdir(parents=True), game.mkdir()
    (before / "x.c").write_text("".join(t.replace("new", "old") for t in new.values()))
    (game / "x.c").write_text("".join(new.values()))
    monkeypatch.setattr(dc, "WORK", tmp_path)
    monkeypatch.setattr(dc, "GAME", game)
    monkeypatch.setattr(dc, "texts_in", lambda d: {n: t.replace("new", "old") for n, t in new.items()})
    monkeypatch.setattr(dc, "preserves", lambda *n: [{"function": "z", "reg": "r5"}] if "new d" in (game / "x.c").read_text() else [])
    assert dc.search("z", "r5", list("abcde")) == {"d"}
    assert (game / "x.c").read_text() == "".join(new.values()).rstrip() + "\n"


def test_a_selector_name_belongs_to_one_part():
    t = "enum {\n    RUN_X = 0,\n    RUN_%s = 4,\n};\ncase RUN_X:\n"
    a, b = dd.own_selectors(["f_8000001", "g"], [t % "A", t % "B"], {"f_8000001", "g"})
    assert "RUN_X_8000001 = 0" in a and "case RUN_X_8000001:" in a and "RUN_A = 4" in a
    assert "RUN_X_g = 0" in b and "RUN_B = 4" in b
    assert dd.own_selectors(["f", "g"], [t % "A", "int x;"], {"f"})[0] == t % "A"


def test_lost_keeps_a_plain_call_and_holds_a_dispatcher(tmp_path, monkeypatch):
    calls = {"plain": {"f": ["r5"]}, "dispatcher": {"g": ["r5"]}, "again": {"h": ["r4"]}}
    monkeypatch.setattr(dc, "WORK", tmp_path)
    monkeypatch.setattr(dc, "REFUSED", tmp_path / "refused" / "refused.json")
    dc.REFUSED.parent.mkdir()
    dc.REFUSED.write_text(dc.json.dumps({"again": ["h"]}))
    monkeypatch.setattr(dc, "texts", lambda ref="": {"plain": "GUEST_CALL(f);", "dispatcher": "GUEST_CALL_ADDR(x);",
                                                     "again": "GUEST_CALL(h);"})
    monkeypatch.setattr(dc.subprocess, "run", lambda *a, **k: (tmp_path / "lost.json").write_text(dc.json.dumps(calls)))
    assert dc.lost() == set(calls)
    assert dc.json.loads(dc.REFUSED.read_text()) == {"again": ["h"], "plain": ["f"]}
    assert dc.names(tmp_path / "fails.txt") == {"dispatcher", "again"}


def test_only_one_file_wants_passing_behaviour_and_no_other_complaint():
    left = "random inputs: f ok (300 trials, 0 failures)\nleaves a register or flag changed that the original returns unchanged"
    assert dc.only_one_file(left)
    assert not dc.only_one_file(left.replace(" ok ", " FAIL "))
    assert not dc.only_one_file(left + "\nreads a register the original has set itself")
    assert not dc.only_one_file("random inputs: f ok (300 trials)")
