#!/usr/bin/env python3
"""Probes of a built scenario on the original ROM (run with tools/wf/.venv/bin/python; a state at `from` is made if missing):

  chip_probe.py used NAME              the chips the battle really used: (chip id word, count) at the entries of
                                       battle_chipEffectDispatcher_80109A4 called from somethingWriteChipParams_80126E4 (lr 0x0801270B);
                                       0x185 is the error chip the custom screen puts in place of a chip the save does not own
  chip_probe.py entries NAME ADDR      the entries of the function at ADDR: count, r0 and lr of each distinct call
  chip_probe.py watch NAME ADDR LEN    ADDR..ADDR+LEN as it changes, per game frame (e.g. 0x020364C0 12: the custom screen's state block,
                                       byte 0 and 1 = 4 4 while it takes input, byte 8 = chips selected; 0x0203CDB0 60: the draw pile;
                                       0x020367E0 4: the per-battle count of standard, mega and giga chips taken)
  chip_probe.py pile NAME              the draw pile as chip names at each change ('--' = a slot the confirm took)"""
from __future__ import annotations

import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools", "wf"))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from wf.routes import route_named                                           # noqa: E402
from wf.tools import intervene as it                                        # noqa: E402
from wf.tools import scenario as sc                                         # noqa: E402
from wf.types import RouteName                                              # noqa: E402


def run(name: str, extra: list[str], cwd: str | None = None) -> str:
    scenario = sc.load_scenario(sc.SCENARIOS / f"{name}.toml")
    route = route_named(RouteName(scenario.name))
    first, last = int(scenario.from_frame), int(scenario.to)
    mgba_run, bios = it._resolve_mgba_run(), it._resolve_game_bios()
    sc._save_state(route, first, mgba_run, bios)
    cmd = [str(mgba_run), str(it._origin_rom()), "--quiet", "--frames", str((last - first) * 3 + 1000), "--bios", str(bios),
           "--input", str(route.trace), "--game-frame-addr", it._game_frame_addr(), "--load-state", str(it.state_path_at(route, first)),
           "--resume-game-frame", str(first), "--until-game-frame", str(last + 8)] + extra + it.replay_flags(route)
    return subprocess.run(cmd, capture_output=True, text=True, cwd=cwd, check=False).stdout


def watch(name: str, addr: str, length: str) -> list[tuple[int, list[int]]]:
    out, last, rows = run(name, ["--watch", addr, length]), None, []
    for line in out.splitlines():
        match = re.match(r"watch game=(\d+) hw=\d+ (.*)", line)
        if match and match.group(2) != last:
            last = match.group(2)
            rows.append((int(match.group(1)), [int(b, 16) for b in last.split()]))
    return rows


def main() -> None:
    import never_run_roots as nrr                                           # noqa: PLC0415
    names = {cid: n for cid, n, _f, _s in nrr.chip_table()}
    if len(sys.argv) == 3 and sys.argv[1] == "used":
        scenario = sc.load_scenario(sc.SCENARIOS / f"{sys.argv[2]}.toml")
        with tempfile.TemporaryDirectory() as tmp:
            out = run(sys.argv[2], ["--profile-game", "0", str(scenario.to), "--count-entry", "0x080109A4"], cwd=tmp)
        for line in out.splitlines():
            match = re.match(r"count\s+(\d+) r0=([0-9a-f]+) lr=0801270b", line)
            if match:
                chip = int(match.group(2), 16) & 0x1FF
                print(f"{int(match.group(2), 16):#06x} {names.get(chip, '?'):12s} x{match.group(1)}")
    elif len(sys.argv) == 4 and sys.argv[1] == "entries":
        scenario = sc.load_scenario(sc.SCENARIOS / f"{sys.argv[2]}.toml")
        with tempfile.TemporaryDirectory() as tmp:
            print(run(sys.argv[2], ["--profile-game", "0", str(scenario.to), "--count-entry", sys.argv[3]], cwd=tmp))
    elif len(sys.argv) == 5 and sys.argv[1] == "watch":
        for frame, data in watch(sys.argv[2], sys.argv[3], sys.argv[4]):
            print(frame, " ".join(f"{b:02x}" for b in data))
    elif len(sys.argv) == 3 and sys.argv[1] == "pile":
        for frame, data in watch(sys.argv[2], "0x0203CDB0", "60"):
            words = [data[i] | data[i + 1] << 8 for i in range(0, len(data) - 1, 2)]
            print(frame, " ".join("--" if w == 0xFFFF else names.get(w & 0x1FF, "?") for w in words[:10]))
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
