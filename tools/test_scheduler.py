"""Tests of tools/scheduler.py: python3 -m pytest tools/test_scheduler.py -q"""
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import scheduler as sc  # noqa: E402

G_CAST, MAGIC, MACRO = sc.ns.CRITERIA[11], sc.ns.CRITERIA[10], sc.ns.CRITERIA[7]


def setup(monkeypatch, tmp_path, then, now, changed=True, was=None, left=None):
    d = tmp_path / "_idiomatic" / "f"
    d.mkdir(parents=True)
    (d / "prompt.txt").write_text("The idiomatic check found these places:\n" + "".join(f"- f: {c}: `x` (line 2)\n" for c in then))
    monkeypatch.setattr(sc, "OUT", tmp_path)
    monkeypatch.setattr(sc.ns, "part_failures", lambda n: list(now))
    monkeypatch.setattr(sc, "changed_since_failure", lambda n: changed)
    monkeypatch.setattr(sc, "record_blockers", lambda n: was or {})
    monkeypatch.setattr(sc, "memory_blockers", lambda n: Counter(left or {}))


def test_a_cleared_criterion_reopens_a_failure(monkeypatch, tmp_path):
    setup(monkeypatch, tmp_path, [G_CAST, MAGIC], [MAGIC])
    assert sc.failures_then("f") == {G_CAST, MAGIC}
    assert sc.progress_since_failure("f")


def test_a_cleared_base_reopens_a_failure(monkeypatch, tmp_path):
    setup(monkeypatch, tmp_path, [MACRO], [MACRO], was={"param": 2, "ok": 1}, left={"ok": 3})
    assert sc.progress_since_failure("f")


def test_the_same_failure_stays_closed(monkeypatch, tmp_path):
    setup(monkeypatch, tmp_path, [MACRO], [MACRO], was={"param": 2}, left={"param": 1})
    assert not sc.progress_since_failure("f")


def test_unchanged_code_stays_closed(monkeypatch, tmp_path):
    setup(monkeypatch, tmp_path, [G_CAST, MAGIC], [MAGIC], changed=False)
    assert not sc.progress_since_failure("f")
