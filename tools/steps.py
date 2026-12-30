"""Named steps of a long job, each with a log and its time, so that the job can go on from the step that failed.

  job = Job(folder, options)              folder/state.json holds the options, the steps done and what they found (job.data)
  job.run([Step("build", fn), ...])       runs what is not done; a step ends by returning a line for the screen, or raises Failed
  job.sh("build", [...], timeout=600)     a command, its output appended to folder/build.log

A step with `on` set is done only for the state it saw: when on() gives another value at the next start, it runs again, and so does all
after it. tools/land.py and tools/batch.py use this.
"""
from __future__ import annotations

import contextlib
import dataclasses
import fcntl
import json
import os
import signal
import subprocess
import time
from collections.abc import Callable, Iterator, Sequence
from pathlib import Path
from typing import Any


class Failed(Exception):
    """A step that did not succeed; the text says why."""


@dataclasses.dataclass(frozen=True)
class Step:
    name: str
    do: Callable[[], str | None]
    on: Callable[[], str] | None = None         # what the result depends on, as a digest


def environment() -> None:
    """The compilers and the Claude CLI on PATH and one locale, whatever shell or timer starts the job."""
    path = os.environ.get("PATH", "").split(":")
    os.environ["PATH"] = ":".join([str(d) for d in (Path.home() / "arm13/usr/bin", Path.home() / ".local/bin") if d.is_dir() and str(d) not in path] + path)
    os.environ["LC_ALL"] = "C.UTF-8"


def last_line(text: str, width: int = 300) -> str:
    return next((x for x in reversed(text.splitlines()) if x.strip()), "")[:width]


class Job:
    def __init__(self, folder: Path, options: dict[str, Any] | None = None) -> None:
        self.folder = folder
        folder.mkdir(parents=True, exist_ok=True)
        self.file = folder / "state.json"
        state = json.loads(self.file.read_text()) if self.file.exists() else {"options": {}, "done": {}, "data": {}}
        self.options: dict[str, Any] = state["options"] | (options or {})
        self.done: dict[str, dict[str, Any]] = state["done"]
        self.data: dict[str, Any] = state["data"]
        self.save()

    def save(self) -> None:
        tmp = self.file.with_suffix(".tmp")
        tmp.write_text(json.dumps({"options": self.options, "done": self.done, "data": self.data}, indent=1) + "\n")
        os.replace(tmp, self.file)

    def say(self, text: str) -> None:
        line = f"{time.strftime('%H:%M')} {text}"
        print(line, flush=True)
        with (self.folder / "job.log").open("a") as f:
            f.write(line + "\n")

    def sh(self, name: str, cmd: Sequence[str], timeout: float, cwd: Path, env: dict[str, str] | None = None, ok: Sequence[int] = (0,)) -> str:
        """Run CMD and return its output. Its whole process group ends at the timeout."""
        log = self.folder / f"{name}.log"
        with log.open("a+") as f:
            f.write(f"$ {' '.join(map(str, cmd))}\n"[:2000])
            f.flush()
            start = f.tell()
            p = subprocess.Popen([str(c) for c in cmd], cwd=cwd, env={**os.environ, **(env or {})}, stdout=f, stderr=subprocess.STDOUT,
                                 stdin=subprocess.DEVNULL, start_new_session=True)
            try:
                code: int | None = p.wait(timeout)
            except BaseException as e:                       # the timeout, or Ctrl-C here
                os.killpg(p.pid, signal.SIGKILL)
                p.wait()
                if not isinstance(e, subprocess.TimeoutExpired):
                    raise
                code = None
        with log.open(errors="replace") as f:
            f.seek(start)
            out = f.read()
        if code not in ok:
            raise Failed(f"{'no end after ' + format(timeout, '.0f') + ' s' if code is None else f'exit {code}'}: {last_line(out)} (log {log})")
        return out

    def run(self, steps: Sequence[Step]) -> None:
        """Every step that is not done, in order. Raises Failed at the first that fails; the state on disk says where to go on."""
        again = False
        for s in steps:
            seen = s.on() if s.on else ""
            if s.name in self.done and not again and self.done[s.name]["on"] == seen:
                continue
            again = True
            for later in steps[steps.index(s):]:
                self.done.pop(later.name, None)
            self.save()
            start = time.time()
            try:
                said = s.do() or ""
                if s.on and s.on() != seen:
                    raise Failed("the files changed while it ran, so it shows nothing about them")
            except Failed as e:
                self.say(f"{s.name}: FAILED after {time.time() - start:.0f} s: {e}")
                raise
            self.done[s.name] = {"on": seen, "seconds": round(time.time() - start, 1), "at": time.strftime("%Y-%m-%d %H:%M"), "said": said}
            self.save()
            self.say(f"{s.name}: {said or 'done'} ({time.time() - start:.0f} s)")


@contextlib.contextmanager
def lock(file: Path, what: str) -> Iterator[None]:
    """Only one holder at a time; the lock ends with the process, however it ends."""
    file.parent.mkdir(parents=True, exist_ok=True)
    with file.open("a+") as f:
        try:
            fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            f.seek(0)
            raise Failed(f"another {what} is running: {f.read().strip() or 'unknown'}") from None
        f.truncate(0)
        f.write(f"process {os.getpid()}, since {time.strftime('%Y-%m-%d %H:%M')}")
        f.flush()
        yield
