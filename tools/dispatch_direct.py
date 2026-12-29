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
import functools
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import dispatch_tables as dt  # noqa: E402

FN = r"static (?:inline )?(?P<ret>void|u32|[A-Z]\w+ (?=\*)) ?(?P<star>\*?)(?P<name>\w+)\((?P<params>[^)]*)\)(?P<gap>\s*)\{(?P<note>[ \t]*/\*[^\n]*\*/)?\n(?P<body>(?:(?!\n\}).)*?GUEST_CALL_ADDR.*?)\n\}"


def table_names(text: str, tables) -> str:
    """TEXT with a jump table that goes by another name read by its own: `#define TABLE A_off_X`, `enum { TABLE = A_off_X };`, a local
    `const u32 *handlers = (const u32 *)(uintptr_t)A_off_X;`, and a parameter `const u32 *handlers` whose one call passes `G(u32, A_off_X)`."""
    for m in list(re.finditer(r"^(?:#define (\w+)[ \t]+A_(\w+)|enum \{ (\w+) = A_(\w+) \};)[ \t]*(?:/\*(?:(?!\*/).)*\*/)?[ \t]*\n", text, re.M | re.S)):
        name, table = m[1] or m[3], m[2] or m[4]
        if table in tables:
            text = re.sub(rf"\b{name}\b", f"A_{table}", text.replace(m[0], "", 1))
    for m in list(re.finditer(r"^[ \t]*const u32 \*(\w+) = (?:\(const u32 \*\)\(uintptr_t\)A_(\w+)|G\((?:const )?u32, A_(\w+)\));[^\n]*\n", text, re.M)):
        name, table = m[1], m[2] or m[3]
        rest = text.replace(m[0], "", 1)
        if table in tables and not re.search(rf"\b{name}\s*(?:[-+]?=(?!=)|\+\+|--)|&\s*{name}\b", rest.replace(f"sizeof(*{name})", "")):
            text = re.sub(rf"\b{name}\b", table, rest)
    for m in list(re.finditer(r"\bG\((?:const )?u32, A_(\w+)\)", text)):
        if m[1] not in tables or text.count(m[0]) != 1:
            continue
        at = text.index(m[0])
        call = next((c for c in reversed(list(re.finditer(r"\b(\w+)\(", text[:at]))) if c[1] != "G" and dt.matching(text, c.end() - 1) > at), None)
        fn = re.search(rf"^static [^;{{}}()]*\b{call[1]}\(([^)]*)\)\s*\{{", text, re.M) if call else None
        if not fn or len(re.findall(rf"\b{call[1]}\(", text)) != 2:
            continue
        o = call.end() - 1
        args, params = dt.split_args(text[o + 1:dt.matching(text, o)]), [" ".join(x.split()) for x in fn[1].split(",")]
        if m[0] not in args or len(args) != len(params):
            continue
        k = args.index(m[0])
        name = re.fullmatch(r"(?:const )?u32 \*(?:const )?(\w+)", params[k])
        end = text.find("\n}", fn.end())
        body = text[fn.end():end]
        if not name or re.search(rf"\b{name[1]}\s*(?:[-+]?=(?!=)|\+\+|--)", body):
            continue
        text = text[:o + 1] + ", ".join(args[:k] + args[k + 1:]) + text[dt.matching(text, o):]
        head = fn[0].replace(fn[1], ", ".join(params[:k] + params[k + 1:]) or "void", 1)
        text = text.replace(fn[0] + body, head + re.sub(rf"\b{name[1]}\b", m[1], body), 1)
    return text


def indexed(text: str, tables) -> str:
    """TEXT with every read of a jump table by its address as an array read, the form dispatch_tables.py knows: `LD32(A_off_X + state)` ->
    `off_X[state / sizeof(*off_X)]`, `LD32(A_off_X + (i << 2))` -> `off_X[i]`, also through a local set once to A_off_X."""
    text = table_names(text, tables)
    for m in list(re.finditer(r"^[ \t]*(?:const )?u32 (?:const )?(\w+) = A_(\w+);[^\n]*\n", text, re.M)):
        local, table = m[1], m[2]
        rest = text.replace(m[0], "", 1)
        if table in tables and not re.search(rf"\b{local}\s*(?:[-+*|&^]|<<|>>)?=(?!=)|&\s*{local}\b|\b{local}(?:\+\+|--)|\(u32 {local}\b|, u32 {local}\b", rest):
            text = re.sub(rf"\b{local}\b", f"A_{table}", rest)
    at = 0
    while m := re.compile(r"\bLD32\((?:\(u32\)\s*)?A_(\w+) \+ ").search(text, at):
        end = dt.matching(text, m.start() + 4)
        i = text[m.end():end].strip()
        while i.startswith("(") and dt.matching(i, 0) == len(i) - 1:
            i = i[1:-1].strip()
        at = m.end()
        if m[1] not in tables:
            continue
        scaled = re.fullmatch(r"(\w+)\s*(?:<<\s*2|\*\s*4)u?", i)
        if scaled or re.fullmatch(r"\w+(?:(?:->|\.)\w+)*", i):
            new = f"{m[1]}[{scaled[1]}]" if scaled else f"{m[1]}[{i} / sizeof(*{m[1]})]"
            text = text[:m.start()] + new + text[end + 1:]
    return text


@functools.lru_cache(None)
def struct_text(name: str) -> str:
    m = re.search(rf"^struct {name} \{{.*?^\}};", (ROOT / "cport/include/bn6f_structs.h").read_text(), re.M | re.S)
    return m[0] if m else ""


def by_field(expr: str, params: list[str]) -> str:
    """`LD8((u32)(uintptr_t)object + oBattleObject_CurState)` -> `object->CurState` for a parameter `BattleObject *object`."""
    types = {m[2]: m[1] for x in params if (m := re.fullmatch(r"(?:const )?(\w+) \*(\w+)", x))}
    m = re.fullmatch(r"(?:\(u32\)\s*)?LD(?:8|16|32)\((?:\(u32\))?(?:\(uintptr_t\))?(\w+) \+ o([A-Z]\w*?)_(\w+)\)", expr)
    if m and types.get(m[1]) == m[2] and re.search(rf"\b{m[3]};", struct_text(m[2])):
        return f"{m[1]}->{m[3]}"
    return expr


def selector_first(text: str, owner: str = "") -> str:
    """TEXT with the selector of a dispatch helper that works it out itself moved to its call: `u32 state = LD8(object + 8);` in call_h()
    becomes a parameter, and a local of the caller holds it. The value a call passes for the selector becomes a local the same way."""
    m = re.search(FN, text, re.S)
    if not m or not re.search(r"\boff_\w+\[|\bjt_\w+\[|\w+\[(\w+) / sizeof\(", m["body"]):
        return text
    code = re.sub(r"/\*.*?\*/|//[^\n]*", lambda x: " " * len(x[0]), m["body"], flags=re.S)
    r = re.search(r"\w+\[(\w+)(?: / sizeof\(\*\w+\))?\];", code)
    calls = [c for c in re.finditer(rf"\b{m['name']}\(", text) if not m.start() <= c.start() < m.end()]
    calls = [c for c in calls if not re.match(r"[^;{}]*\)\s*;", text[c.start():]) or not re.match(r"\s*(?:static |void |u32 )", text[text.rfind("\n", 0, c.start()) + 1:c.start()])]
    if not r or len(calls) != 1 or not re.fullmatch(r"(?:\w[\w \*]*? \*?\w+(?:, )?|void)*", m["params"]):
        return text
    index, params = r[1], [x.strip() for x in m["params"].split(",") if x.strip() != "void"]
    names = [x.split()[-1].lstrip("*") for x in params]
    a = calls[0].end() - 1
    b = dt.matching(text, a)
    args = dt.split_args(text[a + 1:b]) if text[a + 1:b].strip() else []
    line = text.rfind("\n", 0, a) + 1
    if len(args) != len(names) or not re.fullmatch(r"\s+(?:return |[\w \*]+ = )?", text[line:calls[0].start()]) or re.search(r"\b(?:if|else|case|for|while|do)\b", text[line:a]):
        return text
    prev = text[:line].rstrip()                         # the statement of an `if` without braces takes no second one
    if prev[-1:] not in ";{}:" and not prev.endswith("*/"):
        return text
    pad = re.match(r"\s*", text[line:])[0]
    if index in names:
        k = names.index(index)
        if re.fullmatch(r"\w+", args[k]) or re.search(r"\bR\d+\b", args[k]):
            return text
        local = index if not re.search(rf"\b{index}\b", text[m.end():]) else f"{index}_offset"
        if re.search(rf"\b{local}\b", text[m.end():]):
            return text
        text = text[:a + 1] + ", ".join(args[:k] + [local] + args[k + 1:]) + text[b:]
        return text[:line] + f"{pad}u32 {local} = {args[k]};\n" + text[line:]
    d = re.search(rf"^[ \t]*(?:const )?(?:u32|u8) (?:const )?{index} = ([^;]+);[ \t]*(?:/\*[^\n]*\*/)?[ \t]*\n", m["body"], re.M)
    if not d or len(re.findall(rf"\b{index}\s*(?:[-+*|&^]|<<|>>)?=(?!=)", code)) != 1 or re.search(rf"\b{index}\b", text[m.end():]):
        return text
    expr = " ".join(re.sub(r"/\*.*?\*/", " ", d[1], flags=re.S).split())
    free = {w for w in re.findall(r"(?<![>.])\b[A-Za-z_]\w*\b", re.sub(r"->\s*\w+|\.\w+", "", expr))}
    if re.search(r"\bR\d+\b|\b(?!LD8|LD16|LD32|G)\w+\(", expr) or any(re.search(rf"\b{w}\b\s*=(?!=)|\b\w[\w \*]* \*?{w}\s*[=;]", code) for w in free - set(names)):
        return text
    if any(re.search(rf"\b{n}\s*=(?!=)", code) for n in names):
        return text
    expr = by_field(expr, params)
    entry = re.search(rf"^Next {owner}\(void\) \{{\n", text, re.M) if owner else None
    name = f"update_{owner}"
    if entry and entry.end() <= line and names and "return" not in text[line:a] and "=" not in text[line:a] and not re.search(rf"\b{name}\b", text):
        # the adapter itself calls the helper: a typed function between them holds the selector
        at = entry.start()
        while (c := re.search(r"/\*(?:(?!\*/).)*\*/\n\Z", text[:at], re.S)):
            at = c.start()
        inner = f"{index} = {expr};"
        text = text[:line] + text[line:].replace(m["name"] + "(", name + "(", 1)
        text = (text[:at] + f"static void {name}({', '.join(params)}) {{\n    u32 {inner}\n    {m['name']}({', '.join([*names, index])});\n}}\n\n" + text[at:])
        whole = m[0].replace(d[0], "", 1)
        head = whole.index("(")
        return text.replace(m[0], whole[:head + 1] + ", ".join([*params, f"u32 {index}"]) + whole[dt.matching(whole, head):], 1)
    moved = re.sub(r"(?<![>.])\b[A-Za-z_]\w*\b", lambda x: (v if re.fullmatch(r"\w+", v := args[names.index(x[0])]) else f"({v})") if x[0] in names else x[0], expr)
    text = text[:b] + (", " if args else "") + index + text[b:]
    text = text[:line] + f"{pad}u32 {index} = {moved};\n" + text[line:]
    whole = m[0].replace(d[0], "", 1)
    head = whole.index("(")
    whole = whole[:head + 1] + ", ".join([*params, f"u32 {index}"]) + whole[dt.matching(whole, head):]
    return text.replace(m[0], whole, 1)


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
    new = (f"static {m['ret']}{'' if m['star'] else ' '}{m['star']}{m['name']}({m['params']}, u32 handler_entry) {{{m['note'] or ''}\n"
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
            q = dt._Text(p.owner, hoisted(selector_first(indexed(p.text, ctx.tables), p.owner), ctx.tables))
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
