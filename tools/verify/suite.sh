#!/usr/bin/env bash
# suite.sh [-j N] [--routes a,b] [--short] [--tag TAG] [--out DIR] [--dry-run] ROM
#
# The whole regression grid: tools/verify/lockstep.sh on every recorded route (the list is
# tools/traces/routes.tsv: the 16 normal routes and the long ones, beastsp's 11 soft-reset
# sections beastsp_r1..r11, and the scenarios), N replays at a time. A route with a `from` (4th column: a
# scenario, `wf scenario build`) runs as lockstep.sh --from FROM --to END, from the original's state at FROM.
# Sections of a split route replay from saves
# that tools/verify/split_route.py sav makes (git-ignored): the first run on a checkout makes the
# missing ones before the replays (beastsp: about 36 min, the original replayed to each reset).
#
#   ROM            the tested ROM (the original is bn6f/bn6f.gba, as in lockstep.sh)
#   -j N           replays at once (default 4); the longest routes start first
#   --routes a,b   only these routes (names from routes.tsv)
#   --short        without the long routes (beastsp), the set `wf verify` replays
#   --tag TAG      names the output directory check/TAG (default: the date and time)
#   --out DIR      the output directory itself (default check/TAG under the repo, git-ignored)
#   --dry-run      print the commands, run nothing
#
# The battles1 route also runs tools/verify/soundcheck.sh (about 35 s): the lockstep digests do not see sound.
#
# DIR gets one log per route (ROUTE.log, ROUTE.exit with lockstep's exit status), the replays'
# working files (work/ROUTE), summary.tsv (route, exit, lockstep's last result line) and, when
# every replay has ended, a DONE file. Exit status: 0 if every route passed, 1 if any failed,
# 2 for a usage error. Lockstep itself (digest point, cache, paths) is described in lockstep.sh.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
. "$ROOT/tools/common.sh"
usage() { sed -n '2,/^set -euo/p' "$0" | sed '$d' | sed 's/^# \{0,1\}//' >&2; exit 2; }

JOBS=4 SELECT= SHORT=0 TAG= OUT_DIR= DRY=0 ROM=
while [ $# -gt 0 ]; do
  case "$1" in
    -j) JOBS=${2:?-j needs a number}; shift 2 ;;
    -j*) JOBS=${1#-j}; shift ;;
    --routes) SELECT=${2:?--routes needs a list}; shift 2 ;;
    --short) SHORT=1; shift ;;
    --tag) TAG=${2:?--tag needs a name}; shift 2 ;;
    --out) OUT_DIR=${2:?--out needs a directory}; shift 2 ;;
    --dry-run) DRY=1; shift ;;
    -h|--help) usage ;;
    -*) echo "suite.sh: unknown option $1" >&2; usage ;;
    *) [ -z "$ROM" ] || { echo "suite.sh: one ROM only" >&2; usage; }; ROM=$1; shift ;;
  esac
done
[ -n "$ROM" ] || usage
case "$JOBS" in ''|*[!0-9]*|0) echo "suite.sh: -j wants a positive number, not $JOBS" >&2; exit 2 ;; esac
[ "$DRY" = 1 ] || [ -f "$ROM" ] || { echo "suite.sh: no ROM $ROM" >&2; exit 2; }
ROM=$(realpath -m "$ROM")
[ -n "$TAG" ] || TAG=$(date +%Y%m%d-%H%M%S)
[ -n "$OUT_DIR" ] || OUT_DIR="$ROOT/check/$TAG"
OUT_DIR=$(realpath -m "$OUT_DIR")

# the route list: "name frames long from" from routes.tsv (from: - for a whole route), longest first: a route with
# a `from` (a scenario or a section) by the frames after FROM, since lockstep hands the port the original's state at
# its first counter increment after hardware frame 30 (LOCKSTEP_HANDOFF_AT) instead of replaying it up to FROM; filtered
LIST=$(awk -F'\t' '!/^#/ && NF >= 3 && $1 != "name" { f = ($4 == "" ? "-" : $4); print $2 - ($4 == "" ? 0 : $4), $1, $2, $3, f }' "$TRACES/routes.tsv" | sort -rn | awk '{ print $2, $3, $4, $5 }')
if [ -n "$SELECT" ]; then
  for r in ${SELECT//,/ }; do
    echo "$LIST" | awk -v r="$r" '$1 == r { f = 1 } END { exit !f }' || { echo "suite.sh: no route $r in routes.tsv" >&2; exit 2; }
  done
  LIST=$(echo "$LIST" | awk -v sel=",$SELECT," 'index(sel, "," $1 ",") { print }')
fi
[ "$SHORT" = 1 ] && LIST=$(echo "$LIST" | awk '$3 != 1 { print }')
[ -n "$LIST" ] || { echo "suite.sh: no routes selected" >&2; exit 2; }

section_args() {   # FROM FRAMES: lockstep's section arguments for a scenario route (nothing for a whole route)
  [ "$1" = - ] || echo " --from $1 --to $2"
}

# the commands that make missing split-route saves (a "# needs-sav:" line in the section's .poke)
MAKE_SAV=$(while read -r name _; do
  # (a route without a .poke needs no save; testing for it keeps the loop's status 0 under pipefail;
  # a section's NAME.trace links to its route's, whose .sav and .poke it uses)
  t=$(readlink -f "$TRACES/$name.trace"); t=${t%.trace}
  [ -f "$t.sav" ] || [ ! -f "$t.poke" ] || sed -n 's/^# needs-sav: //p' "$t.poke"
done <<< "$LIST" | sort -u)

if [ "$DRY" = 1 ]; then
  echo "# $(echo "$LIST" | wc -l) routes, $JOBS at a time, output $OUT_DIR"
  [ -z "$MAKE_SAV" ] || echo "$MAKE_SAV" | sed "s|^|(cd $ROOT \&\& |; s|\$|)|"
  while read -r name frames _ from; do
    echo "OUT=$OUT_DIR/work/$name $ROOT/tools/verify/lockstep.sh$(section_args "$from" "$frames") $ROM $TRACES/$name.trace $frames > $OUT_DIR/$name.log 2>&1"
  done <<< "$LIST"
  exit 0
fi

mkdir -p "$OUT_DIR/work"
rm -f "$OUT_DIR/DONE" "$OUT_DIR/summary.tsv"
while read -r cmd; do
  [ -n "$cmd" ] || continue
  echo "suite: making split-route saves: $cmd (log $OUT_DIR/make_sav.log)"
  read -ra args <<< "$cmd"
  (cd "$ROOT" && "${args[@]}") >> "$OUT_DIR/make_sav.log" 2>&1 || { echo "suite: $cmd failed, see $OUT_DIR/make_sav.log" >&2; exit 1; }
done <<< "$MAKE_SAV"
echo "suite: $(echo "$LIST" | wc -l) routes, $JOBS at a time, output $OUT_DIR"
run_route() {   # NAME FRAMES FROM: one lockstep replay; its exit status goes to NAME.exit
  local name=$1 frames=$2 from=$3 st=0
  # shellcheck disable=SC2046  (the section arguments are words)
  OUT="$OUT_DIR/work/$name" "$ROOT/tools/verify/lockstep.sh" $(section_args "$from" "$frames") "$ROM" "$TRACES/$name.trace" "$frames" > "$OUT_DIR/$name.log" 2>&1 || st=$?
  if [ "$name" = battles1 ] && [ "$st" = 0 ]; then   # the digests hold no sound: compare the music once
    "$ROOT/tools/verify/soundcheck.sh" "$ROM" "$TRACES/$name.trace" >> "$OUT_DIR/$name.log" 2>&1 || st=$?
  fi
  echo "$st" > "$OUT_DIR/$name.exit"
  echo "suite: $name exit $st"
}
while read -r name frames _ from; do
  while [ "$(jobs -rp | wc -l)" -ge "$JOBS" ]; do wait -n || true; done
  run_route "$name" "$frames" "$from" &
done <<< "$LIST"
wait

FAILED=0
{
  while read -r name _; do
    st=$(cat "$OUT_DIR/$name.exit" 2>/dev/null || echo missing)
    [ "$st" = 0 ] || FAILED=$((FAILED + 1))
    res=$(grep -E '^(OK|FAIL|section result)' "$OUT_DIR/$name.log" | tail -n 1 || true)
    printf '%s\t%s\t%s\n' "$name" "$st" "${res:-no result line}"
  done <<< "$LIST"
} > "$OUT_DIR/summary.tsv"
cat "$OUT_DIR/summary.tsv"
FAILED=$(awk -F'\t' '$2 != 0' "$OUT_DIR/summary.tsv" | wc -l)
echo "$(date '+%Y-%m-%d %H:%M:%S') $FAILED failed" > "$OUT_DIR/DONE"
echo "suite: done, $FAILED of $(wc -l < "$OUT_DIR/summary.tsv") routes failed"
[ "$FAILED" = 0 ]
