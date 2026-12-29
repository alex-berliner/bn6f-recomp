#!/usr/bin/env python3
"""Pointer pass: take the numeric uses off the struct pointer fields, so that gen_structs can type them.

  tools/ptr_pass.py stats [--game DIR] [--show]   per field: uses by kind, what is left in the way, which fields would flip
  tools/ptr_pass.py list [--game DIR]             the groups (fields whose last blockers are wraps) the batch would take
  tools/ptr_pass.py show NAME... [--game DIR]     the diff of those parts
  tools/ptr_pass.py check NAME... [--game DIR]    farm.test each changed part (all must pass)
  tools/ptr_pass.py apply NAME... [--game DIR]    write those parts in place (no test)
  tools/ptr_pass.py flip [FIELD...] [--game DIR]  the whole tree and the header at once: see "Flip"

No model. `python3 tools/abi/gen_structs.py --ptr-uses` lists, for the 16 pointer fields that have a known pointee
and are still `u32` in cport/include/bn6f_structs.h, the uses that keep them so. The generator types a field when
every use of it is one that means the same for a u32 and for a `T *` (tools/abi/gen_structs.py: safe_use). This
pass rewrites the other uses into those forms, so that the field flips; then the struct pass drops the `G(T, ...)`
casts around the typed field, and a part that follows such a field is no longer held back by the G ban of idiomatic().

  null    `p->F = 0;`           ->  `p->F = NULL;`        (NULL is the constant 0 in bn6f_equates.h: both field types take it)
  wrap    `u32 x = p->F + 4;`   ->  `u32 x = (uintptr_t)p->F + 4;`   a number made of the pointer on purpose: integer
                                    arithmetic, no scaling by sizeof(*F); an integer cast before the field is safe
                                    whatever follows it. Used where no other form keeps the behaviour: a local that
                                    struct_infer types (`u32 g = eToolkit.GameStatePtr;` becomes `GameState *g`) is left to it.

Left as they are, counted per field (they keep the field a u32 until the step named in the second column has run):

  store: u32 parameter   `obj->F = parent_addr;`      struct_sig retypes the parameter to `T *`, then the store is a pointer store
  store: u32 value       `obj->F = spawned.r7;`       a register or result value: the callee gets a typed result first
  store: pointer value   `p->F = (uintptr_t)q;`      q is a pointer already: the edit `p->F = q;` needs the typed field
  store: global address  `p->F = A_eName;`            `&eName` needs the typed field
  infer                  `u32 g = eToolkit.F;`        struct_infer / struct pass type the local first
  compound, address-of   `p->F += 4;` `&p->F`        no form keeps the behaviour: these block the field for good

A field is READY when only null and wrap uses are left. Each edit is kept only if the part's GBA object code (cast_pass's
compare: arm-none-eabi-gcc with the Makefile flags, one object per part) is identical with it; a field whose edit
changes the code is not ready ("differs"). Parts of ready fields that share a part form one group: a group is installed
all at once (`batch --ptr-pass N`), then the batch runs tools/header_sync.py, which writes the flipped header from the
tree it is going to build, and the suite proves the rest. Results in build-claude-convert/_ptrs/NAME, reused by input
hash as the other mechanical steps; docs/PROCESS.md, "Pointer pass".

Flip (2026-12-21). A field that code stores into cannot get there one part at a time: `p->F = q;` with a `T *q` only
compiles once F is a `T *`. `flip` types the fields and rewrites every use in the same step, in every source file:

  store   `p->F = (uintptr_t)q;`, q a `T *`    ->  `p->F = q;`       (ObjectHeader * <-> a struct it is the prefix of: a cast)
          `p->F = o->F2;`, F2 a field to a T   ->  as it is
          `p->F = A_eName;`, eName a T         ->  `p->F = &eName;`
          `p->F = v;`, v a number              ->  `p->F = G(T, v);`  (a callee or parameter that is not typed yet)
          `p->F = 0;`                          ->  `p->F = NULL;`
  read    `f(p->F)`, `u32 x = p->F;`, `p->F + 4` ->  `(uintptr_t)p->F`   (struct_pass and struct_sig then type the reader)

A field with a compound assignment or its address taken is left out. Then the header is written with the fields held
typed (gen_structs --hold-typed) and every file is compiled for both targets; the GBA object code and the route suite
prove the rest. tools/header_sync.py keeps such a field typed afterwards, because going back to u32 does not compile.
"""
from __future__ import annotations

import argparse
import dataclasses
import difflib
import hashlib
import json
import os
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402
import cast_pass as cp  # noqa: E402
import gen_structs as gs  # noqa: E402

OUT = ROOT / "build-claude-convert" / "_ptrs"
CACHE = OUT / "cache"
GAME = ROOT / "cport" / "src" / "game"
HEADER = ROOT / "cport" / "include" / "bn6f_structs.h"
VERSION = 2
U32_FIELD = re.compile(r"^\s+u32(?:_a\d)? (\w+)(?:\[\d+\])?;\s*/\* 0x\w+ -> ([A-Z]\w*) \*/$", re.M)
DECL = re.compile(r"\b(?:u32|s32|int|unsigned)\s+(\w+)\s*=\s*$")
COMPOUND = re.compile(r"\s*(?:\+\+|--|[-+*/%|&^]=|<<=|>>=)")
STORE = re.compile(r"\s*=(?!=)")
NULL_LITERAL = re.compile(r"(\s*=\s*)(\(\s*0\s*\)|0)(\s*;)")
WRAP = "(uintptr_t)"
KINDS = ("safe", "null", "wrap", "infer", "store: u32 parameter", "store: u32 value", "store: pointer value",
         "store: global address", "compound", "address-of", "outside part", "differs")
FIXABLE = ("null", "wrap")


def target_fields(header: Path = HEADER) -> dict[str, str]:
    """Field name -> pointee, for the pointer fields that have a known pointee and are still `u32` in the header.
    A name shared by structs with a typed field of that name does not appear (the header decides per name)."""
    text = header.read_text()
    import header_sync
    typed = header_sync.typed_fields(text)
    return {n: p for n, p in U32_FIELD.findall(text) if n not in typed}


@dataclasses.dataclass
class Use:
    field: str
    kind: str
    line: int
    code: str
    edit: tuple[int, int, str] | None = None     # (lo, hi, new text) in the part text


def store_kind(rhs: str, signature: str) -> str:
    r = rhs.strip()
    m = re.fullmatch(r"(?:\(\s*u32\s*\)\s*)?(?:\(\s*uintptr_t\s*\)\s*)?(\w+)", r)
    if "(uintptr_t)" in r.replace(" ", "") and m:
        return "store: pointer value"
    if m and m[1].startswith("A_"):
        return "store: global address"
    if m and re.search(r"\bu32\s+" + re.escape(m[1]) + r"\b", signature):
        return "store: u32 parameter"
    return "store: u32 value"


def part_uses(text: str, fields: set[str], infer: dict) -> list[Use]:
    """Every use of a field of FIELDS in the part TEXT that is not already one both field types take, with its edit."""
    import lint
    b = gs.blank_comments(text)
    fns = [f for f in lint.scan_file("part.c", text) if f.body != (0, 0)]
    out = []
    for name, start, at, end in gs.field_uses(b, fields):
        before, after = b[max(0, start - 40):start], b[end:end + 40]
        line = b.count("\n", 0, at) + 1
        code = " ".join(b[start:end + 30].splitlines()[0].split())[:80]
        fn = next((f for f in fns if f.body[0] <= start <= f.body[1]), None)
        sig = b[max(0, fn.body[0] - 400):fn.body[0]] if fn else ""
        n = NULL_LITERAL.match(after)
        if n:
            lo = end + n.start(2)
            out.append(Use(name, "null", line, code, (lo, lo + len(n[2]), "NULL")))
        elif gs.safe_use(before, after):
            out.append(Use(name, "safe", line, code))
        elif STORE.match(after):
            semi = b.find(";", end)
            out.append(Use(name, store_kind(b[end + STORE.match(after).end():semi], sig), line, code))
        elif COMPOUND.match(after):
            out.append(Use(name, "compound", line, code))
        elif re.search(r"(?<!&)&\s*$", before):
            out.append(Use(name, "address-of", line, code))
        else:
            d = DECL.search(before[-60:]) if re.match(r"\s*;", after) else None
            if d and fn and (fn.name, d[1]) in infer:
                out.append(Use(name, "infer", line, code))
            else:
                out.append(Use(name, "wrap", line, code, (start, start, WRAP)))
    return out


def text_key(text: str, fields: dict[str, str]) -> str:
    h = hashlib.sha1(f"{VERSION}\n{cp.header_key()}\n{sorted(fields)}\n{text}".encode()).hexdigest()
    return h


def verified(head: str, text: str, uses: list[Use], fields_ok: set[str]) -> tuple[str, Counter, Counter]:
    """The part TEXT with the edits of the uses of FIELDS_OK that keep the GBA object code, and how many edits of each
    kind stayed and how many differ. All together first, one by one when that differs."""
    edits = [u for u in uses if u.edit and u.field in fields_ok]
    kept, differs = Counter(), Counter()
    if not edits:
        return text, kept, differs
    base = cp.signature(cp.code_of(head, text))
    if base is None:
        for u in edits:
            differs[u.field] += 1
        return text, kept, differs

    def make(es):
        return cp.apply_edits(text, [cp.Edit("ptr", (u.edit,)) for u in es])

    if cp.signature(cp.code_of(head, make(edits))) == base:
        for u in edits:
            kept[u.field + ":" + u.kind] += 1
        return make(edits), kept, differs
    accepted = []
    for u in edits:
        if cp.signature(cp.code_of(head, make(accepted + [u]))) == base:
            accepted.append(u)
        else:
            differs[u.field] += 1
    for u in accepted:
        kept[u.field + ":" + u.kind] += 1
    return make(accepted), kept, differs


@dataclasses.dataclass
class Plan:
    part: str
    file: str
    new: str
    old: str
    rep: dict
    entries: tuple = (None,)

    @property
    def changes(self) -> bool:
        return self.new != self.old


@dataclasses.dataclass
class Analysis:
    fields: dict[str, Counter]          # field -> use kind -> count (over the whole tree)
    ready: set[str]                     # fields whose uses are all safe, null or wrap and whose edits keep the object code
    plans: list[Plan]                   # the parts of the ready fields, rewritten
    groups: list[list[str]]             # the plans' part names, grouped (parts that share a ready field)
    where: dict[str, list[tuple[str, Use]]]     # field -> (part, use) of every use that is not safe


def analyse(game: Path = GAME, header: Path = HEADER) -> Analysis:
    import struct_pass
    fields = target_fields(header)
    struct_pass.use_infer(game)
    infer = struct_pass.INFER
    parts = cp.file_parts(game)
    names = set(fields)
    uses: dict[str, list[Use]] = {}
    for n, (_, _, text) in parts.items():
        if any(re.search(r"(?:\.|->)\s*" + re.escape(f) + r"\b", text) for f in names):
            uses[n] = part_uses(text, names, infer)
    counts: dict[str, Counter] = {f: Counter() for f in names}
    where: dict[str, list[tuple[str, Use]]] = defaultdict(list)
    for n, us in uses.items():
        for u in us:
            counts[u.field][u.kind] += 1
            if u.kind != "safe":
                where[u.field].append((n, u))
    # uses outside the parts (a file's head, a header) are counted too: they cannot be rewritten here
    outside = outside_uses(game, names)
    for f, k in outside.items():
        counts[f]["outside part"] += k
    ready = {f for f, c in counts.items() if sum(c[k] for k in KINDS if k not in ("safe",) + FIXABLE + ("differs",)) == 0
             and sum(c[k] for k in FIXABLE) > 0}
    # the edits of the ready fields, checked part by part (cached by the part's text and the header)
    plans: list[Plan] = []
    bad: Counter = Counter()
    for n, us in sorted(uses.items()):
        mine = {u.field for u in us if u.edit and u.field in ready}
        if not mine:
            continue
        file, head, text = parts[n]
        key = text_key(text, fields) + ":" + ",".join(sorted(mine))
        f = CACHE / key[:2] / f"{key}.json"
        try:
            rec = json.loads(f.read_text())
        except (OSError, ValueError):
            new, kept, differs = verified(head, text, us, mine)
            rec = {"new": new, "kept": dict(kept), "differs": dict(differs)}
            f.parent.mkdir(parents=True, exist_ok=True)
            f.write_text(json.dumps(rec))
        for fl, k in rec["differs"].items():
            bad[fl] += k
        if rec["new"] != text:
            plans.append(Plan(n, file, rec["new"], text, {"kept": rec["kept"], "fields": sorted(mine)}))
    for f in bad:
        counts[f]["differs"] = bad[f]
        ready.discard(f)
    # a field that did not verify takes its edits back out: the plans are rebuilt without it
    if bad:
        rebuilt = []
        for p in plans:
            mine = set(p.rep["fields"]) - set(bad)
            if mine == set(p.rep["fields"]):
                rebuilt.append(p)
                continue
            if not mine:
                continue
            file, head, text = parts[p.part]
            new, kept, differs = verified(head, text, uses[p.part], mine)
            if new != text:
                rebuilt.append(Plan(p.part, file, new, text, {"kept": dict(kept), "fields": sorted(mine)}))
        plans = rebuilt
    return Analysis(counts, ready, plans, group_parts(plans), where)


def outside_uses(game: Path, names: set[str]) -> Counter:
    """Unsafe uses in the hand-written C that is not a game part: the part-less files and the headers (counted as blockers)."""
    out: Counter = Counter()
    for f in gs.source_files(str(game)):
        text = cformat.read(f)
        if Path(f).parent == game and cp.PART_HEADER.search(text):
            head = text[:cp.PART_HEADER.search(text).start()]
            body = head
        else:
            body = text
        b = gs.blank_comments(body)
        for name, start, at, end in gs.field_uses(b, names):
            if not gs.safe_use(b[max(0, start - 40):start], b[end:end + 40]):
                out[name] += 1
    return out


def group_parts(plans: list[Plan]) -> list[list[str]]:
    """Plans that share a ready field are one group (installed together); smallest groups first."""
    by_field: dict[str, list[str]] = defaultdict(list)
    for p in plans:
        for f in p.rep["fields"]:
            by_field[f].append(p.part)
    parent = {p.part: p.part for p in plans}

    def find(x: str) -> str:
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for ps in by_field.values():
        for q in ps[1:]:
            parent[find(q)] = find(ps[0])
    groups: dict[str, list[str]] = defaultdict(list)
    for p in plans:
        groups[find(p.part)].append(p.part)
    return sorted((sorted(g) for g in groups.values()), key=lambda g: (len(g), g))


def plans(game: Path = GAME, only: set[str] | None = None) -> list[Plan]:
    return [p for p in analyse(game).plans if only is None or p.part in only]


def body_of(plan: Plan) -> str:
    return plan.new.split("\n", 1)[1] if plan.new.startswith("/* ──") else plan.new


def stub(name: str) -> None:
    (OUT / name).mkdir(parents=True, exist_ok=True)
    f = OUT / name / "result.json"
    if not f.exists():
        f.write_text(json.dumps({"name": name, "passed": False, "winner": False, "installed": False, "ptrs": True,
                                 "attempts": [], "tokens": 0}, indent=1) + "\n")


def prepare(names: list[str], game: Path = GAME, store: Path = OUT, test: bool = True) -> dict[str, dict]:
    """Rewrite the parts NAMES, test each with farm.py and keep new_part.c and result.json in STORE/NAME."""
    import struct_pass
    out = {}
    for pl in plans(game, set(names)):
        ok, report = struct_pass.check_part(pl.part, body_of(pl)) if test else (True, "not tested")
        if not ok and test:
            old = pl.old.split("\n", 1)[1] if pl.old.startswith("/* ──") else pl.old
            if not struct_pass.check_part(pl.part, old)[0]:
                ok, report = True, "the part fails farm.test before the pass too; the identical GBA object is the proof"
        conv = Counter()
        for k, v in pl.rep["kept"].items():
            conv[k.split(":", 1)[1]] += v
        rec = {"name": pl.part, "passed": ok, "winner": ok, "installed": False, "ptrs": True,
               "converted": dict(conv), "fields": pl.rep["fields"], "left": {}, "attempts": [], "tokens": 0,
               "input_hash": struct_pass.input_hash(pl.old), "report": "" if ok else report[:1500]}
        (store / pl.part).mkdir(parents=True, exist_ok=True)
        (store / pl.part / "new_part.c").write_text(pl.new + "\n")
        (store / pl.part / "result.json").write_text(json.dumps(rec, indent=1) + "\n")
        out[pl.part] = rec
    return out


def apply(names: list[str], game: Path = GAME, store: Path | None = OUT) -> list[str]:
    import struct_pass
    return struct_pass.apply(names, game, store, planner=plans)


def restore(names: list[str], game: Path = GAME, store: Path = OUT) -> list[str]:
    import struct_pass
    return struct_pass.restore(names, game, store)


def ranked(game: Path = GAME) -> list[list[Plan]]:
    """The groups, smallest first (a group is installed all at once)."""
    a = analyse(game)
    by = {p.part: p for p in a.plans}
    return [[by[n] for n in g] for g in a.groups]


def blocked_report(a: Analysis) -> dict[str, dict]:
    """Per field: counts by kind, the blockers left after this pass (everything but safe, null, wrap), the ones struct_sig
    and struct_infer can still remove, and whether the field flips."""
    out = {}
    for f, c in sorted(a.fields.items(), key=lambda kv: sum(kv[1][k] for k in KINDS if k not in ("safe",) + FIXABLE)):
        left = {k: c[k] for k in KINDS if c[k] and k not in ("safe",) + FIXABLE}
        later = sum(c[k] for k in ("infer", "store: u32 parameter"))
        out[f] = {"safe": c["safe"], "null": c["null"], "wrap": c["wrap"], "left": left,
                  "after pass": sum(left.values()), "after struct_sig and infer": sum(left.values()) - later,
                  "flips": f in a.ready or (not left and not any(c[k] for k in FIXABLE))}
    return out


# ── flip: the fields and every use of them in one step ──────────────────────────────────────────────────────

def path_type(tree, owner: str, fn, expr: str, fields: dict[str, str]) -> str | None:
    """The struct EXPR points to when it is a `T *` variable or a path that ends in a typed pointer field (one of FIELDS,
    or one the header types already)."""
    import struct_pass
    import struct_sig
    m = struct_pass.model()
    e = expr.strip()
    if re.fullmatch(r"[A-Za-z_]\w*", e):
        return struct_sig.pointer_vars(tree.text[owner], tree.blank(owner), fn).get(e) if fn else None
    last = re.search(r"(?:\.|->)(\w+)$", e)
    if last and re.fullmatch(r"[\w.>\[\]() ,-]+", e):
        if last[1] in fields:
            return m.canon(fields[last[1]])
        known = struct_pass.pointer_pointees().get(last[1])
        if known and len(known) == 1:
            return next(iter(known))
    return None


def stored(tree, owner: str, fn, rhs: str, T: str, fields: dict[str, str]) -> tuple[str, str]:
    """(kind, text) of the value RHS stored into a field that becomes `T *`."""
    import struct_pass
    m = struct_pass.model()
    r = rhs.strip()
    if r in ("0", "NULL", "(0)"):
        return "null", "NULL"
    bare = re.sub(r"^(?:\(\s*u32\s*\)\s*)?(?:\(\s*uintptr_t\s*\)\s*)?", "", r)
    have = path_type(tree, owner, fn, bare, fields)
    if have:
        if have == m.canon(T):
            return "pointer", bare
        if m.compatible(T, have):
            return "pointer cast", f"({T} *){bare}"
    if r.startswith("A_") and m.canon(m.globals.get(r[2:], "")) == m.canon(T):
        return "global", "&" + r[2:]
    if re.match(r"G\(\s*" + T + r"\s*,", r):
        return "pointer", r
    return "number", f"G({T}, {r})"


def flip(game: Path = GAME, only: set[str] | None = None, write: bool = True) -> tuple[dict[str, str], Counter, dict[str, str]]:
    """({field: pointee} that flip, the edits by kind, {field: why not}); writes every file that changes and the header."""
    import header_sync
    import struct_sig
    fields = {f: t for f, t in target_fields().items() if not only or f in only}
    paths = {f: Path(f) for f in gs.source_files(str(game))}
    source = lambda p: cformat.read(p) if p.parent == game else p.read_text(errors="replace")  # noqa: E731
    tree = struct_sig.Tree({f: source(p) for f, p in paths.items()}, {f: f for f in paths})
    left: dict[str, str] = {}
    for f in tree.text:
        b = tree.blank(f)
        for name, start, _, end in gs.field_uses(b, set(fields)):
            if COMPOUND.match(b[end:end + 40]):
                left[name] = f"compound assignment in {Path(f).name}"
            elif re.search(r"(?<!&)&\s*$", b[max(0, start - 40):start]) and not re.search(r"[\w)\]]\s*&\s*$", b[max(0, start - 40):start]):
                left[name] = f"address taken in {Path(f).name}"
    fields = {f: t for f, t in fields.items() if f not in left}
    done: Counter = Counter()
    for f in tree.text:
        b, t = tree.blank(f), tree.text[f]
        fns = tree.fns(f)
        starts = [x.start for x in fns]
        edits: list[tuple[int, int, str]] = []
        import bisect
        for name, start, _, end in gs.field_uses(b, set(fields)):
            i = bisect.bisect_right(starts, start) - 1
            fn = fns[i] if i >= 0 and start <= fns[i].body[1] else None
            before, after = b[max(0, start - 60):start], b[end:end + 60]
            st = STORE.match(after)
            if st:
                lo = end + st.end()
                hi = b.find(";", lo)
                kind, new = stored(tree, f, fn, t[lo:hi], fields[name], fields)
                done[f"store: {kind}"] += 1
                edits.append((lo, hi, " " + new))        # unchanged text too: it keeps the reads inside it as they are
            elif not gs.safe_use(before, after):
                if re.search(r"(?:\w|\))\s*\*+\s*\w+\s*=\s*$", before):      # already a pointer declaration
                    continue
                done["read"] += 1
                edits.append((start, start, WRAP))
        # a read inside the value of a store: the store's edit replaces the text, so its reads are dropped
        whole = [(lo, hi) for lo, hi, _ in edits if hi > lo]
        edits = [e for e in edits if e[1] > e[0] or not any(lo <= e[0] < hi for lo, hi in whole)]
        for lo, hi, new in sorted(edits, reverse=True):
            t = t[:lo] + new + t[hi:]
        if write and t != source(paths[f]):
            cformat.write(paths[f], t) if paths[f].parent == game else paths[f].write_text(t)
    if write and fields:
        typed = header_sync.typed_fields(HEADER.read_text())
        header_sync.generate(HEADER, header_sync.LINKER, str(game), typed | set(fields), set(left))
    return fields, done, left


def main() -> None:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    for n in ("stats", "list", "show", "check", "apply"):
        p = sub.add_parser(n)
        p.add_argument("--game", default=str(GAME))
        if n in ("show", "check", "apply"):
            p.add_argument("names", nargs="+")
    p = sub.add_parser("flip")
    p.add_argument("--game", default=str(GAME))
    p.add_argument("names", nargs="*", help="fields (default: all with a known pointee)")
    a = ap.parse_args()
    game = Path(a.game)
    if a.cmd == "flip":
        fields, done, left = flip(game, set(a.names) or None)
        print("typed: " + (", ".join(f"{f} -> {t} *" for f, t in sorted(fields.items())) or "-"))
        print("edits: " + ", ".join(f"{k} {v}" for k, v in done.most_common()))
        for f, why in left.items():
            print(f"left: {f}: {why}")
        return
    if a.cmd == "stats":
        an = analyse(game)
        rep = blocked_report(an)
        for f, r in rep.items():
            print(f"{f}: safe {r['safe']}, null {r['null']}, wrap {r['wrap']}; left {r['after pass']} "
                  f"({', '.join(f'{k} {v}' for k, v in r['left'].items()) or 'none'}); "
                  f"after struct_sig and infer {r['after struct_sig and infer']}; " + ("FLIPS" if r["flips"] else "stays u32"))
        n = sum(1 for r in rep.values() if r["flips"])
        print(f"{len(rep)} u32 fields with a known pointee; {n} flip after the pass; {len(an.plans)} parts change in "
              f"{len(an.groups)} groups; edits " + ", ".join(f"{k} {v}" for k, v in sorted(Counter(
                  k.split(':', 1)[1] for p in an.plans for k, v in p.rep['kept'].items() for _ in range(v)).items())))
    elif a.cmd == "list":
        for g in ranked(game):
            print(f"{len(g)} parts\t{','.join(sorted({f for p in g for f in p.rep['fields']}))}\t{' '.join(p.part for p in g)}")
    elif a.cmd == "show":
        for pl in plans(game, set(a.names)):
            sys.stdout.writelines(difflib.unified_diff(pl.old.splitlines(True), pl.new.splitlines(True), pl.part, pl.part))
    elif a.cmd == "apply":
        print("installed:", " ".join(apply(a.names, game, None)))
    else:
        for n, r in prepare(a.names, game, OUT).items():
            print(n, "passed" if r["passed"] else "FAILED\n" + r["report"])


if __name__ == "__main__":
    main()
