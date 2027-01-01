#!/usr/bin/env python3
"""Test calls written by hand for a branch that tools/synth_calls.py fill does not find: an own call of the function, edited.

  tools/branch_calls.py measure NAME...     what all stored calls of NAME together do not reach (and its record in results.jsonl)
  tools/branch_calls.py show NAME...        the same, with the assembly (missing outcomes marked) and the call that comes nearest
  tools/branch_calls.py asm NAME...         the assembly alone: a callee whose result a branch needs
  tools/branch_calls.py add FILE [NAME...]  make the calls FILE describes and keep each that reaches something new

FILE has one call per line: NAME <tab> BASE <tab> EDITS <tab> WHY. BASE is `*` (every own call is tried) or the name of one, as
snap_fill_3; OTHER/* takes the calls of the function OTHER, with the PC at NAME. EDITS are Python statements over the entry state (`\\n` starts a new line):
  r0 = 5; b[r5 + 0x24] = 3; h[0x02001234] = 7; w[w[r5 + 0x58] + 0x10] = 0         b, h, w: byte, halfword, word of RAM (ROM: read only)
  set_flag(0x1709); clear_flag(0x1709)                                              an event flag
  every_slot_used()                                                                 the next spawn of a battle object fails
Every name of bn6f is a number there: an address (eLinkState) or an offset (w[r5 + oBattleObject_AIDataPtr]).
The original's code runs each edited state in the emulator, under the rules of `fill`: it has to return to its caller, without a misaligned
or open-bus load. A state is kept only if the original then takes a block or a branch outcome that no stored call takes. A handler called through a
table is no branch outcome of the caller, so a WHY that starts with `table entry` keeps one state that returns (2027-01-01: a renderer without six
of its handlers passed the function test, and 40 routes failed). It is stored beside the
others as build-snapshots-fill/calls/NAME/snap_fill_N.bin, so tools/convert/farm.py, retest.py and tree.py need nothing new.
"""
from __future__ import annotations

import argparse
import functools
import json
import random
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import synth_calls as sc  # noqa: E402

State = tuple[list[int], bytearray]
LINES = re.compile(r"^\s*/\* ([0-9A-F]{8}): (.*?) \*/\s*$")


class Ram:
    """The memory of an entry state, read and written in units of SIZE bytes; ROM can be read."""

    def __init__(self, mem: bytearray, size: int):
        self.mem, self.size = mem, size

    def __getitem__(self, a: int) -> int:
        if 0x08000000 <= a < 0x0A000000:
            return int.from_bytes(sc.rom_bytes()[a - 0x08000000:][:self.size], "little")
        k = self.place(a)
        return int.from_bytes(self.mem[k:k + self.size], "little")

    def __setitem__(self, a: int, v: int) -> None:
        k = self.place(a)
        self.mem[k:k + self.size] = (v & (1 << 8 * self.size) - 1).to_bytes(self.size, "little")

    def place(self, a: int) -> int:
        k = sc.offset(a)
        if k is None or a % self.size:
            raise ValueError(f"{a:#x} is no {self.size}-byte place in RAM")
        return k


@functools.cache
def symbols() -> dict[str, int]:
    """The addresses and the structure offsets bn6f names."""
    rows = subprocess.run([shutil.which("arm-none-eabi-nm") or str(Path.home() / "arm13/usr/bin/arm-none-eabi-nm"), str(ROOT / "bn6f/bn6f.elf")],
                          capture_output=True, text=True, check=True, timeout=60).stdout.splitlines()
    return {r[2]: int(r[0], 16) for line in rows if len(r := line.split()) == 3}


class Names(dict):
    """The variables of the edits; a name that is none is bn6f's."""

    def __missing__(self, name: str) -> int:
        return symbols()[name]


def edited(state: State, edits: str) -> State:
    """A copy of STATE with EDITS made. The place of a name the statements set and that is no register is lost: a helper variable."""
    hdr, mem = list(state[0]), bytearray(state[1])

    def every_slot_used() -> None:
        mem[:] = sc.no_free_slot(mem)

    def flag(n: int, on: bool) -> None:                              # as TestEventFlag finds it: through the toolkit
        k = sc.offset(names["w"][names["r10"] + symbols()["oToolkit_EventFlagsPtr"]] + (n >> 3))
        assert k is not None
        mem[k] = mem[k] & ~(0x80 >> (n & 7)) | (0x80 >> (n & 7) if on else 0)

    names = Names({"b": Ram(mem, 1), "h": Ram(mem, 2), "w": Ram(mem, 4), "every_slot_used": every_slot_used,
                   "set_flag": lambda n: flag(n, True), "clear_flag": lambda n: flag(n, False),
             **{f"r{k}": hdr[2 + k] for k in range(13)}, "sp": hdr[15]})
    exec(edits, {"__builtins__": {"range": range, "len": len}}, names)      # noqa: S102  the project's own file
    for k in range(13):
        hdr[2 + k] = names[f"r{k}"] & 0xFFFFFFFF
    hdr[15] = names["sp"]
    return hdr, mem


def label(g) -> str:
    return hex(g) if isinstance(g, int) else f"{g[0]} {g[1]:#x}"


def fault(folder: Path, k: int) -> str:
    """Why the emulator's run of state K does not count (synth_calls.trace)."""
    cov, bus = folder / f"snap_{k}.cov", folder / f"snap_{k}.bus"
    if not cov.exists():
        return "does not return"
    bad = cov.read_text().split("\n")[2:3]
    return " ".join([*bad, *(bus.read_text().split("\n")[:2] if bus.exists() else [])])[:160]


class Calls:
    """The stored calls of one function, run on the original."""

    def __init__(self, name: str):
        self.name, self.t = name, sc._all_targets()[name]
        self.want = sc.goals(self.t)
        self.steps = sc.MAX_STEPS
        self.faults: dict[int, str] = {}
        self.runs_of_last: dict[int, dict] = {}
        here = sc.SNAPSHOTS / name
        filled = sorted((sc.FILL / "calls" / name).glob("snap_fill_*.bin"))
        self.paths = [Path(p) for p in sc.calls(str(here)) + sc.synthetic(str(here))] + filled
        self.states = [sc.entry_state(*sc.load(str(p)), self.t["addr"]) for p in self.paths]
        self.runs = self.run(self.states)
        if not self.runs:                                            # it unpacks graphics
            self.steps = sc.SLOW_STEPS
            self.runs = self.run(self.states[:6])
        elif late := [k for k, f in self.faults.items() if f == "does not return"][-sc.STEER_LONG:]:
            self.runs |= {late[k]: r for k, r in self.run([self.states[k] for k in late], sc.SLOW_STEPS).items()}
        if not self.runs:                                            # an argument register that points into the free stack
            free = [(sc.scramble(h, set(self.t["contract"]), random.Random(0)), m) for h, m in self.states]
            self.runs = self.run(free)
        self.covered = set().union(*(sc.reached(r, self.want) for r in self.runs.values())) if self.runs else set()

    def run(self, states: list[State], steps: int = 0) -> dict[int, dict]:
        """The runs of STATES that return cleanly; why the others do not is in self.faults."""
        self.faults = {}
        work = tempfile.mkdtemp(dir="/dev/shm", prefix="branch-")
        try:
            Path(work, "funcs.txt").write_text("0\n")
            out = {}
            for k in range(0, len(states), 40):
                part = [sc.returning(s, self.t.get("frame", 0)) for s in states[k:k + 40]]
                got = sc.trace(part, self.t["addr"], work, f"{work}/funcs.txt", work, most=0, steps=steps or self.steps, null=True,
                               misaligned=self.name in sc.MISALIGNED)
                out |= {k + i: r for i, r in got.items()}
                self.faults |= {k + i: fault(Path(work, "in"), i) for i in range(len(part)) if i not in got}
            return out
        finally:
            shutil.rmtree(work, ignore_errors=True)

    @property
    def missing(self) -> list[str]:
        return sorted(label(g) for g in self.want - self.covered)

    def record(self) -> dict:
        """The record of `fill` for the calls as they are now, for model_tasks.py coverage."""
        r = {"name": self.name, "blocks": len(self.want), "own": len(self.paths), "own_ok": len(self.runs), "kept": 0, "covered": len(self.covered),
             "missing": self.missing[:20]}
        if not self.runs:
            r["why"] = "no own call the emulator returns from cleanly"
        with (sc.FILL / "results.jsonl").open("a") as f:
            f.write(json.dumps(r) + "\n")
        return r

    def add(self, base: str, edits: str, table_entry: bool = False) -> tuple[list[str], list[str], str]:
        """(stored files, what they newly reach, what went wrong). The edited calls that add most are kept, until none adds anything."""
        if "/" in base:                                              # calls of a function that runs into this one, taken here
            other = Calls(base.split("/")[0])
            picked = [(p, sc.entry_state(*s, self.t["addr"])) for p, s in zip(other.paths, other.states) if base.split("/")[1] in ("*", p.stem)]
        else:
            picked = [(p, s) for p, s in zip(self.paths, self.states) if base in ("*", p.stem)]
        states, why = [], ""
        for _, s in picked:
            try:
                states.append(edited(s, edits))
            except ValueError as e:                                  # a null pointer in this base
                why = str(e)
        if not states:
            return [], [], why or f"no call {base}"
        inputs = set(self.t["contract"])
        got = self.run([(sc.scramble(h, inputs, random.Random(k)), m) for k, (h, m) in enumerate(states)])
        if got:
            states = [(sc.scramble(h, inputs, random.Random(k)), m) for k, (h, m) in enumerate(states)]
        else:                                                        # it reads more than its contract says
            got = self.run(states)
        if self.faults and self.steps < sc.SLOW_STEPS and not any(sc.reached(r, self.want) - self.covered for r in got.values()):      # longer than most
            late, faults = [k for k, f in self.faults.items() if f == "does not return"][:sc.STEER_LONG], self.faults
            got |= {late[k]: r for k, r in self.run([states[k] for k in late], sc.SLOW_STEPS).items()}
            self.faults = {k: f for k, f in faults.items() if k not in got}
        self.runs_of_last = dict(got)
        files, new = [], []
        while got:
            k = max(got, key=lambda k: len(sc.reached(got[k], self.want) - self.covered))
            more = sc.reached(got[k], self.want) - self.covered
            if not more:
                break
            files.append(self.store(states[k]))
            new += sorted(map(label, more))
            self.covered |= more
            self.runs[len(self.states) - 1] = got.pop(k)
        if table_entry and not files and got:
            return [self.store(states[min(got)])], ["a table entry"], ""
        why = ""
        if not files and self.runs_of_last:
            r = next(iter(self.runs_of_last.values()))
            own = dict.fromkeys(f"{x:x}:{n}={v:x}" for x, n, v, mine in r["loads"] if mine and x < 0x08000000)
            why = " loads " + " ".join([*own][-14:])
        faults = "; ".join(list(dict.fromkeys(self.faults.values()))[:3])
        return files, new, "" if files else f"{len(states)} states, {len(self.runs_of_last)} return cleanly and show nothing new; the others: {faults or 'none'}{why}"

    def store(self, state: State) -> str:
        d = sc.own_folder(sc.FILL / "calls" / self.name)
        k = next(k for k in range(1 << 20) if not (d / f"snap_fill_{k}.bin").exists())
        sc.save(str(d / f"snap_fill_{k}.bin"), *state)
        self.paths.append(d / f"snap_fill_{k}.bin")
        self.states.append(state)
        return f"snap_fill_{k}"


def assembly(entry: int) -> list[tuple[int, str]]:
    """The instructions of the unit that holds ENTRY, from the comments of the lifted C."""
    want, out = f"/* {entry:08X}: ", []
    for path in sorted((ROOT / "cport/src/lifted").glob("*.c")):
        text = path.read_text()
        if (k := text.find(want)) < 0:
            continue
        lo, hi = text.rfind("\n}\n", 0, k), text.find("\n}\n", k)
        out = [(int(m[1], 16), m[2]) for line in text[lo:hi].splitlines() if (m := LINES.match(line))]
        break
    return out


def show(c: Calls, most: int = 70) -> str:
    left = c.want - c.covered
    marks: dict[int, str] = {}
    for g in left:
        a = g if isinstance(g, int) else g[1]
        marks[a] = marks.get(a, "") + ("B" if isinstance(g, int) else g[0][0].upper())
    code = assembly(c.t["addr"])
    lines = [f"== {c.name} inputs {' '.join(c.t['contract'])}; {len(c.runs)} of {len(c.paths)} calls run; {len(left)} of {len(c.want)} missing"]
    at = [k for k, (a, _) in enumerate(code) if a in marks]
    for k, (a, text) in enumerate(code):
        if len(code) <= most or any(-24 <= k - i <= 8 for i in at):
            lines.append(f"{marks.get(a, ''):3}{a & 0xFFFFFF:06x} {text}")
    if not c.runs:
        lines += [f"no call returns cleanly: {f}" for f in list(dict.fromkeys(c.faults.values()))[:3]]
    if c.runs:
        conds = {g[1] for g in left if not isinstance(g, int)}
        k = max(c.runs, key=lambda k: (len(conds & c.runs[k]["pcs"]), -c.runs[k]["steps"]))
        run, hdr = c.runs[k], c.states[k][0]
        lines.append(f"base {c.paths[k].stem} (comes to {len(conds & run['pcs'])} of {len(conds)}): "
                     + " ".join(f"{r}={hdr[2 + int(r[1:])]:x}" for r in c.t["inputs"]))
        own = [f"{a:x}:{size}={v:x}" for a, size, v, mine in run["loads"] if mine and a < 0x08000000]
        lines.append("  loads " + " ".join(dict.fromkeys(own[:40])))
    return "\n".join(lines)


def cmd_add(a: argparse.Namespace) -> int:
    calls: dict[str, Calls] = {}
    bad = 0
    for line in Path(a.file).read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        name, base, edits, why = line.split("\t")
        if a.names and name not in a.names or not why:
            continue
        c = calls.get(name) or calls.setdefault(name, Calls(name))
        table_entry = why.startswith("table entry")
        if not c.want - c.covered and not table_entry:
            continue
        files, new, wrong = c.add(base, edits.replace("\\n", "\n"), table_entry)
        bad += not files
        print(name, f"{' '.join(files)}: {', '.join(new)}" if files else f"KEPT NOTHING ({wrong}): {edits}", flush=True)
    for c in calls.values():
        c.record()
        print(c.name, "LEFT " + ", ".join(c.missing) if c.missing else "complete")
    return bad


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    for cmd in ("measure", "show", "asm"):
        p = sub.add_parser(cmd)
        p.add_argument("names", nargs="+")
        p.add_argument("--most", type=int, default=45, help="asm: instructions printed per function")
    p = sub.add_parser("add")
    p.add_argument("file")
    p.add_argument("names", nargs="*")
    a = ap.parse_args()
    if a.cmd == "add":
        return cmd_add(a) > 0
    for name in a.names:
        if a.cmd == "asm":
            print(f"== {name}")
            print("\n".join(f"{x & 0xFFFFFF:06x} {text}" for x, text in assembly(sc._all_targets()[name]["addr"])[:a.most]) if name in sc._all_targets() else "  not lifted")
            continue
        if name not in sc._all_targets():
            print(name, "is no function of the lifted code")
            continue
        c = Calls(name)
        if a.cmd == "show":
            print(show(c))
        else:
            c.record()
            print(name, f"{len(c.covered)} of {len(c.want)}", ", ".join(c.missing) if c.runs else "no own call runs", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
