#!/usr/bin/env python3
"""Carry the values a direct call leaves out up to the callers whose contract needs them. No model.

  tools/carry_up.py needs NAME...            the direct typed callers of NAME and the registers their contracts need from it
  tools/carry_up.py repair CALLER:REG[,REG]... [--dry]   repair these callers (`GiveFolder:r2,r3`)
  tools/carry_up.py rounds NAME... [-j 8] [--rounds 6]   retest NAME and its callers, repair what fails anew, again until nothing
                                             more can be repaired; what is left is listed with the reason

A typed function is called directly, its register adapter `Next X(void)` is not run. What the adapter writes besides the C result
(r1 to r3 mostly) then never reaches the caller, and the original's caller hands it on: its contract (contract_outputs.real_outputs())
has the register. As long as the callee's body ran guest calls the register was right by accident; a clean rewrite ends that, and the
CALLER fails the function test.

The repair reads the callee's adapter (tools/adapters.py: which value of the typed call each register holds) and lets the caller call the
function that returns everything, exported by unwrap.export(). The value then goes up in one of two forms:

  returned     the caller returned nothing and always runs the call: it returns the value, or the callee's whole result when two
               registers come from it; its adapter writes the registers
  parameter    else: `u32 *checked_index`, written where a call gives a value and left alone on the other paths; the adapter passes
               `&R3`. When other parts call the function, it keeps its signature and calls the one with the parameter.

A helper of the caller's own part gets the same parameter. Only the calls whose value is still there at the return are changed
(live_calls()). The parameter is named after the field it comes from; one named after a constant or after the callee, because the field
has no name of its own, is counted as a value without a meaning (Done.plain).

Not repaired (No, with the reason): a callee whose adapter tools/adapters.py cannot read for that register, a call inside a loop header,
after `&&`, `||` or `?`, or after another call in the same statement.
"""
from __future__ import annotations

import argparse
import copy
import dataclasses
import json
import re
import sys
from collections.abc import Iterable
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools/convert", "tools/verify", "tools/abi", "tools"):
    if str(ROOT / sub) not in sys.path:
        sys.path.insert(0, str(ROOT / sub))
import adapters  # noqa: E402
import cformat  # noqa: E402

GAME = ROOT / "cport" / "src" / "game"


class No(Exception):
    """Why a value cannot be carried up without a person or a model."""


# ── reading C ───────────────────────────────────────────────────────────────────────────────────────────────

def blank(text: str) -> str:
    """TEXT with comments, strings and preprocessor lines as spaces, every offset kept."""
    return re.sub(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'|^[ \t]*#(?:[^\n]*\\\n)*[^\n]*",
                  lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S | re.M)


def closing(text: str, at: int) -> int:
    """The offset after the bracket that closes the one at AT."""
    depth = 0
    for i in range(at, len(text)):
        depth += (text[i] in "([{") - (text[i] in ")]}")
        if depth == 0:
            return i + 1
    raise No("brackets do not match")


@dataclasses.dataclass
class Node:
    kind: str                    # simple, return, break, continue, label, default, block, if, loop, do, switch
    start: int
    end: int
    head: tuple[int, int] = (0, 0)        # the expression in the brackets of an if, a loop or a switch
    body: list[Node] = dataclasses.field(default_factory=list)
    other: list[Node] | None = None       # the else branch


def statements(t: str, at: int, end: int) -> list[Node]:
    """The statements of the blanked text T between AT and END."""
    out = []
    while True:
        while at < end and t[at].isspace():
            at += 1
        if at >= end:
            return out
        n = statement(t, at, end)
        out.append(n)
        at = n.end


def statement(t: str, at: int, end: int) -> Node:
    while t[at].isspace():
        at += 1
    if t[at] == "{":
        stop = closing(t, at)
        return Node("block", at, stop, body=statements(t, at + 1, stop - 1))
    word = m[0] if (m := re.compile(r"[A-Za-z_]\w*").match(t, at)) else ""
    if word in ("if", "for", "while", "switch"):
        op = t.index("(", at)
        cl = closing(t, op)
        inner = statement(t, cl, end)
        n = Node({"if": "if", "switch": "switch"}.get(word, "loop"), at, inner.end, (op + 1, cl - 1), [inner])
        if word == "if" and (e := re.compile(r"\s*else\b").match(t, inner.end)):
            other = statement(t, e.end(), end)
            n.other, n.end = [other], other.end
        return n
    if word == "do":
        inner = statement(t, at + 2, end)
        stop = t.index(";", closing(t, t.index("(", inner.end))) + 1
        return Node("do", at, stop, (t.index("(", inner.end) + 1, stop - 2), [inner])
    if m := re.compile(r"(?:case\b[^:;{}]*|default\s*|(?!\d)\w+\s*):(?!:)").match(t, at):
        return Node("default" if m[0].startswith("default") else "label", at, m.end())
    i = at
    while t[i] != ";":
        i = closing(t, i) if t[i] in "([{" else i + 1
    return Node(word if word in ("return", "break", "continue") else "goto" if word == "goto" else "simple", at, i + 1)


def live_calls(nodes: list[Node], calls: list[tuple[int, bool, int]]) -> tuple[set[int], bool]:
    """Of the CALLS (offset, whether it always writes the value, offset after its bracket) in a function's statements NODES, those whose value is still there when the
    function returns; and whether a path returns without any of them (the value from before the call then stays)."""
    need: set[int] = set()

    def through(a: int, b: int, live: bool) -> bool:
        for at, always, _ in sorted((c for c in calls if a <= c[0] < b), key=lambda c: c[2], reverse=True):      # an argument is worked out first
            if live:
                need.add(at)
                live = not always
        return live

    def run(ns: list[Node], live: bool, brk: bool, cont: bool, labels: list[tuple[bool, bool]] | None = None) -> bool:
        for n in reversed(ns):
            if n.kind in ("label", "default"):
                if labels is not None:
                    labels.append((live, n.kind == "default"))
            elif n.kind == "return":
                live = through(n.start, n.end, True)
            elif n.kind == "goto":
                raise No("a goto")
            elif n.kind in ("break", "continue"):
                live = brk if n.kind == "break" else cont
            elif n.kind == "simple":
                live = through(n.start, n.end, live)
            elif n.kind == "block":
                live = run(n.body, live, brk, cont, labels)
            elif n.kind == "if":
                yes = run(n.body, live, brk, cont, labels)
                no = run(n.other, live, brk, cont, labels) if n.other else live
                live = through(*n.head, yes or no)
            elif n.kind == "switch":
                entries: list[tuple[bool, bool]] = []
                run(n.body, live, live, cont, entries)
                live = through(*n.head, any(x for x, _ in entries) or live and not any(d for _, d in entries))
            else:
                head = live
                for _ in range(2):          # the value after a pass is the one before the next
                    head = through(*n.head, live or head)
                    head = run(n.body, head, live, head) or (n.kind == "loop" and live)
                live = head
        return live

    before = run(nodes, True, True, True)
    return need, before


DEFINITION = re.compile(r"^(?P<static>static )?(?P<inline>inline )?(?P<ret>(?:const |struct )*\w+(?: \**|\s+))(?P<name>\w+)\((?P<params>[^;{}()]*)\)\s*\{", re.M)


@dataclasses.dataclass
class Function:
    name: str
    ret: str
    params: str
    start: int           # of the definition
    open: int            # its `{`
    end: int             # after its `}`
    static: bool

    def names(self) -> list[str]:
        return [] if self.params.strip() in ("", "void") else [re.sub(r"\[.*", "", p).split()[-1].lstrip("*") for p in self.params.split(",")]


def functions(text: str) -> dict[str, Function]:
    """The functions the part TEXT defines, adapters too (their `ret` is `Next`)."""
    t = blank(text)
    out = {}
    for m in DEFINITION.finditer(t):
        out[m["name"]] = Function(m["name"], " ".join(m["ret"].split()), " ".join(m["params"].split()), m.start(), m.end() - 1, closing(t, m.end() - 1), bool(m["static"]))
    return out


def calls_in(t: str, a: int, b: int) -> list[tuple[int, str]]:
    return [(m.start(), m[1]) for m in re.compile(r"(?<![\w.>])([A-Za-z_]\w*)\(").finditer(t, a, b)
            if m[1] not in ("if", "for", "while", "switch", "return", "sizeof")]


def substitute(expr: str, values: dict[str, str]) -> str:
    """EXPR with the names in VALUES replaced; brackets where the value needs them."""
    def one(m: re.Match) -> str:
        v = values.get(m[1])
        if v is None:
            return m[0]
        whole = expr[:m.start()].rstrip()[-1:] in ("", "(", ",") and expr[m.end():].lstrip()[:1] in ("", ")", ",")
        return v if whole or re.fullmatch(r"[\w.>\-]+(?:\((?:[^()]|\([^()]*\))*\))?(?:(?:\.|->)\w+)*", v) else f"({v})"
    return re.sub(r"(?<![\w.>])([A-Za-z_]\w*)\b", one, expr)


# ── what a direct call leaves out ───────────────────────────────────────────────────────────────────────────

@dataclasses.dataclass
class Effect:
    """What the register REG holds after a call of the typed function CALLED, as the entry's adapter says it."""
    entry: str
    called: str                    # the function the caller calls now
    full: str                      # the function that returns everything (called itself, or the one it hands on to)
    args: list[str]                # the arguments of FULL, over CALLED's parameters
    ret: str | None                # what CALLED returns, over `result` and its parameters; None: nothing
    value: str                     # what the register holds, over the same; "" when FULL writes it through its parameter
    slot: int = -1                 # that parameter
    previous: list[int] = dataclasses.field(default_factory=list)       # arguments of FULL that take the register's value from before
    constant: bool = False
    locals: dict[str, str] = dataclasses.field(default_factory=dict)    # what CALLED declares for the pointers it hands to FULL: name -> type
    after: bool = False            # VALUE is one of these locals, filled by the call

    @property
    def always(self) -> bool:
        """Whether the register never keeps the value from before the call."""
        return self.slot < 0 and BEFORE not in self.value and not self.previous


BEFORE = "BEFORE_THE_CALL"        # in Effect.value: what the register held before


def entry_parameter(args: list[str], params: list[str], value: str, reg: str) -> str:
    """VALUE, an expression over the entry registers and `result`, over the parameters PARAMS that the adapter fills with ARGS."""
    value = re.sub(rf"\bLATE_{reg}\b", BEFORE, value)
    held = {}
    for a, p in zip(args, params, strict=True):
        if m := re.fullmatch(r"(?:\(\w+\))*\(?(R\d+)\)?|G\(\w+, (R\d+)\)", a):
            held.setdefault(m[1] or m[2], p if m[1] else f"(uintptr_t){p}")
    out = re.sub(r"\b(?:LATE_)?(R\d+)\b", lambda m: held.get(m[1], "NOT_A_PARAMETER"), value)
    if "NOT_A_PARAMETER" in out:
        raise No(f"the register holds {value}, which is no value of the typed function")
    return out


def handed_on(f: Function, text: str, full: str) -> tuple[list[str], str | None, dict[str, str]]:
    """How the wrapper F of TEXT calls FULL: the arguments, what F returns over `result` (None: nothing), and its locals with their types."""
    body = " ".join(blank(text)[f.open + 1:f.end - 1].split())
    found = calls_in(body, 0, len(body))
    if [n for _, n in found if n == full] != [full] or len(found) != 1:
        raise No(f"{f.name} does more than hand on to {full}")
    at = found[0][0]
    stop = closing(body, body.index("(", at))
    args = adapters.split_top(body[body.index("(", at) + 1:stop - 1], ",")
    plain = body[:at] + "result" + body[stop:]
    ret: str | None = None
    names: dict[str, str] = {}
    own: dict[str, str] = {}
    for s in [x.strip() for x in plain.split(";") if x.strip()]:
        if s in ("result", "(void)result") or re.fullmatch(r"\(void\)\w+", s):
            continue
        if m := re.fullmatch(r"(?!return\b)((?:const |struct )*\w+ \**)(\w+)(?: = (?:0|NULL|\{0\}))?", s):
            own[m[2]] = m[1].strip()
        elif m := re.fullmatch(r"(?:const |struct )*\w+ \**(\w+) = (result[\w.]*)", s):
            names[m[1]] = m[2]
        elif m := re.fullmatch(r"return\b(.*)", s):
            ret = substitute(re.sub(r",\s*(?=\})", "", m[1].strip()), names) or None
        else:
            raise No(f"{f.name} does more than hand on to {full}")
    return args, ret, own


class Tree:
    """The parts of cport/src/game and what each adapter says; changed in memory, written by save()."""

    def __init__(self, game: Path = GAME, callees: dict[str, Any] | None = None) -> None:
        import layout
        import unwrap
        self.game = game
        self.files = layout.read_game(game_dir=str(game))
        self.text: dict[str, str] = {}
        self.home: dict[str, str] = {}
        for f, t in self.files.items():
            if layout.PART.search(t):
                for p in layout.parts_of(f, t)[1]:
                    self.text[p.owner], self.home[p.owner] = p.text, f
        self.adapters = {f.name: a for f, a in adapters.all_adapters(game)}
        self.callees = unwrap.callees(game) if callees is None else callees
        self.owner: dict[str, str] = {}             # a function other parts can call, or an adapter -> its part
        self.defined: dict[str, dict[str, Function]] = {}
        for n, t in self.text.items():
            self.index(n, t)
        self.changed: set[str] = set()
        self.called_now: dict[str, str] = {}        # a full function by its name once exported -> its name in its part

    def with_part(self, part: str, code: str) -> Tree:
        """This tree with CODE as the text of PART: for a rewrite that is not installed."""
        new = copy.copy(self)
        new.text, new.defined, new.owner, new.adapters = dict(self.text), dict(self.defined), dict(self.owner), dict(self.adapters)
        new.index(part, f"/* ── {part} ── */\n{code}")
        for f in new.defined[part].values():
            if f.ret == "Next":
                try:
                    new.adapters[f.name] = adapters.read(f.name, new.text[part][f.open:f.end], lambda n: new.text[part][g.start:g.end]
                                                         if (g := new.defined[part].get(n)) else None)
                except adapters.Unread as e:
                    new.adapters[f.name] = str(e)
        return new

    def index(self, part: str, text: str) -> None:
        self.text[part] = text
        self.defined[part] = functions(text)
        for f in self.defined[part].values():
            if not f.static:
                self.owner[f.name] = part

    def put(self, part: str, text: str) -> None:
        self.changed.add(part)
        self.index(part, text)

    def names(self) -> set[str]:
        """Every function of the tree: a local of that name would hide it, or be taken for it by tools/layout.py."""
        return {n for d in self.defined.values() for n in d}

    def entries(self, part: str) -> list[str]:
        return [f.name for f in self.defined[part].values() if f.ret == "Next"]

    def effect(self, called: str, reg: str) -> Effect | None:
        """What REG holds after a direct call of CALLED, a typed function of another part; None: its adapter does not write REG."""
        called = self.called_now.get(called, called)
        part = self.owner.get(called)
        if part is None or self.defined[part][called].ret == "Next":
            return None
        entries = [(n, a) for n in self.entries(part) if isinstance(a := self.adapters.get(n), adapters.Adapter)]
        exact = [(n, a) for n, a in entries if a.typed == called]
        below = [(n, a) for n, a in entries if a.typed in self.defined[part] and a.typed in
                 {c for _, c in calls_in(blank(self.text[part]), self.defined[part][called].open, self.defined[part][called].end)}]
        if not (one := exact or below):
            return self.through(called, part, reg)
        entry, a = one[0]
        if reg not in a.out:
            return None
        f, full = self.defined[part][called], self.defined[part].get(a.typed)
        if full is None:
            return None
        if a.typed == called:
            args, ret, own = f.names(), None if f.ret == "void" else "result", {}
        else:
            args, ret, own = handed_on(f, self.text[part], a.typed)
        if len(args) != len(a.args):
            raise No(f"{entry}: its adapter passes other arguments")
        value = a.out[reg]
        if value == adapters.UNKNOWN:
            raise No(f"{entry}: its adapter works {reg} out in a way that is not read")
        slot = next((i for i, x in enumerate(a.args) if x.lstrip("& ") == value and x.startswith("&")), -1)
        previous = [i for i, (x, w) in enumerate(zip(a.args, args)) if x == reg and re.fullmatch(r"\w+", w) and w not in f.names()]
        if a.typed == called:
            previous = self.left_open(part, called, [i for i, x in enumerate(a.args) if x == reg])
        if slot >= 0 and re.match(r"u32 \*", full.params.split(",")[slot].strip()):
            return Effect(entry, called, a.typed, args, ret, "", slot, previous, False, own)
        value = re.sub(r"^(?:\((?:u32|uintptr_t)\)){2,}", "(uintptr_t)", value)
        filled = {x.lstrip("& "): y.lstrip("& ") for x, y in zip(a.args, args) if x.startswith("&") and y.startswith("&")}
        if set(re.findall(r"\w+", value)) & set(filled):           # what the full function wrote through a pointer of the wrapper
            value = entry_parameter(a.args, full.names(), substitute(value, filled), reg)
            return Effect(entry, called, a.typed, args, ret, value, -1, previous, False, own, True)
        if re.fullmatch(r"(?:LATE_)?R(?:[4-9]|1[01])", value) and not any(re.search(rf"\b{value}\b", x) for x in a.args):
            return Effect(entry, called, a.typed, args, ret, value.removeprefix("LATE_"), -1, previous, True, own)
        constant = not re.search(r"\bresult\b|\bR\d+\b", value)
        if constant:
            value = self.constant(entry, reg, value)
        else:
            names = f.names() if a.typed == called else full.names()
            value = entry_parameter(a.args, names, value, reg)
            if a.typed != called:
                value = substitute(value, dict(zip(names, args)))
        return Effect(entry, called, a.typed, args, ret, value, -1, previous, constant, own)

    def left_open(self, part: str, full: str, slots: list[int]) -> list[int]:
        """Of the parameters SLOTS of FULL, those for which a wrapper in its part, which has no value from before the call, passes 0."""
        out = set()
        for g in self.defined[part].values():
            if slots and g.ret != "Next" and g.name != full and any(c == full for _, c in calls_in(blank(self.text[part]), g.open, g.end)):
                try:
                    args = handed_on(g, self.text[part], full)[0]
                except No:
                    continue
                out |= {i for i in slots if i < len(args) and re.fullmatch(r"\w+", args[i]) and args[i] not in g.names()}
        return sorted(out)

    def through(self, called: str, part: str, reg: str) -> Effect | None:
        """effect() of a function that hands on to another function of its part, which has the effect."""
        f, fns = self.defined[part][called], self.defined[part]
        for _, c in calls_in(blank(self.text[part]), f.open, f.end):
            if c in fns and c != called and fns[c].ret != "Next" and (e := self.effect(c, reg)):
                args, ret, own = handed_on(f, self.text[part], c)
                put = dict(zip(fns[c].names(), args))
                return dataclasses.replace(e, called=called, args=[substitute(x, put) for x in e.args], value=substitute(e.value, put),
                                           ret=None if ret is None else substitute(ret, {"result": e.ret or ""}), locals=e.locals | own)
        return None

    def constant(self, entry: str, reg: str, value: str) -> str:
        """VALUE, a constant of ENTRY's part, as another part can write it: `NAME=0x12` when the name has to go along."""
        import unwrap
        if set(re.findall(r"[A-Za-z_]\w*", value)) <= unwrap.header_names():
            return value
        c = self.callees.get(entry)
        shown = (c.symbolic or c.adapter).out.get(reg, "?") if c and (c.symbolic or c.adapter) else "?"
        if re.fullmatch(r"\w+", value) and adapters.number(shown) is not None:
            return f"{value}={shown.strip('()')}"
        raise No(f"{entry}: {reg} holds {value}, which only its own part can write")


# ── the repair of one caller ────────────────────────────────────────────────────────────────────────────────

VERBS = r"(?:set|get|clear|run|do|load|init|reset|update|start|step|tick|store|apply|make|find|push|spawn|refresh|check|roll|end|begin|play|copy)_"


def snake(name: str) -> str:
    return re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).lower()


def value_name(e: Effect, full: Function, taken: set[str]) -> tuple[str, bool]:
    """A name for the value of E, and whether it only says where the value is from (a constant, a field without a name of its own)."""
    from model_tasks import REGISTER_NAME
    noun = re.sub(rf"^{VERBS}", "", re.sub(r"_[A-Za-z]+_\w*[0-9A-F]{7}$", "", e.full))
    plain = False
    if e.slot >= 0:
        name = full.names()[e.slot]
    elif e.constant:
        symbol = e.value.split("=")[0].split("+")[0].strip()
        name, plain = snake(re.sub(r"^A_+", "", symbol)).strip("_") + ("_address" if symbol.startswith("A_") else ""), True
    elif m := re.search(r"\bresult(?:\.\w+)*\.(\w+)", e.value):
        name = snake(m[1])
    elif e.previous:                                # the parameter that takes the value from before the call
        name = full.names()[e.previous[0]]
    else:
        name, plain = noun, True
    if REGISTER_NAME.fullmatch(name) or not re.fullmatch(r"[a-z]\w*", name) or name == e.full:
        name, plain = f"{noun}_value", True
    while name in taken:
        name += "_value" if not name.endswith("_value") else "_out"
    return name, plain


@dataclasses.dataclass
class Done:
    caller: str
    reg: str
    form: str                    # returned, parameter, kept parameter
    name: str
    plain: bool
    used: list[str]              # the callees whose full function is called now


@dataclasses.dataclass
class Site:
    function: str
    at: int
    effect: Effect | None        # None: a helper of the same part, which gets the parameter


def helper_sites(tree: Tree, part: str, reg: str, top: str) -> tuple[dict[str, list[Site]], dict[str, bool]]:
    """The calls below TOP in PART that write REG and whose value may reach TOP's return, for TOP and each helper of the part it goes
    through; and for each of these functions whether some path leaves the value from before."""
    fns, t = tree.defined[part], blank(tree.text[part])
    sites: dict[str, list[Site]] = {}
    keeps: dict[str, bool] = {}

    def look(name: str, stack: tuple[str, ...]) -> bool:
        """Whether NAME writes REG at all."""
        if name in sites:
            return bool(sites[name])
        f = fns[name]
        found: dict[int, Effect | None] = {}
        for at, c in calls_in(t, f.open, f.end):
            if c in fns and fns[c].ret != "Next":
                if c not in stack and look(c, (*stack, c)):
                    found[at] = None
            elif e := tree.effect(c, reg):
                found[at] = e
        rows = [(at, (e is not None and e.always) or (e is None and not keeps.get(name_at(t, at), True)), closing(t, t.index("(", at))) for at, e in found.items()]
        need, before = live_calls(statements(t, f.open + 1, f.end - 1), rows)
        sites[name] = [Site(name, at, found[at]) for at in sorted(need)]
        keeps[name] = before
        return bool(need)

    look(top, (top,))
    return sites, keeps


def name_at(t: str, at: int) -> str:
    return re.compile(r"\w+").match(t, at)[0]  # type: ignore[index]


def adapter_call(tree: Tree, part: str, entry: str) -> tuple[str, int, int]:
    """(typed function, offset of its `(`, offset after its `)`) in the adapter ENTRY."""
    f, t = tree.defined[part][entry], blank(tree.text[part])
    own = [(at, n) for at, n in calls_in(t, f.open, f.end) if n in tree.defined[part] and tree.defined[part][n].ret != "Next"]
    a = tree.adapters.get(entry)
    if isinstance(a, adapters.Adapter):
        own = [x for x in own if x[1] == a.typed]
    if len(own) != 1:
        raise No("its adapter does not call one typed function")
    at, name = own[0]
    op = t.index("(", at)
    return name, op, closing(t, op)


def simple_at(nodes: list[Node], at: int) -> tuple[Node, bool] | None:
    """The statement that holds the offset AT, and whether it is in the brackets of an if or a switch."""
    for n in nodes:
        if n.start <= at < n.end:
            if n.kind in ("simple", "return"):
                return n, False
            if n.head[0] <= at < n.head[1]:
                if n.kind not in ("if", "switch"):
                    raise No("a call in the brackets of a loop")
                return n, True
            return simple_at(n.body + (n.other or []), at)
    return None


class Edit:
    """Changes of a text by offset, made together."""

    def __init__(self) -> None:
        self.rows: list[tuple[int, int, str]] = []

    def add(self, a: int, b: int, new: str) -> None:
        self.rows.append((a, b, new))

    def apply(self, text: str) -> str:
        rows = [(a, b, i, new) for i, (a, b, new) in enumerate(self.rows)]      # at one offset they stay in the order they came in
        for a, b, _, new in sorted(rows, reverse=True):
            text = text[:a] + new + text[b:]
        return text


def call_text(e: Effect, params: list[str], args: list[str], pointer: str | None, full: str) -> str:
    """The call of E's full function, for a caller that passed ARGS to the parameters PARAMS. POINTER: where the value goes."""
    out = []
    for i, x in enumerate(e.args):
        if i == e.slot:
            out.append(pointer or "")
        elif i in e.previous and pointer and (e.called != e.full or args[i] == "0"):      # a caller of the full function may know the value
            out.append(f"*{pointer}")
        else:
            out.append(substitute(x, dict(zip(params, args))))
    return f"{full}({', '.join(out)})"


def repair(tree: Tree, caller: str, regs: Iterable[str], only: frozenset[str] = frozenset()) -> list[Done]:
    """Carry the registers REGS (`R3`) up through the part of the entry CALLER. The tree changes only when all of it works. When the caller has
    a parameter for the register already, only its calls of the entries ONLY change (all, when that is empty): it saw to the others itself."""
    part = tree.owner[caller]
    before = tree.text[part]
    try:
        regs = sorted(regs)
        if len(regs) > 1 and (d := returned(tree, part, caller, regs)):
            return d
        out: list[Done] = []
        for reg in regs:
            out += (returned(tree, part, caller, [reg]) if len(regs) == 1 else None) or [parameter(tree, part, caller, reg, only)]
        return out
    except No:
        tree.index(part, before)
        raise


def full_name(tree: Tree, e: Effect) -> str:
    c = tree.callees.get(e.entry)
    if e.full == e.called and not tree.defined[tree.owner[e.called]][e.full].static:
        return e.called
    if c is None or c.typed != e.full:
        raise No(f"{e.full} cannot be called from other parts")
    name = c.new_name or c.typed
    tree.called_now[name] = e.full
    tree.owner.setdefault(e.full, tree.owner[e.called])
    return name


def prototype(tree: Tree, e: Effect) -> str:
    c = tree.callees.get(e.entry)
    f = tree.defined[tree.owner[e.called]][e.full]
    if c is not None and c.typed == e.full:
        return c.prototype + ";"
    return f"{f.ret}{'' if f.ret.endswith('*') else ' '}{f.name}({f.params});"


def result_name(tree: Tree, e: Effect) -> tuple[str, str]:
    """(type, a name for a local) of the result of E's full function."""
    proto = prototype(tree, e)
    ctype = proto[:proto.index("(")].rsplit(" ", 1)[0] if "*" not in proto[:proto.index("(")] else proto[:proto.index("*") + 1]
    words = re.sub(r"_\w*[0-9A-F]{7}$", "", ctype.split()[-1] if "*" not in ctype else e.full)
    name = "_".join(snake(words).split("_")[-2:]).strip("_*") if "*" not in ctype and ctype not in ("u32", "s32", "u8", "bool", "u16") else re.sub(rf"^{VERBS}", "", e.full)
    return ctype, name


def locals_of(t: str, f: Function) -> set[str]:
    return set(re.findall(r"[A-Za-z_]\w*", t[f.start:f.end]))


def with_prototypes(text: str, protos: dict[str, tuple[str, str]]) -> str:
    """The part TEXT with the declaration of each function OLD replaced by its full one: {old: (full name, prototype)}. The old one stays
    where it is still called."""
    for old, (full, proto) in protos.items():
        t = blank(text)
        have = re.search(rf"^(?!return|else)[A-Za-z_][\w ]*[ *]{full}\([^;{{}}]*\);", t, re.M)
        m = re.search(rf"^(?!return|else)[A-Za-z_][\w ]*[ *]{old}\([^;{{}}]*\);[^\n]*\n", t, re.M)
        if m is None:
            raise No(f"{old} is not declared in the part")
        still = len(re.findall(rf"\b{old}\(", t)) > 1
        if old == full:
            continue
        new = "" if have else proto + "\n"
        text = text[:m.start()] + (text[m.start():m.end()] if still else "") + new + text[m.end():]
    return text


def add_constants(text: str, wanted: dict[str, str]) -> str:
    """The part TEXT with an enum for the constants of other parts it names now."""
    wanted = {n: v for n, v in wanted.items() if not re.search(rf"\b{n}\b\s*=|#define {n}\b", text)}
    if not wanted:
        return text
    if m := re.search(r"^enum \{\n(?:    \w+ = \w+,?\n)+(?=\};\n)", text, re.M):         # the part's plain enum of numbers takes them too
        return text[:m.end() - 1].rstrip(",") + "".join(f",\n    {n} = {v}" for n, v in wanted.items()) + "\n" + text[m.end():]
    first = min(f.start for f in functions(text).values())
    lead = re.search(r"(?:/\*(?:(?!\*/).)*\*/\s*)\Z", text[:first], re.S)
    at = lead.start() if lead else first
    return text[:at] + "enum {\n" + ",\n".join(f"    {n} = {v}" for n, v in wanted.items()) + "\n};\n\n" + text[at:]


def returned(tree: Tree, part: str, entry: str, regs: list[str]) -> list[Done] | None:
    """The form where the void typed function returns the value(s). None when it does not fit."""
    typed, op, cl = adapter_call(tree, part, entry)
    text, t = tree.text[part], blank(tree.text[part])
    f = tree.defined[part][typed]
    if f.ret != "void" or len(re.findall(rf"\b{typed}\(", t)) != 2 or re.search(r"\bGUEST_CALL", t) or re.search(r"\breturn\b", t[f.open:f.end]):
        return None
    ad = t[tree.defined[part][entry].open:tree.defined[part][entry].end]
    start = t.rindex("\n", 0, op) + 1
    if t[start:op].strip() != typed or not re.match(r"\s*;", t[cl:]) or any(re.search(rf"\b{r}\b(?!\s*=(?!=))", ad[cl - tree.defined[part][entry].open:]) for r in regs):
        return None
    found = []
    for reg in regs:
        sites, keeps = helper_sites(tree, part, reg, typed)
        if keeps[typed] or len(sites[typed]) != 1 or sites[typed][0].effect is None:
            return None
        found.append(sites[typed][0])
    e, at = found[0].effect, found[0].at
    assert e is not None
    if re.search(rf"\b{e.full}\b(?!\()", t):
        raise No(f"a local is called {e.full}, like the function to call")
    nodes = statements(t, f.open + 1, f.end - 1)
    s = next((n for n in nodes if n.start <= at < n.end), None)
    if s is None or s.kind != "simple" or any(x.at != at or x.effect.slot >= 0 or x.effect.constant or "result" not in x.effect.value for x in found if x.effect):
        return None
    if any(BEFORE in x.effect.value or x.effect.locals or x.effect.after or x.effect.previous for x in found if x.effect):
        return None
    if len(regs) > 1 and any(not re.fullmatch(r"(?:\(\w+\))*result(?:\.\w+)+", x.effect.value) for x in found if x.effect):
        return None
    stop = closing(t, t.index("(", at))
    args = adapters.split_top(text[t.index("(", at) + 1:stop - 1], ",")
    params = tree.defined[tree.owner[e.called]][e.called].names()
    full = full_name(tree, e)
    call = call_text(e, params, args, None, full)
    alone = s.start == at and t[stop:s.end].strip() == ";"
    last = s is nodes[-1]
    full_fn = tree.defined[tree.owner[e.called]][e.full]
    names = [value_name(x.effect, full_fn, set()) for x in found if x.effect]
    ctype, local = result_name(tree, e)
    here = locals_of(t, f) | tree.names()
    edit = Edit()
    if len(regs) == 1 and alone:
        name = names[0][0]
        name = name if name not in here else f"{name}_value"
        value = substitute(e.value, {"result": call} | dict(zip(params, args)))
        ret, code, back = "u32", f"return {value};" if last else f"u32 {name} = {value};", "" if last else f"    return {name};\n"
        put = f"{regs[0]} = {{}};"
    else:
        while local in here:
            local += "_result"
        code = "" if alone else text[s.start:at] + substitute(e.ret or "", {"result": local} | dict(zip(params, args))) + text[stop:s.end]
        if alone and last:
            code, back = f"return {call};", ""
        else:
            code, back = f"{ctype}{'' if ctype.endswith('*') else ' '}{local} = {call};" + (f"\n    {code}" if code else ""), ""
            back = f"    return {local};\n" if len(regs) > 1 else f"    return {substitute(e.value, {'result': local} | dict(zip(params, args)))};\n"
        ret = ctype if len(regs) > 1 else "u32"
        put = f"{regs[0]} = {{}};"
    edit.add(s.start, s.end, code)
    if back:
        edit.add(f.end - 1, f.end - 1, back)
    head = re.compile(rf"\bvoid (?={typed}\()").search(text, f.start, f.open)
    assert head
    edit.add(head.start(), head.end(), ret + ("" if ret.endswith("*") else " "))
    now = text[start:cl].strip()
    if len(regs) == 1:
        edit.add(start, t.index(";", cl) + 1, "    " + put.format(now))
    else:
        rows = [f"{r} = {substitute(x.effect.value, {'result': local})};" for r, x in zip(regs, found) if x.effect]
        edit.add(start, t.index(";", cl) + 1, f"    {ctype} {local} = {now};\n    " + "\n    ".join(rows))
    new = edit.apply(text)
    new = with_prototypes(new, {name_at(t, at): (full, prototype(tree, e))})
    new = above(new, typed, f"Returns {names[0][0]}, from {full}()." if len(regs) == 1 else f"Returns the result of {full}().")
    for p in list(tree.text):                       # the callers' declarations
        if p != part and re.search(rf"^void {typed}\(", tree.text[p], re.M):
            tree.put(p, re.sub(rf"^void {typed}\(", f"{ret}{'' if ret.endswith('*') else ' '}{typed}(", tree.text[p], flags=re.M))
    tree.put(part, new)
    return [Done(entry, r, "returned", n, p, [e.entry]) for r, (n, p) in zip(regs, names)]


def pointer_of(tree: Tree, part: str, entry: str, typed: str, op: int, cl: int, reg: str) -> str:
    """The parameter of TYPED that the adapter ENTRY already gives REG through (`&R3`, or a local it copies back), or ''."""
    a = tree.adapters.get(entry)
    args = adapters.split_top(tree.text[part][op + 1:cl - 1], ",")
    for i, x in enumerate(args):
        if x == f"&{reg}" or x.startswith("&") and isinstance(a, adapters.Adapter) and a.out.get(reg) == x.lstrip("& "):
            return tree.defined[part][typed].names()[i]
    return ""


def parameter(tree: Tree, part: str, entry: str, reg: str, only: frozenset[str] = frozenset()) -> Done:
    """The form with a parameter `u32 *NAME` that the calls below write."""
    typed, op, cl = adapter_call(tree, part, entry)
    sites, keeps = helper_sites(tree, part, reg, typed)
    if pointer_of(tree, part, entry, typed, op, cl, reg):
        f, t = tree.defined[part][typed], blank(tree.text[part])
        own = [(at, e) for at, c in calls_in(t, f.open, f.end) if c not in tree.defined[part] and (e := tree.effect(c, reg)) and (not only or e.entry in only)]
        sites = {typed: [Site(typed, at, e) for at, e in own]}
    live = [s for x in reach(sites, tree, part, typed) for s in sites[x]]
    effects = [s.effect for s in live if s.effect]
    if not effects:
        raise No(f"no direct call below it leaves {reg}")
    text, t = tree.text[part], blank(tree.text[part])
    fns = tree.defined[part]
    have = pointer_of(tree, part, entry, typed, op, cl, reg)
    if not have and not keeps[typed] and len({(e.constant, e.value) for e in effects}) == 1 and effects[0].constant and not re.search(r"\bGUEST_CALL", t):
        return in_adapter(tree, part, entry, reg, cl, effects[0])
    group = [typed, *(x for x in reach(sites, tree, part, typed) if x != typed)]
    taken = set().union(*(locals_of(t, fns[x]) for x in group))
    taken |= tree.names()
    rows = [value_name(e, tree.defined[tree.owner[e.called]][e.full], taken - {have}) for e in reversed(effects)]
    name, plain = next((r for r in rows if not r[1]), rows[0])
    if have:
        name, plain = have, False
    if have and len(group) > 1 and any(have in locals_of(t, fns[x]) for x in group[1:]):
        raise No(f"a helper has a {have} of its own")
    edit, protos, constants = Edit(), {}, {}
    for x in group:
        f = fns[x]
        nodes = statements(t, f.open + 1, f.end - 1)
        here = locals_of(t, f) | tree.names()
        for s in sites[x]:
            if s.effect is None:
                continue                            # the helper's call gets the argument below
            e = s.effect
            full = full_name(tree, e)
            protos[name_at(t, s.at)] = (full, prototype(tree, e))
            site(tree, edit, text, t, nodes, s.at, e, full, name, here, constants)
        if x != typed or not have:
            add_parameter(edit, text, f, name)
        else:                                       # it only read the value until now
            if (re.search(rf"\bconst u32 \*{name}\b", f.params) and not f.static
                    and any(q != part and re.search(rf"\b{typed}\(", tree.text[q]) for q in tree.text)):
                raise No(f"other parts pass a const pointer to {typed}")
            for m in re.finditer(rf"\bconst (?=u32 \*{name}\b)", text):
                edit.add(m.start(), m.end(), "")
    outside = {q for q in tree.text if q != part and not fns[typed].static and re.search(rf"\b{typed}\(", tree.text[q])}
    for x in group:
        if x == typed and have:
            continue
        for m in re.finditer(rf"(?<![\w.>]){x}\(", t):
            inside = next((g for g in fns.values() if g.open <= m.start() < g.end), None)
            stop = closing(t, m.end() - 1)
            if inside is None:
                if not any(g.start <= m.start() <= g.open for g in fns.values()):      # a declaration
                    void = t[m.end():stop - 1].strip() in ("", "void")
                    edit.add(m.end() if void else stop - 1, stop - 1, f"u32 *{name}" if void else f", u32 *{name}")
                continue
            if inside.ret == "Next":
                arg = f"&{reg}"
            elif inside.name in group:
                arg = name
            else:
                arg = f"&{name}"
                if (inside.open, inside.open) not in [(a - 1, b - 1) for a, b, _ in edit.rows]:
                    edit.add(inside.open + 1, inside.open + 1, f"\n    u32 {name} = 0;")
            edit.add(stop - 1, stop - 1, arg if not t[m.end():stop - 1].strip() else f", {arg}")
    new = edit.apply(text)
    new = note(new, typed, name, effects, keeps[typed]) if not have else new
    new = with_prototypes(new, protos)
    new = add_constants(new, constants)
    if outside and not have:                        # other parts keep the function they call
        f = fns[typed]
        inner = f"{typed}_with_{name}"
        new = re.sub(rf"(?<![\w.>]){typed}\(", f"{inner}(", new)
        args = ", ".join([*f.names(), f"&{name}"])
        ret = "" if f.ret == "void" else "return "
        shell = (f"\n/* The same for callers that do not need {name}. */\n{f.ret}{'' if f.ret.endswith('*') else ' '}{typed}({f.params}) {{\n"
                 f"    u32 {name} = 0;\n    {ret}{inner}({args});\n}}")
        end = functions(new)[inner].end
        new = new[:end] + "\n" + shell + new[end:]
        for x in tree.entries(part):                # so that the next register finds the function the adapter calls now
            if isinstance(a := tree.adapters.get(x), adapters.Adapter) and a.typed == typed:
                tree.adapters[x] = dataclasses.replace(a, typed=inner)
    if not new.strip():
        raise No("nothing left")
    tree.put(part, new)
    return Done(entry, reg, "kept parameter" if have else "parameter", name, plain, sorted({e.entry for e in effects}))


def in_adapter(tree: Tree, part: str, entry: str, reg: str, cl: int, e: Effect) -> Done:
    """The adapter of ENTRY writes the constant that the call of E always leaves; the typed code stays as it is."""
    text, t = tree.text[part], blank(tree.text[part])
    value, _, number = e.value.partition("=")
    end = t.index(";", cl) + 1
    rest = t[end:tree.defined[part][entry].end]
    if re.search(rf"\b{reg}\b", rest):
        raise No(f"its adapter does more with {reg}")
    text = text[:end] + f"\n    {reg} = {value}; /* what the call leaves there */" + text[end:]
    if number:
        text = add_constants(text, {value: number})
    tree.put(part, text)
    return Done(entry, reg, "in the adapter", value, True, [])


def reach(sites: dict[str, list[Site]], tree: Tree, part: str, top: str) -> list[str]:
    """TOP and the helpers of its part that its live calls go through."""
    t, out = blank(tree.text[part]), [top]
    for x in out:
        for s in sites.get(x, []):
            if s.effect is None and (n := name_at(t, s.at)) not in out:
                out.append(n)
    return out


def note(text: str, typed: str, name: str, effects: list[Effect], keeps: bool) -> str:
    """A line above TYPED that says what its new parameter gets."""
    who = list(dict.fromkeys(e.called for e in effects))
    says = f"{name} is set from the last {who[0]} call" if len(who) == 1 else f"{name} is set by the last of these calls: {', '.join(who)}"
    return above(text, typed, says + ("; it stays as it is when there is none." if keeps else "."))


def above(text: str, function: str, says: str) -> str:
    """TEXT with the sentence SAYS at the end of the comment above FUNCTION."""
    at = functions(text)[function].start
    if (m := re.search(r"[ ]?\*/\n\Z", text[:at])) and "/*" in text[:at] and "generated wrapper" not in text[text.rindex("/*", 0, at):at]:
        return text[:m.start()] + f"\n * {says} */\n" + text[at:]
    return text[:at] + f"/* {says} */\n" + text[at:]


def own_constants(tree: Tree, e: Effect) -> list[tuple[str, str]]:
    """The constants of its own part that the function E.called passes on, with their numbers: the caller has to name them now."""
    import unwrap
    part = tree.owner[e.called]
    words = set(re.findall(r"(?<![\w.>])[A-Z][A-Z0-9_]*\b", " ".join([*e.args, e.ret or "", e.value]))) - unwrap.header_names() - {BEFORE}
    out = []
    for w in sorted(words):
        if (n := unwrap.number_of(w, tree.text[part])) is not None:
            out.append((w, str(n)))
        elif not re.fullmatch(r"R\d+|NULL", w):
            raise No(f"{e.called} passes on {w}, which only its own part knows")
    return out


def add_parameter(edit: Edit, text: str, f: Function, name: str) -> None:
    op = text.index("(", text.index(f.name, f.start))
    cl = text.rindex(")", op, f.open)
    if f.params.strip() in ("", "void"):
        edit.add(op + 1, cl, f"u32 *{name}")
    else:
        edit.add(cl, cl, f", u32 *{name}")


def site(tree: Tree, edit: Edit, text: str, t: str, nodes: list[Node], at: int, e: Effect, full: str, name: str, here: set[str],
         constants: dict[str, str]) -> None:
    """Change one call of E in the statement around AT so that *NAME gets the value."""
    found = simple_at(nodes, at)
    if found is None:
        raise No("a call outside any statement")
    s, head = found
    op = t.index("(", at)
    stop = closing(t, op)
    args = [" ".join(x.split()) for x in adapters.split_top(text[op + 1:stop - 1], ",")]
    params = tree.defined[tree.owner[e.called]][e.called].names()
    if len(args) != len(params):
        raise No(f"{e.called} is called with other arguments")
    first = s.head[0] if head else s.start
    if re.search(r"&&|\|\||\?", t[first:at]) or [c for c in calls_in(t, first, at) if closing(t, t.index("(", c[0])) <= at and not c[1].isupper()]:
        raise No(f"the call of {e.called} is not the first thing its statement does")
    line = t.rfind("\n", 0, s.start) + 1
    pad = re.match(r"[ \t]*", t[line:])[0]                          # type: ignore[index]
    env = dict(zip(params, args))
    alone = s.start == at and t[stop:s.end].strip() == ";" and not head
    if e.ret is None and not alone:
        raise No(f"{e.called} returns nothing")
    rest = {x: y for i, a in enumerate(e.args) if i != e.slot and a.startswith("&") and (y := e.locals.get(x := a.lstrip("& ")))}
    for x, y in rest.items():                                       # pointers of the full function that only the wrapper had a use for
        if x in here:
            raise No(f"{e.called} keeps {x} to itself, a name the caller has")
        here.add(x)
        edit.add(s.start, s.start, f"{y}{'' if y.endswith('*') else ' '}{x} = {'NULL' if y.endswith('*') else '0'};\n{pad}")
    if e.slot >= 0:
        env[e.args[e.slot].lstrip("& ")] = f"*{name}"
    for x in own_constants(tree, e):
        constants[x[0]] = x[1]
    call = call_text(e, params, args, name, full)
    if e.slot >= 0:                                                 # the callee writes it itself
        if alone or e.ret and re.fullmatch(r"result(?:\.\w+)*", e.ret):
            edit.add(at, stop, call if alone else substitute(e.ret or "", {"result": call}))
            return
        ctype, local = result_name(tree, e)
        while local in here:
            local += "_result" if not local.endswith("_result") else "_again"
        here.add(local)
        edit.add(s.start, s.start, f"{ctype}{'' if ctype.endswith('*') else ' '}{local} = {call};\n{pad}")
        edit.add(at, stop, substitute(e.ret or "", {"result": local} | env))
        return
    value = e.value
    env[BEFORE] = f"*{name}"
    if e.after:
        if alone:
            edit.add(s.start, s.end, f"{call};\n{pad}*{name} = {substitute(value, env)};")
            return
    if e.constant:
        if re.fullmatch(r"R\d+", value):
            raise No(f"{e.entry} leaves what {value} holds, and the call does not always run")
        if "=" in value:
            value, number = value.split("=")
            constants[value] = number
        if s.kind == "return" or head:
            edit.add(s.start, s.start, f"*{name} = {value};\n{pad}")
        else:
            edit.add(s.end, s.end, f"\n{pad}*{name} = {value};")
        return
    if s.start == at and t[stop:s.end].strip() == ";" and not head and len(re.findall(r"\bresult\b", value)) <= 1:
        if "result" in value:
            edit.add(s.start, s.end, f"*{name} = {substitute(value, {'result': call} | env)};")
        else:
            edit.add(s.end, s.end, f"\n{pad}*{name} = {substitute(value, env)};")
        return
    if "result" not in value and not e.after:
        edit.add(s.start, s.start, f"*{name} = {substitute(value, env)};\n{pad}")
        return
    if re.search(rf"\b{full}\b(?!\()", t):
        raise No(f"a local is called {full}, like the function to call")
    ctype, local = result_name(tree, e)
    while local in here:
        local += "_result" if not local.endswith("_result") else "_again"
    here.add(local)
    m = re.fullmatch(r"((?:const |struct )*\w+ \**)(\w+) = ", t[s.start:at])
    if m and e.ret == "result" and t[stop:s.end].strip() == ";":                      # `T v = f(...);`: V is the result already
        sets = f"\n{pad}*{name} = {substitute(value, {'result': m[2]} | env)};"
        # an earlier repair of another register can have left a 0 where the value from before the call goes in
        same = " ".join(text[at:stop].split()) == call
        if not same:
            edit.add(at, stop, call)
        if not text[s.end:].startswith(sets):
            edit.add(s.end, s.end, sets)
        elif same:
            raise No(f"{name} gets the value of the {e.called} call already")
        return
    lines = f"{ctype}{'' if ctype.endswith('*') else ' '}{local} = {call};\n{pad}*{name} = {substitute(value, {'result': local} | env)};"
    if alone:
        edit.add(s.start, s.end, lines)
        return
    edit.add(s.start, s.start, f"{lines}\n{pad}")
    edit.add(at, stop, substitute(e.ret or "", {"result": local} | env))


# ── the whole tree ──────────────────────────────────────────────────────────────────────────────────────────

PLAIN = re.compile(r"\s+(?!REG_)(\*?[\w.>-]+) = ([^;=]+);$")


def once(text: str) -> str:
    """The text without a run of plain assignments that stands directly after itself (each repair of a call used to add its own). Writes to hardware registers stay."""
    lines, k = text.split("\n"), 0
    while k < len(lines):
        for n in range(1, 5):
            block = lines[k:k + n]
            found = [PLAIN.fullmatch(x) for x in block]
            if len(block) < n or not all(found) or lines[k + n:k + 2 * n] != block:
                continue
            values = " ".join(m[2] for m in found)
            if re.search(r"\w\(|\+\+|--", values) or any(re.search(rf"(?<![\w.>]){re.escape(m[1].lstrip('*'))}\b", values) for m in found):
                continue
            del lines[k + n:k + 2 * n]
            break
        else:
            k += 1
    return "\n".join(lines)


def save(tree: Tree, done: list[Done]) -> dict[str, str]:
    """Write the changed parts and export the full functions they call. {part: why} for the parts that did not fit in their file."""
    import claude_convert as cc
    import layout
    import model_tasks
    import unwrap
    used = {u for d in done for u in d.used}
    cs = {n: c for n, c in tree.callees.items() if n in used}
    texts = {n: once(tree.text[n]) for n in tree.changed}
    # first the exports, on the tree as it is on disk; then the changed parts, those of exported callees with the export's edits
    unwrap.export({n for n in cs if cs[n].static or cs[n].types or cs[n].new_name}, cs, unwrap.parts_by_file(tree.game),
                  layout.read_game(game_dir=str(tree.game)), {}, [(c.file, c.typed) for c in cs.values() if c.static and not c.new_name], tree.game)
    files = layout.read_game(game_dir=str(tree.game))
    now = {p.owner: p.text for f, t in files.items() if layout.PART.search(t) for p in layout.parts_of(f, t)[1]}
    for n in used:
        part, c = tree.owner.get(n), cs.get(n)
        if part in texts and c is not None and now[part] != tree.text[part]:
            text = texts[part]
            text = re.sub(rf"^static (?:inline )?((?:const |struct )?\w+ \*?{re.escape(c.typed)}\()", r"\1", text, count=1, flags=re.M)
            if c.new_name:
                text = re.sub(rf"(?<![\w.>]){re.escape(c.typed)}\b", c.new_name, text)
            for old, shared, _ in c.types:
                if body := unwrap.result_type(old, text):
                    text = text.replace(body, "", 1)
                text = re.sub(rf"(?<![\w.>]){re.escape(old)}\b", shared, text) if old != shared else text
            texts[part] = text
    code = {n: cformat.reading(x.split("\n", 1)[1] if x.startswith("/* ──") else x) for n, x in texts.items()}
    home = {n: tree.home[n] for n in texts}
    files, _, refused = model_tasks.place(sorted(texts), home, code, files)
    for f in sorted(set(home.values())):
        cformat.write(tree.game / f, files[f])
    return refused


def typed_callers(tree: Tree, name: str) -> dict[str, set[str]]:
    """The register entries whose typed code calls a typed function of NAME's part directly -> the functions they call."""
    out: dict[str, set[str]] = {}
    part = tree.owner.get(name, name)
    gives = {f.name for f in tree.defined.get(part, {}).values() if f.ret != "Next" and not f.static}
    for p, text in tree.text.items():
        if p == part or not any(g in text for g in gives):
            continue
        t = blank(text)
        words = {c for f in tree.defined[p].values() for _, c in calls_in(t, f.open, f.end)}
        if hit := words & gives:
            for e in tree.entries(p):
                out[e] = hit
    return out


LOW_REGISTERS = {f"r{i}" for i in range(8)}


def needs(tree: Tree, name: str) -> dict[str, list[str]]:
    """The direct typed callers of NAME -> the registers their contracts have, NAME's original may change, and that hold the value of NAME's
    call when the caller returns: nothing the caller calls or does later has to write them."""
    import contract_outputs as co
    import farm
    mine = tree.adapters.get(name)
    writes = {r.lower() for r in mine.out} if isinstance(mine, adapters.Adapter) else set()
    # contracts list r8 to r12 as changed all over; one counts when the adapter of today writes it. On the 93 rewrites of 2026-12-30 this
    # names 285 (caller, register) pairs, 214 of the 242 that then failed among them; without it 624 pairs, the same 214.
    changes = {r for r in co.may_change(name) or () if r in LOW_REGISTERS or r in writes}
    out = {}
    for caller, called in sorted(typed_callers(tree, name).items()):
        lifted, _ = farm.find_lifted(caller)
        if not lifted:
            continue
        k = farm.contract_of(lifted)
        have = tree.adapters.get(caller)
        # a value through a pointer or a mask may be the one from the call on some path
        own = {r for r, v in have.out.items() if not re.search(r"\bleft_r|\bLATE_R", v)} if isinstance(have, adapters.Adapter) else set()
        regs = []
        for r in sorted((set(k["outputs"]) - set(k["preserved"])) & changes):
            if not re.fullmatch(r"r\d+", r) or r.upper() in own:
                continue
            if reaches_return(tree, caller, called, r):
                regs.append(r)
        if regs:
            out[caller] = regs
    return out


def reaches_return(tree: Tree, caller: str, called: set[str], reg: str) -> bool:
    """Whether what a call of CALLED leaves in REG (`r3`) can still be there when CALLER returns, by its C."""
    import contract_outputs as co
    part = tree.owner[caller]
    t, fns = blank(tree.text[part]), tree.defined[part]
    try:
        top = adapter_call(tree, part, caller)[0]
    except No:
        return True

    def wanted(name: str, stack: tuple[str, ...]) -> tuple[bool, bool]:
        """(a call of CALLED is live at NAME's return, NAME writes the register on every path)"""
        rows, mine = [], set()
        for at, c in calls_in(t, fns[name].open, fns[name].end):
            end = closing(t, t.index("(", at))
            if c in called:
                rows.append((at, True, end))
                mine.add(at)
            elif c in fns and fns[c].ret != "Next" and c not in stack:
                hit, always = wanted(c, (*stack, c))
                if hit or always:
                    rows.append((at, always, end))
                if hit:
                    mine.add(at)
            elif (p := tree.owner.get(c)) and any(reg in (co.may_change(e) or ()) for e in tree.entries(p)):
                rows.append((at, True, end))
        try:
            live, before = live_calls(statements(t, fns[name].open + 1, fns[name].end - 1), rows)
        except No:
            return bool(mine), False
        return bool(live & mine), not before

    return wanted(top, (top,))[0]


def failing(reports: dict[tuple[str, str], str], new: Iterable[tuple[str, str]]) -> dict[str, set[str]]:
    """Function -> the registers (`R3`) that the reports of the function test name; empty: something else differs."""
    out: dict[str, set[str]] = {}
    for n, kind in new:
        out.setdefault(n, set()).update("R" + m[1] for m in re.finditer(r"^\s+r(\d+): lifted", reports[n, kind], re.M))
    return out


def kept_registers(tree: Tree, caller: str) -> set[str]:
    """The registers the typed function of CALLER gets through a pointer: memory differs when it hands a stale one to a spawner."""
    part = tree.owner[caller]
    typed, op, cl = adapter_call(tree, part, caller)
    return {f"R{i}" for i in range(4) if pointer_of(tree, part, caller, typed, op, cl, f"R{i}")}


JOURNAL = ROOT / "build" / "carried.json"       # per checkout: each repair, with the parts it changed before and after


def journal() -> list[dict[str, Any]]:
    return json.loads(JOURNAL.read_text()) if JOURNAL.exists() else []


def guilty_parts(error: str) -> set[str]:
    """The parts of cport/src/game that the compiler's messages ERROR are in."""
    import layout
    out = set()
    for file, line in re.findall(r"src/game/([\w/]+\.c):(\d+):", error):
        above = (GAME / file).read_text().splitlines()[:int(line)]
        out |= {next((p[1] for x in reversed(above) if (p := layout.PART.match(x))), "")}
    return out


def undo_callers(callers: set[str]) -> list[str]:
    """Take back the repairs of CALLERS and what was built on them."""
    return undo(set(), callers)


def undo(gone: set[str], callers: set[str] = frozenset()) -> list[str]:
    """Take back the repairs that call a full function of the entries GONE (their rewrites go out), and every repair on top of one of them:
    one that calls a function of a caller taken back, or changed the same part later. The callers taken back."""
    import layout
    rows, out, kept = journal(), [], []
    gone, touched = set(gone), {}
    for r in rows:
        if r["caller"] in callers or gone & set(r["used"]) or touched.keys() & r["parts"].keys():
            gone.add(r["caller"])
            out.append(r["caller"])
            for part, (before, after) in r["parts"].items():
                touched[part] = (touched[part][0] if part in touched else before, after)
        else:
            kept.append(r)
    if not out:
        return []
    files = layout.read_game(game_dir=str(GAME))
    for f, text in files.items():
        head, parts = layout.parts_of(f, text)
        if not any(p.owner in touched for p in parts):
            continue
        new = []
        for p in parts:
            before, after = touched.get(p.owner, (p.text, p.text))
            if words(p.text) != words(after):
                raise SystemExit(f"{p.owner} changed since tools/carry_up.py repaired it: put it back by hand")
            new.append(before.strip("\n"))
        cformat.write(GAME / f, head + "\n\n".join(new) + "\n")
    JOURNAL.write_text(json.dumps(kept, indent=1) + "\n")
    return list(dict.fromkeys(out))


def words(text: str) -> str:
    return cformat.pretty(text).strip()


def run(wanted: dict[str, set[str]], only: frozenset[str] = frozenset()) -> tuple[list[Done], dict[str, str]]:
    """Repair each caller of WANTED (entry -> registers) and write the tree: (what was done, caller -> why not)."""
    import layout
    tree = Tree()
    done: list[Done] = []
    left: dict[str, str] = {}
    rows = []
    for caller, regs in sorted(wanted.items()):
        was = dict(tree.text)
        try:
            if caller not in tree.owner:
                raise No("no typed part")
            regs = regs or kept_registers(tree, caller)
            if not regs:
                raise No("something else than a register differs")
            new = repair(tree, caller, regs, only)
        except (No, ValueError) as e:
            left[caller] = f"{', '.join(sorted(regs))}: {e}"
            continue
        done += new
        rows.append({"caller": caller, "used": sorted({u for d in new for u in d.used}),
                     "parts": {p: [was[p], ""] for p, t in tree.text.items() if t != was[p]}})
    if not done:
        return done, left
    left |= {n: "does not fit in its file: " + w for n, w in save(tree, done).items()}
    now = {p.owner: p.text for f, t in layout.read_game(game_dir=str(GAME)).items() if layout.PART.search(t) for p in layout.parts_of(f, t)[1]}
    for i, r in enumerate(rows):                    # a part a later repair of this run changed too: that one's text from before
        for part, pair in r["parts"].items():
            pair[1] = next((x["parts"][part][0] for x in rows[i + 1:] if part in x["parts"]), now[part])
    JOURNAL.parent.mkdir(exist_ok=True)
    JOURNAL.write_text(json.dumps(journal() + rows, indent=1) + "\n")
    return done, left


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("needs").add_argument("names", nargs="+")
    p = sub.add_parser("repair")
    p.add_argument("pairs", nargs="+")
    p.add_argument("--dry", action="store_true")
    p = sub.add_parser("rounds")
    p.add_argument("names", nargs="+")
    p.add_argument("-j", "--jobs", type=int, default=8)
    p.add_argument("--rounds", type=int, default=6)
    a = ap.parse_args()
    if a.cmd == "needs":
        tree = Tree()
        for n in a.names:
            print(n + ": " + ("; ".join(f"{c} {' '.join(r)}" for c, r in needs(tree, n).items()) or "nothing"))
    elif a.cmd == "repair":
        wanted = {x.split(":")[0]: {r.strip().upper() for r in x.split(":")[1].split(",")} for x in a.pairs}
        if a.dry:
            tree = Tree()
            for c, regs in wanted.items():
                try:
                    show(repair(tree, c, regs), {})
                    print(tree.text[tree.owner[c]])
                except No as e:
                    print(f"{c}: {e}")
        else:
            show(*run(wanted))
    else:
        return rounds(a.names, a.jobs, a.rounds)
    return 0


def show(done: list[Done], left: dict[str, str]) -> None:
    for d in done:
        print(f"{d.caller} {d.reg}: {d.form} {d.name}{' (no meaning of its own)' if d.plain else ''}{', from ' if d.used else ''}{', '.join(d.used)}")
    for n, why in left.items():
        print(f"left {n}: {why}")


def rounds(names: list[str], jobs: int, most: int) -> int:
    import layout
    import retest
    left: dict[str, str] = {}
    total: list[Done] = []
    todo = set(names)
    for k in range(most):
        tests = retest.with_callers(todo, layout.read_game(game_dir=str(GAME)))
        while True:
            try:
                new, reports = retest.check(tests, jobs)
                break
            except retest.BuildError as e:                  # a repair that does not compile goes out again
                bad = {x["caller"] for x in journal()} & guilty_parts(str(e))
                if not bad:
                    raise
                for n in undo_callers(bad):
                    left[n] = "the repair does not compile: " + str(e).split(": ", 1)[-1][:200]
                    print(f"undone {n}: {left[n]}", flush=True)
        wrong = failing(reports, new)
        done_with = {(d.caller, d.reg) for d in total}      # a second repair of the same register would do the same again
        done_with |= {(n, x) for n in left if "does not compile" in left[n] for x in wrong.get(n, ())}
        fresh = {n: r - {x for c, x in done_with if c == n} for n, r in wrong.items() if not r or r - {x for c, x in done_with if c == n}}
        left = {n: w for n, w in left.items() if n in wrong} | {n: f"{', '.join(sorted(r))}: still differs after the repair" for n, r in wrong.items() if n not in fresh}
        print(f"round {k + 1}: {len(tests)} functions tested, {len(wrong)} fail, {len(fresh)} to repair", flush=True)
        if not fresh:
            break
        done, no = run(fresh, frozenset(names) | {d.caller for d in total})
        show(done, no)
        total += done
        left |= no
        todo |= {d.caller for d in done}
        if not done:
            break
    print(f"{len({d.caller for d in total})} callers changed, {sum(d.plain for d in total)} of {len(total)} values without a meaning; {len(left)} left")
    for n, why in sorted(left.items()):
        print(f"left {n}: {why}")
    return 1 if left else 0


if __name__ == "__main__":
    sys.exit(main())
