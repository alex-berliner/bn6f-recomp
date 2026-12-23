#!/usr/bin/env python3
"""Calls through a jump table as direct calls: tools/dispatch_tables.py's switch, for every dispatcher of the tree.

  tools/dispatch_direct.py stats [--list FILE]     what can change now, and why the others cannot
  tools/dispatch_direct.py apply [--skip FILE]     rewrite them in cport/src/game; the last line is the parts as JSON

tools/direct_calls.py runs it in every round, after tools/unwrap.py. Against the pilot of dispatch_tables.py (WIDE there):
no route has to run the dispatcher, tables have up to 40 entries, a handler's adapter may be anything tools/adapters.py
reads, and a handler may still make guest calls of its own (tools/abi/preserves.py names the entries where that shows).
A helper that reads the table itself (`LD32(A_off_X + state)`) is first put into the usual form, with the handler as a
parameter. A dispatcher that would keep the call through an address in its default is left as it is."""
from __future__ import annotations

import argparse
import collections
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import dispatch_tables as dt  # noqa: E402

FN = r"static (?:inline )?(?P<ret>void|u32) (?P<name>\w+)\((?P<params>[^)]*)\)(?P<gap>\s*)\{(?P<note>[ \t]*/\*[^\n]*\*/)?\n(?P<body>(?:(?!\n\}).)*?GUEST_CALL_ADDR.*?)\n\}"


def hoisted(text: str, tables) -> str:
    """TEXT with the table read of a dispatch helper moved to its call: `call_h(state)` -> `call_h(state, off_X[state /
    sizeof(*off_X)])`."""
    m = re.search(FN, text, re.S)
    if not m:
        return text
    code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", m["body"], flags=re.S)
    r = re.search(r"(?:(?:const )?u32 )?(\w+) = (?:LD32\(A_(\w+) \+ (\w+)\)|(\w+)\[(\w+) / sizeof\(\*\4\)\]);", code)
    if not r or code.count("LD32(") > 1:
        return text
    local, table, index = r[1], r[2] or r[4], r[3] or r[5]
    params = [x.split()[-1] for x in m["params"].split(",") if x.strip() != "void"]
    if table not in tables or index not in params or re.search(rf"\b{index}\s*=(?!=)", code) or "handler_entry" in text:
        return text
    stmts = [" ".join(x.split()) for x in code.split(";") if x.strip()]
    out = []
    for x in stmts:
        if x == " ".join(r[0].rstrip(";").split()):
            if re.fullmatch(r"R\d+", local):
                out.append(f"{local} = handler_entry")
            continue
        out.append(re.sub(rf"\bGUEST_CALL_ADDR\({local}\)", "GUEST_CALL_ADDR(handler_entry)", x) if re.fullmatch(r"R\d+", local)
                   else re.sub(rf"\b{local}\b", "handler_entry", x))
    new = (f"static {m['ret']} {m['name']}({m['params']}, u32 handler_entry) {{{m['note'] or ''}\n"
           + "".join(f"    {x};\n" for x in out) + "}")
    calls = [c for c in re.finditer(rf"\b{m['name']}\(", text) if not m.start() <= c.start() < m.end()]
    if len(calls) != 1:
        return text
    a, b = calls[0].end() - 1, dt.matching(text, calls[0].end() - 1)
    args = dt.split_args(text[a + 1:b])
    i = args[params.index(index)]
    if not re.fullmatch(r"\w+", i):
        return text
    text = text[:b] + f", {table}[{i} / sizeof(*{table})]" + text[b:]
    return text.replace(m[0], new, 1)


def plans(skip: set[str]) -> tuple[dt.Context, list[dt.Plan]]:
    dt.WIDE = True
    ctx = dt.Context(quick=True)
    out = []
    for file, (_, parts) in ctx.parts.items():
        for p in parts:
            if p.owner in skip or "GUEST_CALL_ADDR" not in p.text:
                continue
            q = dt._Text(p.owner, hoisted(p.text, ctx.tables))
            pl = dt.analyse(ctx, file, q)
            if pl is None:
                pl = dt.Plan(p.owner, file, "", 0, "names no table", "names no table")
            if not pl.reason and not pl.empty_default:
                pl.reason = pl.kind = "the default would keep the call through an address" + \
                    (" (the original checks the index)" if pl.bound_check else "")
            out.append(pl)
    return ctx, out


ENUMERATOR = re.compile(r"^    (RUN_\w+) = \d+,", re.M)


def own_selectors(owners: list[str], texts: list[str], changed: set[str]) -> list[str]:
    """The parts of one file with every selector name of a CHANGED part in that part only: a name that another part
    of the file uses too gets the part's own suffix (its address, or its name)."""
    count = collections.Counter(n for t in texts for n in set(ENUMERATOR.findall(t)))
    out = []
    for o, t in zip(owners, texts):
        if o in changed:
            tail = m[1] if (m := re.search(r"_([0-9A-Fa-f]{7,8})$", o)) else o
            for n in sorted(set(ENUMERATOR.findall(t))):
                if count[n] > 1:
                    t = re.sub(rf"\b{n}\b", f"{n}_{tail}", t)
        out.append(t)
    return out


def apply(skip: set[str]) -> list[str]:
    import layout
    import unwrap
    ctx, ps = plans(skip)
    todo = {p.part: p for p in ps if not p.reason}
    if not todo:
        return []
    by_file = unwrap.parts_by_file(unwrap.GAME)
    files = layout.read_game(game_dir=str(unwrap.GAME))
    new = {f: [todo[p.owner].text if p.owner in todo else p.text for p in parts] for f, (_, parts) in by_file.items()
           if any(p.owner in todo for p in parts)}
    new = {f: own_selectors([p.owner for p in by_file[f][1]], ts, set(todo)) for f, ts in new.items()}
    used = {h for p in todo.values() for _, h, _ in p.handlers}
    unwrap.export(used, ctx.callees, by_file, files, new, [x for p in todo.values() for x in p.exports], unwrap.GAME)
    return sorted(todo)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("stats")
    s.add_argument("--list")
    s.add_argument("--show", nargs="*", default=[])
    sub.add_parser("apply").add_argument("--skip")
    a = ap.parse_args()
    if a.cmd == "apply":
        skip = set(Path(a.skip).read_text().split()) if a.skip else set()
        print(json.dumps(apply(skip)))
        return
    _, ps = plans(set())
    c = collections.Counter(p.kind or "can change" for p in ps)
    ex = {}
    for p in ps:
        ex.setdefault(p.kind or "can change", []).append(f"{p.part}: {p.reason[:120]}")
        if p.part in a.show:
            print(p.text)
    for k, n in c.most_common():
        print(n, k, "|", " | ".join(ex[k][len(ex[k]) // 3::len(ex[k]) // 3 + 1][:2]))
    if a.list:
        Path(a.list).write_text("".join(f"{p.part}\t{p.kind}\t{p.reason}\n" for p in ps))


if __name__ == "__main__":
    main()
