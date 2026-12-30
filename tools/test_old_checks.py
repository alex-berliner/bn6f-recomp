"""tools/old_checks.py: what is old, that the archive is compared, and that nothing else is removed."""
import os
import sys

import old_checks as oc
import pytest
from landing_fixture import write

DAY = 86400


@pytest.fixture
def folder(tmp_path, monkeypatch):
    c = tmp_path / "suite/check"
    write(c, {"old/a.log": "a" * 5000, "old/work/r1/b": "b", "cited/x": "x", "young/x": "x", "half/old": "x", "half/new": "x", "file.txt": "f"})
    (c / "link").symlink_to("old")
    then = oc.time.time() - 9 * DAY
    for p in [*c.rglob("*")]:
        if p.name not in ("young", "new") and p.parent.name != "young":
            os.utime(p, (then, then), follow_symlinks=False)
    monkeypatch.setattr(oc, "cited", lambda: {"cited"})
    return c


def run(monkeypatch, *args):
    monkeypatch.setattr(sys, "argv", ["old_checks.py", *map(str, args)])
    oc.main()


def test_packs_compares_and_keeps_the_originals(folder, tmp_path, monkeypatch, capsys):
    assert oc.old_entries(folder, 5, {"cited"}) == ["file.txt", "link", "old"]
    before = sorted(folder.rglob("*"))
    run(monkeypatch, folder)
    assert "VERIFIED" in capsys.readouterr().out and sorted(folder.rglob("*")) == before
    (archive,) = tmp_path.glob("suite-check-archive-*.tar.zst")
    assert oc.names_in(archive) == ["file.txt", "link", "old"]
    run(monkeypatch, folder, "--archive", archive, "--remove")
    assert sorted(p.name for p in folder.iterdir()) == ["cited", "half", "young"]


def test_a_difference_stops_the_removal(folder, tmp_path, monkeypatch):
    run(monkeypatch, folder)
    (archive,) = tmp_path.glob("*.tar.zst")
    write(folder, {"old/a.log": "c" * 5000})
    with pytest.raises(SystemExit, match="FAILED"):
        run(monkeypatch, folder, "--archive", archive, "--remove")
    assert (folder / "old/a.log").exists() and (folder / "file.txt").exists()
    write(folder, {"old/a.log": "a" * 5000, "old/added": "1"})
    with pytest.raises(SystemExit, match="FAILED"):
        run(monkeypatch, folder, "--archive", archive, "--remove")
    assert (folder / "old/added").exists()


def test_what_changed_after_packing_is_kept(folder):
    assert oc.remove(folder, ["half", "old"], oc.time.time() - DAY) == ["half"]
    assert (folder / "half/new").exists() and not (folder / "old").exists()


def test_only_a_check_folder(tmp_path, monkeypatch):
    with pytest.raises(SystemExit, match="not a check folder"):
        run(monkeypatch, tmp_path)


def test_runs_cited_by_the_records_stay(tmp_path):
    write(tmp_path, {"docs/a.md": "`check/hw-cold` passed", "symbols/db/f.yaml": "- 118 routes failed (suite tag\n  pa-preserves, x)\n", "docs/b.txt": "check/no"})
    assert oc.cited(tmp_path) == {"hw-cold", "pa-preserves"}
