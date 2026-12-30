"""tools/land.py from the checks to the push, on temporary repositories with stand-ins for the slow tools."""
import json
import os

import land
import pytest
import tree
from landing_fixture import PART, Place, git, write
from steps import Failed, Job, Step, lock


@pytest.fixture
def at(tmp_path):
    p = Place(tmp_path)
    write(p.tree, {"cport/src/game/a.c": '#include "game.h"\n\n' + PART.format("one", 5) + "\n" + PART.format("two", 2)})
    return p


def landing(p, tag="t", **opt):
    given = land.DEFAULTS | {"suite_tree": str(p.suite), "free": 0, "subject": "{parts} part", "text": "{parts} part: better", "experiment": ["Try | {idiomatic} | 1k | kept"]} | opt
    return land.Landing(p.tree, Job(p.tree / "build/land" / tag, given))


def problems(p, **opt):
    x = landing(p, "checks", **opt)
    return "\n".join(land.problems(x.tree, x.main, x.opt))


def test_a_landing_from_the_tree_to_the_push(at):
    write(at.tree, {"tools/new.py": "1\n"})
    x = landing(at, new=["tools/new.py"])
    x.run()
    assert at.asked() == ["model_tasks", "tree", "retest", "gate", "north_star", "hook", "push"]
    said = git(at.main, "log", "-1", "--format=%B", "master")
    assert said.startswith("1 part; idiomatic 1,234, north star 87.7%; mt-land-") and ": 2 of 2 routes passed\n\nCo-Authored-By: " in said and "\nClaude-Session: " in said
    log = git(at.main, "show", "master:docs/reviews/2026-12-conversion-log.md").splitlines()
    assert "1 part: better. retest --all 0 anew" in log[log.index("| 2026-12-30 | b |") + 1]
    assert "| Try | 1,234 | 1k | kept |" in git(at.main, "show", "master:docs/reviews/2026-12-experiments.md")
    assert (at.main / "tools/new.py").exists() and (at.suite / "tools/new.py").exists()
    assert os.readlink(at.suite / "tools/traces/scn_x.sav") == "sec_1.sav"
    assert set(json.loads((x.job.folder / "state.json").read_text())["done"]) >= {"suite", "commit", "push"}


def test_a_dry_run_changes_no_commit_and_no_file(at):
    before = git(at.main, "rev-parse", "master"), git(at.tree, "status", "--porcelain")
    landing(at, dry=True, subject="", text="").run()
    assert (git(at.main, "rev-parse", "master"), git(at.tree, "status", "--porcelain")) == before and "hook" not in at.asked()


def test_resume_goes_on_at_the_failed_step_and_tests_again_after_a_repair(at):
    at.bad_route.write_text("r2")
    with pytest.raises(Failed, match="1 of 2 routes passed; r2"):
        landing(at).run()
    at.bad_route.unlink()
    at.calls.write_text("")
    at.fail.write_text("hook")
    with pytest.raises(Failed):                          # the suite again, then the gate refuses the commit
        landing(at).run()
    assert at.asked() == ["north_star", "hook"]
    at.fail.write_text("")
    write(at.tree, {"cport/src/game/a.c": '#include "game.h"\n\n' + PART.format("one", 6) + "\n" + PART.format("two", 2)})
    at.calls.write_text("")
    landing(at, text="second try").run()
    assert at.asked() == ["model_tasks", "tree", "retest", "gate", "north_star", "hook", "push"]
    log = git(at.main, "show", "master:docs/reviews/2026-12-conversion-log.md")
    assert "second try" in log and "1 part: better" not in log and git(at.main, "show", "master:docs/reviews/2026-12-experiments.md").count("| Try |") == 1


def test_a_failed_push_is_only_pushed_again(at):
    at.fail.write_text("push")
    with pytest.raises(Failed, match="push says no"):
        landing(at).run()
    at.fail.write_text("")
    at.calls.write_text("")
    landing(at).run()
    assert at.asked() == ["push"]


def test_the_picture_commit_of_the_last_push_is_no_obstacle(at):
    write(at.main, {"README.md": "new picture\n"})
    at.commit("README: progress picture")
    assert problems(at) == ""
    landing(at).run()
    assert git(at.main, "show", "master:README.md") == "new picture\n"
    write(at.main, {"old.txt": "other work\n"})
    at.commit("other work")
    write(at.tree, {"old.txt": "mine\n"})
    assert "master has moved on by 1 files (old.txt)" in problems(at)


def test_what_stops_a_landing_before_it_starts(at):
    write(at.tree, {"tools/stray.py": "1\n", "docs/x/note.md": "1\n"})
    assert "2 untracked files" in problems(at) and "tools/stray.py" in problems(at)
    assert "1 untracked files" in problems(at, new=["docs/x"])
    assert problems(at, new=["docs/x", "tools/stray.py"]) == ""
    write(at.main, {"cport/src/game/a.c": "other\n"})
    assert "main checkout is not clean: M cport/src/game/a.c" in problems(at)
    git(at.main, "checkout", "-q", "--", ".")
    write(at.main, {"tools/stray.py": "in the way\n"})
    assert "?? tools/stray.py" in problems(at, new=["docs/x", "tools/stray.py"])
    assert "GB free" in problems(at, free=10 ** 9)
    assert "--text is missing" in problems(at, text="") and "3 cells, not 4" in problems(at, experiment=["a | b | c"])
    assert "from a work tree" in land.problems(at.main, at.main, land.DEFAULTS)[0]


def test_a_refused_part_does_not_come_back_unchanged(at):
    store = "build-claude-convert/_s/"
    write(at.tree, {store + "refused.tsv": "one\ta caller differs\n", store + "one/code.c": PART.format("one", 5).split("\n", 1)[1]})
    assert "1 parts were taken out before with this text: one: a caller differs (_s)" in problems(at)
    assert problems(at, allow=["one"]) == ""
    write(at.tree, {store + "one/code.c": PART.format("one", 4)})           # another text was refused
    assert problems(at) == ""
    write(at.tree, {store + "refused.tsv": f"one\troute r1\t{tree.plain(tree.parts(at.tree / land.GAME)['one'])}\n"})
    assert "one: route r1" in problems(at)
    write(at.tree, {store + "refused.tsv": "", "tools/known_bad.tsv": "# head\none\tnever\t\n"})
    assert "one: never" in problems(at, new=["tools/known_bad.tsv"])


def test_a_lost_entry_point_and_a_missing_route_fail(at, tmp_path):
    write(at.tree, {"cport/src/game/a.c": PART.format("one", 5)})
    with pytest.raises(Failed, match=r"1 entry points are gone: Next two\(void\)"):
        landing(at).entries()
    write(tmp_path, {"run/summary.tsv": "r1\t0\tOK\n", "run/DONE": ""})
    assert land.suite_result(tmp_path / "run", 2) == (1, ["1 routes ran, routes.tsv has 2"])
    assert land.suite_result(tmp_path, 2)[1] == ["the suite did not finish"]


def test_only_one_landing_at_a_time(tmp_path):
    with lock(tmp_path / "l", "landing"), pytest.raises(Failed, match="another landing is running: process"):
        with lock(tmp_path / "l", "landing"):
            pass
    with lock(tmp_path / "l", "landing"):
        pass


def test_a_step_that_saw_files_change_or_ran_too_long_fails(tmp_path):
    seen = iter(("a", "b"))
    job = Job(tmp_path / "j")
    with pytest.raises(Failed, match="changed while it ran"):
        job.run([Step("x", lambda: "ok", lambda: next(seen))])
    with pytest.raises(Failed, match="no end after 0 s"):
        job.sh("slow", ["sleep", "30"], 0.2, tmp_path)
    assert "x" not in Job(tmp_path / "j").done


def test_a_route_runs_again_only_when_something_it_depends_on_changed(at):
    rom, trace, ran = at.tree / "build.sh", at.tree / "tools/traces/r2.trace", lambda: at.ran.read_text().split() if at.ran.exists() else []

    def dry(tag, **opt):
        at.ran.unlink(missing_ok=True)
        x = landing(at, tag, dry=True, **opt)
        x.run()
        return x

    dry("one")
    assert ran() == ["r1", "r2"]
    x = dry("two")
    assert ran() == [] and "2 of 2 routes passed (2 of them before, on the same ROM: mt-land-" in x.message()
    trace.write_text("1\n")
    dry("three")
    assert ran() == ["r2"]
    dry("four", all_routes=True)
    assert ran() == ["r1", "r2"]
    rom.write_text(rom.read_text().replace("echo rom", "echo other"))
    at.bad_route.write_text("r1")
    with pytest.raises(Failed, match="1 of 2 routes passed; r1"):
        dry("five")
    at.bad_route.unlink()
    dry("six")                                           # the failure is no pass, the other route's is
    assert ran() == ["r1"]


def test_a_job_older_than_an_option_goes_on(at):
    x = landing(at, dry=True)
    del x.job.options["all_routes"]
    land.Landing(at.tree, x.job).run()
    assert "suite" in x.job.done
