"""What `wf discover` does with files and git, apart from the graph (graphs/discover.py): picking the
batch, the run's two worktrees (a bn6f one and a recomp one, each on a branch discover/RUN_ID), reading and
checking the entries Claude wrote, the staging of bn6f and of the recomp commit, and landing.

Nothing here touches the main checkout's master or bn6f's recomp-fixes except `land`: every other
function works in the run's worktrees, so a run that stops anywhere before `land` leaves both refs where
they were. Every function takes the main checkout as an argument (the graph's state carries it), which is
what lets the tests run it all on throwaway repositories."""
import hashlib
import os
import re
import shutil
import subprocess
from pathlib import Path
from typing import Literal, cast

import yaml

from wf.tools.errors import ToolOutputError
from wf.types import CommitHash, GuestAddress, Rename, Result, SymbolName, ToolMessage

MAIN_BRANCH = "master"
BN6F_BRANCH = "recomp-fixes"
# linked from the main checkout into the recomp worktree (the first four are not in git; the tools read the
# BIOS from roms/, run build-tools/mgba_run and build with toolchain/); bn6f is linked to the run's bn6f worktree
SHARED = ("roms", "gbarecomp", "build-tools", "toolchain", "build-checkpoints", "build-vidsync", "build-abi")
COVERAGE = "tools/traces/coverage"      # the route profiles in it are git-ignored: entries cite them in reproduce lines
PICK_MIN_SIZE, PICK_MAX_SIZE = 16, 200
ROM_START, ROM_END = 0x08000000, 0x0A000000
ENTRY_STATUSES = ("probable", "hypothesis")          # what a static draft may claim: nothing has run yet
JUDGED_STATUSES = ("confirmed", "probable", "hypothesis")


class Pick(Result):
    name: SymbolName
    address: GuestAddress
    size: int
    hits: int          # the entry address's count in the beastsp route's profile


# ── git ────────────────────────────────────────────────────────────────

def git(cwd: Path, *arguments: str, check: bool = True, env: dict[str, str] | None = None) -> str:
    done = subprocess.run(["git", "-C", str(cwd), *arguments], capture_output=True, text=True, check=False,
                          env={**os.environ, **env} if env else None)
    if check and done.returncode != 0:
        raise ToolOutputError(f"git {' '.join(arguments[:2])} failed in {cwd}: {(done.stderr or done.stdout).strip()}")
    return done.stdout.strip()


def is_ancestor(cwd: Path, older: str, newer: str) -> bool:
    return subprocess.run(["git", "-C", str(cwd), "merge-base", "--is-ancestor", older, newer],
                          capture_output=True, check=False).returncode == 0


# ── picking ────────────────────────────────────────────────────────────

def read_hits(prof: Path) -> dict[int, int]:
    """{address: count} from a coverage profile ("ADDR COUNT" lines; # lines are comments)."""
    hits: dict[int, int] = {}
    for line in prof.read_text().splitlines():
        fields = line.split()
        if len(fields) == 2 and not line.startswith("#"):
            hits[int(fields[0], 16)] = int(fields[1])
    return hits


def elf_function_sizes(elf: Path) -> dict[int, int]:
    """{entry address (bit 0 clear): size in bytes} of the ELF's function symbols (arm-none-eabi-nm -S)."""
    done = subprocess.run(["arm-none-eabi-nm", "-S", str(elf)], capture_output=True, text=True, check=False)
    if done.returncode != 0:
        raise ToolOutputError(f"arm-none-eabi-nm failed on {elf}: {done.stderr.strip()}")
    sizes: dict[int, int] = {}
    for line in done.stdout.splitlines():
        fields = line.split()
        if len(fields) == 4 and fields[2] in ("t", "T"):
            sizes.setdefault(int(fields[0], 16) & ~1, int(fields[1], 16))
    return sizes


def read_symbols(tsv: Path) -> tuple[tuple[str, int, str], ...]:
    """(name, address, mode) of symbols/imported_symbols.tsv ("ADDR mode name" lines)."""
    rows: list[tuple[str, int, str]] = []
    for line in tsv.read_text().splitlines():
        fields = line.split("\t")
        if not line.startswith("#") and len(fields) == 3 and fields[2]:
            rows.append((fields[2], int(fields[0], 16) & ~1, fields[1]))
    return tuple(rows)


def pick_batch(*, prof: Path, symbols: Path, database: Path, sizes: dict[int, int], count: int,
               exclude: tuple[str, ...] = (), names: tuple[str, ...] = ()) -> tuple[Pick, ...]:
    """The batch: Thumb `sub_` placeholders in ROM, 16 to 200 bytes, that the route's profile counts at their
    entry and that have no symbols/db entry, most counted first (ties by address); EXCLUDE leaves some out.
    With NAMES, exactly these (in the order given; unknown names, and functions the route never enters, are
    an error: a batch of functions nothing ran is no batch). Deterministic for the same files."""
    hits = read_hits(prof)
    table = {name: (address, mode) for name, address, mode in read_symbols(symbols)}
    if names:
        missing = [name for name in names if name not in table]
        if missing:
            raise ToolOutputError(f"not symbols of bn6f.elf: {', '.join(missing)}")
        chosen = [(name, table[name][0]) for name in names]
    else:
        taken = {path.stem for path in database.glob("*.yaml")}
        chosen = sorted(((name, address) for name, (address, mode) in table.items()
                         if name.startswith("sub_") and mode == "thumb" and ROM_START <= address < ROM_END
                         and PICK_MIN_SIZE <= sizes.get(address, 0) <= PICK_MAX_SIZE
                         and hits.get(address, 0) > 0 and name not in taken and name not in exclude),
                        key=lambda item: (-hits[item[1]], item[1]))[:count]
    picks = tuple(Pick(name=SymbolName(name), address=GuestAddress(address), size=sizes.get(address, 0),
                       hits=hits.get(address, 0)) for name, address in chosen)
    if names:
        idle = [pick.name for pick in picks if pick.hits == 0]
        if idle:
            raise ToolOutputError(f"the route never enters: {', '.join(idle)}")
    return picks


def write_picks(path: Path, picks: tuple[Pick, ...]) -> None:
    rows = ["name\taddress\tsize\thits"] + [f"{pick.name}\t0x{pick.address:08X}\t{pick.size}\t{pick.hits}" for pick in picks]
    path.write_text("\n".join(rows) + "\n")


def read_picks(path: Path) -> tuple[Pick, ...]:
    rows = [line.split("\t") for line in path.read_text().splitlines()[1:] if line.strip()]
    return tuple(Pick(name=SymbolName(name), address=GuestAddress(int(address, 16)), size=int(size), hits=int(hits))
                 for name, address, size, hits in rows)


# ── the run's worktrees ────────────────────────────────────────────────

class Worktrees(Result):
    recomp: Path
    bn6f: Path
    branch: str
    master_start: CommitHash
    fixes_start: CommitHash


def worktree_paths(repo: Path, run_id: str) -> tuple[Path, Path]:
    base = repo / "build-wf-worktrees"
    return base / run_id, base / f"{run_id}-bn6f"


def branch_name(run_id: str) -> str:
    return f"discover/{run_id}"


def open_worktrees(repo: Path, run_id: str) -> Worktrees:
    """Both worktrees, on new branches discover/RUN_ID: bn6f's from recomp-fixes, recomp's from master, the
    recomp one with bn6f linked to the bn6f worktree and the rest of SHARED linked to the main checkout's.
    Made once: a run resumed after this step finds them (and their start hashes) as they were."""
    recomp, bn6f = worktree_paths(repo, run_id)
    branch = branch_name(run_id)
    live_bn6f = repo / "bn6f"
    branch_exists = subprocess.run(["git", "-C", str(repo), "rev-parse", "--verify", "-q", f"refs/heads/{branch}"],
                                   capture_output=True, check=False).returncode == 0
    if branch_exists:    # resumed: the start is where the branch was cut
        master_start = CommitHash(git(repo, "merge-base", MAIN_BRANCH, branch))
        fixes_start = CommitHash(git(live_bn6f, "merge-base", BN6F_BRANCH, branch))
    else:
        master_start = CommitHash(git(repo, "rev-parse", MAIN_BRANCH))
        fixes_start = CommitHash(git(live_bn6f, "rev-parse", BN6F_BRANCH))
    bn6f.parent.mkdir(parents=True, exist_ok=True)
    if not (bn6f / ".git").exists():
        git(live_bn6f, "worktree", "add", "-q", "-b", branch, str(bn6f), str(fixes_start))
    if not (recomp / ".git").exists():
        git(repo, "worktree", "add", "-q", "-b", branch, str(recomp), str(master_start))
    link_shared(repo, recomp, bn6f)
    return Worktrees(recomp=recomp, bn6f=bn6f, branch=branch, master_start=master_start, fixes_start=fixes_start)


def link_shared(repo: Path, recomp: Path, bn6f: Path) -> None:
    for name in SHARED:
        link = recomp / name
        if not link.is_symlink() and (repo / name).exists() and not link.exists():
            link.symlink_to(repo / name)
        elif link.is_dir() and not link.is_symlink() and not any(link.iterdir()) and (repo / name).exists():
            link.rmdir()
            link.symlink_to(repo / name)
    profiles = repo / COVERAGE
    if profiles.is_dir() and (recomp / COVERAGE).is_dir():
        for prof in profiles.glob("*.prof"):
            if not (recomp / COVERAGE / prof.name).exists():
                (recomp / COVERAGE / prof.name).symlink_to(prof)
    bn6f_link = recomp / "bn6f"
    if bn6f_link.is_dir() and not bn6f_link.is_symlink() and not any(bn6f_link.iterdir()):
        bn6f_link.rmdir()      # the empty submodule directory of a worktree
    if not bn6f_link.exists() and not bn6f_link.is_symlink():
        bn6f_link.symlink_to(bn6f)


def bn6f_toolchain(repo: Path) -> list[str]:
    tools = repo / "toolchain" / "bin"
    return [f"{name}={tools}/arm-none-eabi-{tool}"
            for name, tool in (("AS", "as"), ("LD", "ld"), ("OBJCOPY", "objcopy"), ("OBJDUMP", "objdump"))]


def build_bn6f(repo: Path, bn6f: Path, log: Path) -> None:
    """bn6f built in its worktree: the assets (compressed text, made with the gbagfx the main checkout built),
    then the ROM; `bn6f.gba: OK` (the ROM matches bn6f.sha1) or ToolOutputError. Build products are
    git-ignored there."""
    gbagfx = bn6f / "tools/gbagfx/gbagfx"
    if not gbagfx.exists() and (repo / "bn6f/tools/gbagfx/gbagfx").exists():
        gbagfx.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(repo / "bn6f/tools/gbagfx/gbagfx", gbagfx)
    jobs = f"-j{os.cpu_count()}"
    for target in (["assets"], []):
        done = subprocess.run(["make", "-C", str(bn6f), jobs, *bn6f_toolchain(repo), *target], capture_output=True,
                              text=True, check=False)
        with open(log, "a") as out:
            _ = out.write(f"$ make {' '.join(target)}\n{done.stdout}{done.stderr}\n")
        if done.returncode != 0:
            raise ToolOutputError(f"bn6f build failed (make {' '.join(target)}), see {log}")
    if "bn6f.gba: OK" not in done.stdout:
        raise ToolOutputError(f"bn6f built but its ROM did not say 'bn6f.gba: OK', see {log}")


def remove_worktrees(repo: Path, run_id: str) -> None:
    """The run's worktrees away (links first, so nothing follows them); the branches stay."""
    recomp, bn6f = worktree_paths(repo, run_id)
    for name in (*SHARED, "bn6f"):
        if (recomp / name).is_symlink():
            (recomp / name).unlink()
    for prof in (recomp / COVERAGE).glob("*.prof") if (recomp / COVERAGE).is_dir() else ():
        if prof.is_symlink():
            prof.unlink()
    if (recomp / ".git").exists():
        git(repo, "worktree", "remove", "--force", str(recomp), check=False)
    if (bn6f / ".git").exists():
        git(repo / "bn6f", "worktree", "remove", "--force", str(bn6f), check=False)
    git(repo, "worktree", "prune", check=False)
    git(repo / "bn6f", "worktree", "prune", check=False)


def snapshot_worktree(tree: Path, name: str) -> str:
    """A commit of everything in the worktree as it is now (new files included, the links and the bn6f
    pointer left out), made with a private index so no hook runs and nothing is staged; kept under
    refs/discover/NAME so it is not collected. `restore_worktree` puts the tree back to it."""
    index = tree.parent / f".{tree.name}-{name.replace('/', '_')}.index"
    env = {"GIT_INDEX_FILE": str(index)}
    git(tree, "read-tree", "HEAD", env=env)
    stage_changes(tree, env)
    written = git(tree, "write-tree", env=env)
    index.unlink(missing_ok=True)
    commit = git(tree, "commit-tree", written, "-p", "HEAD", "-m", f"discover snapshot {name}")
    git(tree, "update-ref", f"refs/discover/{name}", commit)
    return commit


def restore_worktree(tree: Path, snapshot: str, bn6f: Path) -> None:
    """The worktree as the snapshot had it: tracked files back to HEAD, new files removed, then the
    snapshot's files (a step that stopped half-way is run again from a clean start). `reset --hard` puts an
    empty directory where the link to the bn6f worktree was (the index has a gitlink there): the link is made again."""
    git(tree, "reset", "-q", "--hard", "HEAD")
    git(tree, "clean", "-fdq", *[f"--exclude=/{name}" for name in (*SHARED, "bn6f")])
    git(tree, "checkout", snapshot, "--", ".")
    git(tree, "reset", "-q")
    link = tree / "bn6f"
    if link.is_dir() and not link.is_symlink() and not any(link.iterdir()):
        link.rmdir()
    if not link.exists() and not link.is_symlink():
        link.symlink_to(bn6f)


def stage_changes(tree: Path, env: dict[str, str] | None = None) -> None:
    """`git add -A` of what changed in the worktree, except the links (SHARED and bn6f, which the index holds as
    a gitlink): named one by one, because git refuses a pathspec that names an ignored path."""
    done = subprocess.run(["git", "-C", str(tree), "status", "--porcelain", "-z", "--untracked-files=all",
                           "--ignore-submodules=all"],     # git 2.53 refuses a linked bn6f; it is left out below anyway
                          capture_output=True, text=True, check=True, env={**os.environ, **env} if env else None)
    paths = [entry[3:] for entry in done.stdout.split("\0") if len(entry) > 3]    # "XY path": not stripped
    mine = [path for path in paths if path.split("/")[0] not in (*SHARED, "bn6f")]
    for start in range(0, len(mine), 200):
        git(tree, "add", "-A", "--", *mine[start:start + 200], env=env)


# ── the entries ────────────────────────────────────────────────────────

class DraftedSymbol(Result):
    symbol: SymbolName        # the pick's placeholder name
    name: SymbolName          # the entry's name: the new name, or the placeholder's own
    file: str                 # the entry, relative to the recomp worktree
    status: str


def as_mapping(value: object) -> dict[str, object]:
    """VALUE as a mapping with string keys ({} when it is not a mapping)."""
    if not isinstance(value, dict):
        return {}
    return {str(key): item for key, item in cast(dict[object, object], value).items()}


def read_entry(path: Path) -> dict[str, object]:
    loaded = cast(object, yaml.safe_load(path.read_text()))
    if not isinstance(loaded, dict):
        raise ToolOutputError(f"{path}: not a YAML mapping")
    return as_mapping(cast(object, loaded))


def entry_address(entry: dict[str, object]) -> int | None:
    value = entry.get("address")
    try:
        return (int(value, 16) if isinstance(value, str) else int(str(value))) & ~1
    except ValueError:
        return None


def check_drafts(tree: Path, picks: tuple[Pick, ...], files: tuple[str, ...],
                 existing: set[str]) -> tuple[tuple[DraftedSymbol, ...], tuple[ToolMessage, ...]]:
    """The entries Claude listed against the picks: one file per pick (matched by the address in the entry),
    in symbols/db, named NAME.yaml after its `name`, status probable or hypothesis, and a new name that is not
    a symbol of bn6f.elf already (EXISTING). Returns what matched, and the problems."""
    problems: list[ToolMessage] = []
    by_address = {int(pick.address): pick for pick in picks}
    found: dict[str, DraftedSymbol] = {}
    for relative in files:
        path = tree / relative
        if relative != f"symbols/db/{Path(relative).name}" or not path.is_file():
            problems.append(ToolMessage(f"{relative}: not a file in symbols/db of the worktree"))
            continue
        entry = read_entry(path)
        pick = by_address.get(entry_address(entry) or -1)
        name = str(entry.get("name"))
        status = str(entry.get("status"))
        if pick is None:
            problems.append(ToolMessage(f"{relative}: its address is not one of the picks'"))
        elif pick.name in found:
            problems.append(ToolMessage(f"{relative}: a second entry for {pick.name} (the first: {found[pick.name].file})"))
        elif path.name != f"{name}.yaml":
            problems.append(ToolMessage(f"{relative}: the file is not NAME.yaml for its name {name}"))
        elif status not in ENTRY_STATUSES:
            problems.append(ToolMessage(f"{relative}: status {status}; a static draft is probable at most (nothing has run yet)"))
        elif name != pick.name and name in existing:
            problems.append(ToolMessage(f"{relative}: {name} is already a symbol of bn6f.elf"))
        else:
            found[pick.name] = DraftedSymbol(symbol=pick.name, name=SymbolName(name), file=relative, status=status)
    problems += [ToolMessage(f"{pick.name} (0x{pick.address:08X}): no entry listed") for pick in picks if pick.name not in found]
    return tuple(found[pick.name] for pick in picks if pick.name in found), tuple(problems)


def elf_names(elf: Path) -> set[str]:
    done = subprocess.run(["arm-none-eabi-nm", str(elf)], capture_output=True, text=True, check=False)
    return {line.split()[-1] for line in done.stdout.splitlines() if line.split()}


def pairs_of(drafted: tuple[DraftedSymbol, ...]) -> tuple[Rename, ...]:
    """The renames the entries ask for: a placeholder whose entry has another name."""
    return tuple(Rename(old=item.symbol, new=item.name) for item in drafted if item.name != item.symbol)


def write_pending_renames(path: Path, renames: tuple[Rename, ...]) -> Path:
    path.write_text("".join(f"{rename.old} {rename.new}\n" for rename in renames))
    return path


def runtime_problems(entry: dict[str, object]) -> list[str]:
    """What a judged entry's `runtime` evidence item lacks (the batch rule: method runtime, detail, refs,
    reproduce naming the exact ./wf intervene command, result)."""
    items = entry.get("evidence")
    evidence = [as_mapping(item) for item in cast(list[object], items)] if isinstance(items, list) else []
    runtime = [item for item in evidence if item.get("method") == "runtime"]
    if not runtime:
        return ["no evidence item with method runtime"]
    item = runtime[-1]
    lacking = [field for field in ("detail", "refs", "reproduce", "result") if not item.get(field)]
    out = [f"runtime evidence lacks {', '.join(lacking)}"] if lacking else []
    if "./wf intervene" not in str(item.get("reproduce", "")):
        out.append("runtime evidence: reproduce is not an exact ./wf intervene command")
    return out


class JudgedSymbol(Result):
    symbol: SymbolName                 # the pick's placeholder name
    verdict: Literal["confirmed", "probable", "hypothesis", "rename"]
    new_name: SymbolName | None = None   # rename: the name the runtime evidence supports (else: the draft's name)


def apply_judgement(tree: Path, drafted: tuple[DraftedSymbol, ...], judged: tuple[JudgedSymbol, ...],
                    existing: set[str]) -> tuple[tuple[DraftedSymbol, ...], tuple[ToolMessage, ...]]:
    """Check the judge's verdicts against the entries in the worktree and settle each entry's final name:
    the placeholder's own for a hypothesis (hypotheses get comments, not renames), the judge's new name for
    a rename, the draft's otherwise. An entry whose final name differs from its draft's file is moved and its
    `name` line set (renames from the judge are applied by the stages after). Returns the settled entries and
    the problems (none: every entry and verdict is consistent)."""
    problems: list[ToolMessage] = []
    by_symbol = {item.symbol: item for item in judged}
    for item in judged:
        if item.symbol not in {d.symbol for d in drafted}:
            problems.append(ToolMessage(f"{item.symbol}: not one of the picks"))
    settled: list[DraftedSymbol] = []
    taken: set[str] = set()
    for item in drafted:
        verdict = by_symbol.get(item.symbol)
        if verdict is None:
            problems.append(ToolMessage(f"{item.symbol}: no verdict"))
            continue
        if verdict.verdict not in (*JUDGED_STATUSES, "rename"):
            problems.append(ToolMessage(f"{item.symbol}: verdict {verdict.verdict} is not confirmed, probable, hypothesis or rename"))
            continue
        if verdict.verdict == "rename" and not verdict.new_name:
            problems.append(ToolMessage(f"{item.symbol}: verdict rename needs new_name"))
            continue
        final = (item.symbol if verdict.verdict == "hypothesis"
                 else verdict.new_name if verdict.new_name else item.name)
        source = tree / item.file
        target = tree / "symbols/db" / f"{final}.yaml"
        if not source.exists() and target.exists():
            source = target      # the judge moved the entry to its final name already
            item = item.model_copy(update={"file": f"symbols/db/{final}.yaml"})
        entry = read_entry(source)
        status = str(entry.get("status"))
        want = verdict.verdict
        if want == "rename":
            if status not in ("confirmed", "probable"):
                problems.append(ToolMessage(f"{item.symbol}: renamed, but the entry's status is {status}"))
        elif status != want:
            problems.append(ToolMessage(f"{item.symbol}: verdict {want}, entry status {status}"))
        for line in runtime_problems(entry):
            problems.append(ToolMessage(f"{item.symbol}: {line}"))
        if final != item.symbol and final in existing:
            problems.append(ToolMessage(f"{item.symbol}: {final} is already a symbol of bn6f.elf"))
        if str(final) in taken or (target.exists() and target != source):
            problems.append(ToolMessage(f"{item.symbol}: {final}.yaml exists already"))
        taken.add(str(final))
        settled.append(DraftedSymbol(symbol=item.symbol, name=SymbolName(final), file=f"symbols/db/{final}.yaml",
                                     status=str(entry.get("status"))))
    if problems:
        return tuple(settled), tuple(problems)
    for old, new in zip(drafted, settled):
        if old.file != new.file and (tree / old.file).exists():
            move_entry(tree, old.file, new.file, old.symbol, new.name)
    return tuple(settled), ()


def move_entry(tree: Path, source: str, target: str, placeholder: SymbolName, name: SymbolName) -> None:
    """The entry under another file name, its `name:` line set; for a placeholder it is back to, its
    previous_names no longer list it (the rename tool adds the old name when it renames)."""
    entry = read_entry(tree / source)
    entry["name"] = str(name)
    previous = entry.get("previous_names")
    if name == placeholder and isinstance(previous, list):
        entry["previous_names"] = [item for item in previous if item != placeholder]  # pyright: ignore[reportUnknownVariableType]
    with open(tree / target, "w") as out:     # as tools/rename_symbol.py writes an entry
        yaml.safe_dump(entry, out, sort_keys=False, allow_unicode=True, width=100)
    (tree / source).unlink()


# ── the stages in the worktrees ────────────────────────────────────────

def run_tool(tree: Path, command: list[str], log: Path, repo: Path | None = None) -> subprocess.CompletedProcess[str]:
    """A tool of the worktree (cwd the worktree; its own ROOT is the worktree), output appended to LOG."""
    bin_dir = (repo or tree) / "toolchain" / "bin"
    done = subprocess.run(command, cwd=tree, capture_output=True, text=True, check=False,
                          env={**os.environ, "PATH": f"{bin_dir}:{os.environ['PATH']}"})
    with open(log, "a") as out:
        _ = out.write(f"$ {' '.join(command)}\n{done.stdout}{done.stderr}\n")
    return done


def check_symdb(tree: Path, repo: Path, log: Path, pending: Path | None) -> tuple[ToolMessage, ...]:
    """The problems `tools/symdb.py check` finds in the worktree (with PENDING: renames bn6f has not had yet)."""
    command = ["python3", "tools/symdb.py", "check", *(["--pending-renames", str(pending)] if pending else [])]
    done = run_tool(tree, command, log, repo)
    problems = [line for line in done.stdout.splitlines() if ": " in line and not line.endswith(" problems")]
    if done.returncode != 0 and not problems:
        raise ToolOutputError(f"symdb.py check failed without naming a problem, see {log}")
    return tuple(ToolMessage(line) for line in problems)


_BN6F_COMMIT = re.compile(r"bn6f commit ([0-9a-f]{7,40})")


class Bn6fStage(Result):
    commit: CommitHash
    comments: CommitHash | None
    renamed: CommitHash | None


def stage_bn6f(tree: Path, bn6f: Path, repo: Path, run_id: str, renames: tuple[Rename, ...], start: CommitHash,
               log: Path) -> Bn6fStage:
    """In the bn6f worktree (back at its start first, so a stage run again begins clean): the renames
    (tools/rename_symbol.py: rebuilds, commits), then the symdb comments (tools/symdoc.py: after the renames,
    so the renamed definitions get theirs too; rebuilds, commits), then one more build that must say
    `bn6f.gba: OK`. Each tool commits on the discover branch."""
    git(bn6f, "reset", "-q", "--hard", start)
    git(bn6f, "clean", "-fdq")
    # The build outputs are ignored files that the reset leaves alone: after a stopped stage bn6f.elf still
    # has the renamed symbols, and rename_symbol.py, which reads it, finds no placeholder to rename. Built
    # again here, the ELF matches the sources at START.
    rebuilt = subprocess.run(["make", "-C", str(bn6f), f"-j{os.cpu_count()}", *bn6f_toolchain(repo)],
                             capture_output=True, text=True, check=False)
    with open(log, "a") as out:
        _ = out.write(f"$ make (at the start)\n{rebuilt.stdout}{rebuilt.stderr}\n")
    if rebuilt.returncode != 0 or "bn6f.gba: OK" not in rebuilt.stdout:
        raise ToolOutputError(f"bn6f does not build to an identical ROM at its start {start}, see {log}")
    renamed = None
    if renames:
        pairs = [name for rename in renames for name in (rename.old, rename.new)]
        done = run_tool(tree, ["python3", "tools/rename_symbol.py", *pairs, "--no-regen", "--no-snapshot-links",
                               "--run", run_id], log, repo)
        found = _BN6F_COMMIT.search(done.stdout)
        if done.returncode != 0 or found is None:
            raise ToolOutputError(f"rename_symbol.py failed, see {log}")
        renamed = CommitHash(found[1])
    comments = run_tool(tree, ["python3", "tools/symdoc.py", "--commit"], log, repo)
    if comments.returncode != 0:
        raise ToolOutputError(f"symdoc.py failed, see {log}")
    commented = _BN6F_COMMIT.search(comments.stdout)
    built = subprocess.run(["make", "-C", str(bn6f), f"-j{os.cpu_count()}", *bn6f_toolchain(repo)], capture_output=True,
                           text=True, check=False)
    with open(log, "a") as out:
        _ = out.write(f"$ make (final check)\n{built.stdout}{built.stderr}\n")
    if built.returncode != 0 or "bn6f.gba: OK" not in built.stdout:
        raise ToolOutputError(f"bn6f does not build to an identical ROM after the stage, see {log}")
    if git(bn6f, "status", "--porcelain"):
        raise ToolOutputError(f"bn6f worktree has uncommitted changes after the stage: {git(bn6f, 'status', '--short')}")
    return Bn6fStage(commit=CommitHash(git(bn6f, "rev-parse", "HEAD")),
                     comments=CommitHash(commented[1]) if commented else None, renamed=renamed)


def sha1_of(path: Path) -> str:
    return hashlib.sha1(path.read_bytes()).hexdigest()


def generated_message(run_id: str, drafted: tuple[DraftedSymbol, ...], bn6f_commit: str) -> str:
    named = [item for item in drafted if item.name != item.symbol]
    lines = [f"Discovery batch {run_id}: {len(drafted)} functions examined, {len(named)} named", "",
             f"bn6f {bn6f_commit[:10]} (symdb comments and renames; bn6f.gba: OK).", ""]
    lines += [f"- {item.symbol} -> {item.name} ({item.status})" if item.name != item.symbol
              else f"- {item.symbol} kept ({item.status})" for item in drafted]
    return "\n".join(lines) + "\n"


def commit_recomp(tree: Path, message: str, bn6f_commit: str, log: Path) -> CommitHash:
    """The recomp branch's commit: everything the stages changed in the worktree (the links and bn6f's
    working directory aside), the bn6f pointer at BN6F_COMMIT; the commit gate (the repo's pre-commit hook) runs.
    A gate failure is a ToolOutputError carrying its output."""
    git(tree, "update-index", "--add", "--cacheinfo", f"160000,{bn6f_commit},bn6f")
    stage_changes(tree)
    git(tree, "update-index", "--add", "--cacheinfo", f"160000,{bn6f_commit},bn6f")
    message_file = log.parent / "commit-message.txt"
    message_file.write_text(message)
    done = subprocess.run(["git", "-C", str(tree), "commit", "-q", "-F", str(message_file)], capture_output=True,
                          text=True, check=False)
    with open(log, "a") as out:
        _ = out.write(f"$ git commit\n{done.stdout}{done.stderr}\n")
    if done.returncode != 0:
        raise ToolOutputError(f"the recomp commit was refused (the commit gate?), see {log}:\n"
                              f"{(done.stdout + done.stderr)[-1500:]}")
    return CommitHash(git(tree, "rev-parse", "HEAD"))


# ── landing ────────────────────────────────────────────────────────────

class LandRefused(ToolOutputError):
    """master or recomp-fixes is not where the run started: nothing was changed."""


class Landed(Result):
    bn6f: CommitHash
    master: CommitHash
    moved: tuple[str, ...]        # the refs this call moved (empty: both were there already)


def _where(repo: Path, ref: str, target: str) -> str:
    tip = git(repo, "rev-parse", ref)
    if tip == target:
        return "at"
    if is_ancestor(repo, target, tip):
        return "ahead"          # landed already, and work has come on top
    if is_ancestor(repo, tip, target):
        return "behind"
    return "diverged"


def land(repo: Path, run_id: str) -> Landed:
    """Fast-forward bn6f's recomp-fixes to the run's bn6f branch, then master to its recomp branch (the main
    checkout has master checked out: git merge --ff-only, and bn6f's checkout is brought up to date with it).
    A ref already at the branch, or past it, is skipped, so running it again after a stop finishes the job;
    a ref that moved on without the branch is a LandRefused, before anything is changed: this step never
    merges or rebases."""
    branch = branch_name(run_id)
    live = repo / "bn6f"
    target_bn6f = git(live, "rev-parse", f"refs/heads/{branch}")
    target_master = git(repo, "rev-parse", f"refs/heads/{branch}")
    head = git(repo, "symbolic-ref", "--short", "-q", "HEAD", check=False)
    bn6f_head = git(live, "symbolic-ref", "--short", "-q", "HEAD", check=False)
    where_bn6f = _where(live, f"refs/heads/{BN6F_BRANCH}", target_bn6f)
    where_master = _where(repo, f"refs/heads/{MAIN_BRANCH}", target_master)
    refused = [f"{ref} is not an ancestor of {branch}: it moved since the run started"
               for ref, where in ((f"bn6f {BN6F_BRANCH}", where_bn6f), (f"master", where_master)) if where == "diverged"]
    if where_master != "at" and head != MAIN_BRANCH:
        refused.append(f"the main checkout has {head or 'no branch'} checked out, not {MAIN_BRANCH}")
    if where_bn6f != "at" and bn6f_head != BN6F_BRANCH:
        refused.append(f"bn6f's checkout has {bn6f_head or 'no branch'} checked out, not {BN6F_BRANCH}")
    if refused:
        raise LandRefused("; ".join(refused) + f". Nothing was changed. Branches {branch} are kept in both repositories; "
                          "rebase or merge by hand, then `./wf retry " + run_id + "` lands it.")
    moved: list[str] = []
    if where_bn6f == "behind":
        git(live, "merge", "--ff-only", "-q", target_bn6f)
        moved.append(f"bn6f {BN6F_BRANCH}")
    if where_master == "behind":
        git(repo, "merge", "--ff-only", "-q", target_master)
        moved.append(MAIN_BRANCH)
    return Landed(bn6f=CommitHash(target_bn6f), master=CommitHash(target_master), moved=tuple(moved))


def refresh_main(repo: Path, log: Path) -> None:
    """bn6f rebuilt in the main checkout (its ELF carries the new names) and the captured calls of renamed
    functions linked under them (tools/snapshot_names.py)."""
    live = repo / "bn6f"
    built = subprocess.run(["make", "-C", str(live), f"-j{os.cpu_count()}", *bn6f_toolchain(repo)], capture_output=True,
                           text=True, check=False)
    links = subprocess.run(["python3", "tools/snapshot_names.py", "--quiet"], cwd=repo, capture_output=True, text=True,
                           check=False)
    with open(log, "a") as out:
        _ = out.write(f"$ make (bn6f, main checkout)\n{built.stdout}{built.stderr}\n"
                      f"$ tools/snapshot_names.py\n{links.stdout}{links.stderr}\n")
    if built.returncode != 0 or "bn6f.gba: OK" not in built.stdout:
        raise ToolOutputError(f"landed, but bn6f in the main checkout did not rebuild to an identical ROM, see {log}")


def after_landing(repo: Path, run_id: str, log: Path) -> None:
    """What the main checkout needs once master has moved: `refresh_main`, then the run's worktrees and its
    branches (merged now: `branch -d` refuses one that is not) removed."""
    refresh_main(repo, log)
    remove_worktrees(repo, run_id)
    branch = branch_name(run_id)
    git(repo / "bn6f", "branch", "-d", branch, check=False)
    git(repo, "branch", "-d", branch, check=False)
    for ref in git(repo, "for-each-ref", "--format=%(refname)", f"refs/discover/{run_id}").splitlines():
        git(repo, "update-ref", "-d", ref)


# ── the intervention results ───────────────────────────────────────────

class Trial(Result):
    symbol: SymbolName
    address: GuestAddress
    route: str | None
    intervention: str                 # null | skip | return:0 | return:1
    deterministic: bool | None
    hung: bool
    first_frame: int | None
    differing: str                    # "anchor@first_frame xN frames, ..." ("-": nothing changed)
    screenshots: tuple[str, ...]      # the compare images (baseline | patched | difference), PNG
    note: str = ""


def reproduce_command(address: int, intervention: str, route: str, frames: int) -> str:
    """The exact ./wf intervene command of a trial (by address: a name changes when the symbol is renamed)."""
    return f"./wf intervene --function 0x{address:08X} --intervention {intervention} --route {route} --frames {frames}"


def read_routes(path: Path) -> dict[int, tuple[str | None, str]]:
    """{address: (route or None, note)} from `wf intervene-routes` output (ADDRESS, ROUTE or -, SEGMENT, NOTE)."""
    routes: dict[int, tuple[str | None, str]] = {}
    if path.exists():
        for line in path.read_text().splitlines():
            fields = line.split("\t")
            if len(fields) >= 2 and fields[0]:
                routes[int(fields[0], 16) & ~1] = (None if fields[1] == "-" else fields[1], fields[3] if len(fields) > 3 else "")
    return routes


def read_trials(intervene_dir: Path, picks: tuple[Pick, ...]) -> tuple[Trial, ...]:
    """Every trial's result.json under the pilot's run directory, as one row, picks in order, null first."""
    from wf.tools.intervene import RunRecord          # noqa: PLC0415
    by_address = {int(pick.address): pick for pick in picks}
    order = {"null": 0, "skip": 1, "return:0": 2, "return:1": 3}
    found: list[Trial] = []
    for path in sorted(intervene_dir.glob("*/result.json")):
        record = RunRecord.model_validate_json(path.read_text())
        pick = by_address.get(int(record.address) & ~1)
        if pick is None:
            continue
        diffs = [item for item in record.anchor_diffs if item.differing_frames]
        shots = tuple(str(png) for png in sorted((path.parent / "patched" / "shots").glob("compare_*.png")))
        notes = [str(note) for note in record.notes if "hung" in str(note) or "never executes" in str(note)]
        found.append(Trial(symbol=pick.name, address=pick.address, route=str(record.route),
                           intervention=record.intervention, deterministic=record.deterministic, hung=record.hung,
                           first_frame=record.first_frame_executed,
                           differing=", ".join(f"{item.name}@{item.first_frame} x{item.differing_frames}"
                                               for item in diffs) or "-",
                           screenshots=shots, note="; ".join(notes)))
    names = [pick.name for pick in picks]
    found.sort(key=lambda trial: (names.index(trial.symbol), order.get(trial.intervention, 9)))
    return tuple(found)


def results_table(picks: tuple[Pick, ...], trials: tuple[Trial, ...], routes: dict[int, tuple[str | None, str]],
                  frames: int) -> str:
    """The judge's table: per pick its route, whether the null run was deterministic, and each intervention's
    anchor differences, hang and screenshots, with the exact reproduce commands."""
    lines: list[str] = []
    for pick in picks:
        route, why = routes.get(int(pick.address), (None, "not run"))
        mine = [trial for trial in trials if trial.symbol == pick.name]
        lines.append(f"{pick.name} 0x{pick.address:08X} ({pick.hits} hits): route {route or '-'}"
                     + (f" ({why})" if route is None else ""))
        if route is None:
            lines.append("    no trial: the entry stays probable unless the assembly says otherwise")
            continue
        null = next((trial for trial in mine if trial.intervention == "null"), None)
        lines.append(f"    first executed at game frame {mine[0].first_frame if mine else '-'}; "
                     f"null control {'deterministic' if null is not None and null.deterministic else 'NOT deterministic or missing'}")
        for trial in mine:
            if trial.intervention == "null":
                continue
            hung = " HUNG" if trial.hung else ""
            lines.append(f"    {trial.intervention:9s} {trial.differing}{hung}")
            lines += [f"        screenshot {shot}" for shot in trial.screenshots[:1]]
            if len(trial.screenshots) > 1:
                lines.append(f"        ({len(trial.screenshots) - 1} later frames in the same directory)")
        for kind in ("skip", "return:0", "return:1"):
            lines.append(f"    reproduce: {reproduce_command(int(pick.address), kind, route, frames)}")
    return "\n".join(lines)
