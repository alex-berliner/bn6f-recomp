#!/usr/bin/env bash
# capture.sh OUTDIR TRACE G0 G1 N FUNC...: run the original ROM over game
# frames G0..G1 of TRACE and save the entry and exit machine state of the
# first N calls of each FUNC (ROM or IWRAM functions), as OUTDIR/FUNC/snap_*.bin
# (+ .exit.bin): the inputs for checking candidate conversions.
# KEEP_INTERRUPTED=1: also keep the entry of calls an interrupt arrived in
# (no .exit.bin); long functions are nearly always interrupted, and difftest
# -S and the CPU oracle need only the entry.
# A route with checkpoints (CHECKPOINTS/ROUTE, tools/import_route.py) starts from the last one at or
# before G0. START_STATE=FILE START_FRAME=G (G <= G0): start from that saved state of the same replay instead
# (wf capture passes the route's cached states, build/intervene/states). The replay is the one
# tools/verify/suite.sh makes of the original: the trace with its .sav and .poke (poke_args), from frame 0 or
# from a state of that run. SNAP_TAG=TAG: name the calls snap_TAG_N.bin (default: the trace's name).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
. "$ROOT/tools/common.sh"
OUT=$(realpath -m "$1"); TRACE=$(realpath "$2"); G0=$3; G1=$4; N=$5; shift 5
ORIG="$ORIG_ROM"
RAW=$(mktemp -d)
trap 'rm -rf "$RAW"' EXIT   # snapshots are large: never leave them behind
declare -A NAME
arm-none-eabi-nm "$ORIG_ELF" > "$RAW/syms.txt"
for f in "$@"; do
  a=$(awk -v n="$f" '$3==n{print $1}' "$RAW/syms.txt" | head -n 1)
  # a lifter-made unit with no ELF symbol (SoundMainRAM_iwram_0300570C: code copied to IWRAM) is named by its address
  if [ -z "$a" ] && [[ $f =~ _(0[23][0-9A-Fa-f]{6})$ ]]; then a=${BASH_REMATCH[1]}; fi
  [ -n "$a" ] || { echo "no symbol $f" >&2; continue; }
  echo "$a" >> "$RAW/funcs.txt"
  NAME[$(printf '%08x' $((16#$a & ~1)))]=$f
done
mkdir -p "$RAW/snaps"
route=$(basename "$TRACE" .trace)
# A long route has checkpoints (tools/import_route.py): start from the last one at or before G0.
resume=()
if [ -n "${START_STATE:-}" ]; then
  [ "${START_FRAME:?START_STATE needs START_FRAME}" -le "$G0" ] || { echo "START_FRAME $START_FRAME is after G0 $G0" >&2; exit 2; }
  resume=(--load-state "$START_STATE" --resume-game-frame "$START_FRAME")
fi
for st in "$CHECKPOINTS/$route/${route}"_*.state; do
  [ -e "$st" ] && [ -z "${START_STATE:-}" ] || continue
  g=${st##*_}; g=$((10#${g%.state}))
  if [ "$g" -le "$G0" ]; then resume=(--load-state "$st" --resume-game-frame "$g"); fi
done
"$MGBA_RUN" "$ORIG" --quiet --frames $(( G1 * 3 )) --bios "$GBA_BIOS" \
  --input "$TRACE" --game-frame-addr "$GAME_FRAME_ADDR" "${resume[@]}" --profile-game "$G0" "$G1" \
  ${KEEP_INTERRUPTED:+--snap-keep-interrupted} \
  --snap-funcs "$RAW/funcs.txt" "$RAW/snaps" "$N" $(poke_args "$ORIG" "$TRACE") > /dev/null
tag=${SNAP_TAG:-$route}   # the calls are saved as snap_TAG_N.bin; captures of a route's windows each have their own
for f in "$RAW"/snaps/snap_*.bin; do
  [ -e "$f" ] || continue
  case "$f" in *.exit.bin) continue ;; esac
  b=${f##*/}; b=${b%.bin}; id=${b#snap_}; addr=${id%_*}; n=${id#*_}   # no forks: tens of thousands of files
  fn=${NAME[$addr]:-}
  [ -n "$fn" ] || continue
  # without KEEP_INTERRUPTED only calls with an exit are kept (mgba_run removed the rest)
  [ -e "$RAW/snaps/$b.exit.bin" ] || [ -n "${KEEP_INTERRUPTED:-}" ] || continue
  [ -d "$OUT/$fn" ] || mkdir -p "$OUT/$fn"
  mv "$f" "$OUT/$fn/snap_${tag}_$n.bin"
  if [ -e "$RAW/snaps/$b.exit.bin" ]; then mv "$RAW/snaps/$b.exit.bin" "$OUT/$fn/snap_${tag}_$n.exit.bin"; fi
done
for f in "$@"; do
  calls=$(ls "$OUT/$f"/snap_*.bin 2>/dev/null | grep -vc '\.exit\.bin$' || true)
  echo "$f: $calls calls"
done
