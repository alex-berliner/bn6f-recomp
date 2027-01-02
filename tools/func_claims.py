#!/usr/bin/env python3
"""Functions: does the documented meaning hold on the original game's own calls? (docs/PROCESS.md, "Functions: predictions
tested on recorded calls")

  tools/func_claims.py record [-j N]       replay all routes twice on the original: find calls that took different ways through each
                                           function's own code (tools/call_samples.c), then save the state at up to 24 of them
  tools/func_claims.py effects [-j N]      run every captured call of the original once more (tools/call_effects.c) and
                                           keep what it did: registers, changed bytes, functions called
  tools/func_claims.py ask [--sample N | --names F...] [--batch N] [-j N] [--stop P]
        a model reads an entry's name, summary and interface alone (no C, no assembly, no value) and writes predictions
  tools/func_claims.py test [F...]         evaluate them on the calls, and on the calls of 24 other functions
  tools/func_claims.py revise              what failed goes back with the results of half A; the corrected set counts on half B
  tools/func_claims.py third [--again]     what is still not confirmed, once more with the assembly in view; half B alone counts
                                           (--again: the fourth round, over what the third left, on another split of the calls)
  tools/func_claims.py extra               predictions for the statements the reader found untested (blind again); then test, review
  tools/func_claims.py review              a second reader: does what held cover the meaning?
  tools/func_claims.py compare             the corrected summaries against the assembly (it can only refuse)
  tools/func_claims.py report              the verdicts, the counts
  tools/func_claims.py check F             one function: its predictions and what the calls show (an entry's repro command)
  tools/func_claims.py promote [--dry]     the confirmed ones into symbols/db

A prediction is `when` and `then`, expressions over one call (GRAMMAR below). Calls made for tests (snap_synth_*) and
build-snapshots-fill are not play of the original and are never read.
"""
from __future__ import annotations

import argparse
import ast
import bisect
import collections
import concurrent.futures as cf
import datetime
import functools
import gzip
import hashlib
import json
import math
import mmap
import os
import random
import re
import struct
import subprocess
import sys
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import gamepaths    # noqa: E402

DB = ROOT / "symbols/db"
SNAPS = ROOT / "build-snapshots"
OUT = ROOT / "build/func-claims"
EFFECTS = OUT / "effects"
SAMPLES = OUT / "calls"     # recorded by `record`: NAME/snap_ROUTE_N.bin.gz, the N-th call of the function in the route
CLAIMS = OUT / os.environ.get("FUNC_CLAIMS", "claims.json")
TOOL = Path(gamepaths.MGBA_RUN).with_name("call_effects")
MAXCALLS, MAXSTEPS = 24, 400000
CONTROLS = 8            # of each kind: like summaries, neighbours in the ROM, any
_lock = threading.RLock()


# ── the entries ───────────────────────────────────────────────────────────────────────────────────────────

def _entry(p: Path) -> dict | None:
    import yaml
    t = p.read_text()
    if "kind: function" not in t:
        return None
    e = yaml.load(t, Loader=getattr(yaml, "CSafeLoader", yaml.SafeLoader))
    if e.get("kind") != "function":
        return None
    sig = (e.get("signature") or {}).get("c")
    return {"name": e["name"], "status": e["status"], "addr": int(str(e["address"]), 16) & ~1, "summary": " ".join(e.get("summary", "").split()),
            "interface": " ".join(str(e.get("interface") or "").split()), "sig": sig, "prev": e.get("previous_names") or []}


@functools.lru_cache(None)
def entries() -> dict[str, dict]:
    """Every function entry of symbols/db (cached until a file of the directory is newer)."""
    keep = OUT / "index.json"
    if keep.exists() and keep.stat().st_mtime > max(DB.stat().st_mtime, max(p.stat().st_mtime for p in DB.glob("*.yaml"))):
        return json.loads(keep.read_text())
    with cf.ProcessPoolExecutor(8) as ex:
        out = {e["name"]: e for e in ex.map(_entry, sorted(DB.glob("*.yaml")), chunksize=300) if e}
    OUT.mkdir(parents=True, exist_ok=True)
    keep.write_text(json.dumps(out))
    return out


@functools.lru_cache(None)
def symbols() -> dict[str, int]:
    """name -> address: the ELF's symbols, and every earlier name of a function."""
    out = {}
    for line in subprocess.run(["nm", gamepaths.ORIG_ELF], capture_output=True, text=True, check=True, timeout=60).stdout.splitlines():
        x = line.split()
        if len(x) == 3 and x[2][0] not in "$.":
            out[x[2]] = int(x[0], 16)
    for e in entries().values():
        for n in [*e["prev"], e["name"]]:
            out[n] = e["addr"]
        m = re.match(r"Proposed name: (\w+)", e["summary"])
        if m:
            out.setdefault(m[1], e["addr"])
    return out


@functools.lru_cache(None)
def by_addr() -> dict[int, str]:
    return {e["addr"]: n for n, e in entries().items()}


def captured(name: str) -> list[Path]:
    """The entry states of one function: the calls `record` picked, or else those captured for the port's tests (the routes and
    scenarios in turn), at most MAXCALLS."""
    mine = sorted((SAMPLES / name).glob("snap_*.bin.gz")) if (SAMPLES / name).is_dir() else []
    if mine:
        return sorted(mine, key=lambda p: hashlib.sha1(p.name.encode()).hexdigest())[:MAXCALLS]
    d = SNAPS / name
    by = collections.defaultdict(list)
    if d.is_dir():
        for p in sorted(d.iterdir()):
            m = re.fullmatch(r"snap_(.+)_(\d+)\.bin", p.name)
            if m and not m[1].startswith(("synth", "fill")) and not p.name.endswith(".exit.bin"):
                by[m[1]].append((int(m[2]), p))
    rows = [[p for _, p in sorted(v)] for _, v in sorted(by.items())]
    out = [r[i] for i in range(max(map(len, rows), default=0)) for r in rows if i < len(r)]
    return out[:MAXCALLS]


def source(path: str) -> str:
    """The route or scenario a captured call comes from."""
    return re.sub(r"^snap_|_\d+\.bin(\.gz)?$", "", Path(path).name)


# ── recording: calls that took different ways ────────────────────────────────────────────────────────────

SAMPLER = OUT / "call_samples"
WAYS = OUT / "ways"


def replay(route: str, *args: str) -> str:
    """One route on the original game under tools/call_samples.c (as tools/field_flow.py run_one)."""
    import data_flow as df
    end, start = df.routes()[route]
    env = dict(os.environ, ROOT=str(ROOT))
    needs_saves([route])
    pokes = subprocess.run(["bash", "-c", f'. tools/common.sh; poke_args "$ORIG_ROM" "$TRACES/{route}.trace"'], cwd=ROOT, env=env, capture_output=True,
                           text=True, check=True, timeout=60).stdout.split()
    r = subprocess.run(["nice", str(SAMPLER), "--cs-funcs", str(OUT / "ranges.txt"), "--cs-from", str(start), *args, gamepaths.ORIG_ROM, "--frames",
                        str(max(200000, 2 * end)), "--game-frame-addr", gamepaths.GAME_FRAME_ADDR, "--quiet", "--bios", gamepaths.GBA_BIOS,
                        "--input", str(df.TRACES / f"{route}.trace"), "--until-game-frame", str(end), *pokes], capture_output=True, text=True, timeout=14400)
    return r.stderr.strip()[-120:] if r.returncode == 0 else f"failed ({r.returncode}): {r.stderr[-300:]}"


def needs_saves(routes) -> None:
    """Stops when a route's start save is not there. They are not made here: one command makes many saves and starts an emulator for
    each, so workers that each made their own would write the same files at the same time."""
    import data_flow as df
    how = {}
    for r in routes:
        poke = df.TRACES / f"{r}.poke"
        if not (df.TRACES / f"{r}.sav").exists() and poke.exists() and (m := re.search(r"^# needs-sav: (.+)$", poke.read_text(), re.M)):
            how[r] = m[1]
    if how:
        sys.exit(f"{len(how)} start saves are missing ({', '.join(sorted(how)[:5])} ...). Make them first, one command after the other:\n  "
                 + "\n  ".join(sorted(set(how.values()))))


def build_sampler() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    src = [ROOT / "tools/call_samples.c", ROOT / "tools/mgba_run.c"]
    if not SAMPLER.exists() or SAMPLER.stat().st_mtime < max(p.stat().st_mtime for p in src):
        subprocess.run(["gcc", "-O3", "-march=native", "-include", "mgba/flags.h", "-o", str(SAMPLER), str(src[0]), "-lmgba", "-lz"], check=True, timeout=120)
    at = sorted({e["addr"] for e in entries().values()})
    (OUT / "ranges.txt").write_text("".join(f"{a:x} {min(b, a + 0x2000):x}\n" for a, b in zip(at, at[1:] + [at[-1] + 0x1000])))


def pick(ways: dict[tuple[int, str], list[tuple[str, int]]]) -> dict[str, list[tuple[int, int]]]:
    """route -> [(function, n)]: for each function one call of every way, then a second one from another route, at most MAXCALLS."""
    by = collections.defaultdict(list)
    for (f, _), calls in sorted(ways.items()):
        by[f].append(calls)
    out = collections.defaultdict(set)
    for f, rows in by.items():
        got: list[tuple[str, int]] = []
        for turn in range(6):
            for calls in rows:
                left = [c for c in calls if c not in got]
                used = {r for r, _ in got if any((r, n) in calls for x, n in got if x == r)}
                if left and len(got) < MAXCALLS:
                    got.append(next((c for c in left if c[0] not in used), left[0]))
        for r, n in got:
            out[r].add((f, n))
    return {r: sorted(v) for r, v in out.items()}


def keep_calls(route: str, d: Path) -> None:
    for p in d.glob("*.bin.gz"):
        a, n = p.name[:-7].split("_")
        to = SAMPLES / by_addr()[int(a, 16)]
        to.mkdir(parents=True, exist_ok=True)
        p.replace(to / f"snap_{route}_{n}.bin.gz")


def cmd_record(a) -> None:
    """Both passes over all routes (tools/traces/routes.tsv), a route at a time; what is done stays done."""
    import data_flow as df
    needs_saves(df.routes())
    build_sampler()
    WAYS.mkdir(exist_ok=True)
    rs = sorted(df.routes(), key=lambda r: df.routes()[r][1] * 0.1 - df.routes()[r][0] + df.routes()[r][1])
    by_addr()

    def first(r: str) -> None:
        if not (WAYS / f"{r}.txt").exists():
            t = time.time()
            said = replay(r, "--cs-paths", str(WAYS / f"{r}.tmp"))
            if not said.startswith("failed"):
                (WAYS / f"{r}.tmp").replace(WAYS / f"{r}.txt")
            print(f"ways {r}: {time.time() - t:.0f} s {said}", flush=True)
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        list(ex.map(first, rs))
    ways = collections.defaultdict(list)
    for r in sorted(rs, key=lambda r: hashlib.sha1(r.encode()).hexdigest()):
        if (WAYS / f"{r}.txt").exists():
            for line in (WAYS / f"{r}.txt").read_text().splitlines():
                f, h, *ns_ = line.split()
                ways[int(f, 16), h] += [(r, int(n)) for n in ns_ if n != "0"]
    todo = pick(ways)
    print(f"{len({f for f, _ in ways})} functions, {len(ways)} ways, {sum(map(len, todo.values()))} calls to save from {len(todo)} routes", flush=True)

    def second(r: str) -> None:
        if (WAYS / f"{r}.saved").exists():
            return
        d = OUT / "part" / r
        d.mkdir(parents=True, exist_ok=True)
        (WAYS / f"{r}.list").write_text("".join(f"{f:x} {n}\n" for f, n in todo[r]))
        said = replay(r, "--cs-take", str(WAYS / f"{r}.list"), str(d))
        keep_calls(r, d)
        if not said.startswith("failed"):
            (WAYS / f"{r}.saved").write_text(said)
        print(f"calls {r}: {len(todo[r])} {said}", flush=True)
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        list(ex.map(second, sorted(todo, key=lambda r: rs.index(r))))


# ── what the calls did ────────────────────────────────────────────────────────────────────────────────────

def _effects(names: list[str]) -> int:
    paths = {n: captured(n) for n in names}
    text = "\n".join(str(p) for n in names for p in paths[n])
    r = subprocess.run([str(TOOL), gamepaths.ORIG_ROM, gamepaths.GBA_BIOS, str(MAXSTEPS)], input=text, capture_output=True, text=True,
                       env=dict(os.environ, FUNCTIONS=str(OUT / "functions.txt")), timeout=1500)
    got = collections.defaultdict(list)
    for line in r.stdout.splitlines():
        j = json.loads(line)
        n = Path(j["path"]).parent.name
        if j["ok"]:
            got[n].append(j)
    for n in names:
        rows, seen = [], set()
        for j in got[n]:            # equal calls count once: the registers that go in, what changes, what is called
            with (gzip.open if j["path"].endswith(".gz") else open)(j["path"], "rb") as f:
                regs = struct.unpack("<19I", f.read(76))
            j["regs"] = list(regs[2:17])
            j["path"] = os.path.relpath(j["path"], ROOT)
            key = hashlib.sha1(json.dumps([j["regs"][:13], j["out"][:8], j["mem"], [c[:4] for c in j["calls"]]]).encode()).hexdigest()
            if key not in seen:
                seen.add(key)
                rows.append(j)
        tmp = EFFECTS / f"{n}.{os.getpid()}.tmp"
        tmp.write_bytes(gzip.compress(json.dumps({"calls": rows, "captured": len(paths[n]), "returned": len(got[n])}).encode(), 5))
        tmp.replace(EFFECTS / f"{n}.json.gz")
    return len(names)


def make_effects(names: list[str], jobs: int = 8) -> None:
    EFFECTS.mkdir(parents=True, exist_ok=True)
    (OUT / "functions.txt").write_text("\n".join(f"{e['addr']:x}" for e in entries().values()))
    if not TOOL.exists():
        subprocess.run(["make", "-C", str(ROOT / "tools"), "call_effects"], check=True, timeout=120, stdout=subprocess.DEVNULL)
    parts = [names[i:i + 20] for i in range(0, len(names), 20)]
    with cf.ThreadPoolExecutor(jobs) as ex:
        for k, _ in enumerate(ex.map(_effects, parts)):
            if k % 50 == 49:
                print(f"{20 * (k + 1)} of {len(names)}", flush=True)


def cmd_effects(a) -> None:
    todo = [n for n in entries() if (a.again or not (EFFECTS / f"{n}.json.gz").exists()) and captured(n)]
    print(len(todo), "functions with captured calls to run")
    make_effects(todo, a.jobs)


REGIONS = ((0x02000000, 0x40000), (0x03000000, 0x8000), (0x04000000, 0x400), (0x05000000, 0x400), (0x06000000, 0x18000),
           (0x07000000, 0x400), (0x0E000000, 0x8000))


class Undefined(Exception):
    """The expression has no value on this call: a wild address, or the result of a function that was not called."""


@functools.lru_cache(None)
def rom() -> bytes:
    return Path(gamepaths.ORIG_ROM).read_bytes()


class Call:
    """One recorded call: memory before and after, registers, functions entered."""

    def __init__(self, name: str, j: dict):
        self.name, self.j, self.regs, self.out, self.calls = name, j, j["regs"], j["out"], j["calls"]
        self._snap = self._after = None

    @property
    def after(self) -> dict[int, int]:
        if self._after is None:
            self._after = {a + i: b for a, h in self.j["mem"] for i, b in enumerate(bytes.fromhex(h))}
        return self._after

    def byte(self, a: int, phase: int) -> int:
        if phase and a in self.after:
            return self.after[a]
        if 0x08000000 <= a < 0x08000000 + len(rom()):
            return rom()[a - 0x08000000]
        off = 76
        for base, size in REGIONS:
            if base <= a < base + size:
                if self._snap is None:
                    if self.j["path"].endswith(".gz"):
                        self._snap = gzip.decompress((ROOT / self.j["path"]).read_bytes())
                    else:
                        with open(ROOT / self.j["path"], "rb") as f:
                            self._snap = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
                return self._snap[off + a - base]
            off += size
        raise Undefined(f"no memory at {a:#x}")

    def read(self, a: int, n: int, phase: int) -> int:
        return sum(self.byte(a + i, phase) << 8 * i for i in range(n))


@functools.lru_cache(40)
def calls_of(name: str) -> tuple[Call, ...]:
    p = EFFECTS / f"{name}.json.gz"
    if not p.exists():
        return ()
    return tuple(Call(name, j) for j in json.loads(gzip.decompress(p.read_bytes()))["calls"])


# ── the expressions ───────────────────────────────────────────────────────────────────────────────────────

GRAMMAR = """Expression language (Python operators on integers: + - * // % & | ^ ~ << >>, comparisons, and/or/not, in [..], a if c else b):
  r0 .. r12                    a register when the function is entered; out(r0) the register when it returns
  out(Z), out(N), out(C)       a processor flag when it returns (1 or 0)
  Struct.Field                 a field of a structure that exists once, BEFORE the call
  Struct(address).Field        a field of the structure at that address: BattleObject(r5).Timer, AIData(BattleObject(r5).AIDataPtr).StepTimer
  u8(a) u16(a) u32(a) s8(a) s16(a) s32(a)   memory at an address; a RAM or ROM symbol's name is its address: u8(eToolkit + 4)
  after(expression)            the expression with memory as it is AFTER the call (registers r0..r12 stay those of the entry):
                               after(BattleObject(r5).Timer) == BattleObject(r5).Timer - 1;  after(BattleObject(out(r5)).Type)
  changed(E, ...)              every one of these places holds another value after the call; unchanged(E, ...) none does
  only(Struct(address), F1, F2, ...)   of this one structure instance nothing but these fields changes
  stores()                     how many bytes of memory the call changed (its own stack left out)
  calls(Function)              how many times that function was entered during the call, at any depth
  arg(Function, 0)             its r0 at the first of those entries (0 to 7: r0 to r7); any_arg(Function, 0, value): in some entry r0 was value
  result(Function, 0)          r0 (0 to 7) when the first of them returned
  event_flag(n)                1 when event flag n is set
  signed(x, 16)                x as a signed number of 16 (8, 32) bits; abs, min, max
Fields are unsigned of their size. No strings, no other names."""

OPS = {ast.Add: lambda a, b: a + b, ast.Sub: lambda a, b: a - b, ast.Mult: lambda a, b: a * b, ast.BitAnd: lambda a, b: a & b,
       ast.BitOr: lambda a, b: a | b, ast.BitXor: lambda a, b: a ^ b, ast.LShift: lambda a, b: a << min(max(b, 0), 64), ast.RShift: lambda a, b: a >> max(b, 0)}
CMP = {ast.Eq: lambda a, b: a == b, ast.NotEq: lambda a, b: a != b, ast.Lt: lambda a, b: a < b, ast.LtE: lambda a, b: a <= b,
       ast.Gt: lambda a, b: a > b, ast.GtE: lambda a, b: a >= b}


@functools.lru_cache(None)
def structs() -> dict[str, dict[str, tuple[int, int]]]:
    """struct -> field -> (offset, size); the parts inside another struct (sprite, header, AI state) also under the outer one."""
    import field_claims as fc
    import field_flow as ff
    out = {s: {n: (f["offset"], f["size"]) for n, f in fs.items() if f["size"]} for s, fs in fc.by_struct().items()}
    for inner, places in ff.inside().items():
        for outer, at in places:
            for n, (o, z) in out.get(inner, {}).items():
                out.setdefault(outer, {}).setdefault(n, (at + o, z))
    return out


@functools.lru_cache(None)
def singles() -> dict[str, int]:
    import field_flow as ff
    n = collections.Counter(s for _, _, s, _ in ff.instances())
    return {s: a for a, _, s, _ in ff.instances() if n[s] == 1}


@functools.lru_cache(None)
def bases(s: str) -> frozenset[int]:
    """Where the instances of a structure lie; empty when that is not known."""
    import field_claims as fc
    return frozenset(x[0] for x in fc.spots(s)) if s in structs() else frozenset()


def is_one(s: str, at: int) -> None:
    """Undefined when AT is not an instance of S: a prediction about BattleObject(r0) says nothing when r0 is no object."""
    if bases(s) and at not in bases(s):
        raise Undefined(f"{at:#x} is not a {s}")


def place(node, c: Call, phase: int) -> tuple[int, int]:
    """(address, size) of Struct.Field, Struct(address).Field or u16(address)."""
    if isinstance(node, ast.Attribute):
        base = node.value
        if isinstance(base, ast.Name):
            if base.id not in singles():
                raise ValueError(f"{base.id} is not a structure that exists once")
            s, at = base.id, singles()[base.id]
        elif isinstance(base, ast.Call) and isinstance(base.func, ast.Name) and base.func.id in structs() and len(base.args) == 1:
            s, at = base.func.id, value(base.args[0], c, phase)
            is_one(s, at)
        else:
            raise ValueError(f"not a structure: {ast.unparse(base)}")
        if node.attr not in structs()[s]:
            raise ValueError(f"no field {s}.{node.attr}")
        o, z = structs()[s][node.attr]
        return at + o, z
    if isinstance(node, ast.Call) and isinstance(node.func, ast.Name) and re.fullmatch(r"[us](8|16|32)", node.func.id):
        return value(node.args[0], c, phase) & 0xFFFFFFFF, int(node.func.id[1:]) // 8
    raise ValueError(f"not a place in memory: {ast.unparse(node)}")


def func(node) -> int:
    if not isinstance(node, ast.Name) or node.id not in symbols():
        raise ValueError(f"no function {ast.unparse(node)}")
    return symbols()[node.id] & ~1


def value(node, c: Call, phase: int = 0):
    """The value of a parsed expression on one call. ValueError: not in the language. Undefined: no value here."""
    ev = lambda n: value(n, c, phase)   # noqa: E731
    if isinstance(node, ast.Expression):
        return ev(node.body)
    if isinstance(node, ast.Constant) and isinstance(node.value, (int, bool)):
        return int(node.value)
    if isinstance(node, ast.Name):
        m = re.fullmatch(r"r(\d|1[0-2])", node.id)
        if m:
            return c.regs[int(m[1])]
        if node.id in ("True", "true"):
            return 1
        if node.id in symbols():
            return symbols()[node.id]
        raise ValueError(f"unknown name {node.id}")
    if isinstance(node, ast.Attribute):
        a, z = place(node, c, phase)
        return c.read(a, z, phase)
    if isinstance(node, ast.BinOp):
        x, y = ev(node.left), ev(node.right)
        if isinstance(node.op, (ast.FloorDiv, ast.Mod, ast.Div)):
            if not y:
                raise Undefined("division by zero")
            return x % y if isinstance(node.op, ast.Mod) else x // y
        if type(node.op) in OPS:
            return OPS[type(node.op)](x, y)
    if isinstance(node, ast.UnaryOp):
        x = ev(node.operand)
        return -x if isinstance(node.op, ast.USub) else int(not x) if isinstance(node.op, ast.Not) else ~x if isinstance(node.op, ast.Invert) else x
    if isinstance(node, ast.BoolOp):
        x = 0
        for n in node.values:
            x = ev(n)
            if bool(x) != isinstance(node.op, ast.And):
                break
        return int(bool(x))
    if isinstance(node, ast.IfExp):
        return ev(node.body) if ev(node.test) else ev(node.orelse)
    if isinstance(node, ast.Compare):
        left = ev(node.left)
        for op, right in zip(node.ops, node.comparators):
            if isinstance(op, (ast.In, ast.NotIn)):
                if not isinstance(right, (ast.List, ast.Tuple, ast.Set)):
                    raise ValueError("in needs a list")
                if (left in [ev(y) for y in right.elts]) != isinstance(op, ast.In):
                    return 0
                continue
            y = ev(right)
            if isinstance(op, (ast.Eq, ast.NotEq)) and (left < 0) != (y < 0):      # -1 == 0xFFFF: a negative number against an unsigned field
                w = next((8 * n for n in (1, 2, 4) if max(left, y) < 1 << 8 * n), 32)
                left, y = left & (1 << w) - 1, y & (1 << w) - 1
            if not CMP[type(op)](left, y):
                return 0
            left = y
        return 1
    if isinstance(node, ast.Call) and isinstance(node.func, ast.Name):
        f, a = node.func.id, node.args
        if re.fullmatch(r"[us](8|16|32)", f) and len(a) == 1:
            at, z = place(node, c, phase)
            x = c.read(at, z, phase)
            return x - (1 << 8 * z) if f[0] == "s" and x >> 8 * z - 1 else x
        if f == "after" and len(a) == 1:
            return value(a[0], c, 1)
        if f == "out" and len(a) == 1 and isinstance(a[0], ast.Name):
            n = a[0].id
            if n in "NZCV":
                return c.j["flags"] >> "VCZN".index(n) & 1
            if re.fullmatch(r"r(\d|1[0-2])", n):
                return c.out[int(n[1:])]
        if f in ("changed", "unchanged") and a:
            for x in a:
                at, z = place(x, c, 0)
                if (c.read(at, z, 0) != c.read(at, z, 1)) != (f == "changed"):
                    return 0
            return 1
        if f == "only" and len(a) >= 1:
            at, s = instance(a[0], c)
            size = max(o + z for o, z in structs()[s].values())
            free = set()
            for x in a[1:]:
                n = x.id if isinstance(x, ast.Name) else x.attr if isinstance(x, ast.Attribute) else ""
                if n not in structs()[s]:
                    raise ValueError(f"no field {s}.{n}")
                o, z = structs()[s][n]
                free |= set(range(o, o + z))
            return int(not any(at <= b < at + size and b - at not in free for b in c.after))
        if f == "stores" and not a:
            return len(c.after)
        if f == "calls" and len(a) == 1:
            to = func(a[0])
            return sum(x[0] == to for x in c.calls)
        if f in ("arg", "result", "any_arg") and a:
            to = func(a[0])
            rows = [x for x in c.calls if x[0] == to]
            k = ev(a[1]) if len(a) > 1 else 0
            if not 0 <= k <= 7:
                raise ValueError("register 0 to 7")
            if f == "any_arg":
                return int(any(x[3][k] == ev(a[2]) & 0xFFFFFFFF for x in rows))
            if not rows or f == "result" and rows[0][4] is None:
                raise Undefined(f"{ast.unparse(a[0])} is not called")
            return rows[0][3 if f == "arg" else 4][k]
        if f == "event_flag" and len(a) == 1:
            n = ev(a[0])
            return c.byte(symbols()["eEventFlags"] + (n >> 3), phase) >> 7 - (n & 7) & 1
        if f == "signed" and len(a) == 2:
            x, w = ev(a[0]), ev(a[1])
            x &= (1 << w) - 1
            return x - (1 << w) if x >> w - 1 else x
        if f in ("abs", "min", "max") and a:
            return {"abs": abs, "min": min, "max": max}[f](*[ev(x) for x in a])
    raise ValueError(f"not understood: {ast.unparse(node) if isinstance(node, ast.AST) else node}"[:120])


def instance(node, c: Call) -> tuple[int, str]:
    if isinstance(node, ast.Name) and node.id in singles():
        return singles()[node.id], node.id
    if isinstance(node, ast.Call) and isinstance(node.func, ast.Name) and node.func.id in structs() and len(node.args) == 1:
        at = value(node.args[0], c, 0)
        is_one(node.func.id, at)
        return at, node.func.id
    raise ValueError(f"not a structure: {ast.unparse(node)}")


def names_ok(node) -> None:
    """ValueError for a name the language does not know, also in a branch no call reaches."""
    fake = Call("", {"regs": [0x02036870] * 15, "out": [0] * 13, "calls": [], "mem": [], "flags": 0, "path": ""})
    fake._after = {}
    fake.byte = lambda a, phase: 0      # type: ignore[method-assign]
    todo = [node]
    while todo:
        n = todo.pop()
        if isinstance(n, ast.Call) and isinstance(n.func, ast.Name) and n.func.id in structs():
            todo += n.args                                  # Struct(address): only the address is an expression
            continue
        if isinstance(n, (ast.Attribute, ast.Call, ast.Compare, ast.Name)):
            try:
                value(n, fake, 0)
            except (Undefined, IndexError):
                pass
        if isinstance(n, ast.Attribute):
            todo.append(n.value) if isinstance(n.value, ast.Call) else None
        elif isinstance(n, ast.Call) and n.func.id in ("calls", "arg", "result", "any_arg", "only", "out"):     # type: ignore[attr-defined]
            todo += [x for x in n.args[1:] if n.func.id != "only"]                                              # type: ignore[attr-defined]
        elif isinstance(n, ast.Call):
            todo += n.args
        else:
            todo += ast.iter_child_nodes(n)


# ── the test ──────────────────────────────────────────────────────────────────────────────────────────────

def parsed(p: dict) -> tuple:
    w, t = ast.parse(p["when"] or "1", mode="eval"), ast.parse(p["then"], mode="eval")
    names_ok(w), names_ok(t)
    return w, t


def holds(w, t, c: Call) -> int:
    """-1: `when` is not true on this call; 1: `then` holds; 0: it does not."""
    try:
        if not value(w, c):
            return -1
    except Undefined:
        return -1
    try:
        return int(bool(value(t, c)))
    except Undefined:
        return 0


def explain(t, c: Call) -> str:
    """The two sides of the comparisons in `then` on one call."""
    out = []
    for n in ast.walk(t):
        if isinstance(n, ast.Compare) and len(n.ops) == 1 and not isinstance(n.ops[0], (ast.In, ast.NotIn)):
            try:
                out.append(f"{ast.unparse(n.left)[:60]} is {value(n.left, c):#x}, {ast.unparse(n.comparators[0])[:40]} is {value(n.comparators[0], c):#x}")
            except Undefined as x:
                out.append(str(x))
    return "; ".join(out[:2])


# What evaluating a prediction raises when its text makes no sense (a field that does not exist, ...): it says nothing then.
UNTESTABLE = (ValueError, SyntaxError, TypeError, RecursionError, IndexError, KeyError, OverflowError, MemoryError, AttributeError)


def in_a(k: int, rnd: int) -> bool:
    """Whether call K is in half A, the half a model may have seen. Calls 0, 2, 4, ... are; for a set of the fourth round
    (round 3) it is 0, 3, 4, 7, ...: another split, so half of the calls that count were in no half shown before."""
    return k % 4 in (0, 3) if rnd == 3 else k % 2 == 0


def run(name: str, preds: list[dict]) -> list[dict]:
    """Each prediction on the calls of one function, counted per half (in_a()); a single call is half B."""
    cs = calls_of(name)
    out = []
    for p in preds:
        r = {"when": p["when"], "then": p["then"], "claim": p.get("claim"), "round": p.get("round", 1), "A": [0, 0], "B": [0, 0], "miss": [], "missB": 0}
        try:
            w, t = parsed(p)
            for k, c in enumerate(cs):
                h = holds(w, t, c)
                if h < 0:
                    continue
                half = "A" if in_a(k, r["round"]) and len(cs) > 1 else "B"
                r[half][0] += 1
                r[half][1] += h
                if not h and half == "A" and len(r["miss"]) < 3:
                    r["miss"].append(explain(t, c))
        except UNTESTABLE as x:
            r["error"] = str(x)[:140]
        out.append(r)
    return out


@functools.lru_cache(None)
def usable() -> list[str]:
    """The functions with recorded effects, in ROM order: what a control is drawn from."""
    have = {p.name[:-8] for p in EFFECTS.glob("*.json.gz") if p.stat().st_size > 120}
    return sorted((n for n in entries() if n in have), key=lambda n: entries()[n]["addr"])


@functools.lru_cache(None)
def _tfidf() -> tuple[dict[str, dict[str, float]], dict[str, list[str]]]:
    words = {n: set(re.findall(r"[a-z0-9]{2,}", (n + " " + entries()[n]["summary"]).lower().replace("_", " "))) for n in usable()}
    df = collections.Counter(w for v in words.values() for w in v)
    vec, inv = {}, collections.defaultdict(list)
    for n, v in words.items():
        x = {w: math.log(len(words) / df[w]) for w in v}
        k = math.sqrt(sum(y * y for y in x.values())) or 1
        vec[n] = {w: y / k for w, y in x.items()}
        for w in v:
            if df[w] < 2500:
                inv[w].append(n)
    return vec, inv


def controls(name: str) -> dict[str, list[str]]:
    """Other functions the same predictions are tried on: those with the most similar entry, those next to it in the ROM, any."""
    vec, inv = _tfidf()
    score: collections.Counter = collections.Counter()
    for w, x in vec.get(name, {}).items():
        for o in inv.get(w, ()):
            score[o] += x * vec[o][w]
    score.pop(name, None)
    like = [n for n, _ in score.most_common(CONTROLS)]
    us = usable()
    i = bisect.bisect_left([entries()[n]["addr"] for n in us], entries()[name]["addr"])
    near = [n for n in sorted(us[max(0, i - 20):i + 21], key=lambda n: abs(entries()[n]["addr"] - entries()[name]["addr"])) if n != name and n not in like][:CONTROLS]
    some = [n for n in random.Random(name).sample(us, 40) if n != name and n not in like and n not in near][:CONTROLS]
    return {"like": like, "near": near, "any": some}


def test(name: str, c: dict) -> dict:
    """One function's predictions on its own calls and on those of its controls. A control passes the set when nothing
    of what held here fails there and at least half of it was put to the test there."""
    recs = run(name, c["predictions"])
    kept = [(p, r) for p, r in zip(c["predictions"], recs) if "error" not in r and verdict(r) == "held"]
    res: dict = {"predictions": recs, "from": where_from(calls_of(name)), "calls": len(calls_of(name)), "sources": len({source(x.j["path"]) for x in calls_of(name)}), "pass": {}, "tried": {}}
    for r in recs:
        r["others"] = [0, 0]                # controls where `when` was true, and those of them where it held
    trees = [parsed(p) for p, _ in kept]
    for kind, others in controls(name).items():
        res["pass"][kind], res["tried"][kind] = [], 0
        for o in others:
            cs = calls_of(o)[:6]
            if not cs:
                continue
            res["tried"][kind] += 1
            got = []
            for (w, t), (_, r) in zip(trees, kept):
                if "error" in r:
                    continue
                try:
                    hs = [h for h in (holds(w, t, x) for x in cs) if h >= 0]
                except UNTESTABLE as x:     # its own calls never came to the part that makes no sense (2026-12-25)
                    r["error"] = str(x)[:140]
                    continue
                if hs:
                    r["others"][0] += 1
                    r["others"][1] += all(hs)
                    got.append(all(hs))
            if got and all(got) and 2 * len(got) >= len(kept):
                res["pass"][kind].append(o)
    return res


def verdict(r: dict) -> str:
    """held | failed | unseen | error for one prediction. A corrected one (round 2 or 3) needs calls of half B, which the model did not see;
    a call of half A that contradicts it refutes it all the same (since 2027-01-02)."""
    if "error" in r:
        return "error"
    if r["A"][1] < r["A"][0]:
        return "failed"
    n, ok = r["B"] if r["round"] >= 2 else (r["A"][0] + r["B"][0], r["A"][1] + r["B"][1])
    return "unseen" if not n else "held" if n == ok else "failed"


def telling(r: dict) -> bool:
    """A held prediction that at most a third of the other functions pass where they are put to it, or that asks for
    something they never come to (its `when` is true for almost none of them)."""
    return verdict(r) == "held" and (3 * r["others"][1] <= r["others"][0] or r["others"][1] <= 2)


def outcome(res: dict) -> str:
    """refuted | nothing (no prediction could be tested) | vacuous | held"""
    vs = [verdict(r) for r in res["predictions"]]
    if "failed" in vs:
        return "refuted"
    if "held" not in vs:
        return "nothing"
    like, total = len(res["pass"]["like"]), sum(map(len, res["pass"].values()))
    if 4 * like > res["tried"]["like"] or 6 * total > sum(res["tried"].values()) or not any(telling(r) for r in res["predictions"]):
        return "vacuous"
    return "held"


def _test(x):
    return x[0], test(*x)


def cmd_test(a) -> None:
    claims = load(CLAIMS)
    todo = {n: c for n, c in claims.items() if c["predictions"] and (n in a.names if a.names else a.again or "test" not in c)}
    usable(), _tfidf(), symbols(), structs(), singles()
    with cf.ProcessPoolExecutor(a.jobs) as ex:
        for n, r in ex.map(_test, todo.items(), chunksize=4):
            claims[n]["test"] = r
            claims[n]["outcome"] = outcome(r)
    for n, c in claims.items():
        if not c["predictions"]:
            c["outcome"] = "untestable"
    save(claims)
    print(len(todo), "tested;", dict(collections.Counter(c.get("outcome") for c in claims.values())))


# ── what a call did, in words ─────────────────────────────────────────────────────────────────────────────

@functools.lru_cache(None)
def places() -> tuple[list[int], list[tuple[int, int, str]]]:
    import field_flow as ff
    rows = sorted((a, z, s) for a, z, s, _ in ff.instances())
    return [r[0] for r in rows], rows


@functools.lru_cache(None)
def ram_symbols() -> tuple[list[int], list[str]]:
    rows = sorted((a, n) for n, a in symbols().items() if 0x02000000 <= a < 0x03008000 and not re.search(r"_End$|_end$", n))
    return [a for a, _ in rows], [n for _, n in rows]


def where(a: int, c: Call) -> str:
    """The field (or symbol) that holds a changed byte."""
    at, rows = places()
    i = bisect.bisect_right(at, a) - 1
    if i >= 0 and a < rows[i][0] + rows[i][1]:
        base, _, s = rows[i]
        fs = [(z, n) for n, (o, z) in structs()[s].items() if o <= a - base < o + z]
        reg = next((f"r{r}" for r in (5, 7, 0, 1, 2, 3, 4, 6) if c.regs[r] == base), "")
        return f"{s}{f'({reg})' if reg else '' if s in singles() else '(another)'}.{min(fs)[1] if fs else hex(a - base)}"
    if a >= 0x05000000:
        return {5: "palette", 6: "VRAM", 7: "OAM", 14: "save memory"}[a >> 24]
    if a >= 0x04000000:
        return "display registers"
    ats, ns_ = ram_symbols()
    i = bisect.bisect_right(ats, a) - 1
    return ns_[i] if i >= 0 else hex(a)


def effects_text(name: str, half: str = "", rnd: int = 1) -> str:
    """What the calls did: the functions entered directly, and the places that changed, with how many calls."""
    cs = [c for k, c in enumerate(calls_of(name)) if not half or in_a(k, rnd) == (half == "A")]
    fn, pl = collections.Counter(), collections.Counter()
    for c in cs:
        top = [x for x in c.calls if x[2] == 0 or x[1] and x[2] <= 1]
        fn.update({by_addr().get(x[0], hex(x[0])) for x in top})
        pl.update({where(x, c) for x in list(c.after)[:3000]})
    n = len(cs)
    show = lambda k: ", ".join(f"{x} ({v})" for x, v in k.most_common(14)) + (f", and {len(k) - 14} more" if len(k) > 14 else "")   # noqa: E731
    return f"{n} calls. Enters: {show(fn) or 'nothing'}. Changes: {show(pl) or 'nothing'}."


# ── what the model reads ──────────────────────────────────────────────────────────────────────────────────

VOCAB = ("BattleObject", "ObjectSprite", "AIData", "AIAttackVars", "CollisionData", "PanelData", "BattleState", "GameState", "Toolkit", "NaviStats", "OWPlayerObject",
         "OverworldNPCObject", "OverworldMapObject", "Camera", "Chatbox", "SubMenu", "CutsceneState", "Joypad", "RenderInfo", "S20364C0", "S2001c04", "S203CBE0", "S200A220")


@functools.lru_cache(None)
def vocabulary() -> str:
    import field_claims as fc
    out = []
    for s in VOCAB:
        fs = {n: f for n, f in fc.by_struct().get(s, {}).items() if f["size"] in (1, 2, 4) and n not in ("Size", "End") and "And" not in n and not re.match(r"Extra(Half|Byte)", n)}
        rows = sorted(fs.items(), key=lambda x: (x[1]["offset"], x[1]["size"]))
        size = {1: "", 2: ":2", 4: ":4"}
        out.append(f"{s}{' (once)' if s in singles() else ''}: " + " ".join(f"{f['offset']:x}={n}{size[f['size']]}" for n, f in rows))
    return "\n".join(out)


@functools.lru_cache(None)
def helpers() -> str:
    """The functions most others call: names a prediction can use although the summary only says what they do."""
    keep = OUT / "helpers.json"
    if not keep.exists():
        n: collections.Counter = collections.Counter()
        for f in usable():
            n.update({x[0] for c in calls_of(f) for x in c.calls if x[2] == 0})
        keep.write_text(json.dumps([by_addr()[a] for a, _ in n.most_common(400) if a in by_addr()][:110]))
    rows = []
    for f in json.loads(keep.read_text()):
        e = entries().get(f)
        if e:
            rows.append(f"{f}: {(e['summary'] if not e['interface'] else e['interface'].split(';')[0])[:90]}")
    return "\n".join(rows)


CONVENTIONS = """How the game's code works: in object code r5 is the object (BattleObject in battle, an overworld object outside), r7 often its AI attack
variables (AIAttackVars; they are part of AIData, whose address is BattleObject(r5).AIDataPtr), r10 the toolkit. State bytes (CurState, CurAction, CurPhase,
HitElement, AttackElement) usually step by 4 because they index tables of code pointers. Spawn functions return the new object in r5 (0: none) and take
r0 = index, r1..r3 = position, r4 = parameters. Coordinates X, Y, Z are 16.16 fixed point. GameState.SubsystemIndex is 0x0C in battle and 4 on the map.
A jump table's handler is entered as a call. An `init` step usually runs when PhaseInitialized (or StepAndInitFlag) is 0 and sets it."""


@functools.lru_cache(None)
def system_ask() -> str:
    return f"""You test the documentation of a disassembly of Mega Man Battle Network 6 (GBA). For each function you get its name, its documented summary
and sometimes its interface. You do not see code, on purpose: the documentation may be wrong, and your predictions must be able to show it.
Write what must be true of EVERY call of the function if its documentation is right. Your predictions are run on recorded calls of the original game
(registers, memory and called functions, before and after). A wrong one is a finding, so do not hedge; but do not invent either: predict only what the text says or implies.

{GRAMMAR}

{CONVENTIONS}

Structures (offset=Field, size 1 unless :2 or :4 bytes). BattleObject, OWPlayerObject and the other objects also have the fields of ObjectSprite, AIData those of AIAttackVars:
{vocabulary()}

Functions many others call (what they take and give):
{helpers()}

Reply with one JSON array and nothing else, one object per function, in order:
{{"function": "name",
 "statements": ["each separate thing the summary says the function does, returns or is for, short; the main thing first"],
 "predictions": [{{"claim": 0, "when": "expression", "then": "expression"}}]}}
claim: the number of the statement the prediction tests. 2 to 10 predictions. A later reader accepts the function only when every statement that matters
was tested, so give each statement its own prediction, the main one first: every value written, every field, every helper with its arguments, every case of a
condition, in the exact form the text gives. A register is a structure only when the interface, the text or the conventions above say so.
Good predictions name exact values, exact places and conditions: they fail for a function that does something similar with another field, value, table or target.
`when` is "1" when it must always hold. Use `when` for the case a statement speaks of, and predict the other case too when the text gives it.
Useless: what any function of this kind would pass (r5 is unchanged, something changes, the game is in battle), and what only repeats a condition.
Where the text names a value or a field, use it. Where it only says what the function achieves, predict the visible trace of that
(which helper it calls with what, which field ends with which value). If the text says nothing that could fail, give "predictions": [].
Example: "Counts Timer down; at zero plays sound 0x8B and goes to action 8. Returns 1 when done." gives
{{"function": "x", "statements": ["counts Timer down", "at zero plays sound 0x8B", "at zero sets CurAction to 8", "returns 1 when done, else 0"], "predictions": [
{{"claim": 0, "when": "BattleObject(r5).Timer > 0", "then": "after(BattleObject(r5).Timer) == BattleObject(r5).Timer - 1"}},
{{"claim": 1, "when": "1", "then": "any_arg(PlaySoundEffect, 0, 0x8B) == (after(BattleObject(r5).Timer) == 0)"}},
{{"claim": 2, "when": "after(BattleObject(r5).Timer) == 0", "then": "after(BattleObject(r5).CurAction) == 8"}},
{{"claim": 3, "when": "1", "then": "out(r0) == (after(BattleObject(r5).Timer) == 0)"}}]}}
Keep it short: no explanations, no text outside the JSON. Think briefly."""


REVISE = """
This is the second round. You see how your predictions did on half of the calls (A), what those calls did, and must decide for each function where the
fault lies: "prediction" (the text is right, the prediction said more or something else), "summary" (the text is wrong or incomplete: the calls do something
else) or "expression" (only the wording in the expression language was wrong). Give a new set of predictions for the text as it should be; they are tested
on the other half of the calls, which you do not see. They must be as sharp as before: do not weaken one until it cannot fail. If no reading of the
text fits the calls, give []. The object then has two more keys:
 "fault": "prediction|summary|expression",
 "summary": "only when the fault is the summary: the corrected text: one or two plain sentences that stand alone, say what the function does and is for, keep all that was right in
 the old text and only what the calls support. A reader must not notice that there was an older text: nothing about what the function does not do\""""

EXTRA = """
This is a further round. Some statements of each text have no prediction yet, or one that a reader found too weak. Write predictions for those statements
only ("claim" is the number in the list given), exact enough that they fail when the statement is false. You do not see how the calls went. If a
statement cannot be tested with this language, leave it out. Reply with the same JSON, without "statements"."""

THIRD = """
This is the last round. Earlier predictions of yours failed, or a reader found that they do not test what the text says, or the text is wrong. You now also
see the function's assembly. First correct the text where the assembly or the calls contradict it, and take out what the calls listed cannot show; keep all
that is right, above all what the function is for in the game. Then write predictions for the text as it should be: at least one that tests its main point,
exact enough to fail if the text were false, and conditions ("when") that the calls listed come to. They are tested on the other half of the calls, which you
do not see: a rule that is only true of the calls listed will fail. The object then has one more key:
 "summary": "always: the text as it should be: one or two plain sentences that stand alone, say what the function does and is for. A reader must not notice
that there was an older text: nothing about what the function does not do\""""

REVIEW = """You review evidence for the documentation of a disassembly of Mega Man Battle Network 6 (GBA). For each function you get the documented summary and
predictions that were derived from the summary alone and then tested on recorded calls of the original game. All that is listed as held was true on every call
where its condition was met. "Others" says how many of 24 other functions pass the whole set, and which. "Did" is what the recorded calls did.

{grammar}

Decide whether the evidence settles the meaning. Ask: which statements of the summary did a held prediction really test, so that it would have failed if the
statement were false? Would a function with a different purpose, that a reader would have to describe with another summary, pass the same set? Does "Did" show a
main effect that the summary leaves out, or something that contradicts it? What a statement says about purpose in game terms counts as tested when its
concrete trace was tested (the field, value, helper or table that makes it that purpose); a name of a character, menu or attack that nothing in the evidence
shows is not tested. The proper names in called functions and tables count as shown.

Reply with one JSON array and nothing else, one object per function, in order:
{{"function": "name",
 "covers": "yes|mostly|no",
 "untested": ["statements of the summary no held prediction tests, in the summary's words"],
 "contradicted": "what Did shows against the summary, or empty",
 "summary": "for mostly, always: the summary without the untested statements, in its own words, still one that says what the function does"}}
yes = every statement is tested and "untested" is empty. mostly = the main statement is tested and still says what the function is for when the untested side remarks are taken out.
A prediction shows no more than it says: "a helper was called at least once" does not test which sprite, sound or value; "not zero" does not test the value; a
branch listed under "Never tested" is untested. When Did shows a change or a call that is what the function is really for and the summary does not say it, answer no.
no = the main statement is untested or only partly tested, the set would pass for a different purpose, or something contradicts it. Be strict: no is the normal answer
for a vague summary. Keep it short, no text outside the JSON."""


def shown_entry(n: str, summary: str | None = None) -> str:
    e = entries()[n]
    s = summary or e.get("summary", "")
    return f"## {n}\nSummary: {s[:700]}" + (f"\nInterface: {e['interface'][:300]}" if e["interface"] else f"\nSignature: {e['sig']}" if e["sig"] else "")


# ── the model calls ───────────────────────────────────────────────────────────────────────────────────────

def load(p: Path) -> dict:
    return json.loads(p.read_text()) if p.exists() else {}


def save(claims: dict) -> None:
    with _lock:
        OUT.mkdir(parents=True, exist_ok=True)
        tmp = CLAIMS.with_suffix(".tmp")
        tmp.write_text(json.dumps(claims, indent=0))
        tmp.replace(CLAIMS)


def session() -> float:
    """Claude's 5-hour meter, percent used (100 when it cannot be read)."""
    r = subprocess.run([str(ROOT / "tools/claude_usage.sh")], capture_output=True, text=True, timeout=150)
    m = re.search(r"session (\d+)%", r.stdout)
    return float(m[1]) if m else 100.0


class Meter:
    """Stops the calls at STOP percent of the 5-hour window; looks at the meter every EVERY calls."""

    def __init__(self, stop: float, every: int = 12):
        self.stop, self.every, self.n, self.out, self.last = stop, every, 0, False, None

    def ok(self) -> bool:
        with _lock:
            if not self.out and self.n % self.every == 0:
                self.last = session()
                self.out = self.last >= self.stop
                print(f"{time.strftime('%H:%M')} meter {self.last:.0f}% (stop {self.stop:.0f}%)", flush=True)
            self.n += 1
            return not self.out


def rows_of(text: str) -> list[dict]:
    """The JSON array of a reply; when it is damaged, the objects of it that can be read."""
    i = text.find("[")
    try:
        got = json.loads(text[i:text.rfind("]") + 1])
        return [x for x in got if isinstance(x, dict)]
    except ValueError:
        out, dec = [], json.JSONDecoder()
        for m in re.finditer(r'\{\s*"function"', text):
            try:
                out.append(dec.raw_decode(text, m.start())[0])
            except ValueError:
                pass
        return out


def ask_all(kind: str, todo: list[str], prompt, take, a, system: str, note: str = "") -> None:
    """The functions in batches to the model; every reply is stored as it comes, so a stopped run goes on where it was."""
    import models
    meter, claims = Meter(a.stop), load(CLAIMS)
    batches = [todo[i:i + a.batch] for i in range(0, len(todo), a.batch)]
    print(f"{kind}: {len(todo)} functions in {len(batches)} calls", flush=True)

    def work(b: list[str]) -> None:
        if not meter.ok():
            return
        try:
            r = models.ask(a.model, system, (note + "\n\n" if note else "") + "\n\n".join(prompt(n, claims) for n in b), timeout=600)
        except Exception as x:   # noqa: BLE001
            print("failed:", str(x)[:150], flush=True)
            return
        got = {str(x.get("function")): x for x in rows_of(r.text)}
        with _lock:
            for n in b:
                if n in got:
                    take(n, got[n], claims)
            save(claims)
            with open(CLAIMS.with_suffix(".usage.jsonl"), "a") as f:
                f.write(json.dumps({"kind": kind, "n": len(b), "got": len(got), "at": time.strftime("%F %T"), **r.usage}) + "\n")

    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for b in batches[:1]:           # the first call alone writes the system prompt to the cache; the others read it
            work(b)
        list(ex.map(work, batches[1:]))


def predictions(x: dict, rnd: int) -> list[dict]:
    return [{"claim": p.get("claim"), "when": str(p.get("when") or "1"), "then": str(p["then"]), "round": rnd}
            for p in x.get("predictions") or [] if isinstance(p, dict) and p.get("then")][:11]


def candidates() -> list[str]:
    """Probable functions in scope with captured calls that returned."""
    import north_star as ns
    gone = ns.out_of_scope()
    return [n for n in usable() if entries()[n]["status"] == "probable" and n not in gone and calls_of.__wrapped__(n)]


def order(names: list[str]) -> list[str]:
    """Cheapest per confirmed function first (rates of the third pilot): four or more different calls, then a text that names
    values, fields and functions; vague words last. A function with one call cannot be confirmed and is left out."""
    def score(n: str) -> float:
        e = entries()[n]
        s = e["summary"]
        exact = len(re.findall(r"\b0x[0-9A-Fa-f]+|\b\d+\b|\b[a-z]\w*_\w+|\b[A-Z][a-z]+[A-Z]\w+", s))
        vague = len(re.findall(r"presumably|probably|likely|perhaps|some |various|appears|seems|unknown|helper", s))
        return min(exact, 6) - 2 * vague + (4 if calls[n] > 3 else 0)
    calls = {n: len(calls_of.__wrapped__(n)) for n in names}
    return sorted((n for n in names if calls[n] >= MIN_CALLS), key=score, reverse=True)


def cmd_ask(a) -> None:
    claims = load(CLAIMS)
    todo = a.names or candidates()
    if a.sample:
        todo = random.Random(a.seed).sample(todo, a.sample)
    elif not a.names:
        todo = order(todo)
    todo = [n for n in todo if n not in claims or a.again]
    todo = todo[:a.limit] if a.limit else todo
    if a.dry:
        print(system_ask()); print(shown_entry(todo[0]))
        return

    def take(n, x, claims):
        claims[n] = {"summary": entries()[n]["summary"], "statements": [str(s) for s in x.get("statements") or []], "predictions": predictions(x, 1), "group": a.group}
    ask_all("ask", todo, lambda n, _: shown_entry(n), take, a, system_ask())


def result_line(k: int, r: dict, half: str = "") -> str:
    v = verdict(r)
    if v == "error":
        return f"{k}. [{r['claim']}] when {r['when']} then {r['then']}: not understood: {r['error']}"
    n, ok = r[half] if half else (r["A"][0] + r["B"][0], r["A"][1] + r["B"][1])
    return f"{k}. [{r['claim']}] when {r['when']} then {r['then']}: true on {ok} of {n} calls" + (f" ({' | '.join(r['miss'])})" if r["miss"] and half == "A" else "")


def cmd_revise(a) -> None:
    claims = load(CLAIMS)
    todo = [n for n, c in claims.items() if c.get("outcome") in ("refuted", "vacuous", "nothing") and c.get("round", 1) == 1 and c["test"]["calls"] > 1 and (not a.names or n in a.names)]

    def prompt(n, claims):
        c = claims[n]
        rs = c["test"]["predictions"]
        extra = f"\nThe set also passes for {sum(map(len, c['test']['pass'].values()))} of 24 other functions: it says too little." if c["outcome"] == "vacuous" else ""
        return (shown_entry(n) + "\nStatements: " + "; ".join(f"[{i}] {s}" for i, s in enumerate(c["statements"])) + "\nOn half A:\n"
                + "\n".join(result_line(k, r, "A") for k, r in enumerate(rs)) + extra + f"\nWhat those calls did: {effects_text(n, 'A')}")

    def take(n, x, claims):
        c = claims[n]
        new = str(x.get("summary") or "").strip() if x.get("fault") == "summary" else ""
        claims[n] = {**c, "first": {k: c.get(k) for k in ("predictions", "statements", "outcome", "test")}, "round": 2, "fault": x.get("fault"),
                     "new_summary": new, "statements": [str(s) for s in x.get("statements") or []] or c["statements"], "predictions": predictions(x, 2)}
        claims[n].pop("test"), claims[n].pop("outcome")
    ask_all("revise", todo[:a.limit or None], prompt, take, a, system_ask(), REVISE.strip())


def cmd_extra(a) -> None:
    """More predictions for the statements the reviewer found untested; blind to every result, so they count like the first ones."""
    claims = load(CLAIMS)
    todo = [n for n, c in claims.items() if c.get("outcome") == "held" and c.get("review") and "extra" not in c and c["test"]["calls"] >= MIN_CALLS
            and c["review"].get("untested") and (not c.get("third") or c["review"].get("covers") == "no")]     # third round: only where the main point is open

    def prompt(n, claims):
        c = claims[n]
        return (shown_entry(n, c.get("new_summary")) + "\nHeld already:\n" + "\n".join(f"when {r['when']} then {r['then']}" for r in c["test"]["predictions"] if verdict(r) == "held")
                + "\nStatements to test: " + "; ".join(f"[{i}] {s}" for i, s in enumerate(c["review"]["untested"])))

    def take(n, x, claims):
        c = claims[n]
        new = [{**p, "claim": None, "for": c["review"]["untested"][p["claim"]] if isinstance(p["claim"], int) and p["claim"] < len(c["review"]["untested"]) else ""}
               for p in predictions(x, c.get("round", 1))]
        c["extra"] = {"n": len(new), "review": c["review"]}
        if new:
            c["predictions"] = c["predictions"] + new
            for k in ("test", "outcome", "review"):
                c.pop(k)
    ask_all("extra", todo[:a.limit or None], prompt, take, a, system_ask(), EXTRA.strip())


THIRD_WHY = ("refuted", "vacuous", "meaning not covered", "contradicted", "text wrong against the assembly", "a step byte read as an element",
             "corrected text speaks of the old one", "no purpose left in the text")


def cmd_third(a) -> None:
    """What the first two rounds left, once: a corrected text and new predictions, written with the assembly and half A in view; half B alone counts, and
    the reader and the comparison follow as for the others. With --again the fourth round: what the third left, the same way on another split of the calls."""
    claims, rnd = load(CLAIMS), 3 if a.again else 2
    todo = [n for n, c in claims.items() if ("third" in c and "fourth" not in c if a.again else "third" not in c) and c.get("test", {}).get("calls", 0) >= 2 * MIN_CALLS and decide(n, c)[1] in THIRD_WHY
            and (not a.names or n in a.names) and assembly(n)]
    random.Random(12).shuffle(todo)

    def prompt(n, claims):
        c = claims[n]
        rv = c.get("review") or {}
        found = [("Not tested yet", "; ".join(map(str, rv.get("untested") or []))), ("The calls contradict", str(rv.get("contradicted") or "")),
                 ("The assembly contradicts", "; ".join(c.get("wrong") or [])), ("Judged", decide(n, c)[1])]
        rs = run(n, [{**p, "round": 3} for p in c["predictions"]]) if a.again else c["test"]["predictions"]
        return (shown_entry(n, c.get("new_summary")) + "\nOn half A:\n" + "\n".join(result_line(k, r, "A") for k, r in enumerate(rs))
                + "".join(f"\n{k}: {v}" for k, v in found if v) + f"\nWhat those calls did: {effects_text(n, 'A', rnd)}\nAssembly:\n{assembly(n, 3500)}")

    def take(n, x, claims):
        c = claims[n]
        claims[n] = {**c, ("before_fourth" if a.again else "second"): {k: c.get(k) for k in ("predictions", "statements", "outcome", "test", "review", "new_summary", "wrong", "fault")}, "third": True,
                     "round": rnd, "fault": "summary", "new_summary": str(x.get("summary") or "").strip(), "predictions": predictions(x, rnd),
                     "statements": [str(s) for s in x.get("statements") or []] or c["statements"]}
        if a.again:
            claims[n]["fourth"] = True
        for k in ("test", "outcome", "review", "wrong", "wrong_remarks", "extra"):
            claims[n].pop(k, None)
    ask_all("fourth" if a.again else "third", todo[:a.limit or None], prompt, take, a, system_ask(), THIRD.strip())


def cmd_review(a) -> None:
    claims = load(CLAIMS)
    todo = [n for n, c in claims.items() if c.get("outcome") == "held" and ("review" not in c or a.again) and (not a.names or n in a.names)]

    def prompt(n, claims):
        c = claims[n]
        t = c["test"]
        ps = [o for v in t["pass"].values() for o in v]
        return (f"## {n}\nSummary: {c.get('new_summary') or c['summary'][:900]}\nHeld:\n"
                + "\n".join(result_line(k, r, "B" if r["round"] >= 2 else "") + ("" if telling(r) else " (weak: most other functions pass it too)")
                            for k, r in enumerate(t["predictions"]) if verdict(r) == "held")
                + "".join(f"\nNever tested: when {r['when']} then {r['then']}" for r in t["predictions"] if verdict(r) in ("unseen", "error"))
                + f"\nOthers: {len(ps)} pass" + (f": {', '.join(ps[:4])}" if ps else "") + f"\nDid: {effects_text(n)}")

    def take(n, x, claims):
        claims[n]["review"] = {k: x.get(k) for k in ("covers", "untested", "contradicted", "summary")}
    ask_all("review", todo[:a.limit or None], prompt, take, a, REVIEW.format(grammar=GRAMMAR))


COMPARE = """You compare documentation with the assembly of a function of Mega Man Battle Network 6 (GBA, Thumb; the disassembly's own names; a
call may enter another function that finishes the work, and a function may have been renamed since the text was written). The text was judged on recorded calls,
so it can hold a wrong value, register, size, order or condition, or a statement that is only true of the recorded calls. Check every statement of the text and
every remark against the code. Something the text leaves out is no error, unless the statement is false without it. What lies inside a called function that is
not shown is no error either.
Reply with one JSON array and nothing else, one object per function, in order:
{"function": "name", "wrong": ["each statement of the text the assembly contradicts, and what it shows instead, short"], "remarks": [numbers of the remarks the
assembly contradicts]}   (both [] when all is right)"""


@functools.lru_cache(None)
def _sources() -> dict[str, tuple[Path, int]]:
    out = {}
    for p in sorted((ROOT / "bn6f").glob("asm/*.s")) + sorted((ROOT / "bn6f/data").rglob("*.s")):
        for i, line in enumerate(p.read_text(errors="replace").splitlines()):
            m = re.match(r"([A-Za-z_]\w*):", line)
            if m:
                out.setdefault(m[1], (p, i))
    return out


@functools.lru_cache(64)
def _lines(p: Path) -> list[str]:
    return p.read_text(errors="replace").splitlines()


def assembly(name: str, most: int = 7000) -> str:
    """The function in bn6f's sources without comments, up to the next function."""
    at = _sources().get(name)
    out = []
    for line in _lines(at[0])[at[1]:] if at else []:
        if out and re.search(r"func_end|func_start|thumb_local_start", line):
            break
        line = re.sub(r"//.*|/\*.*?\*/", "", line).strip()
        if line:
            out.append(line)
    return "\n".join(out)[:most]


def remarks(c: dict) -> list[str]:
    """What the reviewer took out of the text because no prediction tested it."""
    return [str(x) for x in (c.get("review") or {}).get("untested") or []]


def cmd_compare(a) -> None:
    """The texts of functions about to be confirmed against the assembly: the one step that sees code. It can only refuse."""
    claims = load(CLAIMS)
    todo = [n for n, c in claims.items() if decide(n, c)[1] == "text not compared"]

    def prompt(n, claims):
        c = claims[n]
        return (f"## {n}\nText: {text_of(c)}\n" + ("Remarks: " + "; ".join(f"[{i}] {x}" for i, x in enumerate(remarks(c))) + "\n" if remarks(c) else "") + assembly(n))

    def take(n, x, claims):
        claims[n]["wrong"] = [str(w) for w in x.get("wrong") or []]
        claims[n]["wrong_remarks"] = [i for i in x.get("remarks") or [] if isinstance(i, int)]
    ask_all("compare", todo[:a.limit or None], prompt, take, a, COMPARE)


# ── the verdict ───────────────────────────────────────────────────────────────────────────────────────────

MIN_CALLS = 2           # different recorded calls; one call shows values, not a rule (a corrected set needs them on half B: 4 in all)
ABOUT_THE_OLD_TEXT = re.compile(r"\b(does not|doesn't|do not|did not|not by itself|no longer|rather than|instead of|never)\b")

# AIAttackVars.HitElement is the offset of the step to run and AttackElement says that the step has begun: no elements, whatever their names say
STEP_AS_ELEMENT = re.compile(r"(?<!primary )\b(hit |attack )?element (type )?(to )?(0x)?\d", re.I)
NO_PURPOSE = re.compile(r"(Sets|Stores|Writes|Clears) (the |a )?(\d+ .{0,12})?(in the |to the )?(byte|word|halfword)s? at ")


def text_of(c: dict) -> str:
    """The summary a confirmed function gets."""
    rv = c.get("review") or {}
    return " ".join(str(rv["summary"] if rv.get("covers") == "mostly" and rv.get("summary") else c.get("new_summary") or c["summary"]).split())


def decide(n: str, c: dict) -> tuple[str, str]:
    """(confirmed | probable, why)"""
    o = c.get("outcome")
    if o != "held":
        return "probable", str(o)
    if c["test"]["calls"] < MIN_CALLS * min(c.get("round", 1), 2):
        return "probable", "one call"
    if c.get("new_summary") and len(ABOUT_THE_OLD_TEXT.findall(c["new_summary"])) > len(ABOUT_THE_OLD_TEXT.findall(c["summary"])):
        return "probable", "corrected text speaks of the old one"
    rv = c.get("review")
    if not rv:
        return "probable", "not reviewed"
    if not str(rv.get("contradicted") or "").strip() and (rv.get("covers") == "yes" or rv.get("covers") == "mostly" and len(str(rv.get("summary") or "")) > 25):
        if rv["covers"] == "yes" and rv.get("untested"):
            return "probable", "untested remarks still in the text"
        text = re.sub(r"^Proposed name: \w+\. ", "", text_of(c))
        if STEP_AS_ELEMENT.search(text) and any("AIAttackVars" in p["then"] for p in c.get("predictions") or []):
            return "probable", "a step byte read as an element"
        if rv["covers"] == "mostly" and NO_PURPOSE.match(text):
            return "probable", "no purpose left in the text"
        if c.get("wrong"):
            return "probable", "text wrong against the assembly"
        if "wrong_remarks" not in c:
            return "probable", "text not compared"
        return "confirmed", "covered" if rv["covers"] == "yes" else "covered, side remarks taken out"
    return "probable", "contradicted" if str(rv.get("contradicted") or "").strip() else "meaning not covered"


def tokens(kind: str = "") -> dict:
    out: collections.Counter = collections.Counter()
    p = CLAIMS.with_suffix(".usage.jsonl")
    for x in map(json.loads, p.read_text().splitlines()) if p.exists() else ():
        if not kind or x["kind"] == kind:
            for k in ("input", "cache_write", "cache_read", "output"):
                out[k] += x[k]
            out["n"] += x["n"]
            out["calls"] += 1
    out["paid"] = out["input"] + out["cache_write"] + out["output"]
    return dict(out)


def cmd_report(a) -> None:
    claims = load(CLAIMS)
    got = {n: decide(n, c) for n, c in claims.items()}
    k = collections.Counter(got.values())
    print(len(claims), "functions asked;", ", ".join(f"{v} {s} ({w})" for (s, w), v in k.most_common()))
    print("first round:", dict(collections.Counter((c.get("first") or c).get("outcome") for c in claims.values())),
          "| fault of what was revised:", dict(collections.Counter(c.get("fault") for c in claims.values() if c.get("round") == 2)))
    conf = sum(s == "confirmed" for s, _ in got.values())
    for x in ("ask", "revise", "third", "extra", "review", "compare", ""):
        t = tokens(x)
        print(f"  {x or 'all'}: {t}")
    print(f"confirmed {conf}, {tokens().get('paid', 0) / max(conf, 1):,.0f} tokens each (cache reads not counted)")


def show(n: str, summary: str, res: dict) -> None:
    print(f"{n}: {summary}")
    for k, r in enumerate(res["predictions"]):
        v = verdict(r)
        print(" ", v.upper().ljust(6), result_line(k, r, "B" if r["round"] >= 2 else ""), "" if v != "held" else f"[{r['others'][1]} of {r['others'][0]} other functions pass it]")
    print(f"  {res['calls']} different calls from {res['sources']} routes and scenarios; the whole set passes on {sum(map(len, res['pass'].values()))} of {sum(res['tried'].values())} other functions")


def cmd_check(a) -> None:
    """The predictions of the entry (evidence item with `predictions`), or of the store when the entry has none."""
    import yaml
    for n in a.names:
        e = yaml.safe_load((DB / f"{n}.yaml").read_text())
        ps = [p for x in e["evidence"] for p in x.get("predictions") or []]
        c = {"predictions": ps} if ps else load(CLAIMS)[n]
        spec = next((x["calls"] for x in e["evidence"] if x.get("calls") and x.get("predictions")), "")
        if spec and not captured(n):
            fetch(n, spec)
        want = [n] + [o for v in controls(n).values() for o in v] if usable() else [n]
        miss = [o for o in want if not (EFFECTS / f"{o}.json.gz").exists() and captured(o)]
        if miss:
            make_effects(miss)
            usable.cache_clear()
        show(n, e["summary"], test(n, c))


def _recheck(x):
    """The result of an entry's own predictions, and of its set in the store, on the calls recorded now: [(prediction, calls, held)] that fail."""
    n, ps, c = x
    bad = {}
    for claim in ({"predictions": ps}, c):
        if claim and claim["predictions"]:
            for r in test(n, claim)["predictions"]:
                if "error" in r:
                    bad[r["when"], r["then"]] = r["error"]
                elif (calls := r["A"][0] + r["B"][0]) > (held := r["A"][1] + r["B"][1]):
                    bad[r["when"], r["then"]] = f"held on {held} of {calls} calls"
    return n, bad


def cmd_recheck(a) -> None:
    """Every confirmed function once more on the calls recorded now (after `record` and `effects --again`): one that a call contradicts is lowered to
    probable, with the call's prediction as an open question. `--dry` only lists them. No model."""
    import yaml
    today, claims, todo = datetime.date.today().isoformat(), load(CLAIMS), []
    known = set(usable())
    for p in sorted(DB.glob("*.yaml")):
        text = p.read_text()
        if "status: confirmed" in text and "predictions:" in text and p.stem in known and (not a.names or p.stem in a.names):
            e = yaml.load(text, Loader=yaml.CSafeLoader)
            if e["status"] == "confirmed" and (ps := [q for x in e["evidence"] for q in x.get("predictions") or []]):
                todo.append((p.stem, ps, claims.get(p.stem)))
    _tfidf(), symbols(), structs(), singles()
    with cf.ProcessPoolExecutor(a.jobs) as ex:
        found = [(n, bad) for n, bad in ex.map(_recheck, todo, chunksize=8) if bad]
    for n, bad in found:
        why = "; ".join(f"when {w}: {t} ({r})" for (w, t), r in bad.items())
        print(n, why[:200])
        if a.dry or all("held on" not in r for r in bad.values()):      # a label renamed since: repair the prediction by hand
            continue
        e = yaml.safe_load((DB / f"{n}.yaml").read_text())
        e["status"] = "probable"
        e["open_questions"] = [*(e.get("open_questions") or []), f"Calls recorded by {today} contradict a prediction (tools/func_claims.py recheck): {why}"]
        e.setdefault("changes", []).append({"date": today, "what": "confirmed -> probable: recorded calls contradict a prediction", "tool": "tools/func_claims.py recheck"})
        (DB / f"{n}.yaml").write_text(yaml.safe_dump(e, sort_keys=False, allow_unicode=True, width=110))
    print(f"{len(todo)} confirmed functions tested, {len(found)} contradicted or with an unknown name")


def where_from(cs) -> str:
    """The recorded calls of a function, short: "story2 12 408; menus3 7" (route, then which calls of the function in it)."""
    by = collections.defaultdict(list)
    for c in cs:
        m = re.fullmatch(r"snap_(.+)_(\d+)\.bin(\.gz)?", Path(c.j["path"]).name)
        if m:
            by[m[1]].append(int(m[2]))
    return "; ".join(f"{r} {' '.join(map(str, sorted(v)))}" for r, v in sorted(by.items()))


def fetch(name: str, text: str) -> None:
    """Record the calls an entry names again (their routes are replayed, some minutes each)."""
    build_sampler()
    for part in text.split("; "):
        r, *ns_ = part.split()
        d = OUT / "part" / f"{r}-{name}"
        d.mkdir(parents=True, exist_ok=True)
        (d / "list").write_text("".join(f"{entries()[name]['addr']:x} {n}\n" for n in sorted(map(int, ns_))))
        print("replaying", r, flush=True)
        replay(r, "--cs-take", str(d / "list"), str(d))
        keep_calls(r, d)


def by_hand() -> dict[str, str]:
    """Functions a reading by hand kept at probable: name -> why."""
    p = ROOT / "symbols/func-claims-by-hand.tsv"
    return dict(x.split("\t")[:2] for x in p.read_text().splitlines() if "\t" in x) if p.exists() else {}


def retire(e: dict) -> None:
    """An entry that was lowered gets a new proof: the sets from before stay in the evidence as `refuted_predictions`, which recheck does not run."""
    lowered = [x for x in e.get("open_questions") or [] if "contradict a prediction" in str(x)]
    if lowered:
        e["open_questions"] = [x for x in e["open_questions"] if x not in lowered]
        e["evidence"] = [{("refuted_predictions" if k == "predictions" else k): v for k, v in x.items()} for x in e["evidence"]]


def cmd_promote(a) -> None:
    """The confirmed functions into symbols/db; a summary the calls contradicted gets an open question with the corrected text."""
    import yaml
    today, claims, done = datetime.date.today().isoformat(), load(CLAIMS), collections.Counter()
    current = {n: e["name"] for e in entries().values() for n in [*e["prev"], e["name"]]}      # renamed since the question
    for old, c in claims.items():
        n = current.get(old)
        if not n or old in by_hand():
            done["gone or kept back by hand"] += 1
            continue
        verdict_, why = decide(old, c)
        path = DB / f"{n}.yaml"
        if not path.exists():
            done["gone or kept back by hand"] += 1
            continue
        flaw = why == "text wrong against the assembly" and not c.get("new_summary")
        fixed = "wrong" in c and not c["wrong"] and c.get("fault") == "summary" and c.get("outcome") == "held" and c.get("new_summary")
        if verdict_ != "confirmed" and not fixed and not flaw:
            continue
        e = yaml.safe_load(path.read_text())
        if e["status"] != "probable" or " ".join(e["summary"].split()) != c["summary"]:
            done["entry changed since, left"] += 1
            continue
        if old != n and any("contradict a prediction" in str(x) for x in e.get("open_questions") or []):      # lowered; this proof is from before the rename
            done["lowered since, ask again"] += 1
            continue
        res = c["test"]
        if flaw:
            q = f"The assembly does not fit this summary (a model read both, tools/func_claims.py, {today}): " + "; ".join(c["wrong"])
            e["open_questions"] = [x for x in e.get("open_questions") or [] if "tools/func_claims.py" not in str(x)] + [q]
            done["probable, flaw noted"] += 1
        elif verdict_ != "confirmed":
            q = f"Recorded calls did not fit this summary (tools/func_claims.py, {today}). A text that fits them, its predictions held on calls it was not made from: {c['new_summary']}"
            e["open_questions"] = [x for x in e.get("open_questions") or [] if "tools/func_claims.py" not in str(x)] + [q]
            done["probable, better text noted"] += 1
        else:
            new = text_of(c)
            m = re.match(r"Proposed name: \w+\. ", c["summary"])
            if m and not new.startswith("Proposed name:"):
                new = m[0] + new
            left = [x for i, x in enumerate(remarks(c)) if i not in c["wrong_remarks"]]
            false = [x for i, x in enumerate(remarks(c)) if i in c["wrong_remarks"]]
            if c.get("new_summary"):
                e["details"] = (str(e.get("details") or "").rstrip() + f"\n\nThe summary before the check on recorded calls ({today}): {c['summary']}\n").lstrip()
            if left:
                e["details"] = (str(e.get("details") or "").rstrip() + f"\n\nRead from the code, not shown by the recorded calls tested on {today}: " + "; ".join(left) + ".\n").lstrip()
            retire(e)
            held = [r for r in res["predictions"] if verdict(r) == "held"]
            others = f"{sum(map(len, res['pass'].values()))} of {sum(res['tried'].values())}"
            how = ("A model wrote predictions from the name, the summary and the interface alone (no code, no values)"
                   + (", saw where they failed on half of the calls, corrected the " + str(c.get("fault")) + ", and the new set counts on the other half only" if c.get("round") == 2 and not c.get("third") else "")
                   + (", which failed or did not test the main point; with the assembly and half of the calls in view the model corrected the text and wrote a new set, "
                      "which counts on the other half only" + (" (its second set of this kind, on another split of the calls)" if c.get("fourth") else "") if c.get("third") else "")
                   + ". They were run on recorded calls of the original game; a second reader checked that they cover the summary, a third compared the summary with the assembly.")
            e["evidence"] = e["evidence"] + [{"method": "runtime", "date": today, "detail": how, "reproduce": f"python3 tools/func_claims.py check {n}",
                "result": f"{len(held)} predictions held on every call that met their condition ({res['calls']} different calls from {res['sources']} routes or scenarios); "
                          f"the set passes for {others} other functions",
                "calls": res.get("from") or where_from(calls_of(n)),
                "predictions": [{"when": r["when"], "then": r["then"], "round": r["round"]} for r in held]}]
            was = "" if new == c["summary"] else f"; summary was: {c['summary']}"
            was += "; taken out as wrong against the assembly: " + "; ".join(false) if false else ""
            e["status"], e["summary"] = "confirmed", new
            e["changes"] = (e.get("changes") or []) + [{"date": today, "what": "status probable -> confirmed: predictions from the summary held on recorded calls of the original" + was,
                                                        "where": "recomp", "tool": "tools/func_claims.py promote"}]
            done["probable -> confirmed" + (", new text" if was else "")] += 1
        if not a.dry:
            if "details" in e:                                      # new ones go before the evidence, the other keys stay where they are
                at = [k for k in e if k != "details"]
                at.insert(at.index("evidence"), "details")
                e = {k: e[k] for k in at}
            path.write_text(yaml.safe_dump(e, sort_keys=False, width=100, allow_unicode=True))
    print(dict(done))


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    s = p.add_subparsers(dest="cmd", required=True)
    for name, fn in (("record", cmd_record), ("effects", cmd_effects), ("ask", cmd_ask), ("test", cmd_test), ("revise", cmd_revise), ("extra", cmd_extra), ("third", cmd_third), ("review", cmd_review), ("compare", cmd_compare), ("report", cmd_report),
                     ("check", cmd_check), ("recheck", cmd_recheck), ("promote", cmd_promote)):
        q = s.add_parser(name)
        q.set_defaults(fn=fn)
        q.add_argument("names", nargs="*")
        q.add_argument("-j", "--jobs", type=int, default=8 if name in ("record", "effects", "test", "recheck") else 4)
        q.add_argument("--again", action="store_true")
        if name in ("ask", "revise", "extra", "third", "review", "compare"):
            q.add_argument("--batch", type=int, default=8)
            q.add_argument("--limit", type=int, default=0)
            q.add_argument("--model", default="sonnet")
            q.add_argument("--stop", type=float, default=60, help="percent of the 5-hour window at which no call starts any more")
        if name in ("promote", "recheck"):
            q.add_argument("--dry", action="store_true")
        if name == "ask":
            q.add_argument("--sample", type=int, default=0)
            q.add_argument("--seed", type=int, default=1)
            q.add_argument("--group", default="")
            q.add_argument("--dry", action="store_true")
    a = p.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()
