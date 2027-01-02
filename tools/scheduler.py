#!/usr/bin/env python3
"""What the batch loop should do next: one ranked list of tasks by expected north-star gain per token.

  tools/scheduler.py plan [--new N --retype N --idiomatic N]   the next batch: the tokens those fixed counts would
                                                   spend, given to the tasks with the most C levels per token
  tools/scheduler.py why NAME                      one part's level, its blockers and what would clear them
  tools/scheduler.py split [--hours H]             the idiomatic failures of the last H hours by what blocks them
  tools/scheduler.py held                          the typed parts each blocker holds (the struct/symbol work queue)
  tools/scheduler.py costs                         measured tokens per attempt and pass rate per task kind
  tools/scheduler.py --json plan ...               the plan as JSON (tools/claude_batch.py --schedule calls batch_plan())

The loop used to fill each batch from fixed counts (--new 100 --idiomatic 40 ...). The scheduler instead looks at
every part, asks what keeps it from its next C level (its blockers), and ranks the tasks that would move it:

  blockers (blockers()): not executed by any route or session, no captured calls, an untyped callee
    (untyped_callees), guest state outside the adapter (guest_state), a u32 pointer field with a known pointee
    (ptr_field_blockers; tools/ptr_pass.py), and, for each LD/ST the typed code still has, what its address is built on
    (base_kind()): a u32 parameter (tools/struct_sig.py can type it), a pointer read from a u32 slot with no known
    pointee (AIAttackVars.ScratchVar: struct work), a table label with no C type (tools/data_types.py: symbol work),
    a known struct with no member at the offset (symbol work: name the member), or a base nothing resolves.
  tasks: a model task (new conversion, retype, idiomatic rewrite) is offered only for a part with no blocker a model
    cannot clear. Its value is the C levels it adds (north star: one C level = 1/3 of a unit over the units counted)
    plus the levels it unlocks (callers whose last untyped callee it is: north_star.unlock_counts()), weighted by the
    measured pass rate of that task kind; its cost is the measured tokens per attempt (tool_costs(): result.json
    files of the last days). Mechanical passes cost 0 and always come first. A blocker that only struct or symbol work
    clears is listed with the number of parts it holds (the unblock value), for that work's queue.

No model calls here; everything is read from the tree, the execution maps and the result files.
"""
from __future__ import annotations

import argparse
import functools
import glob
import json
import os
import re
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import cformat  # noqa: E402
import north_star as ns  # noqa: E402

OUT = ROOT / "build-claude-convert"
STRUCTS_H = ROOT / "cport/include/bn6f_structs.h"
DATA_H = ROOT / "cport/include/bn6f_data.h"
RECORDS_H = ROOT / "cport/include/bn6f_records.h"
MEM = re.compile(r"\b(?:LDS?|ST)(?:8|16|32)\s*\(")
NAMED_OFF = re.compile(r"\bo([A-Z]\w*?)_(\w+)\b")
TYPE_SIZE = {"u8": 1, "s8": 1, "bool8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "u32_a2": 4, "bool32": 4}

# blocker kinds: (label, who clears it, whether a model can clear it inside an idiomatic rewrite)
KINDS = {
    "ok": ("base and member are typed", "the rewrite", True),
    "param": ("a u32 parameter", "tools/struct_sig.py (no model)", False),
    "ptrfield": ("a u32 pointer field with a known pointee", "tools/ptr_pass.py (no model)", False),
    "slot": ("a pointer read from a u32 slot with no known pointee", "struct work: type the slot", False),
    "table": ("a table label with no C type", "symbol work: tools/data_types.py", False),
    "nomember": ("a known struct with no member at the offset", "symbol work: name the member", False),
    "nostruct": ("an o<Struct>_<Field> offset whose struct has no C type yet", "struct work: tools/abi/gen_structs.py", False),
    "unknown": ("an address nothing resolves", "symbol work", False),
}
ORDER = ["unknown", "slot", "nostruct", "table", "nomember", "ptrfield", "param", "ok"]


# ── the C layout of the structs, and which labels have a C type ──────────────────────────────────────────────

@functools.lru_cache(None)
def layouts() -> tuple[dict[str, list[tuple[int, int, str]]], dict[tuple[str, str], tuple[str, str | None]]]:
    """({struct: [(offset, size, member)]}, {(struct, member): (C type, pointee from the `-> T` comment or None)})
    from bn6f_structs.h. A member's size comes from its type (arrays multiplied); an unknown type covers up to the
    next member. pad_ arrays are not members."""
    text = STRUCTS_H.read_text()
    if RECORDS_H.exists():       # the record types of data labels (tools/data_types.py)
        text += "\n" + re.sub(r"^typedef struct (\w+) \{\n(.*?)^\} \1;", r"struct \1 {\n\2};", RECORDS_H.read_text(), flags=re.M | re.S)
    out: dict[str, list[tuple[int, int, str]]] = {}
    types: dict[tuple[str, str], tuple[str, str | None]] = {}
    for m in re.finditer(r"^struct (\w+) \{\n(.*?)^\};", text, re.M | re.S):
        rows = []
        for f in re.finditer(r"^\s+([\w ]+?\**)\s*(\w+)(?:\[(\w+)\])?;\s*/\* (0x[0-9A-Fa-f]+)(?: -> (\w+))?", m[2], re.M):
            ctype, name, count, off, pointee = f[1].strip(), f[2], f[3], int(f[4], 16), f[5]
            if name.startswith("pad_"):
                continue
            size = 4 if ctype.endswith("*") else TYPE_SIZE.get(ctype, 0)
            if size and count:
                size *= int(count, 0) if re.fullmatch(r"0x[0-9a-fA-F]+|\d+", count) else 1
            rows.append([off, size, name])
            types[(m[1], name)] = (ctype, pointee)
        rows.sort()
        for i, r in enumerate(rows):
            if not r[1]:
                r[1] = (rows[i + 1][0] - r[0]) if i + 1 < len(rows) else 4
        out[m[1]] = [tuple(r) for r in rows]
    return out, types


def has_member(struct: str, offset: int) -> bool:
    return any(o <= offset < o + s for o, s, _ in layouts()[0].get(struct, []))


@functools.lru_cache(None)
def typed_labels() -> dict[str, str]:
    """{label: C type or kind}: the RAM instances bn6f_structs.h declares extern, and bn6f_data.h's typed labels."""
    out = {}
    for m in re.finditer(r"^extern\s+(\w+)\s+(\w+)\s*(?:\[[^\]]*\])?;", STRUCTS_H.read_text(), re.M):
        out[m[2]] = m[1]
    if DATA_H.exists():
        for m in re.finditer(r"^#define (\w+) \(\*?\((?:const )?(\w+) \*\)", DATA_H.read_text(), re.M):
            out[m[1]] = m[2]
    return out


def struct_of(offset_name: str) -> tuple[str, str] | None:
    """`oAIAttackVars_AttackElement` -> ("AIAttackVars", "AttackElement"), by the longest struct name that fits."""
    lay = layouts()[0]
    body = offset_name[1:]
    for i in range(len(body), 0, -1):
        if body[i:i + 1] == "_" and body[:i] in lay:
            return body[:i], body[i + 1:]
    return None


@functools.lru_cache(None)
def reg_name(label: str) -> str | None:
    """A_InterruptMasterEnableRegister -> "REG_IME": the volatile REG_ macro of an I/O label (bn6f_structs.h), or None."""
    import struct_pass as sp
    m = sp.model()
    names = m.regs.get(m.io.get(label, 0), [])
    return names[0][0] if names else None


# ── what an LD/ST address is built on ───────────────────────────────────────────────────────────────────────

def split_terms(expr: str) -> list[str]:
    """Top-level `+` terms of an address expression."""
    out, depth, cur = [], 0, ""
    for c in expr:
        depth += c in "(["
        depth -= c in ")]"
        if c == "+" and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += c
    out.append(cur.strip())
    return [t for t in out if t]


def strip_parens(s: str) -> str:
    s = s.strip()
    while s.startswith("(") and s.endswith(")"):
        depth = 0
        for i, c in enumerate(s):
            depth += c == "("
            depth -= c == ")"
            if depth == 0 and i < len(s) - 1:
                return s
        s = s[1:-1].strip()
    return re.sub(r"^\((?:u32|uintptr_t|s32)\)\s*", "", s)


def resolve(expr: str, fn_text: str, params: str, depth: int = 0) -> tuple[str, str | None]:
    """(kind, struct) for the pointer EXPR evaluates to: kind "ok" with its struct (or a table/array type), or a
    blocker kind of KINDS."""
    expr = strip_parens(expr)
    if depth > 5:
        return "unknown", None
    labels = typed_labels()
    terms = split_terms(expr)
    if len(terms) > 1:      # a pointer plus an offset: the member's type at that offset
        base_kind, base_struct = resolve(terms[0], fn_text, params, depth + 1)
        if base_kind != "ok":
            return base_kind, None
        named = [struct_of(t) for t in terms[1:] if NAMED_OFF.fullmatch(t)]
        if named and named[0]:
            ctype, pointee = layouts()[1].get(named[0], ("?", None))
            return "ok", named[0][0]
        return "ok", base_struct
    m = re.fullmatch(r"A_(\w+)", expr)
    if m and (reg := reg_name(expr)):
        return "ok", reg
    if m:
        return ("ok", labels[m[1]]) if m[1] in labels else ("table", None)
    if re.fullmatch(r"0x0?[2389][0-9A-Fa-f]{6}u?", expr):
        return "table", None
    m = re.fullmatch(r"G\((\w+),.*\)", expr, re.S)
    if m:
        return "ok", m[1]
    m = re.fullmatch(r"LD32\((.*)\)", expr, re.S)
    if m:       # a pointer read from memory: the type of the field it was read from
        inner = split_terms(strip_parens(m[1]))
        named = [struct_of(t) for t in inner[1:] if NAMED_OFF.fullmatch(t)]
        if named and named[0]:
            ctype, pointee = layouts()[1].get(named[0], ("?", None))
            if ctype.endswith("*"):
                return "ok", ctype.rstrip("* ")
            if pointee and pointee != "void":
                return "ptrfield", pointee
            return "slot", None
        kind, struct = resolve(m[1], fn_text, params, depth + 1)
        return ("unknown" if kind == "ok" else kind), None
    m = re.fullmatch(r"(\w+)", expr)
    if m:
        var = m[1]
        if var in labels:
            return "ok", labels[var]
        p = re.search(r"(?:^|,)\s*(?:const\s+)?(\w+)\s*(\*?)\s*" + re.escape(var) + r"\s*(?:,|$)", params)
        if p:
            return ("ok", p[1]) if p[2] else ("param", None)
        d = re.search(r"\b(\w+)\s*\*\s*" + re.escape(var) + r"\s*[=;,)]", fn_text)
        if d and d[1] not in ("u32", "return"):
            return "ok", d[1]
        a = re.search(r"\b" + re.escape(var) + r"\s*=(?!=)\s*([^;]+);", fn_text)
        if a:
            return resolve(a[1], fn_text, params, depth + 1)
        return "unknown", None
    return "unknown", None


@functools.lru_cache(None)
def game_text() -> str:
    return "\n".join(cformat.read(p) for p in sorted((ROOT / "cport/src/game").rglob("*.c")))


@functools.lru_cache(None)
def defines() -> dict[str, int]:
    """Numeric #defines of the game files (a part's own BATTLE_SETTINGS_MODE_OFFSET)."""
    return {m[1]: int(m[2], 0) for m in re.finditer(r"^#define (\w+) \(?(0x[0-9A-Fa-f]+|\d+)u?\)?\s*$", game_text(), re.M)}


@functools.lru_cache(None)
def call_counts() -> Counter:
    """How often each identifier appears followed by `(` in the game files (calls, and each definition once)."""
    return Counter(re.findall(r"\b([A-Za-z_]\w*)\s*\(", game_text()))


def only_adapter_calls(fn_name: str, part: str) -> bool:
    """FN_NAME is called directly only inside its own part (its adapter): a rewrite may retype its parameters."""
    own = len(re.findall(r"\b" + re.escape(fn_name) + r"\s*\(", ns.part_text(part)))
    return call_counts()[fn_name] <= own + 1


def address_kind(arg: str, fn_text: str, params: str, retypable: bool = False) -> str:
    """The blocker kind of one LD/ST address ARG (KINDS). RETYPABLE: the function is called only from its own
    adapter, so a u32 parameter the address is built on can become `T *` in the rewrite when the offset names T."""
    terms = split_terms(strip_parens(arg))
    base, rest = terms[0], terms[1:]
    kind, struct = resolve(base, fn_text, params)
    named = [strip_parens(t) for t in rest if NAMED_OFF.fullmatch(strip_parens(t))]
    for t in named:
        if struct_of(t) is None:
            return "nostruct"
    if kind == "param" and retypable and named:
        kind, struct = "ok", struct_of(named[0])[0]
    if kind != "ok":
        return kind
    for t in rest:
        t = strip_parens(t)
        if NAMED_OFF.fullmatch(t):
            continue
        if re.fullmatch(r"[A-Z][A-Z0-9_]+", t) and t in defines():
            t = str(defines()[t])
        if re.fullmatch(r"0[xX][0-9A-Fa-f]+|\d+", t):
            off = int(t, 0)
            if struct in layouts()[0] and not has_member(struct, off):
                return "nomember"
            if struct not in layouts()[0] and struct not in TYPE_SIZE and off:
                return "nomember"
    return "ok"


def memory_blockers(name: str) -> Counter:
    """{blocker kind: LD/ST sites} over NAME's judged typed functions."""
    out = Counter()
    for fn in ns.typed_parts().get(name, []):
        params = ns.parameters(fn)
        retypable = only_adapter_calls(fn.name, name)
        for m in MEM.finditer(fn.text):
            out[address_kind(ns.first_argument(fn.text, m.end()), fn.text, params, retypable)] += 1
    return out


def prompt_blockers(name: str) -> Counter | None:
    """memory_blockers() of the code a rewrite was asked about: the "Current part" block of its prompt.txt (the text
    before the rewrite, so a part whose rewrite installed is judged on what it was). None without a prompt."""
    f = OUT / "_idiomatic" / name / "prompt.txt"
    if not f.exists():
        return None
    m = re.search(r"^Current part[^\n]*\n```c\n(.*?)^```", f.read_text(errors="replace"), re.S | re.M)
    if not m:
        return None
    text, out = m[1], Counter()
    heads = list(re.finditer(r"^(?:static\s+)?(?:const\s+)?[A-Za-z_]\w*[\s*]+(\w+)\s*\(([^)]*)\)\s*\{", text, re.M))
    for i, h in enumerate(heads):
        if h[1].startswith("call_"):
            continue                      # the generated wrappers are not judged
        body = text[h.start():heads[i + 1].start() if i + 1 < len(heads) else len(text)]
        retypable = only_adapter_calls(h[1], name)
        for mm in MEM.finditer(body):
            out[address_kind(ns.first_argument(body, mm.end()), body, h[2], retypable)] += 1
    return out


def worst(c: Counter) -> str:
    return next((k for k in ORDER if c.get(k)), "ok")


# ── blockers per part ───────────────────────────────────────────────────────────────────────────────────────

@functools.lru_cache(None)
def executed() -> set[str]:
    import coverage
    import funcindex
    find = funcindex.unit_finder(funcindex.unit_ranges(funcindex.LIFTED_DIR))
    import claude_convert as cc
    pcs = set().union(*coverage.load_maps(str(cc.MAPS)).values())
    return {find(pc) for pc in pcs} - {None}


@functools.lru_cache(None)
def snapshots() -> set[str]:
    d = ROOT / "build-snapshots"
    return set(os.listdir(d)) if d.exists() else set()


def blockers(name: str) -> dict[str, object]:
    """NAME's blockers for its next C level: {kind: detail}. Empty when a model rewrite could take it there."""
    out: dict[str, object] = {}
    if name not in executed():
        out["not executed"] = "no route or session map enters it"
    if name not in snapshots():
        out["no captures"] = "no captured calls to test it on"
    if cal := ns.untyped_callees(name):
        out["untyped callee"] = cal
    if gs := ns.guest_state(name):
        out["guest state"] = gs
    if pf := ns.ptr_field_blockers(name):
        out["ptrfield"] = pf
    mem = memory_blockers(name)
    for k, n in mem.items():
        if k != "ok":
            out[k] = n
    return out


# ── costs, from the result files ────────────────────────────────────────────────────────────────────────────

@functools.lru_cache(None)
def tool_costs(days: float = 3.0) -> dict[str, tuple[float, float, int]]:
    """{task kind: (tokens per attempt, pass rate, attempts)} from the result.json files written in the last DAYS
    (installed counts as passed)."""
    now = time.time()
    acc: dict[str, list[float]] = defaultdict(lambda: [0, 0, 0])
    for sub, kind in (("", "new"), ("_idiomatic", "idiomatic")):
        for f in glob.glob(str(OUT / sub / "*" / "result.json")):
            if now - os.path.getmtime(f) > days * 86400:
                continue
            try:
                r = json.loads(Path(f).read_text())
            except (OSError, ValueError):
                continue
            t = r.get("tokens") or 0
            if not t:
                continue
            a = acc["retype" if kind == "new" and r.get("retype") else kind]
            a[0] += t
            a[1] += 1 if (r.get("installed") or r.get("winner")) else 0
            a[2] += 1
    return {k: (a[0] / a[2], a[1] / a[2], int(a[2])) for k, a in acc.items() if a[2]}


# ── the split of recent idiomatic failures ──────────────────────────────────────────────────────────────────

def failed_idiomatic(hours: float) -> list[str]:
    now, out = time.time(), []
    for f in glob.glob(str(OUT / "_idiomatic" / "*" / "result.json")):
        if now - os.path.getmtime(f) > hours * 3600:
            continue
        try:
            r = json.loads(Path(f).read_text())
        except (OSError, ValueError):
            continue
        if not (r.get("winner") or r.get("installed") or r.get("passed")):
            out.append(r.get("name") or Path(f).parent.name)
    return sorted(out)


def split(hours: float) -> dict[str, object]:
    names = failed_idiomatic(hours)
    parts = ns.typed_parts()
    per_part, sites = Counter(), Counter()
    gone = 0
    examples: dict[str, list[str]] = defaultdict(list)
    for n in names:
        if n not in parts:
            gone += 1
            continue
        c = memory_blockers(n)
        sites.update(c)
        if not c:
            per_part["no LD/ST left"] += 1
            continue
        k = worst(c)
        per_part[k] += 1
        if len(examples[k]) < 4:
            examples[k].append(n)
    return {"failed": len(names), "not a typed part now": gone, "parts by worst blocker": dict(per_part),
            "LD/ST sites by kind": dict(sites), "examples": dict(examples)}


# ── the plan ────────────────────────────────────────────────────────────────────────────────────────────────

SCHED = OUT / "_schedule"
MIN_RATE = 0.2      # a blocker kind whose rewrites install less often than this is not sent to a model


def kind_of(c: Counter | None) -> str:
    """The worst blocker kind of a memory_blockers() count, or "no LD/ST" when it has no LD/ST left."""
    return worst(c) if c else "no LD/ST"


def kind_rates(hours: float = 48) -> dict[str, tuple[int, int, int]]:
    """{blocker kind: (attempts, installs, tokens)} of the idiomatic rewrites of the last HOURS, each judged on the code
    it was asked about (prompt_blockers). Cached for 6 hours in build-claude-convert/_schedule/rates.json."""
    f = SCHED / "rates.json"
    if f.exists() and time.time() - f.stat().st_mtime < 6 * 3600:
        return {k: tuple(v) for k, v in json.loads(f.read_text()).items()}
    now, acc = time.time(), defaultdict(lambda: [0, 0, 0])
    for g in glob.glob(str(OUT / "_idiomatic" / "*" / "result.json")):
        if now - os.path.getmtime(g) > hours * 3600:
            continue
        r = json.loads(Path(g).read_text())
        if not r.get("tokens"):
            continue
        a = acc[kind_of(prompt_blockers(Path(g).parent.name))]
        a[0] += 1
        a[1] += bool(r.get("installed"))
        a[2] += r["tokens"]
    SCHED.mkdir(parents=True, exist_ok=True)
    f.write_text(json.dumps(acc))
    return {k: tuple(v) for k, v in acc.items()}


def rate_of(kind: str) -> float:
    a, i, _ = kind_rates().get(kind, (0, 0, 0))
    return i / a if a >= 10 else (0.5 if kind in ("ok", "no LD/ST") else 0.0)


def hard_blockers(name: str) -> list[str]:
    """The blocker kinds of NAME's current code whose measured install rate is below MIN_RATE (kind_rates): no model
    is sent the part while one is left. Untyped callees, guest state and u32 pointer fields are already left out by
    idiomatic_candidates()."""
    return sorted(k for k, n in memory_blockers(name).items() if n and k != "ok" and rate_of(k) < MIN_RATE)


def _tokens(text: str) -> str:
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    return " ".join(re.findall(r"\w+", text))


def changed_since_failure(name: str) -> bool:
    """NAME's typed code is not the code its failed rewrite was asked about (prompt.txt): a mechanical pass or a
    struct/symbol change edited it since."""
    prompt = OUT / "_idiomatic" / name / "prompt.txt"
    if not prompt.exists():
        return True
    old = _tokens(prompt.read_text(errors="replace"))
    return any(_tokens(fn.text) not in old for fn in ns.typed_parts().get(name, []))


def failures_then(name: str) -> set[str] | None:
    """The idiomatic() criteria NAME failed when its rewrite was asked for: the `- function: criterion: code` lines of its
    prompt. None without a prompt."""
    f = OUT / "_idiomatic" / name / "prompt.txt"
    if not f.exists():
        return None
    text = f.read_text(errors="replace")
    return {c for c in ns.CRITERIA if re.search(rf"^- \w+: {re.escape(c)}", text, re.M)}


def progress_since_failure(name: str) -> bool:
    """A pass cleared something since NAME's rewrite failed: its code changed, and it fails fewer criteria now, or a base
    it reads has a type it did not have (memory_blockers)."""
    if not changed_since_failure(name):
        return False
    then = failures_then(name)
    now = set(ns.part_failures(name))
    if then and now < then:
        return True
    was, left = record_blockers(name), memory_blockers(name)
    return any(n and k != "ok" and not left.get(k) for k, n in was.items())


def record_blockers(name: str) -> dict[str, int]:
    """The blockers of NAME's failed rewrite at the time it failed (its prompt's code), kept in blockers.json beside
    its result (written once)."""
    f = OUT / "_idiomatic" / name / "blockers.json"
    if f.exists():
        return json.loads(f.read_text())
    b = dict(prompt_blockers(name) or {})
    f.write_text(json.dumps(b))
    return b


def idiomatic_pool(max_bytes: int = 400, order: str = "unlock") -> tuple[list[str], list[str], Counter]:
    """(fresh candidates, earlier failures to retry, skipped by blocker) for idiomatic rewrites: the loop's own
    candidates (executed, captured, small, no untyped callee, no u32 pointer field), less the ones a hard blocker
    holds. A part with a result is offered again only when its rewrite failed while a hard blocker held it, that
    blocker is gone now and its code changed since (blockers.json; the window of 2026-12-20: 16 retries of failures
    that had no hard blocker, 3 passed), or when a pass took a criterion or an untyped base out of it since
    (progress_since_failure()). A passed result (installed, stock) or one the route suite took out is never
    offered (batches 338 to 340 named the same 8 taken-out parts and ran none)."""
    import claude_convert as cc
    import claude_batch as cb
    fresh, retry, skipped = [], [], Counter()
    for c in cc.idiomatic_candidates(max_bytes=max_bytes, order=order):
        r = OUT / "_idiomatic" / c.name / "result.json"
        res = json.loads(r.read_text()) if r.exists() else None
        if res and (res.get("installed") or res.get("passed")):
            continue
        if res and res.get("taken_out"):
            skipped["taken out by the route suite"] += 1
            continue
        hard = hard_blockers(c.name)
        if hard:
            skipped[hard[0]] += 1
            continue
        if res:
            if not cb.idiom_failed(c.name):
                skipped["has a result"] += 1
                continue
            was = record_blockers(c.name)
            if any(n and k != "ok" and rate_of(k) < MIN_RATE for k, n in was.items()) and changed_since_failure(c.name) \
                    or progress_since_failure(c.name):
                retry.append(c.name)
            else:
                skipped["failed with no hard blocker"] += 1
            continue
        fresh.append(c.name)
    return fresh, retry, skipped


def batch_plan(new: int, retype: int, idiomatic: int, max_bytes: int = 400, order: str = "unlock") -> dict[str, object]:
    """How a batch spends the model tokens the fixed counts would have spent (NEW, RETYPE, IDIOMATIC attempts at their
    measured tokens per attempt): every task ranked by expected C levels per token (new conversion 2 levels, retype 1,
    idiomatic rewrite 1, each times its measured pass rate; an idiomatic part with a hard blocker is never offered),
    filled from the top while the budget and each pool last. Returns the counts, the idiomatic names (retries
    included), the budget, the prediction and the skip counts."""
    import claude_convert as cc
    costs = tool_costs()
    tok = {k: costs.get(k, (30e3, 0.5, 0))[0] for k in ("new", "retype", "idiomatic")}
    rate = {"new": costs.get("new", (0, 0.9, 0))[1], "retype": costs.get("retype", (0, 0.9, 0))[1],
            "idiomatic": rate_of("ok")}
    levels = {"new": 2, "retype": 1, "idiomatic": 1}
    budget = new * tok["new"] + retype * tok["retype"] + idiomatic * tok["idiomatic"]
    def open_(retype: bool) -> list[str]:      # what `claude_convert.py pick` offers: every entry captured, never tried
        return [c.name for c in cc.candidates(max_bytes=max_bytes, retype=retype, order=order)
                if not cc.blocked_entries(c.name) and not cc.tried(c.name)]
    pool = {"new": open_(False), "retype": open_(True)}
    fresh, retry, skipped = idiomatic_pool(max_bytes, order)
    kind = {n: kind_of(memory_blockers(n)) for n in retry + fresh}
    pool["idiomatic"] = sorted(retry + fresh, key=lambda n: -rate_of(kind[n]))   # stable: unlock order within a kind
    kinds = sorted(levels, key=lambda k: -(levels[k] * rate[k] / tok[k]))
    take = {k: 0 for k in levels}
    spent = 0.0
    for k in kinds:
        while take[k] < len(pool[k]) and spent + tok[k] <= budget:
            take[k] += 1
            spent += tok[k]
    names = pool["idiomatic"][:take["idiomatic"]]
    plan = {"new": take["new"], "retype": take["retype"], "idiomatic": names,
            "retry": [n for n in names if n in retry], "budget": budget, "spent": spent,
            "predicted_levels": sum(take[k] * levels[k] * rate[k] for k in ("new", "retype"))
                                + sum(rate_of(kind[n]) for n in names),
            "kinds": dict(Counter(kind[n] for n in names)),
            "rank": kinds, "rate": rate, "tokens_per_attempt": tok,
            "pools": {k: len(v) for k, v in pool.items()}, "skipped": dict(skipped)}
    SCHED.mkdir(parents=True, exist_ok=True)
    with (SCHED / "picked.jsonl").open("a") as f:
        f.write(json.dumps({"time": time.strftime("%Y-%m-%d %H:%M"), **{k: v for k, v in plan.items() if k != "idiomatic"},
                            "idiomatic_n": len(names)}) + "\n")
    return plan


def level0_blockers(max_bytes: int = 400) -> Counter:
    """Why the lifted-only units (live: not dead code, not wireless) are not in the new-conversion pool: not executed
    by any route or session, executed with no captured calls (a capture run clears it, no model), over MAX_BYTES,
    another entry point without captured calls (nothing would test its adapter), tried and failed, or open (in the pool)."""
    import claude_convert as cc
    import funcindex
    units = funcindex.lifted_units(funcindex.LIFTED_DIR)
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    skip = ns.dead_code() | ns.out_of_scope() | set(ns.internal_typed())
    out = Counter()
    for n, u in units.items():
        if n in readable or n in skip:
            continue
        r = None
        if n not in executed() and n not in cc.synthetic():
            k = "not executed"
        elif n not in snapshots():
            k = "executed, no captured calls"
        elif cc.too_long(n, u, max_bytes):
            k = f"captured, over {max_bytes} bytes"
        elif cc.blocked_entries(n):
            k = "captured, another entry point is not"
        elif (r := cc.load_result(n)) and not r.get("passed"):
            k = "tried, failed"
        elif r:
            k = "passed, not installed"
        else:
            k = "open"
        out[k] += 1
    return out


def held() -> dict[str, list[str]]:
    """{blocker kind: parts it holds} over the typed parts that are not idiomatic (the struct/symbol work queue)."""
    out: dict[str, list[str]] = defaultdict(list)
    for name in ns.typed_parts():
        if not ns.part_failures(name):
            continue
        for k in blockers(name):
            out[k].append(name)
    return dict(out)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--json", action="store_true")
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("plan")
    p.add_argument("--new", type=int, default=100)
    p.add_argument("--retype", type=int, default=40)
    p.add_argument("--idiomatic", type=int, default=40)
    w = sub.add_parser("why")
    w.add_argument("name")
    s = sub.add_parser("split")
    s.add_argument("--hours", type=float, default=36)
    sub.add_parser("costs")
    sub.add_parser("held")
    opt = ap.parse_args()
    if opt.cmd == "split":
        r = split(opt.hours)
        print(json.dumps(r, indent=1))
    elif opt.cmd == "costs":
        for k, (t, r, n) in tool_costs().items():
            print(f"{k:10} {t / 1e3:6.1f}k tokens per attempt, pass rate {r:.0%} over {n} attempts")
        print(f"idiomatic rewrites of the last 48 h by the worst blocker of the code they were asked about "
              f"(below {MIN_RATE:.0%} installed: not sent to a model):")
        for k, (a, i, t) in sorted(kind_rates().items(), key=lambda kv: -kv[1][0]):
            print(f"  {k:9} {a:4} attempts {i:4} installed {i / a:4.0%}  {t / 1e6:5.2f}M tokens  "
                  f"{t / max(i, 1) / 1e3:5.0f}k per install{'  (not sent)' if k != 'ok' and i / a < MIN_RATE else ''}")
    elif opt.cmd == "why":
        b = blockers(opt.name)
        print(f"{opt.name}: idiomatic {ns.idiomatic(opt.name)}; failures {ns.part_failures(opt.name)}")
        for k, v in b.items():
            label, who, _ = KINDS.get(k, (k, "", False))
            print(f"  {k}: {v}  ({label}; cleared by {who})" if who else f"  {k}: {v}")
        if not b:
            print("  no blocker: a model rewrite can take it to its next level")
    elif opt.cmd == "held":
        print("lifted-only units (level 0 -> 2 needs the new-conversion pool):")
        for k, n in level0_blockers().most_common():
            print(f"{n:5}  {k}")
        print("typed parts that fail idiomatic(), by blocker (a part can have several):")
        for k, v in sorted(held().items(), key=lambda kv: -len(kv[1])):
            label, who, _ = KINDS.get(k, (k, "", False))
            print(f"{len(v):5}  {k}{f' ({who})' if who else ''}: {', '.join(v[:4])}")
    else:
        plan = batch_plan(opt.new, opt.retype, opt.idiomatic)
        if opt.json:
            print(json.dumps(plan))
            return
        print(f"budget {plan['budget'] / 1e6:.2f}M tokens (the fixed counts --new {opt.new} --retype {opt.retype} "
              f"--idiomatic {opt.idiomatic}); spent {plan['spent'] / 1e6:.2f}M")
        print(f"rank by levels per token: {', '.join(plan['rank'])}; pass rates "
              + ", ".join(f"{k} {v:.0%}" for k, v in plan['rate'].items())
              + "; tokens per attempt " + ", ".join(f"{k} {v / 1e3:.1f}k" for k, v in plan['tokens_per_attempt'].items()))
        print(f"pools {plan['pools']}; idiomatic skipped {plan['skipped']}")
        print(f"take: new {plan['new']}, retype {plan['retype']}, idiomatic {len(plan['idiomatic'])} "
              f"({len(plan['retry'])} retries); predicted {plan['predicted_levels']:.0f} C levels")

if __name__ == "__main__":
    main()
