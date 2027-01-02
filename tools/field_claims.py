#!/usr/bin/env python3
"""Struct fields: what each one holds, read blind from the code that uses it, then tested on the original game.

  tools/field_claims.py ask [--sel hypothesis|probable|all] [--limit N] [--names F...] [-j N]
        a model reads the C of the functions that use a field with the field's name replaced by F1, F2, ..., says what
        it holds, proposes a name, quotes the code that shows it, and writes predictions about the values
  tools/field_claims.py test [F...]        evaluate the predictions on the recorded routes (tools/field_flow.py)
  tools/field_claims.py check F            one field: its predictions and what the runs show (an entry's repro command)
  tools/field_claims.py report             counts

A prediction is `when` and `then`, two expressions over the fields of one struct instance at one game frame:
  Name, prev(Name), next(Name)     this instance now, one game frame earlier, one later; signed(Name)
  Struct.Name                      a struct that has one instance (GameState.SubsystemIndex)
  via(PtrField, Struct.Name)       the field Name of the Struct instance the pointer points at
  points_to(PtrField, Struct)      the pointer is the address of an instance; is_rom(x), is_code(x), is_ram(x)
and + - * // % & | ^ << >>, comparisons, and, or, not, and lists of numbers with `in`. The model does not see any value,
so a prediction can fail. Predictions are only looked at while the instance is in use (live()).
"""
from __future__ import annotations

import argparse
import ast
import collections
import concurrent.futures
import functools
import gzip
import json
import os
import re
import sys
import threading
import zlib
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import data_flow as df      # noqa: E402
import cformat  # noqa: E402
import field_flow as ff     # noqa: E402
import name_data as nd      # noqa: E402
import north_star as ns     # noqa: E402

OUT = ROOT / "build/field-claims"
CLAIMS = OUT / os.environ.get("FIELD_CLAIMS", "claims.json")
TESTS = OUT / "tests.json"
_lock = threading.Lock()


# ── the recorded values ───────────────────────────────────────────────────────────────────────────────────

class Route:
    """One route's bytes over its game frames, unpacked on demand."""

    def __init__(self, name: str):
        src, keep = ff.OUT / f"{name}.ticks.gz", OUT / "routes" / name
        if not (keep / "at.npy").exists() or (keep / "at.npy").stat().st_mtime < src.stat().st_mtime:
            self.unpack(src, keep)
        self.name = name
        self.frame, self.t, self.v, self.at = (np.load(keep / f"{x}.npy", mmap_mode="r") for x in ("frame", "t", "v", "at"))
        self.n = len(self.frame)
        self.cache: dict = {}

    @staticmethod
    def unpack(src: Path, keep: Path) -> None:
        w = np.frombuffer(gzip.open(src).read(), dtype="<u4")
        heads, i, n = [], 0, len(w)
        while i + 1 < n:
            heads.append(i)
            i += 2 + int(w[i + 1])
        heads = np.array(heads, dtype=np.int64)
        cnt = w[heads + 1].astype(np.int64)
        mask = np.ones(n, dtype=bool)
        mask[heads] = mask[heads + 1] = False
        ev = w[mask]
        order = np.argsort(ev >> 8, kind="stable")
        keep.mkdir(parents=True, exist_ok=True)
        np.save(keep / "frame.npy", w[heads])
        np.save(keep / "t.npy", np.repeat(np.arange(len(heads), dtype=np.int32), cnt)[order])
        np.save(keep / "v.npy", (ev[order] & 0xFF).astype(np.uint8))
        np.save(keep / "at.npy", np.searchsorted(ev[order] >> 8, np.arange(TOTAL() + 1)))

    def byte(self, i: int, a: int, b: int) -> np.ndarray:
        s, e = int(self.at[i]), int(self.at[i + 1])
        t = self.t[s:e]
        lo, hi = np.searchsorted(t, (a, b))          # the changes inside the stretch; the value before it is the last earlier one
        out = np.empty(b - a, np.uint32)
        at = np.concatenate([[0], np.asarray(t[lo:hi]) - a, [b - a]])
        val = np.concatenate([[self.v[s + lo - 1] if lo else 0], self.v[s + lo:s + hi]])
        return np.repeat(val, np.diff(at)).astype(np.uint32) if len(val) else out


@functools.lru_cache(None)
def layout() -> dict[str, list[tuple[int, int, int]]]:
    """struct -> its instances (address, size, first byte index)"""
    out, first = collections.defaultdict(list), 0
    for a, z, s, _ in ff.instances():
        out[s].append((a, z, first))
        first += z
    out["_total"] = first
    return out


def TOTAL() -> int:
    return layout()["_total"]


@functools.lru_cache(None)
def by_struct() -> dict[str, dict[str, dict]]:
    out = collections.defaultdict(dict)
    for f in ff.fields():
        out[f["struct"]][f["field"]] = f
    # the fields bn6f gives a type of its own (pointers, flags, enumerations), as the generated header has them
    for m in re.finditer(r"(?ms)^struct (\w+) \{(.*?)^\}", ff.HEADER.read_text()):
        for x in re.finditer(r"^\s+(\w+) (\**)(\w+);\s*/\* (0x[0-9A-Fa-f]+)(?: -> (\w+))?", m[2], re.M):
            z = 4 if x[2] else {"u8": 1, "s8": 1, "bool8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4}.get(x[1], 0)
            if z and not x[3].startswith("_"):
                f = out[m[1]].setdefault(x[3], {"struct": m[1], "field": x[3], "offset": int(x[4], 16), "size": z, "sym": f"o{m[1]}_{x[3]}",
                                                "placeholder": False})
                if x[2] or x[5]:
                    f["to"] = x[1] if x[2] else x[5]
    for s in ("BattleObject", "OverworldNPCObject", "OWPlayerObject", "OverworldMapObject", "S2008450"):
        for n, f in out["ObjectHeader"].items():
            out[s].setdefault(n, dict(f, struct=s))
    for f in list(out["NaviStats"].values()):
        out["S20047CC"].setdefault(f["field"], f)
    return out


@functools.lru_cache(None)
def spots(s: str) -> list[tuple[int, int, int, str, int]]:
    """Every instance of a struct: (address, first byte index, bytes recorded from there, the recorded struct that holds it, which one)."""
    out = []
    for h, o in ([(s, 0)] if s in ff.classes() else ff.inside().get(s, [])):
        t4 = {i[0] for i in ff.instances() if i[3].startswith("eT4")}
        for k, (a, z, first) in enumerate(layout().get(h, [])):
            at = 0x80 if h == "BattleObject" and o == 0x90 and a in t4 else o
            out.append((a + at, first + at, (0x7C if h == "BattleObject" and a in t4 and s == h else z) - at, h, k))
    return out


class Env:
    """Expression values for one struct over a stretch of one route: arrays of (instance, frame)."""

    def __init__(self, struct: str, route: Route, a: int, b: int, sub: dict[str, str] | None = None,
                 rows: np.ndarray | None = None):
        self.s, self.r, self.a, self.b, self.sub, self.rows = struct, route, a, b, sub or {}, rows

    def field(self, s: str, name: str, d: int = 0) -> np.ndarray:
        name = self.sub.get(name, name) if s == self.s else name
        f = by_struct()[s].get(name)
        if f is None or not f["size"]:
            raise ValueError(f"no field {s}.{name}")
        only = self.rows if s == self.s else None
        key = (s, name, d, self.a, self.b, only is not None)
        c = self.r.cache
        if key not in c:
            insts = spots(s) if only is None else [spots(s)[i] for i in only]
            if not insts:
                raise ValueError(f"{s} is not recorded")
            a, b = self.a + d, self.b + d
            aa, bb = max(a, 0), min(b, self.r.n)
            rows = []
            for _, first, z, _, _ in insts:
                if f["offset"] + f["size"] > z:
                    x = np.zeros(bb - aa, np.uint32)
                else:
                    x = sum(self.r.byte(first + f["offset"] + k, aa, bb) << np.uint32(8 * k) for k in range(f["size"]))
                rows.append(np.pad(x, (aa - a, b - bb), mode="edge"))
            c[key] = np.array(rows).astype(np.int64)
        return c[key]

    def pointer_index(self, v: np.ndarray, s: str) -> np.ndarray:
        ats = np.array([x[0] for x in spots(s)] or [-1], dtype=np.int64)
        order = np.argsort(ats)
        i = np.minimum(np.searchsorted(ats[order], v), len(ats) - 1)
        return np.where(ats[order][i] == v, order[i], -1)


OPS = {ast.Add: np.add, ast.Sub: np.subtract, ast.Mult: np.multiply, ast.BitAnd: np.bitwise_and, ast.BitOr: np.bitwise_or,
       ast.BitXor: np.bitwise_xor, ast.LShift: lambda a, b: np.left_shift(a, np.minimum(b, 40)), ast.RShift: lambda a, b: np.right_shift(a, np.minimum(b, 40)),
       ast.FloorDiv: lambda a, b: np.floor_divide(a, np.where(np.asarray(b) == 0, 1, b)), ast.Mod: lambda a, b: np.mod(a, np.where(np.asarray(b) == 0, 1, b))}
CMP = {ast.Eq: np.equal, ast.NotEq: np.not_equal, ast.Lt: np.less, ast.LtE: np.less_equal, ast.Gt: np.greater, ast.GtE: np.greater_equal}


def evaluate(node, e: Env, d: int = 0):
    """The value of a parsed expression (d: how many game frames later)."""
    ev = lambda n: evaluate(n, e, d)   # noqa: E731
    truth = lambda x: np.asarray(x) != 0   # noqa: E731
    if isinstance(node, ast.Expression):
        return ev(node.body)
    if isinstance(node, ast.Constant) and isinstance(node.value, (int, bool)):
        return np.int64(node.value)
    if isinstance(node, ast.Name):
        if node.id in ("true", "True"):
            return np.int64(1)
        return e.field(e.s, node.id, d)
    if isinstance(node, ast.Attribute) and isinstance(node.value, ast.Name):
        s = node.value.id
        if s != e.s and len(spots(s)) != 1:
            raise ValueError(f"{s} has more than one instance")
        return e.field(s, node.attr, d)
    if isinstance(node, ast.BinOp) and type(node.op) in OPS:
        return OPS[type(node.op)](ev(node.left), ev(node.right))
    if isinstance(node, ast.UnaryOp):
        x = ev(node.operand)
        return -x if isinstance(node.op, ast.USub) else (~truth(x)).astype(np.int64) if isinstance(node.op, ast.Not) else ~x
    if isinstance(node, ast.BoolOp):
        xs = [truth(ev(x)) for x in node.values]
        out = xs[0]
        for x in xs[1:]:
            out = (out & x) if isinstance(node.op, ast.And) else (out | x)
        return out.astype(np.int64)
    if isinstance(node, ast.Compare):
        left, out = ev(node.left), None
        for op, right in zip(node.ops, node.comparators):
            if isinstance(op, (ast.In, ast.NotIn)):
                if not isinstance(right, (ast.List, ast.Tuple, ast.Set)):
                    raise ValueError("in needs a list")
                x = np.zeros(np.shape(left), bool)
                for y in right.elts:
                    x = x | np.equal(left, ev(y))
                x, right_v = (~x if isinstance(op, ast.NotIn) else x), left
            else:
                right_v = ev(right)
                x = CMP[type(op)](left, right_v)
            out, left = x if out is None else out & x, right_v
        return out.astype(np.int64)
    if isinstance(node, ast.Call) and isinstance(node.func, ast.Name):
        fn, a = node.func.id, node.args
        if fn in ("prev", "next") and len(a) == 1:
            return evaluate(a[0], e, d + (1 if fn == "next" else -1))
        if fn == "changed" and len(a) == 1:
            return np.not_equal(ev(a[0]), evaluate(a[0], e, d - 1)).astype(np.int64)
        if fn == "abs" and len(a) == 1:
            return np.abs(ev(a[0]))
        if fn in ("min", "max") and len(a) == 2:
            return (np.minimum if fn == "min" else np.maximum)(ev(a[0]), ev(a[1]))
        if fn == "signed" and len(a) == 1:
            n = a[0].args[0] if isinstance(a[0], ast.Call) and a[0].args else a[0]
            s, name = (n.value.id, n.attr) if isinstance(n, ast.Attribute) else (e.s, n.id) if isinstance(n, ast.Name) else (None, None)
            if s is None:
                raise ValueError("signed() takes a field")
            z = by_struct()[s][e.sub.get(name, name) if s == e.s else name]["size"] * 8
            x = ev(a[0])
            return np.where(x >= 1 << (z - 1), x - (1 << z), x)
        if fn in ("is_rom", "is_code", "is_ram") and len(a) == 1:
            x = ev(a[0])
            if fn == "is_ram":
                return ((x >= 0x02000000) & (x < 0x02040000) | (x >= 0x03000000) & (x < 0x03008000)).astype(np.int64)
            ok = (x >= 0x08000000) & (x < 0x08800000)
            return (ok & (x & 1 == 1) if fn == "is_code" else ok).astype(np.int64)
        if fn == "points_to" and len(a) == 2 and isinstance(a[1], ast.Name):
            return (e.pointer_index(ev(a[0]), a[1].id) >= 0).astype(np.int64)
        if fn == "via" and len(a) == 2 and isinstance(a[1], ast.Attribute):
            s = a[1].value.id
            i = e.pointer_index(ev(a[0]), s)
            v = e.field(s, a[1].attr, d)
            cols = np.broadcast_to(np.arange(v.shape[1]), i.shape)
            return np.where(i >= 0, v[np.maximum(i, 0), cols], -(1 << 40))
    raise ValueError(f"not understood: {ast.unparse(node) if isinstance(node, ast.AST) else node}")


BATTLE = {"BattleObject", "AIData", "CollisionData", "PanelData", "BattleState", "S20364C0", "S203CBE0"}


def live(struct: str, r: Route, a: int, b: int) -> np.ndarray:
    """(instance, frame) where the instance is in use: battle structs share their memory with other screens."""
    if struct not in ff.classes():
        held = {h: live(h, r, a, b) for h in {x[3] for x in spots(struct)}}
        return np.array([held[h][k] for _, _, _, h, k in spots(struct)])
    h = struct
    e = Env(h, r, a, b)
    ok = np.ones((len(layout()[h]), b - a), bool)
    if h in BATTLE:
        x = Env("GameState", r, a, b)
        ok &= (x.field("GameState", "SubsystemIndex") == 0x0C) & (x.field("GameState", "SubsystemIndex", -1) == 0x0C)
        if not ok.any():
            return ok
    if h in ("BattleObject", "OverworldNPCObject", "OWPlayerObject", "OverworldMapObject", "S2008450"):
        ok &= (e.field(h, "Flags") & 1 == 1) & (e.field(h, "Flags", -1) & 1 == 1)
    if h in ("AIData", "CollisionData"):
        o = live("BattleObject", r, a, b)
        p = Env("BattleObject", r, a, b).field("BattleObject", h + "Ptr")
        i = e.pointer_index(p, h)
        used = np.zeros_like(ok)
        x, y = np.nonzero(o & (i >= 0))
        used[i[x, y], y] = True
        ok &= used
    return ok


STEP = 40000


def half(r: str) -> str:
    """The routes are in two halves: a claim that was corrected after a look at half A counts by half B alone."""
    return "AB"[zlib.crc32(r.encode()) % 2]


def fresh() -> dict:
    return {"n": 0, "ok": 0, "routes": [], "values": set(), "miss": [], "others": {}, "looks": 0}


def test_struct(struct: str, items: list[tuple[str, dict]], routes: list[str]) -> dict[str, list[dict]]:
    """Every prediction of the fields of one struct on every route: how often `when` was true, how often `then` held, how
    many values the field took meanwhile, and which other fields of its size would have passed in its place (measured on
    the first four stretches of each half where `when` was true)."""
    fl = by_struct()[struct]
    res: dict[str, list[dict]] = {}
    parsed = []
    for name, c in items:
        res[name] = []
        for p in c["predictions"]:
            rec = {"when": p["when"], "then": p["then"], "round": p.get("round", 1), "A": fresh(), "B": fresh()}
            try:
                w, x = ast.parse(p["when"] or "1", mode="eval"), ast.parse(p["then"], mode="eval")
                names = {y.id for z in (w, x) for y in ast.walk(z) if isinstance(y, ast.Name)}
                if name not in names:
                    raise ValueError("the field is not in it")
                me = fl[name]
                if any(n != name and n in fl and fl[n]["offset"] < me["offset"] + me["size"] and me["offset"] < fl[n]["offset"] + fl[n]["size"] for n in names):
                    raise ValueError("another name of the same bytes is in it")
                parsed.append((name, rec, w, x))
            except (SyntaxError, ValueError, TypeError, RecursionError) as err:
                rec["error"] = str(err)[:120]
            res[name].append(rec)
    alike = {n: sum(g["size"] == fl[n]["size"] for g in fl.values()) > 6 for n, _ in items}
    truth = lambda node, e, shape: np.broadcast_to(np.asarray(evaluate(node, e)), shape) != 0      # noqa: E731
    for rn in routes if spots(struct) else []:
        r = route(rn)
        for a in range(1, r.n - 1, STEP):
            b = min(a + STEP, r.n - 1)
            r.cache.clear()
            lv = live(struct, r, a, b)
            if not lv.any():
                continue
            rows = np.nonzero(lv.any(axis=1))[0]
            lv = lv[rows]
            moving: dict[str, bool] = {}
            for name, rec, w, x in parsed:
                if "error" in rec:
                    continue
                h = rec[half(rn)]
                try:
                    e = Env(struct, r, a, b, None, rows)
                    on = lv & truth(w, e, lv.shape)
                    k = int(on.sum())
                    if not k:
                        continue
                    good = truth(x, e, lv.shape)
                    h["n"] += k
                    h["ok"] += int((good & on).sum())
                    if rn not in h["routes"]:
                        h["routes"].append(rn)
                    if len(h["values"]) < 12:
                        h["values"] |= set(np.unique(e.field(struct, name)[on])[:12].tolist())
                    bad = on & ~good
                    if len(h["miss"]) < 4 and bad.any():
                        i, j = np.nonzero(bad)
                        h["miss"].append(f"{rn} frame {int(r.frame[a + j[0]])}: {int(e.field(struct, name)[i[0], j[0]])}, before {int(e.field(struct, name, -1)[i[0], j[0]])}")
                    if h["looks"] >= 4:
                        continue
                    h["looks"] += 1
                    for o, g in fl.items():
                        if o == name or (g["size"] != fl[name]["size"] if alike[name] else not g["size"]) or g["offset"] == fl[name]["offset"]:
                            continue
                        e2 = Env(struct, r, a, b, {name: o}, rows)
                        if o not in moving:
                            z = e2.field(struct, o)[lv]
                            moving[o] = bool(z.max() != z.min())
                        if not moving[o]:
                            continue
                        on2 = lv & truth(w, e2, lv.shape)
                        q = h["others"].setdefault(o, [0, 0, 0])
                        q[0] += int(on2.sum())
                        q[1] += int((on2 & truth(x, e2, lv.shape)).sum())
                        q[2] += k
                except (ValueError, KeyError, AttributeError, TypeError, IndexError) as err:
                    rec["error"] = f"{type(err).__name__}: {err}"[:120]
    for rs in res.values():
        for rec in rs:
            for h in (rec["A"], rec["B"]):
                h["values"] = sorted(h["values"])[:12]
    return res


@functools.lru_cache(2)
def route(name: str) -> Route:
    return Route(name)


# ── what the model reads ──────────────────────────────────────────────────────────────────────────────────

PART = re.compile(r"(?m)^(?=/\* ── \w+ ── \*/)")
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


@functools.lru_cache(None)
def parts() -> dict[str, str]:
    """asm function -> its C without comments, wrappers and adapter"""
    out = {}
    for p in sorted((ROOT / "cport/src/game").rglob("*.c")):
        for t in PART.split(cformat.read(p)):
            m = re.match(r"/\* ── (\w+) ── \*/", t)
            if not m:
                continue
            t = COMMENT.sub("", t)
            t = re.sub(r"(?ms)^static inline [^\n]*\bcall_\w+\([^{;]*\{.*?^\}\n", "", t)
            t = re.sub(r"(?ms)^typedef struct \{[^}]*\} call_\w+;\n", "", t)
            if len(re.findall(r"(?m)^\w[^\n;=]*\)\s*\{", t)) > 1:
                t = re.sub(r"(?ms)^Next \w+\(void\)\s*\{.*?^\}\n?", "", t)
            out[m[1]] = "\n".join(x.rstrip() for x in t.splitlines() if x.strip())
    return out


@functools.lru_cache(None)
def users() -> dict[str, dict[str, set[str]]]:
    """field -> {asm function: how we know it uses the field ("name" or "run")}"""
    fl = ff.fields()
    out: dict[str, dict[str, set[str]]] = collections.defaultdict(lambda: collections.defaultdict(set))
    by = collections.defaultdict(list)
    for f in fl:
        by[f["field"]].append(f)
    for fn, t in parts().items():
        for w in set(re.findall(r"(?:->|\.)(\w+)", t)) & by.keys():
            for f in by[w]:
                if len(by[w]) == 1 or re.search(r"\b" + f["struct"] + r"\b", t):
                    out[f["sym"]][fn].add("name")
        for w in set(re.findall(r"\bo\w+_\w+", t)):
            out[w][fn].add("name")
    for f in fl:
        if not f["size"]:
            continue
        for u in ff.field_uses(f):
            if u.pc > 0x4000 and u.size == f["size"] and (fn := df.function_at(u.pc)) in parts():
                out[f["sym"]][fn].add("run")
    return out


def excerpt(fn: str, words: list[str], room: int = 60) -> str:
    lines = parts()[fn].splitlines()
    if len(lines) <= room:
        return "\n".join(lines)
    hit = [i for i, x in enumerate(lines) if any(re.search(r"\b" + w + r"\b", x) for w in words)]
    keep = set(range(4)) | {j for i in hit[:8] for j in range(max(0, i - 7), min(len(lines), i + 8))}
    if not hit:
        keep = set(range(room))
    out, last_i = [], -1
    for i in sorted(keep)[:room + 30]:
        if i != last_i + 1:
            out.append("    ...")
        out.append(lines[i])
        last_i = i
    return "\n".join(out)


SYSTEM = """You work on a readable C port of Mega Man Battle Network 6 (GBA). You get some fields of one RAM structure and the C of
the functions that use them. The fields you must explain are called F1, F2, ... : their real names are hidden on purpose, so
decide only from what the code does with them (what is stored, what it is compared with, what it indexes or is passed to).

Reply with one JSON array and nothing else, one object per field:
{"field": "F1",
 "meaning": "one plain line in game terms: what the field holds and when it changes",
 "name": "a CamelCase field name of 1 to 4 words that says that and no more (Timer, not MysteryTimer)",
 "sure": "yes|likely|no",
 "evidence": [{"function": "a function from the context", "code": "one line copied exactly from it that uses the field", "shows": "what that line proves"}],
 "predictions": [{"when": "expression", "then": "expression", "why": "why this would fail if the field held something else"}]}

sure: yes = the code settles what it holds; likely = one reading fits all uses but a part is inferred; no = the code only
moves the value around, only clears it, several readings fit, or two functions use the place for different things
(some structures are scratch space that several screens or object types share). Then say so in meaning and give no predictions. Never guess.

Predictions: 2 to 4 per field with sure yes or likely. They are tested on the original game: every game frame (60 per second,
the state after a frame's work) of hours of play is checked. A prediction must hold on EVERY game frame where `when` is true, for
every instance in use, and must be likely to be false for some other field of the structure. Think of the reload, reset and
first frame, of other code that writes the field in the listed functions, and that several steps may happen in one frame.
Good: the countdown that only falls by 1 or is set anew; a bound; the exact values a flag takes; equality with another
field it copies; position after = position before + velocity; a pointer that points at one type; what another field must be
while this one has a value. Useless: something true of every field ("F1 >= 0", "F1 <= 255").
Expression language (Python operators, integers; and/or/not, in [..]):
  F1, OtherField           fields of the same instance at this frame (use the real names given for the others)
  prev(F1), next(F1)       the same one game frame earlier or later; changed(F1) is F1 != prev(F1); signed(F1); abs, min, max
  Struct.Field             a field of a structure that exists once
  via(PointerField, Struct.Field), points_to(PointerField, Struct), is_rom(x), is_code(x), is_ram(x)
Fields are unsigned of their size. No other names, no strings. Plain short sentences, no em-dashes. Escape quotes in JSON."""


def level_of(f: dict, st: dict[str, str], many: bool) -> int:
    got = [ns.LEVEL.get(st[x], 1) for x in ((f["sym"],) if many or f["placeholder"] else (f["sym"], f["field"])) if x in st]
    return max(got, default=0 if f["placeholder"] else 1)


def select(sel: str, names: list[str]) -> list[dict]:
    st = ns.statuses()
    n = collections.Counter(f["field"] for f in ff.fields())
    out = []
    for f in ff.fields():
        if not f["size"] or f["struct"] == "S20047CC" or f["field"] in ("Size", "End"):
            continue
        if names:
            if f["sym"] in names:
                out.append(f)
            continue
        lv = level_of(f, st, n[f["field"]] > 1)
        if (sel == "hypothesis" and lv > 1) or (sel == "probable" and lv != 2) or lv == 3:
            continue
        if users().get(f["sym"]):
            out.append(f)
    return out


@functools.lru_cache(None)
def singles() -> str:
    out = []
    for s, l in layout().items():
        if s != "_total" and len(l) == 1 and s in ("GameState", "BattleState", "Joypad", "Chatbox", "Camera", "CutsceneState"):
            out.append(f"{s}: " + ", ".join(n for n, f in by_struct()[s].items() if f["size"] and not f["placeholder"] and n not in ("Size", "End"))[:420])
    return "\n".join(out)


def prompt_for(batch: list[dict]) -> tuple[str, dict[str, str], dict[str, str]]:
    s = batch[0]["struct"]
    alias = {f["field"]: f"F{i + 1}" for i, f in enumerate(batch)}
    summ = summaries()
    mask = lambda t: re.sub(r"(->|\.)(" + "|".join(map(re.escape, alias)) + r")\b", lambda m: m[1] + alias[m[2]],      # noqa: E731
                            re.sub(r"\bo" + s + r"_(" + "|".join(map(re.escape, alias)) + r")\b", lambda m: f"o{s}_{alias[m[1]]}", t))
    fns: dict[str, list[str]] = {}
    for f in batch:
        u = users()[f["sym"]]
        uses = collections.Counter({fn: (3 if "name" in how else 0) + (1 if "run" in how else 0) for fn, how in u.items()})
        size = {fn: len(parts().get(fn, "")) for fn in u}
        n = 0
        # writers and readers first by evidence, then short ones
        for fn in sorted((x for x in u if x in parts()), key=lambda x: (-uses[x], size[x])):
            if n >= 7:
                break
            fns.setdefault(fn, []).append(f["field"])
            n += 1
    head = [f"Structure {s}. The fields in order (offset, bits, name):"]
    for g in sorted((g for g in by_struct()[s].values() if g["size"]), key=lambda g: g["offset"]):
        head.append(f"  0x{g['offset']:x} u{g['size'] * 8} {alias.get(g['field'], g['field'])}" + (f" -> {g['to']}" if g.get("to") and g["field"] not in alias else ""))
    head.append("Structures that exist once:\n" + singles())
    body = []
    room = 44000 // max(1, len(fns))
    for fn, fs in fns.items():
        offs = [rf"0x0?{next(b for b in batch if b['field'] == x)['offset']:x}" for x in fs if "name" not in users()[f"o{s}_{x}"][fn]]
        t = excerpt(fn, [re.escape(x) for x in fs] + offs)[:max(1500, room)]
        via = [f"{alias[x]} (offset 0x{next(b for b in batch if b['field'] == x)['offset']:x}, seen in a run; the code may use a number or another name)"
               for x in fs if "name" not in users()[f"o{s}_{x}"][fn]]
        body.append(f"### {fn}: {summ.get(fn, '')[:200]}" + (f"\nreads or writes {', '.join(via)}" if via else "") + f"\n{mask(t)}")
    ask = "Explain: " + ", ".join(f"{a} (offset 0x{next(b for b in batch if b['field'] == n)['offset']:x})" for n, a in alias.items())
    return "\n".join(head) + "\n\n" + "\n\n".join(body) + "\n\n" + ask, {v: k for k, v in alias.items()}, fns


@functools.lru_cache(None)
def summaries() -> dict[str, str]:
    return nd.db_index()[2]


def load(p: Path) -> dict:
    return json.loads(p.read_text()) if p.exists() else {}


def cmd_ask(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    nd.OUT.mkdir(parents=True, exist_ok=True)
    have = load(CLAIMS)
    todo = [f for f in select(a.sel, a.names) if a.again or f["sym"] not in have]
    groups = collections.defaultdict(list)
    for f in todo:
        groups[f["struct"]].append(f)
    batches = [fs[i:i + a.batch] for fs in groups.values() for i in range(0, len(fs), a.batch)]
    if a.sample:
        import random
        random.Random(7).shuffle(batches)
    batches = batches[:max(1, a.limit // a.batch)] if a.limit else batches
    print(f"{sum(map(len, batches))} fields in {len(batches)} calls")
    if a.dry:
        p = prompt_for(batches[0])[0]
        print(len(p)); print(p[:a.dry])
        return
    summaries(); users()

    def work(b):
        if nd.quota_out():
            return
        text, names, fns = prompt_for(b)
        rows = call(a.model, text, SYSTEM)
        store(have, b, names, fns, rows, a.model, 1)
        print(b[0]["struct"], [x["field"] for x in b], len(rows), "rows", flush=True)

    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        list(ex.map(work, batches))


def ready(name: str) -> None:
    Route(name)


def _job(x):
    return test_struct(*x)


def cmd_test(a) -> None:
    claims = load(CLAIMS)
    tests = {} if a.again else load(TESTS)
    todo = collections.defaultdict(list)
    for k, c in claims.items():
        if (not a.fields or k in a.fields) and c["predictions"] and (k not in tests or a.fields):
            todo[c["struct"]].append((c["field"], c))
    rs = [r for r in ff.done() if not a.routes or r in a.routes]
    jobs = [(s, its[i:i + 12], rs) for s, its in todo.items() for i in range(0, len(its), 12)]
    print(f"{sum(len(j[1]) for j in jobs)} fields, {len(rs)} routes")
    with concurrent.futures.ProcessPoolExecutor(a.jobs) as ex:
        list(ex.map(ready, rs))          # each route is unpacked once, before two processes want it
        for j, res in zip(jobs, ex.map(_job, jobs)):
            for n, recs in res.items():
                tests[f"o{j[0]}_{n}"] = recs
            TESTS.write_text(json.dumps(tests, indent=0))


def merged(rec: dict, which: str = "") -> dict:
    """What the runs say about a prediction: both halves, or the half B alone when it was written after a look at A."""
    hs = [rec[h] for h in (which or ("AB" if rec["round"] == 1 else "B"))]
    others: dict[str, list[int]] = {}
    for h in hs:
        for o, q in h["others"].items():
            others[o] = [x + y for x, y in zip(others.get(o, [0, 0, 0]), q)]
    return {"n": sum(h["n"] for h in hs), "ok": sum(h["ok"] for h in hs), "routes": [r for h in hs for r in h["routes"]],
            "values": sorted({v for h in hs for v in h["values"]})[:12], "miss": [m for h in hs for m in h["miss"]], "moving": len(others),
            "pass": sorted(o for o, q in others.items() if q[0] >= max(10, 0.02 * q[2]) and q[1] >= 0.99 * q[0])}


def verdict(rec: dict, which: str = "") -> str:
    """held, failed, weak (it held but little could have refuted it), unseen or error"""
    if "error" in rec:
        return "error"
    m = merged(rec, which)
    if m["n"] < 30:
        return "unseen"
    if m["ok"] < m["n"] * 0.995:
        return "failed"
    if len(m["values"]) < 2 or m["moving"] < 3 or len(m["pass"]) > 0.2 * m["moving"]:
        return "weak"
    return "held"


def describe(rec: dict, which: str = "") -> str:
    t = f"{verdict(rec, which):6} when {rec['when']} then {rec['then']}"
    if "error" in rec:
        return t + f"  [{rec['error']}]"
    m = merged(rec, which)
    return t + (f"\n         held on {m['ok']} of {m['n']} frames in {len(m['routes'])} routes{' (half B)' if rec['round'] == 2 and not which else ''}; values {m['values']}; "
                f"{len(m['pass'])} of {m['moving']} other fields would pass {m['pass'][:5]}" + (f"; missed: {m['miss'][:2]}" if m["miss"] else ""))


# ── a second look: predictions that failed or proved nothing, corrected by half A and tested on half B ───────

REVISE = """
You explained these fields before from the code alone, and your predictions were tested on the original game (half of the
recorded play). You see the results: how often each held, the values seen, frames where it failed. "weak" means it held but
other fields pass it too, or the value never changed; "unseen" means `when` was almost never true.
Correct what the results show to be wrong: the meaning, the name, sure, and write 2 to 4 new or corrected predictions. They are
tested on the other half of the play, which you do not see. Aim at what only a field with this meaning does. Do not fit a number that
the code does not explain. When the results show that the meaning cannot be right and no other fits, say sure "no".
Reply in the same JSON form for every field asked for."""


def cmd_revise(a) -> None:
    claims, tests = load(CLAIMS), load(TESTS)
    todo = [k for k, c in claims.items() if c["sure"] in ("yes", "likely") and c.get("round", 1) == 1 and k in tests
            and (not a.names or k in a.names) and sum(verdict(r) == "held" for r in tests[k]) < 1]
    fs = {f["sym"]: f for f in ff.fields()}
    todo = [k for k in todo if k in fs]
    groups = collections.defaultdict(list)
    for k in todo:
        groups[claims[k]["struct"]].append(fs[k])
    batches = [g[i:i + 4] for g in groups.values() for i in range(0, len(g), 4)]
    batches = batches[:a.limit // 4] if a.limit else batches
    print(f"{len(todo)} fields in {len(batches)} calls", flush=True)
    summaries(); users()

    def work(b):
        if nd.quota_out():
            return
        text, names, fns = prompt_for(b)
        alias = {v: k for k, v in names.items()}
        hide = lambda s: re.sub(r"\b(" + "|".join(map(re.escape, alias)) + r")\b", lambda m: alias[m[1]], s)      # noqa: E731
        tail = []
        for f in b:
            c = claims[f["sym"]]
            tail.append(f"{alias[f['field']]}: you said [{c['sure']}] {c['name']}: {hide(c['meaning'])}\n" + "\n".join("  " + hide(describe(r, "A")) for r in tests[f["sym"]]))
        rows = call(a.model, [text, "\n".join(tail)], SYSTEM + "\n" + REVISE)
        store(claims, b, names, fns, rows, a.model, 2)
        print(b[0]["struct"], [x["field"] for x in b], len(rows), "rows", flush=True)

    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        list(ex.map(work, batches))


def call(model: str, prompt, system: str) -> list[dict]:
    for _ in (1, 2):
        try:
            reply, _u = nd.ask(model, prompt, system)
            return nd.parse_reply(reply)
        except Exception as x:   # noqa: BLE001
            print("retry:", str(x)[:120], flush=True)
    return []


def store(have: dict, b: list[dict], names: dict[str, str], fns, rows: list[dict], model: str, rnd: int) -> None:
    un = lambda t: re.sub(r"\bF(\d+)\b", lambda m: names.get(m[0], m[0]), str(t))   # noqa: E731
    with _lock:
        for r in rows:
            n = names.get(str(r.get("field")))
            if not n:
                continue
            f = next(x for x in b if x["field"] == n)
            old = have.get(f["sym"])
            pred = [{"when": un(p.get("when") or "1"), "then": un(p.get("then", "")), "why": un(p.get("why", "")), "round": rnd}
                    for p in r.get("predictions") or [] if isinstance(p, dict) and p.get("then")]
            have[f["sym"]] = {"struct": f["struct"], "field": n, "offset": f["offset"], "size": f["size"], "meaning": un(r.get("meaning", "")),
                              "name": str(r.get("name", "")), "sure": str(r.get("sure", "")).lower(),
                              "evidence": [dict(e, code=un(e.get("code", ""))) for e in r.get("evidence") or [] if isinstance(e, dict)] or (old or {}).get("evidence", []),
                              "predictions": pred, "functions": list(fns), "model": model, "round": rnd}
            if old and rnd == 2:
                have[f["sym"]]["first"] = {k: old[k] for k in ("meaning", "name", "sure", "predictions")}
        CLAIMS.write_text(json.dumps(have, indent=0))


# ── review: all uses, the old name, and whether the runs prove the meaning ───────────────────────────────────

REVIEW = """You check claims about RAM structure fields of Mega Man Battle Network 6 (GBA). For each field you get the name it has now, what another
reader says it holds with the name that reader proposes, every place in the C code that uses it (the field is written @F1, @F2, ... there), and
which predictions about it held in recorded play of the original game. Be strict and look for the use that does not fit.
Reply with one JSON array and nothing else, one object per field:
{"field": "F1", "fits": "all|most|no", "misfit": "the function and line that does not fit, or empty",
 "meaning": "the claim, corrected if a use shows it is too narrow or wrong; one plain line",
 "old_name": "right|vague|wrong", "name": "the best CamelCase name, 1 to 4 words; the present name when it is right",
 "proof": "yes|no", "proof_why": "one short line"}
fits: all = every use shown agrees with the meaning; most = a use has another purpose or contradicts it; no = the claim is wrong.
old_name: right = it says what the field holds; vague = it says little but nothing false (Param1, Unk_04, Index); wrong = it says something false.
name: never a name that claims more than the uses show, nor one that only fits one of several uses.
proof: yes only when the predictions that held test the meaning itself: a field of this structure with another meaning would very likely
have failed them. no when they only restate a detail that says little about the meaning, or when none held.
Plain short sentences, no em-dashes. Escape quotes in JSON."""


def use_lines(sym: str, name: str, shown: int = 14) -> tuple[str, int]:
    """Every function that uses the field by name, two lines around each use (the first SHOWN functions, short ones first)."""
    fns = [fn for fn, how in users()[sym].items() if "name" in how and fn in parts()]
    rx = re.compile(r"(?:(?:->|\.)|\b" + sym.rsplit("_" + name, 1)[0] + "_)" + re.escape(name) + r"\b")
    out = []
    for fn in sorted(fns, key=lambda f: (len(parts()[f]), f))[:shown] if len(fns) <= shown else sorted(fns, key=lambda f: zlib.crc32(f.encode()))[:shown]:
        ls = parts()[fn].splitlines()
        hit = [i for i, x in enumerate(ls) if rx.search(x)]
        keep = sorted({j for i in hit[:4] for j in range(max(0, i - 2), min(len(ls), i + 3))})
        out.append(f"- {fn}: {summaries().get(fn, '')[:130]}\n" + "\n".join("    " + rx.sub(lambda m: m[0].replace(name, "@F"), ls[j].strip())[:150] for j in keep))
    return "\n".join(out), len(fns)


def cmd_review(a) -> None:
    claims, tests = load(CLAIMS), load(TESTS)
    fs = {f["sym"]: f for f in ff.fields()}
    todo = [k for k, c in claims.items() if c["sure"] in ("yes", "likely") and (not a.names or k in a.names) and (a.again or "review" not in c) and k in fs]
    if a.sample:
        import random
        random.Random(5).shuffle(todo)
        todo = todo[:a.limit or None]
    groups = collections.defaultdict(list)
    for k in sorted(todo, key=lambda k: (claims[k]["struct"], claims[k]["offset"])):
        groups[claims[k]["struct"]].append(k)
    batches = [g[i:i + 6] for g in groups.values() for i in range(0, len(g), 6)]
    print(f"{len(todo)} fields in {len(batches)} calls", flush=True)
    summaries(); users()

    def work(b):
        if nd.quota_out():
            return
        s, blocks = claims[b[0]]["struct"], []
        for i, k in enumerate(b):
            c = claims[k]
            lines, n = use_lines(k, c["field"])
            held = [f"  held: when {r['when']} then {r['then']} (on {merged(r)['n']} frames, {len(merged(r)['routes'])} routes; {len(merged(r)['pass'])} of {merged(r)['moving']} other fields would pass)"
                    for r in tests.get(k, []) if verdict(r) == "held"]
            blocks.append(f"### F{i + 1}: {fs[k]['size'] * 8} bits at 0x{c['offset']:x}, now called {c['field']}\nclaim: {c['name']}: {c['meaning']}\n"
                          + ("\n".join(held) or "  no prediction held") + f"\nused by name in {n} functions:\n" + lines.replace("@F", f"@F{i + 1}")[:9000])
        other = ", ".join(f"0x{g['offset']:x} {g['field']}" for g in sorted(by_struct()[s].values(), key=lambda g: g["offset"]) if g["size"])
        rows = call(a.model, f"Structure {s}: {other}\n\n" + "\n\n".join(blocks), REVIEW)
        with _lock:
            for r in rows:
                m = re.fullmatch(r"@?F(\d+)", str(r.get("field")))
                if m and int(m[1]) <= len(b):
                    claims[b[int(m[1]) - 1]]["review"] = {k: str(r.get(k, "")) for k in ("fits", "misfit", "meaning", "old_name", "name", "proof", "proof_why")}
            CLAIMS.write_text(json.dumps(claims, indent=0))
        print(s, len(b), len(rows), "rows", flush=True)

    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        list(ex.map(work, batches))


def cmd_check(a) -> None:
    claims, tests = load(CLAIMS), load(TESTS)
    for n in a.fields:
        c = claims[n]
        print(f"{n}: [{c['sure']}] {c['name']}: {c['meaning']}")
        for e in c["evidence"]:
            print(f"   {e.get('function')}: {e.get('code')}  -> {e.get('shows')}")
        for rec in tests.get(n, []):
            print("  ", describe(rec))
        if "review" in c:
            print("   review:", c["review"])


def cmd_predict(a) -> None:
    """One prediction given on the command line, tested on some routes (recorded first when they are not)."""
    f = next(f for f in ff.fields() if f["sym"] == a.field)
    need = [r for r in a.routes if not (ff.OUT / f"{r}.ticks.gz").exists()]
    if need:
        ff.build()
        for r in need:
            print(ff.run_one(r, *df.routes()[r]))
    rec = test_struct(f["struct"], [(f["field"], {"predictions": [{"when": a.when, "then": a.then}]})], a.routes)[f["field"]][0]
    print(describe(rec))


# ── into symbols/db ───────────────────────────────────────────────────────────────────────────────────────

def norm(s: str) -> str:
    return re.sub(r"\s+", "", str(s))


def quoted(c: dict) -> list[dict]:
    """The evidence whose line really stands in a function the model was shown, and uses the field; each with that function's name."""
    out = []
    for e in c["evidence"]:
        code = re.sub(r"\bo" + c["struct"] + r"_F\d+\b", f"o{c['struct']}_{c['field']}", str(e.get("code", "")))
        by_number = by_hand().get(f"o{c['struct']}_{c['field']}", "").startswith("accept")
        if len(norm(code)) <= 8 or not by_number and not re.search(r"(?<![A-Za-z0-9])" + re.escape(c["field"]) + r"\b", code):
            continue
        fn = next((f for f in [str(e.get("function"))] + c["functions"] if norm(code) in norm(parts().get(f, ""))), None)
        if fn:
            out.append(dict(e, function=fn, code=code))
    return out


@functools.lru_cache(None)
def by_hand() -> dict[str, str]:
    """field -> refuse, probable, accept[:name] (its quoted lines reach it by number) or the name to use: what a reading by hand changed (symbols/field-claims-by-hand.tsv)."""
    p = ROOT / "symbols/field-claims-by-hand.tsv"
    return dict(x.split("\t")[:2] for x in p.read_text().splitlines() if "\t" in x and x[0] != "#") if p.exists() else {}


def decide(k: str, c: dict, recs: list[dict]) -> tuple[str, str, str]:
    """(status, name, reason): what the evidence supports. Status is hypothesis, probable or confirmed."""
    v = [verdict(r) for r in recs]
    held = [r for r in recs if verdict(r) == "held" and len(merged(r)["routes"]) >= 2 and merged(r)["n"] >= 100]
    w = c.get("review")
    if c["sure"] not in ("yes", "likely"):
        return "hypothesis", "", "the code does not settle it"
    if not w:
        return "hypothesis", "", "not reviewed"
    if w["fits"] != "all":
        return "hypothesis", "", "a use does not fit"
    if not quoted(c):
        return "hypothesis", "", "no quoted line of the field"
    if "failed" in v and not held:
        return "hypothesis", "", "its predictions failed"
    if c["sure"] == "likely" and not held and len({e["function"] for e in quoted(c)}) < 2:
        return "hypothesis", "", "likely, one function, nothing seen"
    if re.search(r"(?i)\breuse|same bytes|other screens|another screen|share[sd]? (it|this)|scratch", c["meaning"] + w["meaning"]):
        return "hypothesis", "", "several uses share the bytes"
    name = c["field"] if w["old_name"] == "right" and not re.search(r"(?i)unk_|und_|undetected", c["field"]) else w["name"]
    if re.match(r"(?i)(unk|und|undetected|unknown)", name):
        return "hypothesis", "", "no name says it"
    hand = by_hand().get(k, "")
    if hand == "refuse":
        return "hypothesis", "", "taken out by hand"
    if hand.startswith("accept"):
        name = hand[7:] or name
    elif hand and hand != "probable":
        name = hand
    held = [r for r in held if len(merged(r)["pass"]) <= 0.1 * merged(r)["moving"]]
    if held and w["proof"] == "yes" and "failed" not in v and hand != "probable":
        return "confirmed", name, "held in play"
    return "probable", name, "read from its uses"


def decided() -> tuple[list[tuple[str, int, int, str]], collections.Counter]:
    """(field, level now, level the evidence supports, name) for every field that changes; and why the others do not."""
    claims, tests, st = load(CLAIMS), load(TESTS), ns.statuses()
    n = collections.Counter(f["field"] for f in ff.fields())
    fs = {f["sym"]: f for f in ff.fields()}
    why, rows = collections.Counter(), []
    for k, c in sorted(claims.items()):
        if k not in fs:             # a line of a macro inside a comment
            continue
        s, name, reason = decide(k, c, tests.get(k, []))
        lv, new = level_of(fs[k], st, n[c["field"]] > 1), {"hypothesis": 1, "probable": 2, "confirmed": 3}[s]
        if new < 2:
            why[("probable" if lv == 2 else "hypothesis") + ": " + reason] += 1
        elif new > lv or name != c["field"]:
            rows.append((k, lv, new, name))
    return rows, why


def cmd_decide(a) -> None:
    rows, why = decided()
    for x, m in sorted(collections.Counter((lv, "->", max(lv, new), "rename" if not k.endswith("_" + name) else "") for k, lv, new, name in rows).items()):
        print(*x, m)
    for x in why.most_common():
        print(*x)
    claims = load(CLAIMS)
    (OUT / "renames.tsv").write_text("".join(f"{claims[k]['struct']}\t{claims[k]['field']}\t{name}\n" for k, _, _, name in rows if name != claims[k]["field"]))
    # what the entries will quote is read now: after the renames the claims' names are gone from the code
    said = {k: {"quotes": quoted(claims[k])[:3], "uses": sum("name" in h for h in users().get(k, {}).values())} for k, *_ in rows}
    (OUT / "decided.json").write_text(json.dumps(rows, indent=0))
    (OUT / "quotes.json").write_text(json.dumps(said, indent=0))


def renamed(new_name: dict[tuple[str, str], str], expr: str, s: str) -> str:
    """An expression or a sentence about struct s with the names its fields have after the renames."""
    expr = re.sub(r"\b(\w+)\.(\w+)\b", lambda m: f"{m[1]}.{new_name.get((m[1], m[2]), m[2])}", expr)
    return re.sub(r"(?<![\w.])([A-Za-z]\w*)\b(?!\s*[.(])", lambda m: new_name.get((s, m[1]), m[1]), expr)


def shown(recs: list[dict], lv: int, new: int) -> list[dict]:
    """The predictions an entry records: up to three that held, when they carry the new status."""
    return [r for r in recs if verdict(r) == "held"][:3] if new == 3 or lv < 2 else []


def few_routes(x: tuple) -> tuple[list[str], str]:
    """The fewest routes (up to 6 of the 30 shortest recordings) on which the prediction holds by itself, and what they say."""
    s, name, w, t, routes = x
    run = lambda rs: test_struct(s, [(name, {"predictions": [{"when": w, "then": t}]})], rs)[name][0]      # noqa: E731
    size = {r: (ff.OUT / f"{r}.ticks.gz").stat().st_size for r in routes}
    each = [(m["ok"] == m["n"], min(len(m["values"]), 6), m["n"], r) for r in sorted(routes, key=size.get)[:30] if (m := merged(run([r])))["n"]]
    best = [r for *_, r in sorted(each, reverse=True)]
    for n in (1, 2, 3, 4, 6):
        rec = run(best[:n])
        if verdict(rec) == "held" or n >= len(best):
            break
    m = merged(rec)
    return best[:n], f"{verdict(rec)} on {m['ok']} of {m['n']} frames; {len(m['pass'])} of {m['moving']} other fields pass"


VAGUE = re.compile(r"(?i)\b(shown|claimed|listed|inferred|lines list|given code|decompiled|cannot be told|unclear)\b")


def cmd_promote(a) -> None:
    """The decided fields into symbols/db, after the renames of renames.tsv (tools/rename_fields.py). --map: the names renamed since the claims."""
    import datetime
    import yaml
    today = datetime.date.today().isoformat()
    claims, tests = load(CLAIMS), load(TESTS)
    rows = [tuple(x) for x in json.loads((OUT / "decided.json").read_text())]
    said = json.loads((OUT / "quotes.json").read_text())
    new_name = {(s, o): n for s, o, n in (x.split("\t")[:3] for x in Path(a.map).read_text().splitlines() if x.strip())}
    now = {f["sym"]: f for f in nd.parse_structs(placeholders=True)}
    db, done = ROOT / "symbols/db", collections.Counter()
    today_names = functools.partial(renamed, new_name)
    want = [(claims[k]["struct"], name, today_names(r["when"], claims[k]["struct"]), today_names(r["then"], claims[k]["struct"]), merged(r)["routes"])
            for k, lv, new, name in rows if f"o{claims[k]['struct']}_{name}" in now for r in shown(tests.get(k, []), lv, new)]
    known = {tuple(x[:4]): (x[4], x[5]) for x in load(OUT / "repro.json").get("rows", [])}
    todo = [x for x in want if x[:4] not in known]
    with concurrent.futures.ProcessPoolExecutor(a.jobs) as ex:
        few = known | dict(zip([x[:4] for x in todo], ex.map(few_routes, todo)))
    (OUT / "repro.json").write_text(json.dumps({"rows": [[*k, *v] for k, v in few.items()]}, indent=0))
    print("the commands of the entries:", dict(collections.Counter(few[x[:4]][1].split()[0] for x in want)))
    for k, lv, new, name in rows:
        c = claims[k]
        s, sym = c["struct"], f"o{c['struct']}_{name}"
        if sym not in now:
            print("not renamed, left:", k, name)
            done["left"] += 1
            continue
        paths = [p for p in (db / f"{sym}.yaml", db / f"{name}.yaml") if p.exists() and "kind: struct-field" in p.read_text()]
        path = paths[0] if paths else db / f"{sym}.yaml"
        e = yaml.safe_load(path.read_text()) if paths else {"name": sym, "address": f"0x{c['offset']:x}", "kind": "struct-field", "status": "hypothesis"}
        text = [x for x in re.split(r"(?<=\.)\s+", today_names(c["meaning"], s)) if not VAGUE.search(x)] or [today_names(c["meaning"], s)]
        rx = f"(->|\\.){name}\\b|\\b{sym}\\b"
        ev = []
        for q in said[k]["quotes"]:
            ev.append({"method": "caller-analysis", "date": today, "detail": f"Read with the field's name hidden from the reader ({c['model']}): {q['function']} has "
                       f"`{today_names(q['code'], s)[:160]}`. {str(q.get('shows', ''))[:220]}", "refs": [q["function"]]})
        n_uses = said[k]["uses"]
        g = nd.sh(f"grep -rnE '{rx}' cport/src/game --include='*.c' | head -5").splitlines() if n_uses else []
        if n_uses:
            ev.append({"method": "caller-analysis", "date": today, "detail": f"A second reading looked at {'the' if n_uses <= 14 else '14 of the'} {n_uses} function{'s' * (n_uses > 1)} that name{'s' * (n_uses == 1)} the field and found no use that does not fit.",
                   **({"reproduce": f"grep -rnE '{rx}' cport/src/game --include='*.c' | head -5", "result": f"{len(g)} lines; first: {g[0].strip()[:120]}"} if g else {})})
        held = shown(tests.get(k, []), lv, new)
        for r in held:          # only a command that shows it by itself goes in
            m = merged(r)
            w, t = today_names(r["when"], s), today_names(r["then"], s)
            rs, said_now = few[s, name, w, t]
            ev.append({"method": "runtime", "date": today, "detail": f"Predicted from the code before any value was seen, then tested on the original game's recorded play, every instance in use at every "
                       f"game frame: when `{w}` then `{t}`. Held on {m['ok']:,} of {m['n']:,} frames in {len(m['routes'])} routes; the field took {', '.join(map(str, m['values'][:6]))}. "
                       f"Put in its place, {m['moving'] - len(m['pass'])} of {m['moving']} other fields of the struct fail it.",
                       "reproduce": f"python3 tools/field_claims.py predict {sym} --when '{w}' --then '{t}' --routes {' '.join(rs)}",
                       "result": said_now})
        was = e["status"]
        status = {2: "probable", 3: "confirmed"}[max(lv, new)]
        if max(lv, new) > lv:
            e["status"] = status
            e["changes"] = (e.get("changes") or []) + [{"date": today, "what": f"status {was} -> {status}: read blind from its uses" + (", predictions held in recorded play" if held else ""),
                                                        "where": "recomp", "tool": "tools/field_claims.py promote"}]
        e["summary"] = " ".join(text)
        e["evidence"] = (e.get("evidence") or []) + ev
        e.pop("open_questions", None)
        if e.get("details") in ("", None):
            e.pop("details", None)
        path.write_text(yaml.safe_dump(e, sort_keys=False, width=100, allow_unicode=True))
        done[f"{was} -> {status}"] += 1
    print(dict(done))


def cmd_report(a) -> None:
    claims, tests = load(CLAIMS), load(TESTS)
    print("claims", collections.Counter(c["sure"] for c in claims.values()))
    print("predictions", collections.Counter(verdict(r) for k in tests for r in tests[k]))
    print("reviews", collections.Counter((c["review"]["fits"], c["review"]["old_name"], c["review"]["proof"]) for c in claims.values() if "review" in c))
    print("fields by (held, failed)", collections.Counter((min(2, sum(verdict(r) == "held" for r in rs)), min(1, sum(verdict(r) == "failed" for r in rs))) for rs in tests.values()))
    print("errors", collections.Counter(re.sub(r"\w+\.\w+", "X", r["error"])[:50] for rs in tests.values() for r in rs if "error" in r).most_common(8))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("ask")
    p.add_argument("--sel", default="hypothesis"); p.add_argument("--limit", type=int, default=0); p.add_argument("--names", nargs="*", default=[])
    p.add_argument("--batch", type=int, default=5); p.add_argument("-j", "--jobs", type=int, default=4); p.add_argument("--model", default="sonnet")
    p.add_argument("--again", action="store_true"); p.add_argument("--dry", type=int, default=0); p.add_argument("--sample", action="store_true")
    p = sub.add_parser("test"); p.add_argument("fields", nargs="*"); p.add_argument("--routes", nargs="*"); p.add_argument("-j", "--jobs", type=int, default=4); p.add_argument("--again", action="store_true")
    p = sub.add_parser("check"); p.add_argument("fields", nargs="+")
    for n in ("revise", "review"):
        p = sub.add_parser(n); p.add_argument("--names", nargs="*", default=[]); p.add_argument("--limit", type=int, default=0); p.add_argument("--again", action="store_true")
        p.add_argument("--sample", action="store_true"); p.add_argument("-j", "--jobs", type=int, default=8); p.add_argument("--model", default="sonnet")
    p = sub.add_parser("predict"); p.add_argument("field"); p.add_argument("--when", default="1"); p.add_argument("--then", required=True); p.add_argument("--routes", nargs="+", required=True)
    sub.add_parser("decide")
    p = sub.add_parser("promote"); p.add_argument("--map", required=True); p.add_argument("-j", "--jobs", type=int, default=6)
    sub.add_parser("report")
    a = ap.parse_args()
    {"ask": cmd_ask, "test": cmd_test, "check": cmd_check, "predict": cmd_predict, "decide": cmd_decide, "promote": cmd_promote, "revise": cmd_revise, "review": cmd_review, "report": cmd_report}[a.cmd](a)


if __name__ == "__main__":
    main()
