#!/usr/bin/env python3
"""Types for the memory a typed function reaches through a `u32` parameter.

  tools/param_types.py stats              flows of parameters, and what type each gets
  tools/param_types.py show FUNCTION      the flows FUNCTION's parameters are in: members, accesses, type
  tools/param_types.py header [--write]   the record types of the flows that have no known struct (bn6f_records.h)

`static u32 f(u32 owner) { return LD32(owner + 0x10); }` cannot become idiomatic while `owner` has no type, and one function
alone rarely shows which object it is. So the tool follows the value: a parameter handed on to another function's
parameter is the same object, through a direct call, through an adapter (`Next g(void) { g_body(R5); }`), and through a
generated wrapper (`R5 = r5; GUEST_CALL(g);`). All parameters one value reaches are a flow. Its type:

  known struct   some member of the flow has the type `T *`, and T has a field at every offset and width any member uses
  element        every access has one width and is an element (`p[i]`, `*p`): `u8 *`, `u16 *`, `s8 *`, ...
  record         otherwise, a struct for the whole flow (data_types.infer_record): a field for each offset and width any
                 member uses, named `unk_<offset>`: the layout the code shows, not a meaning. One type per flow, so
                 a meaning found in one function later names the field for all of them

No type (the reason in `stats`): two structs in one flow, a struct without a field one member uses (it needs the member:
tools/abi/gen_structs.py), an index that is not scaled, accesses no struct can hold.

struct_pass uses the types (`struct_pass.py ... --params`): the body starts with `T *p = G(T, p_addr);` and reads p->unk_10;
struct_sig then moves the type into the signature, and only the adapters convert.
"""
from __future__ import annotations

import argparse
import dataclasses
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import data_types as dt  # noqa: E402
import struct_pass as sp  # noqa: E402

GAME = ROOT / "cport" / "src" / "game"
# names (camel or snake case) of a term that is an address, and of a parameter that is a number
ADDRESS_LIKE = re.compile(r"(?i:ptr|addr|table|base|pointer)|uintptr_t|\.r\d+$|^A_")
NUMBER_LIKE = re.compile(r"(?i:index|idx|offset|_id|count|num|amount|row|col)$|Id$")
FAR = 0x10000                # no object is this big: a constant beyond it is an address, and what is added to it a number
SMALL = "a small number"     # an argument that is a constant between 0 and FAR: nothing lies there, so the parameter is a number
Node = tuple[str, str]      # (function, parameter), or (unit, "R5"): the register the unit is entered with


@dataclasses.dataclass
class Flow:
    nodes: list[Node]
    accesses: list[dt.Access]
    structs: set[str]
    type: str = ""
    kind: str = ""             # known struct | element | record | none
    why: str = ""
    record: dt.Record | None = None


class Flows:
    def __init__(self, game: Path = GAME) -> None:
        self.up: dict[Node, Node] = {}
        self.acc: dict[Node, list[dt.Access]] = defaultdict(list)
        self.known: dict[Node, str] = {}
        self.index: set[Node] = set()                          # parameters added to another address: numbers
        self.params: dict[str, list[str]] = {}
        self.defined: Counter = Counter()
        self.calls: list[tuple[str, list[str], str]] = []     # callee, argument texts, caller
        parts = [(p.owner, p.text) for _, p in sp.game_parts(game)]
        self.static: dict[str, set[str]] = defaultdict(set)    # name -> the parts that define a static function of it
        for owner, text in parts:
            for d in re.finditer(r"^static\s[^;{}()=]*?\b(\w+)\s*\([^;{}]*\)\s*\{", sp.blank(text), re.M):
                self.static[d[1]].add(owner)
        for owner, text in parts:
            self.scan(owner, text)
        for callee, args, caller in self.calls:
            names = self.params.get(callee)
            if names and self.defined[callee] == 1 and len(names) == len(args):
                for n, a in zip(names, args):
                    if a == SMALL:
                        self.index.add((callee, n))
                        continue
                    if self.generic((callee, n)):        # a byte copy takes any object: its caller casts
                        continue
                    if src := self.source(a, caller):
                        self.join((callee, n), src)

    # -- union-find --------------------------------------------------------------------------------

    def find(self, n: Node) -> Node:
        while self.up.get(n, n) != n:
            self.up[n] = self.up.get(self.up[n], self.up[n])
            n = self.up[n]
        return n

    def join(self, a: Node, b: Node) -> None:
        self.up.setdefault(a, a)
        self.up.setdefault(b, b)
        self.up[self.find(a)] = self.find(b)

    def generic(self, n: Node) -> bool:
        """The parameter N only reads and writes bytes or halfwords as elements (a copy, a fill, a checksum)."""
        return n in self.acc and n not in self.known and self.typed(Flow([n], self.acc[n], set())).kind == "element" \
            and any(a.iterms for a in self.acc[n])

    # -- the code ----------------------------------------------------------------------------------

    def key(self, name: str, owner: str) -> str:
        """The name of a function in a flow: a static function whose name another part defines too is this part's own."""
        return f"{owner}:{name}" if owner in self.static.get(name, ()) and len(self.static[name]) > 1 else name

    def source(self, arg: str, caller: str) -> Node | None:
        """The parameter (or entry register) of CALLER that the argument ARG is, unchanged."""
        t = arg.strip()
        g = re.fullmatch(r"G\(\s*\w+\s*,\s*(.*)\)", t, re.S)
        t = sp.unwrap_casts((g[1] if g else t).strip())
        return (caller, t) if t in self.params.get(caller, []) or re.fullmatch(r"R(?:1[0-2]|\d)", t) else None

    def small(self, arg: str, consts: dict) -> bool:
        g = re.fullmatch(r"\s*G\(\s*\w+\s*,\s*(.*)\)\s*", arg, re.S)
        t = sp.unwrap_casts((g[1] if g else arg).strip())
        m = sp.model()
        if not (t in consts or t in m.defines or re.match(r"\(*\d", t)):
            return False
        v = None if t in m.offsets else dt.const_value(t, consts, m.defines, {}, m.offsets)
        return v is not None and 0 < v < FAR

    def scan(self, owner: str, text: str) -> None:
        import lint
        m, b = sp.model(), sp.blank(text)
        consts = {**sp.local_defines(text), **dt.enum_constants(text)}
        for fn in lint.scan_file("part.c", text):
            if not fn.body or fn.name.startswith("<"):
                continue
            me = self.key(fn.name, owner)
            lo, hi = fn.body[0], fn.body[1] + 1
            head = re.search(r"\(([^()]*)\)\s*$", b[:lo])
            names, u32s = [], set()
            for p in (head[1].split(",") if head else []):
                q = re.fullmatch(r"\s*(?:const\s+)?(\w+)\s*(\*?)\s*(\w+)\s*", p)
                if not q:
                    if p.strip() not in ("", "void"):
                        names.append("?")
                    continue
                names.append(q[3])
                if q[2] and m.struct(q[1]):
                    self.known[me, q[3]] = m.canon(q[1])
                elif not q[2] and q[1] == "u32":
                    u32s.add(q[3])
            self.params[me] = names
            self.defined[me] += 1
            body = b[lo:hi]
            writes = re.compile(r"\b(\w+)\s*(?:=(?!=)|[-+*/%&|^]=|<<=|>>=|\+\+|--)")
            changed = set(writes.findall(body))
            for c in re.finditer(r"(?<![\w.>])([A-Za-z_]\w*)\s*\(", body):
                q = sp.match_paren(b, lo + c.end() - 1)
                args = [b[x:y] for x, y in sp.split_top(b, lo + c.end(), q)] if q > 0 else []
                if c[1] == "GUEST_CALL" and args:        # a wrapper: `R5 = r5; GUEST_CALL(g);`
                    for r in re.finditer(r"\b(R(?:1[0-2]|\d))\s*=\s*(\w+)\s*;", body[:c.start()]):
                        if r[2] in names and r[2] not in changed:
                            self.join((args[0].strip(), r[1]), (me, r[2]))
                elif c[1] not in sp.KEYWORDS and not c[1].isupper():
                    # an entry register is the caller's until something writes it (`R0 = f(R5)` writes after the call)
                    before = body[:max(body.rfind(x, 0, c.start()) for x in ";{}") + 1]
                    wrote = (changed - {r for r in changed if re.fullmatch(r"R\d+", r)}) | set(writes.findall(before))
                    self.calls.append((self.key(c[1], owner), [SMALL if self.small(a, consts) else "" if sp.unwrap_casts(re.sub(r"^\s*G\(\s*\w+\s*,(.*)\)$", r"\1", a.strip(), flags=re.S).strip()) in wrote
                                              else a for a in args], me))
            for w in list(u32s):                         # `T *p = G(T, w)`: struct_pass or a hand gave it a type already
                if g := re.search(rf"\bG\(\s*(\w+)\s*,\s*{w}\s*\)", body):
                    if m.struct(g[1]):
                        self.known[me, w] = m.canon(g[1])
            if fn.kind == "typed" and not fn.name.startswith("call_") and not fn.exception:
                self.accesses(me, text, b, lo, hi, u32s - changed, consts)

    def accesses(self, me: str, text: str, b: str, lo: int, hi: int, roots: set[str], consts: dict) -> None:
        m = sp.model()
        ptr = dt.label_pointers(text, b, lo, hi, consts, roots)
        for mm in sp.ACCESS.finditer(b, lo, hi):
            p = mm.end() - 1
            arg = sp.split_top(b, p + 1, sp.match_paren(b, p))[0]
            terms = sp.sum_terms(b, *arg)
            if not terms:
                continue
            base, full, its, hint = [], 0, [], ""
            for a, z in terms:
                t = sp.unwrap_casts(b[a:z].strip())
                if base and t in roots:              # `table + offset`, both parameters: the first is the address
                    its.append((t, None))
                elif t in roots:
                    base.append([(t, 0, ())])
                elif t in ptr and ptr[t][0].label.startswith("@"):
                    base.append([(x[0][1:], x[1], x[2]) for x in dt.pointer_offsets(ptr[t])])
                else:
                    v = dt.const_value(t, consts, m.defines, dt.label_addresses(), m.offsets)
                    if t in m.offsets:
                        hint = m.offsets[t][1]
                    if v is not None:
                        full += v
                    else:
                        its.append((t, dt.term_scale(t, consts, m.defines, dt.label_addresses(), m.offsets)))
            if len(base) != 1:
                continue
            # `index + row.address`, `offset + entry`: the other term is the address, whatever the order
            other = [t for t, k in its if k is None and t not in roots]
            if any(t in ptr or ADDRESS_LIKE.search(t) for t in other) or \
                    any(k is None for _, k in its) and any(NUMBER_LIKE.search(r[0]) for r in base[0]):
                self.index |= {(me, r[0]) for r in base[0]}
                continue
            first = sp.unwrap_casts(b[terms[0][0]:terms[0][1]].strip())
            if sp.IDENT.fullmatch(first) and first not in roots and first not in ptr:     # `row + number`: ROW is the address
                self.index |= {(me, r[0]) for r in base[0]}
                continue
            if any(FAR <= full + r[1] & 0xFFFFFFFF < (1 << 32) - FAR for r in base[0]):        # `LD8(0x0800FCBC + code)`: the constant is the address
                self.index |= {(me, r[0]) for r in base[0]}
                continue
            for root, off, more in base[0]:
                self.acc[me, root].append(dt.Access(root, mm[1], int(mm[2]), full + off, bool(its or more), False, me, 0,
                                                         text[mm.start():p + 40].split("\n")[0][:60], False, full + off,
                                                         dt.merge_scales(more + tuple(its)), hint))

    # -- the type of each flow ---------------------------------------------------------------------

    def flows(self) -> list[Flow]:
        nodes = set(self.acc) | set(self.known) | set(self.up)
        by: dict[Node, list[Node]] = defaultdict(list)
        for n in nodes:
            by[self.find(n)].append(n)
        out = []
        for ns in by.values():
            if set(ns) & self.index:
                continue
            acc = [a for n in sorted(ns) for a in self.acc.get(n, [])]
            if acc:
                out.append(self.typed(Flow(sorted(ns), acc, {self.known[n] for n in ns if n in self.known})))
        out.sort(key=lambda f: f.nodes[0])
        taken: Counter = Counter()
        for f in out:                       # two flows of one name (two static functions): the later ones get a number
            if f.record:
                taken[f.record.label] += 1
                if (k := taken[f.record.label]) > 1:
                    f.record.label += f"_{k}"
                    f.type = f.record.type
        return out

    def typed(self, f: Flow) -> Flow:
        m = sp.model()
        structs = {s for s in f.structs if not (s == "ObjectHeader" and len(f.structs) > 1)}
        if structs:
            if len(structs) > 1:
                f.kind, f.why = "none", "two structs in one flow"
                return f
            s = structs.pop()
            size = m.sizes.get(s) or dt.record_sizes().get(s)
            miss = [a for a in f.accesses if a.iterms or not any(not lf.typed or a.op != "ST" for lf in m.at_offset(s, a.full, a.width))]
            f.type = s
            f.kind, f.why = ("none", f"{s} has no such member") if miss else ("known struct", f"{size} bytes")
            return f
        widths = {a.width for a in f.accesses}
        scales = {k for a in f.accesses for _, k in a.iterms}
        if len(widths) == 1:
            e = widths.copy().pop() // 8
            if scales <= {e} and all(a.full % e == 0 for a in f.accesses) and (scales or {a.full for a in f.accesses} == {0}) \
                    or e == 1 and scales == {None}:
                f.kind, f.type = "element", dt.CTYPE[8 * e, all(a.op == "LDS" for a in f.accesses)]
                return f
        r = dt.infer_record("x", f.accesses, 0x02000000, False, None)
        if isinstance(r, str):
            f.kind, f.why = "none", r
            return f
        fn, p = min((n for n in f.nodes if n in self.acc), key=lambda n: (address(n[0]), n))
        r.label, f.kind, f.record = f"{fn.split(':')[-1]}_{p}", "record", r
        f.type = r.type
        return f


def address(fn: str) -> int:
    """The address at the end of a name (`sub_80C97B4`), so that a flow's name does not move when one is added later."""
    m = re.search(r"_(80[0-9A-Fa-f]{5}|81[0-9A-Fa-f]{5})$", fn)
    return int(m[1], 16) if m else 1 << 32


def typedef(f: Flow) -> str:
    r = f.record
    assert r
    who = ", ".join(f"{a}({b})" for a, b in f.nodes if not b.startswith("R") and not a.startswith("call_"))
    text = "\n".join(l for l in dt.typedef_text(r, 0).splitlines() if "offsetof(" not in l) + "\n"    # sizeof holds the pads
    first = text.index("\n")
    shape = f"a table of records, stride {r.stride}" if r.stride else "one record"
    return (f"/* 0x00000000 {r.type}: {shape}, {r.size} bytes, what these parameters point to: {who[:300]}; field names are "
            f"offsets, not meanings (python3 tools/param_types.py show {f.nodes[0][0]}) */" + text[first:])


def table(game: Path = GAME) -> dict[Node, tuple[str, int]]:
    """{(function, parameter): (type, sizeof)} for struct_pass: every parameter of a flow with a type."""
    m, out = sp.model(), {}
    sizes = dt.record_sizes()
    for f in Flows(game).flows():
        if f.kind == "none":
            continue
        size = sp.SCALAR[f.type][0] // 8 if f.kind == "element" else sizes.get(f.type) or m.sizes.get(f.type)
        if size:
            out |= {n: (f.type, size) for n in f.nodes}
    return out


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("stats")
    sub.add_parser("show").add_argument("name")
    sub.add_parser("header").add_argument("--write", action="store_true")
    a = ap.parse_args()
    fl = Flows().flows()
    if a.cmd == "stats":
        c, w = Counter(f.kind for f in fl), Counter(f.why for f in fl if f.kind == "none")
        print(f"{len(fl)} flows with an access: " + ", ".join(f"{k} {n}" for k, n in c.most_common()))
        print("parameters typed:", sum(1 for f in fl if f.kind != "none" for n in f.nodes if not n[1].startswith("R")))
        for k, n in w.most_common(14):
            print(f"  {n:4} {k}")
    elif a.cmd == "show":
        for f in fl:
            if any(n[0].split(":")[-1] == a.name for n in f.nodes):
                print(f"{f.kind} {f.type} {f.why}: " + ", ".join(f"{x}({y})" for x, y in f.nodes))
                for x in f.accesses:
                    print(f"  {x.source}: {x.op}{x.width} at {x.full:#x}{' + ' + ' + '.join(f'{t} (x{k})' for t, k in x.iterms) if x.iterms else ''}")
                if f.record:
                    print(typedef(f))
    else:
        text = dt.RECORDS.read_text()
        have = set(re.findall(r"^typedef struct (\w+)", text, re.M))
        new = [f for f in fl if f.record and f.type not in have]
        print(f"{len(new)} new record types")
        if a.write:
            dt.RECORDS.write_text(text.rstrip("\n") + "\n\n" + "\n".join(typedef(f) for f in new))


if __name__ == "__main__":
    main()
