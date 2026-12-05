"""Lift bn6f to C (so readable functions replace their lifted originals),
build the port ROM and the host difftest. Both builds go to directories of
the workflow's own, so a run never touches cport/build or cport/build-host,
which other sessions use. (The lifted sources in cport/src/lifted are shared:
they are what the readable code in cport/src/game makes them.)"""
import os
import subprocess
import time
from contextlib import nullcontext
from datetime import datetime
from pathlib import Path
from typing import Iterator, TextIO

from wf.repo import CPORT, REPO, STATE_DIR, TOOLCHAIN_BIN
from wf.tools.locks import BN6F, held
from wf.types import BuildFailure, BuiltRom, LogPath, RomPath, ToolMessage

ROM_BUILD_DIR = "build-wf"
HOST_BUILD_DIR = "../build-wf-host"  # relative to cport/host
WORKTREES = REPO / "build-wf-worktrees"
# not in a worktree (submodules, and files git ignores): linked from the main checkout. The ROM build
# links ../bn6f/bn6f.gba; the tools read the BIOS from roms/ (older commits: gbarecomp/) and run
# build-tools/mgba_run (tools/paths.env).
SHARED = ("bn6f", "roms", "gbarecomp", "build-tools", "toolchain", "build-checkpoints", "build-vidsync")
CCACHE_LOG = STATE_DIR / "ccache.tsv"   # every workflow build: when, where, files compiled, ccache hits


def _bn6f_needs_rebuild(bn6f_dir: Path) -> bool:
    """True when bn6f.elf is older than a bn6f source, so its DWARF is out of step with the .s files
    the lifter reads next to it.

    The lifter reads both: bn6f.elf's DWARF for the line each address assembles on, and the .s file
    for what that line says. tools/symdoc.py --commit --no-build adds `// symdb:` comment lines to
    the .s files and commits them without rebuilding, which shifts those line numbers while the DWARF
    keeps the old ones; the lifter then reads a comment instead of the instruction, lifts no A_ name
    for it, and cport/include/bn6f_syms.h comes out short (247,680 bytes against the 272,478 a
    current lift writes). The hand-written code in cport/src/game still uses the names, so the host
    build stops at
    '../src/game/asm00_1_800801C.c:39:30: error: 'A_byte_203CA74' undeclared', the queue's first step
    fails, and a shift ends before it has planned anything. One rebuild makes the two agree again, and
    the rebuild is cheap (assembling the five .s files with -g and linking them takes about a second
    and a half, one file changed or five), so the check is worth making before every lift. make
    cannot be asked instead: it keeps no .o files (they are intermediate, so it deletes them after
    linking) and would answer "rebuild" every time."""
    built = [path for path in (bn6f_dir / "bn6f.elf", bn6f_dir / "bn6f.gba") if path.exists()]
    if not built:
        return True
    oldest = min(path.stat().st_mtime for path in built)
    return any(source.stat().st_mtime > oldest for source in _bn6f_sources(bn6f_dir))


def _bn6f_sources(bn6f_dir: Path) -> Iterator[Path]:
    """The bn6f files the ELF's line numbers are about: the assembly, and the includes it assembles."""
    for root, dirs, files in os.walk(bn6f_dir):
        dirs[:] = [d for d in dirs if d not in {".git", "build", "tools", "temp"}]
        for name in files:
            if name.endswith((".s", ".inc")):
                yield Path(root) / name


def _bn6f_toolchain() -> list[str]:
    """bn6f's Makefile reaches for binutils it does not carry (tools/binutils is gitignored and not
    there), so it is told where the toolchain's are, as tools/rename_symbol.py does."""
    return [f"{name}={TOOLCHAIN_BIN}/arm-none-eabi-{tool}"
            for name, tool in (("AS", "as"), ("LD", "ld"), ("OBJCOPY", "objcopy"), ("OBJDUMP", "objdump"))]


def _rebuild_bn6f(bn6f_dir: Path, out: TextIO) -> bool:
    """Rebuild bn6f.elf and bn6f.gba from the sources the lifter is about to read, so the DWARF in the
    ELF and the lines of the .s files agree again. make re-checks the ROM against bn6f.sha1 too, so a
    rebuild that changed the game fails the build here, with make's own complaint, rather than
    quietly lifting something else. True if it worked."""
    command = ["make", "-C", str(bn6f_dir), f"-j{os.cpu_count()}", *_bn6f_toolchain()]
    _ = out.write(f"$ {' '.join(command)}\n")
    out.flush()
    done = subprocess.run(command, stdout=out, stderr=subprocess.STDOUT, check=False)
    return done.returncode == 0


def lift_and_build(log_dir: Path, tree: Path = REPO, bn6f: Path | None = None,
                   difftest: bool = True) -> BuiltRom | BuildFailure:
    """Lift and build the tree (the main checkout, or a run's worktree; bn6f is the main one's unless given:
    the discover workflow builds a branch's tree against its own bn6f worktree). Without DIFFTEST the host
    difftest is not built (BuiltRom.difftest then names a file that is not there)."""
    bn6f = bn6f if bn6f is not None else REPO / "bn6f"
    log = LogPath(log_dir / "build.log")
    started = time.monotonic()
    jobs = f"-j{os.cpu_count()}"
    link_shared(tree)
    cport = tree / "cport"
    lift = _lift_command(tree, bn6f)
    builds = [["make", "-C", str(cport), f"BUILD={ROM_BUILD_DIR}", jobs]]
    if difftest:
        builds.append(["make", "-C", str(cport / "host"), f"BUILD={HOST_BUILD_DIR}", jobs])
    stats = log_dir / "ccache.stats"
    env = {**os.environ, "PATH": f"{TOOLCHAIN_BIN}:{os.environ['PATH']}", "CCACHE_STATSLOG": str(stats)}
    with open(log, "w") as out:
        if _bn6f_needs_rebuild(bn6f):
            with held(BN6F, exclusive=True):
                if not _rebuild_bn6f(bn6f, out):
                    return BuildFailure(log=log, last_lines=_last_lines(log, 12))
        for command in (lift, *builds):
            out.write(f"$ {' '.join(command)}\n")
            out.flush()
            with held(BN6F, exclusive=False) if command is lift else nullcontext():
                done = subprocess.run(command, stdout=out, stderr=subprocess.STDOUT, env=env, check=False)
            if done.returncode != 0:
                return BuildFailure(log=log, last_lines=_last_lines(log, 12))
        compiled, hits = note_ccache(stats, log_dir, out)
    return BuiltRom(
        rom=RomPath(cport / ROM_BUILD_DIR / "bn6f_lifted.gba"),
        difftest=cport / "build-wf-host" / "difftest",
        seconds=round(time.monotonic() - started, 1),
        log=log,
        compiled=compiled,
        ccache_hits=hits,
    )


def note_ccache(stats: Path, log_dir: Path, out: TextIO) -> tuple[int, int]:
    """How many files a build compiled and how many of those ccache answered (from ccache's per-build
    stats log, CCACHE_STATSLOG): written to the build log and to build-wf-state/ccache.tsv."""
    compiled = hits = 0
    if stats.exists():
        for entry in ("\n" + stats.read_text()).split("\n# ")[1:]:   # "# SOURCE" then one counter per line
            counters = set(entry.splitlines()[1:])
            if counters & {"direct_cache_hit", "preprocessed_cache_hit", "cache_miss"}:
                compiled += 1
                hits += "cache_miss" not in counters
        stats.unlink()
    _ = out.write(f"ccache: {hits} of {compiled} compiled files from the cache\n")
    STATE_DIR.mkdir(parents=True, exist_ok=True)
    with open(CCACHE_LOG, "a") as tsv:
        _ = tsv.write(f"{datetime.now().isoformat(timespec='seconds')}\t{log_dir}\t{compiled}\t{hits}\n")
    return compiled, hits


def _last_lines(log: Path, count: int) -> tuple[ToolMessage, ...]:
    lines = log.read_text(errors="replace").splitlines()[-count:]
    return tuple(ToolMessage(line) for line in lines)


def build_host_difftest(log_dir: Path, build_dir: str = "build-wf-host", tree: Path | None = None) -> Path | BuildFailure:
    """Only the host difftest (what model candidates are tested with), into cport/BUILD_DIR: from the
    main tree's current sources, or, given a committed tree (`committed_tree`), lifted and built there."""
    log = LogPath(log_dir / "build-difftest.log")
    stats = log_dir / "ccache-difftest.stats"
    env = {**os.environ, "PATH": f"{TOOLCHAIN_BIN}:{os.environ['PATH']}", "CCACHE_STATSLOG": str(stats)}
    cport = (tree / "cport") if tree is not None else CPORT
    lift = _lift_command(tree) if tree is not None else None
    commands = [["make", "-C", str(cport / "host"), f"BUILD=../{build_dir}", f"-j{os.cpu_count()}"]]
    if lift is not None:
        commands.insert(0, lift)
    with open(log, "w") as out:
        if lift is not None and _bn6f_needs_rebuild(REPO / "bn6f"):
            with held(BN6F, exclusive=True):
                if not _rebuild_bn6f(REPO / "bn6f", out):
                    return BuildFailure(log=log, last_lines=_last_lines(log, 12))
        for command in commands:
            out.write(f"$ {' '.join(command)}\n")
            out.flush()
            with held(BN6F, exclusive=False) if command is lift else nullcontext():
                done = subprocess.run(command, stdout=out, stderr=subprocess.STDOUT, env=env, check=False)
            if done.returncode != 0:
                return BuildFailure(log=log, last_lines=_last_lines(log, 12))
        _ = note_ccache(stats, log_dir, out)
    return cport / build_dir / "difftest"


def _lift_command(tree: Path, bn6f: Path | None = None) -> list[str]:
    cport = tree / "cport"
    return ["python3", str(tree / "tools/lifter/lift.py"), "--bn6f", str(bn6f if bn6f is not None else REPO / "bn6f"),
            "--out", str(cport / "src/lifted"),
            "--inc", str(cport / "include"), "--overrides", str(cport / "src/game")]


def remove_tree(tree: Path) -> None:
    """Take a run's worktree away again (its builds with it)."""
    if tree != REPO and tree.is_relative_to(WORKTREES):
        for name in SHARED:   # the links to the main checkout go first, so nothing follows them
            if (tree / name).is_symlink():
                (tree / name).unlink()
        _ = subprocess.run(["git", "-C", str(REPO), "worktree", "remove", "--force", str(tree)],
                           capture_output=True, check=False)


def committed_tree(name: str) -> Path:
    """The last commit checked out at build-wf-worktrees/NAME (a git worktree, made or moved there).
    Builds there never see a file a conversion has put into the main tree for its verify, nor the
    lifting that goes with it (a farm build once linked half of each)."""
    tree = WORKTREES / name
    head = subprocess.run(["git", "-C", str(REPO), "rev-parse", "HEAD"], capture_output=True, text=True,
                          check=True).stdout.strip()
    if (tree / ".git").exists():
        _ = subprocess.run(["git", "-C", str(tree), "checkout", "--quiet", "--detach", "--force", head], check=True)
    else:
        WORKTREES.mkdir(exist_ok=True)
        _ = subprocess.run(["git", "-C", str(REPO), "worktree", "add", "--quiet", "--detach", str(tree), head],
                           check=True)
    link_shared(tree)
    return tree


def link_shared(tree: Path) -> None:
    """Link what a worktree lacks (SHARED) to the main checkout's."""
    if tree == REPO:
        return
    for name in SHARED:
        path = tree / name
        if not path.is_symlink() and (REPO / name).exists():
            if path.is_dir():
                if any(path.iterdir()):
                    continue   # files tracked in git (build-vidsync/progress.md): the worktree keeps its own
                path.rmdir()   # an empty submodule directory
            path.symlink_to(REPO / name)
