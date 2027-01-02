#!/usr/bin/env python3
"""The data and page of the dependency graph (tools/dep_graph.html): every open function, what it waits on, and its code.

  tools/dep_graph.py OUT_DIR        write OUT_DIR/index.html, nodes.json and code/K.json (100 functions each)

Open: a typed part that is not idiomatic yet for its own code, an untyped callee or guest state (north_star.py's rules).
A call through a jump table waits on every open handler of that table. The layer of a function is the longest chain of
open functions below it, with a loop counted as one step. The state of a function is the result of its rewrites in the
stores of tools/model_tasks.py, here and in the worktrees (build-claude-convert/*/NAME/result.json): a pass, else the newest failure.
"""
from __future__ import annotations

import datetime as dt
import json
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/abi")]
import dispatch_tables  # noqa: E402
import north_star as ns  # noqa: E402

CODE_ADDRESS = "(code address)"
SHARD = 100


def git(*a: str) -> str:
    return subprocess.run(["git", "-C", str(ROOT), *a], capture_output=True, text=True, check=True).stdout.strip()


def open_functions() -> dict[str, tuple[set[str], bool]]:
    """open function -> (what it calls through the register convention, whether its own C is clean)"""
    out = {}
    for n in ns.typed_parts():
        calls, clean = set(ns.untyped_callees(n)), ns.rewritten(n)
        if calls or not clean or ns.guest_state(n):
            out[n] = calls, clean
    return out


def states() -> dict[str, str]:
    """function -> 'has pass', or the newest failure's kind; a function without a result is absent"""
    seen = defaultdict(list)
    for store in [ROOT / "build-claude-convert", *(ROOT / "build-wf-worktrees").glob("*/build-claude-convert")]:
        for p in store.glob("*/*/result.json"):
            try:
                r = json.loads(p.read_text())
            except (OSError, ValueError):
                continue
            if r.get("task") in ("own", "call"):      # a rewrite; the stores also hold casts, constants, structs and older steps
                seen[p.parent.name].append((r.get("passed"), str(r.get("time", "")), str((r.get("attempts") or [{}])[-1].get("failure") or "")))
    return {n: "has pass" if any(r[0] for r in rs) else max(rs, key=lambda r: r[1])[2][:40] for n, rs in seen.items()}


def edges(opened: dict[str, tuple[set[str], bool]]) -> tuple[dict[str, list[str]], dict[str, int]]:
    """function -> the open functions it waits on, and how many finished ones it still calls in the register style"""
    dispatch_tables.WIDE = True
    tables, down, finished = dispatch_tables.tables(), {}, {}
    for n, (calls, _) in opened.items():
        to = calls - {CODE_ADDRESS}
        if CODE_ADDRESS in calls:
            for t in set(re.findall(r"\w+", ns.part_text(n))) & set(tables):
                to |= {h for h in tables[t].handlers if h}
        to.discard(n)
        down[n] = sorted(c for c in to if c in opened)
        finished[n] = len(to) - len(down[n])
    return down, finished


def layers(down: dict[str, list[str]]) -> dict[str, int]:
    """The longest chain below each function, over the graph's strongly connected components (Tarjan)."""
    sys.setrecursionlimit(100_000)
    index, low, stack, on, comp, comps = {}, {}, [], set(), {}, []

    def visit(v: str) -> None:
        index[v] = low[v] = len(index)
        stack.append(v)
        on.add(v)
        for w in down[v]:
            if w not in index:
                visit(w)
                low[v] = min(low[v], low[w])
            elif w in on:
                low[v] = min(low[v], index[w])
        if low[v] == index[v]:
            members = []
            while not members or members[-1] != v:
                members.append(stack.pop())
                on.discard(members[-1])
                comp[members[-1]] = len(comps)
            comps.append(members)

    for v in down:
        if v not in index:
            visit(v)
    depth: list[int] = []      # a component is complete only after the ones it points to
    for i, members in enumerate(comps):
        depth.append(max((depth[comp[w]] + 1 for v in members for w in down[v] if comp[w] != i), default=0))
    return {v: depth[comp[v]] for v in down}


def above(down: dict[str, list[str]]) -> tuple[dict[str, int], dict[str, int]]:
    """function -> how many open functions wait on it through any chain, and how many directly"""
    up = defaultdict(set)
    for a, below in down.items():
        for c in below:
            up[c].add(a)
    total = {}
    for n in down:
        seen, todo = {n}, [n]
        while todo:
            for a in up[todo.pop()] - seen:
                seen.add(a)
                todo.append(a)
        total[n] = len(seen) - 1
    return total, {n: len(up[n]) for n in down}


def sources() -> dict[str, tuple[str, int, str]]:
    """part -> (file, line of its header, its text)"""
    out = {}
    for f in sorted((ROOT / "cport/src/game").rglob("*.c")):
        text = f.read_text()
        heads = list(re.finditer(r"(?m)^/\* ── (\w+) ── \*/\n", text))
        for h, nxt in zip(heads, [*heads[1:], None]):
            out[h[1]] = str(f.relative_to(ROOT)), text.count("\n", 0, h.start()) + 1, text[h.end():nxt.start() if nxt else len(text)].strip()
    return out


def main() -> None:
    if len(sys.argv) != 2 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    dirty = git("status", "--porcelain", "--untracked-files=no", "cport", "tools")
    if dirty:
        sys.exit(f"cport or tools differ from HEAD (a landing?), so the page could not name a commit:\n{dirty}")
    out, opened = Path(sys.argv[1]), open_functions()
    down, finished = edges(opened)
    depth, st, (total, direct), names = layers(down), states(), above(down), sorted(opened)
    at = {n: i for i, n in enumerate(names)}
    kind = {n: 0 if not down[n] else 1 if opened[n][1] else 2 for n in names}
    nodes = [[n, depth[n], total[n], direct[n], kind[n], finished[n], int(opened[n][1]), st.get(n, "never tried"),
              [at[c] for c in down[n]]] for n in names]
    (out / "code").mkdir(parents=True, exist_ok=True)
    (out / "nodes.json").write_text("[\n" + ",\n".join(json.dumps(x, separators=(",", ":")) for x in nodes) + "\n]\n")
    src = sources()
    for k in range(0, len(names), SHARD):
        (out / "code" / f"{k // SHARD}.json").write_text("[\n" + ",\n".join(json.dumps(src.get(n), ensure_ascii=False) for n in names[k:k + SHARD]) + "\n]\n")
    for p in (out / "code").glob("*.json"):
        if int(p.stem) * SHARD >= len(names):
            p.unlink()
            print(f"gone: code/{p.name} (remove it from the published page too)")
    when = dt.datetime.now().astimezone().strftime("%Y-%m-%d %H:%M %Z")
    page = (ROOT / "tools/dep_graph.html").read_text()
    for a, b in {"@@OPEN@@": f"{len(names):,}", "@@TOP@@": f"{max(total.values()):,}", "@@SNAPSHOT@@": f"commit {git('rev-parse', '--short=9', 'HEAD')}, {when}"}.items():
        assert a in page, a
        page = page.replace(a, b)
    (out / "index.html").write_text(page)
    print(f"{len(names)} open functions, {sum(map(len, down.values()))} links, {max(depth.values()) + 1} layers, kinds {dict(sorted(Counter(kind.values()).items()))}; "
          f"no code found for {sum(n not in src for n in names)}")
    print("holds up the most:", ", ".join(f"{n} {total[n]}" for n in sorted(names, key=lambda n: -total[n])[:5]))


if __name__ == "__main__":
    main()
