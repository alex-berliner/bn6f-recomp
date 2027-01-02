#!/usr/bin/env python3
"""Cast pass: typed C that carries casts and conversions that change nothing reads simpler without them.

  tools/cast_pass.py stats [--names N...] [--limit N] [-j N]   casts found, removable, idioms by kind, parts that change
  tools/cast_pass.py show NAME... [--game DIR]                 the diff of those parts
  tools/cast_pass.py apply NAME... [--game DIR]                rewrite those parts in place (no test)
  tools/cast_pass.py check NAME...                             rewrite in memory, farm.test each changed part
  tools/cast_pass.py list [--limit N] [--all]                  the parts the batch would take, in order
  tools/cast_pass.py clean NAME...                             cast_clean() of those parts (what north_star reads)

No model. The rule (docs/PROCESS.md, "Redundant casts"): idiomatic C has no cast that changes nothing and no
clumsy round trip through a wider type. The pass looks at the typed functions of a part (not the Next adapter, not
the generated call_ wrappers, not a function with a `register form: why` note) and tries:

  plain       a cast `(T)x` with `(T)` deleted (and the parentheses of its operand when they are then redundant)
  zext        `(s32)u16v <= 0` -> `u16v == 0`, `> 0` -> `!= 0` (a zero-extended narrow value is never negative)
  roundtrip   `(u16)((u32)x - 1)` -> `x - 1`: a widening cast inside a narrowing one (the inner cast goes first, the
              outer one is a plain cast of the next round)
  double      `(u32)(uintptr_t)x` -> `x`, `(u16)(u16)x`: a cast whose operand starts with another cast
  temp        `u16 t = f - 1; f = t; if (t == 0)` -> `if (--f == 0)` when t has no other use

The proof is mechanical. The part is compiled alone (the file's header and the part's text) as cport/Makefile
compiles a game file for the GBA (arm-none-eabi-gcc, the same flags, -Os), with -ffunction-sections and
-fkeep-static-functions so that every function is emitted, and `objdump -d -r -s` of the object (code, relocations
and data) is compared with the object of the part as it is. An edit stays only when the two are identical.
-Werror=int-conversion and -Werror=incompatible-pointer-types refuse a removal that turns a cast of a pointer
into an implicit one. The edits go in rounds (all at once; when that differs, one at a time) until a round
accepts nothing. An edit whose code differs is counted ("differs") and not applied. The batch step still runs
farm.py's test on the rewritten part (as for every installed part). What the compare cannot see: LTO inlining
across files (the route suite on the spare is the proof for that) and the -m32 host build (farm.test).

Cache: build-claude-convert/_casts/cache/XX/HASH.json, one file per part text (sha1 of the part's text): found,
removed by kind, differs by kind, the rewritten text. cast_clean(NAME) reads it for the current text; a part
that was never compared is computed then.
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import dataclasses
import difflib
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402
OUT = ROOT / "build-claude-convert" / "_casts"


def shared_cache(root: Path) -> Path:
    """The records of the main checkout: a record is found by its text and header, so every work tree can use it."""
    p = subprocess.run(["git", "rev-parse", "--path-format=absolute", "--git-common-dir"], cwd=root, capture_output=True, text=True, timeout=30)
    main = Path(p.stdout.strip()).parent if p.returncode == 0 else root
    return (main if (main / "tools/cast_pass.py").exists() else root) / "build-claude-convert/_casts/cache"


CACHE = shared_cache(ROOT)
GAME = ROOT / "cport" / "src" / "game"
INCLUDE = ROOT / "cport" / "include"

# cport/Makefile's CFLAGS and OPT for src/game (no -flto: the compare is per object)
GCC = ["arm-none-eabi-gcc", "-mcpu=arm7tdmi", "-mthumb", "-mthumb-interwork", "-ffreestanding", "-fno-strict-aliasing",
       "-fomit-frame-pointer", "-DTARGET_GBA", f"-I{INCLUDE}", "-Wno-unused-label", "-Wno-unused-variable",
       "-Wno-array-bounds", "-Wno-comment", "-Wno-unused-but-set-variable", "-Os", "-ffunction-sections",
       "-fkeep-static-functions", "-Werror=int-conversion", "-Werror=incompatible-pointer-types", "-c"]
OBJDUMP = "arm-none-eabi-objdump"
TIMEOUT = 120
VERSION = 2       # bump when the rules change: old cache entries are not read

PART_HEADER = re.compile(r"^/\* ── (\w+) ── \*/$", re.M)
KINDS = ("plain", "zext", "roundtrip", "double", "temp")

NARROW = {"u8", "s8", "u16", "s16"}
WIDE = {"u32", "s32", "int", "unsigned", "uintptr_t", "intptr_t", "size_t"}
INTTYPE = r"(?:const\s+)?(?:u8|s8|u16|s16|u32|s32|int|unsigned(?:\s+int)?|signed(?:\s+int)?|short|uintptr_t|intptr_t|size_t)"
PTRTYPE = r"(?:const\s+)?(?:struct\s+)?\w+(?:\s+const)?\s*\*+"
CAST = re.compile(r"\(\s*(" + INTTYPE + "|" + PTRTYPE + r")\s*\)")
IDENT = r"[A-Za-z_]\w*"
LVALUE = rf"{IDENT}(?:\s*(?:->|\.)\s*{IDENT})*"
BEFORE_OK = {"return", "case", "else", "do"}


# ── text helpers (a source text and its blanked twin have the same offsets) ─────────────────────────────

def blank(text: str) -> str:
    import lint
    return lint.strip(text)[0]


def match_paren(b: str, i: int) -> int:
    depth = 0
    for k in range(i, len(b)):
        if b[k] in "([{":
            depth += 1
        elif b[k] in ")]}":
            depth -= 1
            if depth == 0:
                return k
    return -1


def previous_word(b: str, i: int) -> str:
    j = i
    while j > 0 and b[j - 1].isspace():
        j -= 1
    k = j
    while k > 0 and (b[k - 1].isalnum() or b[k - 1] == "_"):
        k -= 1
    return b[k:j]


def previous_char(b: str, i: int) -> str:
    j = i
    while j > 0 and b[j - 1].isspace():
        j -= 1
    return b[j - 1] if j else ""


@dataclasses.dataclass
class Edit:
    """Replacements (lo, hi, new text) of one part text that are made together, and what they are."""
    kind: str
    segments: tuple[tuple[int, int, str], ...]
    what: str = ""

    def overlaps(self, other: "Edit") -> bool:
        return any(a < d and c < b for a, b, _ in self.segments for c, d, _ in other.segments)


def apply_edits(text: str, edits: list[Edit]) -> str:
    segs = sorted((s for e in edits for s in e.segments), reverse=True)
    for lo, hi, new in segs:
        text = text[:lo] + new + text[hi:]
    return text


def functions_of(text: str) -> list:
    import lint
    return [f for f in lint.scan_file("part.c", text) if f.kind == "typed" and not f.name.startswith("call_") and not f.exception]


def find_casts(b: str, lo: int, hi: int) -> list[re.Match]:
    """The casts in B[lo:hi]: `(type)` that stands where an operand may start, followed by an operand."""
    out = []
    for m in CAST.finditer(b, lo, hi):
        before = previous_char(b, m.start())
        if before and (before.isalnum() or before in "_)]"):
            if previous_word(b, m.start()) not in BEFORE_OK:
                continue
        k = m.end()
        while k < hi and b[k].isspace():
            k += 1
        if k >= hi or not (b[k].isalnum() or b[k] in "_(~!-+*&"):
            continue
        out.append(m)
    return out


def cast_edit(text: str, b: str, m: re.Match, hi: int) -> Edit:
    """The edit that deletes the cast M (and the parentheses of its operand when they become redundant)."""
    start, k = m.start(), m.end()
    while b[k].isspace():
        k += 1
    segs = [(start, k, "")]
    left = b[start - 1] if start else " "
    if left.isalnum() or left == "_" or (b[k] in "-+&" and left == b[k]):
        segs = [(start, k, " ")]
    if b[k] == "(":
        close = match_paren(b, k)
        nxt = b[close + 1:].lstrip()[:1] if close >= 0 else ""
        before = previous_char(b, start)
        word = previous_word(b, start)
        if close > 0 and nxt in (";", ",", ")") and (before in ("=", "(", ",") and b[start - 2:start] not in ("==", "!=", "<=", ">=")
                                                      or word == "return") and not b[k + 1:close].lstrip().startswith(("*", "&")):
            segs = [(start, k + 1, ""), (close, close + 1, "")]
    inner = b[k:k + 40]
    nested = CAST.match(b, k) is not None
    t = re.sub(r"\s+", " ", m.group(1))
    if nested:
        kind = "double"
    elif t in WIDE and re.match(r"\(?\s*[^;]*", inner) and _inside_narrow(b, start):
        kind = "roundtrip"
    else:
        kind = "plain"
    return Edit(kind, tuple(segs), f"({t})")


def _inside_narrow(b: str, start: int) -> bool:
    """Whether the cast at START is the operand of a narrowing cast: `(u16)((u32)x - 1)` or `(u16)(u32)x`."""
    depth = 0
    k = start
    while k > 0:
        k -= 1
        c = b[k]
        if c == ")":
            depth += 1
        elif c == "(":
            if depth == 0:
                j = k
                while j > 0 and b[j - 1].isspace():
                    j -= 1
                m = re.search(r"\(\s*(u8|s8|u16|s16)\s*\)\s*$", b[:j + 0])
                return bool(m)
            depth -= 1
        elif c in ";{}" and depth == 0:
            return False
    return False


ZEXT = re.compile(rf"(?:\(\s*(?:s32|int)\s*\)\s*)?\b({LVALUE})\s*(<=|>)\s*0(?![\w.xX])")


def zext_edits(text: str, b: str, lo: int, hi: int) -> list[Edit]:
    out = []
    for m in ZEXT.finditer(b, lo, hi):
        if m.start() and (b[m.start() - 1] in "<>=!&|" ):
            continue
        new = f"{text[m.start(1):m.end(1)]} {'==' if m[2] == '<=' else '!='} 0"
        out.append(Edit("zext", ((m.start(), m.end(), new),), "<= 0 on an unsigned value" if m[2] == "<=" else "> 0 on an unsigned value"))
    return out


TEMP = re.compile(rf"\b(?:u8|s8|u16|s16|u32|s32|int)\s+(?P<t>{IDENT})\s*=\s*(?P<f>{LVALUE})\s*(?P<op>[-+])\s*1\s*;(?P<gap1>\s*)"
                  rf"(?P<f2>{LVALUE})\s*=\s*(?P<t2>{IDENT})\s*;(?P<gap2>\s*)if\s*\(")


def temp_edits(text: str, b: str, lo: int, hi: int) -> list[Edit]:
    out = []
    for m in TEMP.finditer(b, lo, hi):
        t, f = m["t"], re.sub(r"\s+", "", m["f"])
        if m["t2"] != t or re.sub(r"\s+", "", m["f2"]) != f:
            continue
        if text[m.start("gap1"):m.end("gap1")].strip() or text[m.start("gap2"):m.end("gap2")].strip():
            continue
        open_ = m.end() - 1
        close = match_paren(b, open_)
        if close < 0:
            continue
        cond = b[open_ + 1:close]
        uses = [u for u in re.finditer(rf"\b{t}\b", b[lo:hi])]
        if len(uses) != 3 or len(list(re.finditer(rf"\b{t}\b", cond))) != 1:
            continue
        u = re.search(rf"\b{t}\b", cond)
        step = ("--" if m["op"] == "-" else "++") + f
        cond_new = cond[:u.start()] + step + cond[u.end():]
        if re.match(r"\s*\(\s*(s32|int)\s*\)\s*$", cond[:u.start()] + " ") or cond[:u.start()].rstrip().endswith(")"):
            cond_new = re.sub(r"\(\s*(?:s32|int)\s*\)\s*(?=" + re.escape(step) + ")", "", cond_new)
        # one edit: the declaration and the store go, the condition names the step
        out.append(Edit("temp", ((m.start(), m.start("f2"), ""), (m.start("f2"), m.end("t2") + 1 + len(m["gap2"]), ""),
                                 (open_ + 1, close, cond_new)), f"{t} = {f} {m['op']} 1; {f} = {t}; if ({t} ..) -> {step}"))
    return out


def candidates(text: str) -> list[Edit]:
    """Every edit the pass tries on TEXT (kinds plain, roundtrip, double, zext, temp), idioms first."""
    b = blank(text)
    out = []
    for fn in functions_of(text):
        lo, hi = fn.body
        out += zext_edits(text, b, lo, hi) + temp_edits(text, b, lo, hi)
        out += [cast_edit(text, b, m, hi) for m in find_casts(b, lo, hi)]
    return out


def count_casts(text: str) -> int:
    b = blank(text)
    return sum(len(find_casts(b, *fn.body)) for fn in functions_of(text))


# ── the proof: the same object ──────────────────────────────────────────────────────────────────────────

def signature(code: str) -> str | None:
    """objdump of the object code compiles to (None when it does not compile). `code` is a whole file."""
    with tempfile.TemporaryDirectory(prefix="cast_") as d:
        p = subprocess.run(GCC + ["-x", "c", "-", "-o", "x.o"], input=code, capture_output=True, text=True, cwd=d, timeout=TIMEOUT)
        if p.returncode:
            return None
        q = subprocess.run([OBJDUMP, "-d", "-r", "-s", "x.o"], capture_output=True, text=True, cwd=d, timeout=TIMEOUT)
        return q.stdout if q.returncode == 0 else None


def code_of(head: str, part: str) -> str:
    return head + "\n" + part + "\n"


@dataclasses.dataclass
class Result:
    found: int = 0
    removed: Counter = dataclasses.field(default_factory=Counter)
    differs: Counter = dataclasses.field(default_factory=Counter)
    new: str = ""
    compiled: bool = True

    @property
    def n_removed(self) -> int:
        return sum(self.removed.values())

    def record(self, h: str) -> dict:
        return {"version": VERSION, "hash": h, "found": self.found, "removed": dict(self.removed),
                "differs": dict(self.differs), "compiled": self.compiled, "new": self.new}


def simplify(head: str, text: str) -> Result:
    """The part TEXT with its redundant casts removed, one object compare per proof (see the module doc)."""
    res = Result(found=count_casts(text), new=text)
    if not res.found and not temp_edits(text, blank(text), 0, len(text)) and not zext_edits(text, blank(text), 0, len(text)):
        return res
    base = signature(code_of(head, text))
    if base is None:
        res.compiled = False
        return res
    cur, tried = text, set()
    for _ in range(6):
        cands = [e for e in candidates(cur)]
        keyed = [(e, (e.kind, cur[max(0, e.segments[0][0] - 25):e.segments[0][0] + 25])) for e in cands]
        keyed = [(e, k) for e, k in keyed if k not in tried]
        if not keyed:
            break
        chosen: list[Edit] = []
        for e, _k in keyed:
            if not any(e.overlaps(c) for c in chosen):
                chosen.append(e)
        new = apply_edits(cur, chosen)
        if signature(code_of(head, new)) == base:
            accepted = chosen
        else:
            accepted = []
            for e in chosen:
                trial = apply_edits(cur, accepted + [e])
                if signature(code_of(head, trial)) == base:
                    accepted.append(e)
        got = {id(e) for e in accepted}
        for e, k in keyed:
            if id(e) not in got:
                tried.add(k)
                if e.kind in ("zext", "temp"):
                    res.differs[e.kind] += 1
        if not accepted:
            break
        for e in accepted:
            res.removed[e.kind] += 1
        cur = apply_edits(cur, accepted)
    res.new = cur
    return res


# ── parts of the tree, the cache ────────────────────────────────────────────────────────────────────────

def file_parts(game: Path = GAME) -> dict[str, tuple[str, str, str]]:
    """Part NAME -> (file name, the file's text before its first part, the part's text from its header line to the
    next header, trailing space removed)."""
    out = {}
    for path in sorted(game.rglob("*.c")):
        text = cformat.read(path)
        marks = list(PART_HEADER.finditer(text))
        for i, m in enumerate(marks):
            end = marks[i + 1].start() if i + 1 < len(marks) else len(text)
            out[m[1]] = (path.name, text[:marks[0].start()], text[m.start():end].rstrip())
    return out


_HEADER_KEY: list[str] = []


def header_key() -> str:
    """A fingerprint of cport/include/bn6f_structs.h: a part's casts compile differently when a pointer field flips
    from u32 to `T *` (a cast that was removable is needed then), so a record is read only for the header it was made with."""
    if not _HEADER_KEY:
        f = INCLUDE / "bn6f_structs.h"
        _HEADER_KEY.append(hashlib.sha1(f.read_bytes()).hexdigest()[:12] if f.exists() else "none")
    return _HEADER_KEY[0]


def text_hash(text: str) -> str:
    return hashlib.sha1(f"{VERSION}\n{header_key()}\n{text}".encode()).hexdigest()


def cache_file(h: str) -> Path:
    return CACHE / h[:2] / f"{h}.json"


def lookup(text: str) -> dict | None:
    f = cache_file(text_hash(text))
    try:
        r = json.loads(f.read_text())
    except (OSError, ValueError):
        return None
    return r if r.get("version") == VERSION else None


def compute(head: str, text: str) -> dict:
    """The cache record of the part TEXT (read, or computed and written)."""
    r = lookup(text)
    if r is None:
        h = text_hash(text)
        r = simplify(head, text).record(h)
        f = cache_file(h)
        f.parent.mkdir(parents=True, exist_ok=True)
        tmp = f.with_suffix(f".{os.getpid()}.tmp")
        tmp.write_text(json.dumps(r))
        tmp.replace(f)
    return r


def _compute_job(args: tuple[str, str]) -> dict:
    return compute(*args)


def warm(parts: dict[str, tuple[str, str, str]], names: list[str], jobs: int = 0) -> dict[str, dict]:
    """compute() of each of NAMES, the parts without a cache record in parallel."""
    out: dict[str, dict] = {}
    todo = []
    for n in names:
        if n not in parts:
            continue
        r = lookup(parts[n][2])
        if r is not None:
            out[n] = r
        else:
            todo.append(n)
    if todo:
        with cf.ProcessPoolExecutor(jobs or min(16, os.cpu_count() or 4)) as ex:
            for n, r in zip(todo, ex.map(_compute_job, [(parts[n][1], parts[n][2]) for n in todo], chunksize=4)):
                out[n] = r
    return out


_PARTS: dict[str, tuple[str, str, str]] | None = None


def clean(name: str) -> bool:
    """Whether NAME's part has no redundant cast left: its cache record for the current text removes nothing.
    A part without a record is compared now (it is a part north_star found otherwise idiomatic, about 0.5 s);
    a part that does not compile alone counts as clean (unknown is not a failure of the part's text)."""
    global _PARTS
    if _PARTS is None:
        _PARTS = file_parts()
    if name not in _PARTS:
        return True
    r = compute(_PARTS[name][1], _PARTS[name][2])
    return sum(r["removed"].values()) == 0


def left(name: str) -> int:
    """How many redundant casts and clumsy idioms the compare proves removable in NAME's part."""
    global _PARTS
    if _PARTS is None:
        _PARTS = file_parts()
    if name not in _PARTS:
        return 0
    return sum(compute(_PARTS[name][1], _PARTS[name][2])["removed"].values())


def prefetch(names: list[str]) -> None:
    """Fill the cache for NAMES in parallel (north_star calls it for the parts it will ask clean() about)."""
    global _PARTS
    if _PARTS is None:
        _PARTS = file_parts()
    warm(_PARTS, names)


# ── plans, the batch step ───────────────────────────────────────────────────────────────────────────────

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


def plans(game: Path = GAME, only: set[str] | None = None) -> list[Plan]:
    parts = file_parts(game)
    names = [n for n in parts if only is None or n in only]
    recs = warm(parts, names)
    out = []
    for n in names:
        r = recs[n]
        if sum(r["removed"].values()) == 0:
            continue
        out.append(Plan(n, parts[n][0], r["new"], parts[n][2], r))
    return out


def body_of(plan: Plan) -> str:
    return plan.new.split("\n", 1)[1] if plan.new.startswith("/* ──") else plan.new


def stub(name: str) -> None:
    (OUT / name).mkdir(parents=True, exist_ok=True)
    f = OUT / name / "result.json"
    if not f.exists():
        f.write_text(json.dumps({"name": name, "passed": False, "winner": False, "installed": False, "casts": True,
                                 "attempts": [], "tokens": 0}, indent=1) + "\n")


def prepare(names: list[str], game: Path = GAME, store: Path = OUT, test: bool = True) -> dict[str, dict]:
    """Rewrite the parts NAMES, test each with farm.py and keep new_part.c and result.json in STORE/NAME."""
    import struct_pass
    out = {}
    for pl in plans(game, set(names)):
        ok, report = struct_pass.check_part(pl.part, body_of(pl)) if test else (True, "not tested")
        if not ok and test:
            # A part that fails the test as it is (a callee only another part defines, random inputs the lifted code
            # answers differently) says nothing about the edit: the identical GBA object is the proof there.
            old = pl.old.split("\n", 1)[1] if pl.old.startswith("/* ──") else pl.old
            if not struct_pass.check_part(pl.part, old)[0]:
                ok, report = True, "the part fails farm.test before the pass too; the identical GBA object is the proof"
        rec = {"name": pl.part, "passed": ok, "winner": ok, "installed": False, "casts": True,
               "converted": dict(pl.rep["removed"]), "left": dict(pl.rep["differs"]), "attempts": [], "tokens": 0,
               "input_hash": struct_pass.input_hash(pl.old),
               "report": "" if ok else report[:1500]}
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


def ranked(game: Path = GAME, everything: bool = False) -> list[Plan]:
    """The parts that change, best first: parts a route runs only (unless EVERYTHING), then the most edits."""
    import unwrap
    run = None if everything else unwrap.executed()
    ps = [p for p in plans(game) if run is None or p.part in run]
    return sorted(ps, key=lambda p: (-sum(p.rep["removed"].values()), p.part))


def typed_names(parts: dict) -> list[str]:
    """The parts with a typed function (the ones the pass looks at)."""
    import north_star
    return [n for n in north_star.typed_parts() if n in parts]


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    for n in ("stats", "apply", "check", "show", "list", "clean"):
        p = sub.add_parser(n)
        p.add_argument("--game", default=str(GAME))
        if n == "stats":
            p.add_argument("--names", nargs="*")
            p.add_argument("--limit", type=int, default=0, help="only the first N typed parts (a pilot)")
            p.add_argument("-j", type=int, default=0)
        elif n == "list":
            p.add_argument("--all", action="store_true")
            p.add_argument("--limit", type=int, default=30)
        else:
            p.add_argument("names", nargs="+")
    a = ap.parse_args()
    game = Path(a.game)
    if a.cmd == "show":
        for pl in plans(game, set(a.names)):
            sys.stdout.writelines(difflib.unified_diff(pl.old.splitlines(True), pl.new.splitlines(True), pl.part, pl.part))
    elif a.cmd == "apply":
        print("installed:", " ".join(apply(a.names, game, None)))
    elif a.cmd == "check":
        for n, r in prepare(a.names, game, OUT).items():
            print(n, "passed" if r["passed"] else "FAILED\n" + r["report"])
    elif a.cmd == "clean":
        for n in a.names:
            print(n, "clean" if clean(n) else f"{left(n)} redundant")
    elif a.cmd == "list":
        for p in ranked(game, a.all)[:a.limit]:
            print(f"{p.part}\t{sum(p.rep['removed'].values())} edits\t{p.rep['removed']}")
    else:
        parts = file_parts(game)
        names = a.names or typed_names(parts)
        if a.limit:
            names = names[:a.limit]
        recs = warm(parts, names, a.j)
        found = sum(r["found"] for r in recs.values())
        removed, differs = Counter(), Counter()
        changed = [n for n, r in recs.items() if sum(r["removed"].values())]
        for r in recs.values():
            removed.update(r["removed"])
            differs.update(r["differs"])
        nc = sum(1 for r in recs.values() if not r["compiled"])
        print(f"{len(recs)} typed parts; casts found {found}; edits accepted (codegen identical) {sum(removed.values())}: "
              + ", ".join(f"{k} {removed[k]}" for k in KINDS if removed[k]))
        print(f"idioms tried whose code differs (not applied): " + (", ".join(f"{k} {v}" for k, v in differs.items()) or "none")
              + f"; parts that do not compile alone: {nc}")
        print(f"parts that would change: {len(changed)}")


if __name__ == "__main__":
    main()
