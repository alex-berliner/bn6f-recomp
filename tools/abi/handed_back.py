#!/usr/bin/env python3
"""Emulated registers R4-R9 and R11 that a typed C function has overwritten and that somebody still relies on.

A typed function keeps the CPU's own registers, not the emulated ones: the wrappers it calls through write them. Two faults follow:

  read         code reads R4-R11 after a call to a typed function of another part that may have overwritten the register
               (emailMenu_runSubStateTick_8127ACC, 2026-12-31: five routes)
  handed back  an adapter (`Next NAME(void)`) returns with such a register, although the original keeps it
               (battle_runStatePhaseHandler_8009734, 2026-12-31: three routes)

The function test often passes both, since a single call does not show what the caller does with the register next.

  tools/abi/handed_back.py [DIR]          the faults that tools/abi/handed_back_known.tsv does not name (exit 1 when there are any)
  tools/abi/handed_back.py --json [DIR]   the same as JSON, for tools/gate.py
  tools/abi/handed_back.py --test         its own tests
  tools/abi/handed_back.py --unused       rows of the known list that no longer apply

What the original may leave changed comes from its assembly: its own writes and those of its callees, without what it pushes and pops. A call
through a table or an address is followed through the handlers that the C names; with none named, every register counts as changed.
"""
import argparse
import collections
import functools
import hashlib
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path[:0] = [str(ROOT / p) for p in ("tools", "tools/abi", "tools/convert", "tools/verify")]
import fixed_args  # noqa: E402
import tree  # noqa: E402

CACHE = ROOT / "build/handed-back-original.json"
KNOWN = ROOT / "tools/abi/handed_back_known.tsv"
REGS = [f"R{i}" for i in range(4, 12) if i != 10]
WRITE = re.compile(r"\b(R[4-9]|R11)\s*(?:[-+|&^*]|<<|>>)?=(?!=)")
READ = re.compile(r"\b(R[4-9]|R11)\b(?!\s*(?:[-+|&^*]|<<|>>)?=(?!=))")
RESTORE = re.compile(r"\b(R[4-9]|R11)\s*=\s*(?:saved|old|entry|keep|kept)\w*\s*[;,]")
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
RESULT = re.compile(r"return \(\w*call_\w+\)\s*\{.*?\};", re.S)  # a wrapper that packs the registers it was left
NAME = re.compile(r"\s*(\w+)")

Key = tuple[str, str]  # part, function


class Original:
    """What the assembly of each function uses and may change. Reading it takes minutes, so the facts are kept in build/ until it changes."""

    def __init__(self) -> None:
        import contract_outputs as co
        key = co.source_key() + hashlib.sha1(Path(__file__).read_bytes()).hexdigest()
        try:
            stored = json.loads(CACHE.read_text())
        except (OSError, ValueError):
            stored = {}
        if stored.get("key") != key:
            stored = {"key": key, "facts": self.read(co)}
            CACHE.parent.mkdir(exist_ok=True)
            tmp = CACHE.with_suffix(f".{os.getpid()}")
            tmp.write_text(json.dumps(stored))
            tmp.replace(CACHE)
        self.facts = stored["facts"]

    @staticmethod
    def read(co) -> dict[str, dict]:
        low = {r: co.mask([r.lower()]) for r in REGS}
        out = {}
        for n, f in co.analysis().p.funcs.items():
            saved = written = 0
            called, unnamed = set(), False
            for x in f.steps:
                saved |= x.saved
                if x.kind != "ret":
                    written |= x.writes
                if x.kind in ("call", "tail", "ctail") and x.target:
                    called.add(x.target[0])
                elif x.kind in ("call", "icall", "opaque", "tail", "ctail"):
                    unnamed = True
            out[n] = {"saves": [r for r in REGS if saved & low[r]], "writes": [r for r in REGS if written & low[r]],
                      "calls": sorted(called), "unnamed": unnamed,
                      "uses": sorted(r.upper() for r in co.used_inputs(n) or ()),
                      "changes": sorted(r.upper() for r in co.may_change(n) or ())}
        return out

    def uses(self, name: str) -> list[str]:
        return self.facts.get(name, {}).get("uses", [])

    def changes(self, name: str) -> list[str]:
        return self.facts.get(name, {}).get("changes", [])

    def left_changed(self, named: dict[str, tuple[set[str], bool]]) -> dict[str, set[str]]:
        """function -> registers its original may leave changed. NAMED: part -> (the functions its C calls, calls an address)."""
        own, saves, calls, out = {}, {}, {}, {}
        for n, f in self.facts.items():
            called, unnamed = set(f["calls"]), f["unnamed"]
            saves[n] = set(f["saves"])
            own[n] = set(f["writes"]) - saves[n]
            if unnamed:
                by_c = named.get(n)
                if by_c is None or by_c[1]:
                    own[n] = set(REGS) - saves[n]
                else:
                    called |= by_c[0]
            calls[n], out[n] = called, set(own[n])
        users = collections.defaultdict(set)
        for n, cs in calls.items():
            for c in cs:
                users[c].add(n)
                if c not in out:
                    out[n] |= set(REGS) - saves[n]
        todo = set(out)
        while todo:
            c = todo.pop()
            for n in users[c]:
                new = out[c] - saves[n] - out[n]
                if new:
                    out[n] |= new
                    todo.add(n)
        return out


class Code:
    """The functions of the C parts, and what each does to the emulated registers."""

    def __init__(self, parts: dict[str, str], original) -> None:
        self.original = original
        self.body: dict[Key, str] = {}
        self.kind: dict[Key, str] = {}
        self.defs = collections.defaultdict(list)
        for n, text in parts.items():
            try:
                functions = fixed_args.Part(text).functions
            except Exception:
                continue
            for f, (_, _, body, kind) in functions.items():
                self.body[n, f], self.kind[n, f] = body, kind
                if kind != "Next":
                    self.defs[f].append((n, f))
        self.called = {k: [(m, self.target(k[0], m[1])) for m in CALL.finditer(b)] for k, b in self.body.items()}
        self.overwritten = self._overwritten()

    def target(self, part: str, name: str) -> Key | None:
        found = self.defs.get(name, [])
        return next((k for k in found if k[0] == part), found[0] if len(found) == 1 else None)

    def _overwritten(self) -> dict[Key, set[str]]:
        restored = {k: set(RESTORE.findall(b)) for k, b in self.body.items()}
        out = {k: set(WRITE.findall(b)) - restored[k] for k, b in self.body.items()}
        users = collections.defaultdict(set)
        for k, cs in self.called.items():
            for _, t in cs:
                if t and t != k:
                    users[t].add(k)
        todo = set(out)
        while todo:
            t = todo.pop()
            for k in users[t]:
                new = out[t] - restored[k] - out[k]
                if new:
                    out[k] |= new
                    todo.add(k)
        return out

    @functools.lru_cache(None)
    def events(self, key: Key) -> tuple:
        text = self.body[key]
        body = RESULT.sub(lambda m: " " * len(m[0]), text)
        out = []
        for m, t in self.called[key]:
            if body[m.start()] == " ":
                continue
            if m[1] == "GUEST_CALL":
                name = NAME.match(body[m.end():])
                out.append((m.start(), "guest", name[1] if name else ""))
            elif t and t != key:
                out.append((closing(body, m.end() - 1), "call", t))
        out += [(m.start(), "read", m[1]) for m in READ.finditer(body)]
        out += [(end_of(body, m.start()), "write", m[1]) for m in WRITE.finditer(body)]
        return tuple(sorted(out, key=lambda e: e[0]))

    @functools.lru_cache(None)
    def walk(self, key: Key, entry: tuple = (), depth: int = 0) -> tuple[tuple, tuple]:
        """(reads of overwritten registers, overwritten registers at the end) of KEY, entered with ENTRY: ((register, by whom), ...)"""
        bad, reads = dict(entry), []
        if depth > 6:
            return (), entry
        for _, what, x in self.events(key):
            if what == "write":
                bad.pop(x, None)
            elif what == "read":
                if x in bad:
                    reads.append((key, x, bad[x]))
            elif what == "guest":
                reads += [(key, r, bad[r]) for r in sorted(self.original.uses(x)) if r in bad]
                for r in self.original.changes(x):
                    bad.pop(r, None)
            elif x[0] == key[0]:
                inner, end = self.walk(x, tuple(sorted(bad.items())), depth + 1)
                reads += inner
                bad = dict(end)
            else:
                bad |= dict.fromkeys(self.overwritten[x], x[1])
        return tuple(reads), tuple(sorted(bad.items()))

    def named(self) -> dict[str, tuple[set[str], bool]]:
        out: dict[str, tuple[set[str], bool]] = {}
        for k, cs in self.called.items():
            names, address = out.get(k[0], (set(), False))
            for m, t in cs:
                if t and t[0] != k[0]:
                    names.add(t[0])
                if m[1] == "GUEST_CALL":
                    guest = NAME.match(self.body[k][m.end():])
                    names |= {guest[1]} if guest else set()
                address |= m[1] == "GUEST_CALL_ADDR"
            out[k[0]] = names, address
        return out

    def faults(self) -> list[dict]:
        changed = self.original.left_changed(self.named())
        out = {}
        for k, kind in self.kind.items():
            if kind != "Next":
                continue
            reads, end = self.walk(k)
            for (part, f), r, by in reads:
                out[part, f, r, "read"] = by
            if k[0] == k[1] and k[1] in changed:
                for r, by in end:
                    if r not in changed[k[1]]:
                        out[k[0], k[1], r, "handed back"] = by
        return [dict(part=p, function=f, reg=r, fault=what, by=by) for (p, f, r, what), by in sorted(out.items())]


def closing(text: str, i: int) -> int:
    depth = 0
    for j in range(i, len(text)):
        depth += (text[j] == "(") - (text[j] == ")")
        if depth == 0:
            return j
    return i


def end_of(text: str, i: int) -> int:
    """The end of the assignment at I: `R4 = a, R5 = b;` are two."""
    depth = 0
    for j in range(i, len(text)):
        if text[j] in "({[":
            depth += 1
        elif text[j] in ")}]":
            depth -= 1
        if text[j] == ";" or depth < 0 or (text[j] == "," and depth == 0):
            return j
    return len(text)


def known() -> dict[tuple[str, str, str], str]:
    rows = [line.split("\t") for line in KNOWN.read_text().splitlines() if line and not line.startswith("#")] if KNOWN.exists() else []
    return {(f, r, what): why for f, r, what, why in rows}


def message(v: dict) -> str:
    if v["fault"] == "read":
        return f"reads {v['reg']} after {v['by']}(), a typed function that may have overwritten it: keep the value in a local"
    return f"hands back {v['reg']} as {v['by']}() left it, the original keeps it: save it first and restore it (u32 saved = {v['reg']})"


def self_test() -> int:
    class Fake:
        uses = changes = staticmethod(lambda name: frozenset({"R5"}) if name == "guest_user" else frozenset())
        left = {"far": {"R5"}}

        def left_changed(self, named):
            return {n: self.left.get(n, set()) for n in named}
    far = "void far_typed(void) {\n    R5 = 1;\n    GUEST_CALL(other);\n}\n\nNext far(void) {\n    far_typed();\n    RETURN_TO_CALLER();\n}\n"
    cases = {
        "hands back": ("    far_typed();\n", ["handed back"]),
        "keeps": ("    u32 saved_r5 = R5;\n    far_typed();\n    R5 = saved_r5;\n", []),
        "keeps, comma": ("    u32 saved_r4 = R4, object = R5;\n    far_typed();\n    R4 = saved_r4, R5 = object;\n", []),
        "reads": ("    u32 saved_r5 = R5;\n    far_typed();\n    use(R5);\n    R5 = saved_r5;\n", ["read"]),
        "reads before": ("    u32 saved_r5 = R5;\n    use(R5);\n    far_typed();\n    R5 = saved_r5;\n", []),
        "reads through a guest call": ("    u32 saved_r5 = R5;\n    far_typed();\n    GUEST_CALL(guest_user);\n    R5 = saved_r5;\n", ["read"]),
    }
    failed = 0
    for name, (body, want) in cases.items():
        parts = {"far": far, "near": "Next near(void) {\n" + body + "    RETURN_TO_CALLER();\n}\n"}
        got = [v["fault"] for v in Code(parts, Fake()).faults() if v["part"] == "near"]
        if got != want:
            failed += 1
            print(f"FAIL {name}: {got}, not {want}")
    print(f"{len(cases) - failed} of {len(cases)} cases right")
    return failed


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("dir", nargs="?", type=Path, default=ROOT / "cport/src/game")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--test", action="store_true")
    ap.add_argument("--unused", action="store_true")
    a = ap.parse_args()
    if a.test:
        return 1 if self_test() else 0
    found = Code(tree.parts(a.dir), Original()).faults()
    listed = known()
    new = [v for v in found if (v["function"], v["reg"], v["fault"]) not in listed]
    if a.unused:
        here = {(v["function"], v["reg"], v["fault"]) for v in found}
        print(*("\t".join(k) for k in listed if k not in here), sep="\n")
        return 0
    if a.json:
        print(json.dumps([v | {"message": message(v)} for v in new]))
    else:
        for v in new:
            print(f"{v['part']}: {v['function']} {message(v)}")
        print(f"{len(new)} faults, {len(found) - len(new)} known", file=sys.stderr)
    return 1 if new else 0


if __name__ == "__main__":
    sys.exit(main())
