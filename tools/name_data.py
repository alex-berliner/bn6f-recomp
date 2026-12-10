#!/usr/bin/env python3
"""Propose names for placeholder data labels of bn6f (byte_8123456, off_80ABCDE, dword_..., unk_...).

  tools/name_data.py pick [--limit N] [--skip N]          list the labels to name, most referenced first
  tools/name_data.py context LABEL                        print what the model is shown for one label
  tools/name_data.py run [--limit N] [--skip N] [--per-call 6] [-j 4] [--model haiku] [--dry]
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


def ask(model: str, prompt: str, system: str | None = None) -> tuple[str, dict]:
    cmd = [CLAUDE, "-p", "--model", model, "--tools", "", "--disable-slash-commands", "--no-session-persistence",
           "--setting-sources", "", "--system-prompt", system or SYSTEM, "--output-format", "json"]
    started = time.monotonic()
    with tempfile.TemporaryDirectory() as cwd:
        run = subprocess.run(cmd, input=prompt, capture_output=True, text=True, cwd=cwd, timeout=CALL_TIMEOUT)
    try:
        data = json.loads(run.stdout)
    except json.JSONDecodeError:
        raise RuntimeError(f"claude -p gave no JSON (exit {run.returncode}): {(run.stderr or run.stdout)[:300]}")
    if data.get("is_error"):
        raise RuntimeError(f"claude -p error: {str(data.get('result'))[:300]}")
    u = data.get("usage", {})
    usage = {"model": model, "input": u.get("input_tokens", 0), "cache_write": u.get("cache_creation_input_tokens", 0),
             "cache_read": u.get("cache_read_input_tokens", 0), "output": u.get("output_tokens", 0),
             "cost_usd": data.get("total_cost_usd"), "seconds": round(time.monotonic() - started, 1)}
    with _usage_lock:
        with open(OUT / "usage.jsonl", "a") as f:
            f.write(json.dumps(usage) + "\n")
    return data.get("result", ""), usage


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
    if p.get("keep_suffix"):
        base += "_" + PLACEHOLDER.match(label)[2].upper()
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
            ev.append({"method": kind, "date": TODAY, "detail": clean(e["detail"]), "refs": [rel(Path(path))]})
    first = next((e for e in ev if e["method"] == "caller-analysis"), None)
    if first is None:
        first = {"method": "caller-analysis", "date": TODAY, "detail": f"{old} and its callers and callees in bn6f.", "refs": [rel(Path(path))]}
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
    elif a.all_readable:
        cand = sorted((n for n in readable if FUNC_PH.match(n)), key=lambda n: int(FUNC_PH.match(n)[2], 16))
    else:
        sys.exit("give NAME... or --all-readable")
    names, addrs, summ = db_index()
    keep, skipped = [], collections.Counter()
    for n in cand:
        if n not in readable or not FUNC_PH.match(n) or n not in elf:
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
            ctx[n] = function_context(n, readable[n], graph, summ, ccom, elf)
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
                    write_function_entry(n, name, elf[n], p, readable[n], run_id, ctx[n][1])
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
    c = sub.add_parser("context")
    c.add_argument("label")
    a = ap.parse_args()
    {"pick": cmd_pick, "run": cmd_run, "context": cmd_context, "functions": cmd_functions, "document": cmd_document}[a.cmd](a)


if __name__ == "__main__":
    main()
