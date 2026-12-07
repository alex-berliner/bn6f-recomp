#!/usr/bin/env bash
# Install the commit gate (tools/gate.py) as this repository's pre-commit hook, and a post-commit hook
# that notices a commit the gate did not pass. The hooks folder is shared by every worktree; the hooks
# run the gate of the checkout being committed, and do nothing in a checkout that has no tools/gate.py.
# `git commit --no-verify` skips the gate but not post-commit: the gate writes the tree it passed to
# $(git rev-parse --git-path gate-passed); when HEAD's tree differs, post-commit appends the commit to
# $(git rev-parse --git-path gate-skipped.log) and asks for a 'Gate-skipped: <why>' line
# (tools/project_stats.py counts both).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
HOOKS="$(git -C "$ROOT" rev-parse --path-format=absolute --git-common-dir)/hooks"
HOOK="$HOOKS/pre-commit"
MARK="installed by tools/install_hooks.sh"
if [ -e "$HOOK" ] && ! grep -q "$MARK" "$HOOK"; then
  echo "$HOOK exists and is not ours; move it away first" >&2
  exit 1
fi
mkdir -p "$HOOKS"
cat > "$HOOK" <<HOOK
#!/bin/sh
# The commit gate, $MARK: fast checks of what is being committed (tools/gate.py).
top=\$(git rev-parse --show-toplevel) || exit 0
[ -f "\$top/tools/gate.py" ] || exit 0
exec python3 "\$top/tools/gate.py"
HOOK
chmod +x "$HOOK"
echo "pre-commit hook installed: $HOOK"
POST="$HOOKS/post-commit"
if [ -e "$POST" ] && ! grep -q "$MARK" "$POST"; then
  echo "$POST exists and is not ours; move it away first" >&2
  exit 1
fi
cat > "$POST" <<HOOK
#!/bin/sh
# Gate skip log, $MARK: a commit whose tree the gate did not pass (--no-verify).
top=\$(git rev-parse --show-toplevel) || exit 0
[ -f "\$top/tools/gate.py" ] || exit 0
passed=\$(cat "\$(git rev-parse --git-path gate-passed)" 2>/dev/null)
[ "\$passed" = "\$(git rev-parse 'HEAD^{tree}')" ] && exit 0
git log -1 --format='%H %cI %s' >> "\$(git rev-parse --git-path gate-skipped.log)"
git log -1 --format=%B | grep -q '^Gate-skipped:' ||
  echo "gate: this commit skipped the gate; add a 'Gate-skipped: <why>' line (git commit --amend)" >&2
exit 0
HOOK
chmod +x "$POST"
echo "post-commit hook installed: $POST"
