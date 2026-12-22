#!/usr/bin/env bash
# soundcheck.sh ROM [TRACE [G1,G2,...]]
#
# Does ROM play the music the original plays? The lockstep digests hold the picture only, so a port with no
# sound at all passes every route (sound_setM4AControl_814EE2C, silent from batch 21 to c67cb7547). This
# replays TRACE (default battles1) on both ROMs and compares the m4a driver at each game frame G:
#   - the driver's lock word (SoundInfo.ident): the mixer runs only while it is the idle value;
#   - the song each of the 32 music players has loaded, and whether it is playing;
#   - over all the frames together, how loud the mixed PCM buffers are: within a factor of 2 of the original
#     (the samples themselves depend on the hardware frame and differ).
# Exit status: 0 the same, 1 different, 2 usage. tools/verify/suite.sh runs it with the battles1 route.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
. "$ROOT/tools/common.sh"
[ $# -ge 1 ] && [ -f "$1" ] || { sed -n '2,/^set -euo/p' "$0" | sed '$d' | sed 's/^# \{0,1\}//' >&2; exit 2; }
ROM=$(realpath "$1"); TRACE=${2:-$TRACES/battles1.trace}; AT=${3:-1500,3000,6000,9000,11500,13000,14500,16500}
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
LAST=${AT##*,}
replay() {   # ROM PREFIX
  # shellcheck disable=SC2046  (poke_args prints words)
  "$MGBA_RUN" "$1" --frames $((LAST * 3)) --bios "$GBA_BIOS" --input "$TRACE" --game-frame-addr "$GAME_FRAME_ADDR" \
      $(poke_args "$1" "$TRACE") --until-game-frame $((LAST + 2)) --dump-mem-at-when "$AT" "$2" --quiet > "$2.log" 2>&1
}
replay "$ORIG_ROM" "$TMP/orig" & replay "$ROM" "$TMP/port" & wait
python3 - "$TMP" "$AT" "$ORIG_ROM" <<'PY'
import struct, sys
tmp, at, rom = sys.argv[1], [int(x) for x in sys.argv[2].split(",")], open(sys.argv[3], "rb").read()
IWRAM, EWRAM, TABLE, PLAYERS = 0x03000000, 0x02000000, 0x158278, 32          # gMPlayTable, m4aSoundInit's count
SOUND_INFO, PCM, PCM_SIZE = 0x030045C0, 0x350, 0xC60                           # iSoundInfo; two PCM channels
players = [struct.unpack_from("<I", rom, TABLE + 12 * i)[0] for i in range(PLAYERS)]
bad, loud = [], {"orig": 0, "port": 0}
def state(who, g):
    iw, ew = (open(f"{tmp}/{who}_{g}.{r}.bin", "rb").read() for r in ("iwram", "ewram"))
    def word(a):
        m, b = (iw, IWRAM) if a >= IWRAM else (ew, EWRAM)
        return struct.unpack_from("<I", m, a - b)[0]
    o = SOUND_INFO - IWRAM + PCM
    loud[who] += sum(abs(v - 256 if v > 127 else v) for v in iw[o:o + PCM_SIZE])
    songs = [(word(p), word(p + 4) >> 31) for p in players]                  # songHeader, the paused bit of status
    return word(SOUND_INFO), songs
for g in at:
    (oi, os_), (pi, ps) = state("orig", g), state("port", g)
    if oi != pi:
        bad.append(f"frame {g}: the driver's lock word is {pi:#010x}, the original's {oi:#010x}")
    for i, (a, b) in enumerate(zip(os_, ps)):
        if a != b:
            bad.append(f"frame {g}: player {i} has song {b[0]:#010x} (paused {b[1]}), the original {a[0]:#010x} (paused {a[1]})")
if not loud["orig"] / 2 <= loud["port"] <= loud["orig"] * 2:
    bad.append(f"the mixed sound is {loud['port'] / max(1, loud['orig']):.2f} times as loud as the original's")
for b in bad[:8]:
    print("sound:", b)
print(f"{'FAIL' if bad else 'OK'}: sound at {len(at)} frames, {len(bad)} differences, loudness {loud['port'] / max(1, loud['orig']):.2f} of the original")
sys.exit(1 if bad else 0)
PY
