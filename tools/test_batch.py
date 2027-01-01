"""tools/batch.py: which results a batch takes, its steps, and the numbers it reports."""
import json
import subprocess
import sys
import types

import batch
import pytest
import tree
from landing_fixture import PART, write
from steps import Failed, Job


def store(at, name, results):
    for n, (value, passed) in results.items():
        write(at, {f"{name}/{n}/result.json": json.dumps({"name": n, "passed": passed}), f"{name}/{n}/code.c": PART.format(n, value), f"{name}/{n}/old_part.c": "old"})
    return at / name


def test_what_a_batch_takes(tmp_path):
    a = store(tmp_path, "a", {"new": (1, True), "failed": (1, False), "done": (1, True), "bad": (1, True), "other_text": (2, True), "never": (1, True)})
    refused = {"bad": {tree.plain(PART.format("bad", 1)): "r1 fails"}, "other_text": {"0000": "r2 fails"}, "never": {"": "by hand"}}
    take, out = batch.choose([a], {"done"}, refused)
    assert set(take) == {"new", "other_text"}
    assert out == {"done": "idiomatic by now", "bad": "taken out before: r1 fails", "never": "taken out before: by hand"}


@pytest.fixture
def ready(tmp_path, monkeypatch):
    """A tree in which model_tasks.py is a stand-in: `install` installs, `settle` takes one out, and either fails when told."""
    write(tmp_path, {"cport/src/game/a.c": PART.format("x", 1), "build/model-tasks-installed.txt": "earlier\n", "tools/retest.py": "print('0 anew')", "tools/tree.py": "",
                     "tools/cformat.py": "import sys; open('laid-out', 'w').write(' '.join(sys.argv[1:]))",
                     "tools/gate.py": "assert open('laid-out').read() == 'apply cport/src/game/a.c'; print('gate: ok')",
                     "tools/model_tasks.py": """import json, os, pathlib, sys
step, names, mark, S = sys.argv[1], [a for a in sys.argv[2:] if a[0] not in '-0123456789'], pathlib.Path('build/model-tasks-installed.txt'), pathlib.Path(os.environ['MODEL_TASKS_STORE'])
open('steps', 'a').write(step + ' ' + ' '.join(names) + '\\n')
if pathlib.Path('fail').exists() and pathlib.Path('fail').read_text() == step: sys.exit('broken')
if step == 'install': mark.write_text('\\n'.join(names))
if step == 'settle':
    mark.write_text('\\n'.join(mark.read_text().split()[1:])); f = S / 'p1/result.json'; f.write_text(json.dumps({'passed': False, 'why': 'x differs'}))
print('no map for this'); print(step, 'fine'); print('no map for that')
"""})
    git = ["git", "-C", str(tmp_path), "-c", "user.name=t", "-c", "user.email=t@example.invalid"]
    for cmd in (["init", "-q"], ["add", "cport"], ["commit", "-qm", "x"]):
        subprocess.run([*git, *cmd], check=True, timeout=20)
    write(tmp_path, {"cport/src/game/a.c": PART.format("x", 2)})
    monkeypatch.setattr(batch, "ROOT", tmp_path)
    monkeypatch.setattr(tree, "open_parts", lambda: {"x"})
    monkeypatch.setitem(sys.modules, "model_tasks", types.SimpleNamespace(register_names=lambda code, old: ["kept_r2"] if "p3" in code else []))
    source = store(tmp_path, "elsewhere", {"p1": (1, True), "p2": (1, True), "p3": (1, True)})
    return lambda: batch.Batch("_b", Job(tmp_path / "build/batch/_b", {"stores": [str(source)], "jobs": 2}))


def test_a_batch_to_its_report(ready, tmp_path):
    b = ready()
    b.job.run(b.steps())
    ran = [x.split() for x in (tmp_path / "steps").read_text().splitlines()]
    assert [x[0] for x in ran] == ["exports", "program", "recheck", "joint", "coverage", "install", "settle"] and ran[2] == ["recheck", "p1", "p2"]
    assert b.job.done["joint"]["said"] == "joint fine" and b.job.done["gate"]["said"] == "gate: ok"
    text = "\n".join(batch.report(b.job, b.store))
    assert "3 results collected" in text and "1 wait" in text and "installed: 2, taken out again: 1 (50% of them, after the joint test" in text
    assert "p1: x differs" in text and "KEPT: 1 of 3" in text
    assert (tmp_path / "build/batch/_b/installed-before.txt").read_text() == "earlier\n"


def test_a_batch_goes_on_from_the_step_that_failed(ready, tmp_path):
    (tmp_path / "fail").write_text("joint")
    b = ready()
    with pytest.raises(Failed, match="broken"):
        b.job.run(b.steps())
    (tmp_path / "fail").unlink()
    (tmp_path / "steps").unlink()
    b = ready()
    b.job.run(b.steps())
    assert (tmp_path / "steps").read_text().split("\n")[0] == "joint p1 p2"
