#!/usr/bin/env python3
"""Propose names for placeholder data labels of bn6f (byte_8123456, off_80ABCDE, dword_..., unk_...).

  tools/name_data.py pick [--limit N] [--skip N]          list the labels to name, most referenced first
  tools/name_data.py context LABEL                        print what the model is shown for one label
  tools/name_data.py run [--limit N] [--skip N] [--per-call 6] [-j 4] [--model haiku] [--dry]
  tools/name_data.py fill [--limit N] [--per-call 3] [-j 6]   every placeholder data label without an entry gets one
                                                          (a name when justified, else a hypothesis entry with the facts)
  tools/name_data.py promote [--limit N] [--skip N]            hypothesis data entries the evidence supports become probable
  tools/name_data.py fields [--limit N]                          entries for the named struct fields (kind struct-field, keyed by the field name)
  tools/name_data.py document [NAME ...] [--limit N] [--per-call 3] [-j 6]
                                                          entries for named functions that have none (name kept)
  tools/name_data.py functions [NAME ...] [--all-readable] [--limit N] [--per-call 3] [-j 6] [--dry]
                                                          names functions that have readable C but a placeholder name

A proposer: it renames nothing. Per run it
  1. picks placeholder data labels of bn6f/data/**/*.s (the regex of tools/north_star.py, minus loc_ and sub_,
     which are code) that are global symbols of bn6f.elf, most referenced first (lines of bn6f's .s/.inc and of
     cport/src/game, A_LABEL forms included), skipping labels with a symbols/db entry, labels already in the
     queue and labels an earlier run looked at (build-claude-convert/_names/processed.tsv; --retry ignores it);
  2. builds each label's context: its definition (file, directives up to the next label), the neighbouring
     labels, and every reference site with the referencing function, its symbols/db summary and the comment of
     its readable C;
  3. asks Claude (`claude -p --model haiku --tools ""`, like tools/claude_convert.py) for a name, a one-line
     meaning, status probable or hypothesis (never confirmed: nothing has run) and evidence, several labels per call;
  4. checks every proposal mechanically (valid, unique identifier; not generic; cited functions really reference
     the label) and drops the rest with a reason (dropped.tsv);
  5. writes a symbols/db entry per accepted proposal (kind data, named by the current placeholder: the entry
     moves to the new name when tools/rename_symbol.py runs; the evidence's `reproduce` is an exact grep over
     bn6f, run here, with its actual result) and, for probable ones, a row "OLD<TAB>NEW" in
     build-claude-convert/_names/queue.tsv (the entry stays OLD.yaml; tools/rename_symbol.py moves it). Hypotheses
get an entry and no row (comments only, PROCESS.md §6).
Function mode (`functions`): the same pipeline for functions with readable C in cport/src/game and a name
sub_ADDR, loc_ADDR or thumb_ADDR (nullsub_N has no address and is left alone). The context is the readable C, the
assembly, the callers and callees with their symbols/db meanings, and the existing entry when there is one. An
existing entry (symbols/db/OLD.yaml) is edited minimally (its summary gets "Proposed name: NEW. " in front, and
one evidence item is added); otherwise a new entry is written (readable-c evidence from the install commit, plus a
grep over bn6f). The address suffix is always kept. Rows go to the same queue.tsv, and processed.tsv.
When the meaning is partly inferred the model asks to keep the address suffix; the tool appends it
(NAME_8123456). tools/rename_symbol.py is not run here.
"""
from __future__ import annotations

import argparse
import collections
import concurrent.futures as futures
import datetime
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time
from bisect import bisect_right
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parent.parent
BN6F = ROOT / "bn6f"
GAME = ROOT / "cport" / "src" / "game"
DB = ROOT / "symbols" / "db"
OUT = ROOT / "build-claude-convert" / "_names"
CLAUDE = os.environ.get("CLAUDE_BIN") or shutil.which("claude") or "claude"
CALL_TIMEOUT = 600
TODAY = datetime.date.today().isoformat()

PLACEHOLDER = re.compile(r"^(byte|hword|word|dword|off|unk|stru|jt|a|asc)_([0-9A-Fa-f]{5,})$")
LABEL_DEF = re.compile(r"^(\w+)::?")
TOKEN = re.compile(r"[A-Za-z_]\w*")
FUNC_START = re.compile(r"^\s*thumb_func_start\s+(\w+)")
LOCAL_START = re.compile(r"^\s*thumb_local_start")
POOLISH = re.compile(r"^(off|dword|byte|word|hword|loc|unk|stru|jt|a|asc)_[0-9A-Fa-f]{5,}$")
C_DEF = re.compile(r"^(?!#|\s|//|/\*|\*|if\b|for\b|while\b|switch\b|return\b|else\b)[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;]*$")
C_KEYWORDS = set("""auto break case char const continue default do double else enum extern float for goto if inline int long
register return short signed sizeof static struct switch typedef union unsigned void volatile while asm main
r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 sp lr pc ip fp sl sb NULL true false""".split())
GENERIC = {"data", "table", "array", "buffer", "buf", "unk", "unknown", "byte", "bytes", "word", "words", "ptr", "off",
           "pointer", "list", "struct", "value", "values", "dword", "hword", "label", "thing", "misc", "temp"}
MAX_SITES = 8
MAX_PER_FUNC = 2


# ── the repository: labels, references, functions ─────────────────────────────────────────────────────────

def bn6f_sources() -> list[Path]:
    out = []
    for d, dirs, files in os.walk(BN6F):
        dirs[:] = [x for x in dirs if x not in {".git", "build", "tools", "temp", "toolchain"}]
        out += [Path(d) / f for f in files if f.endswith((".s", ".inc"))]
    return sorted(out)


def elf_symbols() -> dict[str, int]:
    nm = subprocess.run(["arm-none-eabi-nm", str(BN6F / "bn6f.elf")], capture_output=True, text=True, check=True,
                        timeout=120).stdout
    out = {}
    for line in nm.splitlines():
        p = line.split()
        if len(p) == 3:
            out[p[2]] = int(p[0], 16) & ~1
    return out


def data_labels() -> dict[str, tuple[Path, int]]:
    """Placeholder label -> (file, 0-based line of its definition), global labels of bn6f/data only."""
    out = {}
    for p in sorted((BN6F / "data").rglob("*.s")):
        for i, line in enumerate(p.read_text(errors="replace").splitlines()):
            m = LABEL_DEF.match(line)
            if m and line.startswith(m[1] + "::") and PLACEHOLDER.match(m[1]) and m[1] not in out:
                out[m[1]] = (p, i)
    return out


def strip_asm_comment(line: str) -> str:
    return line.split("//", 1)[0]


def index_references(wanted: set[str]) -> dict[str, list[tuple[Path, int, str]]]:
    """label -> [(file, 0-based line, enclosing function or data label)] over bn6f .s/.inc and cport/src/game."""
    refs: dict[str, list[tuple[Path, int, str]]] = collections.defaultdict(list)
    for p in bn6f_sources():
        cur, local = "", False
        isdata = "data" in p.relative_to(BN6F).parts[:1]
        for i, raw in enumerate(p.read_text(errors="replace").splitlines()):
            m = FUNC_START.match(raw)
            if m:
                cur, local = m[1], False
                continue
            if LOCAL_START.match(raw):
                local = True
                continue
            d = LABEL_DEF.match(raw)
            if d and not raw.startswith((" ", "\t")):
                if isdata or local or not POOLISH.match(d[1]):
                    if isdata or local:
                        cur, local = d[1], False
            line = strip_asm_comment(raw)
            seen = set()
            for t in TOKEN.findall(line):
                if t in wanted and t not in seen:
                    seen.add(t)
                    if d and d[1] == t and not raw.startswith((" ", "\t")):
                        continue   # its own definition
                    refs[t].append((p, i, cur))
    for p in sorted(GAME.glob("*.c")):
        cur = ""
        for i, raw in enumerate(p.read_text(errors="replace").splitlines()):
            m = C_DEF.match(raw)
            if m:
                cur = m[1]
            seen = set()
            for t in TOKEN.findall(raw):
                t = t[2:] if t.startswith(("A_", "L_")) else t
                if t in wanted and t not in seen:
                    seen.add(t)
                    refs[t].append((p, i, cur))
    return refs


def c_function_comments() -> dict[str, str]:
    out = {}
    for p in sorted(GAME.glob("*.c")):
        lines = p.read_text(errors="replace").splitlines()
        for i, raw in enumerate(lines):
            m = C_DEF.match(raw)
            if not m:
                continue
            j, buf = i - 1, []
            while j >= 0 and (lines[j].lstrip().startswith(("/*", "*", "//")) or lines[j].rstrip().endswith("*/")):
                buf.append(lines[j].strip())
                j -= 1
            if buf:
                out.setdefault(m[1].removeprefix("L_"), " ".join(reversed(buf))[:400])
    return out


def db_index() -> tuple[set[str], set[int], dict[str, str]]:
    """(entry names, addresses of entries, name -> summary)."""
    names, addrs, summ = set(), set(), {}
    for p in DB.glob("*.yaml"):
        names.add(p.stem)
        txt = p.read_text(errors="replace")
        m = re.search(r"^address:\s*'?(0x[0-9A-Fa-f]+)", txt, re.M)
        if m:
            addrs.add(int(m[1], 16))
        s = re.search(r"^summary:\s*(.*(?:\n  .*)*)", txt, re.M)
        if s:
            summ[p.stem] = " ".join(s[1].replace("'", "").split())[:200]
    return names, addrs, summ


_ident_cache: set[str] | None = None


def all_identifiers() -> set[str]:
    """Every identifier in bn6f sources, bn6f's C/headers/ld files and the port's hand-written C and headers."""
    global _ident_cache
    if _ident_cache is None:
        ids: set[str] = set()
        files = list(bn6f_sources())
        for d, dirs, fs in os.walk(BN6F):
            dirs[:] = [x for x in dirs if x not in {".git", "build", "temp", "toolchain"}]
            files += [Path(d) / f for f in fs if f.endswith((".h", ".c", ".ld"))]
        for sub in ("src/game", "src/gba", "src/runtime", "include", "host"):
            files += [p for p in (ROOT / "cport" / sub).rglob("*") if p.suffix in {".c", ".h", ".cfg"}]
        for p in files:
            try:
                text = p.read_text(errors="replace")
                if p.suffix in {".s", ".inc"}:   # a name in a comment is not a use
                    text = "\n".join(l.split("//", 1)[0] for l in text.splitlines())
                elif p.suffix in {".c", ".h"}:
                    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
                    text = "\n".join(l.split("//", 1)[0] for l in text.splitlines())
                ids.update(TOKEN.findall(text))
            except OSError:
                pass
        _ident_cache = ids
    return _ident_cache


# ── context for one label ─────────────────────────────────────────────────────────────────────────────────

def read_lines(p: Path, cache: dict[Path, list[str]]) -> list[str]:
    if p not in cache:
        cache[p] = p.read_text(errors="replace").splitlines()
    return cache[p]


def rel(p: Path) -> str:
    return str(p.relative_to(ROOT))


def definition(label: str, where: tuple[Path, int], cache) -> tuple[str, list[str], int]:
    """(text, neighbours, approximate size in bytes) of the data a label starts."""
    p, i = where
    lines = read_lines(p, cache)
    body, size, j = [], 0, i + 1
    while j < len(lines) and not LABEL_DEF.match(lines[j]):
        body.append(lines[j])
        t = lines[j].strip()
        n = len([x for x in t.split(None, 1)[1].split(",")]) if t.startswith(".") and len(t.split(None, 1)) > 1 else 0
        if t.startswith(".byte"):
            size += n
        elif t.startswith((".hword", ".2byte", ".short")):
            size += 2 * n
        elif t.startswith((".word", ".4byte", ".long")):
            size += 4 * n
        j += 1
    shown = [b[:110] for b in body[:14]]
    if len(body) > 14:
        shown.append(f"... ({len(body) - 14} more lines)")
    near = []
    k = i - 1
    prev = []
    while k >= 0 and len(prev) < 2:
        m = LABEL_DEF.match(lines[k])
        if m:
            prev.append(m[1])
        k -= 1
    nxt, k = [], j
    while k < len(lines) and len(nxt) < 2:
        m = LABEL_DEF.match(lines[k])
        if m:
            nxt.append(m[1])
        k += 1
    near = [f"before: {', '.join(reversed(prev)) or '-'}", f"after: {', '.join(nxt) or '-'}"]
    return "\n".join(shown), near, size


def snippet(p: Path, i: int, label: str, cache) -> str:
    lines = read_lines(p, cache)
    if p.suffix == ".c":
        return lines[i].strip()[:140]
    lo, hi = max(0, i - 2), min(len(lines), i + 3)
    out = [lines[k].strip()[:120] for k in range(lo, hi)]
    # a literal-pool entry `.word LABEL` under a pool label: show the loads that use the pool label
    if re.match(r"\s*\.word\s+" + re.escape(label), lines[i]) and i > 0:
        pm = re.match(r"(\w+):", lines[i - 1])
        if pm:
            uses = [k for k, l in enumerate(lines) if k != i - 1 and re.search(r"(?<!\w)" + pm[1] + r"(?!\w)", strip_asm_comment(l))][:2]
            for k in uses:
                out.append("  used at: " + " | ".join(lines[x].strip()[:100] for x in range(max(0, k - 2), min(len(lines), k + 3))))
    return " / ".join(out)


def make_context(label: str, where, refs, summaries, ccomments, cache) -> tuple[str, set[str]]:
    deftext, near, size = definition(label, where, cache)
    sites = refs.get(label, [])
    funcs = set()
    out = [f"### {label}", f"defined in {rel(where[0])}:{where[1] + 1}; about {size} bytes; {len(sites)} reference lines in total",
           "neighbours: " + "; ".join(near), "definition:", deftext or "(no directives)"]
    per, shown, seen_files = collections.Counter(), 0, set()
    out.append("references:")
    for p, i, fn in sites:
        if fn:
            funcs.add(fn)
        if shown >= MAX_SITES or per[fn] >= MAX_PER_FUNC:
            continue
        per[fn] += 1
        shown += 1
        desc = summaries.get(fn, "")
        cc = ccomments.get(fn, "")
        head = f"- in {fn or '(top level)'} [{rel(p)}:{i + 1}]"
        if desc:
            head += f" meaning: {desc}"
        if cc:
            head += f" | readable C comment: {cc}"
        out.append(head)
        out.append("    " + snippet(p, i, label, cache))
    return "\n".join(out), funcs


# ── the model ─────────────────────────────────────────────────────────────────────────────────────────────

SYSTEM = """You name data labels of a disassembly of Mega Man Battle Network 6 Falzar (GBA, ARM/Thumb assembly).
You get placeholder labels (byte_8123456, off_80ABCDE, dword_..., unk_...) with their definitions, the neighbouring
labels and every place that uses them (the using function, its known meaning, and the assembly around the use).
Name a label only from what those uses and the data show. Never invent facts that are not in the context.

Naming style of this project: camelCase game-level names, often subsystem first: battleBestTimes, chatboxTextSlots,
chatboxDiagonalEdgeTable, battleLinkTransferBuffer, BlurEffectGFX, beastSpTransformTiles, activeChipEntries,
animPanelTilesSourceTwo. Say what the data is for in game terms (table of X, tile graphics for Y, jump table of Z
handlers), not how it is stored ("byteArray", "data1" and "unknownTable" are rejected). 6 to 40 characters.

Status:
- "probable": the uses agree on what it is. Say keep_suffix true when the exact meaning is only partly inferred
  (the tool then appends the address, e.g. battleFoo_8123456); false when the name is solid.
- "hypothesis": a guess from thin evidence. Use it freely; it is better than an over-claimed name.
- Never "confirmed": nothing has been run.
Use "skip" instead of a name when the context shows nothing about the meaning.

Reply with one JSON array and nothing else, one object per label, in this form:
{"label": "byte_8123456", "decision": "name" | "skip", "name": "battleFooTable", "keep_suffix": false,
 "meaning": "one line, plain words, no dashes", "status": "probable" | "hypothesis",
 "cited_functions": ["functionsFromTheContextThatShowThis"],
 "evidence": [{"kind": "caller-analysis" | "data-inspection", "detail": "which use shows what, in one or two sentences"}],
 "open_question": "what is still unknown, or empty"}
Rules: cited_functions are names that appear as the using function in the context (at least one for "name").
No em-dashes or en-dashes anywhere. Plain, short sentences."""


def naming_examples() -> str:
    names = sorted({m[1] for p in (BN6F / "data").rglob("*.s")
                    for m in re.finditer(r"^(\w+)::", p.read_text(errors="replace"), re.M) if not PLACEHOLDER.match(m[1])
                    and not re.match(r"^(loc|sub|nullsub|thumb)_", m[1])})
    return ", ".join(names[:: max(1, len(names) // 45)][:45])


_usage_lock = threading.Lock()


_meter = {"at": 0.0, "out": False}
_meter_lock = threading.Lock()


def quota_out() -> bool:
    """True once Claude's 5-hour meter is at 80%, or the week at 98%. Read at most every
    90 seconds, before each batch of calls: a run stops within the calls in flight (2026-12-22: a check per 300 functions
    let one run use up the window). An unreadable meter stops the run too."""
    with _meter_lock:
        if not _meter["out"] and time.monotonic() - _meter["at"] > 90 or _meter["at"] == 0:
            out = sh(str(ROOT / "tools" / "claude_usage.sh"))
            m = re.search(r"session (\d+)%.*week (\d+)%", out)
            limit = int(os.environ.get("NAME_DATA_STOP", "80"))
            _meter["at"] = time.monotonic()
            if not m or int(m[1]) >= limit or int(m[2]) >= 98:
                _meter["out"] = True
                print(f"quota: stopping ({out.strip()[:120]}; 5-hour limit {limit}%)", flush=True)
        return bool(_meter["out"])


def ask(model: str, prompt: str, system: str | None = None) -> tuple[str, dict]:
    """One reply from the rung MODEL (tools/models.py: haiku, sonnet, codex:MODEL:EFFORT); the usage is logged."""
    import models as backends
    reply = backends.ask(model, system or SYSTEM, prompt, CALL_TIMEOUT)
    with _usage_lock:
        with open(OUT / "usage.jsonl", "a") as f:
            f.write(json.dumps(reply.usage) + "\n")
    return reply.text, reply.usage


def parse_reply(text: str) -> list[dict]:
    a, b = text.find("["), text.rfind("]")
    if a < 0 or b < a:
        raise ValueError("no JSON array in the reply")
    arr = json.loads(text[a:b + 1])
    return [x for x in arr if isinstance(x, dict)]


# ── checks ────────────────────────────────────────────────────────────────────────────────────────────────

def clean(s: str) -> str:
    s = str(s or "").replace("—", ", ").replace("–", "-")
    return " ".join(s.split())


def final_name(label: str, p: dict) -> str:
    base = str(p.get("name") or "").strip()
    suffix = (PLACEHOLDER.match(label) or FUNC_PH.match(label))[2].upper()
    if p.get("keep_suffix") and not base.upper().endswith("_" + suffix):   # the model sometimes writes the suffix itself
        base += "_" + suffix
    return base


def check_proposal(label: str, p: dict, funcs: set[str], used: set[str]) -> tuple[str | None, str]:
    """(reason to drop or None, final name)."""
    if p.get("decision") != "name":
        return "model skipped", ""
    status = p.get("status")
    if status not in ("probable", "hypothesis"):
        return f"bad status {status!r}", ""
    base = str(p.get("name") or "").strip()
    if not re.fullmatch(r"[A-Za-z][A-Za-z0-9_]{4,45}", base) or "__" in base:
        return f"not a valid identifier: {base!r}", ""
    name = final_name(label, p)
    if name in C_KEYWORDS or PLACEHOLDER.match(name) or re.match(r"^(loc|sub|nullsub|thumb)_", name):
        return "reserved or placeholder-like name", name
    words = {w.lower() for w in re.findall(r"[A-Z]?[a-z0-9]+|[A-Z]+(?![a-z])", base)}
    if words <= GENERIC:
        return "generic name", name
    if name in used or name in all_identifiers():
        return "name already used", name
    if not clean(p.get("meaning")):
        return "no meaning", name
    cited = [c for c in (p.get("cited_functions") or []) if isinstance(c, str)]
    if not cited:
        return "no cited function", name
    bad = [c for c in cited if c not in funcs]
    if bad:
        return f"cited functions that do not reference the label: {bad}", name
    ev = [e for e in (p.get("evidence") or []) if isinstance(e, dict) and clean(e.get("detail"))]
    if not ev:
        return "no evidence", name
    return None, name


# ── entry and queue ───────────────────────────────────────────────────────────────────────────────────────

def sh(cmd: str) -> str:
    return subprocess.run(["bash", "-c", cmd], cwd=ROOT, capture_output=True, text=True, timeout=120).stdout


def write_entry(label: str, name: str, addr: int, p: dict, where, run_id: str, funcs: set[str]) -> None:
    pat = f"{label}|{name}"
    grep = (f"grep -rnwE --include='*.s' --include='*.inc' '{pat}' bn6f | grep -v '// symdb:'")
    out = sh(grep).splitlines()
    files = sorted({l.split(":", 1)[0] for l in out})
    fns = [x for x in sorted(funcs)][:6]
    result = (f"{len(out)} lines in {len(files)} files: " + ", ".join(files[:4]) +
              (f", and {len(files) - 4} more" if len(files) > 4 else "") +
              "; referenced from " + ", ".join(fns) + (", ..." if len(funcs) > len(fns) else "") +
              "; line 1 is the definition")
    dfile = rel(where[0])
    dgrep = f"grep -n -A8 -E '^({pat})::' {dfile}"
    dout = sh(dgrep).splitlines()
    dres = "definition and first lines: " + " / ".join(re.sub(r"^\d+[:-]", "", x).strip()[:60] for x in dout[:5])
    ev = []
    for e in p["evidence"]:
        if not isinstance(e, dict) or not clean(e.get("detail")):
            continue
        kind = e.get("kind") if e.get("kind") in ("caller-analysis", "data-inspection") else "caller-analysis"
        item = {"method": kind, "date": TODAY, "detail": clean(e["detail"]), "refs": [dfile]}
        if kind == "caller-analysis":
            if any(x["method"] == "caller-analysis" for x in ev):
                item["refs"] = [dfile]   # the first caller-analysis item carries the grep for all of them
            else:
                item["reproduce"], item["result"] = grep, result
        else:
            item["reproduce"], item["result"] = dgrep, dres
        ev.append(item)
    if not any(e["method"] == "caller-analysis" for e in ev):
        ev.append({"method": "caller-analysis", "date": TODAY, "detail": f"Uses of {label} in {', '.join(fns)}.",
                   "refs": [dfile], "reproduce": grep, "result": result})
    status = p["status"]
    entry = {
        "name": label, "address": f"0x{addr:08X}", "kind": "data", "status": status,
        "summary": f"Proposed name: {name}. {clean(p['meaning'])}",
        "evidence": ev,
    }
    if clean(p.get("open_question")):
        entry["open_questions"] = [clean(p["open_question"])]
    entry["sources"] = [f"tools/name_data.py run {run_id} (claude {p.get('_model', 'haiku')}; nothing run, so at most probable)"]
    (DB / f"{label}.yaml").write_text(yaml.safe_dump(entry, sort_keys=False, width=100, allow_unicode=True))


# ── the run ───────────────────────────────────────────────────────────────────────────────────────────────

def load_set(path: Path, col: int = 0) -> set[str]:
    return {l.split("\t")[col] for l in path.read_text().splitlines() if l.strip()} if path.exists() else set()


def pick(retry: bool = False):
    labels = data_labels()
    elf = elf_symbols()
    names, addrs, summ = db_index()
    queued = load_set(OUT / "queue.tsv")
    processed = set() if retry else load_set(OUT / "processed.tsv")
    cand = {l: w for l, w in labels.items() if l in elf and l not in names and elf[l] not in addrs
            and l not in queued and l not in processed}
    refs = index_references(set(cand))
    ranked = sorted((l for l in cand if refs.get(l)), key=lambda l: (-len(refs[l]), elf[l]))
    return ranked, cand, refs, elf, summ, len(labels)


def cmd_pick(a) -> None:
    ranked, cand, refs, elf, summ, total = pick(a.retry)
    print(f"{total} placeholder data labels, {len(cand)} candidates, {len(ranked)} referenced", file=sys.stderr)
    for l in ranked[a.skip:a.skip + a.limit]:
        print(f"{len(refs[l]):4d} {l}")


def cmd_context(a) -> None:
    labels = data_labels()
    refs = index_references({a.label})
    _, _, summ = db_index()
    cache: dict = {}
    print(make_context(a.label, labels[a.label], refs, summ, c_function_comments(), cache)[0])


def cmd_run(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    a.retry = a.retry or bool(a.from_dropped)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    ranked, cand, refs, elf, summ, total = pick(a.retry)
    if a.from_dropped:   # only labels an earlier run dropped for these reasons (model skipped, call failed)
        want = {l.split("\t")[0] for l in (OUT / "dropped.tsv").read_text().splitlines()
                if l.split("\t")[-1].startswith(tuple(a.from_dropped.split(",")))}
        ranked = [l for l in ranked if l in want]
    chosen = ranked[a.skip:a.skip + a.limit]
    print(f"picked {len(chosen)} of {len(ranked)} referenced candidates (top reference counts {[len(refs[l]) for l in chosen[:5]]})")
    if a.dry:
        return
    labels = data_labels()
    ccom = c_function_comments()
    cache: dict = {}
    ctx = {l: make_context(l, labels[l], refs, summ, ccom, cache) for l in chosen}
    examples = naming_examples()
    used = load_set(OUT / "queue.tsv", 1) | set(summ)
    counts = collections.Counter()
    lock = threading.Lock()
    queue_rows, dropped = [], []

    def work(batch: list[str]) -> None:
        prompt = ("Existing named data labels of this project, for the style: " + examples + "\n\n"
                  "Name these labels. Context follows.\n\n" + "\n\n".join(ctx[l][0] for l in batch))
        try:
            text, usage = ask(a.model, prompt)
            props = {str(x.get("label")): x for x in parse_reply(text)}
        except Exception as e:  # noqa: BLE001
            with lock:
                for l in batch:
                    counts["call failed"] += 1
                    dropped.append((l, f"call failed: {str(e)[:120]}"))
            return
        for l in batch:
            p = props.get(l)
            with lock:
                if p is None:
                    counts["no proposal in reply"] += 1
                    dropped.append((l, "no proposal in reply"))
                    continue
                p["_model"] = a.model
                reason, name = check_proposal(l, p, ctx[l][1], used)
                if reason:
                    key = reason.split(":")[0].split(" [")[0]
                    counts[key] += 1
                    dropped.append((l, f"{reason} ({name or p.get('name')})"))
                    continue
                used.add(name)
                write_entry(l, name, elf[l], p, labels[l], run_id, ctx[l][1])
                counts[p["status"]] += 1
                if p["status"] == "probable":
                    queue_rows.append((l, name))
                    with open(OUT / "queue.tsv", "a") as f:
                        f.write(f"{l}\t{name}\n")
                print(f"{p['status'][:4]} {l} -> {name}: {clean(p['meaning'])[:100]}", flush=True)

    batches = [chosen[i:i + a.per_call] for i in range(0, len(chosen), a.per_call)]
    t0 = time.monotonic()
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, batches))
    secs = time.monotonic() - t0
    with open(OUT / "processed.tsv", "a") as f:
        for l in chosen:
            f.write(f"{l}\t{run_id}\n")
    with open(OUT / "dropped.tsv", "a") as f:
        for l, r in dropped:
            f.write(f"{l}\t{r}\n")
    print(f"run {run_id}: picked {len(chosen)}; probable {counts['probable']}, hypothesis {counts['hypothesis']}; "
          f"queue rows {len(queue_rows)}; dropped {dict((k, v) for k, v in counts.items() if k not in ('probable', 'hypothesis'))}; "
          f"{secs:.0f}s wall")


# ── function mode ────────────────────────────────────────────────────────────────────────────────────────

FUNC_PH = re.compile(r"^(sub|loc|thumb)_([0-9A-F]+)$")
READABLE_DEF = re.compile(r"^(?:IWRAM_\w+\s+|ARM_CODE\s+)*Next\s+(\w+)\s*\(\s*void\s*\)\s*\{", re.M)
FUNC_END = re.compile(r"^\s*(?:thumb|arm)_func_end\s+(\w+)")

FSYSTEM = """You name functions of a disassembly of Mega Man Battle Network 6 Falzar (GBA, ARM/Thumb assembly) that
have placeholder names (sub_8001092). You get the function's readable C (a faithful rewrite of the assembly),
its assembly, the functions that call it and that it calls (with their known meanings), and sometimes an existing
description. Name the function from what the code does. Never invent facts that are not in the context.

Naming style of this project: subsystem prefix, underscore, camelCase action, e.g. battle_petNaviDisplayInit,
ow_player_processAction, menu_tickInput, sprite_queueOamEntry, object_destroyStep, aiAttack_selectPanelTick,
battleObject_incrementCollisionRegion. Give the name WITHOUT the address suffix (the tool appends _8001092).
Say what the function does in game terms (verb first after the prefix), not how ("doStuff", "func1", "handler"
alone are rejected). 8 to 50 characters. If a caller or callee already has a good name of the same subsystem, use its
prefix. If an existing description names the function (an interface line such as saveRealWorldPos_8001092), prefer
that name without its suffix.

Status: "probable" when the code, the callers and the callees agree on the purpose; "hypothesis" for a guess.
Never "confirmed". Use "skip" when the context shows nothing about the purpose.

Reply with one JSON array and nothing else, one object per function:
{"label": "sub_8001092", "decision": "name" | "skip", "name": "ow_saveRealWorldPos", "keep_suffix": true,
 "meaning": "one line, plain words, no dashes", "status": "probable" | "hypothesis",
 "cited_functions": ["callers or callees from the context that show this"],
 "evidence": [{"kind": "caller-analysis" | "assembly-reading", "detail": "what in the code or the neighbours shows it, in one or two sentences"}],
 "open_question": "what is still unknown, or empty"}
Rules: cited_functions are names listed as callers or callees in the context (at least one when any are listed).
No em-dashes or en-dashes anywhere. Plain, short sentences. Escape double quotes inside strings."""


def asm_graph():
    """(bodies, callers, callees): bodies name -> (file, first line, last line) of every thumb_func_start/local label function;
    callers name -> [(caller or data label, kind)]; callees name -> [callee]."""
    files = bn6f_sources()
    texts = {p: p.read_text(errors="replace").splitlines() for p in files}
    bodies: dict[str, tuple[Path, int, int]] = {}
    for p, lines in texts.items():
        starts: dict[str, int] = {}
        cur, local, lstart = "", False, 0
        for i, raw in enumerate(lines):
            m = FUNC_START.match(raw)
            if m:
                cur, local = m[1], False
                starts[cur] = i
                continue
            if LOCAL_START.match(raw):
                local, lstart = True, i
                continue
            d = LABEL_DEF.match(raw)
            if local and d and not raw.startswith((" ", "\t")):
                cur, local = d[1], False
                starts[cur] = lstart
            e = FUNC_END.match(raw)
            if e and e[1] in starts:
                bodies[e[1]] = (p, starts[e[1]], i)
        for n, st in starts.items():
            bodies.setdefault(n, (p, st, min(len(lines) - 1, st + 300)))
    for p, lines in texts.items():   # functions without thumb_func_start (a loc_ label of a bigger routine)
        for i, raw in enumerate(lines):
            d = LABEL_DEF.match(raw)
            if d and not raw.startswith((" ", "\t")) and FUNC_PH.match(d[1]) and d[1] not in bodies:
                j = i + 1
                while j < len(lines) and j - i < 120 and not FUNC_END.match(lines[j]) and not FUNC_START.match(lines[j]):
                    j += 1
                bodies[d[1]] = (p, i, j)
    names = set(bodies)
    callers: dict[str, list[tuple[str, str]]] = collections.defaultdict(list)
    callees: dict[str, list[str]] = collections.defaultdict(list)
    for p, lines in texts.items():
        cur, local = "", False
        isdata = p.relative_to(BN6F).parts[0] == "data"
        for raw in lines:
            m = FUNC_START.match(raw)
            if m:
                cur, local = m[1], False
                continue
            if LOCAL_START.match(raw):
                local = True
                continue
            d = LABEL_DEF.match(raw)
            if d and not raw.startswith((" ", "\t")) and (isdata or local):
                cur, local = d[1], False
            if not cur or raw.lstrip().startswith("//"):
                continue
            kind = "calls" if re.match(r"\s*bl\s", raw) else "refers to"
            code, _, comment = raw.partition("//")
            toks = set(TOKEN.findall(code)) | set(re.findall(r"=(\w+)", comment))
            for t in toks & names:
                if t != cur:
                    callers[t].append((cur, kind))
                    if cur in names:
                        callees[cur].append(t)
    return bodies, callers, callees, texts


def readable_text(name: str, path: str, cap: int = 3600) -> str:
    text = Path(path).read_text(errors="replace")
    lines = text.splitlines()
    idx = next((i for i, l in enumerate(lines) if (m := READABLE_DEF.match(l)) and m[1] == name), None)
    if idx is None:
        return "(not found)"
    start = idx
    hdr = next((k for k in range(idx, max(-1, idx - 150), -1) if lines[k].startswith(f"/* ── {name} ──")), None)
    if hdr is not None:
        start = hdr
    else:
        while start > 0 and lines[start - 1].lstrip().startswith(("/*", "*", "//")) or (start > 0 and lines[start - 1].rstrip().endswith("*/")):
            start -= 1
    end = idx
    while end < len(lines) and not lines[end].startswith("}"):
        end += 1
    out = "\n".join(lines[start:end + 1])
    return out if len(out) <= cap else out[:cap] + "\n... (cut)"


def describe(fn: str, summ: dict[str, str], ccom: dict[str, str]) -> str:
    d = summ.get(fn, "")
    c = ccom.get(fn, "")
    bits = [x for x in (d, ("readable C: " + c) if c and not d else "") if x]
    return f"{fn}" + (f": {bits[0][:180]}" if bits else " (no description)")


def existing_text(old: str) -> str:
    p = DB / f"{old}.yaml"
    if not p.exists():
        return ""
    e = yaml.safe_load(p.read_text())
    iface = str(e.get("interface") or "").strip().splitlines()[:1]
    det = " ".join(str(e.get("details") or "").split())[:500]
    return (f"existing entry: status {e.get('status')}; summary: {' '.join(str(e.get('summary')).split())[:400]}"
            + (f"; interface: {iface[0][:200]}" if iface else "") + (f"; details: {det}" if det else ""))


def function_context(old, path, graph, summ, ccom, elf) -> tuple[str, set[str]]:
    bodies, callers, callees, texts = graph
    f, a, b = bodies[old]
    asm = "\n".join(l[:140] for l in texts[f][a:b + 1])
    if len(asm) > 3600:
        asm = asm[:3600] + "\n... (cut)"
    cl = []
    for c, kind in callers.get(old, []):
        if (c, kind) not in cl:
            cl.append((c, kind))
    ce = list(dict.fromkeys(callees.get(old, [])))
    cited = {c for c, _ in cl} | set(ce)
    rc = (f"readable C in {rel(Path(path))}", "readable C:", readable_text(old, path)) if path else \
        ("no readable C yet (lifted only)", "readable C:", "(none)")
    out = [f"### {old}", f"address 0x{elf[old]:08X}; {rc[0]}; assembly in {rel(f)}:{a + 1}",
           existing_text(old) or "no symbols/db entry", rc[1], rc[2], "assembly:", asm,
           f"callers and referrers ({len(cl)}):"]
    out += [f"- {describe(c, summ, ccom)} [{k}]" for c, k in cl[:8]] or ["- none found"]
    out.append(f"callees ({len(ce)}):")
    out += [f"- {describe(c, summ, ccom)}" for c in ce[:12]] or ["- none"]
    return "\n".join(out), cited


def install_commit(old: str) -> tuple[str, str]:
    for pat in (f"Next {old}(", f"{old}("):
        r = subprocess.run(["git", "log", "-1", "--format=%h %s", f"-S{pat}", "--", "cport/src/game"], cwd=ROOT,
                           capture_output=True, text=True, timeout=300)
        if r.stdout.strip():
            h, _, subj = r.stdout.strip().partition(" ")
            return h, subj
    return "", ""


def function_evidence(old, new, p, path, funcs) -> list[dict]:
    pat = f"{old}|{new}"
    grep = f"grep -rnwE --include='*.s' --include='*.inc' '{pat}' bn6f | grep -v '// symdb:'"
    out = sh(grep).splitlines()
    files = sorted({l.split(":", 1)[0] for l in out})
    result = (f"{len(out)} lines in {len(files)} files: " + ", ".join(files[:4]) + (f", and {len(files) - 4} more" if len(files) > 4 else ""))
    ev = []
    for e in p["evidence"]:
        if isinstance(e, dict) and clean(e.get("detail")):
            kind = e.get("kind") if e.get("kind") in ("caller-analysis", "assembly-reading") else "assembly-reading"
            ev.append({"method": kind, "date": TODAY, "detail": clean(e["detail"]), **({"refs": [rel(Path(path))]} if path else {})})
    first = next((e for e in ev if e["method"] == "caller-analysis"), None)
    if first is None:
        first = {"method": "caller-analysis", "date": TODAY, "detail": f"{old} and its callers and callees in bn6f.", **({"refs": [rel(Path(path))]} if path else {})}
        ev.append(first)
    first["reproduce"], first["result"] = grep, result
    return ev


def write_function_entry(old, new, addr, p, path, run_id, funcs) -> None:
    ev = function_evidence(old, new, p, path, funcs)
    ep = DB / f"{old}.yaml"
    meaning = clean(p["meaning"])
    if ep.exists():
        text = ep.read_text()
        e = yaml.safe_load(text)
        summary = f"Proposed name: {new}. {clean(e.get('summary'))}"
        block = yaml.safe_dump({"summary": summary}, width=100, allow_unicode=True)
        text2, n = re.subn(r"^summary:.*(?:\n[ ]+\S.*)*\n", lambda m: block, text, count=1, flags=re.M)
        assert n == 1, old
        items = yaml.safe_dump(ev, sort_keys=False, width=100, allow_unicode=True)
        m = re.search(r"^evidence:\n", text2, re.M)
        assert m, old
        nxt = re.search(r"^[A-Za-z_]\w*:", text2[m.end():], re.M)   # the next top-level key ends the evidence list
        at = m.end() + nxt.start() if nxt else len(text2)
        lead = re.match(r"([ ]*)-", text2[m.end():])
        if lead and lead[1]:
            items = "".join(lead[1] + l if l.strip() else l for l in items.splitlines(True))
        text2 = text2[:at] + items + text2[at:]
        import symdb
        e2 = yaml.safe_load(text2)   # never leave an unparseable entry behind
        e2["_file"] = f"symbols/db/{old}.yaml"
        e2["_reproduce_paths"] = symdb.reproduce_paths(e2)
        gone = symdb.missing_paths([e2]).get(e2["_file"])
        if gone:   # a stale path an older entry already carries would make `symdb check` fail on a touched entry
            raise ValueError(f"the entry's reproduce lines name paths that do not exist: {gone[:2]}")
        ep.write_text(text2)
        return
    if not path:   # a lifted-only function: the assembly, callers and callees are the evidence
        entry = {"name": old, "address": f"0x{addr:08X}", "kind": "function", "status": "hypothesis",
                 "summary": f"Proposed name: {new}. {meaning}", "evidence": ev}
        oq = [clean(p["open_question"])] if clean(p.get("open_question")) else []
        oq.append("No readable C yet: the meaning comes from the assembly and the neighbours only.")
        entry["open_questions"] = oq
        entry["sources"] = [f"tools/name_data.py functions --lifted {run_id} (claude {p.get('_model', 'haiku')}; nothing run, lifted only, so hypothesis)"]
        ep.write_text(yaml.safe_dump(entry, sort_keys=False, width=100, allow_unicode=True))
        return
    h, subj = install_commit(old)
    rc = re.search(r"(\d+) of (\d+) routes passed", subj)
    ref = {"method": "readable-c", "date": TODAY,
           "detail": (f"Readable C in {rel(Path(path))}, installed by recomp {h}" if h else f"Readable C in {rel(Path(path))}")
                     + (f"; that batch's commit says {rc[0]} (route suite) and its functions passed farm.py's test" if rc and "farm.py" in subj else ""),
           "refs": [rel(Path(path))],
           "reproduce": f"git log -1 --format=%h -S'Next {old}(' -- cport/src/game", "result": h or "no commit found"}
    entry = {"name": old, "address": f"0x{addr:08X}", "kind": "function", "status": p["status"],
             "summary": f"Proposed name: {new}. {meaning}", "evidence": [ref] + ev, "readable_c": rel(Path(path))}
    if clean(p.get("open_question")):
        entry["open_questions"] = [clean(p["open_question"])]
    entry["sources"] = [f"tools/name_data.py functions {run_id} (claude {p.get('_model', 'haiku')}; nothing run, so at most probable)"]
    ep.write_text(yaml.safe_dump(entry, sort_keys=False, width=100, allow_unicode=True))


DSYSTEM = """You document functions of a disassembly of Mega Man Battle Network 6 Falzar (GBA, ARM/Thumb assembly).
Each function already has a name. You get its assembly, its readable C when there is some, and the functions that
call it and that it calls (with their known meanings). Say what the function does, in game terms, from the code.
Never invent facts that are not in the context.

Status: "probable" when the code, the callers and the callees agree on the purpose; "hypothesis" for a guess or
when the name looks wrong for what the code does. Never "confirmed".
Set name_fits to false when the existing name clearly says something else than the code does, and say why in
name_problem. Use "skip" when the context shows nothing about the purpose.

Reply with one JSON array and nothing else, one object per function:
{"label": "sub_name", "decision": "describe" | "skip", "meaning": "one line, plain words, no dashes",
 "status": "probable" | "hypothesis", "name_fits": true, "name_problem": "",
 "cited_functions": ["callers or callees from the context that show this"],
 "evidence": [{"kind": "caller-analysis" | "assembly-reading", "detail": "what in the code or the neighbours shows it, in one or two sentences"}],
 "open_question": "what is still unknown, or empty"}
Rules: cited_functions are names listed as callers or callees in the context (at least one when any are listed).
No em-dashes or en-dashes anywhere. Plain, short sentences. Escape double quotes inside strings."""


def write_document_entry(name, addr, p, path, run_id) -> str:
    grep = f"grep -rnwE --include='*.s' --include='*.inc' '{name}' bn6f | grep -v '// symdb:'"
    out = sh(grep).splitlines()
    files = sorted({l.split(":", 1)[0] for l in out})
    result = f"{len(out)} lines in {len(files)} files: " + ", ".join(files[:4]) + (f", and {len(files) - 4} more" if len(files) > 4 else "")
    where = rel(Path(path)) if path else None
    ev = []
    for e in p["evidence"]:
        if isinstance(e, dict) and clean(e.get("detail")):
            kind = e.get("kind") if e.get("kind") in ("caller-analysis", "assembly-reading") else "assembly-reading"
            ev.append({"method": kind, "date": TODAY, "detail": clean(e["detail"]), **({"refs": [where]} if where else {})})
    first = next((e for e in ev if e["method"] == "caller-analysis"), None)
    if first is None:
        first = {"method": "caller-analysis", "date": TODAY, "detail": f"Uses of {name} in bn6f."}
        ev.append(first)
    first["reproduce"], first["result"] = grep, result
    status = p["status"]
    oq = [clean(p["open_question"])] if clean(p.get("open_question")) else []
    if p.get("name_fits") is False:
        status = "hypothesis"
        oq.insert(0, f"The name may be wrong: {clean(p.get('name_problem')) or 'it does not match the code'}")
    entry = {"name": name, "address": f"0x{addr:08X}", "kind": "function", "status": status, "summary": clean(p["meaning"]),
             "evidence": ev}
    if where:
        entry["readable_c"] = where
    if oq:
        entry["open_questions"] = oq
    entry["sources"] = [f"tools/name_data.py document {run_id} (claude {p.get('_model', 'haiku')}; nothing run, so at most probable)"]
    (DB / f"{name}.yaml").write_text(yaml.safe_dump(entry, sort_keys=False, width=100, allow_unicode=True))
    return status


def cmd_document(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    sys.path.insert(0, str(ROOT / "tools"))
    import funcindex
    readable = funcindex.readable_functions()
    elf = elf_symbols()
    units = funcindex.unit_ranges(funcindex.LIFTED_DIR)
    processed = set() if a.retry else load_set(OUT / "processed.tsv")
    names, addrs, summ = db_index()
    skipped = collections.Counter()
    cand = []
    for n in sorted(units, key=lambda n: units[n][0]):
        if re.match(r"^(sub|loc|nullsub|thumb)_", n) or n in names:
            continue
        if n not in elf:
            skipped["not a symbol of the ELF"] += 1
        elif n in processed:
            skipped["already processed"] += 1
        else:
            cand.append(n)
    chosen = (a.names or cand)[:a.limit]
    print(f"{len(cand)} named functions without an entry, skipped {dict(skipped)}; running {len(chosen)}")
    if a.dry:
        return
    graph = asm_graph()
    ccom = c_function_comments()
    ctx = {}
    for n in chosen:
        try:
            ctx[n] = function_context(n, readable.get(n), graph, summ, ccom, elf)
        except Exception as e:  # noqa: BLE001
            with open(OUT / "dropped.tsv", "a") as f:
                f.write(f"{n}\tno context: {e!r}\n")
            with open(OUT / "processed.tsv", "a") as f:
                f.write(f"{n}\tdocument-{run_id}\n")
    chosen = [n for n in chosen if n in ctx]
    counts, dropped = collections.Counter(), []
    lock = threading.Lock()

    def work(batch: list[str]) -> None:
        prompt = "Document these functions. Context follows.\n\n" + "\n\n".join(ctx[n][0] for n in batch)
        props, err = None, ""
        for attempt in (1, 2):
            try:
                text, _ = ask(a.model, prompt, DSYSTEM)
                props = {str(x.get("label")): x for x in parse_reply(text)}
                break
            except Exception as e:  # noqa: BLE001
                err = str(e)[:120]
        for n in batch:
            with lock:
                reason = None
                p = props.get(n) if props is not None else None
                if props is None:
                    reason = f"call failed: {err}"
                elif p is None:
                    reason = "no proposal in reply"
                elif p.get("decision") != "describe":
                    reason = "model skipped"
                elif p.get("status") not in ("probable", "hypothesis"):
                    reason = "bad status"
                elif not clean(p.get("meaning")):
                    reason = "no meaning"
                else:
                    cited = [c for c in (p.get("cited_functions") or []) if isinstance(c, str)]
                    bad = [c for c in cited if c not in ctx[n][1]]
                    if bad:
                        reason = f"cited functions that do not call or get called: {bad}"
                    elif ctx[n][1] and not cited:
                        reason = "no cited function"
                    elif not [e for e in (p.get("evidence") or []) if isinstance(e, dict) and clean(e.get("detail"))]:
                        reason = "no evidence"
                if reason:
                    counts[reason.split(":")[0]] += 1
                    dropped.append((n, reason))
                else:
                    p["_model"] = a.model
                    try:
                        st = write_document_entry(n, elf[n], p, readable.get(n), run_id)
                    except Exception as e:  # noqa: BLE001
                        counts["entry not written"] += 1
                        dropped.append((n, f"entry not written: {str(e)[:100]}"))
                    else:
                        counts[st] += 1
                        print(f"{st[:4]} {n}: {clean(p['meaning'])[:110]}", flush=True)
                with open(OUT / "processed.tsv", "a") as f:
                    f.write(f"{n}\tdocument-{run_id}\n")

    batches = [chosen[i:i + a.per_call] for i in range(0, len(chosen), a.per_call)]
    t0 = time.monotonic()
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, batches))
    with open(OUT / "dropped.tsv", "a") as f:
        for l, r in dropped:
            f.write(f"{l}\t{r}\n")
    print(f"document {run_id}: ran {len(chosen)}; probable {counts['probable']}, hypothesis {counts['hypothesis']}; "
          f"dropped {dict((k, v) for k, v in counts.items() if k not in ('probable', 'hypothesis'))}; {time.monotonic() - t0:.0f}s wall")


# ── fill: every placeholder data label gets an entry ─────────────────────────────────────────────────────

FILLSYSTEM = SYSTEM.replace(
    'Use "skip" instead of a name when the context shows nothing about the meaning.',
    'Use "describe" (no name) when the uses tell you something real about the data but not enough for a name:\n'
    'meaning says what is known (what reads it, element size, what it holds), status is "hypothesis". Use "skip" only\n'
    'when the context shows nothing at all.').replace('"decision": "name" | "skip"', '"decision": "name" | "describe" | "skip"')


def nm_sorted() -> tuple[list[int], dict[int, str]]:
    nm = subprocess.run(["arm-none-eabi-nm", str(BN6F / "bn6f.elf")], capture_output=True, text=True, check=True, timeout=120).stdout
    byaddr: dict[int, str] = {}
    for line in nm.splitlines():
        p = line.split()
        if len(p) == 3 and p[1] in "dDrRtTbB":
            byaddr.setdefault(int(p[0], 16) & ~1, p[2])
    return sorted(byaddr), byaddr


def content_note(p: Path, i: int) -> str:
    lines = read_lines(p, {})
    j, nums, words, kinds = i + 1, [], [], collections.Counter()
    while j < len(lines) and not LABEL_DEF.match(lines[j]):
        t = lines[j].strip()
        if t.startswith("."):
            kinds[t.split()[0]] += 1
            for x in re.split(r"[,\s]+", t.split(None, 1)[1] if len(t.split(None, 1)) > 1 else ""):
                if re.fullmatch(r"-?(0x[0-9A-Fa-f]+|\d+)", x):
                    nums.append(int(x, 0))
                elif re.fullmatch(r"[A-Za-z_]\w*", x):
                    words.append(x)
        elif t and not t.startswith("//"):
            kinds["macro " + t.split()[0]] += 1
        j += 1
    bits = [", ".join(f"{n} x {k}" for k, n in kinds.most_common(3)) or "no directives"]
    if nums and not any(nums) and not words:
        bits.append("all zero")
    if words:
        bits.append("names " + ", ".join(list(dict.fromkeys(words))[:5]))
    return "; ".join(bits)


def write_unnamed_entry(label, addr, where, refs, summ, addrs_sorted, byaddr, model, run_id) -> None:
    dfile = rel(where[0])
    k = bisect_right(addrs_sorted, addr)
    nxt = byaddr.get(addrs_sorted[k]) if k < len(addrs_sorted) else None
    size = (addrs_sorted[k] - addr) if k < len(addrs_sorted) else 0
    j = bisect_right(addrs_sorted, addr - 1) - 1
    prv = byaddr.get(addrs_sorted[j]) if j >= 0 and addrs_sorted[j] < addr else None

    def meaning(n):
        return f"{n} ({summ[n][:70]})" if n in summ else str(n)
    funcs = list(dict.fromkeys(fn for _, _, fn in refs if fn)) or list(dict.fromkeys(rel(pp) for pp, _, _ in refs))
    grep = f"grep -rnwE --include='*.s' --include='*.inc' '{label}' bn6f | grep -v '// symdb:'"
    out = sh(grep).splitlines()
    files = sorted({l.split(":", 1)[0] for l in out})
    result = f"{len(out)} lines in {len(files)} files: " + ", ".join(files[:4]) + (f", and {len(files) - 4} more" if len(files) > 4 else "")
    dgrep = f"grep -n -A8 -E '^{label}::?' {dfile}"
    dout = sh(dgrep).splitlines()
    dres = "definition and first lines: " + " / ".join(re.sub(r"^\d+[:-]", "", x).strip()[:60] for x in dout[:5])
    note = content_note(*where)
    facts = (f"{label} sits at 0x{addr:08X} in {dfile}, {size} bytes up to {nxt or 'the end of the section'}; {note}. "
             f"Neighbours: {meaning(prv) if prv else 'none'} before, {meaning(nxt) if nxt else 'none'} after.")
    ev = [{"method": "data-inspection", "date": TODAY, "detail": facts, "refs": [dfile], "reproduce": dgrep, "result": dres}]
    uses = (f"{len(refs)} reference lines name it, from " + ", ".join(funcs[:6]) + (", ..." if len(funcs) > 6 else "")
            if refs else "No line of bn6f names it except its definition, so it is reached by address arithmetic from a neighbour or as part of a bigger block")
    ev.append({"method": "caller-analysis", "date": TODAY, "detail": uses + ".", "reproduce": grep, "result": result})
    if model:
        for e in model.get("evidence") or []:
            if isinstance(e, dict) and clean(e.get("detail")):
                kind = e.get("kind") if e.get("kind") in ("caller-analysis", "data-inspection") else "caller-analysis"
                ev.append({"method": kind, "date": TODAY, "detail": clean(e["detail"]), "refs": [dfile]})
    summary = (f"Unidentified data: {clean(model['meaning'])}" if model and clean(model.get("meaning")) else
               f"Unidentified {size}-byte data block ({note.split(';')[0]}) " + (f"read by {', '.join(funcs[:3])}" if funcs else "that no code names"))
    oq = []
    if model and clean(model.get("open_question")):
        oq.append(clean(model["open_question"]))
    oq.append((f"What {', '.join(funcs[:3])} do with it (element size and count, what each field means); reading their loops would settle it."
               if refs else f"Which code reads it: look for address arithmetic from {prv or 'the neighbouring labels'} or a pointer built from a base plus offset."))
    entry = {"name": label, "address": f"0x{addr:08X}", "kind": "data", "status": "hypothesis", "summary": summary, "evidence": ev,
             "open_questions": oq,
             "sources": [f"tools/name_data.py fill {run_id} (mechanical facts" + ("; claude haiku description" if model else "") + "; no name proposed)"]}
    (DB / f"{label}.yaml").write_text(yaml.safe_dump(entry, sort_keys=False, width=100, allow_unicode=True))


def cmd_fill(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    labels = data_labels()
    elf = elf_symbols()
    names, addrs, summ = db_index()
    queued = load_set(OUT / "queue.tsv")
    cand = [l for l in labels if l in elf and l not in names and elf[l] not in addrs and l not in queued]
    refs = index_references(set(cand))
    ranked = sorted((l for l in cand if refs.get(l)), key=lambda l: (-len(refs[l]), elf[l]))
    rest = sorted((l for l in cand if not refs.get(l)), key=lambda l: elf[l])
    print(f"{len(labels)} placeholder data labels; {len(cand)} global, no entry: {len(ranked)} referenced, {len(rest)} not")
    if a.no_model:   # only the labels nothing refers to: their entries are mechanical, no call is made
        ranked = []
    ranked, rest = ranked[:a.limit], rest[:max(0, a.limit - len(ranked))]
    if a.dry:
        return
    asorted, byaddr = nm_sorted()
    ccom = c_function_comments()
    cache: dict = {}
    examples = naming_examples()
    used = load_set(OUT / "queue.tsv", 1) | set(summ)
    counts, dropped, lock = collections.Counter(), [], threading.Lock()

    def finish(l: str, model) -> None:
        write_unnamed_entry(l, elf[l], labels[l], refs.get(l, []), summ, asorted, byaddr, model, run_id)
        counts["unnamed" + (" (model text)" if model else " (mechanical)")] += 1
        with open(OUT / "processed.tsv", "a") as f:
            f.write(f"{l}\tfill-{run_id}\n")

    def work(batch: list[str]) -> None:
        ctx = {l: make_context(l, labels[l], refs, summ, ccom, cache) for l in batch}
        prompt = ("Existing named data labels of this project, for the style: " + examples + "\n\nName or describe these labels. Context follows.\n\n"
                  + "\n\n".join(ctx[l][0] for l in batch))
        props = None
        for attempt in (1, 2):
            try:
                text, _ = ask(a.model, prompt, FILLSYSTEM)
                props = {str(x.get("label")): x for x in parse_reply(text)}
                break
            except Exception:  # noqa: BLE001
                pass
        for l in batch:
            with lock:
                p = (props or {}).get(l)
                try:
                    if p is None:
                        counts["no usable reply"] += 1
                        finish(l, None)
                        continue
                    p["_model"] = a.model
                    if p.get("decision") == "name":
                        reason, name = check_proposal(l, p, ctx[l][1], used | load_set(OUT / "queue.tsv", 1))
                        if not reason:
                            used.add(name)
                            write_entry(l, name, elf[l], p, labels[l], run_id, ctx[l][1])
                            counts[p["status"]] += 1
                            if p["status"] == "probable":
                                with open(OUT / "queue.tsv", "a") as f:
                                    f.write(f"{l}\t{name}\n")
                            with open(OUT / "processed.tsv", "a") as f:
                                f.write(f"{l}\tfill-{run_id}\n")
                            print(f"{p['status'][:4]} {l} -> {name}: {clean(p['meaning'])[:100]}", flush=True)
                            continue
                        counts["name rejected: " + reason.split(":")[0]] += 1
                    cited = [c for c in (p.get("cited_functions") or []) if isinstance(c, str)]
                    good = p.get("decision") in ("name", "describe") and clean(p.get("meaning")) and all(c in ctx[l][1] for c in cited)
                    finish(l, p if good else None)
                except Exception as e:  # noqa: BLE001
                    counts["entry not written"] += 1
                    dropped.append((l, f"fill failed: {str(e)[:100]}"))

    batches = [ranked[i:i + a.per_call] for i in range(0, len(ranked), a.per_call)]
    t0 = time.monotonic()
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, batches))
    for l in rest:
        try:
            finish(l, None)
        except Exception as e:  # noqa: BLE001
            counts["entry not written"] += 1
            dropped.append((l, f"fill failed: {str(e)[:100]}"))
    with open(OUT / "dropped.tsv", "a") as f:
        for l, r in dropped:
            f.write(f"{l}\t{r}\n")
    print(f"fill {run_id}: {len(ranked)} referenced, {len(rest)} unreferenced; {dict(counts)}; {time.monotonic() - t0:.0f}s wall")


# ── promote: hypothesis entries that the evidence supports become probable ────────────────────────────────

PSYSTEM = """You check a proposed meaning of a data label of a disassembly of Mega Man Battle Network 6 Falzar (GBA).
You get the label's current entry (its proposed meaning, from a first, quick look), its definition and size, the
neighbouring labels, and every place that uses it: the using function with its status (probable, confirmed or
hypothesis) and known meaning, and the assembly around the use. Decide whether the uses support the proposed meaning.
Answer "yes" only when what the using functions do with the label (reading it, indexing it, copying it, passing it
as an argument) matches the meaning. Answer "partly" when it is about right but details differ, and say the corrected
meaning. Answer "no" when the uses contradict it or show nothing. Never claim more than the context shows.

Reply with one JSON array and nothing else, one object per label:
{"label": "byte_8123456", "holds": "yes" | "partly" | "no", "meaning": "the meaning in one plain line (corrected if needed)",
 "element_size": 4 or null, "element_count": 16 or null,
 "cited_functions": ["using functions from the context that show it"],
 "evidence": [{"detail": "how a using function reads the label (index scaling, loop bounds, copies, pointers into it), one or two sentences"}],
 "name": "a camelCase name when the uses justify one, else empty", "keep_suffix": true,
 "open_question": "what is still unknown, or empty"}
element_size and element_count only when a loop bound, an index scaling or a copy length shows them.
No em-dashes or en-dashes. Plain, short sentences. Escape double quotes inside strings."""

STOP = set("""data table block value values byte bytes word words used uses that this with from into used each every them
their there which when what whole part some other between about only then than also like such more most onto over under
label labels used usage array list entry entries stored store reads read code function functions""".split())


def entry_statuses() -> dict[str, str]:
    out = {}
    for p in DB.glob("*.yaml"):
        m = re.search(r"^status:\s*(\w+)", p.read_text(errors="replace"), re.M)
        if m:
            out[p.stem] = m[1]
    return out


def words_of(text: str) -> set[str]:
    text = re.sub(r"([a-z0-9])([A-Z])", r"\1 \2", text)
    return {w for w in re.findall(r"[a-z]{4,}", text.lower()) if w not in STOP}


def promote_context(l, where, refs, summ, stat, ccom, cache, e) -> tuple[str, set[str], list[str]]:
    base, funcs = make_context(l, where, refs, summ, ccom, cache)
    fl = []
    for fn in list(dict.fromkeys(fn for _, _, fn in refs.get(l, []) if fn))[:8]:
        fl.append(f"- {fn}: status {stat.get(fn, 'no entry')}; {summ.get(fn, '(no description)')[:200]}")
    cur = (f"current entry: status {e.get('status')}; summary: {clean(e.get('summary'))[:400]}; open questions: "
           f"{' | '.join(clean(x) for x in (e.get('open_questions') or []))[:300]}")
    text = base + "\n" + cur + "\nusing functions and their entries:\n" + ("\n".join(fl) or "- none")
    return text, funcs, [fn for fn in funcs if stat.get(fn) in ("probable", "confirmed")]


def promote_checks(l, e, p, funcs, good_funcs, stat, summ, size) -> str | None:
    """None when every mechanical check agrees with the model, else the reason not to promote."""
    if p.get("holds") != "yes":
        return f"model says {p.get('holds')}"
    cited = [c for c in (p.get("cited_functions") or []) if isinstance(c, str)]
    if not cited or any(c not in funcs for c in cited):
        return "cited functions are not referencers"
    named = [f for f in funcs if f in stat]
    if not good_funcs or len(good_funcs) * 2 < len(named):
        return f"referencers mostly lack a probable or confirmed entry ({len(good_funcs)} of {len(named)})"
    meaning_words = words_of(clean(p.get("meaning")) + " " + re.sub(r"^Proposed name: (\w+)\.", r"\1", clean(e.get("summary"))))
    seen = set()
    for f in good_funcs:
        seen |= words_of(f + " " + summ.get(f, ""))
    if not (meaning_words & seen):
        return "no referencing function's name or summary mentions what the label is said to be"
    es, ec = p.get("element_size"), p.get("element_count")
    if isinstance(es, int) and isinstance(ec, int) and es > 0 and ec > 0 and size:
        if abs(es * ec - size) > 4 and not (size % es == 0 and es * ec <= size):
            return f"size mismatch: {ec} x {es} = {es * ec} bytes, the block is {size}"
    return None


def apply_promotion(l, addr, where, e, p, run_id, size, new_name, tool="promote") -> None:
    path = DB / f"{l}.yaml"
    text = path.read_text()
    dfile = rel(where[0])
    pat = f"{l}"
    grep = f"grep -rnwE --include='*.s' --include='*.inc' '{pat}' bn6f | grep -v '// symdb:'"
    out = sh(grep).splitlines()
    files = sorted({x.split(":", 1)[0] for x in out})
    result = f"{len(out)} lines in {len(files)} files: " + ", ".join(files[:4]) + (f", and {len(files) - 4} more" if len(files) > 4 else "")
    items = []
    for ev in p.get("evidence") or []:
        if isinstance(ev, dict) and clean(ev.get("detail")):
            items.append({"method": "caller-analysis", "date": TODAY, "detail": clean(ev["detail"]), "refs": [dfile]})
    if not items:
        items.append({"method": "caller-analysis", "date": TODAY, "detail": "; ".join(c for c in p["cited_functions"])})
    items[0]["reproduce"], items[0]["result"] = grep, result
    es, ec = p.get("element_size"), p.get("element_count")
    if isinstance(es, int) and isinstance(ec, int) and size:
        items.append({"method": "data-inspection", "date": TODAY,
                      "detail": f"Element size {es} and count {ec} read from the using code; the block is {size} bytes up to the next symbol.",
                      "refs": [dfile], "reproduce": f"grep -n -A3 -E '^{pat}::' {dfile}", "result": f"{ec} x {es} = {es * ec} of {size} bytes"})
    block = yaml.safe_dump(items, sort_keys=False, width=100, allow_unicode=True)
    m = re.search(r"^evidence:\n", text, re.M)
    nxt = re.search(r"^[A-Za-z_]\w*:", text[m.end():], re.M)
    at = m.end() + nxt.start() if nxt else len(text)
    lead = re.match(r"([ ]*)-", text[m.end():])
    if lead and lead[1]:
        block = "".join(lead[1] + x if x.strip() else x for x in block.splitlines(True))
    text = text[:at] + block + text[at:]
    text = re.sub(r"^status: hypothesis$", "status: probable", text, count=1, flags=re.M)
    meaning = clean(p["meaning"])
    summary = f"Proposed name: {new_name}. {meaning}" if new_name else meaning
    sblock = yaml.safe_dump({"summary": summary}, width=100, allow_unicode=True)
    text, n = re.subn(r"^summary:.*(?:\n[ ]+\S.*)*\n", lambda _: sblock, text, count=1, flags=re.M)
    assert n == 1
    change = yaml.safe_dump([{"date": TODAY, "what": "status hypothesis -> probable: the referencing functions' entries and the code's use of the label agree with the meaning",
                              "where": f"recomp (the commit of tools/name_data.py {tool} {run_id})", "tool": f"tools/name_data.py {tool}"}],
                            sort_keys=False, width=100, allow_unicode=True)
    cm = re.search(r"^changes:\n", text, re.M)
    if cm:
        nx2 = re.search(r"^[A-Za-z_]\w*:", text[cm.end():], re.M)
        at2 = cm.end() + nx2.start() if nx2 else len(text)
        text = text[:at2] + change + text[at2:]
    else:
        em = re.search(r"^evidence:\n", text, re.M)
        nx3 = re.search(r"^[A-Za-z_]\w*:", text[em.end():], re.M)
        at3 = em.end() + nx3.start() if nx3 else len(text)
        text = text[:at3] + "changes:\n" + change + text[at3:]
    yaml.safe_load(text)
    import symdb
    e2 = yaml.safe_load(text)
    e2["_file"] = f"symbols/db/{l}.yaml"
    e2["_reproduce_paths"] = symdb.reproduce_paths(e2)
    gone = symdb.missing_paths([e2]).get(e2["_file"])
    if gone:
        raise ValueError(f"reproduce paths that do not exist: {gone[:2]}")
    path.write_text(text)


def cmd_promote(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    sys.path.insert(0, str(ROOT / "tools"))
    labels = data_labels()
    elf = elf_symbols()
    names, addrs, summ = db_index()
    stat = entry_statuses()
    # hypothesis data entries of labels that are still placeholders (renamed ones are named by then)
    cand = []
    for l in labels:
        pth = DB / f"{l}.yaml"
        if l in elf and pth.exists() and stat.get(l) == "hypothesis":
            e = yaml.safe_load(pth.read_text())
            if e.get("kind") == "data":
                cand.append((l, e))
    refs = index_references({l for l, _ in cand})
    ccom = c_function_comments()
    asorted, byaddr = nm_sorted()
    work_items = []
    for l, e in cand:
        funcs = {fn for _, _, fn in refs.get(l, []) if fn}
        if any(stat.get(f) in ("probable", "confirmed") for f in funcs):
            work_items.append((l, e))
    work_items.sort(key=lambda t: (-len(refs[t[0]]), elf[t[0]]))
    skip = load_set(OUT / "promote-tried.tsv") if not a.retry else set()
    work_items = [t for t in work_items if t[0] not in skip]
    print(f"{len(cand)} hypothesis data entries on placeholder labels; {len(work_items)} have a probable or confirmed referencing function")
    chosen = work_items[a.skip:a.skip + a.limit]
    if a.dry:
        return
    cache: dict = {}
    used = load_set(OUT / "queue.tsv", 1) | set(summ)
    counts, lock = collections.Counter(), threading.Lock()
    results = []

    def size_of(l):
        k = bisect_right(asorted, elf[l])
        return (asorted[k] - elf[l]) if k < len(asorted) else 0

    def work(batch):
        if quota_out():
            return
        ctx = {l: promote_context(l, labels[l], refs, summ, stat, ccom, cache, e) for l, e in batch}
        prompt = "Check these labels. Context follows.\n\n" + "\n\n".join(ctx[l][0] for l, _ in batch)
        props = None
        for attempt in (1, 2):
            try:
                text, _ = ask(a.model, prompt, PSYSTEM)
                props = {str(x.get("label")): x for x in parse_reply(text)}
                break
            except Exception:  # noqa: BLE001
                pass
        for l, e in batch:
            with lock:
                with open(OUT / "promote-tried.tsv", "a") as f:
                    f.write(f"{l}\t{run_id}\n")
                p = (props or {}).get(l)
                if p is None:
                    counts["no usable reply"] += 1
                    continue
                reason = promote_checks(l, e, p, ctx[l][1], ctx[l][2], stat, summ, size_of(l))
                if reason:
                    counts["kept: " + reason.split(":")[0].split(" (")[0][:60]] += 1
                    results.append((l, "kept", reason))
                    continue
                # a name: the entry's proposed one (kept), else the model's when it passes the checks
                m = re.match(r"Proposed name: (\w+)\.", clean(e.get("summary")))
                new_name = None
                if m:
                    new_name = m[1]
                elif clean(p.get("name")):
                    q = {**p, "decision": "name", "status": "probable", "keep_suffix": bool(p.get("keep_suffix", True))}
                    r, nm = check_proposal(l, q, ctx[l][1], used | load_set(OUT / "queue.tsv", 1))
                    new_name = None if r else nm
                try:
                    apply_promotion(l, elf[l], labels[l], e, p, run_id, size_of(l), new_name)
                except Exception as ex:  # noqa: BLE001
                    counts["promotion failed"] += 1
                    results.append((l, "failed", str(ex)[:100]))
                    continue
                counts["promoted"] += 1
                if new_name and new_name not in load_set(OUT / "queue.tsv", 1) and l not in load_set(OUT / "queue.tsv"):
                    used.add(new_name)
                    with open(OUT / "queue.tsv", "a") as f:
                        f.write(f"{l}\t{new_name}\n")
                    counts["queued"] += 1
                with open(OUT / "processed.tsv", "a") as f:
                    f.write(f"{l}\tpromote-{run_id}\n")
                print(f"promoted {l}{' -> ' + new_name if new_name else ''}: {clean(p['meaning'])[:100]}", flush=True)

    batches = [chosen[i:i + a.per_call] for i in range(0, len(chosen), a.per_call)]
    t0 = time.monotonic()
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, batches))
    with open(OUT / "promote-kept.tsv", "a") as f:
        for l, k, r in results:
            f.write(f"{l}\t{k}\t{r}\n")
    print(f"promote {run_id}: looked at {len(chosen)}; {dict(counts)}; {time.monotonic() - t0:.0f}s wall")


# ── promote-functions: hypothesis function entries that the readable C and the neighbours support ─────────

PFSYSTEM = """You check the proposed meaning of a function of a disassembly of Mega Man Battle Network 6 Falzar (GBA).
You get the function's current entry (a first, quick look), its readable C when there is some (a faithful typed rewrite
that passed the project's route suite), its assembly, and its callers and callees with their status (probable,
confirmed, hypothesis) and known meanings. Decide whether the code and the neighbours support the meaning and the name.
Answer "yes" only when what the code does matches the meaning. Answer "partly" when it is about right but details
differ (give the corrected meaning). Answer "no" when the code contradicts it or shows nothing. Never claim more than
the context shows.

Reply with one JSON array and nothing else, one object per function:
{"label": "sub_8001092", "holds": "yes" | "partly" | "no", "meaning": "the meaning in one plain line (corrected if needed)",
 "cited_functions": ["callers or callees from the context that show it"],
 "evidence": [{"detail": "what in the C, the assembly or the neighbours shows it, one or two sentences"}],
 "name_fits": true, "name_problem": ""}
No em-dashes or en-dashes. Plain, short sentences. Escape double quotes inside strings."""


def apply_function_promotion(n, e, p, run_id, path) -> None:
    ep = DB / f"{n}.yaml"
    text = ep.read_text()
    grep = f"grep -rnwE --include='*.s' --include='*.inc' '{n}' bn6f | grep -v '// symdb:'"
    out = sh(grep).splitlines()
    files = sorted({x.split(":", 1)[0] for x in out})
    result = f"{len(out)} lines in {len(files)} files: " + ", ".join(files[:4]) + (f", and {len(files) - 4} more" if len(files) > 4 else "")
    items = []
    for ev in p.get("evidence") or []:
        if isinstance(ev, dict) and clean(ev.get("detail")):
            items.append({"method": "caller-analysis", "date": TODAY, "detail": clean(ev["detail"]), **({"refs": [rel(Path(path))]} if path else {})})
    if not items:
        items.append({"method": "caller-analysis", "date": TODAY, "detail": "; ".join(p["cited_functions"])})
    items[0]["reproduce"], items[0]["result"] = grep, result
    block = yaml.safe_dump(items, sort_keys=False, width=100, allow_unicode=True)
    m = re.search(r"^evidence:\n", text, re.M)
    nxt = re.search(r"^[A-Za-z_]\w*:", text[m.end():], re.M)
    at = m.end() + nxt.start() if nxt else len(text)
    lead = re.match(r"([ ]*)-", text[m.end():])
    if lead and lead[1]:
        block = "".join(lead[1] + x if x.strip() else x for x in block.splitlines(True))
    text = text[:at] + block + text[at:]
    text = re.sub(r"^status: hypothesis$", "status: probable", text, count=1, flags=re.M)
    prop = re.match(r"Proposed name: (\w+)\.", clean(e.get("summary")))
    summary = (f"Proposed name: {prop[1]}. " if prop else "") + clean(p["meaning"])
    sblock = yaml.safe_dump({"summary": summary}, width=100, allow_unicode=True)
    text, k = re.subn(r"^summary:.*(?:\n[ ]+\S.*)*\n", lambda _: sblock, text, count=1, flags=re.M)
    assert k == 1
    change = yaml.safe_dump([{"date": TODAY, "what": "status hypothesis -> probable: the readable C and the neighbours' entries agree with the meaning",
                              "where": f"recomp (the commit of tools/name_data.py promote-functions {run_id})",
                              "tool": "tools/name_data.py promote-functions"}], sort_keys=False, width=100, allow_unicode=True)
    cm = re.search(r"^changes:\n", text, re.M)
    key = cm or re.search(r"^evidence:\n", text, re.M)
    nx = re.search(r"^[A-Za-z_]\w*:", text[key.end():], re.M)
    at2 = key.end() + nx.start() if nx else len(text)
    text = text[:at2] + ("" if cm else "changes:\n") + change + text[at2:]
    import symdb
    e2 = yaml.safe_load(text)
    e2["_file"] = f"symbols/db/{n}.yaml"
    e2["_reproduce_paths"] = symdb.reproduce_paths(e2)
    gone = symdb.missing_paths([e2]).get(e2["_file"])
    if gone:
        raise ValueError(f"reproduce paths that do not exist: {gone[:2]}")
    ep.write_text(text)


def cmd_promote_functions(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    sys.path.insert(0, str(ROOT / "tools"))
    import funcindex
    readable = funcindex.readable_functions()
    elf = elf_symbols()
    names, addrs, summ = db_index()
    stat = entry_statuses()
    cand = []
    for n in sorted(stat):
        if stat[n] != "hypothesis" or n not in elf:
            continue
        e = yaml.safe_load((DB / f"{n}.yaml").read_text())
        if e.get("kind") == "function":
            cand.append((n, e))
    tried = load_set(OUT / "promote-functions-tried.tsv") if not a.retry else set()
    work_items = [t for t in cand if t[0] not in tried and (not a.names or t[0] in a.names)]
    print(f"{len(cand)} hypothesis function entries; {len(work_items)} not tried yet")
    chosen = work_items[a.skip:a.skip + a.limit]
    if a.dry:
        return
    graph = asm_graph()
    ccom = c_function_comments()
    counts, lock, results = collections.Counter(), threading.Lock(), []
    queued = load_set(OUT / "queue.tsv")
    used = load_set(OUT / "queue.tsv", 1) | set(summ)

    def work(batch):
        if quota_out():
            return
        ctx = {}
        for n, e in batch:
            try:
                t, funcs = function_context(n, readable.get(n), graph, summ, ccom, elf)
            except Exception:  # noqa: BLE001
                continue
            nb = [f"- {c}: status {stat.get(c, 'no entry')}" for c in sorted(funcs)[:12]]
            ctx[n] = (t + "\nneighbour statuses:\n" + ("\n".join(nb) or "- none"), funcs,
                      [c for c in funcs if stat.get(c) in ("probable", "confirmed")])
        if not ctx:
            return
        prompt = "Check these functions. Context follows.\n\n" + "\n\n".join(ctx[n][0] for n, _ in batch if n in ctx)
        props = None
        for attempt in (1, 2):
            try:
                text, _ = ask(a.model, prompt, PFSYSTEM)
                props = {str(x.get("label")): x for x in parse_reply(text)}
                break
            except Exception:  # noqa: BLE001
                pass
        for n, e in batch:
            if n not in ctx:
                continue
            with lock:
                with open(OUT / "promote-functions-tried.tsv", "a") as f:
                    f.write(f"{n}\t{run_id}\n")
                p = (props or {}).get(n)
                reason = None
                funcs, good = ctx[n][1], ctx[n][2]
                if p is None:
                    reason = "no usable reply"
                elif p.get("holds") != "yes":
                    reason = f"model says {p.get('holds')}"
                elif p.get("name_fits") is False:
                    reason = "name does not fit: " + clean(p.get("name_problem"))[:80]
                elif re.search(r"Maybe|Probably|Unknown|Unk_", re.sub(r"^Proposed name: ", "", clean(e.get("summary"))).split(".")[0] + " " + n):
                    reason = "the name itself says it is a guess"
                else:
                    cited = [c for c in (p.get("cited_functions") or []) if isinstance(c, str)]
                    ev = [x for x in (p.get("evidence") or []) if isinstance(x, dict) and clean(x.get("detail"))]
                    if funcs and (not cited or any(c not in funcs for c in cited)):
                        reason = "cited functions are not neighbours"
                    elif not ev:
                        reason = "no evidence"
                    else:
                        # readable C is the evidence; without it, two probable neighbours that share a word with the meaning
                        mw = words_of(clean(p.get("meaning")) + " " + re.sub(r"^Proposed name: (\w+)\.", r"\1", clean(e.get("summary"))) + " " + n)
                        seen = set()
                        for c in good:
                            seen |= words_of(c + " " + summ.get(c, ""))
                        if n not in readable and (len(good) < 2 or not (mw & seen)):
                            reason = "lifted only and fewer than two probable neighbours sharing a word"
                        elif n in readable and funcs and good and not (mw & seen) and len(good) >= 2:
                            reason = "no probable neighbour shares a word with the meaning"
                        elif FUNC_PH.match(n) and not re.match(r"Proposed name: (\w+)\.", clean(e.get("summary"))):
                            reason = "placeholder without a proposed name"
                if reason:
                    counts["kept: " + reason.split(":")[0][:60]] += 1
                    results.append((n, "kept", reason))
                    continue
                m = re.match(r"Proposed name: (\w+)\.", clean(e.get("summary")))
                new_name = m[1] if m else None
                if new_name and (new_name in used and n not in queued):
                    counts["kept: proposed name already used"] += 1
                    results.append((n, "kept", "proposed name already used"))
                    continue
                try:
                    apply_function_promotion(n, e, p, run_id, readable.get(n))
                except Exception as ex:  # noqa: BLE001
                    counts["promotion failed"] += 1
                    results.append((n, "failed", str(ex)[:100]))
                    continue
                counts["promoted"] += 1
                if new_name and n not in queued:
                    used.add(new_name)
                    queued.add(n)
                    with open(OUT / "queue.tsv", "a") as f:
                        f.write(f"{n}\t{new_name}\n")
                    counts["queued"] += 1
                print(f"promoted {n}{' -> ' + new_name if new_name else ''}: {clean(p['meaning'])[:100]}", flush=True)

    batches = [chosen[i:i + a.per_call] for i in range(0, len(chosen), a.per_call)]
    t0 = time.monotonic()
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, batches))
    with open(OUT / "promote-functions-kept.tsv", "a") as f:
        for l, k, r in results:
            f.write(f"{l}\t{k}\t{r}\n")
    print(f"promote-functions {run_id}: looked at {len(chosen)}; {dict(counts)}; {time.monotonic() - t0:.0f}s wall")


# ── rewrite: hypothesis entries whose meaning a judge called partly right get a new one, from the code ──────

RWSYSTEM = """You write the meaning of a %(thing)s of a disassembly of Mega Man Battle Network 6 Falzar (GBA).
%(gets)s
Its current entry was judged only partly right or wrong: use it as a hint, not as a source. Write one plain line that says
what it is or does, in game terms where the context shows them and in plain technical terms where it does not. State only what
the code in the context does: which values it tests, reads and writes, what it calls, what it returns. When a purpose
is not shown, do not name one: "adds r1 to the word at +0x14 and returns the old value" is better than a guess. A name follows
the same rule. Every claim in the line is checked against the code afterwards by somebody else.

Reply with one JSON array and nothing else, one object per %(thing)s:
{"label": "sub_8001092", "meaning": "one line", "name": "camelCase name in the project's style, subsystem_first when known (battle_, chatbox_, sprite_, pet_, ...)",
 "evidence": [{"detail": "the instruction, C statement or neighbour that shows it, one or two sentences"}],
 "open_question": "what the context does not show, or empty"}
No em-dashes or en-dashes. Plain, short sentences. Escape double quotes inside strings."""
RW_GETS = {"function": "You get its readable C when there is some (a faithful rewrite that passed tests), its assembly, and its callers and\ncallees with their known meanings.",
           "data label": "You get its definition and size, the neighbouring labels, typed C declarations, and every place that uses it with the using\nfunction's known meaning and the assembly or C around the use."}


def cmd_rewrite(a) -> None:
    """New meanings for hypothesis entries, status unchanged: promote-functions / promote-data judge them in a call of their own."""
    import funcindex
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    names = [n for n in a.names or Path(a.names_file).read_text().split()][:a.limit]
    elf, stat = elf_symbols(), entry_statuses()
    _, _, summ = db_index()
    ccom = c_function_comments()
    readable = funcindex.readable_functions()
    ents = {n: yaml.safe_load((DB / f"{n}.yaml").read_text()) for n in names if stat.get(n) == "hypothesis"}
    funcs = [n for n, e in ents.items() if e.get("kind") == "function"]
    data = [n for n, e in ents.items() if e.get("kind") == "data"]
    graph = asm_graph() if funcs else None
    refs = index_references(set(data))
    defs, decls = data_defs(set(data)) | {l: w for l, w in all_data_labels().items() if l in set(data)}, typed_decls(set(data))
    asorted, _ = nm_sorted()
    used = load_set(OUT / "queue.tsv", 1) | set(summ)
    elf_funcs = {n for n in elf if n in stat or FUNC_PH.match(n)}
    cache: dict = {}
    counts, lock, written = collections.Counter(), threading.Lock(), []

    def context(n: str) -> str:
        if ents[n]["kind"] == "function":
            return function_context(n, readable.get(n), graph, summ, ccom, elf)[0]
        k = bisect_right(asorted, elf[n])
        return pd_context(n, defs[n], refs, summ, stat, ccom, cache, ents[n], asorted[k] - elf[n] if k < len(asorted) else 0, decls, elf_funcs)[0]

    def work(job: tuple[str, list[str]]) -> None:
        if quota_out():
            return
        thing, batch = job
        ctx = {}
        for n in batch:
            try:
                ctx[n] = context(n)
            except Exception:  # noqa: BLE001
                counts["no context"] += 1
        if not ctx:
            return
        props: dict = {}
        for _ in (1, 2):
            try:
                text, _u = ask(a.model, "Write the meanings of these. Context follows.\n\n" + "\n\n".join(ctx.values()), RWSYSTEM % {"thing": thing, "gets": RW_GETS[thing]})
                props = {str(x.get("label")): x for x in parse_reply(text)}
                break
            except Exception:  # noqa: BLE001
                pass
        for n in ctx:
            p = props.get(n) or {}
            meaning, base = clean(p.get("meaning")), str(p.get("name") or "")
            with lock:
                if not meaning:
                    counts["no usable reply"] += 1
                    continue
                e = ents[n]
                m = PLACEHOLDER.match(n) or FUNC_PH.match(n)
                new = ""
                if m and re.fullmatch(r"[A-Za-z][A-Za-z0-9_]{4,45}", base):
                    suffix = m[2].upper()
                    new = base if base.upper().endswith(suffix) else f"{base}_{suffix}"
                    if new in used and new != (re.match(r"Proposed name: (\w+)\.", clean(e.get("summary"))) or [0, ""])[1]:
                        new = ""
                old = re.sub(r"^Proposed name: \w+\. ?", "", clean(e.get("summary")))
                e["summary"] = (f"Proposed name: {new}. " if new else "") + meaning
                if old and not re.match(r"Unidentified|Code label|Named ", old):
                    e["details"] = (str(e["details"]).rstrip() + "\n" if e.get("details") else "") + f"Earlier reading by a model, judged not quite right: {old}"
                ev = [clean(x["detail"]) for x in p.get("evidence") or [] if isinstance(x, dict) and clean(x.get("detail"))]
                where = readable.get(n) or (rel(defs[n][0]) if n in defs else "")
                if ev:
                    e.setdefault("evidence", []).append({"method": "assembly-reading", "date": TODAY, "detail": " ".join(ev)[:900], **({"refs": [rel(Path(where)) if where.startswith("/") else where]} if where else {})})
                e["open_questions"] = [clean(p["open_question"])] if clean(p.get("open_question")) else []
                e.setdefault("changes", []).append({"date": TODAY, "what": "meaning rewritten from the code; status unchanged", "where": f"recomp (the commit of tools/name_data.py rewrite {run_id}, {a.model})",
                                                    "tool": "tools/name_data.py rewrite"})
                (DB / f"{n}.yaml").write_text(yaml.safe_dump(e, sort_keys=False, width=100, allow_unicode=True))
                written.append(n)
                counts["rewritten"] += 1

    jobs = [(t, l[i:i + a.per_call]) for t, l in (("function", funcs), ("data label", data)) for i in range(0, len(l), a.per_call)]
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, jobs))
    if a.out:
        Path(a.out).write_text("\n".join(written) + "\n")
    print(f"rewrite {run_id}: {len(names)} asked, {dict(counts)}")


# ── promote-data: hypothesis data entries (placeholder or named) re-judged with the uses known now ───────

PDSYSTEM = PSYSTEM.replace(
    "Answer \"yes\" only when what the using functions do",
    "You also get the label's type and size, typed C declarations of it, and, for a pointer table, the status of the\n"
    "functions it points to. Answer \"yes\" only when at least two independent uses (two different using functions, or\n"
    "one using function plus a table of probable functions) agree with the meaning, and what they do").replace(
    '"cited_functions": ["using functions from the context that show it"],',
    '"cited_functions": ["at least two using functions from the context that show it"],')


def data_defs(wanted: set[str]) -> dict[str, tuple[Path, int]]:
    out = {}
    for p in sorted((BN6F / "data").rglob("*.s")):
        for i, line in enumerate(p.read_text(errors="replace").splitlines()):
            m = LABEL_DEF.match(line)
            if m and line.startswith(m[1] + "::") and m[1] in wanted and m[1] not in out:
                out[m[1]] = (p, i)
    return out


def typed_decls(wanted: set[str]) -> dict[str, list[str]]:
    out: dict[str, list[str]] = collections.defaultdict(list)
    for d in (ROOT / "cport" / "include", BN6F / "include"):
        for p in sorted(d.rglob("*.h")):
            for line in p.read_text(errors="replace").splitlines():
                if "(" in line.split(";")[0] and "extern" not in line:
                    continue
                for t in TOKEN.findall(line):
                    if t in wanted and len(out[t]) < 3:
                        out[t].append(f"{p.name}: {line.strip()[:140]}")
    return out


def table_targets(where, elf_funcs, cache) -> list[str]:
    p, i = where
    lines = read_lines(p, cache)
    out, j = [], i + 1
    while j < len(lines) and not LABEL_DEF.match(lines[j]) and len(out) < 24:
        m = re.match(r"\s*\.(?:word|4byte|long)\s+(.*)", lines[j])
        if m:
            for t in re.split(r"[,\s]+", strip_asm_comment(m[1]).strip()):
                if t in elf_funcs and t not in out:
                    out.append(t)
        j += 1
    return out


def pd_context(l, where, refs, summ, stat, ccom, cache, e, size, decls, elf_funcs):
    text, funcs, good = promote_context(l, where, refs, summ, stat, ccom, cache, e)
    tg = table_targets(where, elf_funcs, cache)
    extra = [f"type and size: {size} bytes from the symbol table to the next symbol"]
    if decls.get(l):
        extra.append("typed C declarations: " + " | ".join(decls[l]))
    if tg:
        extra.append("functions it points to: " + "; ".join(f"{t} ({stat.get(t, 'no entry')}; {summ.get(t, '')[:100]})" for t in tg[:10]))
    return text + "\n" + "\n".join(extra), funcs, good, [t for t in tg if stat.get(t) in ("probable", "confirmed")]


def failed_names() -> dict[str, str]:
    f = OUT / "failed.tsv"
    return {x.split("\t")[0]: x.split("\t")[1] for x in f.read_text().splitlines() if x.count("\t") >= 1} if f.exists() else {}


def pd_checks(l, e, p, funcs, good, ptargets, stat, summ, ccom, size):
    if p.get("holds") != "yes":
        return f"model says {p.get('holds')}"
    cited = list(dict.fromkeys(c for c in (p.get("cited_functions") or []) if isinstance(c, str)))
    if any(c not in funcs for c in cited):
        return "cited functions are not referencers"
    uses = len(cited) + (1 if len(ptargets) >= 2 else 0)
    if uses < 2:
        return "fewer than two independent uses"
    gc = [c for c in cited if stat.get(c) in ("probable", "confirmed")]
    if not gc and len(ptargets) < 2:
        return "no cited function has a probable or confirmed entry"
    mw = words_of(clean(p.get("meaning")) + " " + re.sub(r"^Proposed name: (\w+)\.", r"\1", clean(e.get("summary"))))
    seen = set()
    for f in gc + ptargets:
        seen |= words_of(f + " " + summ.get(f, "") + " " + ccom.get(f, ""))
    if not (mw & seen):
        return "no probable user's name or summary shares a word with the meaning"
    if re.search(r"\b(maybe|unknown|unclear|guess)\b", clean(p.get("meaning")).lower()):
        return "the meaning is itself a guess"
    es, ec = p.get("element_size"), p.get("element_count")
    if isinstance(es, int) and isinstance(ec, int) and es > 0 and ec > 0 and size:
        if abs(es * ec - size) > 4 and not (size % es == 0 and es * ec <= size):
            return f"size mismatch: {ec} x {es} = {es * ec} bytes, the block is {size}"
    return None


def cmd_promote_data(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    elf = elf_symbols()
    names, addrs, summ = db_index()
    stat = entry_statuses()
    hyp = []
    for pth in DB.glob("*.yaml"):
        if stat.get(pth.stem) == "hypothesis" and pth.stem in elf and re.search(r"^kind: data", pth.read_text(), re.M):
            hyp.append(pth.stem)
    defs = data_defs(set(hyp))
    cand = [(l, yaml.safe_load((DB / f"{l}.yaml").read_text())) for l in sorted(hyp) if l in defs]
    refs = index_references({l for l, _ in cand})
    elf_funcs = {n for n in elf if n in stat or FUNC_PH.match(n)}
    ccom = c_function_comments()
    asorted, byaddr = nm_sorted()
    cache: dict = {}

    def size_of(l):
        k = bisect_right(asorted, elf[l])
        return (asorted[k] - elf[l]) if k < len(asorted) else 0
    fails = failed_names()
    work_items = []
    for l, e in cand:
        funcs = {fn for _, _, fn in refs.get(l, []) if fn}
        tg = [t for t in table_targets(defs[l], elf_funcs, cache) if stat.get(t) in ("probable", "confirmed")]
        if (len(funcs) >= 2 and any(stat.get(f) in ("probable", "confirmed") for f in funcs)) or len(tg) >= 2:
            work_items.append((l, e))
        elif a.single_user and len(funcs) == 1 and all(stat.get(f) in ("probable", "confirmed") and f in ccom for f in funcs):
            # one user, but a probable one with readable C whose comment says what it does with the label
            work_items.append((l, e))
    work_items.sort(key=lambda t: (t[0] not in fails, -len({fn for _, _, fn in refs[t[0]]}), elf[t[0]]))
    tried = load_set(OUT / "promote-data-tried.tsv") if not a.retry else set()
    work_items = [t for t in work_items if t[0] not in tried and (not a.names or t[0] in a.names)]
    print(f"{len(cand)} hypothesis data entries with a definition; {len(work_items)} with two possible uses and a probable user, not tried yet")
    chosen = work_items[a.skip:a.skip + a.limit]
    if a.dry:
        return
    decls = typed_decls({l for l, _ in chosen})
    used = load_set(OUT / "queue.tsv", 1) | set(summ)
    queued = load_set(OUT / "queue.tsv")
    counts, lock, results = collections.Counter(), threading.Lock(), []

    def work(batch):
        if quota_out():
            return
        ctx = {l: pd_context(l, defs[l], refs, summ, stat, ccom, cache, e, size_of(l), decls, elf_funcs) for l, e in batch}
        prompt = "Check these labels. Context follows.\n\n" + "\n\n".join(ctx[l][0] for l, _ in batch)
        props = None
        for attempt in (1, 2):
            try:
                text, _ = ask(a.model, prompt, PDSYSTEM)
                props = {str(x.get("label")): x for x in parse_reply(text)}
                break
            except Exception:  # noqa: BLE001
                pass
        for l, e in batch:
            with lock:
                p = (props or {}).get(l)
                if p is None:
                    counts["no usable reply"] += 1
                    continue
                with open(OUT / "promote-data-tried.tsv", "a") as f:
                    f.write(f"{l}\t{run_id}\n")
                reason = pd_checks(l, e, p, ctx[l][1], ctx[l][2], ctx[l][3], stat, summ, ccom, size_of(l))
                if reason:
                    counts["kept: " + reason.split(":")[0].split(" (")[0][:60]] += 1
                    results.append((l, "kept", reason))
                    continue
                new_name = None
                if PLACEHOLDER.match(l):
                    m = re.match(r"Proposed name: (\w+)\.", clean(e.get("summary")))
                    if m:
                        new_name = m[1]
                    elif l in fails:
                        new_name = fails[l]
                    elif clean(p.get("name")):
                        q = {**p, "decision": "name", "status": "probable", "keep_suffix": bool(p.get("keep_suffix", True))}
                        r, nm = check_proposal(l, q, ctx[l][1], used | load_set(OUT / "queue.tsv", 1))
                        new_name = None if r else nm
                    if new_name and new_name in used and l not in queued and new_name not in fails.values():
                        counts["kept: proposed name already used"] += 1
                        results.append((l, "kept", "proposed name already used"))
                        continue
                try:
                    apply_promotion(l, elf[l], defs[l], e, p, run_id, size_of(l), new_name, tool="promote-data")
                except Exception as ex:  # noqa: BLE001
                    counts["promotion failed"] += 1
                    results.append((l, "failed", str(ex)[:100]))
                    continue
                counts["promoted"] += 1
                if new_name:
                    used.add(new_name)
                    if l in fails:   # the loop skips labels in failed.tsv; the entry is probable now, so let it retry
                        ft = OUT / "failed.tsv"
                        keep = [x for x in ft.read_text().splitlines() if x.split("\t")[0] != l]
                        ft.write_text("".join(x + "\n" for x in keep))
                        counts["retried after failed"] += 1
                    if l not in queued:
                        queued.add(l)
                        with open(OUT / "queue.tsv", "a") as f:
                            f.write(f"{l}\t{new_name}\n")
                    counts["renames queued"] += 1
                print(f"promoted {l}{' -> ' + new_name if new_name else ''}: {clean(p['meaning'])[:100]}", flush=True)

    batches = [chosen[i:i + a.per_call] for i in range(0, len(chosen), a.per_call)]
    t0 = time.monotonic()
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, batches))
    with open(OUT / "promote-data-kept.tsv", "a") as f:
        for l, k, r in results:
            f.write(f"{l}\t{k}\t{r}\n")
    print(f"promote-data {run_id}: looked at {len(chosen)}; {dict(counts)}; {time.monotonic() - t0:.0f}s wall")


# ── fields: entries for the named struct fields of bn6f/include/structs ──────────────────────────────────

FIELD_LINE = re.compile(r"^\s*(u0|u8|u16|u32)\s+(\w+)\b[^\n]*?//[^\n]*?loc=(0x[0-9a-fA-F]+)", re.M)
FIELD_LINE2 = re.compile(r"^\s*(u0|u8|u16|u32)\s+(\w+)\b[^\n]*$", re.M)
FIELD_PH = re.compile(r"(Unk|unk)_?[0-9a-fA-F]{2,3}\b")
SIZES = {"u0": 0, "u8": 1, "u16": 2, "u32": 4}

FIELDSYSTEM = """You document one field of a data structure of Mega Man Battle Network 6 Falzar (GBA, ARM/Thumb assembly).
The field already has a name. You get the structure, the field's offset and size, and the places that use it (the
using function with its known meaning, and the assembly around the use, where the field appears as oStruct_Field in
a load or store). Say what the field holds, in game terms, from how the code reads and writes it. Never invent facts
that are not in the context.

Reply with one JSON array and nothing else, one object per field, in this form:
{"label": "STRUCT.FIELD", "meaning": "one plain line, no dashes", "users_agree": true,
 "cited_functions": ["using functions from the context that show this"],
 "evidence": [{"detail": "how a using function reads or writes the field, one or two sentences"}],
 "name_fits": true, "name_problem": "", "open_question": "what is still unknown, or empty"}
users_agree is true only when at least two different using functions treat the field the same way.
No em-dashes or en-dashes. Plain, short sentences. Escape double quotes inside strings."""


def parse_structs(placeholders: bool = False) -> list[dict]:
    """Every named u0/u8/u16/u32 field: {struct, prefix, field, offset, size, file, sym}; placeholders=True also
    the Unk_xx ones (marked "placeholder")."""
    out = []
    for p in sorted((BN6F / "include" / "structs").glob("*.inc")):
        text = re.sub(r"/\*.*?\*/", "", p.read_text(errors="replace"), flags=re.S)       # a macro in a comment declares nothing
        prefixes: dict[str, str] = {}
        for mac, pre in re.findall(r"def_struct_offsets\s+(\w+),\s*(\w+)", text):
            prefixes.setdefault(mac, pre)
        for mac, pre in re.findall(r"^\s*(\w+_struct)\s+(o\w+),\s*offset_struct_entry", text, re.M):
            prefixes.setdefault(mac, pre)
        for mm in re.finditer(r"^\s*\.macro\s+(\w+)\b(.*?)^\s*\.endm", text, re.M | re.S):
            macro, body = mm[1], mm[2]
            prefix = prefixes.get(macro)
            if not prefix:
                continue
            for m in FIELD_LINE.finditer(body):
                ph = bool(FIELD_PH.search(m[2]))
                if ph and not placeholders:
                    continue
                out.append({"struct": prefix[1:], "prefix": prefix, "field": m[2], "offset": int(m[3], 16), "size": SIZES[m[1]],
                            "file": rel(p), "sym": f"{prefix}_{m[2]}", "placeholder": ph})
    return out


def cmd_fields(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    fl = parse_structs()
    by = collections.defaultdict(list)
    for f in fl:
        by[f["field"]].append(f)
    names, addrs, summ = db_index()
    dups = {n: v for n, v in by.items() if len(v) > 1}
    todo = [v[0] for n, v in by.items() if len(v) == 1 and n not in names]
    print(f"{len(fl)} named fields (u0/u8/u16/u32) in {len(by)} distinct names; {len(dups)} names occur in more than one struct "
          f"({sum(len(v) for v in dups.values())} fields, reported not written); {len(todo)} unique names without an entry")
    with open(OUT / "fields-duplicates.tsv", "w") as f:
        for n, v in sorted(dups.items()):
            f.write(f"{n}\t" + ", ".join(x["sym"] for x in v) + "\n")
    if a.dry:
        return
    todo = todo[:a.limit]
    wanted = {f["sym"] for f in todo}
    refs = index_references(wanted)
    ccom = c_function_comments()
    cache: dict = {}
    stat = entry_statuses()
    counts, lock = collections.Counter(), threading.Lock()

    def ctx_of(f) -> tuple[str, set[str]]:
        sites = refs.get(f["sym"], [])
        funcs = list(dict.fromkeys(fn for _, _, fn in sites if fn))
        out = [f"### {f['struct']}.{f['field']}", f"struct {f['struct']} (bn6f/include/structs, {f['file']}); offset 0x{f['offset']:x}; size {f['size']} byte(s); "
               f"{len(sites)} lines use {f['sym']}"]
        per, shown = collections.Counter(), 0
        for p, i, fn in sites:
            if shown >= 10 or per[fn] >= 2:
                continue
            per[fn] += 1
            shown += 1
            out.append(f"- in {fn or '(top level)'} [{rel(p)}:{i + 1}] {summ.get(fn, '(no description)')[:150]}")
            out.append("    " + snippet(p, i, f["sym"], cache))
        return "\n".join(out), set(funcs)

    def entry_for(f, model, funcs, nsites) -> str:
        grep = f"grep -rnwE --include='*.s' --include='*.inc' '{f['sym']}' bn6f | grep -v '// symdb:'"
        o = sh(grep).splitlines()
        files = sorted({x.split(":", 1)[0] for x in o})
        result = (f"{len(o)} lines in {len(files)} files: " + ", ".join(files[:4]) + (f", and {len(files) - 4} more" if len(files) > 4 else "")) if o else "no lines"
        dgrep = f"grep -n -E '(u0|u8|u16|u32)[[:space:]]+{f['field']}[[:space:]].*loc=0x{f['offset']:x}$' {f['file']}"
        dout = sh(dgrep).splitlines()
        ev = [{"method": "data-inspection", "date": TODAY,
               "detail": f"{f['sym']} is a {f['size']}-byte field at offset 0x{f['offset']:x} of struct {f['struct']}.",
               "refs": [f["file"]], "reproduce": dgrep, "result": " / ".join(x.strip()[:80] for x in dout[:2]) or "no match"},
              {"method": "caller-analysis", "date": TODAY,
               "detail": (f"{nsites} lines in bn6f and cport/src/game use it, from " + ", ".join(sorted(funcs)[:6]) + (", ..." if len(funcs) > 6 else "") + ".") if nsites else "No line of bn6f or the readable C uses it by name.",
               "reproduce": grep, "result": result}]
        status = "hypothesis"
        oq = []
        if model:
            for e in model.get("evidence") or []:
                if isinstance(e, dict) and clean(e.get("detail")):
                    ev.append({"method": "caller-analysis", "date": TODAY, "detail": clean(e["detail"])})
            cited = [c for c in (model.get("cited_functions") or []) if isinstance(c, str)]
            if model.get("users_agree") is True and len(set(cited) & funcs) >= 2 and len(funcs) >= 3 and model.get("name_fits") is not False:
                status = "probable"
            if clean(model.get("open_question")):
                oq.append(clean(model["open_question"]))
            if model.get("name_fits") is False:
                oq.insert(0, f"The name may be wrong: {clean(model.get('name_problem')) or 'it does not match the uses'}")
        else:
            oq.append("Nothing uses it by name; a user would settle what it holds." if not nsites else "The model gave no usable description; the using functions would settle it.")
        summary = clean(model["meaning"]) if model and clean(model.get("meaning")) else f"Field {f['field']} of struct {f['struct']} ({f['size']} byte(s) at 0x{f['offset']:x}); meaning not yet established."
        entry = {"name": f["field"], "address": f"0x{f['offset']:x}", "kind": "struct-field", "status": status, "summary": summary,
                 "struct": f["struct"], "offset": f"0x{f['offset']:x}", "size": f["size"], "evidence": ev}
        if oq:
            entry["open_questions"] = oq
        entry["sources"] = [f"tools/name_data.py fields {run_id} (grep of {f['sym']} in bn6f and cport/src/game; claude haiku description)"]
        (DB / f"{f['field']}.yaml").write_text(yaml.safe_dump(entry, sort_keys=False, width=100, allow_unicode=True))
        return status

    def work(batch):
        if quota_out():
            return
        ctx = {f["sym"]: ctx_of(f) for f in batch}
        used_ctx = [f for f in batch if refs.get(f["sym"])]
        props = {}
        if used_ctx:
            prompt = "Document these fields. Context follows.\n\n" + "\n\n".join(ctx[f["sym"]][0] for f in used_ctx)
            for attempt in (1, 2):
                try:
                    text, _ = ask(a.model, prompt, FIELDSYSTEM)
                    props = {str(x.get("label")): x for x in parse_reply(text)}
                    break
                except Exception:  # noqa: BLE001
                    pass
        for f in batch:
            with lock:
                p = props.get(f"{f['struct']}.{f['field']}")
                funcs = ctx[f["sym"]][1]
                if p is not None:
                    cited = [c for c in (p.get("cited_functions") or []) if isinstance(c, str)]
                    if not clean(p.get("meaning")) or any(c not in funcs for c in cited):
                        counts["model text dropped"] += 1
                        p = None
                try:
                    st = entry_for(f, p, funcs, len(refs.get(f["sym"], [])))
                except Exception as e:  # noqa: BLE001
                    counts["entry not written"] += 1
                    continue
                counts[st + (" (model)" if p else " (mechanical)")] += 1
                with open(OUT / "processed.tsv", "a") as fh:
                    fh.write(f"{f['field']}\tfields-{run_id}\n")

    batches = [todo[i:i + a.per_call] for i in range(0, len(todo), a.per_call)]
    t0 = time.monotonic()
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, batches))
    print(f"fields {run_id}: {len(todo)} fields; {dict(counts)}; {time.monotonic() - t0:.0f}s wall")


def cmd_functions(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    sys.path.insert(0, str(ROOT / "tools"))
    import funcindex
    readable = funcindex.readable_functions()
    elf = elf_symbols()
    processed = set() if a.retry else load_set(OUT / "processed.tsv")
    if a.names:
        cand = list(a.names)
    elif a.lifted:
        units = funcindex.unit_ranges(funcindex.LIFTED_DIR)
        have = {p.stem for p in DB.glob("*.yaml")}
        cand = sorted((n for n in units if FUNC_PH.match(n) and n not in readable and n not in have),
                      key=lambda n: int(FUNC_PH.match(n)[2], 16))
    elif a.all_readable:
        cand = sorted((n for n in readable if FUNC_PH.match(n)), key=lambda n: int(FUNC_PH.match(n)[2], 16))
    else:
        sys.exit("give NAME... or --all-readable or --lifted")
    names, addrs, summ = db_index()
    keep, skipped = [], collections.Counter()
    for n in cand:
        if (n not in readable and not a.lifted) or not FUNC_PH.match(n) or n not in elf:
            skipped["not a readable placeholder function of the ELF"] += 1
        elif n in processed:
            skipped["already processed"] += 1
        elif n in names and (DB / f"{n}.yaml").read_text().count("Proposed name:") and \
                re.search(r"^summary: '?Proposed name:", (DB / f"{n}.yaml").read_text(), re.M):
            skipped["entry already proposes a name"] += 1
        else:
            keep.append(n)
    chosen = keep[:a.limit]
    print(f"{len(cand)} candidates, skipped {dict(skipped)}; running {len(chosen)}")
    if a.dry:
        return
    graph = asm_graph()
    ccom = c_function_comments()
    ctx = {}
    for n in chosen:
        try:
            ctx[n] = function_context(n, readable.get(n), graph, summ, ccom, elf)
        except Exception as e:  # noqa: BLE001
            with open(OUT / "dropped.tsv", "a") as f:
                f.write(f"{n}\tno context: {e!r}\n")
    chosen = [n for n in chosen if n in ctx]
    examples = ", ".join(sorted(n for n in names if re.search(r"_[0-9A-F]{6,7}$", n) and not FUNC_PH.match(n)
                                and (DB / f"{n}.yaml").read_text().find("kind: function") >= 0)[::37][:40])
    used = set(summ)
    counts, dropped, rows = collections.Counter(), [], []
    lock = threading.Lock()

    def work(batch: list[str]) -> None:
        if quota_out():
            return
        prompt = ("Existing named functions of this project, for the style: " + examples + "\n\nName these functions. Context follows.\n\n"
                  + "\n\n".join(ctx[n][0] for n in batch))
        props = None
        for attempt in (1, 2):
            try:
                text, _ = ask(a.model, prompt, FSYSTEM)
                props = {str(x.get("label")): x for x in parse_reply(text)}
                break
            except Exception as e:  # noqa: BLE001
                err = str(e)[:120]
        for n in batch:
            with lock:
                with open(OUT / "processed.tsv", "a") as f:
                    f.write(f"{n}\tfunctions-{run_id}\n")
                if props is None:
                    counts["call failed"] += 1
                    dropped.append((n, f"call failed: {err}"))
                    continue
                p = props.get(n)
                if p is None:
                    counts["no proposal in reply"] += 1
                    dropped.append((n, "no proposal in reply"))
                    continue
                p["_model"] = a.model
                if n not in readable:
                    p["status"] = "hypothesis"   # lifted only: nothing but the assembly and the neighbours to go on
                suffix = FUNC_PH.match(n)[2]
                base = str(p.get("name") or "").strip()
                if base.upper().endswith("_" + suffix):
                    base = base[: -len(suffix) - 1]
                p["name"], p["keep_suffix"] = base, False
                used_now = used | load_set(OUT / "queue.tsv", 1)
                reason, name = check_proposal(n, {**p, "keep_suffix": False}, ctx[n][1], used_now)
                if not reason:
                    name = f"{base}_{suffix}"
                    if name in used_now or name in all_identifiers():
                        reason = "name already used"
                if not reason and not ctx[n][1]:
                    pass
                if reason:
                    counts[reason.split(":")[0].split(" [")[0]] += 1
                    dropped.append((n, f"{reason} ({name or p.get('name')})"))
                    continue
                used.add(name)
                try:
                    write_function_entry(n, name, elf[n], p, readable.get(n), run_id, ctx[n][1])
                except Exception as e:  # noqa: BLE001
                    counts["entry not written"] += 1
                    dropped.append((n, f"entry not written: {str(e)[:100]}"))
                    continue
                st = p["status"]
                counts[st] += 1
                ep = yaml.safe_load((DB / f"{n}.yaml").read_text())   # write_function_entry checked it parses
                if st == "probable" and ep.get("status") in ("confirmed", "probable"):
                    rows.append((n, name))
                    with open(OUT / "queue.tsv", "a") as f:
                        f.write(f"{n}\t{name}\n")
                print(f"{st[:4]} {n} -> {name}: {clean(p['meaning'])[:100]}", flush=True)

    batches = [chosen[i:i + a.per_call] for i in range(0, len(chosen), a.per_call)]
    t0 = time.monotonic()
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, batches))
    with open(OUT / "dropped.tsv", "a") as f:
        for l, r in dropped:
            f.write(f"{l}\t{r}\n")
    print(f"functions {run_id}: ran {len(chosen)}; probable {counts['probable']}, hypothesis {counts['hypothesis']}; queue rows {len(rows)}; "
          f"dropped {dict((k, v) for k, v in counts.items() if k not in ('probable', 'hypothesis'))}; {time.monotonic() - t0:.0f}s wall")


# ── rest: placeholder labels of bn6f/data that fill never reached (local labels, code labels, skipped ones) ──

DATA_PH = re.compile(r"^(byte|hword|word|dword|off|unk|stru|jt|a|asc|loc|sub)_[0-9A-Fa-f]{5,}$")   # north_star.DATA_PLACEHOLDER


def all_data_labels() -> dict[str, tuple[Path, int]]:
    """Every label (global `::` or local `:`) defined in bn6f/data -> (file, 0-based line of its first definition)."""
    out = {}
    for p in sorted((BN6F / "data").rglob("*.s")):
        for i, line in enumerate(p.read_text(errors="replace").splitlines()):
            m = LABEL_DEF.match(line)
            if m and m[1] not in out:
                out[m[1]] = (p, i)
    return out


def enclosing_routine(where) -> tuple[str, int]:
    """(name, 1-based line) of the nearest thumb_func_start or thumb_local_start routine label above a code label."""
    lines = read_lines(where[0], {})
    for k in range(where[1] - 1, max(-1, where[1] - 4000), -1):
        m = FUNC_START.match(lines[k])
        if m:
            return m[1], k + 1
        if LOCAL_START.match(lines[k]):
            for j in range(k + 1, min(len(lines), k + 4)):
                d = LABEL_DEF.match(lines[j])
                if d:
                    return d[1], j + 1
    return "", 0


def write_code_label_entry(label, addr, where, refs, run_id) -> None:
    """A mechanical hypothesis entry for a sub_ label inside a data file (code the disassembler put there). A loc_
    label is a branch target inside a routine and gets no entry (user, 2026-12-24)."""
    dfile = rel(where[0])
    routine, rline = enclosing_routine(where)
    funcs = list(dict.fromkeys(fn for _, _, fn in refs if fn and fn != label))
    grep = f"grep -rnwE --include='*.s' --include='*.inc' '{label}' bn6f | grep -v '// symdb:'"
    out = sh(grep).splitlines()
    files = sorted({l.split(":", 1)[0] for l in out})
    result = f"{len(out)} lines in {len(files)} files: " + ", ".join(files[:4]) + (f", and {len(files) - 4} more" if len(files) > 4 else "")
    dgrep = f"grep -n -B3 -A6 -E '^{label}::?' {dfile}"
    dres = "definition and lines around it: " + " / ".join(re.sub(r"^\d+[:-]", "", x).strip()[:50] for x in sh(dgrep).splitlines()[:6])
    sub = label.startswith("sub_")
    where_txt = (f"inside the routine {routine} (starts at {dfile}:{rline})" if routine and routine != label else "at the start of a routine")
    facts = f"{label} sits at 0x{addr:08X} in {dfile}, {where_txt}. It is " + ("a routine entry" if sub else "a branch or entry label of that routine") + "."
    ev = [{"method": "assembly-reading", "date": TODAY, "detail": facts, "refs": [dfile], "reproduce": dgrep, "result": dres},
          {"method": "caller-analysis", "date": TODAY,
           "detail": (f"{len(refs)} reference lines name it, from " + ", ".join(funcs[:6]) + (", ..." if len(funcs) > 6 else "") + "."
                      if refs else "No other line of bn6f names it."), "reproduce": grep, "result": result}]
    entry = {"name": label, "address": f"0x{addr:08X}", "kind": "function" if sub else "data", "status": "hypothesis",
             "summary": f"Code label {where_txt}; no meaning recorded yet.", "evidence": ev,
             "open_questions": [f"What {routine or label} does; its entry would settle this label."],
             "sources": [f"tools/name_data.py fill-rest {run_id} (mechanical facts only; no model, no name proposed)"]}
    (DB / f"{label}.yaml").write_text(yaml.safe_dump(entry, sort_keys=False, width=100, allow_unicode=True))


def cmd_fill_rest(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    labels = all_data_labels()
    elf = elf_symbols()
    names, addrs, summ = db_index()
    cand = [l for l in labels if DATA_PH.match(l) and not l.startswith("loc_") and l not in names and l in elf and elf[l] not in addrs and (elf[l] | 1) not in addrs]
    print(f"{len(cand)} placeholder labels with no entry (not covered by another entry's address)")
    cand = cand[:a.limit]
    if a.dry:
        return
    refs = index_references(set(cand))
    asorted, byaddr = nm_sorted()
    counts = collections.Counter()
    for l in cand:
        try:
            if l.startswith("sub_"):
                write_code_label_entry(l, elf[l], labels[l], refs.get(l, []), run_id)
                counts["code label"] += 1
            else:
                write_unnamed_entry(l, elf[l], labels[l], refs.get(l, []), summ, asorted, byaddr, None, run_id)
                counts["data label"] += 1
        except Exception as e:  # noqa: BLE001
            counts["failed"] += 1
            print(f"failed {l}: {str(e)[:100]}")
    print(f"fill-rest {run_id}: {dict(counts)}")


# ── document-data: named labels of bn6f/data with no entry (names from the original disassembly) ──────────────

DSYSTEM = """You check the name of a data label of a disassembly of Mega Man Battle Network 6 Falzar (GBA). The name already
exists in the project (it is not yours to change). You get the label's definition (its directives or macros), its size, the
neighbouring labels and every place that uses it: the using function with its known meaning and the assembly around the use.
Decide whether the name fits what the data is and how it is used. Answer "yes" only when the definition or the uses show
that the data is what the name says (for example the body is made of cutscene-script macros and the name says cutscene
script, or a using function indexes it as the name says). Answer "partly" when the name is about right but too specific or
too general, and say what it is. Answer "no" when the context contradicts the name or shows nothing about it.
Never claim more than the context shows.

Reply with one JSON array and nothing else, one object per label:
{"label": "ccs_8091CFE", "fits": "yes" | "partly" | "no", "meaning": "what the data is, one plain line",
 "cited_functions": ["using functions from the context that show it, may be empty"],
 "evidence": [{"kind": "caller-analysis" | "data-inspection", "detail": "what in the definition or in a use shows it, one or two sentences"}],
 "open_question": "what is still unknown, or empty"}
No em-dashes or en-dashes. Plain, short sentences. Escape double quotes inside strings."""


def write_named_entry(l, addr, where, p, funcs, run_id, status) -> None:
    dfile = rel(where[0])
    grep = f"grep -rnwE --include='*.s' --include='*.inc' '{l}' bn6f | grep -v '// symdb:'"
    out = sh(grep).splitlines()
    files = sorted({x.split(":", 1)[0] for x in out})
    result = (f"{len(out)} lines in {len(files)} files: " + ", ".join(files[:4]) + (f", and {len(files) - 4} more" if len(files) > 4 else "")
              + ("; referenced from " + ", ".join(sorted(funcs)[:5]) if funcs else "; line 1 is the definition"))
    dgrep = f"grep -n -A8 -E '^{l}::?' {dfile}"
    dres = "definition and first lines: " + " / ".join(re.sub(r"^\d+[:-]", "", x).strip()[:60] for x in sh(dgrep).splitlines()[:5])
    ev = []
    for e in p.get("evidence") or []:
        if isinstance(e, dict) and clean(e.get("detail")):
            kind = e.get("kind") if e.get("kind") in ("caller-analysis", "data-inspection") else "data-inspection"
            ev.append({"method": kind, "date": TODAY, "detail": clean(e["detail"]), "refs": [dfile]})
    ci = next((e for e in ev if e["method"] == "caller-analysis"), None)
    di = next((e for e in ev if e["method"] == "data-inspection"), None)
    if ci is None:
        ci = {"method": "caller-analysis", "date": TODAY, "detail": f"Uses of {l}: " + (", ".join(sorted(funcs)[:5]) if funcs else "only its definition and pointer tables name it") + ".", "refs": [dfile]}
        ev.append(ci)
    ci["reproduce"], ci["result"] = grep, result
    if di is None:
        di = {"method": "data-inspection", "date": TODAY, "detail": "Definition read: " + content_note(*where) + ".", "refs": [dfile]}
        ev.append(di)
    di["reproduce"], di["result"] = dgrep, dres
    entry = {"name": l, "address": f"0x{addr:08X}", "kind": "data", "status": status, "summary": clean(p["meaning"]), "evidence": ev}
    oq = [clean(p["open_question"])] if clean(p.get("open_question")) else []
    if status == "hypothesis":
        oq.insert(0, f"Whether the name fits: the check said {p.get('fits')}.")
    if oq:
        entry["open_questions"] = oq
    entry["sources"] = [f"tools/name_data.py document-data {run_id} (claude {p.get('_model', 'haiku')}; nothing run, so at most probable)"]
    (DB / f"{l}.yaml").write_text(yaml.safe_dump(entry, sort_keys=False, width=100, allow_unicode=True))


MNEMONIC = re.compile(r"^(push|pop|ldr[bh]?|ldrs[bh]|str[bh]?|mov[s]?|add[s]?|sub[s]?|cmp|cmn|bl|bx|b|b[a-z]{2}|lsl[s]?|lsr[s]?|asr[s]?|mul[s]?|"
                      r"and[s]?|orr[s]?|eor[s]?|bic[s]?|tst|neg[s]?|mvn[s]?|ldmia|stmia|nop|svc|swi|ror[s]?|adc[s]?|sbc[s]?)\b")


PREFIX_ALIAS = {"ccs": "cutscene camera", "cs": "cutscene", "ts": "text script"}


def name_fits_words(label: str, meaning: str) -> bool:
    """The meaning mentions what the name says: a name word (camelCase split, or the run-together prefix such as
    cutscenescript) is inside the meaning, or a meaning word is inside the prefix, or the prefix has a known alias."""
    low = re.sub(r"[^a-z]", "", meaning.lower())
    prefix = re.split(r"_|\d", label, maxsplit=1)[0].lower()
    if prefix and prefix in PREFIX_ALIAS:
        return all(w in meaning.lower() for w in PREFIX_ALIAS[prefix].split())
    if words_of(label) & words_of(meaning):
        return True
    if any(len(w) >= 4 and w in low for w in words_of(label) | {prefix}):
        return True
    return any(len(w) >= 5 and w in prefix for w in words_of(meaning))


def code_labels() -> set[str]:
    """Labels of bn6f/data whose definition starts with an instruction (or follows thumb_func_start/thumb_local_start):
    routines and labels inside them, not data. (nm marks the whole ROM as text, so the ELF type cannot tell.)"""
    out = set()
    for p in sorted((BN6F / "data").rglob("*.s")):
        lines = p.read_text(errors="replace").splitlines()
        for i, line in enumerate(lines):
            m = LABEL_DEF.match(line)
            if not m:
                continue
            if i and (FUNC_START.match(lines[i - 1]) or LOCAL_START.match(lines[i - 1])):
                out.add(m[1])
                continue
            j = i + 1
            while j < len(lines) and (not lines[j].strip() or lines[j].lstrip().startswith("//")):
                j += 1
            if j < len(lines) and MNEMONIC.match(lines[j].strip()):
                out.add(m[1])
    return out


def cmd_document_data(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    labels = all_data_labels()
    elf = elf_symbols()
    names, addrs, summ = db_index()
    done = load_set(OUT / "document-data-tried.tsv")
    code = code_labels()
    cand = [l for l in labels if not DATA_PH.match(l) and l not in names and l in elf and l not in done and l not in code]
    if a.names:
        cand = [l for l in a.names if l in labels]
    print(f"{len(cand)} named data labels with no entry")
    refs = index_references(set(cand))
    cand.sort(key=lambda l: (-len(refs.get(l, [])), elf[l]))
    chosen = cand[a.skip:a.skip + a.limit]
    if a.dry:
        return
    ccom, cache = c_function_comments(), {}
    counts, lock, results = collections.Counter(), threading.Lock(), []

    def work(batch):
        if quota_out():
            return
        ctx = {l: make_context(l, labels[l], refs, summ, ccom, cache) for l in batch}
        prompt = "Check the names of these labels. Context follows.\n\n" + "\n\n".join(ctx[l][0] for l in batch)
        props = None
        for attempt in (1, 2):
            try:
                text, _ = ask(a.model, prompt, DSYSTEM)
                props = {str(x.get("label")): x for x in parse_reply(text)}
                break
            except Exception:  # noqa: BLE001
                pass
        for l in batch:
            with lock:
                p = (props or {}).get(l)
                if p is None or not clean(p.get("meaning")):
                    counts["no usable reply"] += 1   # not recorded as tried: a later run asks again
                    continue
                with open(OUT / "document-data-tried.tsv", "a") as f:
                    f.write(f"{l}\t{run_id}\n")
                p["_model"] = a.model
                funcs = ctx[l][1]
                cited = [c for c in (p.get("cited_functions") or []) if isinstance(c, str)]
                reason = None
                ev = [e for e in (p.get("evidence") or []) if isinstance(e, dict) and clean(e.get("detail"))]
                if p.get("fits") != "yes":
                    reason = f"model says {p.get('fits')}"
                elif any(c not in funcs for c in cited):
                    reason = "cited functions are not referencers"
                elif not ev:
                    reason = "no evidence"
                elif any("symdb" in clean(e.get("detail")).lower() for e in ev):
                    reason = "evidence cites a symdb comment (circular)"
                elif not name_fits_words(l, clean(p["meaning"])):
                    reason = "meaning shares no word with the name"
                status = "probable" if reason is None else "hypothesis"
                if reason and p.get("fits") == "no":
                    p = {**p, "meaning": f"Named {l}; the check found no support for the name. {clean(p['meaning'])}"}
                try:
                    write_named_entry(l, elf[l], labels[l], p, funcs, run_id, status)
                except Exception as ex:  # noqa: BLE001
                    counts["entry failed"] += 1
                    results.append((l, "failed", str(ex)[:100]))
                    continue
                counts[status] += 1
                if reason:
                    counts["hypothesis: " + reason.split(":")[0]] += 1
                    results.append((l, "hypothesis", reason))
                else:
                    print(f"probable {l}: {clean(p['meaning'])[:100]}", flush=True)

    batches = [chosen[i:i + a.per_call] for i in range(0, len(chosen), a.per_call)]
    t0 = time.monotonic()
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, batches))
    with open(OUT / "document-data-kept.tsv", "a") as f:
        for l, k, r in results:
            f.write(f"{l}\t{k}\t{r}\n")
    print(f"document-data {run_id}: looked at {len(chosen)}; {dict(counts)}; {time.monotonic() - t0:.0f}s wall")


# ── field-judge (2026-12-11): entries for every struct field, and hypothesis -> probable by the C that uses it ──

FJSYSTEM = """You judge one field of a data structure of Mega Man Battle Network 6 Falzar (GBA).
You get the structure, the field's offset, size and name, and the places that use it: assembly (the field appears
as oStruct_Field in a load or store) and readable C that passed the full route test suite (the field appears as
p->Field or as oStruct_Field). Each use names its function and that function's known meaning.
Decide from the code only. Never invent facts that are not in the context.

Reply with one JSON array and nothing else, one object per field, in this form:
{"label": "STRUCT.FIELD", "verdict": "yes|partly|no|unknown", "meaning": "one plain line: what the field holds, in game terms",
 "cited_functions": ["using functions from the context that show this"],
 "evidence": [{"detail": "how a using function reads or writes the field, one or two sentences"}],
 "suggested_name": "a CamelCase field name, only when the field name is a placeholder like Unk_0c, else empty",
 "contradiction": "when the uses clearly contradict the name, say how, else empty", "open_question": "what is still unknown, or empty"}
verdict: yes = at least two different using functions treat the field as its name says (for a placeholder: as your meaning
says); partly = the uses fit only in part, or only one function uses it; no = the uses contradict the name; unknown = the
context is too thin. No em-dashes or en-dashes. Plain, short sentences. Escape double quotes inside strings."""


def c_field_uses(fields: list[dict]) -> dict[str, list[tuple[Path, int, str]]]:
    """sym -> [(file, 0-based line, C function)]: readable C that names the field as `->Field` or `.Field` in a function that
    also mentions the struct (so a name shared by several structs is told apart), or by its oStruct_Field name."""
    by = collections.defaultdict(list)
    for f in fields:
        by[f["field"]].append(f)
    syms = {f["sym"] for f in fields}
    out = collections.defaultdict(list)
    for p in sorted(GAME.glob("*.c")):
        lines = p.read_text(errors="replace").splitlines()
        cur, start = "", 0
        for i, raw in enumerate(lines):
            m = C_DEF.match(raw)
            if m:
                cur, start = m[1], i
            for t in set(re.findall(r"(?:->|\.)(\w+)", raw)) & by.keys():
                text = "\n".join(lines[start:i + 1])
                for f in by[t]:
                    if len(by[t]) == 1 or re.search(r"\b" + re.escape(f["struct"]) + r"\b", text) or f["sym"] in text:
                        out[f["sym"]].append((p, i, cur))
    return out


def field_paths(f: dict, uniq: bool) -> list[Path]:
    """Existing entries of a field: the bare-name one (unique names only) and the oStruct_Field one."""
    ps = [DB / f"{f['field']}.yaml"] if uniq and not f["placeholder"] else []
    return [p for p in ps + [DB / f"{f['sym']}.yaml"] if p.exists()]


def cmd_field_judge(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    fl = parse_structs(placeholders=True)
    cnt = collections.Counter(f["field"] for f in fl)
    _, _, summ = db_index()
    todo = []
    for f in fl:
        uniq = cnt[f["field"]] == 1
        ps = field_paths(f, uniq)
        sts = [yaml.safe_load(p.read_text()).get("status") for p in ps]
        if a.names and f["sym"] not in a.names and f["field"] not in a.names:
            continue
        if not ps and a.mode in ("new", "all"):
            todo.append((f, uniq, "new", ps))
        elif ps and "hypothesis" in sts and a.mode in ("rejudge", "all") and not f["placeholder"]:
            todo.append((f, uniq, "rejudge", ps))
    done = load_set(OUT / "field-judge-tried.tsv")
    if not a.retry:
        todo = [x for x in todo if x[0]["sym"] not in done]
    todo = todo[a.skip:a.skip + a.limit]
    print(f"{len(todo)} fields ({dict(collections.Counter(x[2] for x in todo))}; placeholders {sum(1 for x in todo if x[0]['placeholder'])})")
    if a.dry:
        return
    wanted = {x[0]["sym"] for x in todo}
    refs = index_references(wanted)
    cuses = c_field_uses([x[0] for x in todo])
    cache: dict = {}
    counts, lock = collections.Counter(), threading.Lock()

    def ctx_of(f):
        asm = [r for r in refs.get(f["sym"], []) if r[0].suffix != ".c"]
        cs = list(dict.fromkeys(cuses.get(f["sym"], []) + [r for r in refs.get(f["sym"], []) if r[0].suffix == ".c"]))
        funcs = {fn for _, _, fn in asm + cs if fn}
        out = [f"### {f['struct']}.{f['field']}", f"struct {f['struct']} ({f['file']}); offset 0x{f['offset']:x}; size {f['size']} byte(s); "
               f"{len(asm)} assembly lines and {len(cs)} C lines use it" + ("; the name is a placeholder" if f["placeholder"] else "")]
        per = collections.Counter()
        for kind, sites in (("C", cs), ("asm", asm)):
            n = 0
            for p, i, fn in sites:
                if n >= (6 if kind == "C" else 5) or per[fn] >= 2:
                    continue
                per[fn] += 1
                n += 1
                lines = read_lines(p, cache)
                sn = " / ".join(lines[k].strip()[:130] for k in range(max(0, i - 1), min(len(lines), i + 2))) if kind == "C" else snippet(p, i, f["sym"], cache)
                out.append(f"- {kind} in {fn or '(top level)'} [{rel(p)}:{i + 1}] {summ.get(fn, '')[:140]}\n    {sn}")
        return "\n".join(out), funcs, len(cs), len(asm)

    def evidence(f, p, nc, na):
        sym, name = f["sym"], f["field"]
        grep = f"grep -rnwE --include='*.s' --include='*.inc' '{sym}' bn6f | grep -v '// symdb:'"
        o = sh(grep).splitlines()
        files = sorted({x.split(":", 1)[0] for x in o})
        ev = []
        if o:
            ev.append({"method": "caller-analysis", "date": TODAY, "detail": f"{na} assembly lines use {sym}.", "reproduce": grep,
                       "result": f"{len(o)} lines in {len(files)} files: " + ", ".join(files[:4]) + (f", and {len(files) - 4} more" if len(files) > 4 else "")})
        if nc:
            cg = f"grep -rnE '(->|\\.){name}\\b|\\b{sym}\\b' cport/src/game --include='*.c' | head -5"
            co = sh(cg).splitlines()
            if co:
                ev.append({"method": "caller-analysis", "date": TODAY,
                           "detail": f"{nc} lines of readable C name the field ({name} of struct {f['struct']}); that C passed the full route suite (tools/verify/suite.sh, struct-field commits from batch 108).",
                           "reproduce": cg, "result": f"{len(co)} lines shown; first: " + co[0].strip()[:110]})
        for e in (p or {}).get("evidence") or []:
            if isinstance(e, dict) and clean(e.get("detail")):
                ev.append({"method": "caller-analysis", "date": TODAY, "detail": clean(e["detail"])})
        return ev

    def work(batch):
        if quota_out():
            return
        ctx = {x[0]["sym"]: ctx_of(x[0]) for x in batch}
        props = {}
        withuse = [x for x in batch if ctx[x[0]["sym"]][2] + ctx[x[0]["sym"]][3]]
        if withuse:
            prompt = "Judge these fields. Context follows.\n\n" + "\n\n".join(ctx[x[0]["sym"]][0] for x in withuse)
            for _ in (1, 2):
                try:
                    text, _u = ask(a.model, prompt, FJSYSTEM)
                    props = {str(y.get("label")): y for y in parse_reply(text)}
                    break
                except Exception:  # noqa: BLE001
                    pass
        for f, uniq, mode, ps in batch:
            _, funcs, nc, na = ctx[f["sym"]]
            p = props.get(f"{f['struct']}.{f['field']}")
            verdict = (p or {}).get("verdict")
            cited = [c for c in ((p or {}).get("cited_functions") or []) if isinstance(c, str)]
            reason = None
            if p is None:
                reason = "no model answer" if (nc + na) else "nothing uses it by name"
            elif not clean(p.get("meaning")):
                reason = "model gave no meaning"
            elif verdict != "yes":
                reason = f"model says {verdict}"
            elif any(c not in funcs for c in cited):
                reason = "a cited function does not use it"
            elif len(set(cited) & funcs) < 2:
                reason = "fewer than two cited functions really use it"
            elif not f["placeholder"] and not name_fits_words(f["field"], clean(p["meaning"])):
                reason = "meaning shares no word with the name"
            elif not nc and len(funcs) < 3:
                reason = "no C use and fewer than three assembly users"
            with lock:
                if p and clean(p.get("contradiction")) and verdict in ("no", "partly") and not f["placeholder"]:
                    with open(OUT / "field-contradictions.tsv", "a") as fh:
                        fh.write(f"{f['sym']}\t{f['field']}\t{verdict}\t{clean(p['contradiction'])[:300]}\n")
                    counts["contradiction"] += 1
                if f["placeholder"] and p and clean(p.get("suggested_name")) and verdict in ("yes", "partly"):
                    with open(OUT / "field-placeholder-names.tsv", "a") as fh:
                        fh.write(f"{f['sym']}\t{clean(p['suggested_name'])}\t{verdict}\t{clean(p.get('meaning'))[:200]}\n")
                status = "probable" if (reason is None and not f["placeholder"]) else "hypothesis"
                ev = evidence(f, p, nc, na)
                if status == "probable" and not any(x.get("reproduce") for x in ev):
                    status, reason = "hypothesis", "no reproducible evidence"
                if mode == "rejudge":
                    if status == "hypothesis":
                        counts["kept: " + (reason or "placeholder")[:50]] += 1
                        with open(OUT / "field-judge-kept.tsv", "a") as fh:
                            fh.write(f"{f['sym']}\t{reason}\n")
                    else:
                        for path in ps:
                            e = yaml.safe_load(path.read_text())
                            if e.get("status") != "hypothesis":
                                continue
                            e["status"] = "probable"
                            e["summary"] = clean(p["meaning"])
                            e["evidence"] = (e.get("evidence") or []) + ev
                            oq = [clean(p["open_question"])] if clean(p.get("open_question")) else []
                            if oq:
                                e["open_questions"] = oq
                            else:
                                e.pop("open_questions", None)
                            e["changes"] = (e.get("changes") or []) + [{"date": TODAY, "what": "status hypothesis -> probable: readable C that passed the route suite and the assembly use the field as its name says",
                                                                      "where": f"recomp (tools/name_data.py field-judge {run_id})", "tool": "tools/name_data.py field-judge"}]
                            path.write_text(yaml.safe_dump(e, sort_keys=False, width=100, allow_unicode=True))
                        counts["promoted"] += 1
                else:
                    ename = f["field"] if (uniq and not f["placeholder"]) else f["sym"]
                    dgrep = f"grep -n -E '(u0|u8|u16|u32)[[:space:]]+{f['field']}[[:space:]].*loc=0x{f['offset']:x}$' {f['file']}"
                    dout = sh(dgrep).splitlines()
                    ev = [{"method": "data-inspection", "date": TODAY,
                           "detail": f"{f['sym']} is a {f['size']}-byte field at offset 0x{f['offset']:x} of struct {f['struct']}.",
                           "refs": [f["file"]], "reproduce": dgrep, "result": " / ".join(x.strip()[:80] for x in dout[:2]) or "no match"}] + ev
                    if f["placeholder"]:
                        sg = clean((p or {}).get("suggested_name"))
                        meaning = clean((p or {}).get("meaning")) or "meaning not yet established"
                        summary = (f"Proposed name: {sg}. " if sg else "") + f"{meaning} (field {f['field']} of struct {f['struct']}, still a placeholder name.)"
                    else:
                        summary = clean(p["meaning"]) if p and clean(p.get("meaning")) else f"Field {f['field']} of struct {f['struct']} ({f['size']} byte(s) at 0x{f['offset']:x}); meaning not yet established."
                    oq = []
                    if reason and not f["placeholder"]:
                        oq.append(f"Kept hypothesis: {reason}.")
                    if p and clean(p.get("contradiction")) and verdict in ("no", "partly") and not f["placeholder"]:
                        oq.insert(0, f"The name may be wrong: {clean(p['contradiction'])[:300]}")
                    if p and clean(p.get("open_question")):
                        oq.append(clean(p["open_question"]))
                    if f["placeholder"]:
                        oq.append("The field still has a placeholder name; a rename needs review.")
                    entry = {"name": ename, "address": f"0x{f['offset']:x}", "kind": "struct-field", "status": status, "summary": summary,
                             "struct": f["struct"], "offset": f"0x{f['offset']:x}", "size": f["size"], "evidence": ev}
                    if oq:
                        entry["open_questions"] = oq
                    entry["sources"] = [f"tools/name_data.py field-judge {run_id} (claude {a.model} judged the assembly and the readable C uses of {f['sym']})"]
                    (DB / f"{ename}.yaml").write_text(yaml.safe_dump(entry, sort_keys=False, width=100, allow_unicode=True))
                    counts["new " + status + (" placeholder" if f["placeholder"] else "")] += 1
                    if reason and not f["placeholder"]:
                        with open(OUT / "field-judge-kept.tsv", "a") as fh:
                            fh.write(f"{f['sym']}\t{reason}\n")
                with open(OUT / "field-judge-tried.tsv", "a") as fh:
                    fh.write(f"{f['sym']}\t{run_id}\n")

    batches = [todo[i:i + a.per_call] for i in range(0, len(todo), a.per_call)]
    t0 = time.monotonic()
    with futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(work, batches))
    print(f"field-judge {run_id}: {dict(counts)}; {time.monotonic() - t0:.0f}s wall")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    for n in ("pick", "run"):
        s = sub.add_parser(n)
        s.add_argument("--limit", type=int, default=25)
        s.add_argument("--skip", type=int, default=0)
        s.add_argument("--retry", action="store_true", help="also labels an earlier run looked at")
        if n == "run":
            s.add_argument("--per-call", type=int, default=6)
            s.add_argument("-j", type=int, default=4)
            s.add_argument("--model", default="haiku")
            s.add_argument("--dry", action="store_true")
            s.add_argument("--from-dropped", help="comma list of drop reasons to retry, e.g. 'model skipped,call failed' (implies --retry)")
    f = sub.add_parser("functions")
    f.add_argument("names", nargs="*")
    f.add_argument("--all-readable", action="store_true")
    f.add_argument("--lifted", action="store_true", help="placeholder functions with no readable C and no entry: hypothesis entries only")
    f.add_argument("--limit", type=int, default=10**6)
    f.add_argument("--per-call", type=int, default=3)
    f.add_argument("-j", type=int, default=6)
    f.add_argument("--model", default="haiku")
    f.add_argument("--dry", action="store_true")
    f.add_argument("--retry", action="store_true")
    d = sub.add_parser("document")
    d.add_argument("names", nargs="*")
    d.add_argument("--limit", type=int, default=10**6)
    d.add_argument("--per-call", type=int, default=3)
    d.add_argument("-j", type=int, default=6)
    d.add_argument("--model", default="haiku")
    d.add_argument("--dry", action="store_true")
    d.add_argument("--retry", action="store_true")
    fl = sub.add_parser("fill")
    fl.add_argument("--limit", type=int, default=10**6)
    fl.add_argument("--per-call", type=int, default=3)
    fl.add_argument("-j", type=int, default=6)
    fl.add_argument("--model", default="haiku")
    fl.add_argument("--dry", action="store_true")
    fl.add_argument("--no-model", action="store_true", help="only unreferenced labels, mechanical entries")
    pr = sub.add_parser("promote")
    pr.add_argument("--limit", type=int, default=10**6)
    pr.add_argument("--skip", type=int, default=0)
    pr.add_argument("--per-call", type=int, default=3)
    pr.add_argument("-j", type=int, default=6)
    pr.add_argument("--model", default="haiku")
    pr.add_argument("--dry", action="store_true")
    pr.add_argument("--retry", action="store_true")
    pf = sub.add_parser("promote-functions")
    pf.add_argument("names", nargs="*")
    pf.add_argument("--limit", type=int, default=10**6)
    pf.add_argument("--skip", type=int, default=0)
    pf.add_argument("--per-call", type=int, default=3)
    pf.add_argument("-j", type=int, default=6)
    pf.add_argument("--model", default="haiku")
    pf.add_argument("--dry", action="store_true")
    pf.add_argument("--retry", action="store_true")
    pd = sub.add_parser("promote-data")
    pd.add_argument("names", nargs="*")
    pd.add_argument("--limit", type=int, default=10**6)
    pd.add_argument("--skip", type=int, default=0)
    pd.add_argument("--per-call", type=int, default=3)
    pd.add_argument("-j", type=int, default=6)
    pd.add_argument("--model", default="haiku")
    pd.add_argument("--dry", action="store_true")
    pd.add_argument("--retry", action="store_true")
    pd.add_argument("--single-user", action="store_true",
                    help="also labels with one referencing function, when that function is probable or confirmed and has readable C")
    rw = sub.add_parser("rewrite")
    rw.add_argument("names", nargs="*")
    rw.add_argument("--names-file")
    rw.add_argument("--out", help="write the names of the rewritten entries here")
    rw.add_argument("--limit", type=int, default=10**6)
    rw.add_argument("--per-call", type=int, default=3)
    rw.add_argument("-j", type=int, default=6)
    rw.add_argument("--model", default="sonnet")
    fr = sub.add_parser("fill-rest")
    fr.add_argument("--limit", type=int, default=10**6)
    fr.add_argument("--dry", action="store_true")
    dd = sub.add_parser("document-data")
    dd.add_argument("names", nargs="*")
    dd.add_argument("--limit", type=int, default=10**6)
    dd.add_argument("--skip", type=int, default=0)
    dd.add_argument("--per-call", type=int, default=4)
    dd.add_argument("-j", type=int, default=6)
    dd.add_argument("--model", default="haiku")
    dd.add_argument("--dry", action="store_true")
    fd = sub.add_parser("fields")
    fd.add_argument("--limit", type=int, default=10**6)
    fd.add_argument("--per-call", type=int, default=4)
    fd.add_argument("-j", type=int, default=6)
    fd.add_argument("--model", default="haiku")
    fd.add_argument("--dry", action="store_true")
    fj = sub.add_parser("field-judge")
    fj.add_argument("names", nargs="*")
    fj.add_argument("--mode", choices=("new", "rejudge", "all"), default="all")
    fj.add_argument("--limit", type=int, default=10**6)
    fj.add_argument("--skip", type=int, default=0)
    fj.add_argument("--per-call", type=int, default=4)
    fj.add_argument("-j", type=int, default=6)
    fj.add_argument("--model", default="haiku")
    fj.add_argument("--dry", action="store_true")
    fj.add_argument("--retry", action="store_true")
    c = sub.add_parser("context")
    c.add_argument("label")
    a = ap.parse_args()
    {"pick": cmd_pick, "run": cmd_run, "context": cmd_context, "functions": cmd_functions, "document": cmd_document, "fill": cmd_fill, "promote": cmd_promote, "promote-functions": cmd_promote_functions, "promote-data": cmd_promote_data, "rewrite": cmd_rewrite, "fill-rest": cmd_fill_rest, "document-data": cmd_document_data, "fields": cmd_fields, "field-judge": cmd_field_judge}[a.cmd](a)


if __name__ == "__main__":
    main()
