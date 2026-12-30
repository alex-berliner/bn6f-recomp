"""tools/watch.py: when the alarm goes, and that a passed result counts as progress."""
import json
import os
import subprocess

import watch
from landing_fixture import write

H = 3600


def test_two_hours_without_a_result_while_quota_is_free():
    w = watch.Watch(0)
    assert w.look(1.9 * H, 0, True, True, {}) is None
    code, text = w.look(2 * H, 0, True, True, {})
    assert code == 3 and "no pass, install or landing for 2.0 hours" in text


def test_progress_and_a_spent_quota_start_the_time_again():
    w = watch.Watch(0)
    assert w.look(1.5 * H, 1.4 * H, True, True, {}) is None
    assert w.look(3 * H, 1.4 * H, False, True, {}) is None         # 1.6 h without a result, but there was no quota
    assert w.look(4.9 * H, 1.4 * H, True, True, {}) is None
    assert w.look(5.1 * H, 1.4 * H, True, True, {})[0] == 3


def test_a_log_that_stands_still_and_a_job_that_ends():
    w = watch.Watch(0)
    assert w.look(H, H, True, True, {"a.log": 0.3 * H}) is None
    assert "a.log has not changed for 45 minutes" in w.look(H, H, True, True, {"a.log": 0.25 * H})[1]
    assert w.look(H, H, True, False, {"a.log": 0}) == (0, "the job has ended")


def test_what_counts_as_progress(tmp_path):
    def result(name, passed, at):
        f = f"build-claude-convert/_s/{name}/result.json"
        write(tmp_path, {f: json.dumps({"passed": passed})})
        os.utime(tmp_path / f, (at, at))
    result("a", False, 300)
    assert watch.progress([tmp_path], 0) == 0
    result("b", True, 200)
    assert watch.progress([tmp_path], 0) == 200 and watch.progress([tmp_path], 250) == 0
    write(tmp_path, {"build/model-tasks-installed.txt": "b\n"})
    os.utime(tmp_path / "build/model-tasks-installed.txt", (400, 400))
    assert watch.progress([tmp_path], 250) == 400


def test_a_process_is_known_by_its_start():
    p = subprocess.Popen(["sleep", "30"])
    assert watch.started(p.pid) == watch.started(p.pid) != ""
    p.kill()
    os.waitid(os.P_PID, p.pid, os.WEXITED | os.WNOWAIT)
    assert watch.started(p.pid) == ""       # a zombie has ended
    p.wait()
