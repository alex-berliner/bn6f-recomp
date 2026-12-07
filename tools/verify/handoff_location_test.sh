#!/usr/bin/env bash
# handoff_location_test.sh [--route R] ROM DIR1 DIR2 DIR3...
#
# Regression check that a lockstep result depends only on the ROM's bytes, not on where the ROM
# file sits. Copies ROM (and its .elf, which poke_args reads) into each DIR, runs tools/verify/suite.sh
# --routes R (default scn_vm_1, a scenario that hands the original's state, its save memory
# included, to the port) on each copy, and compares: each copy's exit status and result line,
# that mgba_run restored the save memory, and the port's digests and end-of-section save
# (work/R/port.txt, port.txt.sav). Exit 0 when every copy passed with identical results.
#
# The bug it guards (docs/PROCESS.md, "The handoff save"): mgba_run built without libmgba's
# flags.h read core->savedataRestore from the wrong offset, so the handoff's save restore
# "failed" or "succeeded" by the ROM's path, and a failure corrupted the save memory.
# Use at least three DIRs, one of them a cport/build-* directory outside the repo.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
ROUTE=scn_vm_1
if [ "${1:-}" = --route ]; then ROUTE=$2; shift 2; fi
[ $# -ge 4 ] || { sed -n '2,/^set -euo/p' "$0" | sed '$d' | sed 's/^# \{0,1\}//' >&2; exit 2; }
ROM=$(realpath "$1"); shift
ELF=${ROM%.gba}.elf
[ -f "$ELF" ] || { echo "handoff_location_test: no $ELF next to the ROM" >&2; exit 2; }
OUT=$(mktemp -d)
i=0 fail=0
for d in "$@"; do
  i=$((i + 1))
  mkdir -p "$d"
  cp "$ROM" "$d/bn6f_lifted.gba"
  cp "$ELF" "$d/bn6f_lifted.elf"
  st=0
  "$ROOT/tools/verify/suite.sh" -j 1 --routes "$ROUTE" --out "$OUT/$i" "$d/bn6f_lifted.gba" > "$OUT/$i.suite" 2>&1 || st=$?
  restored=$(grep -c "save restored" "$OUT/$i/$ROUTE.log" || true)
  printf '%s\texit %s\trestored %s\t%s\n' "$d" "$st" "$restored" "$(cut -f3 "$OUT/$i/summary.tsv")"
  [ "$st" = 0 ] && [ "$restored" = 1 ] || fail=1
done
for j in $(seq 2 $i); do
  for f in port.txt port.txt.sav; do
    cmp -s "$OUT/1/work/$ROUTE/$f" "$OUT/$j/work/$ROUTE/$f" || { echo "differs: $f of copy 1 and copy $j"; fail=1; }
  done
done
if [ "$fail" = 0 ]; then echo "PASS: $i locations, identical results ($OUT)"; else echo "FAIL ($OUT)"; fi
exit $fail
