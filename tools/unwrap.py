#!/usr/bin/env python3
"""Unwrap: make a typed part call its typed callees directly, not through a generated call_ wrapper.

  tools/unwrap.py list [--game DIR] [--all] [--limit N]   parts with wrappers that can go, by gain
  tools/unwrap.py apply NAME... [--game DIR]                rewrite those parts (and export the callees' typed functions)
  tools/unwrap.py stats [--game DIR]                        how many parts and wrappers would change now

A generated wrapper (tools/abi/gen.py contract_wrapper: `call_X(u32 r0, ...)`, `GUEST_CALL(X)`) runs X through
its register adapter `Next X(void)`. Once X is a thin adapter over a typed C function, the adapter's statements
(`R0 = typed(R0, R1);`) are the whole call: the wrapper runs them in place of GUEST_CALL(X), so the part has no
GUEST_CALL (north_star.untyped_callees) and the registers end exactly as before (the wrapper still sets the
argument registers and R0 still gets the result). Nothing else of the wrapper changes: its name, parameters and
return stay, so the callers in the part are not touched.

What can be unwrapped (everything else is left as it is, the part stays at level 2/3 until its callee changes):
  - the wrapper is a generated one (any result: void, R0 as u32, or a result struct built from the registers,
    which the callee's adapter leaves exactly as GUEST_CALL did);
  - the callee's adapter holds only `[R0 =] typed(R0, R1 ...);` and SET_FLAGS_NZ/CMP statements;
  - the typed function is the only function of its name in the game files, and its prototype uses only
    void, u8 u16 u32 s8 s16 s32 bool and pointers to them (a prototype is put into the caller's part and the
    function's `static` is dropped; the callee's own rewrites must keep it: exports_of());
  The prototype line (`u32 f(u32 a);` at file scope, in the caller's part) is what tools/layout.py reads as "this
    part declares f": it does not count as using a name a neighbour part defines.
Results and the old parts are kept in build-claude-convert/_unwrap/NAME (result.json, old_part.c) for the batch
(tools/claude_batch.py --unwrap N) to install and take out again.
"""
from __future__ import annotations

import argparse
import dataclasses
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "abi"))
OUT = ROOT / "build-claude-convert" / "_unwrap"
GAME = ROOT / "cport" / "src" / "game"

WRAPPER = re.compile(
    r"/\* register form: generated wrapper: (?P<callee>\w+) has no typed C interface yet \*/\n"
    r"static inline (?P<ret>\w+) (?P<wrapper>call_\w+)\((?P<params>[^)]*)\) \{\n"
    r"(?P<sets>(?:    R\d+ = r\d+;\n)*)"
    r"    GUEST_CALL\((?P=callee)\);\n"
    r"(?P<tail>(?:    return [^\n]*;\n)?)\}\n")
ADAPTER_STATEMENT = re.compile(r"(?:R\d+ = )?(?P<typed>\w+)\((?:R\d+(?:, R\d+)*)?\);|SET_FLAGS_(?:NZ|CMP)\(R\d+(?:, R\d+)?\);")
PRIMITIVE = r"(?:void|u8|u16|u32|s8|s16|s32|bool)"
PARAM = re.compile(rf"{PRIMITIVE}(?: \*+| )\w+")


@dataclasses.dataclass
class Callee:
    name: str             # the register entry X
    typed: str            # its typed function
    statements: list[str] # the adapter's statements, without RETURN_TO_CALLER
    file: str             # where the typed function is
    static: bool
    prototype: str        # `u32 f(u32 a, u8 b)` without static


def stub(name: str) -> None:
    """The result record the batch looks for before it installs NAME (installed by apply())."""
    (OUT / name).mkdir(parents=True, exist_ok=True)
    f = OUT / name / "result.json"
    if not f.exists():
        f.write_text(json.dumps({"name": name, "passed": True, "winner": True, "installed": False, "unwrap": True,
                                 "attempts": [], "tokens": 0}, indent=1) + "\n")


def parts_by_file(game: Path):
    import layout
    return {f: layout.parts_of(f, t) for f, t in layout.read_game(game_dir=str(game)).items() if layout.PART.search(t)}


def callees(game: Path) -> dict[str, Callee]:
    """Register entry -> Callee, for every callee that can be called directly (see the module docstring)."""
    import lint
    fns = lint.lint([str(game)])
    count: dict[str, int] = {}
    for f in fns:
        if f.kind != "file":
            count[f.name] = count.get(f.name, 0) + 1
    typed = {f.name: f for f in fns if f.kind == "typed" and count[f.name] == 1}
    texts: dict[str, str] = {}
    out: dict[str, Callee] = {}
    for f in fns:
        if f.kind != "adapter" or f.static or f.exception:
            continue
        m = re.fullmatch(r"\{(.*?)\s*RETURN_TO_CALLER\(\);\s*\}", f.text.strip(), re.S)
        stmts = [" ".join(s.split()) for s in re.findall(r"[^;]+;", m[1])] if m else []
        if not stmts:
            continue
        names = []
        for s in stmts:
            m = ADAPTER_STATEMENT.fullmatch(s)
            if not m:
                names = []
                break
            if m["typed"] and not s.startswith("SET_FLAGS"):
                names.append(m["typed"])
        if len(names) != 1 or names[0] not in typed:
            continue
        t = typed[names[0]]
        text = texts.setdefault(t.file, (game / t.file).read_text(errors="replace"))
        m = re.search(rf"^(static )?({PRIMITIVE} \*?{re.escape(t.name)})\(([^)]*)\)\s*\{{", text, re.M) or \
            re.search(rf"^(static )?({PRIMITIVE}) {re.escape(t.name)}\(([^)]*)\)\s*\{{", text, re.M)
        if not m:
            continue
        params = [p.strip() for p in m[3].replace("\n", " ").split(",")] if m[3].strip() != "void" else []
        if not all(PARAM.fullmatch(p) for p in params):
            continue
        sig = f"{m[2]}({', '.join(params) or 'void'})"
        out[f.name] = Callee(f.name, t.name, stmts, t.file, bool(m[1]), sig)
    return out


@dataclasses.dataclass
class Plan:
    part: str
    file: str
    unwrap: list[str]       # callees whose wrappers become direct calls
    left: list[str]         # callees still called by GUEST_CALL (wrappers or not)
    exports: list[tuple[str, str]]   # (file, typed function) whose `static` goes


def plans(game: Path = GAME, only: set[str] | None = None) -> list[Plan]:
    cs = callees(game)
    out = []
    for file, (_, parts) in parts_by_file(game).items():
        for p in parts:
            if only is not None and p.owner not in only:
                continue
            wrappers = [m["callee"] for m in WRAPPER.finditer(p.text)]
            ok = [c for c in dict.fromkeys(wrappers)
                  if c in cs and not re.search(rf"^(?:static )?\w+ \*?{cs[c].typed}\(", p.text, re.M)]   # not its own
            if not ok:
                continue
            allcalls = list(dict.fromkeys(re.findall(r"\bGUEST_CALL\((\w+)\)", p.text)))
            left = [c for c in allcalls if c not in ok] + (["(code address)"] if "GUEST_CALL_ADDR" in p.text else [])
            out.append(Plan(p.owner, file, ok, left, [(cs[c].file, cs[c].typed) for c in ok if cs[c].static]))
    return out


def rewrite_part(text: str, file: str, cs: dict[str, Callee], wanted: set[str] | None = None) -> str:
    """The part TEXT with the wrappers of the callees in WANTED (default: every one in CS) as direct calls."""
    protos: list[str] = []

    def one(m: re.Match) -> str:
        c = cs.get(m["callee"])
        if c is None or (wanted is not None and m["callee"] not in wanted):
            return m[0]
        proto = f"{c.prototype};"
        if proto not in protos:
            protos.append(proto)
        call = "".join(f"    {s}\n" for s in c.statements)
        return (f"{proto}\n/* register form: generated wrapper: {c.name} runs its typed function {c.typed} directly "
                f"(the adapter's statements, no GUEST_CALL) */\n"
                f"static inline {m['ret']} {m['wrapper']}({m['params']}) {{\n{m['sets']}{call}{m['tail']}}}\n")
    return WRAPPER.sub(one, text)


def apply(names: list[str], game: Path = GAME, store: Path | None = OUT) -> dict[str, dict]:
    """Rewrite the parts NAMES in the files of GAME; keep each old part and a result.json in STORE/NAME.
    Returns name -> result record (a name with nothing to unwrap is left out)."""
    import layout
    cs = callees(game)
    todo = {p.part: p for p in plans(game, set(names))}
    files = layout.read_game(game_dir=str(game))
    done: dict[str, dict] = {}
    for file, (head, parts) in parts_by_file(game).items():
        new = []
        for p in parts:
            pl = todo.get(p.owner)
            if pl is None:
                new.append(p.text)
                continue
            text = rewrite_part(p.text, file, cs, set(pl.unwrap))
            if text == p.text:
                new.append(p.text)
                continue
            new.append(text.rstrip())
            rec = {"name": p.owner, "passed": True, "winner": True, "installed": True, "unwrap": True,
                   "callees": pl.unwrap, "left": pl.left, "exports": pl.exports, "attempts": [], "tokens": 0}
            done[p.owner] = rec
            if store is not None:
                (store / p.owner).mkdir(parents=True, exist_ok=True)
                (store / p.owner / "old_part.c").write_text(p.text + "\n")
                (store / p.owner / "result.json").write_text(json.dumps(rec, indent=1) + "\n")
        if any(a != b.text for a, b in zip(new, parts)):
            files[file] = head + "\n\n".join(new) + "\n"
    for rec in done.values():                      # the callees' typed functions lose `static`
        for file, typed in rec["exports"]:
            text = files[file]
            text = re.sub(rf"^static ({PRIMITIVE} \*?{re.escape(typed)}\()", r"\1", text, count=1, flags=re.M)
            files[file] = text
    for file, text in files.items():
        if (game / file).read_text(errors="replace") != text:
            (game / file).write_text(text)
    return done


def restore(names: list[str], game: Path = GAME, store: Path = OUT) -> list[str]:
    """Put the old part of each of NAMES back (the exported callees stay exported: harmless)."""
    import layout
    gone = []
    for file, (head, parts) in parts_by_file(game).items():
        texts = []
        for p in parts:
            old = store / p.owner / "old_part.c"
            if p.owner in names and old.exists():
                texts.append(old.read_text().rstrip())
                gone.append(p.owner)
            else:
                texts.append(p.text)
        if any(t != p.text for t, p in zip(texts, parts)):
            (game / file).write_text(head + "\n\n".join(texts) + "\n")
    for n in gone:
        f = store / n / "result.json"
        r = json.loads(f.read_text())
        r.update(installed=False, passed=False, taken_out="the route suite failed with it installed")
        f.write_text(json.dumps(r, indent=1) + "\n")
    return gone


def exports_of(part: str, game: Path = GAME) -> dict[str, str]:
    """Typed functions of PART that a part in another file calls directly (a prototype names them): function ->
    prototype. A rewrite of PART has to keep their name, signature and non-static linkage."""
    out: dict[str, str] = {}
    by = parts_by_file(game)
    mine = next(((f, p) for f, (_, ps) in by.items() for p in ps if p.owner == part), None)
    if mine is None:
        return out
    file, p = mine
    others = "\n".join(q.text for f, (_, ps) in by.items() if f != file for q in ps)
    for m in re.finditer(rf"^(?:static )?({PRIMITIVE} \*?(\w+))\(([^)]*)\)\s*\{{", p.text, re.M):
        if re.search(rf"^{re.escape(m[1])}\(", others, re.M):
            out[m[2]] = f"{m[1]}({m[3]})"
    return out


def sig_types(prototype: str) -> tuple[str, list[str]]:
    """`u32 f(u32 a, u8 *b)` -> (`u32 f`, [`u32`, `u8 *`]): the signature without the parameter names."""
    m = re.fullmatch(r"\s*(.+?)\((.*)\)\s*", prototype, re.S)
    head, params = (m[1], m[2]) if m else (prototype, "")
    types = [re.sub(r"\s*\w+$", "", " ".join(x.split())).replace(" *", " *").strip() for x in params.split(",") if x.strip() not in ("", "void")]
    return " ".join(head.split()), types


def keeps_exports(code: str, exports: dict[str, str]) -> list[str]:
    """The problems of CODE (the new text of a part) as the home of EXPORTS (exports_of(): other parts call these
    functions directly): each must still be defined, not static, with the same return and parameter types."""
    out = []
    for fn, proto in exports.items():
        m = re.search(rf"^(static\s+)?([\w ]+?\*?\s*{re.escape(fn)})\(([^)]*)\)\s*\{{", code, re.M)
        if not m:
            out.append(f"{fn} is called directly from other files and must stay defined: `{proto}`")
        elif m[1]:
            out.append(f"{fn} must not be static: other files call it directly: `{proto}`")
        elif sig_types(f"{m[2]}({m[3]})") != sig_types(proto):
            out.append(f"{fn} must keep its signature (other files call it directly): `{proto}`")
    return out


def executed() -> set[str]:
    import coverage
    import funcindex
    pcs = set().union(*coverage.load_maps(str(ROOT / "build" / "intervene" / "exec-maps-spare")).values())
    find = funcindex.unit_finder(funcindex.unit_ranges(funcindex.LIFTED_DIR))
    return {find(pc) for pc in pcs} - {None}


def ranked(game: Path = GAME, everything: bool = False) -> list[Plan]:
    """Plans, best first: the parts that end with no GUEST_CALL (and are rewritten() already) first, then the
    most wrappers; only parts a route runs unless EVERYTHING."""
    import north_star
    run = None if everything else executed()
    found = [p for p in plans(game) if run is None or p.part in run]
    return sorted(found, key=lambda p: (bool(p.left) or not north_star.rewritten(p.part), -len(p.unwrap), p.part))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    for n in ("list", "apply", "stats"):
        p = sub.add_parser(n)
        p.add_argument("--game", default=str(GAME))
        if n == "list":
            p.add_argument("--all", action="store_true", help="also parts no route runs")
            p.add_argument("--limit", type=int, default=20)
        if n == "apply":
            p.add_argument("names", nargs="+")
            p.add_argument("--no-store", action="store_true")
    a = ap.parse_args()
    game = Path(a.game)
    if a.cmd == "list":
        for p in ranked(game, a.all)[:a.limit]:
            print(f"{p.part}\t{len(p.unwrap)} wrappers\tleft: {', '.join(p.left) or '-'}")
    elif a.cmd == "apply":
        done = apply(a.names, game, None if a.no_store else OUT)
        print(json.dumps({n: len(r["callees"]) for n, r in done.items()}))
    else:
        import north_star
        ps = plans(game)
        full = [p for p in ps if not p.left and north_star.rewritten(p.part)]
        run = executed()
        print(f"{len(ps)} parts with wrappers that can go ({sum(len(p.unwrap) for p in ps)} wrappers); "
              f"{len(full)} of them end at level 1; {sum(1 for p in ps if p.part in run)} run in a route "
              f"({sum(1 for p in full if p.part in run)} of the level 1 ones)")


if __name__ == "__main__":
    main()
