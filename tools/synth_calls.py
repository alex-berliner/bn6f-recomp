#!/usr/bin/env python3
"""Synthetic calls for functions no route runs, so that the function test (tools/convert/farm.py) can check them.

  tools/synth_calls.py plan OUT.json [--names FILE]    per target: its blocks and where its entry states come from
  tools/synth_calls.py run PLAN.json --snaps DIR --out DIR [-j J] [--names FILE] [--rounds K]
  tools/synth_calls.py report DIR                      usable calls and block coverage (DIR/results.jsonl)
  tools/synth_calls.py check DIR [-j J]                the lifted C against the original on the kept calls (the CPU
                                                       oracle, tools/verify/oracle.py): DIR/check.json
  tools/synth_calls.py entries DIR --snaps SNAPS [--names FILE] [-j J]   the other entry points of a unit: states of
                                                       calls that run into the label, taken at the label
  tools/synth_calls.py install DIR [NAME...]           copy the kept calls to build-snapshots/NAME/snap_synth_N.bin
  tools/synth_calls.py fill [DIR] [--names FILE] [-j J]   what a function's own calls (captured or synthetic) leave
                                                       untested: DIR/calls/NAME/snap_fill_N.bin, DIR build-snapshots-fill

A never-run function gets entry states made from real ones; the original game's code then runs it in the emulator
(mgba_run --call-snaps --call-trace), which says whether the call is one the game could make:
  sibling   the captured calls of other functions in the same ROM pointer table: the dispatcher hands every entry of
            its table the same registers, so only the PC changes
  caller    a captured call of a function that calls the target: same memory and object registers, PC at the target
  nested    the state in which another synthetic call entered the target (mgba_run --call-capture): the arguments
            are the ones its real caller computes
  neighbour a captured call of the nearest functions of the same source file that take the same registers; only when
            there is no other seed (`run --neighbours`): the weakest guess, marked in the results
Then a small fuzzer changes what the function itself loads (and its scalar input registers) to constants from its own
code, to reach the blocks the seeds do not. A call counts only when the original returns to its caller, makes no
misaligned access, no open-bus load and no store outside RAM and video memory, and no input register points into the free
stack. Per function the calls that reach every block reached are kept, up to KEEP.

`fill` starts from a function's own calls and keeps only states that add something: a block or an outcome of a branch none of them reaches, or a
second value for a word the function loads that was the same in every one of them. Without the second, C that reads the
wrong field passes when both fields hold the same value (sub_8092F76, sub_8083C6C: batch 417, 2026-12-22). The registers
the original does not read hold garbage in all of them (scramble()). They stay in a folder of their own; the function
test (tools/convert/farm.py) runs them after the captured calls, and filled() makes them for a function that has none yet.

Synthetic calls are named snap_synth_*.bin: a pass on them says that the C does what the original does on states made
from real ones, not that the game ever makes that call. No model.
"""
from __future__ import annotations

import argparse
import concurrent.futures as futures
import functools
import glob
import json
import os
import random
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
import time
from collections import Counter, defaultdict
from collections.abc import Callable, Iterator
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import call_paths  # noqa: E402
import dead_branches  # noqa: E402
import gamepaths  # noqa: E402

KEEP = 12
FILL_KEEP = 10             # `fill`: states kept beside the captured calls,
FILL_ROUNDS = 24
FILL_PATHS = 4             # of them for a path that is new only as a whole (another round of a loop, two branches together)
FILL_PATIENCE = 40         # rounds without a gain before a branch outcome that no call takes is given up
STEER_ROUNDS = 60          # steer(): rounds of followed calls,
STEER_PATHS = 5            # calls followed per round,
STEER_BACK = 40            # branches before a goal that are turned when the goal itself depends on nothing,
STEER_SECONDS = 60         # for one function,
STEER_TURNS = 6            # calls from which the same branch is turned,
STEER_END = 6              # and before the end of the call,
STEER_LONG = 4             # solved states tried again with SLOW_STEPS,
STEER_BATCH = 90           # and states run per round
SWEEP = 1200               # states sweep() makes for one branch and one call
SWEEP_BATCH = 120
SLOW_STEPS = 6000000       # for a function that unpacks graphics
SEEDS = 24                 # entry states a function starts from
BATCH = 24                 # fuzz inputs per round
MAGIC = 0x53364E42
RETURN_TO = 0x080000C0     # the ROM header: never executed by the game (as tools/verify/oracle.py)
FREE_STACK = 0x03007500
REGIONS = ((0x02000000, 0x40000), (0x03000000, 0x8000), (0x04000000, 0x400), (0x05000000, 0x400),
           (0x06000000, 0x18000), (0x07000000, 0x400), (0x0E000000, 0x8000))
NEIGHBOURS = os.environ.get("SYNTH_NEIGHBOURS") == "1"      # run --neighbours sets it for the workers
GENERIC = (0, 1, 2, 3, 4, 8, 0xFF, 0x80, 0x100, 0xFFFF, 0x10000)
MAX_STEPS = 200000
SNAPSHOTS = ROOT / "build-snapshots"
FILL = ROOT / "build-snapshots-fill"

UNIT = re.compile(r"^Next (\w+)\(void\) \{\s*$")
SHARED = re.compile(r"^static Next (?:L_)?U_([0-9A-F]{8})\(u32 \w+\) \{\s*$")          # the body of a unit with several entries
ENTRY = re.compile(r"^Next (\w+)\(void\) \{ return (?:L_)?U_([0-9A-F]{8})\((0x[0-9A-Fa-f]+)\); \}")
INSN = re.compile(r"^\s*/\* ([0-9A-F]{8}): (.*?) \*/\s*$")
LABEL = re.compile(r"^L_([0-9A-F]{8}):;")
COND = re.compile(r"^b(eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)\b")
CALL = re.compile(r"^bl\s+(\w+)")
JUMP = re.compile(r"^b(?!l\s|x\s)\w*\s+(\w+)")
CONST = re.compile(r"\b(0x[0-9A-Fa-f]+|\d+)\b")


# ── the plan (static) ─────────────────────────────────────────────────────────────────────────────────────

def lifted_bodies() -> dict[str, dict]:
    """NAME -> {insns, blocks (leader addresses), dict (constants compared with or assigned), calls}."""
    out = {}
    for path in sorted(glob.glob(str(ROOT / "cport/src/lifted/*.c"))):
        cur, name, after = None, "", False
        for line in open(path):
            if cur is None:
                if (m := ENTRY.match(line)) and int(m[2], 16) == int(m[3], 16) and m[2] in out:
                    out[m[1].removeprefix("L_")] = out.pop(m[2])     # the unit goes by its first entry
                    continue
                if m := UNIT.match(line) or SHARED.match(line):
                    name = m[1].removeprefix("L_")
                    cur, after = {"insns": [], "leaders": set(), "dict": set(), "calls": [], "jumps": [], "conds": []}, True
                continue
            if line.rstrip("\n") == "}":
                addrs = {a for a in cur["insns"]}
                if addrs and name not in out:
                    out[name] = {"insns": sorted(addrs), "blocks": sorted(cur["leaders"] & addrs),
                                 "dict": sorted(cur["dict"]), "calls": cur["calls"], "jumps": cur["jumps"], "conds": cur["conds"]}
                cur = None
                continue
            if m := LABEL.match(line):
                cur["leaders"].add(int(m[1], 16))
            elif m := INSN.match(line):
                a = int(m[1], 16)
                cur["insns"].append(a)
                if after:
                    cur["leaders"].add(a)
                    after = False
                after = bool(COND.match(m[2]))
                if after:
                    cur["conds"].append(a)
                if c := CALL.match(m[2]):
                    cur["calls"].append(c[1])
                if c := JUMP.match(m[2]):
                    cur["jumps"].append(c[1])
                if re.match(r"(cmp|mov|tst|sub|add|bic|orr|and|ldr r\d+, \w+ // =)", m[2]):
                    for v in CONST.findall(m[2].split(",", 1)[-1]):
                        v = int(v, 0) & 0xFFFFFFFF
                        cur["dict"] |= {v, v + 1 & 0xFFFFFFFF, max(v - 1, 0)}
    return out


def pointer_runs(starts: dict[int, str]) -> list[list[str]]:
    """The ROM's runs of two or more consecutive words that are THUMB addresses of units (jump tables)."""
    rom = open(gamepaths.ORIG_ROM, "rb").read()
    words = struct.unpack(f"<{len(rom) // 4}I", rom[:len(rom) // 4 * 4])
    runs, cur = [], []
    for w in words:
        n = starts.get(w - 1) if w & 1 else None
        if n:
            cur.append(n)
            continue
        if len(cur) > 1:
            runs.append(cur)
        cur = []
    return runs


def plan(out: str, names: list[str] | None) -> None:
    import funcindex
    import scheduler
    import north_star
    import claude_convert as cc
    units = funcindex.lifted_units(funcindex.LIFTED_DIR)
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    skip = north_star.dead_code() | north_star.out_of_scope()
    executed = scheduler.executed()
    store = Path(os.environ.get("SYNTH_STORE", ROOT / "build-snapshots"))
    have = set(os.listdir(store)) - cc.synthetic()          # captured calls only
    # a function the routes run counts too when no call of it could be captured (an interrupt lands in every one: the
    # link functions; or it is only ever entered in the middle)
    targets = [n for n in units if n not in readable and n not in skip and (n not in executed or n not in have)]
    bodies = lifted_bodies()
    starts = {u.lo: n for n, u in units.items()}
    tables: dict[str, list[list[str]]] = defaultdict(list)
    for run in pointer_runs(starts):
        for n in set(run):
            tables[n].append(run)
    callers: dict[str, list[str]] = defaultdict(list)
    for n, b in bodies.items():
        for c in b["calls"]:
            if n not in callers[c]:
                callers[c].append(n)
    by_source: dict[str, list[str]] = defaultdict(list)
    for n in sorted(units, key=lambda n: units[n].lo):
        if n in have:
            by_source[(units[n].asm or "?").split(":")[0]].append(n)

    everywhere = [n for ns in by_source.values() for n in ns]

    def neighbours(t: str) -> list[str]:
        saved = {"r4", "r5", "r6", "r7", "r8", "r9"}
        need = saved & set(units[t].contract.inputs)
        near_by = sorted(by_source[(units[t].asm or "?").split(":")[0]], key=lambda n: abs(units[n].lo - units[t].lo))
        fits = [n for n in near_by if need <= set(units[n].contract.inputs)][:8]
        # none in the file keeps the same registers, or nothing in it was ever captured: the closest code that was
        return fits or near_by[:4] + [n for n in sorted(everywhere, key=lambda n: abs(units[n].lo - units[t].lo))[:8] if n not in near_by[:4]]

    want = set(names) if names else None
    live = set(targets)
    result = {}
    for t in targets:
        b = bodies.get(t)
        if not b or (want and t not in want):
            continue
        sib: list[str] = []
        near: list[str] = []                 # never-run entries of the same table: seeds once they have calls
        for run in tables.get(t, []):
            at = run.index(t)
            for n in sorted(set(run), key=lambda x: abs(run.index(x) - at)):
                if n in have and n != t and n not in sib:
                    sib.append(n)
                elif n != t and n in live and n not in near:
                    near.append(n)
        call = [c for c in callers.get(t, []) if c in have]
        u = units[t]
        result[t] = {"addr": u.lo, "hi": u.hi, "inputs": [r for r in u.contract.inputs if re.fullmatch(r"r\d+", r)],
                     "blocks": b["blocks"], "dict": b["dict"][:400], "sibling": sib[:8], "caller": call[:6],
                     "near": near[:12], "neighbour": neighbours(t), "callers": [c for c in callers.get(t, []) if c in live][:12], "extra": bool(cc.extra_entries(t))}
    json.dump({"targets": result, "executed": sorted(executed)}, open(out, "w"))
    kinds = Counter("sibling" if r["sibling"] else "caller" if r["caller"] else "nested only" for r in result.values())
    print(f"{len(result)} targets of {len(targets)} never-run units; first seeds: {dict(kinds)}")


# ── running states on the original ────────────────────────────────────────────────────────────────────────

def load(path: str) -> tuple[list[int], bytearray]:
    data = open(path, "rb").read()
    return list(struct.unpack("<19I", data[:76])), bytearray(data[76:])


def save(path: str, hdr: list[int], mem: bytes) -> None:
    with open(path, "wb") as f:
        f.write(struct.pack("<19I", *hdr))
        f.write(mem)


def offset(addr: int) -> int | None:
    off = 0
    for base, size in REGIONS:
        if base <= addr < base + size:
            return off + addr - base
        off += size
    return None


def calls(path: str) -> list[str]:
    if not os.path.isdir(path):
        return []
    return sorted(os.path.join(path, f) for f in os.listdir(path)
                  if f.startswith("snap_") and f.endswith(".bin") and not f.endswith(".exit.bin")
                  and not f.startswith(("snap_synth_", "snap_fill_")))


def synthetic(path: str) -> list[str]:
    return sorted(glob.glob(os.path.join(path, "snap_synth_*.bin")))


NULL_FIELD = 0x200         # a field of a null pointer is below this
MISALIGNED = {             # functions whose own code reads a word at a halfword's offset (the ARM7 rotates it, cpu.h does the same): that is no fault of the call
    "handlePanelDamage_8013F1E",       # 0x8013f34: the damage halfwords of CollisionData, from 0x82, two at a time
    "object_setupGuiSpriteVariantA_811DAF0",   # 0x811db36: y of a variant's position, the second halfword of a pair
}


def bus_notes(d: str, k: int) -> frozenset[str]:
    """The misaligned accesses and open-bus loads of state K's call, as mgba_run words them."""
    bus = os.path.join(d, f"snap_{k}.bus")
    return frozenset(l for l in open(bus).read().split("\n") if l and not l.endswith("in all")) if os.path.exists(bus) else frozenset()


def null_only(d: str, k: int, bad: str, known: frozenset[str] = frozenset(), misaligned: bool = False) -> bool:
    """Did state K's call read and write outside RAM only through a null object pointer? The AI code does so in captured
    calls too (object fields of a child that is not there): the GBA answers the load with the BIOS word and drops the
    store, and the function test does the same (cpu.h g_flat_low_stores). KNOWN: loads that the game's own calls make too."""
    notes = {n for n in bus_notes(d, k) - known if not (misaligned and n.startswith("misaligned"))}
    count, at = bad.split()[1:3]
    return (count == "0" or int(at, 16) < NULL_FIELD) and all(
        (m := re.search(r"Bad BIOS Load\d+: 0x([0-9A-Fa-f]+)", l)) and int(m[1], 16) < NULL_FIELD for l in notes)


@functools.cache
def emulator() -> str:
    """mgba_call (make -C tools mgba_call) when it is there: it leaves the interrupt master switch as the state has it, mgba_run clears it."""
    call = Path(gamepaths.MGBA_RUN).with_name("mgba_call")
    return str(call) if call.exists() else str(gamepaths.MGBA_RUN)


def trace(states: list, entry: int, work: str, funcs: str, nested: str, most: int = 3, steps: int = MAX_STEPS,
          null: bool = False, known: frozenset[str] = frozenset(), misaligned: bool = False) -> dict[int, dict]:
    """Run the original from every state: K -> {pcs, loads, steps} of the calls the game could make. NULL: keep also the
    calls that only go wrong through a null object pointer. MISALIGNED: those with misaligned loads too."""
    d = os.path.join(work, "in")
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    for k, (hdr, mem) in enumerate(states):
        save(os.path.join(d, f"snap_{k}.bin"), hdr, mem)
    def original(folder: str, limit: float) -> bool:
        try:
            subprocess.run([emulator(), gamepaths.ORIG_ROM, "--quiet", "--frames", "1", "--bios",
                            gamepaths.GBA_BIOS, "--call-trace", "--call-capture", funcs, nested, str(most),
                            "--call-snaps", folder, str(steps)], capture_output=True, timeout=limit)
            return True
        except subprocess.TimeoutExpired:
            return False
    if not original(d, 20):        # one state hangs inside an emulator step (a halted CPU): each on its own
        for k in range(len(states)):
            alone = os.path.join(work, "alone")
            shutil.rmtree(alone, ignore_errors=True)
            os.makedirs(alone)
            os.rename(os.path.join(d, f"snap_{k}.bin"), os.path.join(alone, f"snap_{k}.bin"))
            original(alone, 2)
            for f in os.listdir(alone):
                os.replace(os.path.join(alone, f), os.path.join(d, f))
    out = {}
    for k, (hdr, _) in enumerate(states):
        cov = os.path.join(d, f"snap_{k}.cov")
        if not os.path.exists(cov) or not null and os.path.exists(os.path.join(d, f"snap_{k}.bus")):
            continue
        if any(FREE_STACK <= hdr[2 + r] < hdr[15] for r in range(13)):
            continue
        lines = open(cov).read().split("\n")
        if len(lines) < 4 or (not null_only(d, k, lines[2], known, misaligned) if null else lines[2].split()[1] != "0"):
            continue
        loads = [tuple(int(x, 16) if i != 1 else int(x) for i, x in enumerate(l.split(":"))) for l in lines[1].split()[1:]]
        out[k] = {"pcs": {int(x, 16) for x in lines[0].split()[1:]}, "loads": loads, "steps": int(lines[3].split()[1])}
        for l in lines[4:]:                             # next, jump: where control went after an instruction
            if l:
                out[k][l.split()[0]] = {int(x, 16) for x in l.split()[1:]}
    return out


def pointer(v: int) -> bool:
    return 0x02000000 <= v < 0x0A000000


def entry_state(hdr: list[int], mem: bytearray, addr: int) -> tuple[list[int], bytearray]:
    h = list(hdr)
    h[17] = addr
    h[16] = RETURN_TO | 1
    h[18] = (h[18] & 0xF0000000) | 0xBF       # THUMB, system mode, interrupts off
    return h, mem


def one(name: str, t: dict, snaps: str, nested_in: str, out: str, funcs: str, nested_out: str, rounds: int) -> dict:
    rng = random.Random(name)
    work = tempfile.mkdtemp(dir=os.environ.get("SYNTH_TMP", "/dev/shm"), prefix="synth-")
    mine = os.path.join(work, "nested")
    os.makedirs(mine)
    try:
        states, kinds = [], []
        for path in calls(os.path.join(nested_in, name))[:SEEDS // 2]:
            states.append(entry_state(*load(path), t["addr"]))
            kinds.append("nested")
        for kind in ("sibling", "caller") + (("neighbour",) if NEIGHBOURS else ()):
            files = [calls(os.path.join(snaps, s)) for s in t[kind]]
            picked = [f[i] for i in range(6) for f in files if i < len(f)]
            for path in picked[:max(0, SEEDS - len(states))]:
                states.append(entry_state(*load(path), t["addr"]))
                kinds.append(kind)
        for kind, group in (("sibling", t["near"]), ("caller", t["callers"])):     # synthetic calls of an earlier step
            files = [synthetic(os.path.join(out, "calls", s)) for s in group]
            picked = [f[i] for i in range(3) for f in files if i < len(f)]
            for path in picked[:max(0, SEEDS - len(states))]:
                states.append(entry_state(*load(path), t["addr"]))
                kinds.append("synthetic " + kind)
        rec = {"name": name, "blocks": len(t["blocks"]), "seeds": len(states)}
        if not states:
            return {**rec, "kept": 0, "covered": 0, "why": "no seed state"}
        leaders, runs = set(t["blocks"]), []
        for k, r in trace(states, t["addr"], work, funcs, mine).items():
            runs.append((states[k], r, frozenset(r["pcs"] & leaders), kinds[k]))
        if not runs:          # it unpacks graphics (the BIOS's own steps count), or it meets a null object
            few = [i for i in range(len(states)) if i % max(1, len(states) // 6) == 0][:6]
            for k, r in trace([states[i] for i in few], t["addr"], work, funcs, mine, steps=20 * MAX_STEPS, null=True).items():
                runs.append((states[few[k]], r, frozenset(r["pcs"] & leaders), kinds[few[k]]))
        rec["seeds_ok"] = len(runs)
        rec["seed_kinds"] = dict(Counter(r[3] for r in runs))
        base = runs or [(s, {"loads": []}, frozenset(), k) for s, k in zip(states, kinds)]
        dictionary = sorted(set(t["dict"]) | set(GENERIC))
        scalars = [int(r[1:]) for r in t["inputs"] if r not in ("r10",)]
        covered = set().union(*(r[2] for r in runs)) if runs else set()
        tried = 0
        for _ in range(rounds):
            if covered >= leaders:
                break
            cands, origin = [], []
            for _ in range(BATCH):
                (hdr, mem), run, _, kind = rng.choice(base[-40:])
                hdr, mem = list(hdr), bytearray(mem)
                roll = rng.random()
                regs = [r for r in scalars if not pointer(hdr[2 + r])]
                if regs and roll < 0.45:
                    for r in rng.sample(regs, min(len(regs), rng.choice((1, 1, 2)))):
                        hdr[2 + r] = rng.choice(dictionary)
                loads = [l for l in run["loads"] if not pointer(l[2])]
                own = [l for l in loads if l[3]] or loads
                if own and (roll > 0.3 or not regs):
                    for a, size, _v, _o in rng.sample(own, min(len(own), rng.choice((1, 1, 2, 3)))):
                        off = offset(a)
                        if off is not None:
                            mem[off:off + size] = (rng.choice(dictionary) & (1 << 8 * size) - 1).to_bytes(size, "little")
                cands.append((hdr, mem))
                origin.append(kind)
            tried += len(cands)
            for k, r in trace(cands, t["addr"], work, funcs, mine).items():
                got = frozenset(r["pcs"] & leaders)
                if got - covered or not runs:
                    entry = (cands[k], r, got, "fuzzed " + origin[k].removeprefix("fuzzed "))
                    if not runs:
                        base = []
                    runs.append(entry)
                    base.append(entry)
                    covered |= got
        # keep: unchanged seeds first, then whatever adds a block
        keep, have = [], set()
        for r in sorted(runs, key=lambda r: (r[3].startswith("fuzzed"), -len(r[2]))):
            if r[2] - have:
                keep.append(r)
                have |= r[2]
        for r in runs:
            if len(keep) >= KEEP:
                break
            if not any(r is k for k in keep):
                keep.append(r)
        if keep:
            d = os.path.join(out, "calls", name)
            shutil.rmtree(d, ignore_errors=True)
            os.makedirs(d)
            for k, (state, *_rest) in enumerate(keep):
                save(os.path.join(d, f"snap_synth_{k}.bin"), *state)
        for f in os.listdir(mine):                      # entries of other never-run functions met on the way
            shutil.move(os.path.join(mine, f), os.path.join(nested_out, f"{f[:-4]}.{os.getpid()}.{name[-24:]}.bin"))
        return {**rec, "kept": len(keep), "covered": len(have), "tried": tried,
                "kept_kinds": dict(Counter(k[3] for k in keep)),
                "missing": [hex(a) for a in sorted(leaders - have)][:20],
                **({} if keep else {"why": "no state returned cleanly"})}
    finally:
        shutil.rmtree(work, ignore_errors=True)


def scramble(hdr: list[int], inputs: set[str], rng: random.Random) -> list[int]:
    """HDR with garbage in every register and flag the original does not read (its contract INPUTS): it does what it did,
    and C that reads one, because the assembly had set it itself, does not (battle_beastOutTransformUpdate)."""
    h = list(hdr)
    for r in range(13):
        if r != 10 and f"r{r}" not in inputs:
            h[2 + r] = 0xA5000000 | rng.randrange(1 << 24)
    if not inputs & {"nz", "c", "v"}:
        h[18] = h[18] & 0x0FFFFFFF | rng.randrange(16) << 28
    return h


def to_next(a: int) -> bool:
    """Whether the THUMB conditional branch at A goes to the instruction after it."""
    return 0x08000000 <= a < 0x08800000 and struct.unpack_from("<H", rom_bytes(), a - 0x08000000)[0] & 0xF0FF == 0xD0FF


def all_goals(t: dict) -> frozenset:
    """What the calls of a function should show: every block, and both outcomes of every conditional branch. A branch to the very next
    instruction has one outcome (0x80cdb08: `bge` over nothing)."""
    return frozenset(t["blocks"]) | {(k, a) for a in t["conds"] for k in ("next", "jump") if k == "next" or not to_next(a)}


def goals(t: dict) -> frozenset:
    """all_goals() without what no input can reach (tools/dead_branches.py proves it from the code)."""
    want = all_goals(t)
    return want - dead_branches.dead(t, want)


def reached(r: dict, want: frozenset) -> frozenset:
    return want & (r["pcs"] | {(k, a) for k in ("next", "jump") for a in r.get(k, ())})


OBJECT_TYPES = 0x080032D0  # dword_80032D0: per object type 16 bytes, the first word the address of its bits of slots in use (0: no such type)


@functools.cache
def slot_bits() -> tuple[int, ...]:
    """The words that say which battle object slots are in use, from the table SpawnBattleObjectCommon reads."""
    with open(gamepaths.ORIG_ROM, "rb") as f:
        f.seek(OBJECT_TYPES - 0x08000000)
        rows = [struct.unpack("<4I", f.read(16)) for _ in range(5)]
    return tuple(r[0] for r in rows if offset(r[0]) is not None)


def no_free_slot(mem: bytes) -> bytearray:
    """MEM with every battle object slot in use: the next spawn fails. No loaded value of the caller leads there."""
    out = bytearray(mem)
    for a in slot_bits():
        off = offset(a)
        assert off is not None
        out[off:off + 4] = b"\xff" * 4
    return out


def aim(hdr: list[int], mem: bytearray, run: dict, inputs: list[int], words: list[int], rng: random.Random) -> None:
    """One change of an entry state (in place) that the plain fuzzing never makes. The branches it left were mostly of these kinds: a null pointer
    in a field or an argument, a table of slots that is full, a script that says something else, one flag bit deep in a callee."""
    loads = [l for l in run["loads"] if offset(l[0]) is not None]
    pointers = [l for l in loads if pointer(l[2]) and l[1] == 4]
    script = [l for l in pointers if 0x08000000 <= l[2] < 0x08800000]
    args = [r for r in inputs if r != 10]
    kind = rng.randrange(6)
    if kind == 0 and pointers:                                  # no such object, record or callback
        put = [(rng.choice(pointers)[0], 4, 0)]
    elif kind == 1 and args:                                    # an argument, a pointer too
        hdr[2 + rng.choice(args)] = rng.choice((0, 0, 1, rng.choice(words)))
        return
    elif kind == 2 and loads:                                   # every slot of a table in use, or free
        a, v = rng.choice(loads)[0], rng.choice((0xFF, 0xFF, 0))
        put = [(b, 1, v) for b in range(a & ~3, (a & ~3) + rng.choice((4, 8, 16)))]
    elif kind == 3 and script:                                  # another place in the same script or table
        a, _size, v, _o = rng.choice(script)
        put = [(a, 4, v + rng.choice((rng.randrange(-64, 65), 4 * rng.randrange(-256, 257), rng.randrange(-4096, 4097))))]
    else:                                                       # one value read near the end: what the branch depends on is read shortly before it
        plain = [l for l in loads if not pointer(l[2])] or loads
        if not plain:
            return
        a, size, v, _o = plain[-1 - min(int(rng.expovariate(0.15)), len(plain) - 1)]
        put = [(a, size, rng.choice((v ^ 1 << rng.randrange(8 * size), rng.choice(words), 0, 0xFFFFFFFF, rng.randrange(256))))]
    for a, size, v in put:
        off = offset(a)
        if off is not None and off + size <= len(mem):
            mem[off:off + size] = (v & (1 << 8 * size) - 1).to_bytes(size, "little")


@functools.cache
def rom_bytes() -> bytes:
    with open(gamepaths.ORIG_ROM, "rb") as f:
        return f.read()


def immediates(branch: int) -> list[int]:
    """The constants of the THUMB instructions just before a branch (`mov rX, #n`, `cmp rX, #n`): what its condition compares with."""
    out = []
    for k in range(1, 7):
        w = struct.unpack_from("<H", rom_bytes(), branch - 2 * k - 0x08000000)[0]
        if w >> 11 in (0b00100, 0b00101):
            out.append(w & 0xFF)
    return list(dict.fromkeys(out))


def sweep(state: tuple[list[int], bytearray], run: dict, branch: int, inputs: list[int]) -> list[tuple[list[int], bytearray]]:
    """Entry states for a branch with an outcome no call takes: every value the call loads and every argument, one at a time, set to the constants the
    branch compares with (and next to them), a pointer to null, a pointer into ROM to a place that holds such a constant."""
    hdr, mem = state
    imms = immediates(branch) if 0x08000000 <= branch < 0x08800000 else []
    values = list(dict.fromkeys(x for i in imms for x in (i, i + 1, i - 1 & 0xFF)))[:12] + [0, 0xFFFFFFFF]
    rom = rom_bytes()
    out: list[tuple[list[int], bytearray]] = []

    def near(v: int) -> list[int]:
        """Pointers beside V whose byte (or one of the next 15) is one of the constants."""
        at, got = v - 0x08000000, [v + d for d in range(1, 9)]          # and simply other bytes
        for i in imms:
            for d in range(16):
                k = rom.find(bytes([i]), at + d + 1, at + 4096)
                if k >= 0:
                    got.append(k - d + 0x08000000)
        return got[:64]

    def put(a: int, size: int, v: int) -> None:
        off = offset(a)
        if off is not None and off + size <= len(mem):
            m = bytearray(mem)
            m[off:off + size] = (v & (1 << 8 * size) - 1).to_bytes(size, "little")
            out.append((list(hdr), m))

    seen = set()
    for a, size, v, _own in reversed(run["loads"]):
        if (a, size) in seen or offset(a) is None:
            continue
        seen.add((a, size))
        if 0x08000000 <= v < 0x08800000:
            for x in near(v):
                put(a, size, x)
        for x in [0] if pointer(v) else values + [v ^ i for i in imms if i]:
            if x != v:
                put(a, size, x)
    for r in inputs:
        if r == 10:
            continue
        v = hdr[2 + r]
        for x in ([0] + (near(v) if 0x08000000 <= v < 0x08800000 else [])) if pointer(v) else values:
            h = list(hdr)
            h[2 + r] = x
            out.append((h, mem))
    return out[:SWEEP]


def steer(runs: list[tuple], missing: set, blocks: set[int], run_states: Callable[[list, int], dict[int, dict]], rng: random.Random) -> Iterator[tuple]:
    """Runs that reach something in MISSING, found by following the calls (tools/call_paths.py) and solving for the branch. A branch that depends on
    nothing in its call (a callee returned a constant) is reached by turning the branches before it, in the callees too, the nearest first; a call
    that goes a way no followed call went is followed in its turn. RUN_STATES runs states on the original, at most so many steps; the caller takes what a yielded
    run reaches out of MISSING."""
    until = time.monotonic() + STEER_SECONDS
    rom = rom_bytes()
    seen: set[tuple[int, bool, int]] = set()                          # a branch, its outcome, the how manieth visit of it in the call
    queue = [(0, k, r[0], r[1], False) for k, r in enumerate(runs)]    # turns made, order, state, run, only a loop's next round
    turned: Counter = Counter()
    order, slow = len(queue), 3
    for _ in range(STEER_ROUNDS):
        if not missing or not queue or time.monotonic() > until:
            return
        at = {g[1] for g in missing if isinstance(g, tuple)}
        queue.sort(key=lambda q: (-len(at & q[3]["pcs"]), q[4], q[0] == 0 and q[1] >= STEER_PATHS, -q[0], q[3]["steps"]))
        now, queue = queue[:STEER_PATHS], queue[STEER_PATHS:]
        first: list[tuple] = []                                        # (state, the branch turned, turns made)
        later: list[tuple] = []
        this: Counter = Counter()
        for turns, _k, (hdr, mem), *_ in now:
            path = call_paths.Path((hdr, mem), rom, offset, RETURN_TO, rng, until)
            visits: Counter = Counter()
            nth = []
            for e in path.events:
                visits[e.pc] += 1
                nth.append(min(visits[e.pc], 32))
            seen |= {(e.pc, e.taken, n) for e, n in zip(path.events, nth)}
            goals_here = call_paths.goal_events(path, missing, blocks)
            for k, to in goals_here[:60]:
                if path.events[k].symbolic():
                    first += [(path.state(g), None, turns) for g in path.solve(k, to)]
            # from the end too: a loop that has to go round again leaves behind the goal, not before it
            for k, _to in [*goals_here[:3], (len(path.events), None)]:
                back = 0
                for j in range(k - 1, -1, -1):
                    e = path.events[j]
                    key = (e.pc, e.taken, nth[j], path.events[k].pc if k < len(path.events) else 0)
                    if e.cond is None or turned[key] >= STEER_TURNS or this[key[:2] + key[3:]] >= 2 or not e.symbolic():
                        continue
                    turned[key] += 1
                    this[key[:2] + key[3:]] += 1
                    later += [(path.state(g), (e.pc, not e.taken, nth[j]), turns, k == len(path.events) and bool(goals_here)) for g in path.solve(j, most=1)]
                    back += 1
                    if back >= (STEER_END if goals_here and k == len(path.events) else STEER_BACK) or time.monotonic() > until:
                        break
        ways = {s[:2] for s in seen}                                   # a way no call went comes before another round of a loop
        cands = (rng.sample(first, min(len(first), STEER_BATCH // 2)) + sorted(rng.sample(later, len(later)), key=lambda c: (c[1][:2] in ways, c[3])))[:STEER_BATCH]
        got = run_states([c[0] for c in cands], MAX_STEPS)
        # solved, but the call takes longer than most (it unpacks graphics behind the branch) or never ends
        long = [k for k, c in enumerate(cands) if k not in got and c[1] is None][:STEER_LONG] if slow > 0 else []
        for k, r in (run_states([cands[k][0] for k in long], SLOW_STEPS) if long else {}).items():
            got[long[k]] = r
        slow -= bool(long)
        for k, r in got.items():
            state, turn, turns = cands[k][:3]
            if (r["pcs"] | {(way, a) for way in ("next", "jump") for a in r.get(way, ())}) & missing:
                yield state, r
            if turn is None or turn not in seen:
                order += 1
                queue.append((turns + 1, order, state, r, turn is not None and turn[:2] in ways))
        seen |= {c[1] for k, c in enumerate(cands) if k in got and c[1]}


original_runs = trace

RETURN_STUB = FREE_STACK           # the far end of the free stack; no call of the game gets that deep


def returning(state: tuple[list[int], bytearray], frame: int) -> tuple[list[int], bytearray]:
    """STATE, for a trace only, at a label inside a function whose frame of FRAME bytes, the return address last, is on the stack already. Its
    pop leaves sp FRAME bytes higher than the emulator expects at a return, so the frame's return address is a stub that takes sp back."""
    hdr, mem = state
    word, stub = offset(hdr[15] + frame - 4), offset(RETURN_STUB)
    if not frame or word is None or stub is None:
        return state
    mem = bytearray(mem)
    mem[word:word + 4] = struct.pack("<I", RETURN_STUB | 1)
    # sub sp, #FRAME; ldr r3, [pc, #4]; bx r3; nop; .word RETURN_TO | 1
    mem[stub:stub + 12] = struct.pack("<4HI", 0xB080 | frame // 4, 0x4B01, 0x4718, 0x46C0, RETURN_TO | 1)
    return hdr, mem


def fill_one(name: str, t: dict, snaps: str, out: str, funcs: str, rounds: int) -> dict:
    """States beside NAME's own calls (captured or synthetic): blocks they miss, and other values of what it loads."""
    rng = random.Random(name)
    frame = t.get("frame", 0)

    def trace(states: list, *rest, **options) -> dict[int, dict]:
        return original_runs([returning(s, frame) for s in states], *rest, **options, misaligned=name in MISALIGNED)

    work = tempfile.mkdtemp(dir=os.environ.get("SYNTH_TMP", "/dev/shm"), prefix="fill-")
    try:
        here = os.path.join(snaps, name)
        mine = (calls(here) + synthetic(here))
        plain = [entry_state(*load(p), t["addr"]) for p in mine[:2 * SEEDS]]
        leaders, inputs = goals(t), set(t["contract"])
        states = [(scramble(h, inputs, rng), mem) for h, mem in plain]
        runs = []
        # a null object is one the game had (the function test answers it), so its calls count here
        got = trace(states, t["addr"], work, funcs, work, most=0, null=True)
        if len(got) < len(states) / 2:                   # it reads more than its contract says: leave the registers
            again = trace(plain, t["addr"], work, funcs, work, most=0, null=True)
            if len(again) > len(got):
                got, states, inputs = again, plain, {f"r{r}" for r in range(13)} | {"nz", "c", "v"}
        steps, known = MAX_STEPS, frozenset()
        if not got:                                      # it unpacks graphics: more steps, fewer calls
            steps = SLOW_STEPS
            states = states[:4]
            got = trace(states, t["addr"], work, funcs, work, most=0, steps=steps, null=True)
            # every one makes a misaligned load, but the captured ones are the game's own: that load, from that address, is no fault
            real = range(min(len(calls(here)), len(states)))
            if not got and real:
                known = frozenset().union(*(bus_notes(os.path.join(work, "in"), k) for k in real))
                got = trace(states, t["addr"], work, funcs, work, most=0, steps=steps, null=True, known=known)
        elif late := [k for k in range(len(states)) if k not in got][-STEER_LONG:]:      # a call kept before that takes long (steer(), tools/branch_calls.py)
            again = trace([states[k] for k in late], t["addr"], work, funcs, work, most=0, steps=SLOW_STEPS, null=True)
            got |= {late[k]: r for k, r in again.items()}
        for k, r in got.items():
            runs.append((states[k], r, reached(r, leaders)))
        rec = {"name": name, "blocks": len(leaders), "own": len(mine), "own_ok": len(runs)}
        if not runs:
            return {**rec, "kept": 0, "covered": 0, "why": "no own call the emulator returns from cleanly"}
        covered = set().union(*(r[2] for r in runs))
        rec["own_covered"] = len(covered)
        values: dict[tuple[int, int], set[int]] = defaultdict(set)       # a load site is where it reads
        def note(run: dict) -> bool:
            new = False
            for a, size, v, own in run["loads"]:
                if own and not pointer(v) and offset(a) is not None and v not in values[(a, size)]:
                    new |= len(values[(a, size)]) == 1
                    values[(a, size)].add(v)
            return new
        for r in runs:
            note(r[1])
        single = sum(len(v) == 1 for v in values.values())
        rec["single"] = single
        words = sorted({c + d & 0xFFFFFFFF for c in t["dict"] for d in (-1, 0, 1)} | set(GENERIC))
        scalars = [int(r[1:]) for r in t["inputs"] if r != "r10"]
        # one unchanged call with the scrambled registers, whatever else is found
        kept: list[tuple] = [max(runs, key=lambda r: len(r[2]))] if "nz" not in inputs or "r0" not in inputs else []
        swept: set[tuple[int, int]] = set()
        queue: list[tuple[list[int], bytearray]] = []
        if steps == MAX_STEPS and covered < leaders:
            missing = set(leaders - covered)
            for state, r in steer(runs, missing, set(t["blocks"]), lambda s, n: trace(s, t["addr"], work, funcs, work, most=0, steps=n, null=True), rng):
                if (blocks := reached(r, leaders)) - covered:
                    kept.append((state, r, blocks))
                    runs.append(kept[-1])
                    covered |= blocks
                    missing -= blocks
                    note(r)
        rec["steered"] = len(covered) - rec["own_covered"]
        dry, paths, extra = 0, {(r[2], r[1]["steps"]) for r in runs}, 0
        for n in range(rounds):
            left = {k for k, v in values.items() if len(v) == 1}
            if covered >= leaders and not left and (extra >= FILL_PATHS or not t["conds"]) \
                    or dry >= (FILL_PATIENCE if covered < leaders else 3) or len(kept) >= FILL_KEEP and covered >= leaders:
                break
            cands = []
            # the runs that come to a branch with an outcome no call takes: the changes start from them
            open_branches = {g[1] for g in leaders - covered if isinstance(g, tuple)}
            near = [r for r in runs if any(isinstance(g, tuple) and g[1] in open_branches for g in r[2])] or runs[-40:]
            if not queue and steps == MAX_STEPS:
                for a in sorted(open_branches):           # twice per branch: from the first call that comes there and from the last one
                    at = [r for r in runs if any(isinstance(g, tuple) and g[1] == a for g in r[2])]
                    for k, r in enumerate(dict((id(r), r) for r in (at[:1] + at[-1:])).values()):
                        if (a, k) not in swept and not queue:
                            swept.add((a, k))
                            queue = sweep(r[0], r[1], a, [int(x[1:]) for x in t["inputs"]])
            sweeping = bool(queue)
            cands, queue = queue[:SWEEP_BATCH], queue[SWEEP_BATCH:]
            for c in range(0 if sweeping else BATCH):
                (hdr, mem), run, _ = rng.choice(near if c % 2 else runs[-40:])
                hdr, mem = list(hdr), bytearray(mem)
                if covered < leaders and c % 4:
                    for _ in range(rng.choice((1, 1, 1, 2, 3))):
                        aim(hdr, mem, run, [int(r[1:]) for r in t["inputs"]], words, rng)
                    cands.append((hdr, mem))
                    continue
                loads = [l for l in run["loads"] if not pointer(l[2]) and offset(l[0]) is not None]
                own = [l for l in loads if l[3]]
                regs = [r for r in scalars if not pointer(hdr[2 + r])]
                fresh = [l for l in own if (l[0], l[1]) in left]
                put = {}
                if fresh and c % 2:                       # other values: all of them at once, then fewer
                    some = fresh if c < BATCH // 3 else rng.sample(fresh, rng.randint(1, len(fresh)))
                    for a, size, v, _o in some:
                        put[(a, size)] = rng.choice((v ^ 1, v + 1, v - 1, rng.randrange(16), rng.randrange(256), rng.choice(words)))
                else:                                     # other blocks: constants the code compares with
                    pool = own if own and rng.random() < 0.6 else loads
                    for a, size, v, _o in rng.sample(pool, min(len(pool), rng.choice((1, 1, 2, 3)))):
                        # a constant, or one bit of it (an event flag that a callee tests)
                        put[(a, size)] = rng.choice(words) if rng.random() < 0.6 else v ^ 1 << rng.randrange(8 * size)
                    if regs and (not put or rng.random() < 0.4):
                        hdr[2 + rng.choice(regs)] = rng.choice(words)
                for (a, size), v in put.items():
                    off = offset(a)
                    mem[off:off + size] = (v & (1 << 8 * size) - 1).to_bytes(size, "little")
                cands.append((hdr, mem))
            if n == 0 and covered < leaders:              # the branch behind a failed spawn
                cands += [(list(h), no_free_slot(m)) for (h, m), *_r in runs[:4]]
            got = trace(cands, t["addr"], work, funcs, work, most=0, steps=steps, null=True, known=known)
            gained = False
            for k, r in sorted(got.items(), key=lambda kr: -len(reached(kr[1], leaders) - covered)):
                blocks = reached(r, leaders)
                new = blocks - covered
                more = note(r)
                path = (blocks, r["steps"])
                other = not new and not more and path not in paths and extra < FILL_PATHS
                extra += other
                paths.add(path)
                if new or (more or other) and len(kept) < FILL_KEEP:
                    kept.append((cands[k], r, blocks))
                    runs.append(kept[-1])
                    covered |= blocks
                    gained = True
            dry = 0 if gained else dry if sweeping else dry + 1
        d = os.path.join(out, "calls", name)
        shutil.rmtree(d, ignore_errors=True)
        if kept:
            os.makedirs(d)
            for k, (state, *_r) in enumerate(kept):
                save(os.path.join(d, f"snap_fill_{k}.bin"), *state)
        return {**rec, "kept": len(kept), "covered": len(covered), "single_left": sum(len(v) == 1 for v in values.values()),
                "missing": sorted(hex(g) if isinstance(g, int) else f"{g[0]} {g[1]:#x}" for g in leaders - covered)[:20]}
    finally:
        shutil.rmtree(work, ignore_errors=True)


def _fill(args: tuple) -> dict:
    try:
        return fill_one(*args)
    except Exception as e:   # noqa: BLE001  as _one()
        return {"name": args[0], "blocks": len(args[1]["blocks"]), "kept": 0, "covered": 0, "why": f"error: {e!r}"[:300]}


def target(unit, body: dict) -> dict:
    return {"addr": unit.lo, "contract": list(unit.contract.inputs), "blocks": body["blocks"], "conds": body["conds"],
            "inputs": [r for r in unit.contract.inputs if re.fullmatch(r"r\d+", r)], "dict": body["dict"][:400]}


@functools.lru_cache(maxsize=1)
def _all_targets() -> dict[str, dict]:
    import funcindex
    units, bodies = funcindex.lifted_units(funcindex.LIFTED_DIR), lifted_bodies()
    out = {n: target(units[n], bodies[n]) for n in units if n in bodies}
    at = {u.lo: n for n, u in units.items()}
    import claude_convert as cc
    import farm
    for name, start, address in other_entries():
        if (unit := at.get(start)) in out and name not in out:
            lifted = farm.find_lifted(unit)[0] or ""
            # nothing below the label jumps back above it: the code above is not this entry's
            below = lifted.split(f"\nL_{address:08X}:", 1)[-1]
            first = min([address, *(int(x, 16) for x in re.findall(r"goto L_([0-9A-F]{8});", below))])
            # which registers are live at a label in the middle no contract says: none of them is garbage
            out[name] = {**out[unit], "addr": address, "frame": frame_bytes(cc.entry_frame, lifted, name, address),
                         "blocks": [x for x in out[unit]["blocks"] if x >= first], "conds": [x for x in out[unit]["conds"] if x >= first],
                         "contract": [*(f"r{r}" for r in range(13)), "nz", "c", "v"], "inputs": [f"r{r}" for r in range(13)]}
    return out


def frame_bytes(entry_frame: Callable[[str, str], list[str] | None], lifted: str, label: str, address: int) -> int:
    """The bytes on the guest stack at LABEL, the return address last, or 0. ENTRY_FRAME gives the registers the code above pushes; its locals count here too."""
    head = lifted.split(f"\nL_{address:08X}:", 1)[0]
    room = [int(n, 0) for n in re.findall(r"/\* [0-9A-F]{8}: sub sp, (?:sp, )?#(\w+)", head)]
    plain = re.sub(r"(/\* [0-9A-F]{8}): (?:sub sp, (?:sp, )?#\w+|(?:mov|add) \w+, sp\b[^*]*|(?:str|ldr) \w+, \[sp[^*]*)(?= \*/)", r"\1: nop", lifted) if len(room) == 1 else lifted
    stack = entry_frame(plain, label) or []
    return 4 * len(stack) + (room[0] if len(room) == 1 else 0) if stack[-1:] == ["lr"] else 0


def other_entries() -> list[tuple[str, int, int]]:
    """(label, start of its unit, its address) of every entry in the middle of a unit that other functions jump to."""
    out = {}
    for path in sorted(glob.glob(str(ROOT / "cport/src/lifted/*.c"))):
        for m in re.finditer(r"^Next (?:L_)?(\w+)\(void\) \{ return (?:L_)?U_([0-9A-F]{8})\(0x([0-9A-Fa-f]+)\); \}(?! */\* internal)", Path(path).read_text(), re.M):
            if int(m[2], 16) != int(m[3], 16):
                out[m[1]] = (int(m[2], 16), int(m[3], 16))
    return [(n, *a) for n, a in out.items()]


_filled_lock = threading.Lock()


@functools.lru_cache(maxsize=1)
def _traces() -> bool:
    """Is this checkout's mgba_run new enough to say which way a branch went (`make -C tools mgba_run`)?"""
    try:
        return b"\njump" in Path(gamepaths.MGBA_RUN).read_bytes()
    except OSError:
        return False


def own_folder(d: Path) -> Path:
    """D as a folder of this tree. A worktree's folder can be a link into the main checkout: a call stored through it would be written there."""
    if d.is_symlink():
        there, new = d.resolve(), d.with_name(d.name + ".own")
        shutil.copytree(there, new)
        d.unlink()
        new.rename(d)
    d.mkdir(parents=True, exist_ok=True)
    return d


def store_calls(folder: Path, found: list[Path]) -> int:
    """Copy the call files FOUND into FOLDER of this tree under numbers that are free there. No stored call is replaced; one that is
    there already is left out. The number of new files."""
    folder = own_folder(folder)
    have = {f.read_bytes() for f in folder.glob("snap_fill_*.bin")}
    number, new = 0, 0
    for f in found:
        if (call := f.read_bytes()) in have:
            continue
        while (folder / f"snap_fill_{number}.bin").exists():
            number += 1
        (folder / f"snap_fill_{number}.bin").write_bytes(call)
        have.add(call)
        new += 1
    return new


def filled(name: str, out: Path = FILL) -> Path | None:
    """The folder with NAME's fill states, made now when nothing was tried for it; None when it has none."""
    d = out / "calls" / name
    if not d.is_dir() and not (out / "none" / name).exists():
        if not _traces():
            return None
        with _filled_lock:
            t = _all_targets().get(name)
        if t is None or not (SNAPSHOTS / name).is_dir():
            return None
        (out / "none").mkdir(parents=True, exist_ok=True)
        (out / "calls").mkdir(exist_ok=True)
        funcs = out / "funcs.txt"
        funcs.write_text("0\n")
        r = _fill((name, t, str(SNAPSHOTS), str(out), str(funcs), FILL_ROUNDS))
        with _filled_lock, open(out / "results.jsonl", "a") as log:
            log.write(json.dumps(r) + "\n")
        if not r["kept"]:
            (out / "none" / name).touch()
    return d if d.is_dir() else None


def fill(a: argparse.Namespace) -> None:
    if not _traces():
        sys.exit("build-tools/mgba_run is too old for this: make -C tools mgba_run")
    targets = _all_targets()
    want = open(a.names).read().split() if a.names else sorted(targets)
    out = os.path.abspath(a.out)
    os.makedirs(os.path.join(out, "calls"), exist_ok=True)
    funcs = os.path.join(out, "funcs.txt")
    open(funcs, "w").write("0\n")
    path = os.path.join(out, "results.jsonl")
    done = {json.loads(l)["name"] for l in open(path)} if os.path.exists(path) else set()
    todo = [(n, targets[n], a.snaps, out, funcs, a.rounds)
            for n in want if n in targets and n not in done and os.path.isdir(os.path.join(a.snaps, n))]
    kept = 0
    with futures.ProcessPoolExecutor(a.jobs) as ex, open(path, "a") as log:
        for k, r in enumerate(ex.map(_fill, todo, chunksize=2), 1):
            log.write(json.dumps(r) + "\n")
            log.flush()
            kept += r["kept"]
            if k % 500 == 0:
                print(f"{k} of {len(todo)}: {kept} states kept", flush=True)
    rows = [json.loads(l) for l in open(path)]
    ok = [r for r in rows if r.get("own_ok")]
    total = sum(r["blocks"] for r in ok) or 1
    print(f"{len(rows)} functions, {len(ok)} with an own call that runs; blocks and branch outcomes: own calls {sum(r['own_covered'] for r in ok)}, "
          f"with the new states {sum(r['covered'] for r in ok)} of {total}; loaded words with one value: "
          f"{sum(r['single'] for r in ok)} -> {sum(r['single_left'] for r in ok)}; {sum(r['kept'] for r in rows)} states kept")


def _one(args: tuple) -> dict:
    try:
        return one(*args)
    except Exception as e:   # noqa: BLE001  one function's failure is a record, not the end of the run
        return {"name": args[0], "blocks": len(args[1]["blocks"]), "kept": 0, "covered": 0, "why": f"error: {e!r}"[:300]}


def run(a: argparse.Namespace) -> None:
    global NEIGHBOURS
    if a.neighbours:                       # for forked workers (the module's value) and spawned ones (its environment)
        NEIGHBOURS, os.environ["SYNTH_NEIGHBOURS"] = True, "1"
    targets = json.load(open(a.plan))["targets"]
    want = set(open(a.names).read().split()) if a.names else set(targets)
    out = os.path.abspath(a.out)
    nested, inbox = os.path.join(out, "nested"), os.path.join(out, "inbox")
    for d in (nested, inbox, os.path.join(out, "calls")):
        os.makedirs(d, exist_ok=True)
    by_addr = {t["addr"]: n for n, t in targets.items()}
    funcs = os.path.join(out, "funcs.txt")
    open(funcs, "w").write("".join(f"{t['addr']:x}\n" for t in targets.values()))
    results: dict[str, dict] = {}
    path = os.path.join(out, "results.jsonl")
    if os.path.exists(path):
        for l in open(path):
            r = json.loads(l)
            results[r["name"]] = r
    todo = [n for n in targets if n in want and n not in results and (targets[n]["sibling"] or targets[n]["caller"]
                                                                     or calls(os.path.join(nested, n)))]
    if a.neighbours:                       # a later run over the same --out: what the first one could not seed
        todo = [n for n in targets if n in want and not results.get(n, {}).get("kept") and targets[n]["neighbour"]]
    for step in range(a.steps):
        if not todo:
            break
        with futures.ProcessPoolExecutor(a.jobs) as ex, open(path, "a") as log:
            work = [(n, targets[n], a.snaps, nested, out, funcs, inbox, a.rounds) for n in todo]
            for r in ex.map(_one, work, chunksize=2):
                old = results.get(r["name"])
                r["step"] = step
                if old and (old["covered"], old["kept"]) > (r["covered"], r["kept"]):
                    continue
                results[r["name"]] = r
                log.write(json.dumps(r) + "\n")
                log.flush()
        fresh = Counter()
        for f in sorted(os.listdir(inbox)):
            n = by_addr[int(f.split("_")[1], 16)]
            d = os.path.join(nested, n)
            os.makedirs(d, exist_ok=True)
            if len(os.listdir(d)) < 24:
                shutil.move(os.path.join(inbox, f), os.path.join(d, f))
                fresh[n] += 1
            else:
                os.remove(os.path.join(inbox, f))
        done = {n for n, r in results.items() if r["kept"] and r["covered"] == r["blocks"]}
        print(f"step {step}: ran {len(todo)}; usable so far {sum(r['kept'] > 0 for r in results.values())}; "
              f"nested entries for {len(fresh)}", flush=True)
        ran = set(todo)
        gained = {n for n in ran if results[n]["kept"] and results[n]["step"] == step}
        todo = [n for n in targets if n in want and n not in done and
                (n in fresh or not results.get(n, {}).get("kept") and gained & {*targets[n]["near"], *targets[n]["callers"]})]
    report(out)


def entry_calls(unit: str, info: dict, snaps: str, out: str) -> dict:
    """For one unit: its labels -> states at the label. Each known call of the unit, and of every function that jumps
    to the label, is run on the original; the machine state is saved where the PC reaches the label (the frame its
    final pop takes off is on the stack), and kept when that call then returns cleanly."""
    work = tempfile.mkdtemp(dir=os.environ.get("SYNTH_TMP", "/dev/shm"), prefix="synth-")
    kept: Counter = Counter()
    try:
        funcs = os.path.join(work, "funcs.txt")
        open(funcs, "w").write("".join(f"{a:x}\n" for a in info["labels"].values()))
        at = {a: n for n, a in info["labels"].items()}
        for src, addr in info["from"].items():
            for folder in (os.path.join(snaps, src), os.path.join(out, "calls", src)):
                for path in (calls(folder) + synthetic(folder))[:40]:
                    if all(kept[n] >= KEEP for n in info["labels"]):
                        break
                    mine = os.path.join(work, "nested")
                    shutil.rmtree(mine, ignore_errors=True)
                    os.makedirs(mine)
                    if not trace([entry_state(*load(path), addr)], addr, work, funcs, mine, 1):
                        continue
                    for f in os.listdir(mine):
                        name = at[int(f.split("_")[1], 16)]
                        if kept[name] < KEEP:
                            d = os.path.join(out, "calls", name)
                            os.makedirs(d, exist_ok=True)
                            hdr, mem = load(os.path.join(mine, f))
                            hdr[17] = info["labels"][name]
                            save(os.path.join(d, f"snap_synth_{kept[name]}.bin"), hdr, mem)
                            kept[name] += 1
        # a second head (`f: mov r2, #0; b body; g: mov r2, #1; body:`) that no call runs into: the unit's own call
        # states with the PC at the label, when that returns to the caller with sp where it was (no frame is missing)
        heads = []
        for name, addr in info["labels"].items():
            for src in info["from"]:
                for path in (calls(os.path.join(snaps, src)) + synthetic(os.path.join(snaps, src)) if not kept[name] else [])[:KEEP]:
                    state = entry_state(*load(path), addr)
                    if trace([state], addr, work, funcs, os.path.join(work, "nested"), 1):
                        d = os.path.join(out, "calls", name)
                        os.makedirs(d, exist_ok=True)
                        save(os.path.join(d, f"snap_synth_{len(os.listdir(d))}.bin"), *state)
                        heads.append(name)
        for n in heads:
            kept[n] += 1
        return {"unit": unit, "kept": {n: kept[n] for n in info["labels"]}, "from": list(info["from"]),
                "heads": sorted(set(heads))}
    except Exception as e:   # noqa: BLE001  one unit's failure is a record
        return {"unit": unit, "kept": {n: kept[n] for n in info["labels"]}, "why": repr(e)[:200]}
    finally:
        shutil.rmtree(work, ignore_errors=True)


def entries(a: argparse.Namespace) -> None:
    import funcindex
    import claude_convert as cc
    out = os.path.abspath(a.out)
    os.makedirs(os.path.join(out, "calls"), exist_ok=True)
    units, bodies = funcindex.lifted_units(funcindex.LIFTED_DIR), lifted_bodies()
    plan_file = os.path.join(out, "entries_plan.json")
    if os.path.exists(plan_file):          # made where the converter runs; the runs need only the emulator
        work = json.load(open(plan_file))
    else:
        header = (ROOT / "cport/include/lifted.h").read_text()
        addr = {m[1]: int(m[2], 16) for m in re.finditer(r"^Next (\w+)\(void\); /\* ([0-9A-F]{8})", header, re.M)}
        work = {}
        for n in open(a.names).read().split():
            labels = [e for e in cc.extra_entries(n) if not (Path(a.snaps) / e).is_dir()]
            jump = [f for f, b in bodies.items() if f != n and set(b["jumps"]) & set(labels) and f in units]
            if labels:
                work[n] = {"labels": {e: addr[e] for e in labels}, "from": {f: units[f].lo for f in [n, *jump]}}
        json.dump(work, open(plan_file, "w"), indent=0)
        if a.plan_only:
            print(f"{len(work)} units, {sum(len(w['labels']) for w in work.values())} entry points without calls")
            return
    with futures.ProcessPoolExecutor(a.jobs) as ex:
        res = list(ex.map(entry_calls, work, work.values(), [a.snaps] * len(work), [out] * len(work)))
    json.dump(res, open(os.path.join(out, "entries.json"), "w"), indent=0)
    full = [r["unit"] for r in res if all(r["kept"].values())]
    print(f"{len(full)} of {len(res)} units have calls at every entry; "
          f"{sum(v > 0 for r in res for v in r['kept'].values())} of {sum(len(r['kept']) for r in res)} entry points")


def report(out: str) -> None:
    res = {}
    for l in open(os.path.join(out, "results.jsonl")):
        r = json.loads(l)
        res[r["name"]] = r
    ok = [r for r in res.values() if r["kept"]]
    blocks, cov = sum(r["blocks"] for r in ok), sum(r["covered"] for r in ok)
    print(f"{len(res)} functions tried, {len(ok)} with usable calls ({100 * len(ok) / max(1, len(res)):.0f}%); "
          f"blocks covered in those {cov} of {blocks} ({100 * cov / max(1, blocks):.0f}%), "
          f"{sum(r['covered'] == r['blocks'] for r in ok)} functions fully; calls kept {sum(r['kept'] for r in ok)}")
    print("kept calls by origin:", dict(sum((Counter(r.get("kept_kinds", {})) for r in ok), Counter())))
    print("without:", Counter(r.get("why", "?")[:60] for r in res.values() if not r["kept"]).most_common(6))


def _check(args: tuple) -> tuple[str, dict]:
    """The lifted function on the host against the original on mGBA, from each kept call (memory, registers, flags)."""
    import oracle
    name, out, unit, io, contract, difftest = args
    with tempfile.TemporaryDirectory(dir=os.environ.get("SYNTH_TMP", "/dev/shm"), prefix="synth-") as d:
        for path in synthetic(os.path.join(out, "calls", name)):
            hdr, mem = load(path)
            base = 0x40000 + 0x8000                      # as oracle.write_states: the I/O mGBA's --call-snaps shows
            for off in (0x200, 0x202, 0x208):
                mem[base + off:base + off + 2] = b"\0\0"
            mem[base + 0x58:base + 0x400] = io
            for lo, hi in ((0x10, 0x48), (0x4C, 0x50), (0x54, 0x58)):
                mem[base + lo:base + hi] = bytes(hi - lo)
            save(os.path.join(d, f"snap_{name}_{path.rsplit('_', 1)[1][:-4]}.bin"), hdr, mem)
        oracle.run_original(d)
        r = oracle.compare(d, [unit], None, contract, difftest)[name]
        if not r["ok"] and not r["fail"]:      # it unpacks graphics (more steps), or it meets a null object pointer
            oracle.run_original(d, 20 * MAX_STEPS)
            os.environ["ORACLE_LOW"] = "1"
            r = oracle.compare(d, [unit], None, contract, difftest)[name]
            del os.environ["ORACLE_LOW"]
        # what a BIOS call leaves in r0-r3 differs from the host's (tools/verify/oracle_triage.md); the function test
        # runs both sides on the host, so such a call is as good as a matching one
        bios = [e for e in r["explained"] if "differs the same way" in e and ": REG: " in e
                and all(re.match(r"r[0-3] lifted", x) for x in e.split(": REG: ", 1)[1].split("; "))]
        return name, {**{k: r[k] for k in ("ok", "fail", "ood", "why")}, "bios": len(bios)}


def check(out: str, jobs: int) -> None:
    sys.path.insert(0, str(ROOT / "tools" / "verify"))
    import oracle
    names = sorted(os.listdir(os.path.join(out, "calls")))
    units = {u[0]: u for u in oracle.units()}
    contract = os.path.join(out, "contract.txt")
    oracle.write_contract(contract, [units[n] for n in names if n in units])
    io = oracle.io_template(load(synthetic(os.path.join(out, "calls", names[0]))[0]))
    difftest = str(ROOT / "cport/build-wf-host/difftest")
    with futures.ProcessPoolExecutor(jobs) as ex:
        res = dict(ex.map(_check, [(n, out, units[n], io, contract, difftest) for n in names if n in units], chunksize=4))
    json.dump(res, open(os.path.join(out, "check.json"), "w"), indent=0)
    print(f"{len(res)} functions checked: {sum(r['ok'] > 0 and not r['fail'] for r in res.values())} match the original on "
          f"every compared call, {sum(r['fail'] > 0 for r in res.values())} differ, "
          f"{sum(not r['ok'] and not r['fail'] for r in res.values())} compared nothing; calls ok "
          f"{sum(r['ok'] for r in res.values())}, differ {sum(r['fail'] for r in res.values())}, out of domain "
          f"{sum(r['ood'] for r in res.values())}")


def install(out: str, names: list[str], store: Path) -> None:
    n = 0
    path = os.path.join(out, "check.json")
    checked = json.load(open(path)) if os.path.exists(path) else {}
    for name in names or sorted(os.listdir(os.path.join(out, "calls"))):
        dst = store / name
        if dst.exists() and calls(str(dst)):
            continue                                     # real calls are better: never mixed
        if name in checked and (checked[name]["fail"] or not checked[name]["ok"] and not checked[name].get("bios")):
            continue                                     # the lifted C cannot run them, or differs from the original
        dst.mkdir(exist_ok=True)
        for f in os.listdir(os.path.join(out, "calls", name)):
            shutil.copyfile(os.path.join(out, "calls", name, f), dst / f)
        n += 1
    print(f"{n} functions have synthetic calls in {store}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("plan")
    p.add_argument("out")
    p.add_argument("--names")
    p = sub.add_parser("run")
    p.add_argument("plan")
    p.add_argument("--snaps", required=True)
    p.add_argument("--out", required=True)
    p.add_argument("-j", "--jobs", type=int, default=5)
    p.add_argument("--names")
    p.add_argument("--rounds", type=int, default=6)
    p.add_argument("--neighbours", action="store_true")
    p.add_argument("--steps", type=int, default=12, help="passes: later ones take the nested entries of earlier ones")
    p = sub.add_parser("entries")
    p.add_argument("out")
    p.add_argument("--snaps", required=True)
    p.add_argument("--names")
    p.add_argument("--plan-only", action="store_true")
    p.add_argument("-j", "--jobs", type=int, default=5)
    p = sub.add_parser("fill")
    p.add_argument("out", nargs="?", default=str(FILL))
    p.add_argument("--snaps", default=str(SNAPSHOTS))
    p.add_argument("--names")
    p.add_argument("-j", "--jobs", type=int, default=5)
    p.add_argument("--rounds", type=int, default=FILL_ROUNDS)
    p = sub.add_parser("report")
    p.add_argument("out")
    p = sub.add_parser("check")
    p.add_argument("out")
    p.add_argument("-j", "--jobs", type=int, default=5)
    p = sub.add_parser("install")
    p.add_argument("out")
    p.add_argument("names", nargs="*")
    p.add_argument("--store", type=Path, default=ROOT / "build-snapshots")
    a = ap.parse_args()
    if a.cmd == "plan":
        plan(a.out, open(a.names).read().split() if a.names else None)
    elif a.cmd == "run":
        run(a)
    elif a.cmd == "check":
        check(a.out, a.jobs)
    elif a.cmd == "entries":
        entries(a)
    elif a.cmd == "fill":
        fill(a)
    elif a.cmd == "report":
        report(a.out)
    else:
        install(a.out, a.names, a.store)


if __name__ == "__main__":
    main()
