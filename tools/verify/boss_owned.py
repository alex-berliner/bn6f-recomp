#!/usr/bin/env python3
"""Which chips the player can use in each boss battle of tools/traces/battles.tsv.

  tools/verify/boss_owned.py dump SECTION [WORKDIR]   replay a beastsp section (or other route) on the original and dump
                                                      EWRAM at the folder frame of each of its boss battles (run on the spare box)
  tools/verify/boss_owned.py tsv WORKDIR              write the table from the dumps of all sections: boss_owned.tsv

The custom screen replaces a chip the save does not own with an error chip (0x185) when the selection is confirmed:
tooManyGigasMegasAntiCheatHappensHere_800B022 -> validateChipCode_8006EE8 -> encryption_testPack_8006E84 compare the
obfuscated copy byte_20008A0[id] ^ 0x81 with the live pack byte at 0x02004C20 + id. A chip is usable when they agree. A
scenario that pokes only eBattleFolder can therefore fire only the chips its base battle's save owns; this table is that set
(one row per boss battle: route, folder frame, count, bitmap: hex, bit i = chip id i usable)."""
from __future__ import annotations

import glob
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
TRACES = os.path.join(ROOT, "tools", "traces")   # the data stays there
TSV = os.path.join(TRACES, "boss_owned.tsv")
BATTLES = os.path.join(TRACES, "battles.tsv")
LIVE, OBFUSCATED, NCHIPS = 0x4C20, 0x8A0, 412          # EWRAM offsets of 0x02004C20 and 0x020008A0


def boss_folder_frames(section: str) -> list[int]:
    frames = []
    for line in open(BATTLES):
        row = line.rstrip("\n").split("\t")
        if row[0] == section and len(row) > 8 and row[8] == "boss=1":
            frames.append(int(row[6]))
    return frames


def dump(section: str, workdir: str) -> None:
    sys.path.insert(0, os.path.join(ROOT, "tools", "wf"))
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    from wf.routes import route_named                                        # noqa: PLC0415
    from wf.tools import intervene as it                                     # noqa: PLC0415
    from wf.types import RouteName                                           # noqa: PLC0415
    route = route_named(RouteName(section))
    frames = boss_folder_frames(section)
    out = os.path.join(workdir, section)
    os.makedirs(out, exist_ok=True)
    last = max(frames) + 2
    cmd = [str(it._resolve_mgba_run()), str(it._origin_rom()), "--quiet", "--frames", str(last * 3 + 1000),
           "--bios", str(it._resolve_game_bios()), "--input", str(route.trace), "--game-frame-addr", it._game_frame_addr(),
           "--until-game-frame", str(last), "--dump-mem-at-when", ",".join(map(str, frames)), out + "/d"] + it.replay_flags(route)
    done = subprocess.run(cmd, capture_output=True, text=True, check=False)
    print(section, done.returncode, frames)


def usable_bitmap(ewram: bytes) -> int:
    bits = 0
    for chip in range(NCHIPS):
        if ewram[OBFUSCATED + chip] ^ 0x81 == ewram[LIVE + chip]:
            bits |= 1 << chip
    return bits


def tsv(workdir: str) -> None:
    rows = []
    for path in sorted(glob.glob(os.path.join(workdir, "*", "d_*.ewram.bin"))):
        section = path.split("/")[-2]
        frame = int(re.search(r"d_(\d+)\.", path).group(1))
        rows.append((section, frame, usable_bitmap(open(path, "rb").read())))
    rows.sort(key=lambda r: (r[0], r[1]))
    with open(TSV, "w") as handle:
        handle.write("# Usable chips per boss battle (why: the module comment of tools/verify/boss_owned.py)\n")
        handle.write("# Made by tools/verify/boss_owned.py (dump per section on the spare box, then tsv). Columns: route, folder_frame "
                     "(battles.tsv), usable (count), bitmap (hex, bit i = chip id i; i < 412)\n")
        for section, frame, bits in rows:
            handle.write(f"{section}\t{frame}\t{bin(bits).count('1')}\t{bits:x}\n")
    print(TSV, len(rows), "rows")


def usable(route: str, folder_frame: int) -> set[int]:
    for line in open(TSV):
        if line.startswith("#"):
            continue
        row = line.rstrip("\n").split("\t")
        if row[0] == route and int(row[1]) == folder_frame:
            bits = int(row[3], 16)
            return {chip for chip in range(NCHIPS) if bits >> chip & 1}
    raise SystemExit(f"no row for {route} {folder_frame} in {TSV}")


if __name__ == "__main__":
    if len(sys.argv) >= 3 and sys.argv[1] == "dump":
        dump(sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else os.path.join(ROOT, "build", "boss-owned"))
    elif len(sys.argv) == 3 and sys.argv[1] == "tsv":
        tsv(sys.argv[2])
    else:
        sys.exit(__doc__)
