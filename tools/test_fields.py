"""tools/field_claims.py, field_sizes.py, rename_fields.py: the expressions, the verdicts and what each rule refuses."""
import ast
import sys
from pathlib import Path

import numpy as np
import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import field_claims as fc  # noqa: E402
import field_sizes as sizes  # noqa: E402
import name_data as nd  # noqa: E402
import rename_fields as rf  # noqa: E402


class Frames:
    """One instance, a few game frames; frame 0 is the one before the first."""
    s, sub = "Thing", {}

    def __init__(self, **f):
        self.f = f

    def field(self, s, name, d=0):
        v = np.array(self.f[name], dtype=np.int64)
        return v[1 + d:len(v) - 1 + d][None, :]


E = Frames(Timer=[5, 4, 3, 9, 8, 7], Mode=[0, 0, 1, 1, 0, 0])


def value(t):
    return np.asarray(fc.evaluate(ast.parse(t, mode="eval"), E)).ravel().tolist()


def test_expressions():
    assert value("prev(Timer) - Timer") == [1, 1, -6, 1]
    assert value("changed(Mode)") == [0, 1, 0, 1]
    assert value("Mode in [1, 2] and Timer < 5") == [0, 1, 0, 0]
    assert value("not Mode or next(Timer) == 8") == [1, 0, 1, 1]
    with pytest.raises(ValueError):
        value("open(Timer)")


def record(ok=100, n=100, values=(1, 2), others=((0, 0),) * 5, rnd=1):
    h = dict(fc.fresh(), n=n, ok=ok, routes=["r1", "r2"], values=list(values), others={f"O{i}": [100, q, 100] for i, (_, q) in enumerate(others)})
    return {"when": "1", "then": "Timer < 9", "round": rnd, "A": h, "B": fc.fresh()}


def test_verdicts():
    assert fc.verdict(record()) == "held"
    assert fc.verdict(record(ok=99)) == "failed"
    assert fc.verdict(record(n=20, ok=20)) == "unseen"
    assert fc.verdict(record(values=(1,))) == "weak"                       # a field that never moved
    assert fc.verdict(record(others=((0, 100),) * 5)) == "weak"            # every other field passes too
    assert fc.verdict(record(rnd=2)) == "unseen"                           # corrected after half A: only half B counts


def test_decide(monkeypatch):
    monkeypatch.setattr(fc, "quoted", lambda c: [{"code": "x"}])
    monkeypatch.setattr(fc, "by_hand", dict)
    c = {"struct": "Thing", "field": "Unk_04", "sure": "yes", "meaning": "Frames left.", "functions": ["f", "g"], "evidence": [],
         "review": {"fits": "all", "old_name": "vague", "name": "Timer", "proof": "yes", "meaning": ""}}
    assert fc.decide("oThing_Unk_04", c, [record()])[:2] == ("confirmed", "Timer")
    assert fc.decide("oThing_Unk_04", c, [record(), record(ok=50)])[0] == "probable"
    assert fc.decide("oThing_Unk_04", c, [record(ok=50)])[0] == "hypothesis"
    assert fc.decide("oThing_Unk_04", c, [])[0] == "probable"
    assert fc.decide("oThing_Unk_04", dict(c, review=dict(c["review"], fits="most")), [record()])[0] == "hypothesis"
    assert fc.decide("oThing_Unk_04", dict(c, review=dict(c["review"], proof="no")), [record()])[0] == "probable"
    monkeypatch.setattr(fc, "by_hand", lambda: {"oThing_Unk_04": "refuse"})
    assert fc.decide("oThing_Unk_04", c, [record()])[0] == "hypothesis"


def test_new_names_in_an_expression():
    new = {("Thing", "Old"): "New", ("Other", "Old"): "Else"}
    assert fc.renamed(new, "changed(Old) and Other.Old == Older + Old", "Thing") == "changed(New) and Other.Else == Older + New"


def test_sizes(monkeypatch):
    monkeypatch.setattr(sizes, "size_of", lambda s: 0x10)
    monkeypatch.setattr(sizes.fc, "spots", lambda s: [(0x100, 0, 0, "", 0)])
    assert sizes.judge("Thing", {0x100: {0x10: (3, {"r"})}})[0] == "confirmed"
    assert sizes.judge("Thing", {0x100: {0x14: (3, {"r"})}})[0] == ""


def test_the_compiler_names_the_member():
    m = rf.GONE.search("src/game/a.c:12:34: error: 'const AIData' {aka 'const struct AIData'} has no member named 'Unk_04'; did you mean 'Unk_05'?\n")
    assert m and (m["file"], m["line"], m["col"], m["type"], m["old"]) == ("src/game/a.c", "12", "34", "AIData", "Unk_04")


def test_a_macro_in_a_comment_declares_nothing(tmp_path, monkeypatch):
    d = tmp_path / "include/structs"
    d.mkdir(parents=True)
    mac = "\t.macro {0}_struct\n\tu8 {1} // loc=0x4\n\t.endm\n\tdef_struct_offsets {0}_struct, o{2}\n"
    (d / "a.inc").write_text(mac.format("live", "Live", "Live") + "/*\n" + mac.format("dead", "Dead", "Dead") + "*/\n")
    monkeypatch.setattr(nd, "BN6F", tmp_path)
    monkeypatch.setattr(nd, "rel", str)
    assert [f["field"] for f in nd.parse_structs(placeholders=True)] == ["Live"]
