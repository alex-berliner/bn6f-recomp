#!/bin/bash
# claude_usage.sh [--wait]: print the Claude Code subscription usage (5-hour session and
# weekly, all models) from `claude -p /usage`. Exits 1 when either is at or above
# LIMIT percent (default 80). With --wait it sleeps until both are below LIMIT again,
# checking every 10 minutes, and then exits 0.
LIMIT=${LIMIT:-80}
check() {
    out=$(cd /tmp && timeout 120 claude -p /usage 2>&1)
    sess=$(sed -n 's/^Current session: \([0-9]*\)% used.*/\1/p' <<<"$out")
    week=$(sed -n 's/^Current week (all models): \([0-9]*\)% used.*/\1/p' <<<"$out")
    if [ -z "$sess" ] || [ -z "$week" ]; then
        echo "usage: could not read (claude -p /usage said: $(head -c 200 <<<"$out"))"
        return 2
    fi
    echo "usage: session ${sess}% ($(sed -n 's/^Current session: .*resets \(.*\)/\1/p' <<<"$out")), week ${week}% ($(sed -n 's/^Current week (all models): .*resets \(.*\)/\1/p' <<<"$out"))"
    [ "$sess" -lt "$LIMIT" ] && [ "$week" -lt "$LIMIT" ]
}
if [ "$1" = --wait ]; then
    until check; do sleep 600; done
    exit 0
fi
check
