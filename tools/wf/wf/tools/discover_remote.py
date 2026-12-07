"""The spare box, for `wf discover`: the interventions (four trials of each pick) and the regression suite run
there, detached, while this process waits on their process ids.

The box is `WF_SPARE` (default alex@10.67.1.167), its checkout ~/recomp; the value `local` runs the same commands
on this machine in $HOME/recomp, which is how the tests exercise it (no network). Before every run the main
checkout's tools/ is copied over the spare's (rsync, never --delete: the spare's .sav files, which a split
route's save-making command took 36 minutes to build, and its own build products stay)."""
import os
import shlex
import subprocess
import time
from pathlib import Path

from pydantic import BaseModel

from wf.tools.errors import ToolOutputError
from wf.tools.discover import Pick

DEFAULT_SPARE = "alex@10.67.1.167"
# what every command on the spare runs under (the spare has the arm toolchain's nm in arm13, and its wf
# venv on Python 3.12 is tools/wf/.venv)
ENVIRONMENT = 'export ROOT=$HOME/recomp PATH=$HOME/arm13/usr/bin:$PATH WF_REPO=$HOME/recomp; cd "$HOME/recomp"'
SYNC_EXCLUDES = (".venv", "__pycache__", "*.sav", "*.pyc", ".pytest_cache", "/traces/coverage/*.prof", ".git")
POLL_SECONDS = 30.0


class Spare(BaseModel):
    host: str                      # user@host, or "local"

    @property
    def local(self) -> bool:
        return self.host == "local"

    def path(self, relative: str) -> str:
        """A path in the spare's checkout, as rsync and the shell name it."""
        return f"{self.host}:{relative}" if not self.local else str(Path.home() / relative)


def spare_named(option: str | None) -> Spare:
    return Spare(host=option or os.environ.get("WF_SPARE") or DEFAULT_SPARE)


def run(spare: Spare, command: str, timeout: float = 120) -> subprocess.CompletedProcess[str]:
    """One command in the spare's checkout, with its environment."""
    script = f"{ENVIRONMENT}; {command}"
    argv = ["bash", "-c", script] if spare.local else \
        ["ssh", "-o", "BatchMode=yes", "-o", "ConnectTimeout=15", spare.host, f"bash -c {shlex.quote(script)}"]
    return subprocess.run(argv, capture_output=True, text=True, check=False, timeout=timeout)


def run_ok(spare: Spare, command: str, timeout: float = 120) -> str:
    done = run(spare, command, timeout)
    if done.returncode != 0:
        raise ToolOutputError(f"on {spare.host}: {command[:120]} failed ({done.returncode}): "
                              f"{(done.stderr or done.stdout).strip()[-600:]}")
    return done.stdout


def sync_tools(spare: Spare, repo: Path) -> None:
    """The main checkout's tools/ and symbols/anchors.yaml over the spare's (no deletions)."""
    for source, target in ((f"{repo}/tools/", "recomp/tools/"), (f"{repo}/symbols/anchors.yaml", "recomp/symbols/anchors.yaml")):
        command = ["rsync", "-a", *[f"--exclude={pattern}" for pattern in SYNC_EXCLUDES], source, spare.path(target)]
        done = subprocess.run(command, capture_output=True, text=True, check=False, timeout=600)
        if done.returncode != 0:
            raise ToolOutputError(f"rsync to {spare.host} failed: {done.stderr.strip()[-500:]}")


def sync_exec_maps(spare: Spare, repo: Path) -> None:
    """The execution maps this checkout has built (build/intervene/exec-maps, keyed by the ROM's hash, the grid
    stride and the route's length, so a map is only used where it still fits) to the spare, where one is missing:
    the first look at a short route there would otherwise profile the whole route."""
    source = repo / "build/intervene/exec-maps"
    if source.is_dir():
        run_ok(spare, "mkdir -p build/intervene/exec-maps")
        done = subprocess.run(["rsync", "-a", "--ignore-existing", "--include=*.json", "--exclude=*", f"{source}/",
                               spare.path("recomp/build/intervene/exec-maps/")], capture_output=True, text=True, check=False,
                              timeout=600)
        if done.returncode != 0:
            raise ToolOutputError(f"rsync of the execution maps to {spare.host} failed: {done.stderr.strip()[-500:]}")


def put_file(spare: Spare, source: Path, target_relative: str) -> None:
    """A file to ~/recomp/TARGET on the spare."""
    run_ok(spare, f'mkdir -p "$(dirname {shlex.quote(target_relative)})"')
    done = subprocess.run(["rsync", "-a", str(source), spare.path(f"recomp/{target_relative}")], capture_output=True,
                          text=True, check=False, timeout=600)
    if done.returncode != 0:
        raise ToolOutputError(f"rsync of {source} to {spare.host} failed: {done.stderr.strip()[-500:]}")


def fetch(spare: Spare, remote_relative: str, local: Path) -> None:
    """~/recomp/REMOTE (a directory: its contents; a file: the file) from the spare to LOCAL."""
    local.parent.mkdir(parents=True, exist_ok=True)
    done = subprocess.run(["rsync", "-a", spare.path(f"recomp/{remote_relative}"), str(local)], capture_output=True,
                          text=True, check=False, timeout=1800)
    if done.returncode != 0:
        raise ToolOutputError(f"fetching {remote_relative} from {spare.host} failed: {done.stderr.strip()[-500:]}")


def start_detached(spare: Spare, command: str, log: str) -> int:
    """COMMAND started on the spare apart from this connection (nohup setsid), its output in LOG and its exit
    status in LOG.exit; the process id."""
    script = f"nohup setsid bash -c {shlex.quote(f'( {command} ); echo $? > {log}.exit')} > {log} 2>&1 < /dev/null & echo $!"
    return int(run_ok(spare, f'mkdir -p "$(dirname {shlex.quote(log)})"; rm -f {shlex.quote(log)}.exit; {script}').split()[-1])


def wait_for(spare: Spare, pid: int, log: str, timeout_hours: float = 6) -> str:
    """Until the process PID on the spare has ended (asked of the process itself, every 30 s, not a fixed
    sleep); then its exit status from LOG.exit ("missing": the process was killed)."""
    deadline = time.monotonic() + timeout_hours * 3600
    while True:
        alive = run(spare, f"kill -0 {pid} 2>/dev/null && echo alive || echo ended", timeout=60)
        if alive.returncode == 0 and "ended" in alive.stdout:
            break
        if time.monotonic() > deadline:
            raise ToolOutputError(f"process {pid} on {spare.host} still running after {timeout_hours} hours (log {log})")
        time.sleep(POLL_SECONDS)
    return run(spare, f"cat {shlex.quote(log)}.exit 2>/dev/null || echo missing", timeout=60).stdout.strip()


def wait_for_success(spare: Spare, pid: int, log: str, timeout_hours: float = 6) -> None:
    status = wait_for(spare, pid, log, timeout_hours)
    if status != "0":
        tail = run(spare, f"tail -n 15 {shlex.quote(log)}", timeout=60).stdout.strip()
        raise ToolOutputError(f"on {spare.host}, process {pid} ended with status {status} (log {log}):\n{tail}")


# ── the interventions ──────────────────────────────────────────────────

class RemoteIntervene(BaseModel):
    pilot_run: str                 # the pilot's run id on the spare (its directory is build-wf-runs/ID)
    local_dir: Path                # that directory, copied here
    routes: Path                   # routes.tsv: what `wf intervene-routes` chose per function


def remote_intervene_script(picks: tuple[Pick, ...], frames: int, jobs: int, work: str) -> str:
    """The shell script of the intervention stage: the routes of the picks, then the pilot on those that got one."""
    addresses = " ".join(f"0x{pick.address:08X}" for pick in picks)
    return (f"set -e; ./wf intervene-routes {addresses} > {work}/routes.tsv; "
            f"only=$(awk -F'\\t' '$2 != \"-\" {{printf \" --only %s@%s\", $1, $2}}' {work}/routes.tsv); "
            f'[ -n "$only" ] || exit 0; '
            f"./wf intervene-pilot --random 0 --jobs {jobs} --frames {frames} $only")


def run_interventions(spare: Spare, repo: Path, picks: tuple[Pick, ...], run_id: str, run_dir: Path, frames: int,
                      jobs: int) -> RemoteIntervene:
    """Null, skip, return:0 and return:1 on every pick, on the spare, on the shortest route whose execution map
    enters it; the pilot's run directory (trial logs, results, PNG screenshots) is copied back to
    RUN_DIR/intervene."""
    sync_tools(spare, repo)
    sync_exec_maps(spare, repo)
    work = f"build-wf-runs/discover-{run_id}"
    log = f"{work}/intervene.log"
    pid = start_detached(spare, remote_intervene_script(picks, frames, jobs, work), log)
    (run_dir / "intervene.pid").write_text(f"{spare.host} {pid} {log}\n")
    wait_for_success(spare, pid, log)
    local = run_dir / "intervene"
    fetch(spare, f"{work}/routes.tsv", run_dir / "routes.tsv")
    text = run_ok(spare, f"cat {log}")
    pilot = next((line.split(":")[0] for line in text.splitlines() if line.startswith("intervene-pilot-")), None)
    if pilot is None:     # no pick had a route: no pilot ran
        local.mkdir(parents=True, exist_ok=True)
        return RemoteIntervene(pilot_run="", local_dir=local, routes=run_dir / "routes.tsv")
    fetch(spare, f"build-wf-runs/{pilot}/", local)
    return RemoteIntervene(pilot_run=pilot, local_dir=local, routes=run_dir / "routes.tsv")


# ── the suite ──────────────────────────────────────────────────────────

class SuiteRow(BaseModel):
    route: str
    status: str
    result: str

    @property
    def passed(self) -> bool:
        return self.status == "0"


def parse_summary(text: str) -> tuple[SuiteRow, ...]:
    """summary.tsv of tools/verify/suite.sh: route, exit status, lockstep's last result line."""
    rows: list[SuiteRow] = []
    for line in text.splitlines():
        fields = line.split("\t")
        if len(fields) >= 2 and fields[0]:
            rows.append(SuiteRow(route=fields[0], status=fields[1], result=fields[2] if len(fields) > 2 else ""))
    return tuple(rows)


def run_suite(spare: Spare, repo: Path, rom: Path, elf: Path, run_id: str, run_dir: Path, jobs: int) -> tuple[SuiteRow, ...]:
    """tools/verify/suite.sh -j JOBS on the port ROM and its ELF (poke_args reads main_awaitFrame from the ELF next to
    the ROM) on the spare; summary.tsv comes back to RUN_DIR/suite-summary.tsv."""
    sync_tools(spare, repo)
    where = f"build-wf-discover/{run_id}"
    put_file(spare, rom, f"{where}/bn6f_lifted.gba")
    put_file(spare, elf, f"{where}/bn6f_lifted.elf")
    out = f"check/discover-{run_id}"
    log = f"{where}/suite.log"
    pid = start_detached(spare, f"tools/verify/suite.sh -j {jobs} --out {out} {where}/bn6f_lifted.gba", log)
    (run_dir / "suite.pid").write_text(f"{spare.host} {pid} {log}\n")
    status = wait_for(spare, pid, log, timeout_hours=8)   # a failing route makes suite.sh exit 1: its summary says which
    if status not in ("0", "1"):
        raise ToolOutputError(f"tools/verify/suite.sh on {spare.host} ended with status {status} (log {log})")
    fetch(spare, f"{out}/summary.tsv", run_dir / "suite-summary.tsv")
    fetch(spare, log, run_dir / "suite.log")
    return parse_summary((run_dir / "suite-summary.tsv").read_text())
