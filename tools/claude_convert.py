#!/usr/bin/env python3
"""Claude-only conversion of lifted functions to readable typed C (plan step 1 of
docs/reviews/2026-12-07-project-assessment.md). It replaces the outside-model drivers (tools/wf farm and
convert, tools/llm.py): the model is the Claude Code CLI (`claude -p`, no tools, one text reply), the
prompts, the acceptance test and the installed form are tools/convert/farm.py's, unchanged.

  tools/claude_convert.py run --source ow_player.s --install     one batch, end to end
  tools/claude_convert.py run NAME... [--models haiku,sonnet] [-j 4] [--max-bytes 400] [--limit 30]
  tools/claude_convert.py pick --source ow_player.s              list the candidates, no model call
  tools/claude_convert.py install [NAME...]                      install the passed functions (all of them)
  tools/claude_convert.py uninstall NAME...                      take functions out again (a failed route)
  tools/claude_convert.py report                                 tokens, by model and size band; failures
  tools/claude_convert.py batch [--retype N] [--idiomatic N] [--new N] [--stock N] [--names NAME...] [--batches K]
                                 one whole batch: convert, install, gate, suite on the spare, bisect, commit,
                                 log row (tools/claude_batch.py has the steps; PROCESS.md §4 the options)

Retype mode (plan step 3: executed register-form bodies into typed C with a thin adapter): `pick --retype`,
`run --retype [--source FILE.s] [--limit N] [--install]`, `finish`. Candidates are readable overrides that
tools/abi/lint.py calls kind "next" (register bodies), that a route executes, whose part is the only function of
its laid-out file part, up to --max-bytes, with captured calls and no extra entries; the rows of
tools/abi/retype_queue.tsv come first, then bn6f source order. The model and the test are the same (the lifted
function and the assembly are converted; --show-existing adds the register body as context). `install` replaces the
function's whole part (its body and its static helpers) in its laid-out file, keeps the old part in
build-claude-convert/NAME/old_part.c, and `uninstall` puts it back; `finish` takes the installed functions out of
the retype queue and writes the lint baseline down (the gate lets it only go down).

Idiomatic mode (north star level 1: typed parts that fail tools/north_star.py idiomatic() are rewritten): `pick
--idiomatic [--reasons]`, `run --idiomatic [--limit N] [--install]`, `install|uninstall --idiomatic NAME...`,
`batch --idiomatic N`. Candidates are typed parts (one `Next` function) that fail idiomatic(), that a route executes,
with captured calls, up to --max-bytes; register-names-only first, then offsets-only, then the rest, smallest first.
The prompt is the installed part plus the places that fail, the symbols/db summaries, and the o<Struct>_<Field> names
that have the bare offsets' values. A rewrite passes only if farm.test passes AND north_star.idiomatic_text() accepts
the code as it would be installed (the repair round gets the places left). Results are in
build-claude-convert/_idiomatic/NAME (apart from a conversion's own results, and out of the stock of new conversions);
install replaces the typed part and keeps the old one in _idiomatic/NAME/old_part.c, uninstall restores it.

Candidates: lifted functions that a route executes (build/intervene/exec-maps-spare), or that have synthetic
calls (tools/synth_calls.py: the original run in the emulator on states made from real ones), that are not readable
yet, have calls in build-snapshots, and are at most --max-bytes long; --source picks one bn6f
assembly file (`ow_player.s`) and --subsystem-prefix names a prefix of the function name.

--models is a ladder of tools/models.py rungs (haiku, sonnet, codex:MODEL:EFFORT, opencode:MODEL). Per function, with the
rungs tried in order (the first that passes ends it): the farm's first prompt, the
reply's code through farm.test (captured calls, random inputs, register and leftover checks), one repair
round with farm.REPAIR when it fails. Files: build-claude-convert/NAME/{prompt.txt, MODEL.attemptN.c,
MODEL.reportN.txt, usage.jsonl, result.json} (ignored build output). `install` assembles the passed
functions into the inbox file cport/src/game/inbox_claude.c, lays them out into the files of their bn6f
sources (tools/layout.py), and deletes the inbox. The static sweeps (tools/gate.py, tools/abi/preserves.py,
tools/abi/leftovers.py) and the route suite run afterwards, as for any commit.

Tests use cport/build-wf-host/difftest (CLAUDE_CONVERT_DIFFTEST overrides; build-host's is stale).
"""
from __future__ import annotations

import argparse
import concurrent.futures as futures
import dataclasses
import functools
import json
import os
import re
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "verify"))  # coverage.py
sys.path.insert(0, str(ROOT / "tools" / "convert"))
sys.path.insert(0, str(ROOT / "tools" / "verify"))   # coverage.py lives there (or in tools/)
try:   # farm.py imports tools/llm.py without using it, and the outside-model driver is archived
    import llm  # noqa: E402,F401
except ImportError:
    import types
    sys.modules["llm"] = types.ModuleType("llm")
import cformat  # noqa: E402
import farm  # noqa: E402  # tools/convert/farm.py: prompts, test(), finished()
import funcindex  # noqa: E402
import layout  # noqa: E402  # tools/layout.py
import models as backends  # noqa: E402  # tools/models.py: the backends (claude, codex)

CLAUDE = os.environ.get("CLAUDE_BIN", str(Path.home() / ".local/bin/claude"))
# results; CLAUDE_CONVERT_OUT puts a trial (a ladder pilot) elsewhere, out of the batch loop's stock
OUT = Path(os.environ.get("CLAUDE_CONVERT_OUT") or ROOT / "build-claude-convert")
SNAPSHOTS = ROOT / "build-snapshots"
MAPS = ROOT / "build" / "intervene" / "exec-maps-spare"
if not MAPS.is_dir() and ROOT.parent.name == "build-wf-worktrees":
    MAPS = ROOT.parent.parent / "build" / "intervene" / "exec-maps-spare"       # a work tree uses the main checkout's maps
GAME = ROOT / "cport" / "src" / "game"
INBOX = "inbox_claude.c"
DEFAULT_MODELS = ("haiku", "sonnet")
# laid-out files nothing is installed into (another step is working in them): CLAUDE_CONVERT_BLOCKED=a.c,b.c
BLOCKED_FILES = set(filter(None, os.environ.get("CLAUDE_CONVERT_BLOCKED", "").split(",")))
CALL_TIMEOUT = 900
BANDS = ((0, 32, "<=32 B"), (33, 100, "33-100 B"), (101, 200, "101-200 B"), (201, 10**9, ">200 B"))

farm.DIFFTEST = os.path.abspath(os.environ.get("CLAUDE_CONVERT_DIFFTEST", ROOT / "cport/build-wf-host/difftest"))


# ── the lookups, indexed once (farm.find_lifted and find_asm read every file on each call) ────────────────

_LIFTED: dict[str, tuple[str, int]] = {}
_ASM_LABELS: dict[str, tuple[str, int]] = {}
_ASM_TEXT: dict[str, str] = {}


def index_sources() -> None:
    """Fill the lifted-C and assembly indexes and make farm use them."""
    header = re.compile(r"^/\* (\w+): ([0-9A-F]{8})-", re.M)
    for path in sorted((ROOT / "cport" / "src" / "lifted").glob("*.c")):
        text = path.read_text(errors="replace")
        for m in header.finditer(text):
            end = text.find("#undef LOAD", m.start())
            _LIFTED.setdefault(m[1], (text[m.start(): end + len("#undef LOAD")], int(m[2], 16)))
    label = re.compile(r"^(\w+)::?\s*(?://.*)?$", re.M)
    # bn6f/asm first; then the rest of bn6f (maps/*/loader.s, data/dat*.s, data.s hold executed functions too),
    # keyed by relative path because many of those files share a name
    others = [p for p in sorted((ROOT / "bn6f").rglob("*.s"))
              if p.parent != ROOT / "bn6f" / "asm" and "build" not in p.relative_to(ROOT / "bn6f").parts]
    for path in sorted((ROOT / "bn6f" / "asm").glob("*.s")) + others:
        key = str(path.relative_to(ROOT / "bn6f"))
        text = path.read_text(errors="replace")
        _ASM_TEXT[key] = text
        for m in label.finditer(text):
            _ASM_LABELS.setdefault(m[1], (key, m.start()))

    def find_lifted(name: str) -> tuple[str | None, int | None]:
        found = _LIFTED.get(name)
        return found if found else (None, None)

    def find_asm(name: str) -> str | None:
        found = _ASM_LABELS.get(name)
        if not found:
            return None
        text = _ASM_TEXT[found[0]][found[1]:]
        end = re.search(rf"^\s*(?:thumb|arm)_func_end {re.escape(name)}\b.*$", text, re.M)
        return text[: end.end() if end else 3000].strip()

    farm.find_lifted, farm.find_asm = find_lifted, find_asm


@functools.cache
def synthetic() -> frozenset[str]:
    """The functions no route runs whose calls in build-snapshots are synthetic (tools/synth_calls.py install names
    them snap_synth_N.bin and never mixes them with captured ones)."""
    return frozenset(p.parent.name for p in SNAPSHOTS.glob("*/snap_synth_0.bin"))


def too_long(name: str, unit: Any, max_bytes: int) -> bool:
    """Is the function's code longer than MAX_BYTES? A unit's span runs to the next function, over any data in between
    (28 of the 38 units "over 400 bytes" on 2026-12-22 were 6 to 34 instructions in front of a table), so past the
    limit the instructions decide."""
    if unit.hi - unit.lo <= max_bytes:
        return False
    lifted, _ = farm.find_lifted(name)
    return lifted is None or 2 * len(re.findall(r"/\* [0-9A-F]{8}: ", lifted)) > max_bytes


# ── candidates ────────────────────────────────────────────────────────────────────────────────────────────

@dataclasses.dataclass(frozen=True)
class Candidate:
    name: str
    size: int          # bytes of the lifted function
    source: str        # bn6f assembly file
    address: int


@functools.cache
def register_parts() -> dict[str, tuple[str, layout.Part]]:
    """Function -> (laid-out file, part) for every register-form body (lint kind "next", not static) that has
    a part to itself of a laid-out file; the files of whole subsystems (no part lines) are left out."""
    import subprocess as sp
    out = sp.run([sys.executable, str(ROOT / "tools" / "abi" / "lint.py"), "--quiet"], capture_output=True, text=True,
                 timeout=900).stdout
    report = json.loads(out)["files"]
    next_kind = {fn["name"] for fns in report.values() for fn in fns if fn["kind"] == "next" and not fn.get("static")}
    found: dict[str, tuple[str, layout.Part]] = {}
    for file, text in layout.read_game(game_dir=str(GAME)).items():
        if not layout.PART.search(text):
            continue
        for part in layout.parts_of(file, text)[1]:
            # alone, or with the other entry points of its own unit (SetScreenFade and loc_8006274)
            if part.owner in next_kind and (part.functions == (part.owner,) or part.owner in part.functions
                                            and set(part.functions) - {part.owner} <= set(extra_entries(part.owner))):
                found[part.owner] = (file, part)
    return found


def whole_file_body(name: str) -> tuple[str, str]:
    """(file, text) of the register body NAME where register_parts() has no part for it alone (a file of a whole
    subsystem, a part with several functions): the comments right above it and the function."""
    sys.path.insert(0, str(ROOT / "tools" / "abi"))
    import lint
    head = re.compile(rf"^(?:IWRAM_\w+\s+)?Next\s+{name}\s*\(\s*void\s*\)\s*\{{", re.M)
    for file, text in layout.read_game(game_dir=str(GAME)).items():
        if not (m := head.search(text)):
            continue
        end = next(f.body[1] for f in lint.scan_file(file, text) if f.name == name) + 1
        start = m.start()
        while (above := text[:start].rstrip()).endswith("*/") and text[len(above):start].count("\n") == 1:
            start = above.rindex("/*")
        return file, text[start:end]
    raise LookupError(f"{name}: no register body in cport/src/game")


def queue_order() -> list[str]:
    """The functions of tools/abi/retype_queue.tsv, in the file's order."""
    path = ROOT / "tools" / "abi" / "retype_queue.tsv"
    lines = [l for l in path.read_text().splitlines() if l and not l.startswith("#")][1:]
    return [l.split("\t")[0] for l in lines]


def unlock_key(name: str, counts: dict[str, tuple[int, float]]) -> tuple[int, float]:
    """Sort key (ascending) that puts the functions whose conversion unlocks the most callers first: the parts that
    lose their last GUEST_CALL (north_star.unlock_counts()), then the share of the parts that lose one of several."""
    last, share = counts.get(name, (0, 0.0))
    return (-last, -share)


def candidates(source: str | None = None, prefix: str | None = None, max_bytes: int = 400,
               retype: bool = False, order: str = "unlock") -> list[Candidate]:
    """Executed (by the routes' execution maps) or with synthetic calls (synthetic()), not readable, with calls to
    test on, at most MAX_BYTES long; the executed ones first.
    With RETYPE: the executed register-form bodies instead (queue rows first, then bn6f source order)."""
    import coverage
    parts = register_parts() if retype else {}
    units = funcindex.lifted_units(funcindex.LIFTED_DIR)
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    find = funcindex.unit_finder(funcindex.unit_ranges(funcindex.LIFTED_DIR))
    pcs = set().union(*coverage.load_maps(str(MAPS)).values())
    executed = {find(pc) for pc in pcs} - {None}
    have_snapshots = set(os.listdir(SNAPSHOTS))
    if not retype:
        import north_star
        readable |= set(north_star.internal_typed())   # typed inside their subsystem's file: nothing to convert
    out = []
    for name in executed | (synthetic() & set(units)):
        unit = units[name]
        src = (unit.asm or "?").split(":")[0]
        if (name in readable) != retype or name not in have_snapshots or too_long(name, unit, max_bytes):
            continue
        if retype and name not in parts:
            continue
        if retype and parts[name][0] in BLOCKED_FILES:
            continue
        if not retype and BLOCKED_FILES and layout.where([name]).get(name) in BLOCKED_FILES:
            continue
        if (source and src != source) or (prefix and not name.startswith(prefix)):
            continue
        out.append(Candidate(name, unit.hi - unit.lo, src, unit.lo))
    if retype:
        queued = {n: i for i, n in enumerate(queue_order())}
        return sorted(out, key=lambda c: (c.name not in queued, queued.get(c.name, 0), c.source, c.address))
    if order == "unlock":
        import north_star
        counts = north_star.unlock_counts()
        return sorted(out, key=lambda c: (c.name not in executed, unlock_key(c.name, counts), c.address))
    return sorted(out, key=lambda c: (c.name not in executed, c.address))


@functools.cache
def typed_file_parts() -> dict[str, tuple[str, layout.Part]]:
    """Function -> (laid-out file, part) for every part of a laid-out file that holds one function: its `Next` alone, or with the
    other entry points of its own unit (SetScreenFade and loc_8006274). check() tests every entry."""
    found: dict[str, tuple[str, layout.Part]] = {}
    for file, text in layout.read_game(game_dir=str(GAME)).items():
        if not layout.PART.search(text):
            continue
        for part in layout.parts_of(file, text)[1]:
            if part.functions == (part.owner,) or part.owner in part.functions \
                    and set(part.functions) - {part.owner} <= set(extra_entries(part.owner)):
                found[part.owner] = (file, part)
    return found


def idiomatic_candidates(source: str | None = None, prefix: str | None = None, max_bytes: int = 400,
                         order: str = "unlock") -> list[Candidate]:
    """Typed parts that fail north_star.idiomatic() and that a route executes (execution maps), with captured calls,
    at most MAX_BYTES long, and the only function of their part. Order: those that fail on register names only,
    then on bare offsets only, then the rest; smallest first (lifted bytes), then bn6f order. ORDER "unlock":
    a rewrite that ends at level 1 on its own (the part calls nothing through a wrapper) comes first, then the
    part's unlock count (the callers that lose their last GUEST_CALL wrapper), then the order above."""
    import coverage
    import north_star
    parts = typed_file_parts()
    units = funcindex.lifted_units(funcindex.LIFTED_DIR)
    find = funcindex.unit_finder(funcindex.unit_ranges(funcindex.LIFTED_DIR))
    pcs = set().union(*coverage.load_maps(str(MAPS)).values())
    executed = {find(pc) for pc in pcs} - {None}
    have_snapshots = set(os.listdir(SNAPSHOTS))
    rank: dict[str, int] = {}
    out = []
    blocked_ptr: dict[str, list[str]] = {}
    for name in executed:
        unit = units[name]
        src = (unit.asm or "?").split(":")[0]
        if name not in parts or name not in have_snapshots or too_long(name, unit, max_bytes) or parts[name][0] in BLOCKED_FILES:
            continue
        fails = north_star.part_failures(name)
        if not fails:
            continue
        if (source and src != source) or (prefix and not name.startswith(prefix)):
            continue
        if fields := north_star.ptr_field_blockers(name):      # only G() through still-u32 pointer fields left: no point
            blocked_ptr[name] = fields
            continue
        if not os.environ.get("IDIOM_ALL") and (north_star.untyped_callees(name) or north_star.guest_state(name)):
            continue        # a passing rewrite would stay at level 2 (a callee blocks it): no model call (2026-12-19)
        rank[name] = {("register-named value",): 0, ("bare numeric offset in LD/ST",): 1}.get(tuple(fails), 2)
        out.append(Candidate(name, unit.hi - unit.lo, src, unit.lo))
    north_star.note_ptr_blocked(blocked_ptr, set(blocked_ptr) | {c.name for c in out})
    if order == "unlock":
        counts = north_star.unlock_counts()
        return sorted(out, key=lambda c: (bool(north_star.untyped_callees(c.name)), unlock_key(c.name, counts),
                                          rank[c.name], c.size, c.source, c.address))
    return sorted(out, key=lambda c: (rank[c.name], c.size, c.source, c.address))


# ── the model: tools/models.py (a rung: haiku, sonnet, codex:MODEL:EFFORT or opencode:MODEL) ───────────────────────────

Reply = backends.Reply


def ask(model: str, system: str, prompt: str | list[str]) -> Reply:
    """One text reply from the rung MODEL (tools/models.py: `claude -p` or `codex exec`, no tools, no settings, no
    session kept); the usage of the call (input, cache writes and reads, output tokens, cost) comes with it."""
    return backends.ask(model, system, prompt, CALL_TIMEOUT)


def tokens(usage: dict[str, Any]) -> int:
    """Tokens a call spent, cache reads not counted (input + cache writes + output)."""
    return int(usage["input"]) + int(usage["cache_write"]) + int(usage["output"])


# ── one function ──────────────────────────────────────────────────────────────────────────────────────────

def extra_entries(name: str) -> list[str]:
    """The other entry points of the function's lifted unit (`Next loc_X(void)` lines): the lifter refuses an
    override that does not define every entry of its unit (an internal one, reached only from its own jump table, is
    not needed). first_prompt() asks for them and check() tests each."""
    lifted, _ = farm.find_lifted(name)
    internal = set(re.findall(r"^Next (\w+)\(void\).*/\* internal \*/", lifted or "", re.M))     # its declaration has no such mark
    entries = [e for e in re.findall(r"^Next (\w+)\(void\)", lifted or "", re.M) if e not in internal]
    # an entry with an override (register form) is lifted as L_NAME, as the function itself is
    return list(dict.fromkeys(e.removeprefix("L_") for e in entries if e not in (name, f"L_{name}")))


def blocked_entries(name: str) -> list[str]:
    """The other entry points with no captured calls (`wf capture --function LABEL` records them): nothing would test
    their adapters, so the function waits."""
    return [e for e in extra_entries(name) if not (SNAPSHOTS / e).is_dir()]


ENTRIES = """
## This function has more than one entry point
{name} shares its code with other functions, which jump into the middle of it: {labels}. The part must define an
adapter for every entry: `Next {name}(void)` and {adapters}.
Write the shared body once, as a typed function whose parameters are what differs between the entries (the registers
that are live at the label and that the head of {name} would have set), and let each adapter call it. When {name}'s
head does work of its own, it is a typed function that does it and calls the shared one.
{frames}The test runs every entry on the game's own calls of it.
"""
FRAME = """At {label}, {size} bytes are already on the guest stack: the function that jumps here pushed {regs}, and the shared
code's final pop takes them off. The typed code uses no guest stack, so {label}'s adapter pops them: it ends with
`RETURN_POP_FRAME({mask});` instead of RETURN_TO_CALLER() (it restores {kept} and returns to the pushed lr).
"""


def entry_frame(lifted: str, label: str) -> list[str] | None:
    """The registers on the guest stack at LABEL (lowest address first): what the code above it pushes (a branch or a
    call leaves the stack as it was); None when that code also pops or moves sp."""
    m = re.search(r"^Next (?:L_)?" + re.escape(label) + r"\(void\) \{ return (?:L_)?U_\w+\(0x([0-9A-Fa-f]+)\)", lifted, re.M)
    if not m:
        return None
    at = f"L_{int(m[1], 16):08X}"
    head = lifted.split(f"\n{at}:", 1)[0]
    above = re.findall(r"/\* [0-9A-F]{8}: ([^*]*?) \*/", head)
    jumps = len(re.findall(rf"goto {at};", lifted)) - len(re.findall(rf"case 0x[0-9A-Fa-f]+: goto {at};", lifted))
    if above and not jumps and re.match(r"(b\s|bx\s|pop\s.*pc|mov pc)", above[-1]):
        return []        # a head of its own (`f: push ..; b body; g: push ..; body:`): nothing runs into it
    stack: list[str] = []
    for text in above:
        op = text.split()[0]
        if op == "push":
            regs: list[str] = []
            for item in re.search(r"\{([^}]*)\}", text)[1].replace(" ", "").split(","):
                lo, _, hi = item.partition("-")
                regs += [f"r{i}" for i in range(int(lo[1:]), int(hi[1:]) + 1)] if hi else [item]
            stack = regs + stack
        elif op == "pop" or re.search(r"\bsp\b", text.split("//")[0]):
            return None
    return stack


def entries_section(name: str, lifted: str) -> str:
    """The prompt's section about the other entry points, or ''."""
    others = extra_entries(name)
    if not others:
        return ""
    frames = ""
    for label in others:
        stack = entry_frame(lifted, label)
        if stack and stack[-1] == "lr":
            frames += FRAME.format(label=label, size=4 * len(stack), regs="{" + ",".join(stack) + "}",
                                   kept=", ".join(stack[:-1]) or "no register",
                                   mask=" | ".join(f"1u << {r[1:]}" for r in stack[:-1]) or "0")
        elif stack is None or stack:
            frames += (f"At {label} part of the function's frame may already be on the guest stack: work out from the assembly which "
                       f"registers the code after it pops, and end {label}'s adapter with `RETURN_POP_FRAME(mask);` "
                       "(bit N for each popped rN; it also returns to the popped lr) instead of RETURN_TO_CALLER().\n")
    return ENTRIES.format(name=name, labels=", ".join(others), adapters=", ".join(f"`Next {e}(void)`" for e in others), frames=frames)


RETYPE = False          # run --retype: results are marked, install replaces the register-form part
IDIOMATIC = False       # run --idiomatic: results live in build-claude-convert/_idiomatic/NAME (the stock of
                        # new conversions never sees them), install replaces the typed part
SHOW_EXISTING = False   # run --show-existing: the register body is added to the prompt as context

EXISTING = """
Existing readable-port version (register form, correct but untyped; for reference only, convert the function as asked):
```c
{code}
```
"""


IDIOMATIC_TASK = """
## Task: rewrite {name} as idiomatic C
{name} (at {addr:#010x}) is already typed C: the part below is what is installed, and it passes the automatic
behaviour test. Rewrite it so it ALSO passes the idiomatic check, and keep the behaviour identical: the same
memory writes in the same order, the same results, the same registers and flags at the end.
Register contract of the original:
{contract}

{callees}Current part (the generated wrappers first, then the typed functions and the adapter):
```c
{part}
```
{about}The idiomatic check found these places in the typed functions (each one must go; every LD/ST is one):
{reasons}

Rules:
1. Behaviour stays exactly the same. Do not simplify away a load, a store, a call or a branch.
2. No value, parameter, local or comment in a typed function is named like a guest register: r0 to r12,
   entry_r0 ..., lr, sp, pc (not even in a comment: write "the object" and not "r5"). Give each a name that says
   what it holds in game terms; take the meaning from the function's summary and its callees' summaries below, the
   callees' names, the oStruct_Field names it uses, and the surrounding code. Keep the types.
3. Memory is read and written as C struct fields, typed globals and arrays, never with LD8/LD16/LD32/LDS*/ST8/ST16/ST32
   and never as an address plus an offset (`A_eX + oX_Y`, `p + oX_Y`, `p + 0x1C`). The generated header
   cport/include/bn6f_structs.h (already included by game.h; nothing to #include) has the struct types, the RAM globals
   and the I/O registers; the definitions this part needs are listed below.
   - A RAM global `A_eToolkit` is the variable `eToolkit` (a Toolkit): `LD32(A_eToolkit + oToolkit_RenderInfoPtr)` is
     `eToolkit.RenderInfoPtr`; `ST32(A_eBGScrollCBCounters + oBGScrollCBCounters_Counter0, v)` is
     `eBGScrollCBCounters.Counter0 = v`. Use `++`, `+=` and `|=` where the original does a load, an operation and a store.
   - A pointer field whose header line reads `T *Name` is a real C pointer: follow it directly, with no cast:
     `ST16(render_info + oRenderInfo_BGScrollXOffset, x)` is `eToolkit.RenderInfoPtr->BGScrollXOffset = x`; keep a
     pointer in a `T *` local (`GameState *state = eToolkit.GameStatePtr;`), never in a u32. Store 0 as `NULL`.
     A field the header still declares as `u32 Name; /* 0x.. -> T */` is a pointer the header cannot type yet (other
     code uses it as a number). Follow it with `G(T, ...)` and the comment `/* pointer field Name is still u32 */`.
     The part cannot reach level 1 while a G() is left (the check rejects it): this is no failure of yours, do not
     retry or work around it. Finish the rest of the part once and stop; tools/ptr_pass.py types the field.
     A parameter that is a pointer to a struct takes the struct pointer type (`BattleObject *obj`, the adapter passes
     `G(BattleObject, R5)`); a function that only touches the header (Flags, Index, SpriteOffset, ListIndex) of a battle
     or overworld object takes `ObjectHeader *`. When a u32 parameter is used as the base of oX_Y offsets, its type is
     struct X (the offsets say which: `p + oBattleObject_X` means p is a BattleObject).
   - The I/O registers are REG_DISPCNT, REG_BG0CNT, ... (volatile): `REG_DISPCNT = v`, never an address.
   - Pick the member by the offset: the names that have the offsets found in this part are listed below. Use a member only
     when the struct is known from the part, its callees or the summary; when two structs have a field at that offset, pick
     the one the pointer is. Never invent a field or a constant, never add a struct and never #define an offset: a local
     `#define X_OFFSET n` is a duplicate of a bn6f member when bn6f has the field: delete it and use the member.
   - A scaled index over a real table walk (`i * 4`, `i << 2`, `i * sizeof(T)` with a variable i) is fine in an array
     member (`obj->Arr[i]`). Never hide an offset: no `(slot + 2) * 4`, no `+ sizeof(u8)`, no local array of the values
     with a loop of stores over it.
   - Memory with no struct (a table at A_byte_2011860, a bare number that no member has): the part cannot reach level 1.
     Keep the LD/ST there and the number with a short comment (`/* no struct: y coordinate */`); the check rejects the
     part and it stays as it is. Do not invent a type to get around it.
   - Keep each access's width and order: a u8 member read where the original did LD8, the stores in the same order.
3b. No magic numbers (the check rejects them): an integer literal other than 0, 1 and -1 needs a name, except a shift
   count, a whole-width mask (0xFF, 0xFFFF, 0xFFFFFFFF) and the value inside a named constant's own definition.
   - Use the existing names first: bn6f_constants.h (CUR_ACTION_*, ... named from the game's uses), bn6f_equates.h
     (every bn6f assembler constant) and the struct constants in bn6f_structs.h (OBJECT_FLAG_ACTIVE, ...); all are
     already included. Pick a name only when it is the same field or argument it was made for.
   - A count, size, frame duration or bit whose meaning the code itself makes clear may get a local `enum` or
     `#define` at the top of the part with a name that says it (`FLINCH_TIMER_FRAMES = 15`), never a name that only
     repeats the value (`VALUE_15`).
   - An ID (an action, animation, sprite, sound, text script, chip, map) with no existing name: keep the literal with a
     short comment (`/* action: flinch end */`); do not invent an ID name. The part then stays at level 2.
3c. No casts that change nothing (the check compiles the part with and without each cast): no cast of a value to
   its own type, no widen-then-narrow round trip (`(u16)((u32)x - 1)` on a u16 x is `x - 1`), no `(s32)x <= 0` on an
   unsigned narrow x (it is `x == 0`), no `(u32)(uintptr_t)` on a u32. Write the natural C when the behaviour is the
   same: `t = f - 1; f = t; if (t == 0)` with no other use of t is `if (--f == 0)`. Keep a cast that changes the value.
4. The generated wrappers at the top: a `call_X_result` struct names its fields r0, r1, ...; reading `.r0` is a
   register name. Rename the fields in the typedef to meaningful names (the typedef only: its wrapper builds the
   struct in order, so the function body stays as it is, and so does its `/* register form: ... */` note) and use
   the new names. A wrapper that returns a plain u32 or void needs nothing.
5. The adapter `Next {name}(void)` stays thin and keeps its interface: it reads R0.. into typed arguments, makes
   one call and writes the result back. Its own code is not judged; the typed functions are.
6. No goto, no GUEST_CALL, no register macros (R0..R12, SP, LR, flag macros) in the typed functions, as before.
7. Where a typed function has a `/* register form: why */` note, leave that function as it is.
8. r10 is the toolkit and is always the global `eToolkit`. A typed function takes no toolkit or r10 parameter: it reads
   `eToolkit.Field`, and the adapter stops passing R10 on.
9. A helper the part defines stays `static` (as it is now) unless the current part already exports it: a global name
   that another file defines too (`call_state_handler` is one) fails the link. Never drop `static` from a helper.
{offsets}
Reply with one ```c code block holding the complete rewritten part: every wrapper, helper, typed function and the
adapter, in the order of the current part. No #include lines, nothing outside the block.
"""

_OFFSETS: dict[int, list[str]] | None = None


def offset_names() -> dict[int, list[str]]:
    """Offset value -> the o<Struct>_<Field> names that have it (cport/include/bn6f_syms.h, generated from
    bn6f/include/structs/*.inc)."""
    global _OFFSETS
    if _OFFSETS is None:
        _OFFSETS = {}
        text = (ROOT / "cport" / "include" / "bn6f_syms.h").read_text()
        for m in re.finditer(r"^#define (o[A-Za-z0-9]+_\w+) (0[xX][0-9A-Fa-f]+|\d+)[uU]?\s*$", text, re.M):
            _OFFSETS.setdefault(int(m[2], 0), []).append(m[1])
    return _OFFSETS


def symbol_note(name: str, limit: int) -> str:
    """The summary (and interface, for the function itself) of symbols/db/NAME.yaml, cut to LIMIT characters."""
    path = ROOT / "symbols" / "db" / f"{name}.yaml"
    if not path.exists():
        return ""
    import yaml
    try:
        entry = yaml.safe_load(path.read_text())
    except yaml.YAMLError:
        return ""
    text = " ".join(str(entry.get("summary", "")).split())
    return text[:limit]


_STRUCTS: dict[str, list[str]] | None = None
_GLOBALS: dict[str, str] | None = None


def struct_header() -> tuple[dict[str, list[str]], dict[str, str]]:
    """(struct name -> its definition lines, global name -> its struct) from cport/include/bn6f_structs.h
    (tools/abi/gen_structs.py)."""
    global _STRUCTS, _GLOBALS
    if _STRUCTS is None:
        _STRUCTS, _GLOBALS = {}, {}
        path = ROOT / "cport" / "include" / "bn6f_structs.h"
        if path.exists():
            text = path.read_text()
            for m in re.finditer(r"^struct (\w+) \{\n(.*?)^\};", text, re.M | re.S):
                _STRUCTS[m[1]] = m[2].rstrip().splitlines()
            for m in re.finditer(r"^extern (\w+) (\w+);", text, re.M):
                _GLOBALS[m[2]] = m[1]
    return _STRUCTS, _GLOBALS


def struct_definitions(part: str, _unused: list[str]) -> str:
    """The generated struct definitions a part needs: the structs of the o<Struct>_<Field> names and the A_e<Name>
    globals it uses (whole when short, else the lines of the fields it names), as the model's reference."""
    structs, globals_ = struct_header()
    if not structs:
        return ""
    want: dict[str, set[str]] = {}
    for m in re.finditer(r"\bo([A-Z][A-Za-z0-9]*)_(\w+)", part):
        want.setdefault(m[1], set()).add(m[2].split("_")[0])
    for m in re.finditer(r"\bA_(e\w+)", part):
        if m[1] in globals_:
            want.setdefault(globals_[m[1]], set())
            want.setdefault("__globals__", set()).add(m[1])
    blocks, shown = [], 0
    for name in [n for n in want if n != "__globals__"]:
        body = structs.get(name)
        if body is None:
            continue
        keep = body if len(body) <= 40 else [l for l in body if any(re.search(rf"\b{f}\b", l) for f in want[name])]
        blocks.append(f"struct {name} {{" + ("  /* only the members this part names; the rest is in the header */" if keep is not body else "")
                      + "\n" + "\n".join(keep) + "\n};")
        shown += 1
        if shown >= 6:
            break
    globs = sorted(want.get("__globals__", ()))
    head = ("Typed globals this part uses: " + ", ".join(f"`{g}` is a {globals_[g]}" for g in globs) + "\n") if globs else ""
    if not blocks and not head:
        return ""
    return ("Generated definitions (cport/include/bn6f_structs.h; a `T *` member is a pointer: follow it directly, `obj->RenderInfoPtr->X`; a u32 member whose "
            "comment says `-> T` is a pointer the header has not typed yet: the part cannot reach level 1, keep its G(T, ...) and stop):\n"
            + head + "\n".join(blocks) + "\n")


def idiomatic_hints(name: str, lifted: str, part: str, fns: list[Any]) -> tuple[str, str]:
    """(the about block, the offsets block) of an idiomatic prompt."""
    import north_star
    about = []
    own = symbol_note(name, 700)
    if own:
        about.append(f"{name}: {own}")
    for callee in farm.callees(name, lifted):
        note = symbol_note(callee, 220)
        about.append(f"{callee}: {note}" if note else callee)
    about_text = ("What the symbols database says (summaries; the names are the evidence):\n"
                  + "\n".join(f"- {a}" for a in about[:14]) + "\n\n") if about else ""
    wanted: dict[int, None] = {}
    for fn in fns:
        for m in north_star.MEMORY_ACCESS.finditer(fn.text):
            for b in north_star.BARE_OFFSET.finditer(north_star.first_argument(fn.text, m.end())):
                wanted[int(b[1], 0)] = None
    for m in re.finditer(r"^#define\s+(\w*(?:OFFSET|_OFF)\w*)\s+(0[xX][0-9A-Fa-f]+|\d+)[uU]?\b", part, re.M):
        wanted[int(m[2], 0)] = None
    mentioned = set(re.findall(r"\bo([A-Za-z0-9]+)_", part + " " + " ".join(about)))
    lines = []
    for value in wanted:
        names = offset_names().get(value, [])
        names = sorted(names, key=lambda n: (n.split("_")[0][1:] not in mentioned, n))[:12]
        lines.append(f"- {value:#x} ({value}): " + (", ".join(names) if names else "no named field has this offset: "
                                                  "leave the number and add a short comment"))
    offsets = ("Named offsets with the values found in the bare offsets and in the part's own #define offsets (structs this part mentions first; "
               "bn6f/include/structs):\n" + "\n".join(lines) + "\n") if lines else ""
    offsets += struct_definitions(part, [t for t in lines])
    return about_text, offsets


@functools.cache
def shared_constants() -> dict[str, list[tuple[str, str, str]]]:
    """Struct.Field -> [(NAME, value, summary)] of the shared constants in cport/include/bn6f_constants.h
    (generated by tools/constants.py from symbols/constants/*.yaml; each group names one or more fields)."""
    out: dict[str, list[tuple[str, str, str]]] = {}
    fields: list[str] = []
    for line in (ROOT / "cport" / "include" / "bn6f_constants.h").read_text().splitlines():
        m = re.match(r"/\* \w+: field:(\w+)\.(\w+) \*/", line)
        if m:
            fields = [f"{m[1]}.{m[2]}"]
            continue
        m = re.match(r"#define (\w+) (0[xX][0-9A-Fa-f]+|\d+)[uU]?\s*(?:/\*\s*(.*?)\s*(?:\*/)?)?$", line)
        if m and fields:
            for f in fields:
                out.setdefault(f, []).append((m[1], hex(int(m[2], 0)), (m[3] or "").strip()[:90]))
    # bn6f's own names come first: the struct_const lists of bn6f/include/structs (OBJECT_FLAG_VISIBLE for
    # ObjectHeader.Flags, which BattleObject includes), exported to C by tools/abi/gen_structs.py
    for f in sorted((ROOT / "bn6f" / "include" / "structs").glob("*.inc")):
        field = None
        for line in f.read_text(errors="replace").splitlines():
            m = re.match(r"\s*(?:flags\d+|enum\w*|u\d+|s\d+)\s+(\w+)\b", line)
            if m:
                field = m[1]
            m = re.match(r"\s*struct_const\s+(\w+),\s*(0[xX][0-9A-Fa-f]+|\d+)", line)
            if m and field:
                out.setdefault(f"{f.stem}.{field}", []).insert(0, (m[1], hex(int(m[2], 0)), "bn6f's name"))
    return out


def bit_names(key: str) -> dict[int, str]:
    """bit -> bn6f name for a field whose named values are all single bits, each with one name."""
    cs = [(n, int(v, 16)) for n, v, s in shared_constants().get(key, []) if s == "bn6f's name"]
    if not cs or any(v & (v - 1) for _, v in cs) or len({v for _, v in cs}) != len(cs):
        return {}
    return {v: n for n, v in cs}


def constants_hint(text: str) -> str:
    """The shared constants for the struct fields TEXT reads or writes (`->Field`, `.Field`, `oStruct_Field`), with
    the rule to use them: rewrites named the same value of the same field differently part by part
    (aiAttack_initTenDamageVars_80122F2 ATTACK_BASE_DAMAGE and sub_801230C AI_ATTACK_DAMAGE, both 10)."""
    code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    lit = r"(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*(?![\w.])"
    used: set[tuple[str, str]] = set()     # (field, value) the part assigns or compares: `->F = 4`, `.F != 4`, ST8(x + oS_F, 4)
    for m in re.finditer(r"(?:->|\.)\s*([A-Z]\w*)\s*(?:[!=]=|=|&=|\|=|[&|])\s*" + lit, code):
        used.add((m[1], hex(int(m[2], 0))))
    for m in re.finditer(r"\bo[A-Z][A-Za-z0-9]*_(\w+)\s*\)?\s*,\s*" + lit, code):
        used.add((m[1], hex(int(m[2], 0))))
    import shared_enums
    enums = shared_enums.shared_enums()
    named = set(re.findall(r"(?:->|\.)\s*([A-Z]\w*)", code)) | set(re.findall(r"\bo[A-Z][A-Za-z0-9]*_(\w+)", code))
    mine = [e for e in enums if any(m in named for f in e.fields for m in shared_enums.member_names(f))]
    taken = {n for e in enums for n in e.names.values()}
    shared = "".join(f"- {n} = {v:#x} ({', '.join(f + ''.join(f', {b} in bn6f' for b in shared_enums.member_names(f)[1:]) for f in e.fields)})\n"
                     for e in mine for v, n in e.names.items())
    if shared:
        shared = ("Shared enums (cport/include/battle_object_enums.h, which game.h includes). For these fields write these names, never a "
                  "local name for the same value (the gate refuses it); a value that is not listed keeps its own name. Where the "
                  "field counts steps in this function, so that the value means something else, say so in a comment:\n" + shared)
    lines = [f"- {n} = {v} ({key}){': ' + s if s else ''}" for key, cs in sorted(shared_constants().items())
             for n, v, s in cs if (key.split(".")[1], v) in used and n not in taken]
    for key in sorted(shared_constants()):              # a value made of several named bits: their OR
        bits = bit_names(key)
        for field, v in sorted(used):
            value = int(v, 16)
            if bits and field == key.split(".")[1] and value & (value - 1) \
                    and all(1 << i in bits for i in range(value.bit_length()) if value >> i & 1):
                expr = " | ".join(bits[1 << i] for i in range(value.bit_length()) if value >> i & 1)
                lines.append(f"- ({expr}) = {v} ({key}): bn6f's bit names")
    if not lines:
        return shared
    return shared + ("Named constants that already exist for the struct fields this part uses (bn6f's struct constants and "
            "cport/include/bn6f_constants.h, which game.h includes). Write bn6f's names (and their OR for several bits) "
            "as they are. For the others: where the meaning given here fits what this code does with the value, write the shared "
            "name instead of defining a new one. A state or parameter field can mean different things per object, so where "
            "it does not fit, define your own name and say in a comment why the shared one does not apply:\n"
            + "\n".join(dict.fromkeys(lines[:40])) + "\n")


def data_hint(text: str) -> str:
    """The typed data tables and scalars (cport/include/bn6f_data.h, tools/data_types.py; goal item 7a) this part reads or writes
    with LD/ST and `A_<label>`: the label becomes a typed array or scalar and the access an index or a name."""
    import data_types
    declared = data_types.declared()
    code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    used = [n for n in dict.fromkeys(m[1] for m in re.finditer(r"\bA_(\w+)\b", code)) if n in declared]
    if not used:
        return ""
    lines = []
    for n in used[:20]:
        d = declared[n]
        what = f"{'const ' if d.const else ''}{d.ctype} {d.shape}" + (f", {d.count} entries" if d.count else "")
        use = (f"`{n}` (write `{n} = v;`, read `{n}`)" if d.shape == "scalar" else
               f"`{n}.unk_XX` (a field of {d.ctype}, cport/include/bn6f_records.h: the offset of the read, in hex)" if d.shape == "record" else
               f"`{n}[i].unk_XX` (a field of {d.ctype}, cport/include/bn6f_records.h: the offset of the read in the record, in hex)" if d.shape == "record array" else
               f"`{n}[i]`")
        lines.append(f"- A_{n} is {what}: use {use}; not LD/ST of A_{n}")
    return ("Typed data tables and scalars (cport/include/bn6f_data.h, which game.h includes). The part reads these with LD/ST and a label "
            "address; read and write them by name instead. A table index is an element number: `LD32(A_t + i * 4)` is `t[i]`, "
            "`LD8(A_t + i)` is `t[i]`, `LD16(A_t + 6)` is `t[3]`. Where the code's index variable is already a byte offset, "
            "divide it by the element size only where the code guarantees the offset is a multiple of it; otherwise keep the "
            "offset form (the part then stays at level 2). A `u32` local that holds a table address becomes a pointer to its element: "
            "`u32 e = A_t + i * 8; LD32(e + 4)` is `const Rec_t *e = &t[i]; e->unk_04` (no `const` for data in RAM), and its step "
            "`e += 8` is `e++`. Do not declare these names again:\n" + "\n".join(lines) + "\n")


def idiomatic_prompt(name: str) -> str:
    import north_star
    lifted, address = farm.find_lifted(name)
    if lifted is None:
        raise LookupError(f"{name}: no lifted C")
    file, part = typed_file_parts()[name]
    body = part.text.split("\n", 1)[1] if part.text.startswith("/* ──") else part.text
    fns = north_star.typed_parts().get(name, [])
    reasons = [f"{fn.name}: {s}" for fn in fns for s in north_star.snippets(fn)]
    contract = "\n".join(f"  {k}: {' '.join(v) or '-'}" for k, v in farm.contract_of(lifted).items())
    about, offsets = idiomatic_hints(name, lifted, body, fns)
    import unwrap
    kept = unwrap.exports_of(name)
    if kept:
        offsets += ("Other files call these functions of the part directly: each keeps its name, return and parameter "
                    "types, and is not static (also a toolkit parameter the callers pass: it stays for now, the part stays at level 2):\n" + "\n".join(f"- {p}" for p in kept.values()) + "\n")
    offsets += constants_hint(body)
    offsets += data_hint(body)
    if re.search(r"TypeAndSpriteOffset|oObjectSprite_|ObjectSprite\b", body):
        # one way to reach the sprite block: rewrites cast object + offset to BattleObject or ObjectSprite by hand
        # and named the byte by the wrong struct (sprite_setSubEntryPaletteBank_800304A, batch 178: FuturePanelY)
        offsets += ("An object's sprite block (struct ObjectSprite) is `object_sprite(header)` and its offset "
                    "`object_sprite_offset(header)` (cport/include/game.h; header is an ObjectHeader *): use these, "
                    "not `(ObjectSprite *)((u8 *)object + offset)` or `object + (TypeAndSpriteOffset & 0xF0)`.\n")
    fields = dict(name=name, addr=address, contract=contract, callees=farm.callees_section(name, lifted), part=body,
                  about=about, reasons="\n".join(f"- {r}" for r in reasons[:30]), offsets=offsets)
    if CACHED_LAYOUT:   # the conventions and the rules are in the system prompt (system_prompt())
        return IDIOM_HEAD.format(**fields) + IDIOM_TAIL.format(**fields) + unwrap_hints(name)
    return farm.CONVENTIONS + IDIOMATIC_TASK.format(**fields) + unwrap_hints(name)


HINTS_FILE = OUT / "_idiomatic" / "hints.tsv"   # NAME<TAB>text, written by `tools/unwrap.py stats --list FILE`


def unwrap_hints(name: str) -> str:
    """The extra task of a part that blocks the unwrapping of generated wrappers (tools/unwrap.py rewrite_hints)."""
    if not HINTS_FILE.exists():
        return ""
    for line in HINTS_FILE.read_text().splitlines():
        n, _, text = line.partition("\t")
        if n == name:
            return ("\n## Also required: register-free calls (these override rules 4, 5 and 7 where they differ)\n"
                    "The generated call_ wrappers of this game are being turned into direct calls of typed functions with C values, "
                    "and these blocks stop it. The rewrite must remove them, in addition to everything above, with the behaviour "
                    "(memory writes, results, registers and flags the entry leaves) unchanged:\n"
                    + text + "\n")
    return ""


def first_prompt(name: str) -> str:
    if IDIOMATIC:
        return idiomatic_prompt(name)
    text = _first_prompt(name)
    if SHOW_EXISTING:
        parts = register_parts()
        text += EXISTING.format(code=parts[name][1].text if name in parts else whole_file_body(name)[1])
    return text


TOOLKIT_NOTE = """
r10 is the toolkit and is always A_eToolkit (the test pins it): a typed function takes no toolkit or r10 parameter.
Read the toolkit's fields as `A_eToolkit + oToolkit_Field`; the adapter does not pass R10 on.
"""


def _first_prompt(name: str) -> str:
    lifted, address = farm.find_lifted(name)
    asm = farm.find_asm(name)
    if lifted is None or asm is None:
        raise LookupError(f"{name}: no lifted C or assembly")
    contract = farm.contract_of(lifted)
    text = "\n".join(f"  {k}: {' '.join(v) or '-'}" for k, v in contract.items())
    return farm.TEMPLATE.format(conventions="" if CACHED_LAYOUT else farm.CONVENTIONS + TOOLKIT_NOTE, name=name,
                                addr=address, contract=text, asm=asm, lifted=lifted,
                                callees=farm.callees_section(name, lifted)) + entries_section(name, lifted)


def repair_prompt(first: str, report: str, code: str) -> str:
    return first + "\n\n" + "".join(repair_blocks(first, report, code)[1:])


def repair_blocks(first: str, report: str, code: str) -> list[str]:
    """The repair round as prompt blocks: the first prompt unchanged (a cache read of round 1's prompt), then the
    failure and the code."""
    return [first, farm.REPAIR.format(failure=report[:3000], code=code, whose="your last attempt", history="")]


# Prompt layout for the prompt cache (2026-12-21): every call of one kind sends the same system prompt (farm.SYSTEM,
# the conventions and, for idiomatic rewrites, the rules), which `claude -p` caches; the function's own text follows
# in the user message. Before, the conventions and rules were inside each user message, so nothing was shared
# (haiku read 5% of its prompts from the cache). CC_PROMPT_LAYOUT=v1 restores the old layout.
CACHED_LAYOUT = os.environ.get("CC_PROMPT_LAYOUT", "v2") != "v1"
_RULES_AT = IDIOMATIC_TASK.index("\n\nRules:\n")
_OFFSETS_AT = IDIOMATIC_TASK.index("{offsets}")
IDIOM_HEAD = IDIOMATIC_TASK[:_RULES_AT] + "\n\nThe rules for this rewrite are the numbered rules in the system prompt.\n"
IDIOM_RULES = (IDIOMATIC_TASK[_RULES_AT + 2:_OFFSETS_AT]
               .replace("`Next {name}(void)`", "`Next NAME(void)` (NAME: the function being rewritten)")
               .format())
IDIOM_TAIL = IDIOMATIC_TASK[_OFFSETS_AT:]


def system_prompt() -> str:
    """The system prompt of every call of the current mode (byte-identical across calls, so the CLI caches it)."""
    if not CACHED_LAYOUT:
        return farm.SYSTEM
    if IDIOMATIC:
        return f"{farm.SYSTEM}\n\n{farm.CONVENTIONS}\n## Rules for an idiomatic rewrite\n{IDIOM_RULES}"
    return f"{farm.SYSTEM}\n\n{farm.CONVENTIONS}{TOOLKIT_NOTE}"


def check(name: str, code: str) -> tuple[bool, str]:
    """farm.test; in idiomatic mode also north_star's idiomatic check of the code as it would be installed."""
    with tempfile.TemporaryDirectory() as workdir:
        lifted, _ = farm.find_lifted(name)
        if lifted is None:  # renamed since it was picked (the batch's names step): nothing to compare against
            return False, f"{name}: no lifted C under this name (renamed?)"
        others = extra_entries(name)
        missing = [e for e in others if not re.search(rf"\bNext\s+{e}\s*\(\s*void\s*\)", code)]
        if missing:
            return False, "the code must also define " + ", ".join(f"`Next {e}(void)`" for e in missing) + ": other functions jump there"
        ok, report = farm.test(name, code, str(SNAPSHOTS), farm.contract_of(lifted), workdir, leftovers=True)
        for entry in others if ok else ():     # the compiled candidate is in WORKDIR
            ok, more = farm._difftest(entry, str(SNAPSHOTS), farm.contract_of(lifted), workdir, code)
            report += f"\n\nentry {entry}: {more}"
            if not ok:
                break
    if ok:
        import check_byte_offsets
        if bad := check_byte_offsets.problems(code):
            return False, ("a byte offset divided into an index, and nothing in the function shows it is a multiple of the element "
                           "size. At another offset the original reads the word rotated, so the element is a different value (this test "
                           "cannot see it). Scale it where it is made (`i * sizeof(*t)`), or keep LDn(A_t + offset):\n"
                           + "\n".join(f"- {b}" for b in bad))
    if ok and (IDIOMATIC or RETYPE):
        import unwrap
        lost = unwrap.keeps_exports(code, unwrap.exports_of(name))
        if lost:
            return False, "other parts call functions of this part directly; keep them as they are:\n" + "\n".join(f"- {x}" for x in lost)
    if ok and RETYPE and (why := register_body(name, code)):
        return False, why
    if ok and IDIOMATIC:
        import north_star
        idiom, why = north_star.idiomatic_text(farm.finished(name, code))
        if not idiom:
            note = ("\nA hidden offset (arithmetic, sizeof or a loop standing in for a number) is worse than the number: if no "
                    "bn6f o<Struct>_<Field> name has it, write the plain number with a short comment and accept that "
                    "the part stays at level 2.\n") if any("hidden offset" in w for w in why) else ""
            return False, NOT_IDIOMATIC + "\n".join(f"- {w}" for w in why[:12]) + note
        dup = [f"`#define {m[1]} {m[2]}`: bn6f names it {', '.join(offset_names()[int(m[2], 0)][:4])}"
               for m in re.finditer(r"^#define\s+(\w*(?:OFFSET|_OFF)\w*)\s+(0[xX][0-9A-Fa-f]+|\d+)[uU]?\s*(?:/[/*].*)?$", code, re.M)
               if int(m[2], 0) in offset_names()]
        if dup:
            return False, ("a local offset #define duplicates a bn6f struct field name; delete it and use the "
                           "o<Struct>_<Field> name:\n" + "\n".join(f"- {d}" for d in dup[:12]))
        dup = shared_constant_duplicates(name, code)
        if dup:
            return False, ("a local constant duplicates a shared constant of cport/include/bn6f_constants.h (goal "
                           "2026-12-15 item 6b; tools/dedup_constants.py); delete it and use the shared name:\n"
                           + "\n".join(f"- {d}" for d in dup[:12]))
    return ok, report


_CHANGED = re.compile(r"^- (r[4-9]|r1[01]) may be left changed", re.M)


def restore_saved(name: str, code: str, report: str) -> str | None:
    """CODE with the registers REPORT names as left changed (farm.preserves_problems) saved at the top of the entry
    point and put back before its return, as the original's push and pop do: a generated wrapper that passes an
    argument in r4 to r11 changes the caller's register, and the typed code cannot see it. None when there is nothing
    to do or the entry point is not one straight adapter."""
    regs = sorted(set(_CHANGED.findall(report)), key=lambda r: int(r[1:]))
    m = re.search(rf"^Next\s+{name}\s*\(\s*void\s*\)\s*\{{(.*?)^\}}", code, re.M | re.S)
    if not regs or not m or m[1].count("RETURN_TO_CALLER();") != 1 or \
            re.search(r"\b(?:if|for|while|switch|goto)\b", bare := farm.blank_comments(m[1])):
        return None
    if any(re.search(rf"\b{r.upper()}\s*=[^=]", bare) for r in regs):
        return None
    save = "    u32 " + ", ".join(f"saved_{r} = {r.upper()}" for r in regs) + ";   /* the original pushes and pops " \
           + ", ".join(regs) + " */\n"
    body = m[1] if m[1].startswith("\n") else "\n" + m[1]
    body = "\n" + save + body[1:]
    at = body.rindex("RETURN_TO_CALLER();")
    line = body.rindex("\n", 0, at) + 1
    body = body[:line] + "    " + ", ".join(f"{r.upper()} = saved_{r}" for r in regs) + ";\n" + body[line:]
    return code[:m.start(1)] + body + code[m.end(1):]


def register_body(name: str, code: str) -> str:
    """Why a retype that passes the tests is no gain: its entry point is still a register body (tools/abi/lint.py),
    noted or not. '' when it is a thin adapter."""
    sys.path.insert(0, str(ROOT / "tools" / "abi"))
    import lint
    funcs = lint.scan_file(f"{name}.c", farm.finished(name, code))
    lint.mark_calls(funcs, {f.name for f in funcs if f.kind == "next"})
    if all(f.kind == "adapter" for f in funcs if f.name == name):
        return ""
    return (f"the behaviour is right, but `Next {name}(void)` is still a register body, and that is what this rewrite must "
            "remove (a `register form` note does not help here). Make it a thin adapter: at most 8 statements, no branch, no "
            "memory access, no GUEST_CALL, one call of a typed function that you define. Values that differ per path, the "
            "flags too, go in as parameters and come back in the typed function's result struct.")


@functools.lru_cache(maxsize=1)
def _shared_names():
    import dedup_constants
    return dedup_constants.shared_names()


def shared_constant_duplicates(name: str, code: str) -> list[str]:
    """The part's local enum/#define constants that name a value of a single-meaning field (dedup_constants.
    SINGLE_MEANING) which cport/include/bn6f_constants.h already names otherwise: `NAME = value on Field: use SHARED`."""
    import dedup_constants as dc
    shared = _shared_names()
    out = []
    for l in dc.locals_of(name, "", code, code):
        if not (l.key and l.key.startswith("field:")) or l.key[6:] not in dc.SINGLE_MEANING:
            continue
        target = shared(l.key[6:], l.value)
        if target and target != l.name:
            out.append(f"`{l.name}` = {l.value:#x} is stored into or compared with {l.key[6:]}: use `{target}`")
    return out


NOT_IDIOMATIC = ("the code behaves as the original but is not idiomatic yet (tools/north_star.py idiomatic(); the "
                 "adapter and the generated call_ wrappers are not judged; every one of these places must go):\n")


def failure_kind(report: str) -> str:
    """The first failing check of a report, as a word; 'nothing compared' when every captured call was out of domain."""
    if report.startswith(NOT_IDIOMATIC[:40]):
        return "not idiomatic"
    if "every captured call was out of domain" in report:
        return "nothing compared"
    kind, _ = farm.first_failure(report)
    return kind or "other"


def convert(name: str, models: tuple[str, ...]) -> dict[str, Any]:
    """Convert one function, trying MODELS in order (each: first prompt, then one repair round); the result
    record is written to build-claude-convert/NAME/result.json."""
    directory = rdir(name)
    directory.mkdir(parents=True, exist_ok=True)
    others = blocked_entries(name)
    if others:
        result = {"name": name, "passed": False, "winner": None, "installed": False, "tokens": 0, "attempts": [], "retype": RETYPE, "idiomatic": IDIOMATIC,
                  "skipped": f"the unit has other entries with no captured calls ({' '.join(others)})"}
        (directory / "result.json").write_text(json.dumps(result, indent=1) + "\n")
        return result
    first = first_prompt(name)
    (directory / "prompt.txt").write_text(first)
    attempts: list[dict[str, Any]] = []
    passed, winner = False, None
    for model in models:
        code, report = "", ""
        for number in (1, 2):
            prompt = [first] if number == 1 else repair_blocks(first, report, code)
            try:
                reply = ask(model, system_prompt(), prompt if CACHED_LAYOUT else "\n\n".join(prompt))
            except backends.RungOut:
                if model == models[-1]:
                    raise
                break       # its subscription is out (HTTP 429): the next rung takes over
            extracted = farm.extract_code(reply.text)
            record = {"model": model, "round": number, **reply.usage, "tokens": tokens(reply.usage)}
            if extracted is None:
                ok, report, code = False, "no ```c code block in the reply", ""
            else:
                code = extracted
                (directory / f"{model}.attempt{number}.c").write_text(code + "\n")
                ok, report = check(name, code)
                if not ok and (fixed := restore_saved(name, code, report)):   # a saved register: no model call for that
                    fixed_ok, fixed_report = check(name, fixed)
                    if fixed_ok:
                        code, ok, report = fixed, True, fixed_report
                        (directory / f"{model}.attempt{number}.c").write_text(code + "\n")
            (directory / f"{model}.report{number}.txt").write_text(report + "\n")
            record.update(passed=ok, failure=None if ok else failure_kind(report))
            attempts.append(record)
            with open(directory / "usage.jsonl", "a") as log:
                log.write(json.dumps(record) + "\n")
            if ok:
                passed, winner = True, (model, number)
                break
        if passed:
            break
    result = {"name": name, "passed": passed, "winner": winner, "attempts": attempts,
              "tokens": sum(a["tokens"] for a in attempts), "installed": False, "retype": RETYPE, "idiomatic": IDIOMATIC}
    (directory / "result.json").write_text(json.dumps(result, indent=1) + "\n")
    return result


def rdir(name: str) -> Path:
    """Where NAME's files of this run are: build-claude-convert/NAME, or with --idiomatic _idiomatic/NAME (a typed
    part may have both: its conversion and its idiomatic rewrite)."""
    return OUT / "_idiomatic" / name if IDIOMATIC else OUT / name


def load_result(name: str) -> dict[str, Any] | None:
    path = rdir(name) / "result.json"
    return json.loads(path.read_text()) if path.exists() else None


def tried(name: str) -> dict[str, Any] | None:
    """NAME's result when a model was asked; None for a skipped one (an entry point had no captured calls then)."""
    result = load_result(name)
    return None if not result or result.get("skipped") and not result["attempts"] else result


def recheck(name: str) -> dict[str, Any] | None:
    """Test a failed function's stored attempts again, newest first, with today's harness (no model call): the first
    that passes becomes its result. None when it has none to test."""
    result = load_result(name)
    if not result or result.get("passed") or result.get("taken_out") or blocked_entries(name):
        return None
    tried = [a for a in result["attempts"] if (rdir(name) / f"{a['model']}.attempt{a['round']}.c").exists()]
    for a in reversed(tried):
        stem = f"{a['model']}.attempt{a['round']}.c"
        ok, report = check(name, (rdir(name) / stem).read_text().rstrip("\n"))
        (rdir(name) / f"{a['model']}.report{a['round']}.txt").write_text(report + "\n")
        a.update(passed=ok, failure=None if ok else failure_kind(report))
        if ok:
            result.update(passed=True, winner=(a["model"], a["round"]))
            break
    result["rechecked"] = time.strftime("%Y-%m-%d %H:%M")
    (rdir(name) / "result.json").write_text(json.dumps(result, indent=1) + "\n")
    return result if tried else None


def tree_preserves(codes: dict[str, str]) -> dict[str, str]:
    """tools/abi/preserves.py on CODES (name -> attempt) next to the whole tree, as the commit gate runs it: name ->
    report of those with a violation. farm.test reads every callee from its lifted header; the gate also sees what the
    callees' C leaves changed."""
    sys.path.insert(0, str(ROOT / "tools" / "abi"))
    import leftovers
    import preserves
    with tempfile.TemporaryDirectory() as d:
        new = Path(d) / "zz_candidates.c"
        new.write_text("\n\n".join(f"/* ── {n} ── */\n{farm.finished(n, c)}" for n, c in codes.items()) + "\n")
        an = preserves.Analyzer(preserves.Source([*sorted(map(str, GAME.glob("*.c"))), str(new)]),
                                preserves.Originals(farm.leftover_contracts(), leftovers.DEFAULT_GRAPH))
        # a part's other entry points too: loc_80126EA of somethingWriteChipParams_80126E4 (2026-12-23)
        owner = {e: n for n, c in codes.items() for e in [n, *re.findall(r"^Next (\w+)\(void\)", c, re.M)]}
        violations, stale = preserves.scan_both(an, set(owner))
    out: dict[str, list[str]] = {}
    for v in violations:
        out.setdefault(owner[v.function], []).append(f"- {v.reg} may be left changed ({v.why})")
    for s in stale:
        out.setdefault(owner[s.function], []).append(f"- {s.reg} {preserves.stale_regs.message(s)}")
    return {n: "\n".join(sorted(set(lines))) for n, lines in out.items()}


GATE_OUT = ("gate:", "farm.test preserves:", "gate preserves:")


def recheck_taken_out(names: list[str], jobs: int) -> dict[str, str]:
    """Results a gate took out of a batch, tested again on today's tree. The gate judges a batch as a whole: a callee
    that came in with the same batch and left r4 changed took its callers out with it (batches 419 and 420: about 60 good
    results). Each stored attempt goes through check(), saved registers put back where that is all that is missing,
    then through the gate's preserves check next to the whole tree. One that passes is stock again. Default: every
    result with a gate reason; one a route took out only by name. Returns name -> how it ended."""
    def attempt(name: str, code: str) -> tuple[str, str]:
        """(passing code or '', why not)"""
        ok, report = check(name, code)
        if not ok and (fixed := restore_saved(name, code, report)):
            code = fixed
            ok, report = check(name, code)
        return (code, "") if ok else ("", failure_kind(report))

    def best(name: str) -> tuple[str, str, str, int]:
        result, why = load_result(name) or {}, "no stored attempt"
        won = tuple(result.get("winner") or ())
        for a in sorted(result.get("attempts", []), key=lambda a: (a["model"], a["round"]) != won):
            file = rdir(name) / f"{a['model']}.attempt{a['round']}.c"
            if file.exists():
                code, why = attempt(name, file.read_text().rstrip("\n"))
                if code:
                    return code, "", a["model"], a["round"]
        return "", why, "", 0

    done = set(funcindex.readable_functions(funcindex.GAME_DIR))
    names = names or [r["name"] for p in sorted(OUT.glob("*/result.json")) if (r := json.loads(p.read_text())).get("taken_out")
                      and str(r["taken_out"]).startswith(GATE_OUT) and not r.get("retype") and r["name"] not in done]
    ends: dict[str, str] = {}
    with futures.ThreadPoolExecutor(jobs) as pool:
        found = dict(zip(names, pool.map(best, names)))
    ends.update({n: f"fails: {why}" for n, (code, why, _, _) in found.items() if not code})
    good = {n: v for n, v in found.items() if v[0]}
    bad = tree_preserves({n: v[0] for n, v in good.items()}) if good else {}
    for n, report in bad.items():
        fixed = restore_saved(n, good[n][0], report)
        if fixed and check(n, fixed)[0]:
            good[n] = (fixed, *good[n][1:])
    still = tree_preserves({n: good[n][0] for n in bad}) if bad else {}
    for n, (code, _, model, number) in good.items():
        if n in still:
            ends[n] = "fails: " + still[n].splitlines()[0]
            continue
        (rdir(n) / f"{model}.attempt{number}.c").write_text(code + "\n")
        result = load_result(n) or {}
        for a in result["attempts"]:
            if (a["model"], a["round"]) == (model, number):
                a.update(passed=True, failure=None)
        result.update(passed=True, winner=(model, number), was_taken_out=result.get("taken_out"), taken_out=None,
                      rechecked=time.strftime("%Y-%m-%d %H:%M"))
        result.pop("install_refused", None)
        (rdir(n) / "result.json").write_text(json.dumps(result, indent=1) + "\n")
        ends[n] = f"passes: {model} round {number}"
    return ends


def recheck_passed(name: str) -> dict[str, Any] | None:
    """Test a passing result that is not installed yet again, with today's harness, before the batch loop installs
    it: one that fails now is a failed result (its report says why). None when NAME has no such result."""
    result = load_result(name)
    if not result or not result.get("passed") or result.get("installed") or result.get("retype"):
        return None
    model, number = result["winner"]
    ok, report = check(name, (rdir(name) / f"{model}.attempt{number}.c").read_text().rstrip("\n"))
    if not ok:
        (rdir(name) / f"{model}.report{number}.txt").write_text(report + "\n")
        for a in result["attempts"]:
            if (a["model"], a["round"]) == (model, number):
                a.update(passed=False, failure=failure_kind(report))
        result.update(passed=False, winner=None)
    result["rechecked"] = time.strftime("%Y-%m-%d %H:%M")
    (rdir(name) / "result.json").write_text(json.dumps(result, indent=1) + "\n")
    return result


def cmd_recheck(args: argparse.Namespace) -> None:
    import scheduler
    if args.taken_out:
        ends = recheck_taken_out(args.names, args.jobs)
        print("\n".join(f"{n}\t{how}" for n, how in ends.items()))
        print(f"{sum(h.startswith('passes') for h in ends.values())} of {len(ends)} taken-out results pass on today's tree")
        return
    done = set(funcindex.readable_functions(funcindex.GAME_DIR))
    names = args.names or sorted(n for n in (set(funcindex.lifted_units(funcindex.LIFTED_DIR)) & scheduler.snapshots()) - done
                                 if (r := load_result(n)) and bool(r.get("passed")) == args.passed)
    with futures.ThreadPoolExecutor(args.jobs) as pool:
        rows = [(n, r) for n, r in zip(names, pool.map(recheck_passed if args.passed else recheck, names)) if r]
    for n, r in rows:
        print(n, "passes: " + f"{r['winner'][0]} round {r['winner'][1]}" if r["passed"] else r["attempts"][-1]["failure"], sep="\t")
    print(f"{sum(r['passed'] for _, r in rows)} of {len(rows)} " +
          ("waiting results still pass" if args.passed else "failed functions pass with a stored attempt"))


def passed_code(name: str) -> str | None:
    """The passing attempt's code, as the farm keeps it (finished: wrappers and register-form notes), in the reading layout."""
    result = load_result(name)
    if not result or not result["passed"]:
        return None
    model, number = result["winner"]
    return cformat.reading(farm.finished(name, (rdir(name) / f"{model}.attempt{number}.c").read_text())).strip()


# ── install ───────────────────────────────────────────────────────────────────────────────────────────────

_COMMENT_OR_STRING = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
_DEFINED = (
    re.compile(r"^(?:IWRAM_\w+ __attribute__\(\(.*?\)\) )?static\s+(?:inline\s+)?(?:const\s+)?[\w\s*]*?\b(\w+)\s*\(", re.M),
    re.compile(r"^static\s+(?:const\s+)?[\w\s*]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=|;)", re.M),
    re.compile(r"^#define\s+(\w+)", re.M),
    re.compile(r"^typedef\b[^;{]*?\b(\w+)\s*;", re.M),
    re.compile(r"^(?:typedef\s+)?(?:struct|union|enum)\s+(\w+)\s*\{", re.M),
    re.compile(r"^}\s*(\w+)\s*;", re.M),
    re.compile(r"^typedef\s+(?:struct|union|enum)\s*(?:\w+\s*)?\{[^{}\n]*\}\s*(\w+)\s*;", re.M),
)
_ENUM_BODY = re.compile(r"\benum\b[^{;]*\{([^}]*)\}", re.S)


def defined_names(body: str) -> set[str]:
    """File-level names a candidate defines (static functions and variables, macros, types, enum constants)."""
    body = _COMMENT_OR_STRING.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), body)
    names = {m[1] for pattern in _DEFINED for m in pattern.finditer(body)}
    for enum in _ENUM_BODY.finditer(body):
        names |= {i.split("=")[0].strip() for i in enum[1].split(",") if i.split("=")[0].strip().isidentifier()}
    return names - {"Next"}


def kept_apart(bodies: list[tuple[str, str]], seen: set[str] | None = None) -> list[tuple[str, str]]:
    """Two candidates of one file that define the same file-level name (a helper, a generated wrapper's result
    type, an enum constant) would clash: the later gets the name suffixed with its function's name."""
    seen = set(seen or ())
    out = []
    for name, body in bodies:
        names = defined_names(body)
        for clash in sorted(names & seen):
            body = re.sub(rf"\b{re.escape(clash)}\b", f"{clash}_{name}", body)
        seen |= names
        out.append((name, body))
    return out


def _not_renameable(owner: str, body: str, name: str, b: layout.Bn6f) -> str:
    """Why NAME cannot be renamed in OWNER's BODY ('' if it can): the function itself, a member name (a struct's
    field, `.NAME` or `->NAME`), a guest call's target or any other bn6f symbol."""
    if name == owner or re.search(rf"\bNext\s+{re.escape(name)}\s*\(", body):
        return "a Next function"
    if re.search(rf"(?:\.|->)\s*{re.escape(name)}\b", body) and not re.search(
            rf"\bstruct\b[^{{;]*\{{[^}}]*\b{re.escape(name)}\b[^}}]*\}}", body):
        return "a member name"               # (a field of a struct of the part's own is renamed with its uses; declash
                                             # tests the renamed part, so a header's struct with that field shows)
    if re.search(rf"\bGUEST_CALL\w*\s*\(\s*{re.escape(name)}\b", body) or b.address(name) is not None:
        return "a bn6f symbol"
    return ""


def declash(bodies: list[tuple[str, str]], conflicts: list[layout.Conflict],
            done: set[tuple[str, str]]) -> tuple[list[tuple[str, str]], dict[str, str], bool]:
    """Settle the layout's name conflicts that involve a batch part by renaming the C name in that part
    (NAME -> NAME_FUNCTION): the part that uses a neighbour's name, else the batch's definer. Two parts defining
    one helper, or a local variable named as a neighbour's static (32 passed conversions were refused for these,
    2026-12-19). The renamed code must pass the test again (check). DONE holds the (part, name) pairs tried, so a
    rename that does not settle a conflict is not tried twice. Returns (the bodies, those that failed their test
    after a rename with the reason, whether any body changed)."""
    batch = dict(bodies)
    b = layout.bn6f()
    failed: dict[str, str] = {}
    changed = False
    for c in conflicts:
        if not c.name:
            continue
        users = [o for o in c.blame if o not in c.definers and o in batch]
        definers = [o for o in c.blame if o in c.definers and o in batch]   # the later definition first
        target = (users or definers or [""])[0]
        if not target or target in failed or (target, c.name) in done:
            continue
        done.add((target, c.name))
        import unwrap
        if any(re.search(rf"\b{re.escape(c.name)}\b", str(x)) for x in unwrap.exports_of(target)):
            continue                     # another part calls it by this name
        if _not_renameable(target, batch[target], c.name, b):
            continue                     # left to install's drop
        new = re.sub(rf"\b{re.escape(c.name)}\b", f"{c.name}_{target}", batch[target])
        ok, report = check(target, new)
        if not ok:
            failed[target] = f"{c.name} renamed for a clash fails the test: {report[:200]}"
            continue
        print(f"renamed in {target}: {c.name} -> {c.name}_{target} ({c.text[:200]})")
        batch[target] = new
        changed = True
    return [(n, batch[n]) for n, _ in bodies if n not in failed], failed, changed


def install(names: list[str]) -> list[str]:
    """Install the passed functions among NAMES (default: every passed one that is not installed): assemble the
    inbox file, lay it out (tools/layout.py), mark the results. A function whose part cannot land is left out
    and the layout retried; returns the installed names."""
    todo = [n for n in names if (r := load_result(n)) and r["passed"] and not r["installed"] and not r.get("retype")
            and not blocked_entries(n)]
    if BLOCKED_FILES:
        todo = [n for n in todo if layout.where([n]).get(n) not in BLOCKED_FILES]
    bodies = [(n, c) for n in sorted(todo) if (c := passed_code(n)) is not None]
    dropped: dict[str, str] = {}
    # names the parts already in each destination file define: a body that defines one again gets it suffixed
    existing: dict[str, set[str]] = {}
    for file, text in layout.read_game(game_dir=str(GAME)).items():
        existing[file] = set().union(set(), *(defined_names(p.text) for p in layout.parts_of(file, text)[1]))
    homes = layout.where([n for n, _ in bodies])
    renamed = []
    for n, b in bodies:
        home = homes.get(n) or ""
        for clash in sorted(defined_names(b) & existing.get(home, set())):
            b = re.sub(rf"\b{re.escape(clash)}\b", f"{clash}_{n}", b)
        existing.setdefault(home, set()).update(defined_names(b))   # and against the batch's earlier bodies
        renamed.append((n, b))
    bodies = renamed
    declashed: set[tuple[str, str]] = set()
    while bodies:
        parts = [f"/* ── {n} ── */\n{b}"
                 for n, b in kept_apart(bodies)]
        text = ('/*\n * Claude-converted functions (tools/claude_convert.py), each checked against the lifted original\n'
                ' * before it was kept.\n */\n#include "game.h"\n#include "runtime.h"\n\n' + "\n\n".join(parts) + "\n")
        files = layout.read_game(game_dir=str(GAME))
        files[INBOX] = text
        plan = layout.plan(files, inbox=(INBOX,))
        if not plan.problems:
            (GAME / INBOX).write_text(text)
            layout.write_game(plan, str(GAME))
            break
        # a C name the layout cites (defined twice, or a neighbour's definition seen): renamed in the batch's part
        bodies, failed, changed = declash(bodies, plan.conflicts, declashed)
        dropped.update(failed)
        if changed or failed:
            continue
        blamed = {b for c in plan.conflicts for b in c.blame[:1]} & {n for n, _ in bodies}
        if not blamed:   # a clash the conflicts do not blame: drop the batch names the messages cite
            text_ = " ".join(plan.problems)
            cited = {w.strip() for m in re.finditer(r"defined by the parts of ([^()]*?) \(", text_) for w in m[1].split(",")}
            # "X uses NAME, which the part of Y defines": the batch's X, else the batch's Y
            for m in re.finditer(r"(\w+) uses \w+, which the part of (\w+) defines", text_):
                cited |= {m[1]} if m[1] in {n for n, _ in bodies} else {m[2]}
            blamed = cited & {n for n, _ in bodies}
            if not blamed:
                raise RuntimeError("layout problems: " + "; ".join(plan.problems)[:600])
            for n in blamed:
                dropped[n] = "; ".join(x for x in plan.problems if n in x)[:300] or "a layout conflict in its file"
            bodies = [(n, b) for n, b in bodies if n not in blamed]
            continue
        for n in blamed:
            dropped[n] = "; ".join(c.text for c in plan.conflicts if n in c.blame)[:300]
        bodies = [(n, b) for n, b in bodies if n not in blamed]
    for n, why in dropped.items():
        print(f"not installed {n}: {why}")
    installed = [n for n, _ in bodies]
    for n in installed:
        result = load_result(n)
        assert result is not None
        result["installed"] = True
        (rdir(n) / "result.json").write_text(json.dumps(result, indent=1) + "\n")
    unwrap_installed(installed)
    return installed


def install_retype(names: list[str]) -> list[str]:
    """Replace the register-form part of each passed retype among NAMES by the typed one (the whole part: the
    old body and its static helpers). The old part is kept in build-claude-convert/NAME/old_part.c. A part that
    clashes with its file or does not lay out is left out; returns the installed names."""
    return replace_parts(names, register_parts(), "retype")


def install_idiomatic(names: list[str]) -> list[str]:
    """The same for the passed idiomatic rewrites among NAMES (results in _idiomatic/NAME): the typed part is
    replaced, the old one kept in _idiomatic/NAME/old_part.c."""
    return replace_parts(names, typed_file_parts(), "idiomatic")


def place_parts(names: list[str], home: dict[str, str], code: dict[str, str], files: dict[str, str],
                done: set[tuple[str, str]] | None = None) -> tuple[dict[str, str], dict[str, str], dict[str, str]]:
    """FILES with the part of each of NAMES (in the file home[n]) replaced by code[n]; also the old text of each
    placed part and why each other one is refused. A layout plan reads the whole tree (about 7 s), so the names are
    planned together, and a group with a problem is halved until the names that cause it stand alone. The halves go
    in order, each on the tree the earlier ones left, as one plan per name did (batch 420: 210 names, 25 minutes)."""
    trial, olds, refused = dict(files), {}, {}
    for name in names:
        file = home[name]
        head, parts = layout.parts_of(file, trial[file])
        old = next(p for p in parts if p.owner == name)
        others = set().union(*(defined_names(p.text) for p in parts if p.owner != name))
        _, body = kept_apart([(name, code[name])], others)[0]
        new_text = f"/* ── {name} ── */\n{body}"
        if re.sub(r"\s+", " ", new_text).strip() == re.sub(r"\s+", " ", old.text).strip():
            # the passing attempt is the part as it stands (a model that kept the register form, or a result
            # installed before): installing changes nothing, and the batches 174 and 175 committed only their log
            # rows while reconcile marked these not installed again after every batch
            refused[name] = "the passing attempt is the part as it is in the tree (no change)"
            continue
        olds[name] = old.text
        trial[file] = head + "\n\n".join(new_text if p.owner == name else p.text for p in parts) + "\n"
    if not olds:
        return files, {}, refused
    plan = layout.plan(trial, base=files)
    if not plan.problems and not plan.files:
        return trial, olds, refused
    # a helper's name that a neighbour or another file defines: renamed in the refused part, as install() does. The
    # layout names every clash of the group at once, so this comes before the halves (106 retypes: 2 plans, not 150)
    tried = done if done is not None else set()
    bodies, failed, changed = declash([(n, code[n]) for n in olds], plan.conflicts, tried)
    if changed:
        files_, placed, no = place_parts([n for n, _ in bodies], home, code | dict(bodies), files, tried)
        return files_, placed, refused | failed | no
    if len(olds) == 1:
        name = next(iter(olds))
        return files, {}, refused | {name: failed.get(name) or "; ".join(plan.problems)[:300] or "the layout would move parts"}
    todo, placed = list(olds), {}
    for half in (todo[:len(todo) // 2], todo[len(todo) // 2:]):
        files, more, no = place_parts(half, home, code, files, tried)
        placed |= more
        refused |= no
    return files, placed, refused


def replace_parts(names: list[str], where: dict[str, tuple[str, layout.Part]], mark: str) -> list[str]:
    todo = []
    for n in names:   # every name left out says why (a silent skip once kept 49 results in the stock for 13 batches)
        r = load_result(n)
        why = ("no result" if not r else "not passed" if not r["passed"] else "already installed" if r["installed"]
               else f"not a {mark} result" if not r.get(mark) else "extra entries" if blocked_entries(n)
               else f"no {'register-form' if mark == 'retype' else 'typed'} part in the tree" if n not in where else "")
        if why.startswith("not a "):
            continue   # another install path takes it (cmd_install offers every name to both)
        if why:
            print(f"not installed {n}: {why}")
        else:
            todo.append(n)
    names = []
    for n in sorted(todo):
        file = where[n][0]
        if passed_code(n) is None or file in BLOCKED_FILES:
            print(f"not installed {n}: {'no passing attempt code' if file not in BLOCKED_FILES else file + ' is blocked'}")
        else:
            names.append(n)
    files, placed, refused = place_parts(names, {n: where[n][0] for n in names}, {n: passed_code(n) or "" for n in names},
                                         layout.read_game(game_dir=str(GAME)))
    for name, why in refused.items():
        print(f"not installed {name}: {why}")
    for name, old_text in placed.items():
        (rdir(name) / "old_part.c").write_text(old_text + "\n")
        result = load_result(name)
        assert result is not None
        result["installed"] = True
        (rdir(name) / "result.json").write_text(json.dumps(result, indent=1) + "\n")
    for file in {where[n][0] for n in placed}:
        cformat.write(GAME / file, files[file])
    done = [n for n in todo if (r := load_result(n)) and r["installed"]]
    unwrap_installed(done)
    reexport_idiomatic()
    return done


def reexport_idiomatic() -> None:
    """Drop `static` from every typed function an installed idiomatic result calls from another part (its "exports":
    tools/dispatch_tables.py, the jump-table handlers its switch calls directly). Run after every install and take-out:
    a handler's part put back from an older text brings its `static` back (unwrap.reexport, batch 167)."""
    import unwrap
    # a dispatch result stored again while an earlier one is installed says installed false until the batch puts
    # the new text in, but the switch in the tree still calls those handlers directly: its exports stay
    fns = unwrap.reexport(GAME, OUT / "_idiomatic", lambda r: r.get("installed") or r.get("dispatch"))
    if fns:
        print(f"re-exported for installed idiomatic results: {' '.join(fns)}")


def unwrap_installed(done: list[str]) -> None:
    """A rewrite carries the wrappers of the part it was made from: one made before an unwrap (or whose model
    wrote a call_X the generator then made in register form) brought GUEST_CALL back (object_setAnimation,
    batch 178) and the next batch's unwrap step had to remove it again. A new conversion has the same wrappers
    (batch 205: 4 new parts kept call_ wrappers of callees typed long before). The installed parts get the same
    register-free direct calls here (tools/unwrap.py apply, the checks of its unwrap step); taking a part out
    restores old_part.c or removes the new part, which undoes these too."""
    if not done:
        return
    import unwrap
    fixed = unwrap.apply_checked(done, GAME, store=None)
    if fixed:
        names = " ".join(f"{name} ({len(rec['callees'])})" for name, rec in sorted(fixed.items()))
        print(f"unwrapped after install: {names}")


def uninstall(names: list[str]) -> list[str]:
    """Take the parts of NAMES out of the game files (the lifted originals run again; for a route the suite
    fails on, after bisecting) and mark their results; returns the names taken out."""
    gone: list[str] = []
    for file, text in layout.read_game(game_dir=str(GAME)).items():
        head, parts = layout.parts_of(file, text)
        texts = []
        for p in parts:
            result = load_result(p.owner) if p.owner in names else None
            if result and (result.get("retype") or result.get("idiomatic")) and (rdir(p.owner) / "old_part.c").exists():
                texts.append(cformat.reading((rdir(p.owner) / "old_part.c").read_text()))   # the part as it was again
                gone.append(p.owner)
            elif p.owner in names:
                gone.append(p.owner)
            else:
                texts.append(p.text)
        if len(texts) != len(parts) or any(t != p.text for t, p in zip(texts, parts)):
            cformat.write(GAME / file, head + "\n\n".join(texts) + "\n")
    for n in gone:
        if (result := load_result(n)) is not None:
            result.update(installed=False, passed=False, taken_out="the route suite failed with it installed")
            (rdir(n) / "result.json").write_text(json.dumps(result, indent=1) + "\n")
    return gone


# ── commands ──────────────────────────────────────────────────────────────────────────────────────────────

def band(size: int) -> str:
    return next(label for lo, hi, label in BANDS if lo <= size <= hi)


def retire_stale_idiomatic(name: str) -> bool:
    """A stored idiomatic result that passed, is not installed, and whose winning attempt fails today's idiomatic
    check (the check grew stricter after it passed) moves to result.prev-N.json, so the part is picked again. Before
    2026-12-19 such a result held the part out of every batch (271 of them): the install refused it each time and no
    model ever saw the part again."""
    import ast
    import north_star
    d = OUT / "_idiomatic" / name
    f = d / "result.json"
    if not f.exists():
        return False
    r = json.loads(f.read_text())
    if not r.get("passed") or r.get("installed") in (True, "True") or r.get("taken_out"):
        return False
    w = r.get("winner")
    w = ast.literal_eval(w) if isinstance(w, str) else w
    if isinstance(w, (list, tuple)) and w and w[0] == "dispatch":
        return False
    a = d / f"{w[0]}.attempt{w[1]}.c" if isinstance(w, (list, tuple)) and len(w) == 2 else None
    if a is not None and a.exists() and north_star.idiomatic_text(a.read_text())[0]:
        return False
    k = 1
    while (d / f"result.prev-{k}.json").exists():
        k += 1
    f.rename(d / f"result.prev-{k}.json")
    return True


def pick(args: argparse.Namespace) -> list[Candidate]:
    global IDIOMATIC
    IDIOMATIC = args.idiomatic
    if args.names:
        units = funcindex.lifted_units(funcindex.LIFTED_DIR)
        return [Candidate(n, units[n].hi - units[n].lo, (units[n].asm or "?").split(":")[0], units[n].lo) for n in args.names]
    if args.idiomatic:
        found = [c for c in idiomatic_candidates(args.source, args.prefix, args.max_bytes, args.order) if not blocked_entries(c.name)]
    else:
        found = [c for c in candidates(args.source, args.prefix, args.max_bytes, args.retype, args.order) if not blocked_entries(c.name)]
    if args.idiomatic and not args.redo:
        for c in found:
            retire_stale_idiomatic(c.name)
    if not args.redo:
        found = [c for c in found if not (r := tried(c.name)) or not r["passed"] and args.retry_failed]
    return found[: args.limit] if args.limit else found


def cmd_pick(args: argparse.Namespace) -> None:
    index_sources()
    import north_star
    for c in pick(args):
        why = f"\t{'; '.join(north_star.reasons(c.name))}" if args.reasons else ""
        if args.reasons and not args.idiomatic:
            last, share = north_star.unlock_counts().get(c.name, (0, 0.0))
            why = f"\tunlocks {last} parts ({share:.1f} shares)"
        print(f"{c.name}\t{c.size}\t{c.source}{why}")


def cmd_run(args: argparse.Namespace) -> None:
    global RETYPE, SHOW_EXISTING, IDIOMATIC
    RETYPE, SHOW_EXISTING, IDIOMATIC = args.retype, args.show_existing, args.idiomatic
    index_sources()
    farm._units()    # warm farm's caches before the workers start
    models = backends.ladder(args.models)
    todo = pick(args)
    print(f"{len(todo)} functions, models {models}, difftest {farm.DIFFTEST}", flush=True)
    results: dict[str, dict[str, Any]] = {}
    with futures.ThreadPoolExecutor(args.jobs) as pool:
        jobs = {pool.submit(convert, c.name, models): c for c in todo}
        for job in futures.as_completed(jobs):
            c = jobs[job]
            try:
                r = job.result()
            except Exception as error:   # a failed call or lookup: the function stays open
                print(f"{c.name}: ERROR {error}", flush=True)
                continue
            results[c.name] = r
            how = f"{r['winner'][0]} round {r['winner'][1]}" if r["passed"] else r.get("skipped") or \
                "FAIL " + ",".join(a["failure"] or "-" for a in r["attempts"][-1:])
            print(f"{c.name} ({c.size} B): {how}, {r['tokens']} tokens", flush=True)
    print(f"passed {sum(r['passed'] for r in results.values())} of {len(results)}")
    if args.install:
        names = [n for n, r in results.items() if r["passed"]]
        done = install_idiomatic(names) if args.idiomatic else install_retype(names) if args.retype else install(names)
        print(f"installed {len(done)}: {' '.join(done)}")


def cmd_install(args: argparse.Namespace) -> None:
    global IDIOMATIC
    IDIOMATIC = args.idiomatic
    if args.unwrap:
        import unwrap
        print("installed:", " ".join(unwrap.apply_checked(args.names)))
        return
    if args.struct_sig:
        import struct_sig
        print("installed:", " ".join(struct_sig.apply(args.names)))
        return
    if args.ptrs:
        import ptr_pass
        print("installed:", " ".join(ptr_pass.apply(args.names)))
        return
    if args.casts:
        import cast_pass
        print("installed:", " ".join(cast_pass.apply(args.names)))
        return
    if args.constants:
        import constants_pass
        print("installed:", " ".join(constants_pass.apply(args.names)))
        return
    if args.structs:
        import struct_pass
        print("installed:", " ".join(struct_pass.apply(args.names)))
        return
    index_sources()
    farm._units()
    names = args.names or [p.parent.name for p in (OUT / "_idiomatic" if IDIOMATIC else OUT).glob("*/result.json")]
    if IDIOMATIC:
        print("installed:", " ".join(install_idiomatic(names)))
        return
    done = install_retype(names)
    print("installed:", " ".join(done + install(names)))


def cmd_finish(args: argparse.Namespace) -> None:
    """After a retype batch passed the suite: take the retyped functions out of the queue, write the lint baseline."""
    done = {p.parent.name for p in OUT.glob("*/result.json")
            if (r := json.loads(p.read_text())).get("retype") and r["installed"]}
    path = ROOT / "tools" / "abi" / "retype_queue.tsv"
    lines = path.read_text().splitlines()
    kept = [l for l in lines if l.startswith("#") or l.split("\t")[0] not in done]
    path.write_text("\n".join(kept) + "\n")
    print(f"{len(lines) - len(kept)} rows out of the retype queue")
    baseline = ROOT / "tools" / "abi" / "lint_baseline.json"
    run = subprocess.run([sys.executable, str(ROOT / "tools" / "abi" / "lint.py"), "--write-baseline", str(baseline)],
                         capture_output=True, text=True, timeout=900)
    print((run.stdout + run.stderr).strip()[-400:])


def cmd_uninstall(args: argparse.Namespace) -> None:
    """Take parts out (each step's own way), then keep the exports of installed idiomatic results (a part put back
    from its old text can bring back the `static` of a function a jump-table switch calls)."""
    _uninstall(args)
    reexport_idiomatic()


def _uninstall(args: argparse.Namespace) -> None:
    global IDIOMATIC
    if args.unwrap:
        import unwrap
        print("taken out:", " ".join(unwrap.restore(args.names)))
        return
    if args.struct_sig:
        import struct_sig
        print("taken out:", " ".join(struct_sig.restore(args.names)))
        return
    if args.ptrs:
        import ptr_pass
        print("taken out:", " ".join(ptr_pass.restore(args.names)))
        return
    if args.casts:
        import cast_pass
        print("taken out:", " ".join(cast_pass.restore(args.names)))
        return
    if args.constants:
        import constants_pass
        print("taken out:", " ".join(constants_pass.restore(args.names)))
        return
    if args.structs:
        import struct_pass
        print("taken out:", " ".join(struct_pass.restore(args.names)))
        return
    IDIOMATIC = args.idiomatic
    print("taken out:", " ".join(uninstall(args.names)))


def cmd_report(args: argparse.Namespace) -> None:
    rows = [json.loads(p.read_text()) for p in sorted(OUT.glob("*/result.json"))]
    units = funcindex.lifted_units(funcindex.LIFTED_DIR)
    size = {r["name"]: units[r["name"]].hi - units[r["name"]].lo for r in rows if r["name"] in units}
    print(f"{len(rows)} attempted, {sum(r['passed'] for r in rows)} passed, {sum(r['installed'] for r in rows)} installed")
    by_model: dict[str, list[dict[str, Any]]] = {}
    for r in rows:
        for a in r["attempts"]:
            by_model.setdefault(a["model"], []).append(a)
    for model, calls in sorted(by_model.items()):
        print(f"{model}: {len(calls)} calls, {sum(a['tokens'] for a in calls)} tokens "
              f"(in {sum(a.get('input', 0) + a.get('cache_write', 0) for a in calls)}, out {sum(a.get('output', 0) for a in calls)}, "
              f"cache reads {sum(a.get('cache_read', 0) for a in calls)}), passed {sum(a['passed'] for a in calls)}, "
              f"${sum(a.get('cost_usd') or 0 for a in calls):.2f} at list price")
    print("by size band (all calls of a function): functions, passed, mean tokens")
    for lo, hi, label in BANDS:
        group = [r for r in rows if lo <= size.get(r["name"], -1) <= hi]
        if group:
            print(f"  {label}: {len(group)}, {sum(r['passed'] for r in group)}, {sum(r['tokens'] for r in group) // len(group)}")
    if rows:
        print(f"mean tokens per function {sum(r['tokens'] for r in rows) // len(rows)}")
    fails: dict[str, int] = {}
    for r in rows:
        if not r["passed"]:
            kind = r["attempts"][-1]["failure"] if r["attempts"] else "skipped"
            fails[kind] = fails.get(kind, 0) + 1
    print("failures by first failing check of the last attempt:", fails or "none")
    model_table(rows, size)


def fate(r: dict[str, Any]) -> str:
    """What became of a passing result: installed, stock (not tried yet), or taken out by the preserves check,
    the gate or the route suite; 'open' while a bisect has it out."""
    if r.get("installed"):
        return "installed"
    why = r.get("taken_out") or ""
    if not why:
        return "stock"
    if why == "bisect" or "reconverted" in why:   # mid-bisect, or a reconverted earlier culprit not yet tried
        return "open"
    if why.startswith("farm.test preserves"):
        return "preserves"
    if why.startswith("gate"):
        return "gate"
    return "suite"   # 'hangs or differs on routes ...', 'held ...', 'the route suite failed ...'


def model_table(rows: list[dict[str, Any]], size: dict[str, int]) -> None:
    """Per model and size band: how often the model's first try passes farm.test, what a pass costs, and how
    its passing results fared in the batches (survival = installed / (installed + taken out)). The model of a
    result is the one that won it; its cost counts every call the function took."""
    print("by model and size band: tried, farm pass %, $ per pass, results won: installed / taken out by "
          "preserves, gate, suite (stock), survival %, $ per installed")
    for lo, hi, label in BANDS:
        group = [r for r in rows if lo <= size.get(r["name"], -1) <= hi]
        models = sorted({a["model"] for r in group for a in r["attempts"]})
        for m in models:
            tried = [r for r in group if r["attempts"] and r["attempts"][0]["model"] == m]
            first_pass = sum(1 for r in tried if any(a["passed"] for a in r["attempts"] if a["model"] == m))
            calls = [a for r in group for a in r["attempts"] if a["model"] == m]
            cost = sum(a.get("cost_usd") or 0 for a in calls)
            passes = sum(a["passed"] for a in calls)
            won = [r for r in group if r.get("winner") and r["winner"][0] == m]   # a taken-out result keeps its winner
            f: dict[str, int] = {}
            for r in won:
                f[fate(r)] = f.get(fate(r), 0) + 1
            out = f.get("preserves", 0) + f.get("gate", 0) + f.get("suite", 0)
            inst = f.get("installed", 0)
            # decided results only: a stock result's cost has no outcome yet and would inflate the figure
            won_cost = sum(a.get("cost_usd") or 0 for r in won if fate(r) not in ("stock", "open") for a in r["attempts"])
            surv = f"{100 * inst / (inst + out):.0f}%" if inst + out else "-"
            per_inst = f"${won_cost / inst:.3f}" if inst else "-"
            print(f"  {label:<9} {m:<6} tried {len(tried):>5}, first-model pass "
                  f"{100 * first_pass / len(tried) if tried else 0:>3.0f}%, ${cost / passes if passes else 0:.3f}/pass, "
                  f"won {len(won):>5}: {inst} / {f.get('preserves', 0)}, {f.get('gate', 0)}, {f.get('suite', 0)} "
                  f"({f.get('stock', 0)}), survival {surv}, {per_inst}/installed")


def cmd_batch(args: argparse.Namespace) -> None:
    import claude_batch
    claude_batch.main(args)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name, fn in (("run", cmd_run), ("pick", cmd_pick)):
        p = sub.add_parser(name)
        p.add_argument("names", nargs="*")
        p.add_argument("--source")
        p.add_argument("--prefix")
        p.add_argument("--max-bytes", type=int, default=400)
        p.add_argument("--limit", type=int, default=0)
        p.add_argument("--redo", action="store_true", help="also functions that already have a passing result")
        p.add_argument("--retype", action="store_true", help="the executed register-form bodies, not lifted functions")
        p.add_argument("--idiomatic", action="store_true", help="the executed typed parts that fail idiomatic(), rewritten")
        p.add_argument("--retry-failed", action="store_true", help="also functions that failed before")
        p.add_argument("--order", choices=("unlock", "address"), default="unlock",
                       help="new and idiomatic picks: the functions whose conversion unlocks the most callers first "
                            "(north_star.unlock_counts()), or by address")
        p.set_defaults(fn=fn)
        if name == "pick":
            p.add_argument("--reasons", action="store_true", help="idiomatic: a column with the criteria each part breaks")
        if name == "run":
            p.add_argument("--models", default=",".join(DEFAULT_MODELS))
            p.add_argument("-j", "--jobs", type=int, default=4)
            p.add_argument("--install", action="store_true")
            p.add_argument("--show-existing", action="store_true", help="retype: the register body goes in the prompt")
    p = sub.add_parser("recheck", help="test the stored attempts of failed functions again (after a harness fix; no model)")
    p.add_argument("names", nargs="*", help="default: every failed function with captured calls")
    p.add_argument("--taken-out", action="store_true", help="instead the results a gate took out of a batch, on today's tree")
    p.add_argument("--passed", action="store_true", help="instead the passing results that are not installed yet: one that "
                   "fails today's test is marked failed")
    p.add_argument("-j", "--jobs", type=int, default=4)
    p.set_defaults(fn=cmd_recheck)
    p = sub.add_parser("install")
    p.add_argument("names", nargs="*")
    p.add_argument("--idiomatic", action="store_true", help="the idiomatic rewrites (build-claude-convert/_idiomatic)")
    p.add_argument("--unwrap", action="store_true", help="the parts whose wrappers become direct calls (tools/unwrap.py)")
    p.add_argument("--structs", action="store_true", help="the parts rewritten to struct access (tools/struct_pass.py)")
    p.add_argument("--struct-sig", action="store_true", help="the parts whose parameters became struct pointers (tools/struct_sig.py)")
    p.add_argument("--casts", action="store_true", help="the parts that lost redundant casts (tools/cast_pass.py)")
    p.add_argument("--ptrs", action="store_true", help="the parts whose pointer-field uses were rewritten (tools/ptr_pass.py)")
    p.add_argument("--constants", action="store_true", help="the parts whose numbers got names (tools/constants_pass.py)")
    p.set_defaults(fn=cmd_install)
    p = sub.add_parser("finish")
    p.set_defaults(fn=cmd_finish)
    p = sub.add_parser("uninstall")
    p.add_argument("names", nargs="+")
    p.add_argument("--idiomatic", action="store_true", help="the idiomatic rewrites (build-claude-convert/_idiomatic)")
    p.add_argument("--unwrap", action="store_true", help="the unwrapped parts (build-claude-convert/_unwrap)")
    p.add_argument("--structs", action="store_true", help="the parts rewritten to struct access (build-claude-convert/_structs)")
    p.add_argument("--struct-sig", action="store_true", help="the parts whose parameters became struct pointers (build-claude-convert/_structsig)")
    p.add_argument("--casts", action="store_true", help="the parts that lost redundant casts (build-claude-convert/_casts)")
    p.add_argument("--ptrs", action="store_true", help="the parts whose pointer-field uses were rewritten (build-claude-convert/_ptrs)")
    p.add_argument("--constants", action="store_true", help="the parts whose numbers got names (build-claude-convert/_constants)")
    p.set_defaults(fn=cmd_uninstall)
    p = sub.add_parser("report")
    p.set_defaults(fn=cmd_report)
    p = sub.add_parser("batch", help="one batch end to end: convert, install, gate, suite, bisect, commit, log row")
    p.add_argument("--retype", type=int, default=0, help="convert this many executed register-form bodies")
    p.add_argument("--idiomatic", type=int, default=0, help="rewrite this many executed typed parts that fail idiomatic()")
    p.add_argument("--idiomatic-names", help="FILE of part names (one per line, in order): the first --idiomatic N of them that are not "
                   "rewritten yet are rewritten instead of the picked ones (prompts get build-claude-convert/_idiomatic/hints.tsv)")
    p.add_argument("--new", type=int, default=0, help="convert this many executed lifted-only functions")
    p.add_argument("--schedule", action="store_true", help="tools/scheduler.py: --new and --retype keep their counts; the "
                   "idiomatic parts are chosen by the plan (no part whose LD/ST base is of a kind installing below 20%% is "
                   "sent to a model; the rest go by their kind's measured rate; a failed rewrite whose code changed is "
                   "tried again), as many as the token budget of the three counts leaves")
    p.add_argument("--unwrap", type=int, default=0, help="make this many parts call their typed callees directly (tools/unwrap.py; no model)")
    p.add_argument("--structs", type=int, default=0, help="rewrite this many typed parts from LD/ST and named offsets to struct access "
                   "(tools/struct_pass.py; no model; each part passes farm.py's test first)")
    p.add_argument("--struct-sig", type=int, default=0, dest="struct_sig", help="retype this many functions' `u32 p_addr` parameters to `T *p`, "
                   "with every caller, prototype and wrapper (tools/struct_sig.py; no model; each part passes farm.py's test first)")
    p.add_argument("--ptr-pass", type=int, default=0, dest="ptr_pass", help="take the numeric uses off struct pointer fields in groups of "
                   "parts totalling about this many (tools/ptr_pass.py; no model; GBA object identical per part, each part passes farm.py's test "
                   "first; the batch then regenerates the header: tools/header_sync.py)")
    p.add_argument("--casts", type=int, default=0, help="remove casts and conversions that change nothing from this many typed parts "
                   "(tools/cast_pass.py; no model; the GBA object is identical per part and each part passes farm.py's test first)")
    p.add_argument("--constants", type=int, default=0, help="name the numbers of this many typed parts "
                   "(tools/constants_pass.py; no model; the value is the same and each part passes farm.py's test first)")
    p.add_argument("--source", default="auto", help="for --new: a bn6f .s file, a comma list, or auto (most candidates first)")
    p.add_argument("--stock", type=int, default=0, help="install up to this many results that passed earlier and were never installed")
    p.add_argument("--names", nargs="*", default=[], help="named functions (a passing result is reused, a taken-out one put back)")
    p.add_argument("--names-file", help="the same, one name per line")
    p.add_argument("--max-bytes", type=int, default=400)
    p.add_argument("--order", choices=("unlock", "address"), default="unlock", help="see pick --order")
    p.add_argument("-j", "--jobs", type=int, default=8)
    p.add_argument("--models", default=",".join(DEFAULT_MODELS), help="the Claude rungs, tried in order")
    p.add_argument("--codex", default="", help="subscription rungs, a comma list of codex: and opencode: rungs "
                   "(tools/models.py, e.g. codex:gpt-6.3-astra:low,opencode:glm-5.4), tried first in that order, each "
                   "while its own meters have room; with Claude out of room the batch runs on them alone")
    p.add_argument("--plan-only", action="store_true", help="plan one batch, print it, save no state (the mechanical steps still write their results/ files)")
    p.add_argument("--plan-workers", type=int, default=0, help="processes that prepare the mechanical steps' candidates (default: cores - 2; 1: one by one)")
    p.add_argument("--no-reuse", action="store_true", help="prepare candidates again even when a passed result of the same text exists")
    p.add_argument("--batches", type=int, default=1, help="batches to run one after the other")
    p.add_argument("--blocked", default="", help="laid-out files nothing is installed into (taken from HEAD for the suite)")
    p.set_defaults(fn=cmd_batch)
    args = ap.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
