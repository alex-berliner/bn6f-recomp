#!/usr/bin/env python3
"""Jump-table dispatchers as plain C (ROADMAP stage 4d): a `switch` that calls the handlers' typed functions.

  tools/dispatch_tables.py stats                 the inventory: tables, the parts that dispatch through them, why not eligible
  tools/dispatch_tables.py show TABLE|PART       one table or part: its ROM words, handlers, verdict, and the rewrite
  tools/dispatch_tables.py pilot [--write] [--limit N] [-j J] [--names FILE]
                                                 rewrite the eligible parts, check each (farm.py's test, the idiomatic
                                                 check), check them all on a scratch copy (compile, preserves, leftovers);
                                                 --write stores the ones that pass for the batch (see "Results")
  tools/dispatch_tables.py test                  the unit tests (tools/test_dispatch_tables.py)

No model. A dispatcher reads a handler address from a ROM jump table (cport/include/bn6f_data.h, tools/data_types.py)
and calls it through a register-form helper:

    static void call_phase_handler(u32 phase, u32 handler) { R0 = phase; R1 = handler; GUEST_CALL_ADDR(handler); }
    static void run_phase(BattleObject *object) {
        u32 phase = object->CurPhase;
        u32 handler = off_80BF9C4[phase / sizeof(*off_80BF9C4)];
        call_phase_handler(phase, handler);
    }

GUEST_CALL_ADDR runs the handler's `Next` adapter, which, for a typed handler, is one statement
(`R5 = handler_run(G(AIAttackVars, R7), R5, R2);`). The pilot puts those statements in a `switch` and makes them
C: a register the helper set (`R0 = phase`) is that C value; any other register the handler reads still holds the
value it had when the dispatcher's adapter was entered (nothing before the call writes a guest register: checked),
so the dispatcher's typed function takes it as a parameter and its adapter passes it (`G(AIAttackVars, R7)`, `R2`).

    enum { RUN_SUB_80BF9DC = 0, RUN_SUB_80BF9F0 = 4 };     /* byte offsets into off_80BF9C4 */
    switch (phase) {
    case RUN_SUB_80BF9DC: phase_wait(object); break;
    case RUN_SUB_80BF9F0: phase_destroy(object); break;
    default: call_phase_handler(phase, off_80BF9C4[phase / sizeof(*off_80BF9C4)]); break;
    }

The `default:` depends on what an index outside the table would do in the original. The case order comes from the
table's ROM words (bn6f/bn6f.gba) and is checked against them (`cases_match_rom`).
  - No bound check, and the ROM word right after the table is not a function's address (`Table.after_is_code`: odd,
    and `word & ~1` starts a function of the lifted units; usually it is the code that follows the table): an index
    past the table, or a byte offset that is not a multiple of 4, would jump into data and crash the original, so it
    is out of the domain (tools/abi/jump_tables.py says the same for the difftest). A statement-form dispatcher gets
    `default: break;` with a comment naming the ROM word, and the helper goes when nothing else in the part uses it:

        default:   /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code
                      that follows the table (ROM word 0x46f746f7) */
            break;

  - Otherwise (a bound check, a word after the table that is a function's address, or a dispatcher that hands a
    value on: return, assign, a carried register): the default is what the part did before. It reads the table and
    calls through the helper (no value is invented); the comment says whether the original checks the index.
A part whose earlier switch is installed is rebuilt from the text that switch replaced (IDIOM/NAME/dispatch.base.c,
else old_part.c), when the tree still holds that switch (`rebuild_base`).

Eligible (the pilot; anything else is not eligible, with the reason `stats` counts):
  - the part reads one jump table of 8 entries or fewer (larger ones need the typedef or context-struct forms of
    ROADMAP 4d: counted), through one register-form helper (saves, `Rn = param;`, GUEST_CALL_ADDR, restores, `return
    Rn;`) called once from a typed function F, F called once from the part's adapter;
  - the handler address is `off_X[i]` (or a local set to it and used only by the call), i a plain variable (an
    element index) or `v / sizeof(*off_X)` (a byte offset: the cases are the multiples of 4, anything else takes the
    default), not assigned after its declaration;
  - the part is run by a route, has captured calls (build-snapshots/NAME) and its typed code is rewritten()
    (north_star): the check is the idiomatic step's;
  - every handler has a typed function behind a thin adapter (unwrap.callees with struct-pointer arguments) that
    uses no guest state, followed through every function it calls (a static one in its own file first; a name
    defined in several files that are not its own counts as guest state). unwrap.uses_guest misses a handler
    reached through a static helper whose name is defined in more than one file;
  - before the call, neither the adapter (statements before the call of F) nor F (any call in F) writes a guest
    register; a pointer handed to a handler is never one the helper computes;
  - every register a handler's adapter (or the helper's `Rn = v`) leaves is unobserved by the part's entries'
    callers (unwrap.unobserved: free in the lifted contract, or the entry sets it), or is the one value the
    dispatcher hands on (the helper's `return Rn`, or F's new result when F ends with the call); flags likewise.
Rewrite: the switch replaces the helper call, the table read goes into the default, F gets the new parameters
(and a u32 result when it carries a register out), the adapter passes them (and sets the register), the
handlers' typed functions lose `static` and get a prototype in the part (as unwrap.apply does).

Results (pilot --write): build-claude-convert/_idiomatic/NAME/result.json (passed, winner ["dispatch", 1],
idiomatic, installed false, "exports": [[file, function]...] for claude_convert to drop `static`), the attempt
dispatch.attempt1.c, the part it starts from dispatch.base.c, the switch in the tree when a new attempt replaces an
installed one dispatch.installed.c, the old result kept as result.before-dispatch.json, and the names in
build-claude-convert/_idiomatic/dispatch-pilot.names; install: `claude_convert.py batch --idiomatic N
--idiomatic-names build-claude-convert/_idiomatic/dispatch-pilot.names --stock 0 --batches 1`. A stored result that
replaces an installed switch says installed false; claude_convert.reexport_idiomatic keeps its handlers exported.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import dataclasses
import functools
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    if str(ROOT / sub) not in sys.path:
        sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402

GAME = ROOT / "cport" / "src" / "game"
HEADER = ROOT / "cport" / "include" / "bn6f_data.h"
IDIOM = ROOT / "build-claude-convert" / "_idiomatic"
NAMES = IDIOM / "dispatch-pilot.names"
SNAPSHOTS = ROOT / "build-snapshots"
MAX_SWITCH = 8                     # ROADMAP 4d: a switch for 8 entries or fewer
# tools/dispatch_direct.py (2026-12-22): every dispatcher, not only the ones a route runs, tables up to 40 entries, and
# handlers that still make guest calls of their own (tools/abi/preserves.py names the entries where that shows).
WIDE = False
MAX_WIDE = 40
OWN_INDEX = "@own index@"          # in a call of the switch: the table index of its own case
JUMP_TABLE = re.compile(r"^#define (\w+) \(\(const u32 \*\)\(uintptr_t\)A_\w+\)\s*/\* 0x([0-9A-Fa-f]{8}) jump table, (\d+) entr", re.M)
REG = r"(?:R(?:[0-9]|1[0-2])|LR)"
GUEST_WRITE = re.compile(r"\b(?:R(?:[0-9]|1[0-2])|SP|LR)\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)|\bSET_FLAGS_|\bcpu\.\w+\s*=(?!=)"
                         r"|\bGUEST_CALL|\bswi_call\b|&R(?:[0-9]|1[0-2])\b|\bRETURN_TO_CALLER\b")
GUEST_ANY = re.compile(r"\b(?:R(?:[0-9]|1[0-2])|SP|LR)\b|\b(?:ZERO|CARRY|NEGATIVE|OVERFLOW)_FLAG\(|\bSET_FLAGS_"
                       r"|\bGUEST_CALL|\bswi_call\b|\bRETURN_TO_CALLER\b|\bcpu\.")
NOT_CALLS = {"if", "while", "for", "switch", "return", "sizeof", "G", "LD8", "LD16", "LD32", "LDS8", "LDS16", "ST8", "ST16",
             "ST32", "u8", "u16", "u32", "s8", "s16", "s32", "bool", "uintptr_t", "defined"}


# ── the tables: names, ROM words, handlers ──────────────────────────────────────────────────────────────────

@dataclasses.dataclass
class Table:
    name: str
    address: int
    count: int
    words: list[int]
    handlers: list[str | None]      # the function at each word (None: no function starts there)
    after: int = 0                  # the ROM word right after the last entry
    after_is_code: bool = True      # it is a Thumb address (odd) where a known function starts


def tables() -> dict[str, Table]:
    """Every jump table bn6f_data.h declares, with its ROM words and the function each one names."""
    import data_types
    rom = data_types.rom()
    names, _ = data_types.elf_symbols()
    units = lifted_units()
    at: dict[int, list[str]] = collections.defaultdict(list)
    for n, a in names.items():
        at[a].append(n)
    out = {}
    found = [(m[1], int(m[2], 16), int(m[3])) for m in JUMP_TABLE.finditer(HEADER.read_text())]
    if WIDE:
        found += undeclared_tables({n for n, _, _ in found}, names, at, units, rom)
    for name, addr, count in found:
        off = addr - data_types.ROM_BASE
        words = [int.from_bytes(rom[off + 4 * i: off + 4 * i + 4], "little") for i in range(count)]
        handlers = []
        for w in words:
            cands = sorted(at.get(w & ~1, []), key=lambda n: (n not in units, n.startswith("loc_"), n))
            handlers.append(cands[0] if cands and cands[0] in units else None)
        end = off + 4 * count
        after = int.from_bytes(rom[end:end + 4], "little") if end + 4 <= len(rom) else 0
        starts = at.get(after & ~1, [])
        is_code = bool(after & 1) and data_types.ROM_BASE <= after < data_types.ROM_BASE + len(rom) \
            and any(n in units for n in starts)
        out[name] = Table(name, addr, count, words, handlers, after, is_code)
    return out


def undeclared_tables(known: set[str], names: dict[str, int], at: dict[int, list[str]], units: dict, rom: bytes) -> list[tuple[str, int, int]]:
    """Tables the header leaves out: labels the game files read a handler from, whose ROM words are all code addresses
    of functions up to the next label. (name, address, entries)"""
    import data_types
    used = set(re.findall(r"\bA_((?:off|jt)_[0-9A-Fa-f]{7})\b", "".join(f.read_text(errors="replace") for f in GAME.rglob("*.c"))))
    starts = sorted(at)
    out = []
    for n in sorted(used - known):
        addr = names.get(n)
        if addr is None or addr % 4 or not data_types.ROM_BASE <= addr < data_types.ROM_BASE + len(rom):
            continue
        end = starts[bisect.bisect_right(starts, addr)] if addr < starts[-1] else addr
        words = [int.from_bytes(rom[a - data_types.ROM_BASE: a - data_types.ROM_BASE + 4], "little") for a in range(addr, end - 3, 4)]
        while words and words[-1] == 0:
            words.pop()        # padding before the next label
        if words and all(w & 1 and any(x in units for x in at.get(w & ~1, [])) for w in words):
            out.append((n, addr, len(words)))
    return out


_UNITS: dict = {}


def lifted_units() -> dict:
    if not _UNITS:
        import funcindex
        _UNITS.update(funcindex.lifted_units(funcindex.LIFTED_DIR))
    return _UNITS


def table_pointers(tbls: dict[str, Table]) -> dict[str, str]:
    """Data labels whose ROM word is the address of a jump table (a table reached through a table, or the literal
    word a dispatcher loads it with: `off_80ED758: .word off_80ED75C`): label -> the table."""
    import data_types
    rom = data_types.rom()
    by_addr = {t.address: t.name for t in tbls.values()}
    out = {}
    elf, _ = data_types.elf_symbols()
    for label, addr in {**elf, **data_types.label_addresses()}.items():
        off = addr - data_types.ROM_BASE
        if 0 <= off and off + 4 <= len(rom) and addr % 4 == 0:
            w = int.from_bytes(rom[off:off + 4], "little")
            if w in by_addr and label not in tbls:
                out[label] = by_addr[w]
    return out


def cases_match_rom(table: Table, cases: list[tuple[int, str]]) -> bool:
    """CASES (selector, handler) against the ROM: entry i of the table is the handler's address with the Thumb bit."""
    import data_types
    names, _ = data_types.elf_symbols()
    rom = data_types.rom()
    off = table.address - data_types.ROM_BASE
    for i, (_, h) in enumerate(cases):
        w = int.from_bytes(rom[off + 4 * i: off + 4 * i + 4], "little")
        if h not in names or names[h] | 1 != w:
            return False
    return len(cases) == table.count


# ── the tree: functions, handlers ───────────────────────────────────────────────────────────────────────────

@dataclasses.dataclass
class Handler:
    entry: str                 # the register entry in the table
    typed: str                 # its typed function
    file: str
    static: bool
    rettype: str
    params: list[str]          # `AIAttackVars *vars`, `u32 obj`
    args: list[str]            # the adapter's arguments: `G(AIAttackVars, R7)`, `R5`
    dest: int | None           # the register the adapter sets from the result
    flags: bool                # the adapter sets flags (SET_FLAGS_*)
    out: dict = dataclasses.field(default_factory=dict)       # WIDE: register -> its value after the adapter, over the
                                                              # entry registers and `result` (tools/adapters.py)
    locals: list = dataclasses.field(default_factory=list)    # WIDE: `u32 left_r1 = R1;`, what the typed function fills


class Context:
    """What the analysis reads once: lint's functions, the handlers' typed functions, the routes, the tables."""

    def __init__(self, game: Path = GAME, quick: bool = False):
        import lint
        import unwrap
        self.game = game
        self.fns = lint.lint([str(game)], reading=True)
        self.by_file: dict[tuple[str, str], list] = collections.defaultdict(list)
        self.by_name: dict[str, list] = collections.defaultdict(list)
        for f in self.fns:
            if f.kind != "file":
                self.by_file[(f.file, f.name)].append(f)
                self.by_name[f.name].append(f)
        self.callees = unwrap.callees(game)
        self.tables = tables()
        self.pointers = table_pointers(self.tables)
        self.parts = unwrap.parts_by_file(game)
        self.executed = set() if quick else unwrap.executed()
        self.texts = {f: cformat.read(game / f) for f in self.parts}
        self._guest: dict[tuple[str, str], str | None] = {}

    def handler(self, entry: str) -> Handler | str:
        """The handler ENTRY's typed function, or why it has none a switch can call."""
        import unwrap
        c = self.callees.get(entry)
        if c is None:
            adapters = [f for f in self.by_name.get(entry, []) if f.kind == "adapter"]
            return f"{entry} has no typed function behind a thin adapter" + ("" if adapters else " (lifted only)")
        calls = [s for s in c.statements if not s.startswith("SET_FLAGS")]
        if not calls:
            return self.symbolic_handler(entry, c)
        m = re.fullmatch(r"(?:R(\d+) = )?(\w+)\((.*)\);", calls[0])
        args = [a.strip() for a in re.findall(r"G\(\w+, R\d+\)|R\d+", m[3])]
        pm = re.fullmatch(rf"({unwrap.PRIMITIVE}(?: \*+| )){re.escape(c.typed)}\((.*)\)", c.prototype)
        if not pm:
            return f"{entry}: no prototype of {c.typed}"
        params = unwrap.split_params(pm[2])
        if len(params) != len(args):
            return f"{entry}: the adapter's arguments do not match {c.typed}'s parameters"
        if "*" in pm[1]:
            return f"{entry}: {c.typed} returns a pointer"
        if c.guest and (not WIDE or not self.takes_ok(c)):
            return f"{entry}: {c.typed} uses guest state"
        if not WIDE and c.writes:        # unwrap's rule for the 4b relaxations (guest_writer): the typed function leaves guest state alone
            return f"{entry}: {c.typed} changes guest state (unwrap.touches_guest)"
        why = None if WIDE else self.guest_use(c.file, c.typed)
        if why:
            return f"{entry}: {why}"
        return Handler(entry, c.typed, c.file, c.static, pm[1].strip(), params, args,
                       int(m[1]) if m[1] else None, len(calls) != len(c.statements))

    @staticmethod
    def takes_ok(c) -> bool:
        """Whether the registers the typed function of C reads itself are known, no flags, and not set by C's own adapter.
        The switch may call it then, where the dispatch helper that goes away sets none of them (analyse())."""
        before = set(getattr(c.symbolic, "before", None) or ())
        return bool(c.takes) and all(re.fullmatch(r"R\d+", r) for r in c.takes) and not before & c.takes

    def symbolic_handler(self, entry: str, c) -> Handler | str:
        """The handler ENTRY whose adapter is more than `[R0 =] typed(R0, ...);` (a result struct, several registers)."""
        a = c.adapter
        if not WIDE or a is None:
            return f"{entry} has no typed function behind a thin adapter it can read"
        if c.guest and (not WIDE or not self.takes_ok(c)):
            return f"{entry}: {c.typed} uses guest state"
        import unwrap
        typed = c.new_name or c.typed
        pm = re.fullmatch(rf"(.*?)\b{re.escape(typed)}\((.*)\)", c.prototype)
        return Handler(entry, typed, c.file, c.static, pm[1].strip(), unwrap.split_params(pm[2]), a.args, None,
                       any(x is not None for x in (a.nz, a.cv, a.c)), dict(a.out), list(a.outs))

    def resolve(self, file: str, name: str) -> list:
        """The definitions a call of NAME from FILE reaches: a static one of FILE, else the non-static ones; every
        definition when neither (unknown: all are checked)."""
        own = [f for f in self.by_file.get((file, name), []) if f.kind not in ("file",)]
        if own:
            return own
        glob = [f for f in self.by_name.get(name, []) if not f.static]
        return glob or self.by_name.get(name, [])

    def guest_use(self, file: str, name: str) -> str | None:
        """Why the function NAME of FILE, or a function it calls (transitively), reads or writes guest state, or
        None. Conservative: a Next adapter or a call through a code address counts."""
        key = (file, name)
        if key in self._guest:
            return self._guest[key]
        self._guest[key] = None            # a recursion ends here; the answer is set below
        why = None
        for f in self.resolve(file, name):
            if f.kind in ("next", "adapter"):
                why = f"{name} is a register entry"
                break
            if GUEST_ANY.search(f.text):
                why = f"{f.name} ({f.file}) uses guest state" if f.name != name else f"{name} uses guest state"
                break
            for c in sorted(set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", f.text)) - NOT_CALLS - {name}):
                if c in self.by_name:
                    sub = self.guest_use(f.file, c)
                    if sub:
                        why = f"{name} calls {sub}" if not sub.startswith(name) else sub
                        break
            if why:
                break
        self._guest[key] = why
        return why


# ── one part: the helper, the call site, the adapter ────────────────────────────────────────────────────────

@dataclasses.dataclass
class Helper:
    name: str
    ret: str                          # void | u32
    params: list[str]
    sets: dict[int, str]              # register -> the parameter it gets, or a constant (`A_eStruct200BC30`)
    restored: set[int]
    target: str                       # the parameter GUEST_CALL_ADDR calls
    returns: int | None               # `return Rn;`, or `return G(T, Rn);` with ret `T *`
    span: tuple[int, int]             # its definition in the part text (from the return type to the closing brace)
    left: dict[int, str] = dataclasses.field(default_factory=dict)     # WIDE: register -> the value it is set to after the call


@dataclasses.dataclass
class Plan:
    part: str
    file: str
    table: str
    entries: int
    reason: str = ""                  # empty: eligible
    kind: str = ""                    # the reason's class, for counts
    text: str = ""                    # the rewritten part
    exports: list = dataclasses.field(default_factory=list)   # (file, typed function) that lose `static`
    handlers: list = dataclasses.field(default_factory=list)  # (selector, handler entry, typed function)
    new_params: list = dataclasses.field(default_factory=list)
    carry: str = ""                   # the register F now returns
    helper: str = ""                  # the register-form helper the default path keeps
    empty_default: bool = False       # the default does nothing (an index past the table is out of the domain)
    rebuilt: bool = False             # the part held a switch of an earlier run: rebuilt from the text it replaced
    base: str = ""                    # the part text the rewrite starts from (IDIOM/NAME/dispatch.base.c)
    installed: str = ""               # rebuilt: the part in the tree (the earlier switch)
    bound_check: bool = False


class NotEligible(Exception):
    def __init__(self, kind: str, why: str = ""):
        super().__init__(why or kind)
        self.kind = kind
        self.why = why or kind


def strip(text: str) -> str:
    import lint
    return lint.strip(text)[0]


def matching(text: str, open_at: int) -> int:
    """The index of the bracket closing the one at OPEN_AT."""
    pairs = {"(": ")", "[": "]", "{": "}"}
    want, depth = pairs[text[open_at]], 0
    for i in range(open_at, len(text)):
        if text[i] == text[open_at]:
            depth += 1
        elif text[i] == want:
            depth -= 1
            if depth == 0:
                return i
    raise NotEligible("unbalanced brackets")


def split_args(text: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in text:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def functions_of(file: str, text: str) -> list:
    import lint
    return [f for f in lint.scan_file(file, text) if f.kind != "file"]


def parse_helper(f, text: str, code: str) -> Helper:
    """The register-form helper F (a function with GUEST_CALL_ADDR) of the part TEXT (CODE: comments blanked)."""
    if WIDE:
        return parse_wide_helper(f, code)
    head = code[:f.body[0]]
    sig = re.search(rf"(?:^|\n)((?:static\s+)?(?:inline\s+)?(void|u32)\s+{re.escape(f.name)}\s*\(([^)]*)\)\s*)$", head)
    if not sig:
        raise NotEligible("helper not the register-form shape", f"{f.name}: its signature is not `void|u32 {f.name}(u32 ...)`")
    params = [p.split()[-1].lstrip("*") for p in split_args(sig[3]) if p != "void"]
    if not all(re.fullmatch(r"(?:u32 |[A-Z]\w* \*)\w+", " ".join(p.split())) for p in split_args(sig[3]) if p != "void"):
        raise NotEligible("helper not the register-form shape", f"{f.name}: a parameter is not u32")
    body = code[f.body[0] + 1:f.body[1]]
    stmts = [" ".join(s.split()) for s in body.split(";")]
    if stmts and stmts[-1] == "":
        stmts.pop()
    saves: dict[str, str] = {}
    sets: dict[int, str] = {}
    restored: set[int] = set()
    target, returns, called = None, None, False
    for s in stmts:
        if not called and (m := re.fullmatch(rf"u32 (\w+ = {REG}(?:, \w+ = {REG})*)", s)):
            for d in m[1].split(", "):
                v, r = d.split(" = ")
                saves[v] = r
        elif not called and (m := re.fullmatch(r"R(\d+) = (?:\(u32\))?(?:\(uintptr_t\))?(\w+)", s)) and (m[2] in params or re.fullmatch(r"A_\w+", m[2])):
            sets[int(m[1])] = m[2]
        elif (m := re.fullmatch(r"LR = (\w+)", s)) and m[1] in params:
            pass                        # the return address: a direct call has its own
        elif not called and (m := re.fullmatch(r"GUEST_CALL_ADDR\((\w+)\)", s)) and m[1] in params:
            target, called = m[1], True
        elif called and (m := re.fullmatch(rf"({REG}) = (\w+)", s)) and saves.get(m[2]) == m[1]:
            if m[1] != "LR":
                restored.add(int(m[1][1:]))
        elif called and (m := re.fullmatch(r"return R(\d+)", s)) and returns is None:
            returns = int(m[1])
        else:
            raise NotEligible("helper not the register-form shape", f"{f.name}: `{s[:60]}`")
    if target is None:
        raise NotEligible("helper not the register-form shape", f"{f.name}: no GUEST_CALL_ADDR of a parameter")
    if (sig[2] == "u32") != (returns is not None):
        raise NotEligible("helper not the register-form shape", f"{f.name}: return type and return disagree")
    start = sig.start(1) + (1 if code[sig.start(1)] == "\n" else 0)
    return Helper(f.name, sig[2], params, sets, restored, target, returns, (start, f.body[1] + 1))


def parse_wide_helper(f, code: str) -> Helper:
    """parse_helper() for every dispatcher: a register may get any value made of the parameters and constants, the frame on
    the guest stack, the return address and the flags are left out (a direct call has its own; a handler that reads one of
    them is refused later), and the helper may return the pointer in a register."""
    def no(why: str) -> NotEligible:
        return NotEligible("helper not the register-form shape", f"{f.name}: {why}")
    sig = re.search(rf"(?:^|\n)((?:static\s+)?(?:inline\s+)?(void|u32|[A-Z]\w* \*)\s*{re.escape(f.name)}\s*\(([^)]*)\)\s*)$", code[:f.body[0]])
    if not sig:
        raise no(f"its signature is not `void|u32|T * {f.name}(...)`")
    params = [p.split()[-1].lstrip("*") for p in split_args(sig[3]) if p != "void"]
    if not all(re.fullmatch(r"(?:const )?(?:u32 |u16 |u8 |bool |[A-Z]\w* \*)\w+", " ".join(p.split())) for p in split_args(sig[3]) if p != "void"):
        raise no("a parameter is not a value or a pointer to a struct")
    body = re.sub(r"\bif \(OVERFLOW_FLAG\(\)\)\s*SET_FLAGS_\w+\([^;]*\);\s*else\s*SET_FLAGS_\w+\([^;]*\);", " ", code[f.body[0] + 1:f.body[1]])
    saves: dict[str, str] = {}
    sets: dict[int, str] = {}
    left: dict[int, str] = {}
    stack: dict[str, str] = {}          # address on the guest stack -> what the helper keeps there
    flag_only: set[str] = set()
    restored: set[int] = set()
    target, returns, called, result = None, None, False, ""

    def plain(x: str) -> bool:
        """X is a value of the parameters and constants: no register, no memory, no call."""
        words = set(re.findall(r"\b[A-Za-z_]\w*\b(?!\s*\()", x))
        return not re.search(r"\b\w+\s*\((?!\w+\s*\*?\)|uintptr_t)|->|\[|\*(?=\w)", x) and \
            all(w in params or w in ("u32", "uintptr_t", "u8", "u16") or re.fullmatch(r"[A-Z][A-Z0-9_]*|A_\w+", w) and not re.fullmatch(REG, w) for w in words)
    for s in (" ".join(x.split()) for x in body.split(";")):
        if not s:
            continue
        if re.fullmatch(r"SP [-+]= \w+|SET_FLAGS_\w+\(.*\)|\(void\)\w+|LR = \w+", s):
            continue
        if not called and (m := re.fullmatch(rf"u32 (\w+ = {REG}(?:, \w+ = {REG})*)", s)):
            for d in m[1].split(", "):
                v, r = d.split(" = ")
                saves[v] = r
        elif not called and (m := re.fullmatch(r"u32 (\w+) = (.*OVERFLOW_FLAG\(\).*)", s)):
            flag_only.add(m[1])
        elif not called and (m := re.fullmatch(rf"u32 (\w+) = (\w+)", s)) and m[2] in params:
            saves[m[1]] = m[2]
        elif not called and (m := re.fullmatch(rf"ST32\((SP(?: \+ \w+)?), ({REG}|\w+)\)", s)):
            stack[m[1]] = m[2]
        elif not called and (m := re.fullmatch(r"R(\d+) = (.+)", s)) and plain(m[2]):
            v = re.sub(r"^(?:\(u32\))?\(uintptr_t\)(?=\w+$)|^\(u32\)(?=\w+$)", "", m[2])
            sets[int(m[1])] = v
        elif not called and (m := re.fullmatch(r"GUEST_CALL_ADDR\((\w+)\)", s)) and m[1] in params:
            target, called = m[1], True
        elif called and (m := re.fullmatch(rf"({REG}) = (?:LD32\((SP(?: \+ \w+)?)\)|(\w+))", s)):
            v = stack.get(m[2]) if m[2] else saves.get(m[3], m[3])
            if m[1] == "LR":
                continue
            if v == m[1]:
                restored.add(int(m[1][1:]))
            elif v in params:
                left[int(m[1][1:])] = v
            else:
                raise no(f"`{s[:60]}`")
        elif called and not result and (m := re.fullmatch(r"u32 (\w+) = R(\d+)", s)):
            result, returns = m[1], int(m[2])
        elif called and (m := re.fullmatch(r"return (?:R(\d+)|G\((\w+), R(\d+)\)|(\w+))", s)) and (m[4] is None) == (returns is None):
            if m[4] and m[4] != result or m[2] and sig[2] != f"{m[2]} *":
                raise no(f"`{s[:60]}`")
            returns = returns if m[4] else int(m[1] or m[3])
            result = "-"
        else:
            raise no(f"`{s[:60]}`")
    if target is None:
        raise no("no GUEST_CALL_ADDR of a parameter")
    if (sig[2] != "void") != (returns is not None) or returns in restored | set(left):
        raise no("return type and return disagree")
    start = sig.start(1) + (1 if code[sig.start(1)] == "\n" else 0)
    return Helper(f.name, sig[2], params, sets, restored, target, returns, (start, f.body[1] + 1), left)


def assigned(code: str, var: str) -> int:
    """How often VAR is assigned in CODE (declarations with an initialiser count)."""
    return len(re.findall(rf"(?<![\w.>])\b{re.escape(var)}\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)|(?:\+\+|--)\s*\b{re.escape(var)}\b"
                          rf"|\b{re.escape(var)}\s*(?:\+\+|--)", code))


def statement_start(code: str, at: int) -> int:
    """The start of the statement whose text reaches AT: just after the previous `;`, `{`, `}`, `)` or `:` (a
    statement under an if), or `else`."""
    i = at - 1
    while i >= 0 and code[i] not in ";{}):":
        i -= 1
    j = i + 1
    rest = code[j:at]
    m = re.match(r"\s*else\b", rest)
    if m:
        j += m.end()
    while j < at and code[j] in " \t\n":
        j += 1
    return j


def bound_check(name: str, asm: dict[str, str]) -> bool:
    """Whether the original compares before its table load (a `cmp` before `ldr rT, [rT, rI]`)."""
    body = asm.get(name, "")
    for line in body.splitlines():
        c = re.sub(r"//.*", "", line).strip()
        if re.match(r"ldr r\d+, \[r\d+, ?r\d+\]$", c):
            return False
        if re.match(r"cmp\b", c):
            return True
    return False


_ASM: dict[str, str] = {}


def asm_bodies() -> dict[str, str]:
    """Function name -> its assembly (bn6f/asm/*.s, from its label to thumb_func_end)."""
    if not _ASM:
        for path in sorted((ROOT / "bn6f" / "asm").glob("*.s")):
            text = path.read_text(errors="replace")
            for m in re.finditer(r"^(\w+)::?[ \t]*(?://[^\n]*)?\n(.*?)^\s*(?:thumb|arm)_func_end\b", text, re.M | re.S):
                _ASM.setdefault(m[1], m[2])
    return _ASM


def upper(name: str) -> str:
    """`ai_attackTelegraphStep` -> `AI_ATTACK_TELEGRAPH_STEP`; an address stays whole (`_804CCBC`)."""
    return re.sub(r"(?<=[a-z])(?=[A-Z])|(?<=[0-9])(?=[A-Z][a-z])", "_", name).upper()


def named_values(text: str) -> str:
    """The start value of a result record by its name (cport/include/typed_calls.h)."""
    return re.sub(r"\(ExitAttackResult\)\{ \.ai_or_collision_data = 0, \.keep_mask = 0xFFFFFFFF \}", "ATTACK_FLAGS_KEPT", text)


def analyse(ctx: Context, file: str, part) -> Plan | None:
    """The plan for one part that reads a jump table (None: it reads none)."""
    switched = re.search(r"/\* Selectors of (\w+) \(", part.text)
    rebuilt, installed = False, ""
    if switched:                 # an earlier run's switch is installed: start again from the text it replaced
        base = rebuild_base(part)
        if base is None:
            plan = Plan(part.owner, file, switched[1], ctx.tables[switched[1]].count if switched[1] in ctx.tables else 0)
            plan.reason = plan.kind = "already a switch, changed since it was installed"
            return plan
        installed, part, rebuilt = part.text, base, True
    named = [t for t in dict.fromkeys(re.findall(r"\b(\w+)\b", strip(part.text))) if t in ctx.tables]
    pointers = [t for t in dict.fromkeys(re.findall(r"\b(?:A_)?(\w+)\b", strip(part.text))) if t in ctx.pointers]
    if not named and not pointers:
        return None
    table = named[0] if named else ctx.pointers[pointers[0]]
    plan = Plan(part.owner, file, table, ctx.tables[table].count)
    plan.rebuilt, plan.base, plan.installed = rebuilt, part.text, installed
    try:
        _analyse(ctx, file, part, plan, named, pointers)
    except NotEligible as e:
        plan.reason, plan.kind = e.why, e.kind
    return plan


class _Text:
    def __init__(self, owner: str, text: str):
        self.owner, self.text = owner, text


def norm(text: str) -> str:
    return re.sub(r"\s+", " ", re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)).strip()


def rebuild_base(part) -> _Text | None:
    """The text a stored dispatch rewrite of PART replaced, when the part in the tree is that rewrite still (comments
    and spaces aside; the stored attempt or the one installed before it); None when the part changed since.
    The text is IDIOM/NAME/dispatch.base.c (store() keeps it), else old_part.c (the first run's install)."""
    d = IDIOM / part.owner
    base = next((f for f in (d / "dispatch.base.c", d / "old_part.c") if f.exists()), None)
    attempts = [f for f in (d / "dispatch.attempt1.c", d / "dispatch.installed.c") if f.exists()]
    if base is None or "/* Selectors of " in base.read_text():
        return None
    body = norm(re.sub(r"^/\* ── \w+ ── \*/\n", "", part.text))
    if not any(norm(f.read_text()) == body for f in attempts):
        return None
    return _Text(part.owner, base.read_text().rstrip())


def _analyse(ctx: Context, file: str, part, plan: Plan, named: list[str], pointers: list[str]) -> None:
    import north_star
    import unwrap
    text = part.text
    code = strip(text)
    if pointers:
        raise NotEligible("reached through a table of tables", f"names {pointers[0]}, which holds {ctx.pointers[pointers[0]]}")
    if len(named) > 1:
        raise NotEligible("reads more than one jump table", ", ".join(named))
    if "GUEST_CALL_ADDR" not in code:
        raise NotEligible("no call through a code address (the table is read as data)")
    t = ctx.tables[plan.table]
    if t.count > (MAX_WIDE if WIDE else MAX_SWITCH):
        raise NotEligible("more than 8 entries (typedef or context-struct form)", f"{t.count} entries")
    if not WIDE and part.owner not in ctx.executed:
        raise NotEligible("not run by a route")
    if not WIDE and not (SNAPSHOTS / part.owner).is_dir():
        raise NotEligible("no captured calls")
    if not WIDE and not north_star.rewritten(part.owner):       # WIDE: the switch opens the rest for the rewrite steps
        raise NotEligible("typed code not rewritten (north_star.rewritten)")
    if None in t.handlers:
        raise NotEligible("a table word is not a function's address")
    handlers: dict[str, Handler] = {}
    for h in dict.fromkeys(t.handlers):
        got = ctx.handler(h)
        if isinstance(got, str):
            kind = ("handler lifted only" if "lifted only" in got else "handler uses guest state" if "guest state" in got
                    or "register entry" in got else "handler has no thin typed adapter")
            raise NotEligible(kind, got)
        handlers[h] = got
    fns = functions_of(file, text)
    helpers = [f for f in fns if "GUEST_CALL_ADDR" in f.text]
    if len(helpers) != 1 or helpers[0].kind not in ("typed",):
        raise NotEligible("not one register-form helper", ", ".join(f.name for f in helpers))
    H = parse_helper(helpers[0], text, code)
    # the call of the helper
    sites = [m for m in re.finditer(rf"\b{re.escape(H.name)}\s*\(", code) if not H.span[0] <= m.start() < H.span[1]]
    if len(sites) != 1:
        raise NotEligible("helper called more than once", f"{len(sites)} calls of {H.name}")
    site = sites[0]
    F = next((f for f in fns if f.body[0] < site.start() < f.body[1]), None)
    if F is None or F.kind != "typed":
        raise NotEligible("helper called from the adapter itself" if F is not None else "helper call outside a function")
    open_at = code.index("(", site.start())
    close = matching(code, open_at)
    args = split_args(code[open_at + 1:close])
    if len(args) != len(H.params):
        raise NotEligible("helper call does not match its parameters")
    stmt_at = statement_start(code, site.start())
    lead = code[stmt_at:site.start()].strip()
    after = code[close + 1:].lstrip()
    if not after.startswith(";"):
        raise NotEligible("helper's value used inside an expression")
    stmt_end = code.index(";", close) + 1
    if lead == "":
        form, var = "stmt", None
    elif lead == "return":
        form, var = "return", None
    elif m := re.fullmatch(r"(\w+) =", lead):
        form, var = "assign", m[1]
    elif m := re.fullmatch(r"u32 (\w+) =", lead):
        form, var = "decl", m[1]
    elif WIDE and (m := re.fullmatch(r"([A-Z]\w*) \*(\w+) =", lead)):
        form, var = "decl", m[2]
    else:
        raise NotEligible("helper's value used inside an expression", lead)
    if form != "stmt" and H.returns is None:
        raise NotEligible("helper not the register-form shape", "a void helper's value is used")
    if form == "stmt" and H.returns is not None:
        form = "stmt"            # a value nobody reads
    fcode = code[F.body[0]:F.body[1] + 1]
    # the handler address
    target_arg = args[H.params.index(H.target)]
    local = None
    tm = re.fullmatch(rf"{re.escape(t.name)}\s*\[(.*)\]", target_arg, re.S)
    if tm is None:
        if not re.fullmatch(r"\w+", target_arg):
            raise NotEligible("handler address not a table read", target_arg[:60])
        decl = list(re.finditer(rf"(?:const\s+)?u32\s+{re.escape(target_arg)}\s*=\s*{re.escape(t.name)}\s*\[", code[F.body[0]:F.body[1]]))
        if len(decl) != 1 or len(re.findall(rf"\b{re.escape(target_arg)}\b", fcode)) != 2:
            raise NotEligible("handler address not a table read", f"{target_arg} is not one local set to {t.name}[...] and used once")
        d0 = F.body[0] + decl[0].start()
        b = code.index("[", d0 + decl[0].end() - decl[0].start() - 1)
        e = matching(code, b)
        if not code[e + 1:].lstrip().startswith(";"):
            raise NotEligible("handler address not a table read", "the table read is part of an expression")
        local = (statement_start(code, d0), code.index(";", e) + 1)
        index = code[b + 1:e].strip()
    else:
        index = tm[1].strip()
    word = rf"(?:\(\s*(?:\*\s*{re.escape(t.name)}|{re.escape(t.name)}\s*\[0\]|u32)\s*\)|\s\*?{re.escape(t.name)}(?:\[0\])?)"
    if (m := re.fullmatch(rf"(\w+)\s*/\s*(?:sizeof\s*{word}|4u?)", index)):
        ivar, step = m[1], 4
    elif re.fullmatch(r"\w+", index) and not re.fullmatch(r"\d+", index):
        ivar, step = index, 1
    else:
        raise NotEligible("index not a plain variable", index[:60])
    params_f = re.search(rf"\b{re.escape(F.name)}\s*\(([^)]*)\)\s*$", code[:F.body[0]])
    fparams = [" ".join(p.split()) for p in split_args(params_f[1])] if params_f else []
    fparams = [p for p in fparams if p != "void"]
    is_param = any(re.search(rf"\b{re.escape(ivar)}$", p) for p in fparams)
    if assigned(fcode, ivar) > (0 if is_param else 1):
        raise NotEligible("index assigned after its declaration", ivar)
    # the other arguments of the helper must be plain values
    for a in args:
        if a != target_arg and not re.fullmatch(r"(?:\(u32\))?(?:\(uintptr_t\))?[\w.>\-\[\]]+", a):
            raise NotEligible("helper argument not a plain value", a[:60])
    # nothing between the adapter's entry and the call writes a guest register
    early = False
    for c in sorted(set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", fcode)) - NOT_CALLS - {H.name, F.name}):
        if WIDE:
            early |= c in ctx.by_name and code.find(c, F.body[0]) < site.start()
        elif c in ctx.by_name:
            why = ctx.guest_use(file, c)
            if why:
                raise NotEligible("the dispatcher calls a function that uses guest state", why)
    here: dict[int, str] = {}                   # WIDE: what F itself puts into registers for the handler (close_interfaces.py)
    prelude: list[tuple[int, int]] = []
    if GUEST_ANY.search(fcode):
        if WIDE:
            here, prelude = own_registers(ctx, file, code, F, site.start(), H)
        else:
            raise NotEligible("the dispatcher's typed function uses guest state")
    callers = [m for m in re.finditer(rf"\b{re.escape(F.name)}\s*\(", code) if not F.body[0] <= m.start() <= F.body[1]
               and not re.match(r"[^;{}]*\)\s*\{", code[m.end():])]
    nexts = [f for f in fns if f.kind in ("next", "adapter")]
    calls_in_next = [(m, n) for m in callers for n in nexts if n.body[0] < m.start() < n.body[1]]
    protos = [m for m in callers if not any(n.body[0] < m.start() < n.body[1] for n in fns)]
    if len(calls_in_next) != 1 or len(callers) != 1 + len(protos):
        raise NotEligible("typed function not called once from the adapter", f"{F.name}: {len(callers)} uses")
    cm, N = calls_in_next[0]
    nbody_start = N.body[0] + 1
    before = code[nbody_start:statement_start(code, cm.start())]
    if GUEST_WRITE.search(before) or set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", before)) - NOT_CALLS:
        raise NotEligible("the adapter changes guest state before the call", " ".join(before.split())[:60])
    copen = code.index("(", cm.start())
    cclose = matching(code, copen)
    nargs = split_args(code[copen + 1:cclose])
    if len(nargs) != len(fparams):
        raise NotEligible("typed function not called once from the adapter", "argument count")
    if not hasattr(ctx, "called_in"):          # name -> the parts that call it
        ctx.called_in = collections.defaultdict(set)
        for _, (_, ps) in ctx.parts.items():
            for q in ps:
                for n in re.findall(r"\b(\w+)\(", q.text):
                    ctx.called_in[n].add(q.owner)
    fexported = bool(ctx.called_in[F.name] - {part.owner})
    if WIDE and fexported and re.search(rf"^static [^;{{}}]*\b{re.escape(F.name)}\s*\([^;{{}}]*\)\s*\{{", text, re.M):
        fexported = any(q.owner in ctx.called_in[F.name] for q in ctx.parts[file][1] if q.owner != part.owner)       # the others have a static one of their own
    if WIDE:
        for r, hp in list(H.sets.items()):
            if hp not in H.params:
                continue
            a = re.sub(r"^\(u32\)\(uintptr_t\)|^\(uintptr_t\)", "", args[H.params.index(hp)])
            k = next((i for i, p in enumerate(fparams) if p.split()[-1].lstrip("*") == a), None)
            if r == 10 and a == unwrap.TOOLKIT or k is not None and assigned(fcode, a) == 0 and \
                    re.fullmatch(rf"R{r}|G\(\w+, R{r}\)", " ".join(nargs[k].split())):
                del H.sets[r]              # it holds that value since the adapter was entered
    # a register the helper sets -> its C value at the call
    def filled(p: str) -> str:
        """The helper's value P with the arguments of the call for its parameters."""
        if p in H.params:
            return args[H.params.index(p)]
        def put(m: re.Match) -> str:
            if m[0] not in H.params:
                return m[0]
            v = args[H.params.index(m[0])]
            return v if re.fullmatch(r"\w+", v) else f"({v})"
        return re.sub(r"\b[A-Za-z_]\w*\b", put, p)
    given = {r: filled(p) for r, p in H.sets.items()}
    for r, v in here.items():
        if r not in H.sets:
            k = next((i for i, p in enumerate(fparams) if p.split()[-1].lstrip("*") == plain_name(v)), None)
            if k is not None and assigned(fcode, plain_name(v)) == 0 and re.fullmatch(rf"R{r}|G\(\w+, R{r}\)", " ".join(nargs[k].split())):
                continue                    # F's caller has it there already
            H.sets[r], given[r] = v, v
    if WIDE:            # what a handler's typed function reads of guest state itself: the helper that goes away must not set it
        for h in handlers:
            c = ctx.callees.get(h)
            if c is not None and c.guest and (lost := {f"R{r}" for r in H.sets} & c.takes):
                raise NotEligible("handler uses guest state", f"{h}: {c.typed} reads {', '.join(sorted(lost))}, which the helper sets")
    if WIDE:                    # the prototypes the switch needs: every type must be in a header
        for e, h in handlers.items():
            for x in h.params:
                if "*" in x and (own := x.replace("const ", "").split("*")[0].strip()) not in header_types():
                    raise NotEligible("a handler's parameter has a type of its own part", f"{e}: {own}")
    # each handler's arguments as C values
    channels: dict[tuple[int, str], str] = {}        # (register, C type) -> parameter name in F
    new_params: list[tuple[str, str, str]] = []      # (C declaration, adapter argument, register)
    taken = set(re.findall(r"\b[A-Za-z_]\w*\b", fcode)) | set(ctx.by_name)

    def channel(reg: int, ctype: str, want: str) -> str:
        key = (reg, ctype)
        if key in channels:
            return channels[key]
        moved = early and (reg < 4 or reg == 12 or re.search(rf"\bR{reg}\s*=(?!=)", code[:N.body[0]].replace(text[slice(*H.span)], "")) is not None)
        if moved and not (WIDE and reg in (5, 6, 7)):           # (the battle code keeps its object, state and attack in r5 to r7)
            raise NotEligible("a handler reads a register an earlier call may have changed", f"R{reg}")
        expect = f"R{reg}" if ctype == "u32" else f"G({ctype[:-2].strip()}, R{reg})"
        for p, a in zip(fparams, nargs):
            pname = p.split()[-1].lstrip("*")
            ptype = p[:p.rindex(pname)].strip().replace(" *", " *")
            ptype = re.sub(r"\s*\*", " *", ptype)
            if " ".join(a.split()) == expect and ptype == ctype and assigned(fcode, pname) == 0:
                channels[key] = pname
                return pname
        if moved:
            raise NotEligible("a handler reads a register an earlier call may have changed", f"R{reg}")
        name = re.sub(r"^(?:r\d+|unused_\w*)$", "", want) or f"arg{reg}"
        if north_star.REGISTER_NAME.fullmatch(name) or north_star.TOOLKIT_PARAM.search(name):
            name = f"value{reg}"
        if WIDE and re.fullmatch(r"(?:arg|value|entry_r|r)\d+", name):         # a register behind a new name is no interface
            raise NotEligible("a handler takes a register that has no meaning yet", f"R{reg}")
        base, k = name, 2
        while name in taken:
            name, k = f"{base}_{k}", k + 1
        taken.add(name)
        channels[key] = name
        new_params.append((f"{ctype} {name}" if not ctype.endswith("*") else f"{ctype}{name}", expect, f"R{reg}"))
        return name

    def unused(h: Handler, name: str) -> bool:
        """The original of H does not read NAME (`r1`, `c`) and nobody reads what H leaves there: its typed function only
        hands it on, any value will do (the rule of unwrap.passed_on())."""
        ins = unwrap.contract_inputs().get(h.entry)
        if ins is None or name in ins:
            return False
        reg = name.upper()
        c = ctx.callees.get(h.entry)
        if WIDE and name[0] == "r" and reg not in h.out and f"R{h.dest}" != reg and c is not None and not c.writes:
            return True                 # and H leaves the register itself alone, whoever reads it later
        return not unwrap.unobserved({int(name[1:])} if name[0] == "r" else set(), name[0] != "r", text)

    def asked(h: Handler, r: int, want: str) -> str:
        """For the reason text: who takes register R, under which name, and whether the original reads it at all."""
        ins = unwrap.contract_inputs().get(h.entry) or ()
        return f"{h.entry}: {h.typed}'s {want or '?'} = R{r}, " + (
            "which the original reads" if f"r{r}" in ins else unwrap.unobserved({r}, False, text) or "unused")

    def value(h: Handler, arg: str, ptype: str, want: str) -> str:
        m = re.fullmatch(r"R(\d+)", arg)
        if m:
            r = int(m[1])
            if r in H.sets:
                v = given[r]
                if v == target_arg:
                    if WIDE and unused(h, f"r{r}"):
                        return "0"
                    if WIDE and declared_table(t.name):      # it is a value like any other: the table entry of this case
                        return f"{t.name}[{OWN_INDEX}]"
                    raise NotEligible("a handler reads the handler address the helper passes", asked(h, r, want))
                return v
            if r == 10:
                return unwrap.TOOLKIT
            if WIDE and (r, "u32") not in channels and f"R{r}" not in [" ".join(a.split()) for a in nargs] and unused(h, f"r{r}"):
                return "0"
            try:
                return entry_value(r, want)
            except NotEligible as e:
                raise NotEligible(e.kind, asked(h, r, want))
        m = re.fullmatch(r"G\((\w+), R(\d+)\)", arg)
        if m is None or m[1] == "Toolkit":
            import adapters
            if set(adapters.REG.findall(arg)) & {"SP", "LR"}:
                raise NotEligible("a handler takes sp or lr")
            regs = {x: value(h, x, "u32", "") for x in set(adapters.REG.findall(arg))}
            for x in unwrap.ENTRY_FLAGS.keys() & set(re.findall(r"\w+", arg)):
                if not unused(h, unwrap.ENTRY_FLAGS[x]):
                    raise NotEligible("a handler reads a flag its caller left")
                regs[x] = "false"
            return adapters.substitute(arg, regs).replace(f"G(Toolkit, {unwrap.TOOLKIT})", "&eToolkit")
        r = int(m[2])
        if r in H.sets:
            v = re.sub(r"^\(u32\)\(uintptr_t\)|^\(uintptr_t\)", "", given[r])
            if v.startswith("A_") and declared_type(v[2:]) == m[1]:
                return f"&{v[2:]}"
            if next((p for p in fparams if p.split()[-1] == f"*{v}"), "").rsplit(" ", 1)[0] == m[1]:
                return v
            if WIDE and given[r] != target_arg:
                return f"G({m[1]}, {given[r]})"
            raise NotEligible("a handler takes a pointer the helper computes", f"G({m[1]}, {given[r]})")
        if WIDE and not early and held_by(r) and not any(" ".join(x.split()) == f"G({m[1]}, R{r})" for x in nargs):
            return f"({m[1]} *){held_by(r)}"        # one register, one parameter
        return channel(r, f"{m[1]} *", want)

    def held_by(r: int) -> str:
        """The pointer parameter of F that holds what register R was at the entry, or ''."""
        for p, a in zip(fparams, nargs):
            if re.fullmatch(rf"G\((?!Toolkit)\w+, R{r}\)", " ".join(a.split())) and assigned(fcode, q := p.split()[-1].lstrip("*")) == 0:
                return q
        return ""

    def entry_value(r: int, want: str = "") -> str:
        """What register R holds since the dispatcher was entered: a pointer parameter of F is that value."""
        if WIDE and not early and f"R{r}" not in [" ".join(a.split()) for a in nargs] and (q := held_by(r)):
            return f"(u32)(uintptr_t){q}"
        if WIDE and f"R{r}" not in [" ".join(a.split()) for a in nargs]:       # another handler knows what the register points to
            kinds = {m[1] for x in handlers.values() for a in x.args if (m := re.fullmatch(rf"G\((\w+), R{r}\)", a)) and m[1] != "Toolkit"}
            if len(kinds) == 1:
                return f"(u32)(uintptr_t){channel(r, f'{kinds.pop()} *', next(p.split()[-1].lstrip('*') for x in handlers.values() for a, p in zip(x.args, x.params) if re.fullmatch(rf'G[(](?!Toolkit)[A-Za-z_0-9]+, R{r}[)]', a)))}"
        return channel(r, "u32", want or f"arg{r}")

    def reg_value(h: Handler, r: int, call: str) -> str:
        if r in H.left:
            return filled(H.left[r])
        if r in H.restored:
            return entry_value(r)
        if h.dest == r:
            return call
        if f"R{r}" in h.out:
            e = h.out[f"R{r}"]
            if e in renamed.get(h.entry, {}):                   # what the handler put into an out-parameter
                return renamed[h.entry][e]
            if WIDE and re.fullmatch(r"\d\w*", e):
                return e
            m = re.fullmatch(r"((?:\(u32\)\(uintptr_t\))?)result((?:\.\w+)?)", e)
            if not m or m[1] and not WIDE:
                raise NotEligible("a register a handler computes reaches the entry's caller", e)
            return m[1] + call + m[2]
        if r in H.sets:
            v = given[r]
            if v == target_arg:
                if WIDE:
                    return f"{t.name}[{OWN_INDEX}]"
                raise NotEligible("the handler address the helper leaves in a register reaches the caller")
            return v
        c = ctx.callees.get(h.entry)
        if c is not None and c.writes and not unwrap.leaves(h.entry, f"R{r}"):      # its guest calls leave another value there
            raise NotEligible("a register a handler's guest calls leave reaches the entry's caller", f"{h.entry}: R{r}")
        return entry_value(r)

    pointers_f = {p.split()[-1].lstrip("*"): p[:p.index("*")].strip() for p in fparams if p.count("*") == 1}
    pointers_f |= {m[2]: m[1] for m in re.finditer(r"^\s*((?:const )?\w+) \*(\w+) = ", fcode, re.M)}

    def tidy(x: str) -> str:
        """X as one would write it: `(T){...}` for `(T)({...})`, and a parameter that is a `T *` already for a cast of its address."""
        x = re.sub(r"\((\w+)\)\((\{[^{}]*\})\)", r"(\1)\2", x)
        def pointer(ctype: str, inner: str) -> str:
            v = inner.strip()
            while True:
                w = re.sub(r"^\((?:u32|uintptr_t|\w+ \*)\)\s*", "", v)
                w = w[1:-1].strip() if w.startswith("(") and matching(w, 0) == len(w) - 1 else w
                if w == v:
                    break
                v = w
            if not re.fullmatch(r"\w+", v):
                return f"({ctype} *)({inner})"
            return v if pointers_f.get(v) == ctype else f"({ctype} *){v}"
        while m := re.search(r"\bG\((\w+), ", x):
            e = matching(x, m.start() + 1)
            x = x[:m.start()] + pointer(m[1], x[m.end():e]) + x[e + 1:]
        if (m := re.match(r"\((\w+) \*\)\(", x)) and matching(x, m.end() - 1) == len(x) - 1:
            x = pointer(m[1], x[m.end():-1])
        return x

    calls: dict[str, str] = {}
    fills: dict[str, list[str]] = {}           # handler -> the locals its typed function fills, declared in its case
    renamed: dict[str, dict[str, str]] = {}    # handler -> `left_r1` (tools/adapters.py: the adapter passes `&R1`) -> the parameter's name
    for e, h in handlers.items():
        vals = [tidy(value(h, a, p.rsplit(" ", 1)[0], p.split()[-1].lstrip("*"))) for a, p in zip(h.args, h.params)]
        calls[e] = named_values(f"{h.typed}({', '.join(vals)})")
        for o in h.locals:
            if WIDE and re.fullmatch(r"left_r\d+", n := unwrap.out_name(o)):
                name = next((p.split()[-1].lstrip("*") for a, p in zip(h.args, h.params) if a == f"&{n}"), "")
                if not name or north_star.REGISTER_NAME.fullmatch(name) or re.search(r"(?:^|_)r\d+(?:_|$)|^(?:kept|held|left|saved)_|(?:_or_|leftover|scratch)", name):
                    raise NotEligible("a handler hands back a register nobody has named", f"{e}: {n} ({name})")
                c, own = ctx.callees.get(e), next((p.split()[-1].lstrip("*") for a, p in zip(h.args, h.params) if a == f"&{n}"), "")
                bodies = [f.text[f.text.index("{"):] for f in ctx.resolve(h.file, h.typed)]
                if (c is None or c.writes) and any(len(re.findall(rf"\b{own}\b", b)) != len(re.findall(rf"\*{own} = ", b)) for b in bodies):
                    # `&R1`: the guest calls below H change the register that H reads through the pointer
                    raise NotEligible("a handler reads a register its guest calls change", f"{e}: {n} ({name})")
                value(h, o.rstrip("; ").partition(" = ")[2], "u32", name)      # it may add a parameter of that name
                while name in taken:
                    name += "_2"
                renamed.setdefault(e, {})[n] = name
                calls[e] = re.sub(rf"&{n}\b", f"&{name}", calls[e])
                fills.setdefault(e, []).append(f"u32 {name} = {tidy(value(h, o.rstrip('; ').partition(' = ')[2], 'u32', name))};")
                continue
            if (n := unwrap.out_name(o)) in set(re.findall(r"\w+", fcode)) | {c.rsplit(" ", 1)[-1].lstrip("*") for c, _, _ in new_params}:
                raise NotEligible("a local a handler fills has a name the dispatcher uses", n)
            if WIDE and re.search(r"(?:^|_)r\d+$", n):
                raise NotEligible("a handler hands back a register nobody has named", f"{e}: {n}")
            left, eq, right = o.rstrip("; ").partition(" = ")
            right = named_values(tidy(value(h, right, "u32", ""))) if eq else ""
            fills.setdefault(e, []).append(f"{left}{eq}{right};")
    # what reaches the entry's caller
    import contract_outputs
    observed: set[int] = set()
    for e, h in handlers.items():
        left = ({h.dest} if h.dest is not None else set()) | set(H.sets) | {int(r[1:]) for r in h.out if r[1:].isdigit()}
        for r in left - H.restored - set(H.left):
            if WIDE and r > 3 and (ch := contract_outputs.may_change(e)) is not None and f"r{r}" not in ch:
                continue                  # the original of H leaves the register alone: it holds what the dispatcher was entered with
            if unwrap.unobserved({r}, False, text):
                observed.add(r)
        if h.flags and unwrap.unobserved(set(), True, text):
            raise NotEligible("flags a handler sets reach the entry's caller")
    carry = None
    if H.returns is not None and form != "stmt" and \
            re.search(rf"\bR{H.returns}\s*=\s*{re.escape(F.name)}\(", code[N.body[0]:N.body[1]]):
        observed.discard(H.returns)        # the value the helper returns goes back into its register (`R1 = F(...)`)
    if observed:
        top_last = code[stmt_end:F.body[1]].strip() == "" and code[F.body[0]:stmt_at].count("{") - code[F.body[0]:stmt_at].count("}") == 1
        fhead = code[:F.body[0]]
        fvoid = re.search(rf"\bvoid\s+{re.escape(F.name)}\s*\([^)]*\)\s*$", fhead) is not None
        nstmt = code[statement_start(code, cm.start()):cm.start()].strip() == "" and code[cclose + 1:].lstrip().startswith(";")
        if len(observed) == 1 and form == "stmt" and H.returns is None and top_last and fvoid and nstmt and not fexported:
            carry = observed.pop()
        else:
            if os.environ.get("DT_DEBUG"):
                print(part.owner, sorted(observed), form, H.returns, top_last, fvoid, nstmt, fexported, file=sys.stderr)
            raise NotEligible("a register a handler leaves reaches the entry's caller",
                              ", ".join(f"R{r}" for r in sorted(observed | ({carry} if carry else set()))))
    if (new_params or carry is not None) and fexported:
        raise NotEligible("typed function exported (its signature would change)", F.name)
    # the cases, from the ROM words
    cases = [(i * step, h) for i, h in enumerate(t.handlers)]
    if not cases_match_rom(t, cases):
        raise NotEligible("cases do not match the ROM words")
    if not hasattr(ctx, "upper_names"):
        ctx.upper_names = set(re.findall(r"\b[A-Z_][A-Z0-9_]*\b", "\n".join(ctx.texts.values()))) | header_identifiers()
    used_names = set(ctx.upper_names)
    used_names -= set(re.findall(r"^\s+(RUN_\w+) = ", plan.installed, re.M))   # the switch this rewrite replaces
    consts: list[tuple[str, int, str]] = []
    seen: set[str] = set()
    for sel, h in cases:
        c = "RUN_" + upper(h)
        if c in used_names:
            c = f"{c}_{t.name.upper()}"
        if c in seen:
            c = f"{c}_AT_{sel}"
        seen.add(c)
        consts.append((c, sel, h))
    plan.bound_check = bound_check(part.owner, asm_bodies())
    plan.helper = H.name
    plan.handlers = [(sel, h, handlers[h].typed) for _, sel, h in consts]
    plan.carry = f"R{carry}" if carry is not None else ""
    plan.new_params = [p for p, _, _ in new_params]
    # the switch
    ind = re.match(r"[ \t]*", text[text.rfind("\n", 0, stmt_at) + 1:]).group(0)
    fallback_args = [f"{t.name}[{index}]" if a == target_arg else text[_span_of(code, open_at, a)] for a in args]
    fallback = f"{H.name}({', '.join(fallback_args)})"
    kind = "a byte offset" if step == 4 else "an index"
    lines = [f"{ind}switch ({ivar}) {{"]
    groups: dict[str, list[str]] = {}
    for c, sel, h in consts:
        groups.setdefault(h, []).append(c)
    out_reg = carry if carry is not None else (H.returns if form != "stmt" else None)
    for h, labels in groups.items():
        own = labels[0] if step == 1 else f"{labels[0]} / sizeof(*{t.name})"       # OWN_INDEX: any label of H, the word is the same
        for c in labels:
            lines.append(f"{ind}case {c}:")
        if h in fills:
            lines[-1] += " {"
        call = calls[h]
        if out_reg is None:
            body = [f"{call};"]
        else:
            v = reg_value(handlers[h], out_reg, call)
            body = ([] if call in v else [f"{call};"])
            if H.ret.endswith("*") and carry is None:
                v = tidy(f"G({H.ret[:-2]}, {v})") if not v.startswith(call) or not handlers[h].rettype.endswith("*") else v
            if form == "assign" and v == var:
                body.append("break;")
                lines += [f"{ind}    {b}" for b in [*fills.get(h, []), *body]] + ([f"{ind}}}"] if h in fills else [])
                continue
            body.append({"return": f"return {v};", "assign": f"{var} = {v};", "decl": f"{var} = {v};"}.get(form, f"return {v};"))
        if form in ("stmt", "assign", "decl") and carry is None:
            body.append("break;")
        rows = [b.replace(OWN_INDEX, own) for b in [*fills.get(h, []), *body]]
        if any(OWN_INDEX in b for b in [*fills.get(h, []), *body]):
            rows.insert(0, f"/* {handlers[h].typed} takes the handler's address, which the original leaves in its register */")
        lines += [f"{ind}    {b}" for b in rows] + ([f"{ind}}}"] if h in fills else [])
    why = ("the original checks the index before it reads the table; any other value reads the table as the part did"
           if plan.bound_check else
           f"the original has no bound check: {kind} past the table{' or not a multiple of 4' if step == 4 else ''} "
           f"jumps through whatever word the table read gives, as before")
    # an index past the table jumps through the word after it; when that word is no function's address (it is the
    # code that follows the table), the game cannot survive that path: out of the domain, the default does nothing.
    # A value the dispatcher hands on (return, assign) is not invented: those keep the table read.
    # WIDE: it hands on what the register holds before the call.
    stays = given.get(out_reg, "") if out_reg in H.sets else entry_value(out_reg) if WIDE and out_reg is not None else ""
    plan.empty_default = not plan.bound_check and not t.after_is_code and (out_reg is None or WIDE and stays not in ("", target_arg))
    if plan.empty_default:
        first = f"{t.count * step}" if step == 1 else f"{t.count * step} or more, or not a multiple of 4"
        lines += [f"{ind}default:   /* out of domain: {'index' if step == 1 else 'byte offset'} {first}"
                  f"{' or more' if step == 1 else ''} would jump through the code that follows the table (ROM word "
                  f"{t.after:#010x}) */"]
        if out_reg is None:
            lines.append(f"{ind}    break;")
        elif form in ("assign", "decl"):
            stays = tidy(f"G({H.ret[:-2]}, {stays})") if H.ret.endswith("*") else stays
            lines += [f"{ind}    {var} = {stays};"] * (stays != var) + [f"{ind}    break;"]
        else:
            lines.append(f"{ind}    return {tidy(f'G({H.ret[:-2]}, {stays})') if H.ret.endswith('*') and carry is None else stays};")
    else:
        lines.append(f"{ind}default:   /* {why} */")
    if plan.empty_default:
        pass
    elif out_reg is None:
        lines += [f"{ind}    {fallback};", f"{ind}    break;"]
    elif form in ("assign", "decl"):
        lines += [f"{ind}    {var} = {fallback};", f"{ind}    break;"]
    else:
        lines.append(f"{ind}    return {fallback};")
    lines.append(f"{ind}}}")
    switch = "\n".join(lines)
    if form == "decl":
        switch = f"{'u32 ' if not H.ret.endswith('*') else H.ret}{var};\n{switch}"
    # edits on the part text, last first
    edits: list[tuple[int, int, str]] = [(stmt_at, stmt_end, switch.lstrip() if form != "decl" else switch.lstrip())]
    if local:
        s, e = local
        ls = text.rfind("\n", 0, s) + 1
        le = text.find("\n", e)
        tail = text[e:le if le >= 0 else len(text)]
        if text[ls:s].strip() == "" and re.fullmatch(r"\s*(?:/\*.*?\*/)?\s*", tail):
            edits.append((ls, le + 1 if le >= 0 else len(text), ""))
        else:
            edits.append((s, e, ""))
    edits += [(a, b, "") for a, b in prelude]
    if carry is not None:
        # F returns the register: `return;` gives the value it holds (the entry's)
        for m in re.finditer(r"\breturn\s*;", code[F.body[0]:F.body[1]]):
            a = F.body[0] + m.start()
            if not stmt_at <= a < stmt_end:
                edits.append((a, a + m.end() - m.start(), f"return {channel(carry, 'u32', f'arg{carry}')};"))
        vstart = [m for m in re.finditer(rf"\bvoid(\s+{re.escape(F.name)}\s*\()", code[:F.body[0]])][-1]
        edits.append((vstart.start(), vstart.start() + 4, "u32"))
        nst = statement_start(code, cm.start())
        edits.append((nst, nst, f"R{carry} = "))
    if WIDE:                    # what the adapters of the handlers put back after guest calls below them, this adapter puts back
        put: set[str] = set()
        for e in handlers:
            c = ctx.callees.get(e)
            if c is not None and c.writes and c.adapter is not None:
                put |= {r for r in c.adapter.kept if re.fullmatch(r"R(?:[4-9]|1[12])", r)}
        ncode = code[N.body[0]:N.body[1]]
        put = {r for r in put if int(r[1:]) != carry and not re.search(rf"\b{r}\s*=(?!=)", ncode)}
        done = N.body[0] + ncode.rfind("RETURN_TO_CALLER();")
        if put and "RETURN_TO_CALLER();" in ncode and ncode.count("return") == 0 and ncode.count("RETURN_TO_CALLER();") == 1:
            regs = sorted(put, key=lambda r: int(r[1:]))
            top = text.index("\n", N.body[0]) + 1
            line = text.rfind("\n", 0, done) + 1
            edits.append((top, top, "    u32 " + ", ".join(f"saved_{r.lower()} = {r}" for r in regs) + ";\n"))
            edits.append((line, line, "".join(f"    {r} = saved_{r.lower()};\n" for r in regs)))
    if new_params:
        pm = [m for m in re.finditer(rf"\b{re.escape(F.name)}\s*\(", code[:F.body[0]])][-1]
        po = pm.end() - 1
        pc = matching(code, po)
        inner = text[po + 1:pc]
        add = ", ".join(p for p, _, _ in new_params)
        edits.append((po + 1, pc, add if inner.strip() in ("", "void") else f"{inner}, {add}"))
        inner_n = text[copen + 1:cclose]
        addn = ", ".join(a for _, a, _ in new_params)
        edits.append((copen + 1, cclose, addn if inner_n.strip() == "" else f"{inner_n}, {addn}"))
        for m in protos:
            raise NotEligible("typed function has a prototype in the part", F.name)
    if carry is not None and H.returns is None and not plan.empty_default:
        # the default path hands back what the handler left in the register
        hs, he = H.span
        htext = text[hs:he]
        new_h = re.sub(rf"\bvoid(\s+{re.escape(H.name)}\s*\()", r"u32\1", htext, count=1)
        close_at = new_h.rstrip().rfind("}")
        hind = re.match(r"[ \t]*", new_h[new_h.find("{") + 1:].lstrip("\n")).group(0) or "    "
        new_h = new_h[:close_at].rstrip() + f"\n{hind}return R{carry};\n" + new_h[close_at:]
        edits.append((hs, he, new_h))
    if plan.empty_default:
        hs, he = H.span        # the helper goes when nothing else in the part names it
        rest = code[:hs] + code[he:]
        others_use = [m for m in re.finditer(rf"\b{re.escape(H.name)}\b", rest)
                      if not stmt_at <= (m.start() if m.start() < hs else m.start() + he - hs) < stmt_end]
        if not others_use:
            ls = text.rfind("\n", 0, hs) + 1
            while ls > 0:                                   # with the comment lines right above it
                prev = text.rfind("\n", 0, ls - 1) + 1
                line = text[prev:ls - 1].strip()
                if line.startswith(("/*", "*", "//")) or line.endswith("*/"):
                    if line.startswith("/* ──"):
                        break
                    ls = prev
                else:
                    break
            le = he + (1 if text[he:he + 1] == "\n" else 0)
            le += 1 if text[le:le + 1] == "\n" else 0
            edits.append((ls, le, ""))
            plan.helper = ""
    new = text
    for s, e, r in sorted(edits, key=lambda x: (x[0], x[1]), reverse=True):
        new = new[:s] + r + new[e:]
    if WIDE and plan.empty_default and not plan.helper:
        new = without_return_address(new, F.name)
    # the selector names, before F (and its comment)
    enum_lines = [f"/* Selectors of {t.name} ({kind}; the ROM words, in order: "
                  + ", ".join(f"{w:#010x}" for w in t.words) + "). */",
                  "enum {"] + [f"    {c} = {sel}," for c, sel, _ in consts] + ["};", ""]
    fdef = re.search(rf"^[^\n]*\b{re.escape(F.name)}\s*\([^;{{]*\)\s*\{{", new, re.M)
    at = fdef.start()
    lines_before = new[:at].split("\n")
    k = len(lines_before) - 1
    while k > 0 and (lines_before[k - 1].strip().startswith(("/*", "*", "//")) or lines_before[k - 1].strip().endswith("*/")) \
            and lines_before[k - 1].strip() and not lines_before[k - 1].startswith("/* ──"):     # the part header stays first
        k -= 1
    at = len("\n".join(lines_before[:k])) + (1 if k else 0)
    new = new[:at] + "\n".join(enum_lines) + "\n" + new[at:]
    # prototypes and exports of the handlers' typed functions
    protos_text = []
    others = "\n".join(q.text for q in ctx.parts[file][1] if q.owner != part.owner)
    for h in {h.typed: h for h in handlers.values()}.values():
        own = re.search(rf"^(?=\w)(?:static )?[\w *]+ \*?{re.escape(h.typed)}\([^;{{]*\)\s*\{{", new, re.M)
        if own:
            continue
        proto = f"{h.rettype}{'' if h.rettype.endswith('*') else ' '}{h.typed}({', '.join(h.params) or 'void'})"
        bad = unwrap.declares_otherwise(h.typed, proto, new, others)
        if bad:
            raise NotEligible("another declaration of a handler disagrees", bad)
        if not re.search(rf"^{re.escape(proto)};", new, re.M):
            protos_text.append(proto + ";")
        plan.exports.append((h.file, h.typed))      # static or not yet: it has to stay exported
    if protos_text:
        hm = re.match(r"/\* ── \w+ ── \*/\n", new)
        p0 = hm.end() if hm else 0
        new = new[:p0] + "/* the handlers of " + t.name + " (typed functions, called directly) */\n" + "\n".join(protos_text) + "\n" + new[p0:]
    if "GUEST_CALL" not in new:            # the last call through a register is gone: so is the exception that close_interfaces.py noted
        new = re.sub(r"^(?:/\* register form: guest calls below still take registers; [^\n]*\(close_interfaces\.py\) \*/| *"
                     r"/\* the guest calls below take these registers from here \*/)\n", "", new, flags=re.M)
    plan.text = new


_DECLARED: dict[str, str] = {}


def declared_type(name: str) -> str | None:
    """The struct type of the global NAME (`extern BattleState eBattleState;` in cport/include), or None."""
    if not _DECLARED:
        for f in [*(ROOT / "cport" / "include").glob("*.h"), *(ROOT / "cport" / "include" / "gen").glob("*.h")]:
            for m in re.finditer(r"^extern (\w+) (\w+);", f.read_text(errors="replace"), re.M):
                _DECLARED[m[2]] = m[1]
    return _DECLARED.get(name)


def plain_name(v: str) -> str:
    """The variable in `(u32)(uintptr_t)object`."""
    return re.sub(r"^\(*(?:\(?u32\)|\(?uintptr_t\)|\(|\s)*", "", v).rstrip(") ")


def own_registers(ctx: Context, file: str, code: str, F, call_at: int, H: Helper) -> tuple[dict[int, str], list[tuple[int, int]]]:
    """WIDE: the registers the dispatcher's typed function F sets itself before the call (`R5 = (u32)(uintptr_t)object;`,
    which it does for the handler), and the statements that go with the helper: those, and the ones that save registers and
    put them back. Refused when another function F calls takes one of them."""
    import unwrap
    sets: dict[int, str] = {}
    spans: list[tuple[int, int]] = []
    kept: dict[str, str] = {}
    a, b = F.body[0] + 1, F.body[1]
    for m in re.finditer(rf"^[ \t]*(?:(?:u32 )(\w+ = {REG}(?:, \w+ = {REG})*)|({REG}) = ([^;=]+));[ \t]*\n", code[a:b], re.M):
        if m[1]:
            kept |= dict(x.split(" = ") for x in m[1].split(", "))
        elif kept.get(m[3].strip()) == m[2]:
            pass
        elif a + m.start() < call_at and m[2][0] == "R" and re.fullmatch(r"[\w() ]+", m[3]) and not re.search(rf"\b{REG}\b", m[3]):
            sets[int(m[2][1:])] = m[3].strip()
        else:
            raise NotEligible("the dispatcher's typed function uses guest state", m[0].strip()[:60])
        spans.append((a + m.start(), a + m.end()))
    rest = code[a:b]
    for x, y in reversed(spans):
        rest = rest[:x - a] + rest[y - a:]
    if (m := GUEST_ANY.search(rest)) or any(re.search(rf"\b{v}\b", rest) for v in kept):
        raise NotEligible("the dispatcher's typed function uses guest state", rest[max(0, m.start() - 30):m.end() + 20].strip().replace("\n", " ") if m else "a saved register")
    if not hasattr(ctx, "for_reads"):
        ctx.for_reads = {n: fs[0] for n, fs in ctx.by_name.items() if len(fs) == 1} | {k: fs[0] for k, fs in ctx.by_file.items()}
    for c in sorted(set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", rest)) - NOT_CALLS - {H.name, F.name}):
        t = ctx.for_reads.get((file, c)) or ctx.for_reads.get(c)
        if t is not None and (lost := unwrap.reads_below(t, ctx.for_reads) & {f"R{r}" for r in sets}):
            raise NotEligible("the dispatcher's typed function uses guest state", f"{c} reads {', '.join(sorted(lost))}")
    return sets, spans


def declared_table(name: str) -> bool:
    return re.search(rf"^#define {name} ", HEADER.read_text(), re.M) is not None


def without_return_address(text: str, fn: str) -> str:
    """The part TEXT without the parameter of FN that gets the adapter's LR, when nothing in FN uses it any more (the
    helper that put LR back around the call is gone)."""
    code = strip(text)
    d = re.search(rf"\b{re.escape(fn)}\s*\(([^;{{}}]*)\)\s*\{{", code)
    calls = [m for m in re.finditer(rf"\b{re.escape(fn)}\s*\(", code) if d and m.start() != d.start()]
    if d is None or len(calls) != 1 or calls[0].start() < d.end():
        return text
    a, b = calls[0].end() - 1, matching(code, calls[0].end() - 1)
    args, params = split_args(code[a + 1:b]), split_args(d[1])
    if len(args) != len(params) or args.count("LR") != 1:
        return text
    i = args.index("LR")
    body = code[d.end() - 1:matching(code, d.end() - 1)]
    if re.search(rf"\b{re.escape(params[i].split()[-1])}\b", body):
        return text
    text = text[:a + 1] + ", ".join(args[:i] + args[i + 1:]) + text[b:]
    return text[:d.start(1)] + (", ".join(params[:i] + params[i + 1:]) or "void") + text[d.end(1):]


def _span_of(code: str, open_at: int, arg: str) -> slice:
    """The slice of the call's argument ARG (as split_args gave it from CODE after OPEN_AT) in the text."""
    i = code.index(arg, open_at)
    return slice(i, i + len(arg))


_HEADER_IDS: set[str] = set()


@functools.lru_cache(None)
def header_types() -> set[str]:
    """Every word of the C headers: a type name that is not one of them is defined in a part."""
    return {w for h in (ROOT / "cport" / "include").glob("*.h") for w in re.findall(r"\b[A-Za-z_]\w*\b", h.read_text(errors="replace"))} | {"u32", "s32", "u8", "u16"}


def header_identifiers() -> set[str]:
    if not _HEADER_IDS:
        for h in (ROOT / "cport" / "include").glob("*.h"):
            _HEADER_IDS.update(re.findall(r"\b[A-Z_][A-Z0-9_]*\b", h.read_text(errors="replace")))
    return _HEADER_IDS


def plans(ctx: Context, only: set[str] | None = None) -> list[Plan]:
    out = []
    for file, (_, parts) in ctx.parts.items():
        for p in parts:
            if only is not None and p.owner not in only:
                continue
            pl = analyse(ctx, file, p)
            if pl is not None:
                out.append(pl)
    return out


# ── checks ──────────────────────────────────────────────────────────────────────────────────────────────────

def definition(sym: str, texts: dict[str, str]) -> str | None:
    """The definition of SYM (made non-static) with the #define lines and enums of the part that holds it."""
    for t in texts.values():
        m = re.search(rf"^(?:static )?([\w *]+?\b{re.escape(sym)}\([^;{{]*\)\s*\{{.*?^\}})", t, re.M | re.S)
        if m:
            consts = re.findall(r"^#define [^\n]*$|^(?:typedef )?enum\b[^;{]*\{[^}]*\}[^;]*;", t, re.M | re.S)
            return "\n".join(consts) + "\n" + m[1]
    return None


_TEXTS: dict[str, str] = {}
_REAL_TEST = None


def check(name: str, code: str, texts: dict[str, str]) -> tuple[bool, str]:
    """claude_convert.check() in idiomatic mode (farm.py's test on captured calls and random inputs, the kept
    exports, north_star's idiomatic criteria). The difftest host was built when the handlers' typed functions
    were static: when the candidate does not load (`undefined symbol: f`), f's definition from TEXTS (part ->
    text; its part's #define lines and enums with it) is appended to the code the test compiles, until it loads
    (at most 6 times). farm.test is wrapped once for the process (threads share it)."""
    global _REAL_TEST
    import claude_convert as cc
    import farm
    cc.IDIOMATIC = True
    _TEXTS.update(texts)
    if _REAL_TEST is None:
        _REAL_TEST = farm.test

        def test(n, c, snaps, contract, workdir, **kw):
            for _ in range(6):
                ok, report = _REAL_TEST(n, c, snaps, contract, workdir, **kw)
                m = re.search(r"undefined symbol: (\w+)", report)
                if ok or not m or not (d := definition(m[1], _TEXTS)):
                    return ok, report
                c += "\n" + d + "\n"
            return ok, report
        farm.test = test
    return cc.check(name, code)


def scratch_checks(plans_: list[Plan], game: Path = GAME, keep: Path | None = None) -> dict[str, list[str]]:
    """Every rewrite and its exports applied to a scratch copy of GAME: gcc -fsyntax-only of the changed files
    (GBA and host), tools/abi/preserves.py and tools/abi/leftovers.py --deep. Returns part -> problems."""
    import header_sync
    import layout
    problems: dict[str, list[str]] = collections.defaultdict(list)
    with tempfile.TemporaryDirectory() as tmp:
        g = Path(tmp) / "game"
        shutil.copytree(game, g)
        changed = apply(plans_, g)
        inc = ROOT / "cport" / "include"
        for f in sorted(changed):
            for cmd in (header_sync.GBA, header_sync.HOST):
                r = subprocess.run([*cmd, f"-I{inc}", f"-I{ROOT / 'cport' / 'host'}", str(g / f)], capture_output=True,
                                   text=True, timeout=600)
                if r.returncode:
                    err = next((l for l in r.stderr.splitlines() if "error" in l), r.stderr[:200])
                    for p in plans_:
                        if p.file == f or any(x[0] == f for x in p.exports):
                            problems[p.part].append(f"{cmd[0]} {f}: {err[:200]}")
        lay = layout.plan(layout.read_game(game_dir=str(g)), base=layout.read_game(game_dir=str(game)))
        for pr in lay.problems:
            for p in plans_:
                if p.part in pr or p.file in pr:
                    problems[p.part].append(f"layout: {pr[:200]}")
        mine = {p.part: set(re.findall(r"^[^\s#/*][^\n;=]*?\b(\w+)\s*\([^;]*\)\s*\{", p.text, re.M)) | {p.part}
                for p in plans_}
        for tool, extra, key in (("preserves.py", [], "violations"), ("leftovers.py", ["--deep"], "sites")):
            r = subprocess.run([sys.executable, str(ROOT / "tools" / "abi" / tool), *extra, str(g)],
                               capture_output=True, text=True, timeout=1800, cwd=ROOT)
            try:
                rep = json.loads(r.stdout)
            except json.JSONDecodeError:
                for p in plans_:
                    problems[p.part].append(f"{tool} did not run: {r.stderr[-200:]}")
                continue
            found = [x for x in rep.get(key, []) if not x.get("noted")]
            print(f"scratch tree, {tool}{' --deep' if extra else ''}: {(r.stderr.strip().splitlines() or [''])[-1]}", flush=True)
            for p in plans_:
                hit = [x for x in found if x.get("function") in mine[p.part]]
                if hit:
                    problems[p.part].append(f"{tool}: {hit[0].get('function')} {hit[0].get('reg', '')} {hit[0].get('why', hit[0].get('kind', ''))}"[:200])
        if keep:
            shutil.copytree(g, keep, dirs_exist_ok=True)
        print(f"scratch tree: {len(changed)} changed files compile for the GBA and the host"
              f"{'' if not any('gcc' in x for v in problems.values() for x in v) else ' (except those listed)'}", flush=True)
    return problems


def apply(plans_: list[Plan], game: Path) -> set[str]:
    """Write the rewritten parts of PLANS_ into GAME and drop `static` from their exports; the changed files."""
    import layout
    import unwrap
    by = {p.part: p for p in plans_ if p.text}
    changed = set()
    for file, text in layout.read_game(game_dir=str(game)).items():
        head, parts = layout.parts_of(file, text)
        new = [by[p.owner].text.rstrip() if p.owner in by else p.text for p in parts]
        if any(a != b.text for a, b in zip(new, parts)):
            cformat.write(game / file, head + "\n\n".join(new) + "\n")
            changed.add(file)
    for p in by.values():
        for file, typed in p.exports:
            path = game / file
            t = cformat.read(path)
            n = re.sub(rf"^static ({unwrap.PRIMITIVE} \*?{re.escape(typed)}\()", r"\1", t, count=1, flags=re.M)
            if n != t:
                cformat.write(path, n)
                changed.add(file)
    return changed


# ── results ─────────────────────────────────────────────────────────────────────────────────────────────────

def store(p: Plan, report: str) -> None:
    """build-claude-convert/_idiomatic/NAME: the attempt and a passed result the batch installs (idiomatic mode)."""
    d = IDIOM / p.part
    d.mkdir(parents=True, exist_ok=True)
    body = re.sub(r"^/\* ── \w+ ── \*/\n", "", p.text)
    f, attempt = d / "result.json", d / "dispatch.attempt1.c"
    if (f.exists() and json.loads(f.read_text()).get("installed") and attempt.exists()
            and attempt.read_text() != body.rstrip("\n") + "\n"):
        (d / "dispatch.installed.c").write_text(attempt.read_text())   # the switch in the tree (rebuild_base)
    if p.base:
        (d / "dispatch.base.c").write_text(p.base.rstrip("\n") + "\n")
    attempt.write_text(body.rstrip("\n") + "\n")
    (d / "dispatch.report1.txt").write_text("passed\n" + report + "\n")
    rec = {"model": "dispatch", "round": 1, "input": 0, "cache_write": 0, "cache_read": 0, "output": 0, "cost_usd": 0,
           "seconds": 0, "tokens": 0, "passed": True, "failure": None}
    f, before = d / "result.json", d / "result.before-dispatch.json"
    if f.exists() and not before.exists():
        before.write_text(f.read_text())
    if before.exists():                  # a second run starts again from the result before the first
        result = json.loads(before.read_text())
    else:
        result = {"name": p.part, "attempts": [], "tokens": 0, "retype": False}
    result["attempts"] = [x for x in result.get("attempts") or [] if x.get("model") != "dispatch"] + [rec]
    result.update(passed=True, winner=["dispatch", 1], installed=False, idiomatic=True, taken_out=None,
                  exports=[list(x) for x in p.exports],
                  dispatch={"table": p.table, "handlers": p.handlers, "new_params": p.new_params, "carry": p.carry,
                            "bound_check": p.bound_check, "empty_default": p.empty_default})
    result.pop("install_refused", None)
    result.pop("refused_files", None)
    f.write_text(json.dumps(result, indent=1) + "\n")
    log = d / "usage.jsonl"
    lines = [l for l in (log.read_text().splitlines() if log.exists() else []) if '"model": "dispatch"' not in l]
    log.write_text("".join(l + "\n" for l in lines + [json.dumps(rec)]))


def idiomatic_of(p: Plan, code: str | None = None) -> bool:
    """north_star.idiomatic() of the rewrite as it would be installed (CODE: comments blanked; default the rewrite):
    rewritten (idiomatic_text), no untyped callee or code-address call, no guest state outside the adapter, and
    cast_pass finds no redundant cast in the part's text."""
    import cast_pass
    import north_star
    code = strip(p.text) if code is None else code
    north_star.typed_parts()
    old = north_star._TEXTS.get(p.part)
    north_star._TEXTS[p.part] = code
    try:
        ok, _ = north_star.idiomatic_text(code)
        if not ok or north_star.untyped_callees(p.part) or north_star.guest_state(p.part):
            return False
    finally:
        if old is not None:
            north_star._TEXTS[p.part] = old
    parts = cast_pass.file_parts()
    if p.part not in parts:
        return True
    r = cast_pass.compute(parts[p.part][1], p.text)
    return sum(r["removed"].values()) == 0


def would_be_idiomatic(p: Plan) -> bool:
    """idiomatic_of() with the default path doing nothing (no table read, no helper): what a part that keeps the
    table read would reach if an index outside the table were out of the domain."""
    code = strip(p.text)
    code = re.sub(r"\n[ \t]*default:[^\n]*\n(?:[ \t]+(?:return )?[^\n]*\n)*?(?=[ \t]*\}\n)", "\n", code)
    if p.helper:
        m = re.search(rf"(?:static )?(?:inline )?(?:void|u32) {re.escape(p.helper)}\([^)]*\)\s*\{{", code)
        if m:
            code = code[:m.start()] + code[matching(code, m.end() - 1) + 1:]
    return idiomatic_of(p, code)


# ── commands ────────────────────────────────────────────────────────────────────────────────────────────────

def cmd_stats(a: argparse.Namespace) -> None:
    ctx = Context()
    ps = plans(ctx)
    print(inventory(ctx, ps))


def inventory(ctx: Context, ps: list[Plan]) -> str:
    tbl = ctx.tables
    named = collections.Counter(p.table for p in ps)
    shared = sum(1 for n in named.values() if n > 1)
    sizes = collections.Counter("1-2" if t.count <= 2 else "3-8" if t.count <= 8 else "9-32" if t.count <= 32 else "33+"
                                for t in tbl.values())
    reached = {v for v in ctx.pointers.values()}
    out = [f"jump tables declared: {len(tbl)} (entries 1-2: {sizes['1-2']}, 3-8: {sizes['3-8']}, 9-32: {sizes['9-32']}, "
           f"33+: {sizes['33+']}); {len(reached)} are also the word of another label (a literal or a table of tables)",
           f"tables read by a part: {len(named)} ({len(tbl) - len(named)} by none: the dispatcher is lifted only or "
           f"the table is read in assembly only); tables read by more than one part: {shared}",
           f"parts that read a jump table: {len(ps)}; eligible for the pilot: {sum(1 for p in ps if not p.reason)} "
           f"(default does nothing, out of domain: {sum(1 for p in ps if not p.reason and p.empty_default)}; keeps the "
           f"table read: {sum(1 for p in ps if not p.reason and not p.empty_default)}, of them with a bound check: "
           f"{sum(1 for p in ps if not p.reason and not p.empty_default and p.bound_check)}; rebuilt from an installed "
           f"switch: {sum(1 for p in ps if not p.reason and p.rebuilt)})",
           "not eligible, by reason (parts):"]
    for k, n in collections.Counter(p.kind for p in ps if p.reason).most_common():
        out.append(f"  {n:5d}  {k}")
    big = [p for p in ps if p.kind.startswith("more than 8")]
    agree = disagree = untyped = 0
    for p in big:
        t = tbl[p.table]
        hs = [ctx.handler(h) if h else "none" for h in dict.fromkeys(t.handlers)]
        if any(isinstance(h, str) for h in hs):
            untyped += 1
        elif len({tuple(h.args) for h in hs}) == 1:
            agree += 1
        else:
            disagree += 1
    out.append(f"larger tables (9 entries or more) read through a code address: {len(big)} parts; every handler typed "
               f"and guest-free: {agree} agree on their arguments (typedef form), {disagree} do not (context struct "
               f"or shims); {untyped} have a handler that is not")
    return "\n".join(out)


def cmd_show(a: argparse.Namespace) -> None:
    ctx = Context(quick=False)
    want = a.what
    ps = plans(ctx)
    hit = [p for p in ps if p.part == want or p.table == want]
    if want in ctx.tables:
        t = ctx.tables[want]
        print(f"{t.name} at {t.address:#010x}, {t.count} entries:")
        for i, (w, h) in enumerate(zip(t.words, t.handlers)):
            got = ctx.handler(h) if h else "no function"
            desc = got if isinstance(got, str) else f"{got.typed}({', '.join(got.params)}) <- {'R%d = ' % got.dest if got.dest is not None else ''}{got.typed}({', '.join(got.args)})"
            print(f"  [{i}] {w:#010x} {h}: {desc}")
    for p in hit:
        print(f"\n== {p.part} ({p.file}), table {p.table}: {'eligible' if not p.reason else 'not eligible: ' + p.reason}")
        if p.text:
            print(f"exports: {p.exports}; new parameters: {p.new_params}; carries: {p.carry or '-'}; bound check: {p.bound_check}")
            print(p.text)


def cmd_pilot(a: argparse.Namespace) -> None:
    import concurrent.futures as cf
    import unwrap
    ctx = Context()
    only = None
    if a.names:
        only = {l.split()[0] for l in Path(a.names).read_text().splitlines() if l.strip()}
    ps = plans(ctx, only)
    print(inventory(ctx, ps), flush=True)
    todo = [p for p in ps if not p.reason][:a.limit or None]
    texts = {q.owner: q.text for _, (_, qs) in ctx.parts.items() for q in qs}
    # the test sees the tree with every pilot export applied (the appended definitions come from there)
    for p in todo:
        texts[p.part] = p.text

    def one(p: Plan) -> tuple[Plan, bool, str]:
        body = re.sub(r"^/\* ── \w+ ── \*/\n", "", p.text)
        ok, report = check(p.part, body, texts)
        return p, ok, report
    passed: list[tuple[Plan, str]] = []
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for p, ok, report in ex.map(one, todo):
            first = report.strip().splitlines()[0][:150] if report.strip() else ""
            print(f"{p.part}: {'passes' if ok else 'FAILS ' + first}", flush=True)
            if ok:
                passed.append((p, report))
    print(f"farm.py's test and the idiomatic check: {len(passed)} of {len(todo)} pass", flush=True)
    problems = scratch_checks([p for p, _ in passed], keep=Path(a.keep) if a.keep else None) if passed else {}
    for n, pr in problems.items():
        print(f"{n}: scratch check: {'; '.join(pr)[:300]}")
    good = [(p, r) for p, r in passed if p.part not in problems]
    for p, _ in good:
        print(f"{p.part}: default {'empty (out of domain)' if p.empty_default else 'keeps the table read'}; "
              f"north_star.idiomatic() of the rewrite: {'yes' if idiomatic_of(p) else 'no'}", flush=True)
    idiom = [p.part for p, _ in good if idiomatic_of(p)]
    could = [p.part for p, _ in good if not p.empty_default and would_be_idiomatic(p)]
    print(f"all checks: {len(good)} parts; {len(idiom)} reach north_star.idiomatic() as stored; {len(could)} more "
          f"would with a default that does nothing")
    if a.write:
        for p, r in good:
            store(p, r)
        # a part that fails this run keeps its place when an earlier run stored it (its result is still there)
        old = [l.split()[0] for l in NAMES.read_text().splitlines() if l.strip()] if NAMES.exists() else []
        keep = [n for n in old if (IDIOM / n / "result.json").exists()
                and "dispatch" in json.loads((IDIOM / n / "result.json").read_text())]
        NAMES.write_text("".join(f"{n}\n" for n in dict.fromkeys(keep + [p.part for p, _ in good])))
        print(f"stored {len(good)} results; names in {NAMES.relative_to(ROOT)}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("stats").set_defaults(fn=cmd_stats)
    s = sub.add_parser("show")
    s.add_argument("what")
    s.set_defaults(fn=cmd_show)
    s = sub.add_parser("pilot")
    s.add_argument("--write", action="store_true")
    s.add_argument("--limit", type=int, default=0)
    s.add_argument("-j", "--jobs", type=int, default=4)
    s.add_argument("--names")
    s.add_argument("--keep", help="copy the scratch tree (every rewrite applied) to this directory")
    s.set_defaults(fn=cmd_pilot)
    sub.add_parser("test").set_defaults(fn=lambda a: sys.exit(subprocess.run(
        [sys.executable, "-m", "pytest", "-q", str(ROOT / "tools" / "test_dispatch_tables.py")], cwd=ROOT).returncode))
    a = ap.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()
