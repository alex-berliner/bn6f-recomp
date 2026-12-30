"""tools/tree.py on temporary repositories: what counts as work, and what sync does with it."""
import json

import pytest
import tree
from landing_fixture import PART, Place, git, write


@pytest.fixture
def at(tmp_path):
    tree.history.cache_clear()
    p = Place(tmp_path)
    write(p.main, {"old.txt": "2\n", "gone.txt": "x\n"})
    p.commit("two")
    git(p.main, "rm", "-q", "gone.txt")
    write(p.main, {"old.txt": "3\n", "new.txt": "new\n"})
    p.commit("three")                                    # the tree is two commits behind
    return p


def test_a_file_that_is_only_older_is_no_work(at):
    write(at.tree, {"old.txt": "2\n", "gone.txt": "x\n"})          # filled by copying from the second commit, HEAD is the first
    work, old = tree.compare(at.main, at.tree, True)
    assert work == [] and set(old) == {"old.txt", "gone.txt", "new.txt"}
    tree.sync(at.tree)
    assert tree.compare(at.main, at.tree, True) == ([], [])
    assert (at.tree / "old.txt").read_text() == "3\n" and not (at.tree / "gone.txt").exists() and (at.tree / "new.txt").exists()
    assert git(at.tree, "rev-parse", "HEAD") == git(at.main, "rev-parse", "master") and not git(at.tree, "status", "--porcelain").replace("?? bn6f/", "").strip()


def test_work_stops_sync_until_told(at):
    write(at.tree, {"old.txt": "mine\n", "tools/mine.py": "1\n"})
    with pytest.raises(SystemExit, match="2 files hold work"):
        tree.sync(at.tree)
    tree.sync(at.tree, keep=True)
    assert (at.tree / "old.txt").read_text() == "mine\n" and (at.tree / "new.txt").exists()
    tree.sync(at.tree, replace=True)
    assert (at.tree / "old.txt").read_text() == "3\n" and not (at.tree / "tools/mine.py").exists()
    (saved,) = (at.tree / "build/tree-work").iterdir()
    assert (saved / "old.txt").read_text() == "mine\n" and (saved / "tools/mine.py").exists()


def test_commits_that_master_has_not(at):
    write(at.tree, {"old.txt": "mine\n"})
    git(at.tree, "commit", "-q", "--no-verify", "-am", "mine")
    with pytest.raises(SystemExit, match="1 commits are not on master"):
        tree.sync(at.tree)
    with pytest.raises(SystemExit, match="branch first"):
        tree.sync(at.tree, replace=True)
    git(at.tree, "branch", "keep-it")
    tree.sync(at.tree, replace=True)
    assert git(at.main, "log", "-1", "--format=%s", "keep-it").strip() == "mine"


def test_the_main_checkout_is_never_synced(at):
    with pytest.raises(SystemExit, match="main checkout"):
        tree.sync(at.main)


def test_list_names_what_exists_only_there(at, monkeypatch, tmp_path):
    def result(where, name, value, passed=True):
        write(where, {f"build-claude-convert/_s/{name}/result.json": json.dumps({"name": name, "passed": passed}),
                      f"build-claude-convert/_s/{name}/code.c": PART.format(name, value)})
    monkeypatch.setattr(tree, "ROOT", at.main)
    monkeypatch.setattr(tree.Path, "home", lambda: tmp_path / "nobody")
    monkeypatch.setattr(tree, "open_parts", lambda: {"one", "two"})
    result(at.tree, "one", 7)                   # only here
    result(at.tree, "two", 8)                   # the main checkout has it too
    result(at.main, "two", 8)
    result(at.tree, "three", 9)                 # its part is idiomatic
    result(at.tree, "four", 9, passed=False)
    write(at.tree, {"mine.txt": "x"})
    text = "\n".join(tree.listing(at.main, size=False))
    mine = text[text.index(str(at.tree)):]
    assert "1 files never on master: mine.txt" in mine and "1 passed rewrites of open parts: _s 1" in mine
    assert "nothing that exists only here" in text[:text.index(str(at.tree))]


def test_merge_calls_links_only_what_is_new(tmp_path):
    def store(name_of_tree, calls):
        for name, content in calls.items():
            f = tmp_path / name_of_tree / tree.FILLED / name
            f.parent.mkdir(parents=True, exist_ok=True)
            f.write_text(content)
        return tmp_path / name_of_tree / tree.FILLED
    mine = store("a", {"f/snap_fill_0.bin": "one", "f/snap_fill_2.bin": "two"})
    other = store("b", {"f/snap_fill_0.bin": "two", "f/snap_fill_1.bin": "three", "g/snap_fill_0.bin": "one"})
    assert tree.merge_calls(tmp_path / "a", [mine, other]) == (2, 2)
    assert sorted(f.read_text() for f in (mine / "f").iterdir()) == ["one", "three", "two"]
    assert (mine / "g/snap_fill_0.bin").stat().st_ino == (other / "g/snap_fill_0.bin").stat().st_ino
    assert tree.merge_calls(tmp_path / "a", [mine, other]) == (0, 0)
