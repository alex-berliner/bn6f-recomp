#!/usr/bin/env bash
# Host stack high-water marks of a C-port ROM after playing a trace.
#   tools/stackuse.sh ROM TRACE GAME_FRAMES
# boot.c paints the host stack (__bss_end..__sys_stack_top; the main loop and
# interrupt handlers share it) with 0xA5A5A5A5 and the BIOS's IRQ-mode entry
# frame (__sys_stack_top..__irq_stack_top) with 0x5A5A5A5A.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
. "$ROOT/tools/common.sh"
ROM=$1 TRACE=$2 N=$3
TMP=$(mktemp -d)
"$MGBA_RUN" "$ROM" --quiet --frames $((N * 3)) --bios "$GBA_BIOS" \
  --input "$TRACE" --game-frame-addr "$GAME_FRAME_ADDR" --until-game-frame "$N" --dump-ram "$TMP/ram" $(poke_args "$ROM" "$TRACE") >/dev/null
python3 "$ROOT/tools/stack_room.py" "$ROM" "$TMP/ram.iwram.bin"
rm -rf "$TMP"
