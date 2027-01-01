#!/usr/bin/env python3
"""Model tasks for the typed parts the scheduler never sends (idiomatic rewrites it calls blocked).

  tools/model_tasks.py pick TASK [--group G] [--limit N]            the parts a task would take, best first
  tools/model_tasks.py run TASK [NAME...] [--limit N] [-j 6] [--model sonnet] [--stop 72]
                                              run them: model, tests, one repair round; results in STORE/NAME. It refuses to start when a callee cannot
                                              be called or the test program is old (refusal()), leaves out what a model cannot finish (`held`), stops
                                              a run that does not pay (tools/run_guard.py) and prints its report at the end
  tools/model_tasks.py held [TASK]            every open part that is not offered, with the reason, and the types, fields, symbols and callees outside
                                              the parts by how many parts each blocks
  tools/model_tasks.py report LOG|STORE       what came of a run: passes, failures by kind, tokens per pass, what stopped it
  tools/model_tasks.py program                lift, and build the test program from the tree as it is
  tools/model_tasks.py stats [TASK]           pass rate, levels and tokens per level of the stored results
  tools/model_tasks.py install [NAME...] [--dry]   put stored results into cport/src/game of this checkout; a result whose
                                              part, contract or callee interface changed since is refused, with the reason
  tools/model_tasks.py recheck [NAME...]      results whose part changed since: the full test on the tree as it is now; what passes can be
                                              installed, what fails is open for a new run
  tools/model_tasks.py retest [NAME...]       the stored attempts that failed the behaviour test, again, after a repair of the test program
  tools/model_tasks.py joint [NAME...]        test stored results that pass alone together with their typed callers (tools/joint_test.py). `run` does this
                                              itself; do it again when a caller changed since. `install` takes only results tested like this
  tools/model_tasks.py coverage [NAME...]     do the test calls take every branch of each passed result? More calls are made for the branches left;
                                              a result with a branch no call takes waits, unless the machine code is the one from before the rewrite
  tools/model_tasks.py addresses [--least N]  the addresses that exist only as numbers, by the header field, table or callee they come from
  tools/model_tasks.py exports                before `call`: the callees' typed functions become callable from every file
  tools/model_tasks.py settle [-j 4]          after install: tools/carry_up.py gives the direct callers the registers they need from a rewrite;
                                              then compile, tools/abi/preserves.py and tools/retest.py on the whole tree; the results
                                              that break it go out again; then tools/cast_pass.py on the rest
  tools/model_tasks.py verify [NAME...]       the function test again on installed parts, as they are in the tree

STORE is build-claude-convert/_blockers (MODEL_TASKS_STORE overrides). Each result keeps the code that passed, the part it was
made from (old_part.c) and what that part relied on (deps.json), so a result can be installed on a later master.

Tasks:
  call    a part that still calls typed functions through guest registers, where tools/unwrap.py refuses (a register the callee leaves
          reaches the caller, a hand-written helper, a result read from a register the callee does not write). The model gets
          every callee's prototype, adapter and register contract and writes direct calls, and cleans the rest of the part in the same rewrite.
          Only parts whose callees all have a typed function that needs no guest register. A call through a ROM jump table counts
          when every handler in the table is such a callee: the prompt lists the table's entries and the rewrite is a switch.
  own     a part whose calls are all typed already and that fails only on its own code. Two groups the scheduler leaves out are in it:
          parts no route runs but that have synthetic calls (tools/synth_calls.py: the same function test), and parts whose
          memory has no struct in the headers. For those the prompt gives what the captured calls hold in each register, the call
          sites and the assembly, and lets the model declare the layout the code shows as a struct of the part, as
          tools/param_types.py does for the parameters it can follow.

The tests are those of every idiomatic rewrite (claude_convert.check: farm.test on captured, filled-in and random calls, stale registers,
preserves, leftovers, byte offsets, exports, north_star.idiomatic_text). tricks() adds refusals: a number cast to a pointer
without G, LD/ST or G moved into a wrapper or a macro, a new `register form` exception.
"""
from __future__ import annotations

import argparse
import concurrent.futures as futures
import contextlib
import dataclasses
import functools
import glob
import hashlib
import json
import multiprocessing
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
from collections import Counter, defaultdict
from collections.abc import Iterable, Iterator
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools/convert", "tools/verify", "tools/abi", "tools"):
    if str(ROOT / sub) not in sys.path:
        sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402
import claude_convert as cc  # noqa: E402
import farm  # noqa: E402
import joint_test  # noqa: E402
import layout  # noqa: E402
import models as backends  # noqa: E402
import north_star as ns  # noqa: E402
import run_guard  # noqa: E402
import tree  # noqa: E402

PATTERN = os.environ.get("MODEL_TASKS_PATTERN", "")      # a finished part (its code.c) that the prompt shows, for a family of near copies
STORE = Path(os.environ.get("MODEL_TASKS_STORE") or ROOT / "build-claude-convert" / "_blockers")


def rdir(name: str) -> Path:
    return STORE / name


LEFT_OUT = ROOT / "build" / "exports-left-out.json"      # callees that cmd_exports could not export -> why
INSTALLED = ROOT / "build" / "model-tasks-installed.txt"      # per checkout: several trees share a STORE


def refused_parts() -> set[str]:
    """Parts whose rewrite passed alone and was taken out at a landing (STORE/refused.tsv: part TAB reason TAB digest of the text). A new rewrite of the same
    text fails there again, so `run` offers them only by name."""
    f = STORE / "refused.tsv"
    return {line.split("\t")[0] for line in f.read_text().splitlines()} if f.exists() else set()


def installed_parts() -> set[str]:
    return set(INSTALLED.read_text().split()) if INSTALLED.exists() else set()


def record(name: str) -> dict[str, Any] | None:
    f = rdir(name) / "result.json"
    return {**json.loads(f.read_text()), "installed": name in installed_parts()} if f.exists() else None


def save(name: str, r: dict[str, Any]) -> None:
    (rdir(name) / "result.json").write_text(json.dumps({k: v for k, v in r.items() if k != "installed"}, indent=1) + "\n")
    if (have := installed_parts()) != (now := have | {name} if r.get("installed") else have - {name}):
        INSTALLED.parent.mkdir(exist_ok=True)
        INSTALLED.write_text("\n".join(sorted(now)) + "\n")


def squash(text: str) -> str:
    return re.sub(r"\s+", " ", text).strip()


def digest(text: str) -> str:
    """Of a part's text, in whatever layout it is; a typed function may have lost its `static` since (cmd_exports)."""
    return spaced_digest(cformat.pretty(text))


def spaced_digest(text: str) -> str:
    """digest() as it was until 2026-12-29, before cport/src/game had one layout: only the spacing did not count."""
    return hashlib.sha1(re.sub(r"\bstatic (?=(?:inline )?(?:const |struct )?\w+ \*?\w+\()", "", squash(text)).encode()).hexdigest()


def digest_of(recorded: str, file: Path) -> str:
    """The digest a result RECORDED of the text in FILE. One recorded before 2026-12-29 is brought up to date from that text."""
    if recorded and file.exists() and recorded == spaced_digest(text := file.read_text()):
        return digest(text)
    return recorded


# ── which parts ─────────────────────────────────────────────────────────────────────────────────────────────

@functools.lru_cache(None)
def testable() -> set[str]:
    """Typed parts with captured calls (a route's, a link session's or synthetic ones) on every entry, live code."""
    have = set(os.listdir(cc.SNAPSHOTS))
    skip = ns.dead_code() | ns.out_of_scope()
    return {n for n in cc.typed_file_parts() if n in have and n not in skip and farm.find_lifted(n)[0]
            and not cc.blocked_entries(n)}


def group(name: str) -> str:
    """syn | exec, and hard | soft (whether an LD/ST base has no type), of a part."""
    import scheduler
    hard = any(k != "ok" for k, n in scheduler.memory_blockers(name).items() if n)
    return ("exec" if name in scheduler.executed() else "syn") + ("-hard" if hard else "-soft")


def closing(text: str, at: int) -> int:
    """The `)` of the `(` at AT."""
    depth = 0
    for k in range(at, len(text)):
        depth += (text[k] == "(") - (text[k] == ")")
        if not depth:
            return k
    return len(text) - 1


@functools.lru_cache(None)
def number_addresses(name: str) -> tuple[tuple[str, str], ...]:
    """(where the number comes from, type) of every address NAME's typed functions make of a number."""
    return tuple((kind, t) for kind, t, _ in address_sources(name, ns.part_text(name)))


def address_sources(name: str, text: str) -> list[tuple[str, str, str]]:
    """(where the number comes from, type, the function it is in) of every G(T, x) in TEXT, a part of NAME with its comments blanked: a header
    field, a table, the result of a callee, a RAM word, a parameter. Locals are followed to what they were set to."""
    out = []
    for fn, body in functions(text):
        if fn.startswith("call_") or re.search(rf"^Next\s+{fn}\b", body.strip()):
            continue
        params = body[:body.find("{")]
        for m in re.finditer(r"\bG\(\s*([\w ]+?\**)\s*,", body):
            e = body[m.end():closing(body, m.start() + 1)].strip()
            for _ in range(4):
                w = re.fullmatch(r"\(?(\w+)\)?(?:\s*[+-].*)?", e, re.S)
                a = re.findall(rf"\b{w[1]}\s*=\s*([^=;][^;]*);", body) if w and not w[1].isupper() and not w[1][0].isdigit() else []
                if not a:
                    break
                e = a[0].strip()
            word = re.fullmatch(r"\(?(\w+)\)?(?:\s*[+-].*)?", e, re.S)
            strip = lambda c: re.sub(rf"^call_|_{name}$", "", c)      # noqa: E731
            if x := re.fullmatch(r"\(*(?:eToolkit\.|.*->)(\w+)\)*(?:\s*[+-].*)?", e, re.S):
                base = re.search(r"(\w+)(?:->|\.)\w+\)*(?:\s*[+-].*)?$", e, re.S)
                d = re.search(rf"\b([A-Z]\w*)\s*\*\s*{base[1]}\b", body) if base else None
                kind = f"field {'Toolkit' if 'eToolkit' in e else d[1] if d else '?'}.{x[1]}"
            elif x := re.match(r"\(*(\w+)\.(\w+)", e):
                a = re.findall(rf"\b{x[1]}\s*=\s*(\w+)\s*\(", body)
                kind = f"result {strip(a[0])}.{x[2]}" if a else f"field ?.{x[2]}"
            elif re.match(r"\(*LD32\(", e):
                kind = "LD32 load"
            elif (x := re.match(r"\(*(call_\w+|[a-z]\w*)\s*\(", e)) and x[1] not in ("sizeof",):
                part = re.match(r"\.(\w+)", e[closing(e, x.end() - 1) + 1:])
                kind = "result " + strip(x[1]) + (f".{part[1]}" if part else "")
            elif x := re.match(r"\(*\*?(\w+)\s*\[", e):
                kind = "table " + x[1]
            elif x := re.match(r"\(*A_(\w+)", e):
                kind = "label " + x[1]
            elif word and re.fullmatch(r"(?:dword|word|p[A-Z])\w*", word[1]):
                kind = "RAM word " + word[1]
            elif word and re.search(rf"\b{word[1]}\b", params):
                kind = "parameter (u32)"
            elif word and re.fullmatch(r"R\d+|SP", word[1]):
                kind = "register"
            else:
                kind = "other"
            out.append((kind, m[1], fn))
    return out


@functools.lru_cache(None)
def pointer_members() -> set[str]:
    return {m[1] for body in cc.struct_header()[0].values() for line in body if (m := re.match(r"\s*(?:const |struct )*[A-Zusb]\w* \*+(\w+);", line))}


def unreachable(name: str) -> bool:
    """An address of NAME exists only as a number in a header field or a RAM word: no rewrite of the part can give it a type (0 of 40 on 2026-12-23)."""
    return any(k.startswith("RAM word ") or k.startswith("field ") and k.split(".")[1] not in pointer_members() for k, _ in number_addresses(name))


MEMORY_BASE = re.compile(r"\b(?:LDS?|ST)(?:8|16|32)\(")


def bases_as_casts(text: str) -> str:
    """TEXT with every LD8(x), ST16(x, v) and so on written G(u8, x), so that address_sources() follows those addresses too."""
    out, at = [], 0
    for m in MEMORY_BASE.finditer(text):
        if m.start() < at:
            continue
        end, depth, k = closing(text, m.end() - 1), 0, m.end()
        while k < end and (depth or text[k] != ","):
            depth += (text[k] == "(") - (text[k] == ")")
            k += 1
        out += [text[at:m.start()], "G(u8, ", text[m.end():k], ")"]
        at = end + 1
    return "".join(out) + text[at:]


@functools.lru_cache(None)
def result_types() -> dict[str, tuple[str, dict[str, str]]]:
    """callee -> (the type its typed function returns, that type's members when it is a result struct of typed_calls.h)."""
    header = (ROOT / "cport/include/typed_calls.h").read_text()
    members = {m[2]: {f[2]: f[1].strip() for f in re.finditer(r"^\s*([\w ]+?\**)\s*\b(\w+)(?:\[\w+\])?;", m[1], re.M)}
               for m in re.finditer(r"typedef struct \{([^{}]*)\} (\w+);", header)}
    out = {}
    for c, i in interfaces().items():
        if m := re.match(r"\s*(?:static |inline |extern )*((?:const |struct )*\w+ \**)\s*\w+\(", i.prototype):
            out[c] = (squash(m[1]), members.get(m[1].strip(), {}))
    return out


def hands_back_argument(wrapper: str) -> bool:
    """A generated wrapper that returns its own argument (`return (u32)(uintptr_t)((ObjectHeader *)(r5));`): a register the callee preserves.
    The caller has that pointer already, so it is no address that the callee returns."""
    params = re.findall(r"(\w+)\s*[,)]", wrapper[:wrapper.find("{")])
    m = re.search(r"\breturn\s+((?:\((?:u32|uintptr_t)\))*)\(*(?:\(\w+ \*\))?\(?(\w+)\)*;\s*\}?\s*$", wrapper)
    return bool(m and m[2] in params)


def returned_addresses(name: str, text: str) -> list[str]:
    """The callees whose typed function hands TEXT, the part of NAME, an address as a number: the part casts the result, or a member of it, to a
    pointer or loads through it, and the callee's own type for it is an integer. No rewrite of the part can change that type."""
    found = {(k[7:].partition(".")[0].removesuffix(f"_{name}"), k.partition(".")[2]) for k, _, _ in address_sources(name, bases_as_casts(text))
             if k.startswith("result ")}
    for body in re.findall(r"^static [^\n;=]*\bcall_\w+\([^;{}]*\)\s*\{.*?^\}", text, re.M | re.S):       # a wrapper that casts what the callee leaves in r0
        if re.search(r"\bG\(\s*[\w ]+?\**\s*,\s*R0\s*\)", body) and (m := re.search(r"\bGUEST_CALL\((\w+)\)", body)):
            found.add((m[1], ""))
    same = {m[1].removesuffix(f"_{name}") for m in re.finditer(r"^static inline [^\n;=(]*\bcall_(\w+)\([^;{}]*\)\s*\{[^{}]*^\}", text, re.M) if hands_back_argument(m[0])}
    out = set()
    for callee, member in found:
        if callee in same:
            continue
        whole, members = result_types().get(callee, ("", {}))
        # a member that the callee's type does not have is a register its wrapper reads, not the result; r0 is the result
        if (members.get(member, "") if members and member else whole if member in ("", "r0", "result") else "") in ("u32", "s32", "uintptr_t"):
            out.add(callee)
    return sorted(out)


def cmd_addresses(a: argparse.Namespace) -> None:
    """Where the addresses that are only numbers come from, most parts first."""
    warm()
    rows: dict[str, set[str]] = defaultdict(set)
    types: dict[str, Counter[str]] = defaultdict(Counter)
    last = set()
    for n in ns.typed_parts():
        for kind, t in number_addresses(n):
            rows[kind].add(n)
            types[kind][t] += 1
        if not ns.untyped_callees(n) and not ns.guest_state(n):
            last.add(n)
    print("parts\tcalls typed\tsource\ttypes it is used as")
    for kind, names in sorted(rows.items(), key=lambda kv: (-len(kv[1]), kv[0])):
        if len(names) >= a.least:
            print(f"{len(names)}\t{len(names & last)}\t{kind}\t" + ", ".join(f"{t} {c}" for t, c in types[kind].most_common(4)))


def pick_own() -> list[str]:
    """The parts that a rewrite of their own code alone takes to level 3, the easy ones first. Run it after
    tools/param_pass.py and tools/value_pass.py, which type most addresses without a model."""
    out = [n for n in ns.typed_parts() if n in testable() and ns.part_failures(n)
           and not ns.untyped_callees(n) and not ns.guest_state(n)]
    return sorted(out, key=lambda n: (group(n).endswith("hard"), len(ns.part_text(n)), n))


# ── parts a model cannot finish ─────────────────────────────────────────────────────────────────────────────

INTEGER = r"(?:u32|s32|u16|s16|u8|s8|int|bool)"


@functools.lru_cache(None)
def object_types() -> dict[str, str]:
    """Data symbol -> the type of its elements, for the symbols the headers give one (cport/include/bn6f_data.h, bn6f_structs.h)."""
    text = "\n".join((ROOT / "cport/include" / f).read_text() for f in ("bn6f_data.h", "bn6f_structs.h"))
    return {m[1]: m[2].strip() for m in re.finditer(r"^#define (\w+) \(+\*?\(?((?:const |struct )*\w+ \**?) ?\*\)", text, re.M)}


def open_symbol(symbol: str) -> bool:
    """A data symbol whose elements are only numbers for the headers, or that they do not know."""
    return re.fullmatch(INTEGER, object_types().get(symbol, "u32")) is not None and re.search(r"_?[0-9A-F]{7}$|^[a-z]\w*[A-Z]|^p[A-Z]", symbol) is not None


def open_result(callee: str, member: str) -> bool:
    """Does the typed function of CALLEE (a register entry or a typed name) give this value as a number?"""
    c = interfaces().get(callee) or next((x for x in interfaces().values() if callee in (x.typed, x.new_name)), None)
    if c is None:
        return False
    head = c.prototype[:c.prototype.index("(")]
    if not member:
        return "*" not in head and re.match(rf"{INTEGER}\b", head) is not None
    kind = " ".join(head.split()[:-1])
    body = shared_result_types().get(kind) or next((b for n, b in shared_result_types().items() if n.split()[-1] == kind.split()[-1]), "")
    return re.search(rf"\b{INTEGER} {member};", body) is not None


def cast_causes(name: str, text: str, exported: set[str]) -> tuple[list[str], int]:
    """(what outside the part NAME gives an address as a number, how many casts have their reason inside) of the G(T, x) in TEXT."""
    own = {fn for fn, _ in functions(text)}
    out, inside = [], 0
    for kind, _, fn in address_sources(name, text):
        what, _, which = kind.partition(" ")
        cause = ""
        if what == "field" and (f := which.split(".")[1]) not in pointer_members() and not re.search(rf"\b\w+ {f}(?:\[\w*\])?;", text):
            cause = f"field {which}"
        elif what in ("label", "table") and open_symbol(which) or what == "RAM" and open_symbol(which := which.split()[-1]):
            cause = f"symbol {which}"
        elif what == "result" and (parts := which.split("."))[0] not in own and open_result(parts[0], "".join(parts[1:])):
            cause = f"callee {which}"
        elif kind == "parameter (u32)" and fn in exported:
            cause = f"callers of {name} ({fn} takes a number)"
        if cause:
            out.append(cause)
        else:
            inside += 1
    return list(dict.fromkeys(out)), inside


def member_owner(var: str, text: str) -> str:
    """The type of VAR when it is a struct that a header or a callee declares, not the part."""
    t = re.search(rf"\b([A-Z]\w+) \**{var}\b\s*[=;,)]", text)
    return t[1] if t and not re.search(rf"\}}\s*{t[1]};|\bstruct {t[1]}\s*\{{", text) else ""


def report_causes(name: str, code: str, report: str, exported: set[str]) -> list[str]:
    """What outside the part keeps an attempt that behaves right from level 3, when every line of its REPORT comes from there; else nothing.
    The headers and callees are those of the tree now: a cause that was repaired since does not count."""
    import lint
    text = lint.strip(cformat.flat(code, keep_lines=True))[0]
    casts, inside = cast_causes(name, text, exported)
    out: list[str] = []
    for line in re.findall(r"^- (.*)", report, re.M):
        shown = (re.findall(r"`([^`]*)`", line) or [""])[-1]
        if "guest address cast" in line:
            found = [] if inside else casts
        elif "register-named value" in line:
            uses = list(ns.REGISTER_NAME.finditer(shown))
            owners = [member_owner(m[1], text) if (m := re.search(r"(\w+)(?:\.|->)$", shown[:u.start()])) else "" for u in uses]
            found = [f"type {t}" for t in owners] if owners and all(owners) else []
        elif m := re.match(r"(\w+) is still called through GUEST_CALL", line):
            found = [f"callee {m[1]}"] if farm.find_lifted(m[1])[0] and not callable_callee(m[1]) else []
        elif "LD/ST memory macro" in line or "address arithmetic" in line:
            used = re.findall(r"\bA_(\w+)", shown)
            found = [f"symbol {s}" for s in used] if used and all(open_symbol(s) for s in used) else []
        else:
            found = []
        if not found:
            return []
        out += found
    return list(dict.fromkeys(out))


@functools.lru_cache(None)
def stores() -> list[Path]:
    """Every store of model results: this checkout's and those of the main checkout's work trees (MODEL_TASKS_HISTORY: other globs)."""
    main = next((p.parent for p in ROOT.parents if p.name == "build-wf-worktrees"), ROOT)
    globs = os.environ.get("MODEL_TASKS_HISTORY", f"{main}/build-claude-convert/_* {main}/build-wf-worktrees/*/build-claude-convert/_*").split()
    return sorted({Path(d) for g in globs for d in glob.glob(g)} | {STORE})


@functools.lru_cache(None)
def last_attempt(name: str) -> tuple[str, str, str]:
    """(the time, code, report) of the last model attempt on NAME that is stored anywhere, when it behaved right and was not idiomatic."""
    best: tuple[str, dict[str, Any], Path] = ("", {}, STORE)
    for s in stores():
        f = s / name / "result.json"
        try:
            r = json.loads(f.read_text())
        except (OSError, ValueError):
            continue
        if r.get("attempts") and r.get("time", "") > best[0]:
            best = (r["time"], r, f.parent)
    when, r, d = best
    if not r or r.get("passed") or r["attempts"][-1].get("failure") != "not idiomatic":
        return when, "", ""
    k = r["attempts"][-1].get("round")
    code, report = d / f"attempt{k}.c", d / f"report{k}.txt"
    return (when, code.read_text(), report.read_text()) if code.exists() and report.exists() else (when, "", "")


def outside(name: str) -> tuple[str, list[str]]:
    """(why no rewrite of NAME's part alone can finish it, the causes outside it), by facts of the tree and by its last attempt."""
    callees = [c for c in ns.untyped_callees(name) if c != "(code address)"]
    if bad := [c for c in callees if not callable_from(name, c)]:
        return "a callee has no interface that can be called", [f"callee {c}" for c in bad]
    if dispatched(name) is None:
        return "it calls through a table that is not known, too long, or has a handler that cannot be called", []
    left = json.loads(LEFT_OUT.read_text()) if LEFT_OUT.exists() else {}
    if bad := [c for c in direct_callees(name) if c in left]:
        return "a callee cannot be exported", [f"callee {c}" for c in bad]
    if (callees or ns.guest_state(name)) and passed_toolkit(name):
        return "callers in other parts pass it the toolkit (tools/toolkit_pass.py)", []
    if unreachable(name):
        kinds = {k for k, _ in number_addresses(name)}
        return "a field or a RAM word holds an address as a number", sorted(
            k.replace("RAM word", "symbol") for k in kinds if k.startswith("RAM word ") or k.startswith("field ") and k.split(".")[1] not in pointer_members())
    if bad := returned_addresses(name, ns.part_text(name)):
        return "a callee returns an address as a number", [f"callee {c}" for c in bad]
    when, code, report = last_attempt(name)
    if code and (causes := report_causes(name, code, report, set(exports_of(name)))):
        return f"the attempt of {when[:10]} behaves right and fails only on what is outside the part", causes
    return "", []


@functools.lru_cache(None)
def left_alone() -> tuple[set[str], set[str]]:
    return ns.dead_code(), ns.out_of_scope()


def untestable(name: str) -> str:
    """Why testable() leaves NAME out."""
    dead, wireless = left_alone()
    if name in dead:
        return "dead code"
    if name in wireless:
        return "out of scope (wireless)"
    if name not in cc.typed_file_parts():
        return "its part holds several functions that are not entries of one unit"
    if not (cc.SNAPSHOTS / name).is_dir():
        return "no captured or synthetic calls to test it on"
    if not farm.find_lifted(name)[0]:
        return "no lifted original to test it against"
    return "another entry of it has no captured calls" if cc.blocked_entries(name) else ""


def not_offered(name: str, busy: set[str] = frozenset()) -> tuple[str, list[str]]:
    """(why `run` does not offer the open part NAME, the causes outside it). BUSY: in the batch loop now."""
    if why := untestable(name):
        return why, []
    why, causes = outside(name)
    if why:
        return why, causes
    if name in busy:
        return "the batch loop converts it now", []
    if name in refused_parts():
        return "its rewrite was taken out at a landing (refused.tsv)", []
    if r := record(name):
        if r["installed"]:
            return "installed here, not settled", []
        if r["passed"]:
            return "passed, waits for `install`", []
        if digest_of(r["old"], rdir(name) / "old_part.c") == digest(cc.typed_file_parts()[name][1].text):
            return f"tried in this store on the same text: {r['attempts'][-1]['failure'] if r['attempts'] else r.get('why', 'failed')}", []
    return "", []


def task_of(name: str) -> str:
    return "call" if ns.untyped_callees(name) or ns.guest_state(name) else "own"


def cmd_held(a: argparse.Namespace) -> None:
    """Every typed part that is not at level 3 yet; one that only has redundant casts left is tools/cast_pass.py's and not counted."""
    warm()
    names = [n for n in sorted(ns.typed_parts()) if not ns.idiomatic_without_casts(n) and a.task in ("", task_of(n))]
    prepare(names)
    offered = {n for t in TASKS if a.task in ("", t) for n in open_parts(t)}
    why = {n: not_offered(n, in_batch()) for n in names if n not in offered}
    blocked: dict[str, set[str]] = defaultdict(set)
    for n, (reason, causes) in why.items():
        print(f"{n}\t{task_of(n)}\t{reason or 'NO REASON'}\t{', '.join(causes)}")
        for c in causes:
            blocked[c].add(n)
    print("\nreasons:")
    for reason, k in Counter(re.sub(r"\d{4}-\d\d-\d\d", "its last run", r) or "NO REASON" for r, _ in why.values()).most_common():
        print(f"{k:6} {reason}")
    print("\noutside causes: parts blocked, those it blocks alone, cause")
    for c, parts in sorted(blocked.items(), key=lambda kv: (-len(kv[1]), kv[0]))[:a.top]:
        print(f"{len(parts):6} {sum(len(why[n][1]) == 1 for n in parts):6} {c}")
    print(f"\n{len(names)} open typed parts = {len(offered)} offered + {len(why)} held; {sum(not r for r, _ in why.values())} without a reason, "
          f"{len(offered - set(names))} offered that are not open")


# ── before a run ────────────────────────────────────────────────────────────────────────────────────────────

def old_program() -> str:
    """Why the test program is not the tree's, or nothing."""
    program = Path(farm.DIFFTEST)
    if not program.exists():
        return f"{program} is not built"
    built = program.stat().st_mtime
    port = ROOT / "cport"
    new = [f for g in ("src/**/*.c", "include/**/*.h", "host/*.[ch]") for f in port.glob(g) if f.stat().st_mtime > built]
    return f"{len(new)} files are newer than the test program ({new[0].relative_to(ROOT)})" if new else ""


def program_symbols() -> set[str]:
    out = subprocess.run(["nm", farm.DIFFTEST], capture_output=True, text=True, timeout=120).stdout
    return {f[2] for line in out.splitlines() if len(f := line.split()) == 3 and f[1] == "T"}


def unlinked(name: str, have: set[str]) -> list[str]:
    """The callees NAME's rewrite would call that a candidate cannot link with (HAVE: the program's functions)."""
    cs, out = interfaces(), []
    for c in direct_callees(name):
        i = cs.get(c)
        if i is None or i.static or i.types or i.new_name or i.typed not in have:
            out.append(c)
    return out


def refusal(names: list[str]) -> str:
    """Why a run on NAMES must not start, with the command that repairs it. No model, no tokens."""
    if why := old_program():
        return f"{why}\n  repair: python3 tools/model_tasks.py program"
    have = program_symbols()
    if bad := {n: u for n in names if (u := unlinked(n, have))}:
        callees = Counter(c for u in bad.values() for c in u)
        return (f"{len(bad)} of {len(names)} parts would call {len(callees)} functions that a candidate cannot link with: "
                + ", ".join(c for c, _ in callees.most_common(5)) + "\n  repair: python3 tools/model_tasks.py exports && python3 tools/model_tasks.py program")
    return ""


def cmd_program(a: argparse.Namespace) -> None:
    """The host test program of the tree as it is: lift around the C, then make."""
    import contract_outputs
    port = ROOT / "cport"
    subprocess.run([sys.executable, str(ROOT / "tools/lifter/lift.py"), "--bn6f", str(ROOT / "bn6f"), "--out", str(port / "src/lifted"),
                    "--inc", str(port / "include"), "--overrides", str(port / "src/game")], check=True, timeout=900, stdout=subprocess.DEVNULL)
    contract_outputs.narrow_pairs(str(port / "include/difftest_pairs.h"))
    subprocess.run(["make", "-s", "-C", str(port / "host"), f"-j{a.jobs}", "BUILD=../build-wf-host"], check=True, timeout=1800)
    os.utime(farm.DIFFTEST)                 # make leaves it alone when nothing in it changed
    print(f"built {farm.DIFFTEST}")


# ── the prompt ──────────────────────────────────────────────────────────────────────────────────────────────

LAYOUT_RULE = """   - Memory that no struct of the headers describes gets its layout from this code. First look for an existing type: the
     definitions below, the type of the callers' argument, the registers in the captured calls, the o<Struct>_ names.
     Only when none fits, declare a struct at the top of the part: `typedef struct { u8 unk_00; u8 pad_01[2]; u8 State; u32 *Next; } NoteEntry;`.
     Every field stands at the offset and has the width the code uses; the gaps are `u8 pad_XX[n]`. A field whose
     meaning the code shows gets a name that says it, any other is `unk_XX` (its offset in hex). A field that the code follows as an address is a
     pointer of its type. One comment line says what is known ("layout as this function uses it"). Name the type for what it
     is, or `<Function>Record`. The same bytes read with two widths are a union in the struct.
     A local layout is only for memory no header struct names: where the header struct of that memory has the member, use the header struct. Over a
     gap of a header struct (its member there is padding) write the cast from the typed pointer openly: `(NaviStats *)eToolkit.S2001c04_Ptr`; no `void *` local.
     Never copy a ROM table into a const array of the part: a callee or an index past its end reads the ROM bytes that follow. Use the
     game's table by its label when the headers declare it (`dword_80F4A50`, a `const u8 *`), else leave the address as it is.
     Comments describe the function, never the tests, this task or an attempt that failed.
   - An address must come from something that has the pointer type: a parameter `T *p` (the adapter passes `G(T, R5)`), a typed
     global, a `T *` field, a call that returns one. A static function's u32 parameter that is an address becomes `T *`. A cast of a
     number to a pointer in a typed function (`G(T, x)`, `(T *)x`, `(T *)(uintptr_t)x`) is refused, and so is moving such a
     cast, an LD/ST or a register into a wrapper, a macro, a union or a function named call_. When a number from an untyped table or a
     u32 field is the only source of the address, the part cannot be finished: reply with the best you can do.
"""
OWN_RULES = """
Additions for this rewrite (they win over the rules above where they differ):
""" + LAYOUT_RULE + """   - Numbers: a state, phase, step, timer, frame count, offset, mask or size gets a name for its part in this code (`STATE_LANDED`,
     `FADE_FRAMES`, `PANEL_ORIGIN_COLUMN`), in one enum at the top of the part. An argument whose meaning is only "the id this caller
     uses" gets a name for this use, from the function and what is done with it (`RESULT_SCREEN_TEXT_SCRIPT = 0x3A`), when the callee's
     parameter name or summary says what kind of id it is. Never a name that only repeats the value or says nothing (`VALUE_3A`, `CONST_4`).
     Look in the listed shared constants first.
   - The generated wrappers may lose parameters' casts, never gain work. Keep every wrapper that is still used, unchanged.
   - Keep the comments that are true; fix those that speak of registers.
"""


CALL_RULES = """
Direct calls (these win over rules 4, 5 and 7 and over the conventions about wrappers):
   - Every callee has a typed C function; its prototype is in the list below. Call it directly, with C values, and declare it at the top of
     the part by copying the prototype line exactly (a result struct type listed there is already in a header: do not define it).
     Delete the generated wrappers and helpers that set R0..R12 and run GUEST_CALL. The part you reply with holds no GUEST_CALL, no
     GUEST_CALL_ADDR and no register or flag macro outside the adapter `Next NAME(void)`. A wrapper that calls its typed function
     directly already may stay as it is; write no new function named call_.
   - The callee's adapter, listed below, says which register is which argument and which result: `R0 = f(G(BattleObject, R5), R1);` takes the
     object of R5 and the value of R1, and its result is what a caller finds in R0. SET_FLAGS_NZ(x) in it means a caller's `.z` is `x == 0`
     (and `.n` is `(s32)x < 0`), SET_FLAGS_CMP(a, b) means `.z` is `a == b` and `.c` is `a >= b` unsigned.
   - A register the old wrapper read back that the callee's adapter does not write still holds what it held before the call, when the callee's
     contract preserves it (it is not among the registers it changes): use the C value this function already has for it. When nothing in this
     function gave it a value, it is what this function was entered with: take it as a parameter that the adapter passes.
   - Only the registers and flags under "outputs" of this function's contract matter to its callers. If one of them holds what a callee left, return
     that value from the typed function (a field of the callee's result, or the value it had before the call) and let the adapter write it
     after the call. Outputs that this function never gives a value and its callees leave alone need nothing.
   - Name result fields and parameters for what they hold, never for a register or its role (leftover, kept_x, carried, caller_x, callee_x, held_x,
     passthrough, unused, scratch, arg3, x_r2 are refused).
   - The BIOS services are C functions of bios.h, which every file includes. Use them in place of swi_call, SWI and GUEST_CALL(SWI_...),
     and never write the service out in C:
       BiosDivision bios_divide(s32 numerator, s32 denominator);   .quotient, .remainder, .magnitude (the quotient without its sign)
       u32 bios_square_root(u32 value);
       void bios_cpu_set(const void *src, u32 dest, u32 control);  control: the count, | BIOS_FIXED_SOURCE for a fill, | BIOS_WORDS
       void bios_cpu_fast_set(const void *src, u32 dest, u32 control);
       u32 bios_lz77_unpack(const void *src, u32 dest);            returns where the unpacked data ends
       void bios_lz77_unpack_vram(const void *src, u32 dest);
     The value of a fill is a C local (`const u16 zero = 0; bios_cpu_set(&zero, ...)`), not a word on the guest stack.
     What the service leaves in registers counts only where it is an output of this function: Div leaves r0 = quotient, r1 = remainder,
     r3 = magnitude; CpuSet r3 = BIOS_CPU_SET_RETURN; LZ77 to RAM r1 = the end, r3 = 0. Return the value from the typed function under a name
     for what it means here, and let the adapter write the register.
   - Some callees still run register code inside, which can leave r4 to r7 different, while the original function kept them. The adapter may
     hold the incoming value and put it back after the call: `u32 object = R5; ... R5 = object;`. Do it when a test report names the register, or
     when the current adapter or a helper does it.
   - A call through a jump table (GUEST_CALL_ADDR of a table entry) becomes a `switch` on the index as the code has it (a byte offset stays one:
     cases 0, 4, 8, named in an enum for the handler's work: `STEP_CHARGE = 0, STEP_FIRE = 4`), each case a direct call of the handler's typed function.
     The helper set some registers before the call (`R0 = state;`): a handler that reads such a register gets that C value; any other
     register a handler's adapter reads holds what this function was entered with: a parameter from the adapter. An index outside the table is out of domain:
     `default: break;` with a short comment. What the handlers leave in registers matters only for this function's "outputs": then the switch
     collects that value from the handler's result, or keeps the entry's value when the handler leaves the register alone.
"""


def system_prompt(task: str = "own") -> str:
    text = cc.system_prompt()
    for old, new in (("never add a struct and never #define an offset", "never #define an offset"),):
        if old not in text:
            raise SystemExit(f"model_tasks: the rule {old!r} left tools/claude_convert.py")
        text = text.replace(old, new)
    text, n = re.subn(r"   - Memory with no struct \(a table at.*?(?=   - Keep each access's width)", "", text, flags=re.S)
    if n != 1:
        raise SystemExit("model_tasks: the 'Memory with no struct' rule left tools/claude_convert.py")
    return text + OWN_RULES + (CALL_RULES if task == "call" else "")


@functools.lru_cache(None)
def interfaces() -> dict[str, Any]:
    """Register entry -> its typed interface (unwrap.Callee)."""
    import unwrap
    return unwrap.callees(cc.GAME)


# Callees that stay static: offered as a callee, exported by every round, called by no part, so that gate.py's leftovers refuse the landing.
KEEP_STATIC = {"m4aSoundVSyncOff_814EF14"}


def callable_callee(name: str) -> bool:
    c = interfaces().get(name)
    return c is not None and not c.guest and name not in KEEP_STATIC


@functools.lru_cache(None)
def jump_tables() -> dict[str, Any]:
    import dispatch_tables as dt
    dt.WIDE = True
    return dt.tables() | tables_with_gaps(set(dt.tables()))


EMPTY = ""      # the handler of a table entry that is 0: no caller may pick it


def entries(t: Any) -> list[Any]:
    """The handlers of the jump table T without its empty entries (None: an entry that is no known function)."""
    return [h for h in t.handlers if h != EMPTY]


def tables_with_gaps(known: set[str]) -> dict[str, Any]:
    """Jump tables tools/dispatch_tables.py leaves out: any ROM label the game files name whose words up to the next label are functions or 0
    (state 0 of a menu often has no handler), two functions at least."""
    import bisect

    import data_types
    import dispatch_tables as dt
    rom, base = data_types.rom(), data_types.ROM_BASE
    names, _ = data_types.elf_symbols()
    units = dt.lifted_units()
    at: dict[int, list[str]] = defaultdict(list)
    for n, a in names.items():
        at[a].append(n)
    starts = sorted(at)
    used = set(re.findall(r"\b(?:A_)?([A-Za-z_]\w*)\b", "".join(f.read_text(errors="replace") for f in cc.GAME.glob("*.c"))))
    out = {}
    for n in sorted((used & set(names)) - known - set(units)):
        addr = names[n]
        i = bisect.bisect_right(starts, addr)
        if addr % 4 or not base <= addr < base + len(rom) or i == len(starts):
            continue
        words = [int.from_bytes(rom[a - base: a - base + 4], "little") for a in range(addr, min(starts[i], addr + 4 * 256) - 3, 4)]
        while words and words[-1] == 0:
            words.pop()
        functions = [next((x for x in sorted(at.get(w & ~1, [])) if x in units), None) if w & 1 else None for w in words]
        if sum(f is not None for f in functions) >= 2 and all(f or w == 0 for f, w in zip(functions, words)):
            end = addr + 4 * len(words) - base
            after = int.from_bytes(rom[end:end + 4], "little")
            out[n] = dt.Table(n, addr, len(words), words, [f or EMPTY for f in functions], after,
                              bool(after & 1) and any(x in units for x in at.get(after & ~1, [])))
    return out


MANY_HANDLERS = 40      # of a jump table; with more, the prompt is mostly callee sheets


def entry_kept(name: str) -> frozenset[str]:
    """The registers (`R5`) that hold what NAME was entered with at every call it makes through an address: the original neither writes
    them before, nor calls a function that changes them. Empty when that is not known."""
    import contract_outputs as co
    f = co.analysis().p.funcs.get(name)
    if f is None or f.arm:
        return frozenset()
    ins, sites = f.fn.ins, [i for i, x in enumerate(f.steps) if x.kind == "icall"]
    if not sites:
        return frozenset()
    kept = set(range(4, 8))
    for i, x in enumerate(f.steps[:max(sites)]):
        if x.kind != "icall" and ins[i].op != "bl":
            kept -= {r for r in kept if x.writes & co.BIT[f"r{r}"]}
    for callee in {x.args.split("//")[0].strip() for x in ins[:max(sites)] if x.op == "bl"}:
        lifted, _ = farm.find_lifted(callee)
        saved = set(farm.contract_of(lifted)["preserved"]) if lifted else set()
        kept -= {r for r in kept if f"r{r}" not in saved}
    return frozenset(f"R{r}" for r in kept)


def own_registers(handler: str) -> frozenset[str] | None:
    """The registers that HANDLER's typed function, or one below it, reads itself, when those are known and no flags, else None."""
    import dispatch_tables as dt
    c = interfaces().get(handler)
    return frozenset(c.takes) if c is not None and c.guest and handler not in KEEP_STATIC and dt.Context.takes_ok(c) else None


def callable_handler(handler: str, name: str) -> bool:
    """Can NAME's `switch` call the typed function of the jump table entry HANDLER directly? Also one that reads registers itself, as long
    as they hold what NAME was entered with (the rule of tools/dispatch_tables.py)."""
    if callable_callee(handler):
        return True
    own = own_registers(handler)
    return own is not None and own <= entry_kept(name)


@functools.lru_cache(None)
def kept_at(name: str, callee: str) -> frozenset[str]:
    """The registers (`R5`) that hold what NAME was entered with at every call of CALLEE in its original: no path from the entry to such a
    call writes them, and none of the functions called on the way may change them. Empty when that is not known."""
    import contract_outputs as co
    f = co.analysis().p.funcs.get(name)
    if f is None or f.arm or not f.steps:
        return frozenset()
    every = co.mask(co.REGS)
    at: list[int | None] = [every] + [None] * (len(f.steps) - 1)        # None: no path found yet
    sites, todo = [], [0]
    while todo:
        i = todo.pop()
        x, held = f.steps[i], at[i]
        assert held is not None
        if x.kind in ("call", "tail", "ctail") and x.target is not None:
            changed = co.may_change(x.target[0]) if x.target[1] == 0 else None
            after = held & ~(every if changed is None else co.mask(r for r in changed if r in co.REGS))
        else:
            after = 0 if x.kind in ("call", "icall", "opaque") else held & ~(x.writes or 0)
        nexts = [(i + 1, after)] if co.falls_through(x) else []
        nexts += [(j, held) for j in ([x.local] if x.kind in ("jmp", "cjmp") else x.locals if x.kind == "switch" else ())]
        for j, value in nexts:
            if j < len(f.steps) and (new := value if at[j] is None else at[j] & value) != at[j]:
                at[j] = new
                todo.append(j)
    sites = [i for i, x in enumerate(f.steps) if x.target is not None and x.target[0] == callee and at[i] is not None]
    held = every if sites else 0
    for i in sites:
        held &= at[i] or 0
    return frozenset(r.upper() for r in co.names_of(held))


def callable_from(name: str, callee: str) -> bool:
    """Can NAME's rewrite call the typed function of CALLEE directly? Also one that reads registers itself, somewhere below, as long as they
    hold at the call what NAME was entered with (callable_handler()'s rule). NAME then reads them too, so it must not have typed callers
    that rely on it reading nothing."""
    if callable_callee(callee):
        return True
    own = own_registers(callee)
    if own is None or not own <= kept_at(name, callee):
        return False
    mine = interfaces().get(name)
    return mine is not None and mine.guest and own <= mine.takes or not has_callers(name)


def dispatched(name: str) -> list[Any] | None:
    """The jump tables NAME's part calls through, when it calls through an address: None when one handler cannot be called directly, the
    table is not known or there are too many handlers for one prompt."""
    if "(code address)" not in ns.untyped_callees(name):
        return []
    named = set(re.findall(r"\b(?:A_)?([A-Za-z_]\w*)\b", ns.part_text(name)))
    ts = [t for n, t in jump_tables().items() if n in named]
    handlers = {h for t in ts for h in entries(t)}
    if not ts or None in handlers or len(handlers) > MANY_HANDLERS or not all(callable_handler(h, name) for h in handlers):
        return None
    return ts


def passed_toolkit(name: str) -> bool:
    """A function of NAME's part takes the toolkit from callers in other parts: only tools/toolkit_pass.py can take that parameter away."""
    import unwrap
    return "Toolkit *" in ns.part_text(name) and any(re.search(r"\bToolkit \*", proto) for proto in unwrap.exports_of(name).values())


def direct_callees(name: str) -> list[str]:
    """What NAME's rewrite has to call directly: its GUEST_CALL callees and the handlers of its jump tables."""
    out = [c for c in ns.untyped_callees(name) if c != "(code address)"]
    return list(dict.fromkeys(out + [h for t in dispatched(name) or () for h in entries(t)]))


def pick_call() -> list[str]:
    """The parts that direct calls take to level 3, with whatever else keeps their code from it. First those that many other parts call and
    cannot call directly yet (they use guest registers themselves), then few callees and short parts."""
    out = []
    waiting: Counter[str] = Counter()
    for n in ns.typed_parts():
        u = ns.untyped_callees(n)
        waiting.update(c for c in u if c != "(code address)" and not callable_callee(c))
        if n in testable() and (u or ns.guest_state(n)) and all(callable_from(n, c) for c in u if c != "(code address)") \
                and dispatched(n) is not None and not passed_toolkit(n):
            out.append(n)
    return sorted(out, key=lambda n: (-waiting[n] if waiting[n] >= 3 else 0, group(n).endswith("hard"), len(ns.untyped_callees(n)), len(ns.part_text(n)), n))


@functools.lru_cache(None)
def shared_result_types() -> dict[str, str]:
    text = (ROOT / "cport/include/typed_calls.h").read_text()
    return {m[2] or "struct " + m[1]: m[0].strip() for m in
            re.finditer(r"^(?:typedef )?struct ?(\w*) ?\{[^{}]*\} ?(\w*);", text, re.M)}


@functools.lru_cache(None)
def typed_mentions() -> dict[str, set[str]]:
    """Identifier before a `(` -> the parts it stands in."""
    out: dict[str, set[str]] = defaultdict(set)
    for n, (_, p) in cc.typed_file_parts().items():
        for w in set(re.findall(r"\b([A-Za-z_]\w*)\(", p.text)):
            out[w].add(n)
    return out


def exports_of(part: str, game: Path = cc.GAME) -> dict[str, str]:
    """unwrap.exports_of() from an index, without the static functions whose name another part only shares."""
    if part not in cc.typed_file_parts():
        return {}
    file, p = cc.typed_file_parts()[part]
    out = {}
    for m in re.finditer(r"^(static )?((?:const |struct )?\w+ \*?(\w+))\(([^)]*)\)\s*\{", p.text, re.M):
        if m[2].startswith("Next "):
            continue
        users = [q for q in typed_mentions().get(m[3], ()) if q != part]
        if m[1]:
            users = [q for q in users if cc.typed_file_parts()[q][0] == file
                     and not re.search(rf"^[\w *]+\b{m[3]}\([^;{{]*\)\s*\{{", cc.typed_file_parts()[q][1].text, re.M)]
        if users:
            out[m[3]] = f"{m[2]}({m[4]})"
    return out


def callee_sheet(name: str) -> str:
    """What a direct call of the register entry NAME needs: prototype, result type, adapter, registers it changes."""
    c = interfaces()[name]
    lifted, _ = farm.find_lifted(name)
    k = farm.contract_of(lifted) if lifted else {"outputs": [], "clobbers": [], "preserved": []}
    keep = set(k["preserved"])
    changes = [r for r in dict.fromkeys(k["outputs"] + k["clobbers"]) if r not in keep]
    ret = c.prototype.split("(")[0].rsplit(" ", 1)[0].replace("*", "").strip()
    part = next((t for f, p in ((n, cc.typed_file_parts().get(n)) for n in (name,)) if p for t in [p[1].text]), "")
    m = re.search(rf"^Next {re.escape(name)}\(void\) \{{\n.*?^\}}", part, re.M | re.S)
    note = cc.symbol_note(name, 200)
    return "\n".join(x for x in (
        f"{name}: {note}" if note else name, f"  prototype: `{c.prototype};`",
        "  its result type (in a header already): " + re.sub(r"\s+", " ", shared_result_types()[ret]) if ret in shared_result_types() else "",
        "  its adapter: " + re.sub(r"\s+", " ", re.sub(r"/\*.*?\*/", "", m[0], flags=re.S)) if m else "",
        f"  registers it changes: {' '.join(changes) or 'none'}; every other register is as before the call") if x)


def call_prompt(name: str) -> str:
    base = re.sub(r"Functions it calls, as generated typed wrappers.*?\n```\n\n", "", own_prompt(name), count=1, flags=re.S)
    at = base.rindex("\nReply with one ```c code block")
    sheets = "\n".join(callee_sheet(c) for c in direct_callees(name))
    reading = {c: r for c in ns.untyped_callees(name) if c != "(code address)" and not callable_callee(c) and (r := own_registers(c))}
    if reading:
        sheets += ("\nThese callees still read a register themselves, somewhere below; it must hold what this function was entered with, so do not "
                   "write it before the call: " + ", ".join(f"{c} ({' '.join(sorted(r))})" for c, r in reading.items()))
    for t in dispatched(name) or ():
        sheets += (f"\nJump table {t.name}, {t.count} entries, by its ROM words (byte offset: handler): "
                   + ", ".join(f"{4 * i:#x}: {h or '0, no handler: this index is out of domain'}" for i, h in enumerate(t.handlers))
                   + f"; the word after it is {t.after:#x}" + (" (a function)" if t.after_is_code else " (not a function: an index past the table is out of domain)"))
        own = {h: r for h in dict.fromkeys(entries(t)) if (r := own_registers(h)) and not callable_callee(h)}
        if own:
            sheets += ("\nThese handlers still read a register themselves, somewhere below; it must hold what this function was entered with, so "
                       "do not write it before the call: " + ", ".join(f"{h} ({' '.join(sorted(r))})" for h, r in own.items()))
    asm = "" if "The original assembly:" in base else f"\nThe original assembly:\n```\n{farm.find_asm(name) or ''}\n```\n"
    state = [*(f"runs {c} through GUEST_CALL" for c in ns.untyped_callees(name)), *ns.guest_state(name)]
    return (base[:at] + "\nAlso to go from this part (register-style calls):\n" + "\n".join(f"- {s}" for s in state)
            + ("\n\nThe callees, for direct calls:\n" + sheets if sheets else "") + "\n" + asm + pattern() + base[at:])


def pattern() -> str:
    if not PATTERN:
        return ""
    return ("\nA finished function of the same family. Its types, constants, helper and adapter show the wanted form; what this function does "
            f"comes from its own assembly alone:\n```c\n{Path(PATTERN).read_text().strip()}\n```\n")


@functools.lru_cache(None)
@functools.lru_cache(None)
def carry_tree() -> Any:
    """The installed parts, for the callers' questions; nothing here changes it (a repair makes its own)."""
    import carry_up
    return carry_up.Tree(cc.GAME, interfaces())


def has_callers(name: str) -> bool:
    import carry_up
    return bool(carry_up.typed_callers(carry_tree(), name))


def caller_needs(name: str) -> dict[str, list[str]]:
    """The direct typed callers of NAME whose contracts take a register from its call -> these registers (tools/carry_up.py needs)."""
    import carry_up
    return carry_up.needs(carry_tree(), name)


@functools.lru_cache(None)
def sources() -> dict[str, list[str]]:
    return {p.name: cformat.read(p).splitlines() for p in sorted(cc.GAME.glob("*.c"))}


@functools.lru_cache(None)
def mentions() -> dict[str, list[tuple[str, int]]]:
    """Identifier before a `(` -> the lines it stands on, over the game files."""
    out: dict[str, list[tuple[str, int]]] = defaultdict(list)
    for f, lines in sources().items():
        for i, l in enumerate(lines):
            for m in re.finditer(r"\b([a-zA-Z_]\w*)\(", l):
                out[m[1]].append((f, i))
    return out


def owner_at(file: str, line: int) -> str:
    lines = sources()[file]
    for i in range(line, -1, -1):
        if m := layout.PART.match(lines[i]):
            return m[1]
    return ""


def call_sites(name: str, limit: int = 6) -> list[str]:
    """Where other parts call the typed functions of NAME, or run its entry: `caller: line`."""
    out = []
    for fn in [*(f.name for f in ns.typed_parts().get(name, [])), name, f"call_{name}"]:
        for f, i in mentions().get(fn, []):
            line = sources()[f][i].strip()
            who = owner_at(f, i)
            if who == name or line.startswith(("/*", "*", "Next ")) or line.endswith(";") and re.match(r"(?!return\b|else\b)(?:static |struct |const )*\w+ \*?\w+\([^=]*\);$", line) and "=" not in line and not line.startswith(fn):
                continue
            out.append(f"{who}: `{line[:150]}`")
    return list(dict.fromkeys(out))[:limit]


@functools.lru_cache(None)
def ram_symbols() -> tuple[list[int], list[tuple[str, str]]]:
    """(addresses, [(typed RAM global, its struct)]) in address order."""
    import struct_infer
    types = {g: t for g, t in re.findall(r"^extern\s+(\w+)\s+(\w+)", (ROOT / "cport/include/bn6f_structs.h").read_text(), re.M) for g, t in [(t, g)]}
    rows = sorted((a, g) for g, a in struct_infer.global_addresses().items())
    return [a for a, _ in rows], [(g, types.get(g, "")) for _, g in rows]


def where(value: int) -> str:
    """What an entry register's value points at, as far as the typed globals say."""
    import bisect
    if 0x08000000 <= value < 0x08800000:
        return "a ROM address"
    if not (0x02000000 <= value < 0x02040000 or 0x03000000 <= value < 0x03008000):
        return ""
    at, syms = ram_symbols()
    i = bisect.bisect_right(at, value) - 1
    if i < 0:
        return "a RAM address"
    g, t = syms[i]
    off = value - at[i]
    return f"{g}{f'+{off:#x}' if off else ''} ({t})" if off < 0x1000 else "a RAM address"


def captured(name: str) -> str:
    """What the entry registers of NAME's contract inputs hold in the captured calls."""
    import struct_infer
    rec = struct_infer.entry_registers([name], cache=STORE / "entry-registers" / f"{name}.json").get(name)
    if not rec:
        return ""
    lifted, _ = farm.find_lifted(name)
    lines = []
    for r in farm.contract_of(lifted)["inputs"]:
        if not re.fullmatch(r"r\d+", r) or int(r[1:]) > 12 or r == "r10":
            continue
        vals = rec["values"][int(r[1:])]
        if vals is None:
            lines.append(f"- {r}: more than 64 values")
            continue
        seen = Counter(where(v) or "number" for v in vals)
        nums = [f"{v:#x}" for v in vals if not where(v)][:8]
        lines.append(f"- {r}: " + ", ".join(k for k, _ in seen.most_common(4) if k != "number")
                     + (("; " if len(seen) > 1 else "") + f"numbers {', '.join(nums)}" if nums else ""))
    return "\n".join(lines)


def records_of(text: str) -> str:
    """The definitions of the record types (bn6f_records.h) TEXT names."""
    h = (ROOT / "cport/include/bn6f_records.h").read_text()
    out = []
    for t in dict.fromkeys(re.findall(r"\b(?:Rec|Arg)_\w+\b", text)):
        if m := re.search(rf"^typedef struct {re.escape(t)} \{{\n.*?^\}} {re.escape(t)};", h, re.M | re.S):
            out.append(m[0])
    return "\n".join(out[:6])


def struct_lines(names: list[str], part: str) -> str:
    """The header's definitions of the structs NAMES (whole when short, else the members near the offsets PART uses)."""
    structs, _ = cc.struct_header()
    used = {int(x, 0) for x in re.findall(r"\b(0[xX][0-9A-Fa-f]+|0|[1-9]\d*)\b", part)}
    out = []
    for n in names[:3]:
        body = structs.get(n)
        if not body:
            continue
        keep = body if len(body) <= 45 else [l for l in body if (m := re.search(r"/\* (0x[0-9A-Fa-f]+)", l)) and int(m[1], 16) in used]
        out.append(f"struct {n} {{{'' if keep is body else '  /* the members at the offsets this part uses */'}\n" + "\n".join(keep) + "\n};")
    return "\n".join(out)


def own_prompt(name: str) -> str:
    base = cc.idiomatic_prompt(name).replace("no named field has this offset: leave the number and add a short comment", "no named field in the headers")
    part = cc.typed_file_parts()[name][1].text
    at = base.rindex("\nReply with one ```c code block")
    more = []
    if cap := captured(name):
        more.append("What the entry registers hold in the captured calls (RAM addresses by the typed global they are in):\n" + cap)
        shown = set(re.findall(r"^struct (\w+) \{", base, re.M))
        kinds = [t for t in dict.fromkeys(re.findall(r"\((\w+)\)", cap)) if t not in shown and t not in ("ROM",)]
        if defs := struct_lines(kinds, part):
            more.append("Their definitions:\n" + defs)
    if sites := call_sites(name):
        more.append("Calls of this part's functions elsewhere:\n" + "\n".join(f"- {s}" for s in sites))
    if recs := records_of(part):
        more.append("Record types this part names (cport/include/bn6f_records.h):\n" + recs)
    if group(name).endswith("hard") and (asm := farm.find_asm(name)):
        lines = asm.splitlines()
        more.append("The original assembly:\n```\n" + "\n".join(lines[:120]) + "\n```")
    return base[:at] + "\n" + "\n\n".join(more) + "\n" + base[at:]


# ── the tests ───────────────────────────────────────────────────────────────────────────────────────────────

NUMBER_TYPES = r"(?:u32|s32|u16|s16|u8|s8|uintptr_t|int|unsigned|size_t)"


def functions(code: str) -> list[tuple[str, str]]:
    return [(m[1], m[0]) for m in ns.FUNCTION.finditer(code)]


# a BIOS call: through the guest registers, or by one of bios.h's C functions (bios_divide, bios_cpu_set ...)
BIOS_CALL = r"\bswi_call\s*\(|\bSWI\s*\(|\bGUEST_CALL\w*\s*\(\s*SWI_|\bbios_(?:divide|square_root|arctan2|cpu_set|cpu_fast_set|lz77_unpack|lz77_unpack_vram)\s*\("


def bios_calls(code: str) -> int:
    """The BIOS calls CODE makes. A helper that only wraps one counts where it is called, so that a call of bios.h's function in
    its place is not a call less."""
    total = len(re.findall(BIOS_CALL, code))
    for fn, body in functions(code):
        if len(re.findall(BIOS_CALL, body)) == 1 and not re.search(r"\b(?:for|while|if|switch)\b", body) and not re.match(r"(?:static )?Next\b", body):
            named = len(re.findall(rf"\b{fn}\s*\(", code)) - len(re.findall(rf"^[^\n{{}}=;]*\b{fn}\([^{{}};]*\)\s*[;{{]", code, re.M))
            total += max(named - 1, 0)
    return total


CONST_TABLE = re.compile(r"^[ \t]*(?:static const|const static|const) (?!char\b)\w+ (\w+)((?:\[[^\]]*\])+)\s*=\s*\{", re.M)


def loose_tables(code: str) -> list[str]:
    """The const arrays CODE defines that something could read past the end of: handed on as a pointer, or indexed by a value that is not a
    constant, masked, or the counter of a loop with a limit. The original reads on in the ROM there, a copy in C does not."""
    out = []
    for m in CONST_TABLE.finditer(code):
        rest = code[:m.start()] + code[m.end():]
        for use in re.finditer(rf"(\bsizeof\s*\(?\s*)?\b{m[1]}\b(?:\[([^\]]*)\])?", rest):
            index = use[2]
            if use[1] or index is not None and (
                    re.fullmatch(r"\s*(?:0x[0-9A-Fa-f]+|\d+|[A-Z][A-Z0-9_]*)\s*", index) or re.search(r"[&%]\s*\(?\s*(?:0x[0-9A-Fa-f]+|\d+|[A-Z][A-Z0-9_]*)", index)
                    or re.fullmatch(r"\w+", index.strip()) and re.search(rf"\bfor\s*\([^;]*;\s*{index.strip()}\s*<", rest)):
                continue
            out.append(m[1])
            break
    return out


# A name that says which register held the value, or that nobody used it, and not what the value is.
REGISTER_NAME = re.compile(
    r"\b(?!Rec_|REG)(?:\w*leftovers?\w*|kept_?\w+|carried\w*|\w*scratch\w*|callee_\w+|caller_\w+|held_\w+|incoming_(?!difficulty|collision)\w+"
    r"|saved_r\w*|saved_regs|\w*pass_?through\w*|pass_[a-i]|pass_(?:value|address|extra\w*|or_after)|unused_?\w*|entry_r\d+\w*|r\d+|arg_?\d+"
    r"|handler_(?:arg|value)\w*|inherited\w*|ambient\w*|\w+_r\d+)\b", re.I)


def register_names(code: str, old: str) -> list[str]:
    """The REGISTER_NAMEs in the typed functions of CODE (not its adapters and call_ wrappers) that OLD has not."""
    had = set(re.findall(r"\w+", old))
    fields = set(re.findall(r"\w+", (ROOT / "cport/include/bn6f_structs.h").read_text()))
    code = re.sub(r"(?:->|\.)\s*(\w+)", lambda m: " " if m[1] in fields else m[0], code)      # `vars->ScratchWords` names a shared field
    code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", code, flags=re.S)       # a comment above an adapter hid that it is one
    bodies = [m[0] for m in re.finditer(r"^(?![#}\s])(\S[^;{}]*?)\{.*?^\}[^\n]*$", code, re.M | re.S)
              if not re.match(r"\s*(?:static\s+)?(?:inline\s+)?Next\b", m[1]) and not re.search(r"\bcall_\w+\(", m[1])]
    return sorted({m[0] for b in bodies for m in REGISTER_NAME.finditer(b)} - had)


def call_arguments(text: str, fn: str) -> list[list[str]]:
    """The arguments of every call of FN in TEXT."""
    out = []
    for m in re.finditer(rf"\b{fn}\(", text):
        args, depth, start = [], 1, m.end()
        for i in range(m.end(), len(text)):
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            if depth == 0 or depth == 1 and text[i] == ",":
                args.append(text[start:i].strip())
                start = i + 1
            if depth == 0:
                break
        out.append(args)
    return out


def null_for_a_register(code: str) -> list[str]:
    """Where a function passes NULL to one of this part that the adapter gives a real pointer: a value the C made up. The test enters through the
    adapter, so only a route sees it (battle_runBossAttackPhase, 2027-01-01: 2 of 140 routes)."""
    bodies = functions(code)
    adapters = [b for _, b in bodies if re.search(r"(?m)^Next\s", b.strip())]
    return [f"{fn} passes NULL as argument {i + 1} of {callee}, the adapter passes {real[i]}: take the value as a parameter or read it from a struct"
            for fn, body in bodies if body not in adapters for callee, _ in bodies if callee != fn
            for args in call_arguments(body, callee) for i, a in enumerate(args) if a == "NULL"
            for adapter in adapters for real in call_arguments(adapter, callee) if i < len(real) and "G(" in real[i]]


def tricks(code: str, old: str) -> list[str]:
    """Ways around the idiomatic rule that north_star's criteria do not name: what CODE has and OLD (the part before) has not."""
    import lint
    new, was = lint.strip(code)[0], lint.strip(old)[0]
    out = []
    if bios_calls(new) < bios_calls(was):
        out.append("a BIOS call is gone: the port calls the real BIOS (docs/PROCESS.md), so its routine is not written out in C")
    for table in loose_tables(new):
        if table not in {m[1] for m in CONST_TABLE.finditer(was)}:
            out.append(f"{table}: a copy of a ROM table whose index has no limit here; the original can read past its end, so use the game's own table")
    before = {n for n, _ in functions(was)} | set(re.findall(r"\b(call_\w+)\s*\(", was))
    returns = {m[2]: m[1] for m in re.finditer(r"^(?:static |inline |const )*(\w+ \**)\s*(\w+)\(", new, re.M)}
    for fn, body in functions(new):
        if fn.startswith("call_"):
            old_body = next((b for n, b in functions(was) if n == fn), "")
            if fn not in before:
                out.append(f"{fn}: a new function named call_ is not judged as typed code; name it for what it does")
            elif len(re.findall(r"\b(?:LDS?|ST)\d+\(|\bG\(|\*\)", body)) > len(re.findall(r"\b(?:LDS?|ST)\d+\(|\bG\(|\*\)", old_body)):
                out.append(f"{fn}: the wrapper gained a memory access or a pointer cast")
            continue
        if fn.isupper() or re.search(rf"^Next\s+{fn}\b", body.strip()):
            continue
        numbers = set(re.findall(rf"\b{NUMBER_TYPES}\s+(\w+)\s*[=;,)]", body))
        for m in re.finditer(r"\((?:const |volatile |struct )*\w+ \*+\)\s*(\(\s*(?:uintptr_t|u32)\s*\)|&?\(*\s*([A-Za-z_]\w*)\b(\()?|0[xX]?\w*)", body):
            word, call = m[2], m[3]
            number = m[1][0] == "0" and m[1] != "0" or m[1].lstrip("( ").startswith(("uintptr_t", "u32")) or word and (
                word in numbers and not m[1].startswith("&") or word.startswith("A_") or re.fullmatch(r"LDS?\d+|G", word) is not None
                or call and re.match(rf"{NUMBER_TYPES}\s*$", returns.get(word, "")) is not None)
            if number and squash(m[0]) not in squash(was):
                out.append(f"{fn}: `{squash(body[m.start():m.end() + 20])}` makes a pointer of a number")
    for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+(\w+)(\([^)]*\))?[ \t]*((?:[^\n]*\\\n)*[^\n]*)", new, re.M):
        if (m[2] or re.search(r"\b(?:LDS?|ST)\d+\b|\bG\(|\*\)|->", m[3])) and squash(m[0]) not in squash(was):
            out.append(f"#define {m[1]}: a macro that holds code hides it from the check; write it in the function")
    for m in re.finditer(r"\?\s*([^?:;{}]+?)\s*:\s*\1\s*[;,)]", new):       # 2026-12-28: a NULL made to look like the AI data; four routes differed
        if squash(m[0]) not in squash(was):
            out.append(f"`{squash(m[0])}`: both sides of the choice are the same, so a value is missing here; pass the real one")
    out += [n for n in null_for_a_register(new) if n not in null_for_a_register(was)]
    if code.count("register form:") > old.count("register form:"):
        out.append("a new `register form` note: this rewrite may not add one")
    if names := register_names(new, was):
        out.append(f"{', '.join(names)}: names of a register's role; name each value for what it holds in the game (its struct field, the "
                   "callee's parameter or result it is), and drop a parameter or field that no contract output and no callee needs")
    if re.search(r"\bunion\b", new) and not re.search(r"\bunion\b", was) and re.search(r"\bunion\b[^{]*\{[^}]*\*[^}]*\}", new):
        out.append("a union of a pointer and a number is a cast; give the field its type")
    if re.search(r"\bunion\b", new):
        results = {m[1] for m in re.finditer(r"^(?:static |inline |const |struct )*(\w+)\s+\w+\([^;{}]*\)\s*[;{]", new, re.M)} - {"u32", "s32", "u16", "s16", "u8", "s8", "bool", "void", "Next"}
        for m in re.finditer(r"\bunion\b[^{;]*\{", new):
            depth, end = 1, m.end()
            while depth and end < len(new):
                depth += {"{": 1, "}": -1}.get(new[end], 0)
                end += 1
            inside = new[m.end():end]
            if (view := results & set(re.findall(r"^\s*(?:struct )?(\w+)\s+\w+;", inside, re.M))) and squash(inside) not in squash(was):
                out.append(f"a union over {', '.join(sorted(view))}, a function's result, only renames its members: use the members the type has")
    said = r"(?i)\brandom[- ]input|\btrials?\b|\bidiomatic\b|\bsnapshots?\b|\bcaptured call|\bthis rewrite\b|\bthe checker\b|unresolved|test (?:failure|report)\b"
    for m in re.finditer(said, code):
        if m[0].lower() not in old.lower():
            out.append(f"a comment speaks of the test or this task (`{m[0]}`): comments describe the function only")
    for m in re.finditer(r"\bvoid \*+(\w+)\s*=", new):
        if squash(m[0]) not in squash(was):
            out.append(f"`{squash(m[0])}`: a void * local hides which struct it is; use the pointer's own type")
    return list(dict.fromkeys(out))


TYPE_BYTES = {"u8": 1, "s8": 1, "bool": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4}


@functools.lru_cache(None)
def header_members(struct: str) -> dict[tuple[int, int], str]:
    """(offset, width) -> the member's name, of a header struct: only members whose name says what they hold."""
    out: dict[tuple[int, int], str] = {}
    for line in cc.struct_header()[0].get(struct) or ():
        m = re.match(r"\s*(?:const |struct )*(\w+) (\**)(\w+)((?:\[[^\]]*\])*);\s*/\* (0x[0-9A-Fa-f]+)", line)
        if m and not re.match(r"(?i)unk_?[0-9a-f]|pad", m[3]) and (m[2] or m[1] in TYPE_BYTES):
            out.setdefault((int(m[5], 16), 4 if m[2] else TYPE_BYTES[m[1]]), m[3])
    return out


def members(body: str) -> list[tuple[str, int]]:
    """(name, width) of the plain members of a struct body: no arrays."""
    return [(m[3], 4 if m[2] else TYPE_BYTES.get(m[1], 4)) for m in re.finditer(r"\b(\w+) (\**)(?:const )?(\w+);", body)]


def local_layouts(code: str, old: str) -> dict[str, dict[str, tuple[int, int]]]:
    """The struct and union types CODE declares and OLD does not: member -> (offset, width). The compiler lays them out."""
    out: dict[str, dict[str, tuple[int, int]]] = {}
    names = lambda t: set(re.findall(r"^\} (\w+);", t, re.M)) | set(re.findall(r"^typedef (?:struct|union)[^\n]*\} (\w+);", t, re.M))  # noqa: E731
    fresh = [n for n in re.findall(r"\bG\((\w+)\s*,|\((?:const )?(\w+) \*+\)", code) for n in n if n and n in names(code) - names(old)]
    for t in dict.fromkeys(fresh):
        m = re.search(rf"typedef (?:struct|union)[^;{{]*\{{((?:(?!^typedef|^\}}).)*?)\}} {t};", code, re.S | re.M)
        if not m:
            continue
        flat = re.sub(r"\b(?:struct|union)\s*\w*\s*\{[^{}]*\}\s*(\w+);", "", m[1])
        out[t] = {f: (-1, w) for f, w in members(flat)}
        for inner in re.finditer(r"\b(?:struct|union)\s*\w*\s*\{([^{}]*)\}\s*(\w+);", m[1]):
            out[t] |= {f"{inner[2]}.{f}": (-1, w) for f, w in members(inner[1])}
    if not any(out.values()):
        return {}
    decls = "\n".join(m[0] for m in re.finditer(r"^#[ \t]*define \w+[ \t][^\n]*(?:\\\n[^\n]*)*|^enum[^;]*?\};|^typedef enum[^;]*;|^typedef (?:struct|union)[^\n]*\} \w+;|^typedef (?:struct|union)\b.*?^\} \w+;", code, re.S | re.M))
    rows = [(t, f) for t, fs in out.items() for f in fs]
    r = laid_out(decls, rows)
    if r.returncode:                    # a member of a nested type is not one of the outer type
        gone = set(re.findall(r"error: .(\w+). has no member named .(\w+)", r.stderr))
        rows = [(t, f) for t, f in rows if (t, f) not in gone]
        out = {t: {f: v for f, v in fs.items() if (t, f) in rows} for t, fs in out.items()}
        r = laid_out(decls, rows)
    if r.returncode:
        raise RuntimeError("local_layouts: " + r.stderr[:300])
    values = []
    for m in re.finditer(r"^\s*\.(long|zero)\s+(\d+)", r.stdout[r.stdout.index("offsets_:"):], re.M):
        values += [int(m[2])] if m[1] == "long" else [0] * (int(m[2]) // 4)
    for (t, f), at in zip(rows, values, strict=False):
        out[t][f] = (at, out[t][f][1])
    return out


def laid_out(decls: str, rows: list[tuple[str, str]]) -> subprocess.CompletedProcess[str]:
    src = ('#include "recomp.h"\n' if (ROOT / "cport/include/recomp.h").exists() else "") + farm_includes() + decls + "\nconst unsigned offsets_[] = {" + ", ".join(
        f"(unsigned)__builtin_offsetof({t}, {f})" for t, f in rows) + "};\n"
    return subprocess.run(["gcc", "-m32", "-w", "-S", "-xc", "-", "-o", "-", f"-I{ROOT}/cport/include", f"-I{ROOT}/cport/host", "-DTARGET_FLAT"],
                          input=src, capture_output=True, text=True, timeout=60)


@functools.lru_cache(None)
def farm_includes() -> str:
    """The #include lines of a game file."""
    return "\n".join(re.findall(r"^#include .*$", (cc.GAME / "asm31.c").read_text(), re.M)) + "\n"


def overlays(name: str, code: str, old: str) -> list[tuple[str, str, str, str]]:
    """(local type, its member, header struct, that struct's member) where CODE declares a layout for memory that a header struct already names."""
    out = []
    toolkit = {m[2]: m[1] for line in cc.struct_header()[0].get("Toolkit") or () if (m := re.match(r"\s*(\w+) \*(\w+);", line))}
    entry = {m[2]: m[1] for m in re.finditer(r"\bG\((\w+), (R\d+)\)", old)}
    held = {f"R{m[1]}": re.findall(r"\b\w+ \((\w+)\)", m[2]) for m in re.finditer(r"^- r(\d+): (.*)$", captured(name) or "", re.M)}
    for t, fields in local_layouts(code, old).items():
        bases = {h for m in re.finditer(rf"\bG\({t}, (R\d+)\)", code) for h in [entry.get(m[1], ""), *held.get(m[1], [])]}
        bases |= {toolkit[m[1]] for m in re.finditer(rf"\((?:const )?{t} \*\)\s*\(?eToolkit\.(\w+)", code) if m[1] in toolkit}
        for m in re.finditer(rf"\((?:const )?{t} \*\)\s*(\w+)\b(?!\s*(?:->|\.|\[|\())", code):         # a cast of a typed parameter or local
            bases |= set(re.findall(rf"\b(\w+) \*{m[1]}\b", code)) - {t}
        for h in bases:
            known = header_members(h) if h else {}
            out += [(t, f, h, known[at]) for f, at in fields.items() if at in known]
    return out


def register_calls(name: str, code: str) -> list[str]:
    """What keeps CODE, as it would be installed, from direct calls (north_star's level 3), and prototypes that are not the callee's."""
    import lint
    import unwrap
    text = lint.strip(farm.finished(name, code))[0]
    out = [f"{m[2] or 'a code address'} is still called through GUEST_CALL" for m in ns.GUEST_CALLS.finditer(text)] + ns.guest_state_of(text)
    known = current_prototypes()
    for m in re.finditer(r"^((?:const |struct )*\w+ \*?(\w+)\([^;{}()]*\));", text, re.M):
        if m[2] in known and unwrap.sig_types(m[1]) != unwrap.sig_types(known[m[2]]):
            out.append(f"the prototype of {m[2]} is `{known[m[2]]};`")
    return list(dict.fromkeys(out))


TEST_SLOTS: Any = None             # a semaphore: more model calls than tests at a time


def check(name: str, code: str, old: str, task: str = "own") -> tuple[bool, str]:
    with TEST_SLOTS or contextlib.nullcontext():
        ok, report = cc.check(name, code)
    code, old = cformat.reading(code), cformat.reading(old)         # compared in one layout; the report above gives the lines of CODE
    bad = tricks(code, old) + register_calls(name, code)
    if not bad and (ok or report.startswith(cc.NOT_IDIOMATIC[:40])):
        bad = [f"{t}.{f}: the header struct {h} has this member as `{g}`; use {h} (a local layout is for memory no header struct names)"
               for t, f, h, g in overlays(name, code, old)]
    if bad and (ok or report.startswith(cc.NOT_IDIOMATIC[:40])):
        return False, cc.NOT_IDIOMATIC + "\n".join(f"- {b}" for b in bad) + ("" if ok else "\n" + report[len(cc.NOT_IDIOMATIC):])
    return ok, report


# ── with the callers ────────────────────────────────────────────────────────────────────────────────────────

def joint_record(name: str, code: str) -> dict[str, Any]:
    """The joint test of CODE, which passes alone, for its result: the callers tested, each with the text it had, and what breaks.
    `carried`: tools/carry_up.py can hand the caller the registers at `settle`."""
    callers, breaks, untested = joint_test.test(carry_tree(), name, code)
    rows = []
    for b in breaks:
        lost = uncarried(name, b.registers, code, b.caller) if b.registers else ["something else than a register differs"]
        rows.append({"caller": b.caller, "text": b.text(), "calls": b.calls, "report": b.report[:600], "carried": not lost, "why": "; ".join(lost)[:300]})
    return {"code": digest(code), "callers": caller_texts(callers), "breaks": rows, "untested": untested}


def caller_texts(callers: Iterable[str]) -> dict[str, str]:
    tree = carry_tree()
    return {c: hashlib.sha1(squash(tree.text[tree.owner.get(c, c)]).encode()).hexdigest() for c in callers}


BREAKS = "breaks a caller"          # an attempt's failure kind


def broken_callers(joint: dict[str, Any]) -> str:
    """For the repair round: the callers that differ and cannot get what they need from this rewrite, or nothing."""
    bad = [b for b in joint["breaks"] if not b["carried"]]
    if not bad:
        return ""
    return ("the function itself is right, but typed functions that call it directly now differ from the original. They do not see what the adapter "
            "writes, so the typed function has to return it (see the callers' section of the task):\n"
            + "\n".join(f"- {b['text']}: {b['why']}\n{b['report']}" for b in bad[:5]))


def not_joint(r: dict[str, Any]) -> str:
    """Why `install` does not take the result R for the callers' sake, or nothing."""
    joint, name = r.get("joint"), r["name"]
    code = rdir(name) / "code.c"
    if not joint or joint["code"] != digest(code.read_text()) or caller_texts(joint_test.reached(carry_tree(), name)) != joint["callers"] and not joint["untested"]:
        return "not tested with its callers as they are now (model_tasks.py joint)"
    if joint["untested"]:
        return "cannot be tested with its callers: " + joint["untested"][:200]
    return "breaks " + "; ".join(f"{b['text']} ({b['why']})" for b in joint["breaks"] if not b["carried"]) if broken_callers(joint) else ""


def joint_one(name: str) -> tuple[str, dict[str, Any]]:
    """The joint test of a stored result; one that failed only there passes when it breaks nothing now."""
    d, r = rdir(name), record(name)
    assert r is not None
    code = (d / "code.c").read_text()
    joint = joint_record(name, code)
    bad = bool(broken_callers(joint))
    attempts = r["attempts"]
    if attempts and (bad or attempts[-1].get("failure") == BREAKS):
        attempts[-1].update(passed=not bad, failure=BREAKS if bad else None)
    save(name, {**r, "passed": not bad, "joint": joint})
    return name, joint


def cmd_joint(a: argparse.Namespace) -> None:
    warm(test=True)
    names = [n for n in a.names or sorted(f.parent.name for f in STORE.glob("*/result.json")) if (r := record(n)) and not r["installed"]
             and (rdir(n) / "code.c").exists() and n in cc.typed_file_parts() and not stale(n)
             and (r["passed"] and (a.names or not_joint(r).startswith("not tested")) or r["attempts"] and r["attempts"][-1].get("failure") == BREAKS)]
    rows = []
    carry_tree()
    with pool(a.jobs) as ex:
        for n, joint in ex.map(joint_one, names):
            rows.append(joint)
            if joint["breaks"] or joint["untested"]:
                print(f"{n}: " + (f"not tested: {joint['untested'][:200]}" if joint["untested"] else "passes alone, breaks "
                      + "; ".join(b["text"] + (" (settle carries it)" if b["carried"] else "") for b in joint["breaks"][:6])), flush=True)
    print(f"{len(rows)} results with {sum(len(j['callers']) for j in rows)} callers: {sum(not j['breaks'] and not j['untested'] for j in rows)} break nothing, "
          f"{sum(bool(j['breaks']) and not broken_callers(j) for j in rows)} need `settle` to carry registers, {sum(bool(broken_callers(j)) for j in rows)} "
          f"break a caller, {sum(bool(j['untested']) for j in rows)} cannot be tested")


# ── running ─────────────────────────────────────────────────────────────────────────────────────────────────

TASKS = {"own": (pick_own, own_prompt), "call": (pick_call, call_prompt)}


def interface(name: str) -> dict[str, str]:
    """What a rewrite of NAME relies on outside its part: the register contract, the prototypes it calls, its exports, and the result
    types and prototypes of the callees it is offered."""
    import unwrap
    part = cc.typed_file_parts()[name][1].text
    lifted, _ = farm.find_lifted(name)
    protos = re.findall(r"^(?!static|typedef|#|/\*|\}| )[\w ]+?\**\s*\w+\([^;{}]*\);$", part, re.M)
    return {"contract": json.dumps(farm.contract_of(lifted), sort_keys=True), "prototypes": "\n".join(sorted(protos)),
            "exports": "\n".join(sorted(unwrap.exports_of(name).values())), "callees": "\n".join(callee_types(name, part))}


def callee_types(name: str, part: str) -> list[str]:
    protos = sorted(interfaces()[c].prototype for c in direct_callees(name) if c in interfaces())
    words = set(re.findall(r"\w+", part + " ".join(protos)))
    return protos + [squash(re.sub(r"/\*.*?\*/", "", d, flags=re.S)) for t, d in sorted(shared_result_types().items()) if t.split()[-1] in words]


RESUME: dict[str, Path] = {}      # part -> the last attempt of an earlier run to go on from (run --resume)


def convert(task: str, name: str, model: str, rounds: int = 2) -> dict[str, Any]:
    """Up to ROUNDS answers of MODEL for a part. With an attempt in RESUME: it is checked in today's tree first (a pass costs nothing: its
    callees may have been converted since), and the model goes on from it when all that is wrong is that it is not idiomatic."""
    d = rdir(name)
    d.mkdir(parents=True, exist_ok=True)
    old = cc.typed_file_parts()[name][1].text
    body = layout_body(old)
    first = TASKS[task][1](name)
    (d / "prompt.txt").write_text(first)
    (d / "old_part.c").write_text(old + "\n")
    (d / "deps.json").write_text(json.dumps(interface(name), indent=1) + "\n")
    attempts, code, report, ok = [], "", "", False
    joint: dict[str, Any] | None = None

    def tested(text: str) -> tuple[bool, str, str | None]:
        """(passed, report, kind of failure) of TEXT, alone and then with the functions that call it."""
        nonlocal joint
        joint = None
        fine, said = check(name, text, body, task)
        if not fine:
            return False, said, cc.failure_kind(said)
        (d / "code.c").write_text(text + "\n")
        with TEST_SLOTS or contextlib.nullcontext():
            joint = joint_record(name, text)
        broken = broken_callers(joint)
        return not broken, broken or said, BREAKS if broken else None

    if name in RESUME:
        code = RESUME[name].read_text().rstrip("\n")
        (d / "attempt0.c").write_text(code + "\n")
        ok, report, failure = tested(code)
        (d / "report0.txt").write_text(report + "\n")
        attempts.append({"model": "resume", "round": 0, "tokens": 0, "passed": ok, "failure": failure})
        if ok or failure not in ("not idiomatic", BREAKS) or model == "check":
            rounds = 0
    for number in range(1, rounds + 1):
        blocks = cc.repair_blocks(first, report, code) if code else [first]
        reply = backends.ask(model, system_prompt(task), blocks)
        got = farm.extract_code(reply.text)
        row = {"model": model, "round": number, **reply.usage, "tokens": cc.tokens(reply.usage)}
        if got is None:
            ok, report = False, "no ```c code block in the reply"
            failure = cc.failure_kind(report)
        else:
            code = got
            (d / f"attempt{number}.c").write_text(code + "\n")
            ok, report, failure = tested(code)
        (d / f"report{number}.txt").write_text(report + "\n")
        row.update(passed=ok, failure=failure)
        attempts.append(row)
        if ok:
            break
    r = {"name": name, "task": task, "group": group(name), "passed": ok, "installed": False, "attempts": attempts, "size": len(old),
         "failures": ns.part_failures(name), "tokens": sum(a["tokens"] for a in attempts), "time": time.strftime("%Y-%m-%d %H:%M"),
         "old": digest(old), "has_callers": has_callers(name)}
    if joint is not None:
        r["joint"] = joint
    save(name, r)
    return r


def session(model: str = "sonnet") -> float:
    """Percent used of the 5-hour window of MODEL's subscription; 100 when its week is over its pace (models.period_budget)."""
    out = subprocess.run([sys.executable, str(ROOT / "tools/models.py"), "usage"], capture_output=True, text=True, timeout=90).stdout
    if model.startswith("codex"):
        m = re.search(r"^codex: 5-hour ([\d.]+)%, weekly ([\d.]+)% \(resets (\d+-\d+-\d+ \d+:\d+)", out, re.M)
        # at 0% the week has not begun: its reset stays seven days away until the first call
        if m and float(m[2]) > 0 and float(m[2]) >= backends.period_budget(time.mktime(time.strptime(m[3], "%Y-%m-%d %H:%M")), 7):
            return 100.0
    else:
        m = re.search(r"session (\d+)%", out)
        # the reset's year is printed only when it is not this year ("Jan 5, 2027, 2am")
        w = re.search(r"week (\d+)% \((\w+ \d+)(?:, \d{4})?, (\d+)(?::(\d+))?([ap]m)", out)
        if not w and not re.search(r"week 0% \(\)", out):      # 0% has no reset yet; anything else unread would skip the pacing
            raise SystemExit(f"cannot read the weekly meter: {out[-300:]}")
        if w:
            now = time.time()
            at = f"{w[2]} {w[3]}:{w[4] or '00'} {w[5]}"
            resets = [time.mktime(time.strptime(f"{year} {at}", "%Y %b %d %I:%M %p"))
                      for year in (time.localtime(now).tm_year, time.localtime(now).tm_year + 1)]
            if float(w[1]) >= backends.period_budget(next((r for r in resets if r > now), resets[1]), 7):
                return 100.0
    if not m:
        raise SystemExit(f"cannot read the meter: {out[-300:]}")
    return float(m[1])


def warm(test: bool = False) -> None:
    """Fill the caches the worker processes inherit; TEST: run one part's test, which loads the whole-tree analyses."""
    cc.IDIOMATIC = True
    cc.index_sources()
    farm._units()
    ns.typed_parts()
    import unwrap
    if not hasattr(unwrap.parts_by_file, "cache_info"):       # the tree does not change during a run
        unwrap.parts_by_file = functools.lru_cache(None)(unwrap.parts_by_file)
        cc.typed_file_parts = functools.lru_cache(None)(cc.typed_file_parts)
        unwrap.exports_of = exports_of
    if test:
        interfaces()
        name = next(iter(testable()))
        cc.check(name, layout_body(cc.typed_file_parts()[name][1].text))


def layout_body(text: str) -> str:
    return text.split("\n", 1)[1] if text.startswith("/* ──") else text


def pool(jobs: int) -> futures.ProcessPoolExecutor:
    """Forked workers: the tests spend their time in Python, which threads would run one at a time."""
    import multiprocessing as mp
    return futures.ProcessPoolExecutor(jobs, mp_context=mp.get_context("fork"))


def in_batch() -> set[str]:
    """The parts the main checkout's batch loop is converting now (tools/wf/claude_batch.py, its `pending` entry)."""
    f = STORE.resolve().parent / "_batch" / "state.json"
    pending = (json.loads(f.read_text()).get("pending") or {}) if f.exists() else {}
    return {n for k in ("convert_retype", "convert_new", "convert_idiomatic") for n in pending.get(k) or ()}


def prepare(names: Iterable[str]) -> None:
    """The layout of the texts that not_offered() compares, in one go."""
    cformat.prepare([cc.typed_file_parts()[n][1].text for n in names if n in cc.typed_file_parts()]
                    + [f.read_text() for n in names if (f := rdir(n) / "old_part.c").exists()])


def open_parts(task: str, which: str = "") -> list[str]:
    """The parts `run` offers, best first: `held` lists the others with not_offered()'s reasons."""
    names, busy = TASKS[task][0](), in_batch()
    prepare(names)
    return [n for n in names if not not_offered(n, busy)[0] and (not which or re.fullmatch(which, group(n)))]


def without_held(names: list[str]) -> list[str]:
    """NAMES, given by hand or by --resume, without those that no rewrite of their part can finish; each of these is printed."""
    held = {n: w for n in names if (w := outside(n))[0]}
    for n, (why, causes) in held.items():
        print(f"held back {n}: {why}" + (f": {', '.join(causes)}" if causes else ""))
    return [n for n in names if n not in held]


def cmd_run(a: argparse.Namespace) -> None:
    warm(test=True)
    if a.resume:
        RESUME.update((n, Path(f)) for n, f in (x.split("\t") for x in Path(a.resume).read_text().splitlines()))
    todo = a.names or list(RESUME) or open_parts(a.task, a.group)
    if a.sample:
        import random
        random.Random(a.sample).shuffle(todo)
    if not a.held and (a.names or a.resume):
        todo = without_held(todo)
    if a.limit:
        todo = todo[:a.limit]
    if why := refusal(todo):
        raise SystemExit(f"not started, no tokens used: {why}")
    limits = run_guard.Limits(first=a.first, tokens=a.pass_cost, strikes=a.strikes)
    carry_tree()                            # the workers inherit it
    print(f"{len(todo)} parts, model {a.model}, results in {STORE}", flush=True)
    global TEST_SLOTS
    TEST_SLOTS = multiprocessing.get_context("fork").Semaphore(a.tests)
    done: list[dict[str, Any]] = []
    sent, stopped = 0, ""
    jobs: dict[Any, str] = {}
    with pool(a.jobs) as ex:
        while jobs or (sent < len(todo) and not stopped):
            while len(jobs) < a.jobs and sent < len(todo) and not stopped:
                if sent % (8 if a.model.startswith("codex") else 40) == 0:   # the meter is read before each run of 40 (Codex: 8 are about 1% of its week)
                    while True:
                        used = 0.0 if a.model == "check" else session(a.model)
                        if (STORE / "stop").exists():     # a new limit while a run goes on
                            a.stop = float((STORE / "stop").read_text())
                        if used < a.stop or not a.wait:
                            break
                        print(f"{time.strftime('%H:%M')} waiting: the window is at {used:.0f}% (limit {a.stop:.0f}%)", flush=True)
                        time.sleep(180)
                    n = sum(r["passed"] for r in done)
                    print(f"{time.strftime('%H:%M')} window {used:.0f}%: passed {n} of {len(done)}, "
                          f"{sum(r['tokens'] for r in done) / max(n, 1) / 1e3:.1f}k tokens per pass", flush=True)
                    if used >= a.stop:
                        stopped = f"the 5-hour window is at {used:.0f}% (limit {a.stop}%), {len(todo) - sent} parts left"
                        print(f"stopped: {stopped}", flush=True)
                        break
                jobs[ex.submit(convert, a.task, todo[sent], a.model)] = todo[sent]
                sent += 1
            for job in futures.wait(jobs, return_when=futures.FIRST_COMPLETED).done if jobs else ():
                name = jobs.pop(job)
                try:
                    r = job.result()
                except Exception as e:      # noqa: BLE001  (a failed call leaves the part open)
                    print(f"{name}: ERROR {str(e)[:200]}", flush=True)
                    continue
                done.append(r)
                print(run_guard.line_of(r, r["group"]), flush=True)
                if not stopped and (why := run_guard.stop_reason(map(run_guard.row_of, done), limits)):
                    stopped = f"{why}; {len(todo) - sent} parts left"         # for good: those that are out come back, no new one goes
                    print(f"stopped: {stopped}", flush=True)
    print(f"{time.strftime('%H:%M')} end\n" + "\n".join(run_guard.report([run_guard.row_of(r) for r in done], stopped)), flush=True)


def cmd_report(a: argparse.Namespace) -> None:
    """Rows from before the runner recorded it get their callers from the tree as it is now."""
    import carry_up
    path = Path(a.source)
    rows = run_guard.rows_of(path)
    if any(r.callers is None for r in rows):
        tree = carry_up.Tree(cc.GAME, {})
        rows = [dataclasses.replace(r, callers=bool(carry_up.typed_callers(tree, r.name))) if r.callers is None and r.name in tree.text else r for r in rows]
    print("\n".join(run_guard.report(rows, "" if path.is_dir() else run_guard.stopped_in(path.read_text(errors="replace")))))


PROTOTYPE = re.compile(r"^(?!static |typedef |return )((?:const |struct )*\w+ \*?(\w+)\([^;{}()]*\));", re.M)
DEFINITION = re.compile(r"^(static )?(?:inline )?((?:const |struct )*\w+ \*?(\w+)\([^;{}()]*\)) \{", re.M)


def clashes(codes: dict[str, str], before: dict[str, str]) -> dict[str, str]:
    """The results of CODES to hold back because another one of them changes a function's signature: the caller, whose prototype `recheck` brings
    up to date once the other is in the tree; or the rewrite that made a function static, or renamed one of BEFORE (the parts now in the tree),
    that another calls."""
    import lint
    import unwrap
    text = {n: lint.strip(c)[0] for n, c in codes.items()}
    defined = {m[3]: (n, m[1], m[2]) for n, t in text.items() for m in DEFINITION.finditer(t) if not m[3].startswith("call_") and not m[2].startswith("Next ")}
    lost = {m[3]: n for n, t in before.items() if n in codes for m in DEFINITION.finditer(t) if not m[1] and not m[2].startswith("Next ")
            and m[3] not in defined}
    out: dict[str, str] = {}
    for n, t in text.items():
        for m in PROTOTYPE.finditer(t):
            if lost.get(m[2], n) != n:
                out[lost[m[2]]] = f"it no longer defines {m[2]}, which {n} calls"
            owner, static, now = defined.get(m[2], (n, None, ""))
            if owner == n:
                continue
            if static:
                out[owner] = f"it makes {m[2]} static, which {n} calls"
            elif unwrap.sig_types(m[1]) != unwrap.sig_types(now):
                out[n] = f"{owner} changes the signature of {m[2]}: recheck this one after the install"
    return out


def unlike_file(codes: dict[str, str], files: dict[str, str]) -> dict[str, str]:
    """The results of CODES whose prototype of a function is not the one the other parts of their file have: the file would not compile. FILES is
    result -> the text of its file without the part it replaces."""
    import unwrap
    known: dict[str, dict[str, str]] = {}
    out = {}
    for n, code in codes.items():
        text = files[n]
        if text not in known:
            known[text] = {m[2]: m[1] for m in PROTOTYPE.finditer(text)} | {m[3]: m[2] for m in DEFINITION.finditer(text) if not m[1]}
        for m in PROTOTYPE.finditer(code):
            there = known[text].get(m[2])
            if there and unwrap.sig_types(m[1]) != unwrap.sig_types(there):
                out[n] = f"its file has `{' '.join(there.split())};`"
    return out


@functools.lru_cache(None)
def defined_functions() -> set[str]:
    """The functions of cport/src/game that other files can call."""
    head = re.compile(r"^(?!static|typedef)(?:const |struct )?\w+ \*?(\w+)\([^;{}]*\) \{", re.M)
    return {m[1] for f in sorted((ROOT / "cport/src/game").glob("*.c")) for m in head.finditer(f.read_text())}


def current_prototypes() -> dict[str, str]:
    """What each typed callee is declared as. A static function's name for the export can belong to another function already
    (object_crackPanel's crack_panel, crack_panel_object_crackPanel): that function keeps its own prototype."""
    return {c.new_name or c.typed: c.prototype for c in interfaces().values() if not (c.new_name and c.new_name in defined_functions())}


def with_prototypes(name: str, code: str) -> str:
    """CODE with the prototypes its callees have in the tree now."""
    import unwrap
    known = current_prototypes()
    return PROTOTYPE.sub(lambda m: known[m[2]] + ";" if m[2] in known and unwrap.sig_types(m[1]) != unwrap.sig_types(known[m[2]]) else m[0], code)


def recheck_one(name: str) -> tuple[str, bool, str]:
    """The stored code of a part that changed since, tested on the tree as it is now. When it passes, the result belongs to this tree."""
    d, r = rdir(name), record(name)
    assert r is not None
    old = cc.typed_file_parts()[name][1].text
    try:
        code = with_prototypes(name, cformat.reading((d / "code.c").read_text()))
        ok, report = check(name, code, layout_body(old), r["task"])
    except Exception as e:      # a stored text from another tree (a header member it knew by another name) fails alone, not the run
        return name, False, f"{type(e).__name__}: {str(e)[:300]}"
    if ok:
        (d / "code.c").write_text(code)
        (d / "old_part.c").write_text(old + "\n")
        (d / "deps.json").write_text(json.dumps(interface(name), indent=1) + "\n")
        save(name, {**r, "old": digest(old), "rechecked": time.strftime("%Y-%m-%d %H:%M")})
        if broken := broken_callers(joint_one(name)[1]):
            return name, False, broken
    return name, ok, report


def crashed_one(name: str) -> tuple[str, int]:
    """The attempt of a failed result that passes now (0: none), the last one first."""
    d, r = rdir(name), record(name)
    assert r is not None
    old = cc.typed_file_parts()[name][1].text
    for k in range(len(r["attempts"]), 0, -1):
        f = d / f"attempt{k}.c"
        if f.exists() and check(name, f.read_text(), layout_body(old), r["task"])[0]:
            (d / "code.c").write_text(f.read_text())
            (d / "old_part.c").write_text(old + "\n")
            (d / "deps.json").write_text(json.dumps(interface(name), indent=1) + "\n")
            r.pop("coverage", None)
            save(name, {**r, "passed": True, "old": digest(old), "rechecked": time.strftime("%Y-%m-%d %H:%M"), "winner": k})
            return name, k
    return name, 0


def cmd_retest(a: argparse.Namespace) -> None:
    """The stored attempts that failed the behaviour test, tested again without a model: after a repair of the test program."""
    warm(test=True)
    names = [n for n in a.names or sorted(f.parent.name for f in STORE.glob("*/result.json")) if (r := record(n)) and not r["passed"]
             and n in cc.typed_file_parts() and any(x.get("failure") == "behaviour" for x in r["attempts"])]
    with pool(a.jobs) as ex:
        good = [f"{n} (attempt {k})" for n, k in ex.map(crashed_one, names) if k]
    print(f"{len(good)} of {len(names)} pass now: " + ", ".join(good))


def cmd_recheck(a: argparse.Namespace) -> None:
    warm(test=True)
    names = [n for n in a.names or sorted(f.parent.name for f in STORE.glob("*/result.json")) if (r := record(n)) and r["passed"] and not r["installed"]
             and n in cc.typed_file_parts() and stale(n)]
    good = 0
    with pool(a.jobs) as ex:
        for n, ok, report in ex.map(recheck_one, names):
            good += ok
            if not ok:
                r = record(n)
                assert r is not None
                if not r["attempts"] or r["attempts"][-1].get("failure") != BREAKS:       # that one stays for `joint`
                    save(n, {**r, "passed": False, "old": "", "why": "does not fit the changed tree"})      # open for a new run
                print(f"{n}: {squash(report)[:250]}")
    print(f"{good} of {len(names)} stale results pass on this tree")


# ── what the calls reach ────────────────────────────────────────────────────────────────────────────────────

FILL_TRIES = int(os.environ.get("FILL_TRIES", "2"))                     # tools/synth_calls.py fill with other random seeds, for a branch no call takes


def fill_record(name: str) -> dict[str, Any] | None:
    """The last record of synth_calls.fill for the unit NAME: how many blocks and branch outcomes its calls reach, and which they miss."""
    import synth_calls
    out = None
    for line in (synth_calls.FILL / "results.jsonl").open():
        if line.startswith(f'{{"name": "{name}"'):
            out = json.loads(line)
    return out


def refill(name: str) -> dict[str, Any] | None:
    """More tries for the branches of NAME that no call takes: a better set of calls replaces the stored one (the old calls stay in it)."""
    import shutil
    import tempfile

    import synth_calls
    if (was := fill_record(name)) is None:
        synth_calls.filled(name)
        was = fill_record(name)
    t = synth_calls._all_targets().get(name)
    if was is None or t is None or was["covered"] >= was["blocks"]:
        return was
    work = Path(tempfile.mkdtemp(prefix="refill-", dir=STORE))
    try:
        snaps = work / "snaps" / name
        snaps.mkdir(parents=True)
        own = synth_calls.SNAPSHOTS / name                 # an entry that only tools/branch_calls.py has calls for has no folder there
        for f in sorted(own.iterdir()) if own.is_dir() else ():
            (snaps / f.name).symlink_to(f)
        old = synth_calls.FILL / "calls" / name
        for k, f in enumerate(sorted(old.glob("snap_fill_*.bin")) if old.is_dir() else ()):
            (snaps / f"snap_synth_9{k}.bin").symlink_to(f)
        funcs = work / "funcs.txt"
        funcs.write_text("0\n")
        best = was
        for n in range(FILL_TRIES):
            real, seed = synth_calls.random.Random, f"{name} {n}"
            synth_calls.random.Random = lambda _name, seed=seed: real(seed)     # type: ignore[assignment,misc]
            try:
                r = synth_calls.fill_one(name, t, str(work / "snaps"), str(work / "out"), str(funcs), 4 * synth_calls.FILL_ROUNDS)
            finally:
                synth_calls.random.Random = real                                # type: ignore[misc]
            if not r.get("why") and r["blocks"] - r["covered"] < best["blocks"] - best["covered"]:      # more reached, or proved unreachable
                best = {**r, "tries": n + 1}
                synth_calls.store_calls(old, sorted((work / "out" / "calls" / name).glob("snap_fill_*.bin")))
                with (synth_calls.FILL / "results.jsonl").open("a") as log:
                    log.write(json.dumps(best) + "\n")
            if best["covered"] >= best["blocks"]:
                break
        return best
    finally:
        shutil.rmtree(work, ignore_errors=True)


def machine_code(name: str, code: str) -> str:
    """The adapters of CODE compiled (-O2, everything of the part inlined), without labels: equal text is equal behaviour on every path."""
    code = cformat.reading(code)
    src = farm_includes() + re.sub(r"^((?:const |struct )?\w+ \*?\w+\([^;{}()]*\) \{)", r"static inline \1", re.sub(r"^static inline ", "static ", farm.finished(name, code), flags=re.M), flags=re.M)
    r = subprocess.run(["gcc", "-m32", "-w", "-O2", "-S", "-xc", "-", "-o", "-", "-fno-asynchronous-unwind-tables", "-fno-strict-aliasing", "-DTARGET_FLAT", "-DDIFFTEST",
                        f"-I{ROOT}/cport/include", f"-I{ROOT}/cport/host"], input=src.replace("static inline Next", "Next"), capture_output=True, text=True, timeout=120)
    if r.returncode:
        return "error " + r.stderr[:200]
    keep = [line for line in r.stdout.splitlines() if not re.match(r"\s*\.(?:file|ident|section|p2align|type|size|globl|text)", line)]
    labels: dict[str, str] = {}
    return re.sub(r"\.L\w+", lambda m: labels.setdefault(m[0], f".L{len(labels)}"), "\n".join(keep))


def shared_blocks(missing: dict[str, list[str]], rows: dict[str, dict[str, Any] | None]) -> dict[str, list[str]]:
    """MISSING without what the calls of another entry of the same unit reach: the entries share that code. An entry whose own calls never
    get to the shared code, at the label of another entry, keeps its list."""
    import synth_calls
    targets = synth_calls._all_targets()
    name = lambda g: hex(g) if isinstance(g, int) else f"{g[0]} {g[1]:#x}"      # noqa: E731  as fill_one() writes them
    full = {n: len(row["missing"]) == row["blocks"] - row["covered"] for n, row in rows.items() if row and not row.get("why") and n in targets}
    reached = {n: {name(g) for g in synth_calls.goals(targets[n])} - set(rows[n]["missing"]) for n, whole in full.items() if whole}      # type: ignore[index]
    out = {}
    for n, left in missing.items():
        labels = {hex(targets[e]["addr"]) for e in rows if e != n and e in targets}
        if full.get(n) and not labels & set(left):
            left = [g for g in left if not any(g in r for e, r in reached.items() if e != n)]
        if left:
            out[n] = left
    return out


@functools.cache
def unreachable_places() -> frozenset[str]:
    """What tools/branch_unreachable.tsv proves that no call takes; an address belongs to one function."""
    rows = (x.split("\t") for x in (ROOT / "tools/branch_unreachable.tsv").read_text().splitlines() if x and not x.startswith("#"))
    return frozenset(where for _, places, proof in rows if proof.strip() for where in places.split("; "))


def coverage_one(name: str) -> tuple[str, dict[str, Any]]:
    """Does a call take every branch of NAME (of the original's code)? If one is left: is the compiled code the same as before the rewrite?"""
    d, r = rdir(name), record(name)
    assert r is not None
    entries = re.findall(r"^Next (\w+)\(void\)", (d / "code.c").read_text(), re.M)
    rows = {n: refill(n) for n in entries}
    missing = {n: row["missing"] if row and not row.get("why") else [(row or {}).get("why", "no record")]
               for n, row in rows.items() if not row or row.get("why") or row["covered"] < row["blocks"]}
    missing = {n: left for n, m in shared_blocks(missing, rows).items() if (left := [x for x in m if x not in unreachable_places()])}
    out: dict[str, Any] = {"goals": sum((row or {}).get("blocks", 0) for row in rows.values()), "covered": sum((row or {}).get("covered", 0) for row in rows.values()),
                           "missing": missing, "code": digest((d / "code.c").read_text())}
    if missing:
        new, old = machine_code(name, (d / "code.c").read_text()), machine_code(name, layout_body((d / "old_part.c").read_text()))
        out["same_code"] = new == old and not new.startswith("error")
    if any((row or {}).get("tries") for row in rows.values()):           # new calls since the rewrite was tested
        ok, report = check(name, (d / "code.c").read_text(), layout_body((d / "old_part.c").read_text()), r["task"])
        if not ok:
            save(name, {**r, "passed": False, "old": "", "why": "fails on calls made for its untaken branches: " + squash(report)[:300]})
            return name, out | {"failed": True}
    save(name, {**r, "coverage": out})
    return name, out


def waits(r: dict[str, Any]) -> str:
    """Why the result R waits: a branch no call takes, in code that the rewrite changed."""
    c = r.get("coverage")
    code = rdir(r["name"]) / "code.c"
    if c is None or digest_of(c["code"], code) != digest(code.read_text()):
        return "its branch coverage is not measured (model_tasks.py coverage)"
    if c["missing"] and not c["same_code"]:
        return "no call takes " + "; ".join(f"{n}: {', '.join(m)}" for n, m in c["missing"].items())
    return ""


def cmd_coverage(a: argparse.Namespace) -> None:
    import synth_calls
    warm(test=True)
    synth_calls._all_targets()
    names = [n for n in a.names or sorted(f.parent.name for f in STORE.glob("*/result.json")) if (r := record(n)) and r["passed"] and not r["installed"]
             and n in cc.typed_file_parts() and (a.names or waits(r).startswith("its branch"))]
    rows = []
    with pool(a.jobs) as ex:
        for n, c in ex.map(coverage_one, names):
            rows.append(c)
            if c["missing"] or c.get("failed"):
                print(n, "FAILS on a new call" if c.get("failed") else "same code" if c["same_code"] else "WAITS", json.dumps(c["missing"])[:300], flush=True)
    print(f"{len(rows)} results, {sum(c['covered'] for c in rows)} of {sum(c['goals'] for c in rows)} blocks and branch outcomes reached; all reached "
          f"{sum(not c['missing'] for c in rows)}, some not but the same machine code as before {sum(bool(c['missing']) and c['same_code'] for c in rows if not c.get('failed'))}, "
          f"waiting {sum(bool(c['missing']) and not c['same_code'] for c in rows if not c.get('failed'))}, failed on a new call {sum(bool(c.get('failed')) for c in rows)}")


def cmd_stats(a: argparse.Namespace) -> None:
    rows = [json.loads(f.read_text()) for f in STORE.glob("*/result.json")]
    for key in ("task", "group"):
        by = defaultdict(list)
        for r in rows:
            if not a.task or r["task"] == a.task:
                by[r["task"] if key == "task" else f"{r['task']} {r['group']}"].append(r)
        for k, rs in sorted(by.items()):
            n, t = sum(r["passed"] for r in rs), sum(r["tokens"] for r in rs)
            print(f"{k:16} {n:4} of {len(rs):4} passed ({n / len(rs):4.0%}), {t / 1e6:6.2f}M tokens, {t / max(n, 1) / 1e3:5.1f}k per level; "
                  f"failures {dict(Counter(r['attempts'][-1]['failure'] for r in rs if not r['passed']))}")


def stale(name: str) -> str:
    """Why NAME's stored result no longer fits the tree, or nothing."""
    parts = cc.typed_file_parts()
    if name not in parts:
        return "no typed part of that name"
    if digest(parts[name][1].text) != digest((rdir(name) / "old_part.c").read_text()):
        return "the part changed since"
    was, now = json.loads((rdir(name) / "deps.json").read_text()), interface(name)
    gone = [k for k in now if squash(was.get(k, "")) != squash(now[k])]
    if gone:
        return f"its {', '.join(gone)} changed since"
    return "; ".join(x for x in register_calls(name, cformat.reading((rdir(name) / "code.c").read_text())) if x.startswith("the prototype"))


def cmd_exports(a: argparse.Namespace) -> None:
    """Let any part call the typed functions of the callees that task `call` offers: not static, unique names, result types in typed_calls.h."""
    import unwrap
    warm()
    cs = interfaces()
    offered = {c for n in ns.typed_parts() if n in testable() and dispatched(n) is not None for c in direct_callees(n)}
    handlers = {h for n in ns.typed_parts() if n in testable() for t in dispatched(n) or () for h in entries(t)}     # callable_handler() ones too
    passing = {c for n in ns.typed_parts() if n in testable() for c in ns.untyped_callees(n) if c != "(code address)" and callable_from(n, c)}
    used = {c for c in offered if (callable_callee(c) or c in handlers or c in passing) and c in cs and (cs[c].static or cs[c].types or cs[c].new_name)}
    left: dict[str, str] = {}
    known = set(re.findall(r"\b[A-Z][A-Z0-9_]+\b", "".join(p.read_text() for p in (ROOT / "cport/include").glob("*.h"))))
    for c in sorted(used):          # an array sized by a constant of its own file: the shared header does not know it
        if own := {w for t in re.findall(r"\[([^\]]*)\]", str(cs[c].types)) for w in re.findall(r"\b[A-Z][A-Z0-9_]{2,}\b", t)} - known:
            left[c] = f"its result type needs {', '.join(sorted(own))}"
            print(f"left out: {c}: {left[c]}")
            used.discard(c)
    while True:
        plain = [(cs[c].file, cs[c].typed) for c in used if cs[c].static and not cs[c].new_name]
        try:
            unwrap.export(used, cs, unwrap.parts_by_file(cc.GAME), layout.read_game(game_dir=str(cc.GAME)), {}, plain, cc.GAME)
            break
        except (SystemExit, Exception) as e:            # one callee whose type cannot move must not keep the others back
            c = re.match(r"(\w+): the definition of", str(e))
            if not c or c[1] not in used:
                raise
            left[c[1]] = str(e).split(": ", 1)[1]
            print(f"left out: {e}")
            used.discard(c[1])
    now = unwrap.callees(cc.GAME)
    for c in sorted(used):                  # what another export would not change either: `held` says so, or refusal() would name it for ever
        if c in now and (now[c].static or now[c].types or now[c].new_name):
            left[c] = f"{now[c].typed} is still not callable from other files after its export"
            print(f"left out: {c}: {left[c]}")
    if used:                                # the constants that only sized a moved type
        subprocess.run([sys.executable, str(ROOT / "tools/style_rules.py"), "apply", "unused"], check=True, stdout=subprocess.DEVNULL)
    LEFT_OUT.parent.mkdir(exist_ok=True)
    LEFT_OUT.write_text(json.dumps(left, indent=1) + "\n")
    print(f"{len(used)} callees exported, {sum(bool(cs[c].types) for c in used)} with a result type, {sum(bool(cs[c].new_name) for c in used)} renamed")


def place(names: list[str], home: dict[str, str], code: dict[str, str], files: dict[str, str]) -> tuple[dict[str, str], list[str], dict[str, str]]:
    """claude_convert.place_parts() for hundreds of parts: all of them in one layout plan, again without the parts its problems name. What is
    refused then goes through place_parts() alone. (files, placed, refused)"""
    split = {f: layout.parts_of(f, files[f]) for f in {home[n] for n in names}}
    defines = {f: [(p.owner, cc.defined_names(p.text)) for p in parts] for f, (_, parts) in split.items()}
    todo, refused = set(names), {}
    texts = {}
    for n in names:
        others = set().union(*(d for o, d in defines[home[n]] if o != n))
        texts[n] = f"/* ── {n} ── */\n{cc.kept_apart([(n, code[n])], others)[0][1]}"
    while todo:
        trial = dict(files)
        for f, (head, parts) in split.items():
            trial[f] = head + "\n\n".join(texts[p.owner] if p.owner in todo else p.text for p in parts) + "\n"
        plan = layout.plan(trial, base=files)
        if not plan.problems and not plan.files:
            files = trial
            break
        named = {n for x in plan.problems for n in todo if re.search(rf"\b{re.escape(n)}\b", x)}
        if not named:
            named = todo                                # no name to blame: one by one below
        for n in named:
            refused[n] = next((x for x in plan.problems if n in x), "the layout would move parts")[:300]
        todo -= named
    placed = sorted(todo)
    for n in list(refused):
        files, more, no = cc.place_parts([n], home, code, files)
        if n in more:
            placed.append(n)
            del refused[n]
    return files, placed, refused


def uncarried(name: str, regs: Iterable[str], code: str = "", caller: str = "") -> list[str]:
    """Why the callers of NAME (or CALLER alone) cannot get REGS (`r3`) from its rewrite CODE (the stored one): what tools/carry_up.py would
    say, before the install."""
    import carry_up
    code = cformat.reading(farm.finished(name, (code or (rdir(name) / "code.c").read_text()).rstrip()))
    tree = carry_tree().with_part(name, code)
    by_caller = carry_up.typed_callers(tree, name)
    called = by_caller.get(caller) or {c for cs in by_caller.values() for c in cs}
    out = []
    for f in sorted(called):
        for r in sorted(regs):
            try:
                if tree.effect(f, r.upper()) is None:
                    out.append(f"{f} {r}: the adapter does not write it")
            except carry_up.No as e:
                out.append(f"{f} {r}: {e}")
    return out


def cmd_install(a: argparse.Namespace) -> None:
    warm(test=True)
    names = a.names or sorted(f.parent.name for f in STORE.glob("*/result.json"))
    todo = []
    for n in names:
        r = record(n)
        if not r or not r["passed"] or r["installed"]:
            continue
        if why := stale(n) or waits(r) or not_joint(r):
            print(f"not installed {n}: {why}")
        else:
            todo.append(n)
    held = clashes({n: cformat.reading((rdir(n) / "code.c").read_text()) for n in todo}, {n: cc.typed_file_parts()[n][1].text for n in todo})
    now = cc.typed_file_parts()
    held |= unlike_file({n: cformat.reading((rdir(n) / "code.c").read_text()) for n in todo},
                        {n: "\n".join(p.text for k, (f, p) in now.items() if f == now[n][0] and k != n) for n in todo})
    for n, why in sorted(held.items()):
        print(f"not installed {n}: {why}")
    todo = [n for n in todo if n not in held]
    print(f"{len(todo)} results fit the tree")
    for n in todo:
        if needs := caller_needs(n):
            lost = uncarried(n, {r for rs in needs.values() for r in rs})
            print(f"{n}: {len(needs)} direct typed callers need {' '.join(sorted({r for rs in needs.values() for r in rs}))}"
                  + (f"; NOT in the rewrite: {'; '.join(lost)}" if lost else "; `settle` carries them up"))
    if a.dry:
        return
    parts = cc.typed_file_parts()
    home = {n: parts[n][0] for n in todo}
    files, placed, refused = place(todo, home, {n: cformat.reading(farm.finished(n, (rdir(n) / "code.c").read_text().rstrip())) for n in todo},
                                            layout.read_game(game_dir=str(cc.GAME)))
    for n, why in refused.items():
        print(f"not installed {n}: {why}")
    for f in {home[n] for n in placed}:
        cformat.write(cc.GAME / f, files[f])
    for n in placed:
        r = record(n)
        r["installed"] = True
        save(n, r)
    print(f"installed {len(placed)}")


def old_parts(files: dict[str, str], names: Iterable[str]) -> dict[str, str]:
    """The files of FILES that change, with the parts from before the rewrite back for NAMES."""
    gone, out = set(names), {}
    for file, text in files.items():
        head, parts = layout.parts_of(file, text)
        if any(p.owner in gone for p in parts):
            texts = [cformat.reading((rdir(p.owner) / "old_part.c").read_text()) if p.owner in gone else p.text for p in parts]
            out[file] = head + "\n\n".join(texts) + "\n"
    return out


def take_out(names: dict[str, str]) -> None:
    """Put the parts from before the rewrite back for NAMES (name -> why); their results stay stored, refused."""
    import carry_up
    if missing := sorted(n for n in names if not (rdir(n) / "old_part.c").exists()):      # before anything changes
        raise SystemExit(f"never installed from this store: {', '.join(missing)}")
    if back := carry_up.undo(set(names)):
        print(f"their callers as they were before tools/carry_up.py: {', '.join(back)}", flush=True)
    files = layout.read_game(game_dir=str(cc.GAME))
    texts = {p.owner: p.text.split("\n", 1)[1] for file, text in files.items() for p in layout.parts_of(file, text)[1] if p.owner in names}
    for file, text in old_parts(files, names).items():
        cformat.write(cc.GAME / file, text)
    for n, why in names.items():
        r = record(n)
        assert r is not None
        save(n, {**r, "installed": False, "passed": False, "old": "", "why": why})
        with (STORE / "refused.tsv").open("a") as f:
            f.write(f"{n}\t{squash(why)[:300]}\t{tree.plain(texts.get(n, ''))}\n")        # tools/land.py refuses this text from now on
        print(f"taken out {n}: {why[:200]}", flush=True)


def below(name: str, inst: set[str]) -> Iterator[set[str]]:
    """The installed results below NAME, nearest first: among what it calls, then what those call. A part that only hands on a register its
    callee's callee left has no installed result in its own report."""
    texts = {n: p.text for n, (_, p) in cc.typed_file_parts().items()}
    owner = {f.name: n for n in texts for f in ns.typed_parts().get(n, []) if not f.name.startswith("call_")} | {n: n for n in texts}
    seen, level = {name}, {name}
    while level:
        level = {owner[w] for n in level for w in re.findall(r"\b(\w+)\b", texts.get(n, "")) if w in owner} - seen
        if hit := level & inst:
            yield hit
        seen |= level


def keeps(function: str, without: set[str]) -> bool:
    """Whether tools/abi/preserves.py finds nothing new about FUNCTION once the installed results WITHOUT are the old parts again."""
    with tempfile.TemporaryDirectory(prefix="mt-keeps-") as d:
        game = Path(d) / "game"
        shutil.copytree(cc.GAME, game)
        for f, text in old_parts(layout.read_game(game_dir=str(cc.GAME)), without).items():
            (game / f).write_text(text)
        r = subprocess.run([sys.executable, str(ROOT / "tools/abi/preserves.py"), "--quiet", "--function", function, str(game)],
                           capture_output=True, text=True, timeout=1200, cwd=ROOT)
        report = json.loads(r.stdout)
        return not new_violations(report, known_violations())


def guilty(function: str, chain: set[str], inst: set[str], jobs: int) -> set[str]:
    """The installed results without which FUNCTION gives its registers back: one alone if there is one, nearest first."""
    out: set[str] = set()
    for hit in ([chain] if chain else []) + list(below(function, inst)):
        new = sorted(hit - out)
        with futures.ThreadPoolExecutor(jobs) as ex:
            alone = [n for n, ok in zip(new, ex.map(lambda n: keeps(function, {n}), new)) if ok]
        if alone:
            return set(alone[:1])
        out |= hit
        if len(out) > 1 and keeps(function, out):
            return out
    return set()


@functools.lru_cache(1)
def known_violations() -> frozenset[tuple[str, str]]:
    """What tools/abi/preserves.py finds on a clean copy of HEAD: (function, register) pairs no installed result is the cause of."""
    with tempfile.TemporaryDirectory(prefix="mt-head-") as d:
        tar = subprocess.run(["git", "archive", "HEAD", "cport/src/game"], cwd=ROOT, capture_output=True, check=True, timeout=120).stdout
        subprocess.run(["tar", "-x", "-C", d], input=tar, check=True, timeout=120)
        r = subprocess.run([sys.executable, str(ROOT / "tools/abi/preserves.py"), "--quiet", f"{d}/cport/src/game"],
                           capture_output=True, text=True, timeout=1200, cwd=ROOT)
    return frozenset(violation_key(v) for v in found(json.loads(r.stdout)))


def found(report: dict[str, Any]) -> list[dict[str, Any]]:
    return report["violations"] + report["stale"]


def violation_key(v: dict[str, Any]) -> tuple[str, str]:
    return v["function"], str(v.get("reg", ""))


def new_violations(report: dict[str, Any], before: Iterable[tuple[str, str]]) -> list[dict[str, Any]]:
    """The violations of REPORT that are not among BEFORE."""
    old = set(before)
    return [v for v in found(report) if violation_key(v) not in old]


def broken(inst: set[str], jobs: int) -> dict[str, str]:
    """The installed results to take out, with the reason: files that do not compile, a register an entry should keep, a function that differs
    from the original in the finished program and is not in tools/retest_known.tsv."""
    import claude_batch
    import retest
    files = layout.read_game(game_dir=str(cc.GAME))
    if errors := claude_batch.compile_errors():
        named = {n: e for n, e in errors.items() if n in inst}
        print("does not compile: " + "; ".join(f"{n}: {e[:120]}" for n, e in errors.items()), flush=True)
        if not named:
            raise SystemExit("a compile error in no installed result")
        return {n: "does not compile in the tree: " + e for n, e in named.items()}
    r = subprocess.run([sys.executable, str(ROOT / "tools/abi/preserves.py")], capture_output=True, text=True, timeout=1200)
    report = json.loads(r.stdout)
    new_ones = new_violations(report, known_violations()) if found(report) else []
    if old := sorted({violation_key(v) for v in found(report)} - {violation_key(v) for v in new_ones}):
        print("preserves: on HEAD too, skipped: " + ", ".join(" ".join(k) for k in old), flush=True)
    out: dict[str, str] = {}
    owner = {f.name: n for n in inst for f in ns.typed_parts().get(n, [])}
    chains: dict[str, set[str]] = {}
    for v in new_ones:
        chain = {owner[w] for w in re.findall(r"\w+", json.dumps(v)) if w in owner} | ({v["function"]} & inst)
        chains[v["function"]] = chains.get(v["function"], set()) | chain
    for function, chain in sorted(chains.items()):
        hit = guilty(function, chain, inst, min(jobs, 8))
        print(f"preserves: {function}: {', '.join(sorted(hit)) or 'no installed result is the cause'}", flush=True)
        out |= {n: f"tools/abi/preserves.py: {function} may leave a register changed" for n in hit}
    if out:
        return out
    if new_ones:
        raise SystemExit("a violation that no installed result is part of")
    names = retest.with_callers(inst, files)
    try:
        new, reports = retest.check(names, jobs)
    except retest.BuildError as e:                # gcc for the host refuses more than arm-none-eabi-gcc (int from pointer)
        for m in re.finditer(r"src/game/(\w+\.c):(\d+):\d+: error: ([^\n]*)", str(e)):
            above = files[m[1]].splitlines()[:int(m[2])]
            if (who := next((p[1] for line in reversed(above) if (p := layout.PART.match(line))), "")) in inst:
                out[who] = "does not compile in the finished program: " + m[3]
        for m in re.finditer(r"in function `(\w+)':\n[^\n]*undefined reference to `(\w+)'", str(e)):
            if m[1] in inst:
                out[m[1]] = f"calls {m[2]}, which no part defines"
        if not out:
            raise
        return out
    print(f"retest: {len(names)} functions, {len(new)} (function, kind) pairs fail anew", flush=True)
    for k in sorted(new):
        print(f"  {k[0]} {k[1]}: " + reports[k][:250].replace("\n", " | "), flush=True)
    why = retest.blame({n for n, _ in new}, inst, files) if new else {}
    if new and not why:
        raise SystemExit("the retest fails on something no installed result reaches")
    return {n: "tools/retest.py: " + w for n, w in why.items()}


CARRY_ROUNDS = 5


def clear_caches() -> None:
    for f in (ns.typed_parts, ns.part_text, cc.typed_file_parts, carry_tree):
        if hasattr(f, "cache_clear"):
            f.cache_clear()


def cmd_settle(a: argparse.Namespace) -> None:
    """After `install`: take out what breaks the finished program, until nothing does; then the redundant casts go."""
    import carry_up
    for _ in range(10):
        clear_caches()
        if (inst := installed_parts()) and a.carry:
            carry_up.rounds(sorted(inst), a.jobs, CARRY_ROUNDS)         # callers that need a register the rewrites no longer leave
        clear_caches()
        inst = installed_parts()
        if not (bad := broken(inst, a.jobs)):
            break
        take_out(bad)
    else:
        raise SystemExit("not settled in 10 rounds")
    subprocess.run([sys.executable, str(ROOT / "tools/cast_pass.py"), "apply", *sorted(inst)], check=True, timeout=7200)
    print(f"settled with {len(inst)} results installed")


def cmd_take_out(a: argparse.Namespace) -> None:
    take_out({n: a.why for n in a.names})


def verify_one(name: str) -> tuple[str, bool, str]:
    import struct_pass
    import struct_sig
    ok, report = struct_pass.check_part(name, struct_sig.body_of(cc.typed_file_parts()[name][1].text))
    return name, ok, report


def cmd_verify(a: argparse.Namespace) -> None:
    warm()
    names = a.names or sorted(installed_parts())
    cc.typed_file_parts()
    bad = 0
    with pool(a.jobs) as ex:
        for n, ok, report in ex.map(verify_one, names):
            if not ok:
                bad += 1
                print(f"{n}: {squash(report)[:300]}")
    print(f"{len(names) - bad} of {len(names)} pass")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    for cmd in ("pick", "run"):
        p = sub.add_parser(cmd)
        p.add_argument("task", choices=TASKS)
        p.add_argument("--group", default="")
        p.add_argument("--limit", type=int, default=0)
        p.add_argument("--sample", type=int, default=0, help="take the parts in a random order with this seed")
        if cmd == "run":
            p.add_argument("names", nargs="*")
            p.add_argument("-j", "--jobs", type=int, default=6)
            p.add_argument("--model", default="sonnet")
            p.add_argument("--resume", default="", help="a file of PART<tab>ATTEMPT.c: go on from these attempts of an earlier run (--model check: only check them in today's tree)")
            p.add_argument("--stop", type=float, default=72)
            p.add_argument("--wait", action="store_true", help="at the limit wait for the next window (or a new limit in STORE/stop)")
            p.add_argument("--tests", type=int, default=4, help="function tests at a time")
            p.add_argument("--held", action="store_true", help="also parts of NAME or --resume that `held` says a rewrite alone cannot finish")
            p.add_argument("--first", type=int, default=run_guard.Limits.first, help="stop after this many parts when they did not pay")
            p.add_argument("--pass-cost", type=int, default=run_guard.Limits.tokens, help="the most tokens a pass may cost (tools/run_guard.py)")
            p.add_argument("--strikes", type=int, default=run_guard.Limits.strikes, help="bad checks in a row after the first that end the run")
    p = sub.add_parser("held")
    p.add_argument("task", nargs="?", default="", choices=["", *TASKS])
    p.add_argument("--top", type=int, default=40, help="outside causes shown")
    sub.add_parser("report").add_argument("source", help="the log of a run, or a store")
    sub.add_parser("program").add_argument("-j", "--jobs", type=int, default=6)
    p = sub.add_parser("joint")
    p.add_argument("names", nargs="*")
    p.add_argument("-j", "--jobs", type=int, default=4)
    sub.add_parser("stats").add_argument("task", nargs="?", default="")
    sub.add_parser("exports")
    p = sub.add_parser("install")
    p.add_argument("names", nargs="*")
    p.add_argument("--dry", action="store_true")
    sub.add_parser("addresses").add_argument("--least", type=int, default=3, help="only sources that at least this many parts use")
    p = sub.add_parser("coverage")
    p.add_argument("names", nargs="*")
    p.add_argument("-j", "--jobs", type=int, default=4)
    p = sub.add_parser("recheck")
    p.add_argument("names", nargs="*")
    p.add_argument("-j", "--jobs", type=int, default=4)
    p = sub.add_parser("retest", help="failed behaviour tests again, after a repair of the test program")
    p.add_argument("names", nargs="*")
    p.add_argument("-j", "--jobs", type=int, default=4)
    p = sub.add_parser("settle")
    p.add_argument("-j", "--jobs", type=int, default=4)
    p.add_argument("--no-carry", dest="carry", action="store_false", help="do not repair callers with tools/carry_up.py first")
    p = sub.add_parser("take-out", help="put the old parts back for installed results that fail a later check")
    p.add_argument("names", nargs="+")
    p.add_argument("--why", required=True)
    p = sub.add_parser("verify")
    p.add_argument("names", nargs="*")
    p.add_argument("-j", "--jobs", type=int, default=5)
    a = ap.parse_args()
    if a.cmd == "pick":
        warm()
        names = open_parts(a.task, a.group)
        print(len(names), dict(Counter(map(group, names))))
        print("\n".join(names[:a.limit or 20]))
    else:
        {"run": cmd_run, "held": cmd_held, "report": cmd_report, "program": cmd_program, "joint": cmd_joint, "stats": cmd_stats, "install": cmd_install, "exports": cmd_exports, "recheck": cmd_recheck, "retest": cmd_retest, "settle": cmd_settle, "take-out": cmd_take_out, "coverage": cmd_coverage, "addresses": cmd_addresses, "verify": cmd_verify}[a.cmd](a)


if __name__ == "__main__":
    main()
