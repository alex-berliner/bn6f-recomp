#!/usr/bin/env python3
"""Give functions that still make guest calls inside a C interface that needs nothing from guest registers. No model.

  tools/close_interfaces.py stats            the functions it would change, and why the others stay
  tools/close_interfaces.py apply [--named] [NAME...]  give them their inputs, in cport/src/game; --named: only the
                                             functions that have a parameter for every one (none becomes `entry_rN`)
  tools/close_interfaces.py results [NAME...]  then the registers their callers read as results
  tools/close_interfaces.py frames [NAME...]  functions whose adapter reserves memory on the guest stack for them (`SP -= 0x2C`):
                                             the memory becomes a local array
  tools/close_interfaces.py narrow           take out, over the whole tree, the parameters that only carry a register nobody reads
                                             (narrow-stats: say how many)
  tools/close_interfaces.py tidy             after tools/direct_calls.py: take the inputs back out where no guest call needs them

A typed function can be called directly once no register of its caller reaches it past its parameters
(unwrap.self_contained()). Two shapes miss that by a line, and both are only a matter of saying what the function takes:

  inputs   a guest call below takes a register that holds one of the function's own parameters (`exit_attack_state(battle_object)`
           runs the teardown, which reads r5): the function sets it (`R5 = (u32)(uintptr_t)battle_object;`). A register that
           is no parameter becomes one, when only the adapter calls the function.
  results  callers read a register that a guest call below leaves, and the function returns void: it returns that register.

What the program does stays the same: the register already held the value. Afterwards tools/direct_calls.py makes the calls."""
from __future__ import annotations

import bisect
import collections
import dataclasses
import functools
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools/convert", "tools/verify", "tools/abi", "tools"):
    if str(ROOT / sub) not in sys.path:
        sys.path.insert(0, str(ROOT / sub))
import adapters
import cformat
import unwrap

MOST_EXTRA = 8                 # more registers than this as parameters is no interface
MISSING = re.compile(r"^(\w+): a caller reads the result's fields: guest (R\d+), which neither")
CALLEE_NOTE = re.compile(r"generated wrapper: (\w+) |register form: calls (\w+) ")


NOTE = "    /* the guest calls below take these registers from here */\n"


WHY = "/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */\n"


class No(Exception):
    """Why a function keeps its form."""


def find(typed: str, text: str) -> re.Match:
    m = re.search(rf"^((?:static )?(?:inline )?)([\w ]+?[ *]+){re.escape(typed)}\(([^;{{)]*)\)(\s*(?:/\*[^\n]*\*/)?\s*)\{{", text, re.M)
    if not m:
        raise No("definition not found")
    return m


def call_in(entry: str, typed: str, text: str) -> tuple[int, int, int]:
    """(start of the adapter ENTRY, of its call's `(`, of the closing one) in TEXT."""
    m = re.search(rf"^Next {re.escape(entry)}\(void\) \{{", text, re.M)
    c = m and re.compile(rf"\b{re.escape(typed)}\s*\(").search(text, m.end(), text.index("\n}", m.end()))
    if not c:
        raise No("the adapter does not call it")
    return m.start(), c.end() - 1, unwrap.call_end(text, c.end() - 1) - 1


AS: dict[str, dict[str, str]] = {}      # `--as NAME:R5=BattleObject *object`: the parameter a register becomes, named by who read the code


def with_inputs(entry: str, typed: str, need: set[str], text: str, uses: int, named: bool = False, reads: set[str] = frozenset()) -> str:
    """TEXT with TYPED setting the registers NEED from its parameters; the ones it has none for become parameters.
    USES: how often the tree names TYPED. READS: the registers it and its helpers read."""
    start, op, cl = call_in(entry, typed, text)
    args = adapters.split_top(text[op + 1:cl], ",")
    d = find(typed, text)
    params = [p.strip() for p in adapters.split_top(d[3], ",") if p.strip() != "void"]
    if len(args) != len(params):
        raise No("the call and the definition disagree")
    sets, extra, given = [], [], []
    before = text[start:max(text.rfind(";", start, op), text.index("{", start))]       # without `R5 = ` of the call's own result
    fixed = {}                                        # `R7 = A_table;` before the call: the typed function sets it itself
    for m in re.finditer(r"(?<=\n)[ \t]*(R\d+ = [^;{}]*);[^\n]*\n", text[start:op]):
        one = [x.strip().split(" = ", 1) for x in adapters.split_top(m[1], ",")]
        if all(len(x) == 2 and re.fullmatch(r"R\d+", x[0]) and not re.search(r"\bR\d+\b|\b[a-z]\w*\b(?!\()", x[1]) for x in one) and \
                {x[0] for x in one} & reads and not re.search(rf"\b(?:{'|'.join(x[0] for x in one)})\b", text[op:cl]):
            fixed.update(one)
            text = text.replace(m[0], "", 1) if text.count(m[0]) == 1 else text[:start] + text[start:].replace(m[0], "", 1)
            op, cl = op - len(m[0]), cl - len(m[0])
    need = need | set(fixed)
    if not need:
        raise No("no contract to go by")
    held = {m[1]: m[2] for m in re.finditer(r"\b([a-z]\w*) = (R\d+)(?=[,;]|$)", before)}
    held |= {m[1]: m[2] for m in re.finditer(r"\b\w+ \*([a-z]\w*) = (G\(\w+, R\d+\))(?:;|$)", before)}       # `u32 menu = R5; ... f(G(Menu, menu))`
    plain = [re.sub(r"\b[a-z]\w*\b", lambda m: held.get(m[0], m[0]), a) for a in args]
    for r in sorted(need, key=lambda x: int(x[1:])):
        if r in fixed:
            sets.append(f"    {r} = {fixed[r]};\n")
            continue
        if re.search(rf"\b{r}\b\s*=(?!=)", before):
            raise No(f"the adapter sets {r} first")
        for a, p in zip(plain, params):
            if a == r and re.fullmatch(r"(?:const )?(?:u32|s32) \w+", p) or re.fullmatch(rf"G\(\w+, {r}\)", a) and "*" in p:
                name = re.findall(r"\w+", p)[-1]
                sets.append(f"    {r} = {'(u32)(uintptr_t)' if '*' in p else ''}{name};\n")
                break
        else:
            if p := AS.get(entry, {}).get(r):
                given.append((r, p))
                sets.append(f"    {r} = {'(u32)(uintptr_t)' if '*' in p else ''}{re.findall(r'\w+', p)[-1]};\n")
                continue
            extra.append(r)
            sets.append(f"    {r} = entry_{r.lower()};\n")
    if named and extra:
        raise No("Rn would become parameters without a meaning")
    if len(extra) > MOST_EXTRA:
        raise No(f"{len(extra)} registers are no parameter")
    if (extra or given) and uses > 2:
        raise No(f"{', '.join([*extra, *(r for r, _ in given)])} would become parameters, and others call it")
    if any(re.search(rf"\bentry_{r.lower()}\b", d[3]) for r in extra):
        raise No("has such a parameter")
    if extra or given:
        text = text[:op + 1] + ", ".join([*args, *extra, *(f"G({p.rsplit('*', 1)[0].strip()}, {r})" if "*" in p else r for r, p in given)]) + text[cl:]
        d = find(typed, text)
    plist = ", ".join([*params, *(f"u32 entry_{r.lower()}" for r in extra), *(p for _, p in given)]) or "void"
    note = NOTE
    if extra or given:
        text = text[:d.start()] + f"{d[1]}{d[2]}{typed}({plist}){d[4]}{{" + text[d.end():]
        d = find(typed, text)
    # a register the original gives back is given back here too: a direct caller may hold something else in it
    back = [r for r in sorted(need, key=lambda x: int(x[1:])) if 4 <= int(r[1:]) <= 11 and unwrap.leaves(entry, r)]
    save = f"    u32 {', '.join(f'kept_{r.lower()} = {r}' for r in back)};\n" if back else ""
    restore = "".join(f"    {r} = kept_{r.lower()};\n" for r in back)
    close = text.index("\n}", d.end())
    body = text[d.end():close].lstrip("\n")
    returns = len(re.findall(r"\breturn\b", body))
    last = re.search(r"\n    return ([^;]+);\s*$", "\n" + body)
    void = d[2].strip() == "void"
    if not back or not returns:
        body = f"{save}{note}{''.join(sets)}{body}" + (f"\n{restore.rstrip()}" if back else "")
    elif returns == 1 and last and not void:
        body = f"{save}{note}{''.join(sets)}" + body[:last.start() - 1 if last.start() else 0].rstrip("\n") + \
            f"\n    {d[2].rstrip()}{'' if d[2].rstrip().endswith('*') else ' '}closed_result = {last[1]};\n{restore}    return closed_result;"
    else:                          # several returns: the body gets a function of its own
        inner = f"{typed}_inner"
        names = ", ".join(re.findall(r"\w+", p)[-1] for p in adapters.split_top(d[3], ",") if p.strip() != "void")
        ret = d[2].strip()
        call = f"    {inner}({names});\n{restore.rstrip()}" if void else \
            f"    {ret}{'' if ret.endswith('*') else ' '}closed_result = {inner}({names});\n{restore}    return closed_result;"
        whole = f"static {d[2]}{inner}({d[3]}) {{\n{body}\n}}\n\n{d[1]}{d[2]}{typed}({d[3]}){d[4]}{{\n{save}{note}{''.join(sets)}{call}"
        return text[:d.start()] + WHY + whole.replace(f"\n\n{d[1]}{d[2]}{typed}(", f"\n\n{WHY}{d[1]}{d[2]}{typed}(", 1) + text[close:]
    why = "" if text[:d.start()].endswith(WHY) else WHY
    return text[:d.start()] + f"{why}{d[1]}{d[2]}{typed}({d[3]}){d[4]}{{\n{body}" + text[close:]


def with_result(entry: str, typed: str, regs: list[str], text: str) -> str:
    """TEXT with the void function TYPED returning the registers REGS that its last guest call leaves: one as a u32, more in a
    struct."""
    start, op, cl = call_in(entry, typed, text)
    end = text.index("\n}", start)
    if not re.match(r"\)\s*;", text[cl:]) or re.search(rf"\b(?:{'|'.join(regs)})\b", text[cl:end]):
        raise No("the adapter does more with the call")
    d = find(typed, text)
    if d[2].strip() != "void":
        raise No(f"returns {d[2].strip()} already")
    at = text.rindex(typed, 0, op)
    if text[text.rindex("\n", 0, at) + 1:at].strip():
        raise No("the adapter's call is not a statement")
    ret = "u32" if len(regs) == 1 else f"{entry}_left"
    if len(regs) == 1:
        text = text[:at] + f"{regs[0]} = " + text[at:]
        value = regs[0]
    else:
        semi = text.index(";", cl)
        fields = [r.lower() for r in regs]
        text = f"{text[:at]}{ret} left = {text[at:semi + 1]}\n" + "".join(f"    {r} = left.{f};\n" for r, f in zip(regs, fields)) \
            + text[semi + 1:].lstrip("\n")
        value = f"({ret}){{ {', '.join(regs)} }}"
    d = find(typed, text)
    close = text.index("\n}", d.end())
    body = re.sub(r"\breturn;", f"return {value};", text[d.end():close])
    note = "" if len(regs) == 1 else f"/* What the guest calls below leave in {', '.join(regs)}, for the callers. */\ntypedef struct {{ u32 {', '.join(fields)}; }} {ret};\n"
    head = f"{note}{d[1]}{ret} {typed}({d[3]}){d[4]}{{"
    if len(regs) > 1 and re.search(rf"\b{typed}\([^;{{]*\);", text[:d.start()]):
        raise No("declared before its definition")
    text = text[:d.start()] + head + body + f"\n    return {value};" + text[close:]
    return text


def number(name: str, text: str) -> int | None:
    """The value of the size NAME (`0x2C`, a `#define` or enum member of TEXT, a sum of these)."""
    total = 0
    for part in name.split("+"):
        x = part.strip().rstrip("uU")
        if not re.fullmatch(r"0[xX][0-9A-Fa-f]+|\d+", x):
            x = unwrap.number_of(x, text)
        if x is None:
            return None
        total += int(x, 0)
    return total


def with_frame(entry: str, typed: str, text: str, uses: int) -> str:
    """TEXT with TYPED holding the scratch memory its adapter takes from the guest stack as a local of its own
    (`SP -= 0x2C; pick = f(G(BattleObject, R5), G(u8, SP)); SP += 0x2C;`): no caller has to hand it one."""
    start, op, cl = call_in(entry, typed, text)
    end = text.index("\n}", start)
    size = r"([\w +]+?)"
    down = re.search(rf"\n[ \t]*(?:SP -= {size}|u32 (\w+) = SP;\s*SP -= {size});", text[start:end])
    if not down:
        raise No("the adapter reserves no frame in a statement of its own")
    up = re.search(rf"\n[ \t]*(?:SP \+= {re.escape(down[1])}|SP = \w+);" if down[1] else rf"\n[ \t]*SP = {down[2]};", text[cl:end])
    if not up or start + down.start() > op:
        raise No("the frame is not freed after the call")
    total = number(down[1] or down[3], text)
    if total is None:
        raise No("the frame's size is no number")
    args = adapters.split_top(text[op + 1:cl], ",")
    d = find(typed, text)
    params = [p.strip() for p in adapters.split_top(d[3], ",") if p.strip() != "void"]
    at = [i for i, a in enumerate(args) if re.search(r"\bSP\b", a)]
    if len(args) != len(params) or len(at) != 1:
        raise No(f"{len(at)} arguments take the frame")
    m = re.fullmatch(rf"G\([\w ]+?\*?, SP(?: \+ {size})?\)", args[at[0]])
    p = re.fullmatch(r"(.*?[ *])(\w+)", params[at[0]])
    skip = number(m[1] or "0", text) if m else None
    if skip is None or "*" not in p[1]:
        raise No("the frame's argument is no pointer into it")
    if uses > 2:
        raise No("others call it")
    if len(re.findall(r"\bSP\b", text[start:end])) != (3 if down[1] else 4):
        raise No("the adapter does more with SP")
    kind = p[1].replace("const ", "").strip().rstrip("*").strip()
    space = f"    {kind} {p[2]}[{(total - skip) // {'u8': 1, 's8': 1, 'u16': 2, 's16': 2}.get(kind, 4):#x}];\n" if kind in ("u8", "s8", "u16", "s16", "u32", "s32") and "*" not in kind else ""
    if space and kind in ("u8", "s8", "u16", "s16"):
        space = space.replace("    ", "    _Alignas(4) ", 1)            # the original's frame is word aligned
    if not space:
        if "*" in kind:
            space = f"    {kind} {p[2]}[{(total - skip) // 4:#x}];\n".replace("* ", "*")
        else:
            space = f"    u32 {p[2]}_space[{(total - skip) // 4:#x}];\n    {p[1]}{p[2]} = ({p[1].strip()}){p[2]}_space;\n"
    a, b = start + down.start(), start + down.end()
    text = text[:a] + text[b:cl + up.start()] + text[cl + up.end():] if not down[2] else text
    if down[2]:
        raise No("the frame is freed by a saved SP")
    start, op, cl = call_in(entry, typed, text)
    text = text[:op + 1] + ", ".join(x for i, x in enumerate(args) if i != at[0]) + text[cl:]
    d = find(typed, text)
    rest = ", ".join(x for i, x in enumerate(params) if i != at[0]) or "void"
    return text[:d.start()] + f"{d[1]}{d[2]}{typed}({rest}){d[4]}{{\n{space.rstrip()}" + text[d.end():]


def run_frames(names: set[str], write: bool) -> list[str]:
    done = []
    words = tree_words()
    for file, (_, parts) in unwrap.parts_by_file(unwrap.GAME).items():
        for p in parts:
            m = re.search(rf"^Next {re.escape(p.owner)}\(void\) \{{\n(.*?)^\}}", p.text, re.M | re.S)
            if not m or not re.search(r"\bSP -= ", m[1]) or names and p.owner not in names:
                continue
            code = m[1][m[1].index("SP -= "):]
            typed = next((c[1] for c in re.finditer(r"\b([a-z_]\w*)\s*\(", code) if re.search(rf"^(?:static )?[\w ]+[ *]{c[1]}\([^;{{]*\)[^;{{]*\{{", p.text, re.M)), None)
            try:
                if typed is None:
                    raise No("no typed function takes the frame")
                new = with_frame(p.owner, typed, p.text, words[typed])
                if write:
                    edit_part(p.owner, file, lambda _: new.rstrip("\n") + "\n\n")
                done.append(p.owner)
            except No as e:
                print(p.owner, "stays:", e)
    print("frames:", len(done), "functions")
    return done


def without_inputs(text: str) -> str:
    """TEXT of a part without what with_inputs() put in; a register that became a parameter stays one (others may pass it)."""
    text = re.sub(rf"(?:    u32 kept_r\d+ = R\d+(?:, kept_r\d+ = R\d+)*;\n)?{re.escape(NOTE)}(?:    R\d+ = [^\n]*;\n)+", "", text)
    text = re.sub(r"    ((?:const |struct )?\w+ \*?)closed_result = ([^\n]*);\n(?:    R\d+ = kept_r\d+;\n)+    return closed_result;", r"    return \2;", text)
    return re.sub(r"^    R(\d+) = kept_r\1;\n", "", text, flags=re.M).replace(WHY, "")


def tidy(write: bool = True) -> list[str]:
    """Take with_inputs() back out of every part whose functions need nothing from guest registers without it."""
    import lint
    by_name, cs, _ = tree()
    home = {c.name: c for c in cs.values()}
    done = []
    for file, (_, parts) in unwrap.parts_by_file(unwrap.GAME).items():
        for p in parts:
            if NOTE not in p.text or "_inner(" in p.text or p.owner not in home:
                continue
            new = without_inputs(p.text)
            if NOTE in new or re.search(r"\bkept_r\d+\b|\bGUEST_CALL|\bswi_call\b", new):
                continue
            c = home[p.owner]
            local = {f.name: f for f in lint.scan_file(file, new) if f.kind != "file"}
            names = dict(by_name)
            names.update({(file, n): f for n, f in local.items()})
            t = local.get(c.typed)
            if t is None or unwrap.inputs_of(p.owner) & unwrap.reads_below(t, names):
                continue
            if write:
                edit_part(p.owner, file, lambda _: new.rstrip("\n") + "\n\n")
            done.append(p.owner)
    print("inputs no longer needed:", len(done), "parts")
    return done


def tree():
    """(the lint functions by name, entry -> callee, how often the tree names each function)."""
    import lint
    fns = lint.lint([str(unwrap.GAME)], reading=True)
    count = collections.Counter(f.name for f in fns if f.kind != "file")
    by_name = {f.name: f for f in fns if f.kind != "file" and count[f.name] == 1}
    by_name.update({(f.file, f.name): f for f in fns if f.kind != "file"})
    return by_name, unwrap.callees(unwrap.GAME), tree_words()


def tree_words() -> collections.Counter:
    """How often the tree names each function before a `(`."""
    words: collections.Counter = collections.Counter()
    for f in unwrap.GAME.rglob("*.c"):
        words.update(re.findall(r"\b[a-z_A-Z]\w*(?=\s*\()", re.sub(r"/\*.*?\*/", " ", cformat.read(f), flags=re.S)))
    return words


def merged(text: str) -> str:
    """TEXT with the two sets of registers of a function closed twice as one."""
    note = re.escape(NOTE)
    text = re.sub(rf"(    u32 kept_[^;]*);\n({note}(?:    R\d+ = [^\n]*\n)+)    u32 (kept_[^;]*;)\n{note}", lambda m: f"{m[1]}, {m[3]}\n{m[2]}", text)
    return re.sub(r"\n    \w+ \*?closed_result = closed_result;", "", text)


def edit_part(entry: str, file: str, change) -> None:
    """Run CHANGE on the text of ENTRY's part."""
    path = unwrap.GAME / file
    text = cformat.read(path)
    m = re.search(rf"^/\* ── {re.escape(entry)} ── \*/\n.*?(?=^/\* ── \w+ ── \*/|\Z)", text, re.M | re.S)
    if not m:
        raise No("no part of its own")
    cformat.write(path, text[:m.start()] + merged(change(m[0])) + text[m.end():])


def wanted_inputs(by_name: dict, cs: dict) -> dict[str, set[str]]:
    """Entry -> the inputs of the original that its typed function takes from guest registers, for the ones not callable."""
    out = {}
    for n, c in cs.items():
        t = by_name.get((c.file, c.typed))
        if c.guest and t is not None and n in unwrap.contract_inputs():
            out[n] = {r for r in unwrap.inputs_of(n) & unwrap.reads_below(t, by_name)}
    return out


def wanted_results(cs: dict) -> dict[str, collections.Counter]:
    """Entry -> the registers its callers read and its C interface does not give, with how many wrappers ask."""
    out: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for file, (_, parts) in unwrap.parts_by_file(unwrap.GAME).items():
        others = unwrap.FileText("\n".join(p.text for p in parts))
        others.file = file
        for p in parts:
            if "GUEST_CALL" not in p.text:
                continue
            limits: list[str] = []
            unwrap.convert_part(p.text, cs, others, limits)
            for x in limits:
                if m := MISSING.match(x):
                    w = re.search(rf"(/\*(?:(?!\*/).)*\*/)\nstatic (?:inline )?[\w ]+[ *]+{m[1]}\(.*?GUEST_CALL\((\w+)\)", p.text, re.S)
                    if w:
                        out[w[2]][m[2]] += 1
    return out


def run(names: set[str], write: bool, named: bool = False) -> list[str]:
    done, why = [], collections.Counter()
    by_name, cs, words = tree()
    for n, need in sorted(wanted_inputs(by_name, cs).items()):
        if names and n not in names:
            continue
        c = cs[n]
        flags = {r for r in need if r[0] != "R"}
        try:
            if flags:
                raise No("a flag of the caller reaches a guest call")
            reads = unwrap.reads_below(by_name[(c.file, c.typed)], by_name)
            uses = words[c.typed]
            if uses > 2 and re.search(rf"^static [^\n;]*\b{c.typed}\(", by_name[(c.file, c.typed)].text, re.M):       # only its own file can call it
                uses = len(re.findall(rf"\b{c.typed}\s*\(", cformat.read(unwrap.GAME / c.file)))
            change = lambda t: with_inputs(n, c.typed, need, t, uses, named, reads)
            if write:
                edit_part(n, c.file, change)
            else:
                change(cformat.read(unwrap.GAME / c.file))
            done.append(n)
        except No as e:
            why[re.sub(r"R\d+(, R\d+)*", "Rn", str(e))] += 1
            if names:
                print(n, "stays:", e)
    print("inputs:", len(done), "functions;", ", ".join(f"{k}: {v}" for k, v in why.most_common(9)))
    return done


def run_results(names: set[str], write: bool) -> list[str]:
    done, why = [], collections.Counter()
    _, cs, words = tree()
    for n, regs in sorted(wanted_results({k: v for k, v in cs.items()}).items()):
        if names and n not in names or n not in cs:
            continue
        try:
            if words[cs[n].typed] > 2:
                raise No("declared or called elsewhere")
            if len(regs) > 4:
                raise No(f"callers read {len(regs)} registers it leaves")
            change = lambda t: with_result(n, cs[n].typed, sorted(regs, key=lambda r: int(r[1:])), t)
            if write:
                edit_part(n, cs[n].file, change)
            else:
                change(cformat.read(unwrap.GAME / cs[n].file))
            done.append(n)
        except No as e:
            why[str(e)] += sum(regs.values())
            print(f"  {n}: {dict(regs)}: {e}")
    print("results:", len(done), "functions;", ", ".join(f"{k}: {v}" for k, v in why.most_common(9)))
    return done


# ── narrow: parameters that nothing reads ──
#
# with_inputs() and the first conversions gave functions a parameter for every register a guest call below might take. The
# original often only pushes and pops that register. narrow() first takes out each `Rn = value;` that no code below reads, and
# then each parameter that is left with no use but to be handed to another such parameter, from the whole tree at once.

REG_SET = re.compile(r"(?<![\w.>&])R(\d+)\s*=(?!=)\s*([^;=]*);")
PURE_CALL = {"G", "LD8", "LD16", "LD32", "LDS8", "LDS16", "sizeof", "uintptr_t", "u8", "u16", "u32", "s8", "s16", "s32"}


@dataclasses.dataclass
class Definition:
    """A C function of the tree: where its parts are in its file's text."""
    name: str
    file: str
    static: bool
    start: int                      # of the line of its head
    params: list[tuple[int, int]]
    names: list[str]
    body: tuple[int, int]           # of its braces
    entry: bool                     # an adapter (`Next X(void)`)


class Tree:
    """The files of TEXTS with the functions, prototypes and calls in them."""

    def __init__(self, texts: dict[str, str]):
        import struct_pass as sp
        self.texts = texts
        self.blank = {f: re.sub(r"^[ \t]*#[ \t]*include[^\n]*", lambda m: " " * len(m[0]), sp.blank(t), flags=re.M) for f, t in texts.items()}
        self.defs: dict[str, list[Definition]] = collections.defaultdict(list)
        self.heads: dict[tuple[str, int], tuple[int, int]] = {}         # (file, offset of the name) -> its parameter list
        self.inside: dict[str, list[Definition]] = collections.defaultdict(list)
        for f, b in self.blank.items():
            for m in re.finditer(r"^(?!typedef\b|extern \"|#|return\b|else\b)(?P<lead>(?:[A-Za-z_]\w*[ \t\n*]+)+)(?P<name>[A-Za-z_]\w*)\s*(?=\()", b, re.M):
                end = sp.match_paren(b, m.end())
                after = re.match(r"\s*([{;])", b[end + 1:]) if end > 0 else None
                if not after:
                    continue
                self.heads[f, m.start("name")] = (m.end(), end)
                if after[1] == "{":
                    lo = end + after.end()
                    ps = [r for r in sp.split_top(b, m.end() + 1, end) if b[r[0]:r[1]].strip() not in ("", "void")]
                    names = [(re.findall(r"[A-Za-z_]\w*", re.sub(r"\[[^\]]*\]", "", b[x:y])) or ["?"])[-1] if "(" not in b[x:y] else "?" for x, y in ps]
                    d = Definition(m["name"], f, "static" in m["lead"].split(), m.start(), ps, names, (lo, sp.match_paren(b, lo)),
                                   m["lead"].split()[-1] == "Next")
                    self.defs[d.name].append(d)
                    self.inside[f].append(d)
        self.calls: dict[str, list[tuple]] = collections.defaultdict(list)    # file -> (offset, callee, arguments, the function it is in)
        self.taken: set[int] = set()                                          # ids of functions named without a call
        for f, b in self.blank.items():
            starts = [d.start for d in self.inside[f]]
            for m in re.finditer(r"\b[a-z_A-Z]\w*\b", b):
                if m[0] not in self.defs or (f, m.start()) in self.heads:
                    continue
                d = self.find(f, m[0])
                i = bisect.bisect_right(starts, m.start()) - 1
                home = self.inside[f][i] if i >= 0 and self.inside[f][i].body[0] < m.start() < self.inside[f][i].body[1] else None
                op = re.compile(r"\s*\(").match(b, m.end())
                if d is None or home is None or not op or b[:m.start()].endswith((".", "->")):
                    self.taken |= {id(x) for x in self.defs[m[0]]}
                    continue
                z = sp.match_paren(b, op.end() - 1)
                self.calls[f].append((m.start(), d, [r for r in sp.split_top(b, op.end(), z) if b[r[0]:r[1]].strip()], home, (op.end(), z)))

    def find(self, file: str, name: str) -> Definition | None:
        ds = self.defs.get(name, [])
        return next((d for d in ds if d.file == file), None) or (ds[0] if len(ds) == 1 and not ds[0].static else None)


def pure(expr: str) -> bool:
    """Whether the (blanked) argument EXPR only reads and computes."""
    return not re.search(r"\+\+|--|(?<![=!<>])=(?!=)", expr) and all(n in PURE_CALL for n in re.findall(r"\b(\w+)\s*\(", expr))


def is_name(expr: str) -> str | None:
    """The variable an argument is, casts and G(T, x) left out."""
    e = expr.strip()
    while m := re.fullmatch(r"\((?:const |struct )*\w+(?: \*+)?\)\s*(.*)|G\((?:const )?\w+, (.*)\)", e, re.S):
        e = (m[1] or m[2] or "").strip()
    return e if re.fullmatch(r"[A-Za-z_]\w*", e) else None


def undocumented(tree: "Tree", by_name: dict) -> set[tuple[str, str, str]]:
    """(file, function, parameter) of the parameters without any use whose function takes a register from guest state: they may
    be the only word on what that register holds (`give_chips(chip_code, 1)`, where r0 comes from the call before)."""
    out = set()
    for ds in tree.defs.values():
        for d in ds:
            idle = [p for p in d.names if not re.search(rf"\b{p}\b", tree.blank[d.file][slice(*d.body)])] if not d.entry else []
            t = by_name.get((d.file, d.name))
            if idle and (t is None or {r for r in unwrap.reads_below(t, by_name) if r[0] == "R"}):
                out |= {(d.file, d.name, p) for p in idle}
    return out


def unread_params(tree: "Tree", keep: set[tuple[str, str, str]] = frozenset()) -> dict[int, tuple[Definition, set[int]]]:
    """id of a function -> (it, the positions of its parameters that nothing reads: no use, or only handed to such a parameter)."""
    left: dict[tuple[int, int], tuple[Definition, list]] = {}
    calls_in, calls_of_ = collections.defaultdict(list), collections.defaultdict(list)
    for f, cs in tree.calls.items():
        for c in cs:
            calls_in[id(c[3])].append((f, c))
            calls_of_[id(c[1])].append((f, c))
    for ds in tree.defs.values():
        for d in ds:
            if d.entry or id(d) in tree.taken or "?" in d.names:
                continue
            cs = calls_of_[id(d)]
            if any(len(c[2]) != len(d.params) for _, c in cs):
                continue
            b = tree.blank[d.file]
            if re.search(r"\b(?:run|dispatch)\(", b[slice(*d.body)]):         # the original's lifted code behind a prototype: the names are its interface
                continue
            for i, p in enumerate(d.names):
                if (d.file, d.name, p) in keep or not all(pure(tree.blank[f][slice(*c[2][i])]) for f, c in cs):
                    continue
                uses = [d.body[0] + m.start() for m in re.finditer(rf"(?<![\w.])(?<!->){p}\b", b[slice(*d.body)])]
                at = []
                for u in uses:
                    if re.search(r"[;{}]\s*\(void\)$", b[max(0, u - 60):u]) and b[u + len(p):u + 60].lstrip()[:1] == ";":
                        continue
                    best = None                     # the innermost call it is a whole argument of
                    for _, c in calls_in[id(d)]:
                        for j, (x, y) in enumerate(c[2]):
                            if x <= u < y and is_name(b[x:y]) == p:
                                best = (id(c[1]), j)
                    if best is None:
                        break
                    at.append(best)
                else:
                    left[id(d), i] = (d, at)
    while gone := [k for k, (_, at) in left.items() if any(t not in left for t in at)]:
        for k in gone:
            del left[k]
    out: dict[int, tuple[Definition, set[int]]] = {}
    for (n, i), (d, _) in left.items():
        out.setdefault(n, (d, set()))[1].add(i)
    return out


def without_params(tree: "Tree", gone: dict[int, tuple[Definition, set[int]]]) -> dict[str, str]:
    """The texts without the parameters GONE: definitions, prototypes, calls, `(void)x;`."""
    edits: dict[str, list[tuple[int, int, str]]] = collections.defaultdict(list)
    for f, b in tree.blank.items():
        for (g, at), (op, end) in tree.heads.items():
            if g != f:
                continue
            name = re.compile(r"\w+").match(b, at)[0]
            d = tree.find(f, name)
            if d is None or id(d) not in gone:
                continue
            ps = [r for r in __import__("struct_pass").split_top(b, op + 1, end)]
            if len(ps) != len(d.params):
                raise No(f"{name}: a prototype with {len(ps)} parameters")
            edits[f] += cuts(ps, gone[id(d)][1], "void")
        for _, d, args, _, _ in tree.calls.get(f, []):
            if id(d) in gone:
                edits[f] += cuts(args, gone[id(d)][1], "")
    for d, ks in gone.values():
        b = tree.blank[d.file]
        for k in ks:
            for m in re.finditer(rf"(?<=[;{{}}])\s*\(void\){d.names[k]}\s*;", b[slice(*d.body)]):
                edits[d.file].append((d.body[0] + m.start(), d.body[0] + m.end(), ""))
    out = {}
    for f, es in edits.items():
        t, last = tree.texts[f], len(tree.texts[f]) + 1
        for x, y, new in sorted(es, key=lambda e: (e[0], -e[1]), reverse=True):
            t = t[:x] + new + t[y:]
        out[f] = t
    return out


def cuts(ranges: list[tuple[int, int]], gone: set[int], empty: str) -> list[tuple[int, int, str]]:
    """The edits that take the elements GONE out of a comma list."""
    keep = [i for i in range(len(ranges)) if i not in gone]
    if not keep:
        return [(ranges[0][0], ranges[-1][1], empty)]
    out = []
    for i in gone:
        if i < keep[0]:
            out.append((ranges[i][0], ranges[i + 1][0], ""))
        else:
            out.append((ranges[i][0] - 1, ranges[i][1], ""))
    return out


@functools.lru_cache(maxsize=1)
def lifted_inputs() -> dict[str, set[str]]:
    """Function -> the inputs in its lifted header. contract_outputs.real_inputs() leaves out what a push only saves, but does not
    see the frame of `push {r0-r3}; b tail` read in the tail (sub_8045FC6), and the function test compares a handler's lifted inputs."""
    out = {}
    for f in sorted((unwrap.ROOT / "cport" / "src" / "lifted").glob("*.c")):
        for m in re.finditer(r"\n/\* (\w+): [0-9A-F]{8}-[0-9A-F]{8} [^\n]*\n/\*   inputs:([^\n]*)\n", f.read_text(errors="replace")):
            out[m[1]] = set(m[2].split())
    return out


@functools.lru_cache(maxsize=1)
def call_stubs() -> set[str]:
    """The functions that are only `bx rN`: they enter a callback nobody knows here, with the arguments in r0-r3."""
    out = set()
    for f in sorted((unwrap.ROOT / "bn6f" / "asm").glob("*.s")):
        out |= set(re.findall(r"\n(\w+):\n(?:\s*(?://[^\n]*)?\n)*\s+bx r[0-7]\b", f.read_text(errors="replace")))
    return out


class Registers:
    """Which `Rn = value;` of the tree set a register that no code below, and no caller above, reads."""

    def __init__(self, tree: "Tree", by_name: dict):
        self.tree, self.by_name = tree, by_name
        self.above = collections.defaultdict(list)          # id of a function -> [(file, call offset, the function it is in)]
        self.below = collections.defaultdict(list)          # id of a function -> the functions it calls
        for f, cs in tree.calls.items():
            for at, d, _, home, (_, end) in cs:
                self.above[id(d)].append((f, end, home))
                self.below[id(home)].append(d)
        self._taken_in: dict[int, set[str]] = {}
        self._own: dict[int, list] = {}
        self._uses: dict[int, set[str]] = {}
        self._through: dict[int, bool] = {}
        self._exit: dict[tuple[int, str], bool] = {}
        self._events: dict[int, list] = {}

    def lint_of(self, d: Definition):
        return self.by_name.get((d.file, d.name))

    def events(self, d: Definition, calls: bool = True) -> list[tuple[int, str, set[str], bool]]:
        """What the body does with registers, in order: (offset, get | maybe | set | return, the registers, under no branch).
        CALLS: with what its calls of C functions read."""
        if (have := (self._events if calls else self._own).get(id(d))) is not None:
            return have
        import contract_outputs
        b, (lo, hi) = self.tree.blank[d.file], d.body
        ins, every = unwrap.contract_inputs(), {f"R{n}" for n in range(13)}
        up = lambda rs: {r.upper() for r in rs if r[0] == "r"} & every
        used = lambda x, need: need if (u := contract_outputs.used_inputs(x)) is None else need & up(u)
        out = []
        for m in re.finditer(rf"(?<![\w.>&])(?P<set>R\d+)\s*=(?!=)|(?<![\w.>])(?P<get>R\d+)\b|\b(?P<ret>return|run|dispatch)\b|{unwrap.GUEST_CALLS.pattern}", b[lo:hi]):
            at = lo + m.start()
            top = b.count("{", lo + 1, at) == b.count("}", lo + 1, at)
            if m["set"]:
                stmt = b[max(b.rfind(x, 0, at) for x in ";{}") + 1:at]
                out.append((b.find(";", at), "set", {m["set"]}, top and re.fullmatch(r"\s*(?:R\d+\s*=\s*)*", stmt) is not None))
            elif m["get"]:
                out.append((at, "get", {m["get"]}, top))
            elif m["ret"]:
                out.append((b.find(";", at), "return", set(), top) if m["ret"] == "return" else (at, "get", every, top))
            else:
                name, addr, bios = m[m.re.groups - 2], m[m.re.groups - 1], m[m.re.groups]
                if addr and (fixed := re.fullmatch(r"\(?A_(\w+)\s*[+|]\s*1u?\)?", addr.strip())):
                    name = fixed[1]
                may: set[str] = set()                       # read, but only to be saved: enough to keep a value that is not there already
                if bios:
                    need = set(unwrap.BIOS_INPUTS.get(bios, "R0 R1 R2 R3").split())
                elif name:
                    need = used(name, up(ins[name]) if name in ins else every)
                    may = up(lifted_inputs()[name]) if name in lifted_inputs() else every
                    if name in call_stubs():
                        need = need | {"R0", "R1", "R2", "R3"}
                else:                                       # the function test compares what the handler's lifted contract reads, pushes too
                    need, may = up({r.lower() for r in unwrap.indirect_reads(self.lint_of(d))}) if self.lint_of(d) else every, every
                    if (owner := self.owner(d)) in contract_outputs.used_analysis().p.funcs:
                        need &= up(contract_outputs.indirect_inputs(owner, contract_outputs.used_analysis())) | self.named(d)
                out += [(at, "get", need, top), (at, "maybe", may - need, top)]
        self._own[id(d)] = [e for e in out]
        for at, g, _, home, _ in self.tree.calls.get(d.file, []) if calls else ():
            if home is d:
                t = self.lint_of(g)
                need = up(ins.get(g.name, {"r0", "r1", "r2", "r3"})) if g.entry else unwrap.reads_below(t, self.by_name) & every if t else every
                real = used(g.name, need) if g.entry else need & self.uses(g)
                may = every if not g.entry and self.through(g) else need | (up(lifted_inputs().get(g.name, ())) if g.entry else self.taken_in(g))
                out += [(at, "get", real, False), (at, "maybe", may - real, False)]
        if not calls:
            return out
        self._events[id(d)] = out = sorted(out, key=lambda e: e[0])
        return out

    def owner(self, d: Definition) -> str:
        """The original function whose part D is in."""
        t = self.tree.texts[d.file]
        m = re.compile(r"/\* ── (\w+) ── \*/").match(t, max(t.rfind("/* ── ", 0, d.start), 0))
        return m[1] if m else ""

    def named(self, d: Definition) -> set[str]:
        """What the functions read whose address D's part names (`A_X | 1`)."""
        import contract_outputs
        t = self.tree.texts[d.file]
        z = t.find("/* ── ", d.start)
        out: set[str] = set()
        for x in re.findall(r"\bA_(\w+)\s*[+|]\s*1u?\b", t[max(t.rfind("/* ── ", 0, d.start), 0):z if z > 0 else len(t)]):
            u = contract_outputs.used_inputs(x)
            out |= {f"R{n}" for n in range(13)} if u is None else {r.upper() for r in u if r[0] == "r"}
        return out

    def taken_in(self, d: Definition, above: tuple = ()) -> set[str]:
        """The registers that the guest calls of D and of the C functions below it may take as D's caller left them."""
        if (have := self._taken_in.get(id(d))) is not None:
            return have
        out, given = set(), set()
        inner = [(at, "below", self.taken_in(g, (*above, id(d))) if not g.entry else {f"R{n}" for n in range(13)}, False)
                 for at, g, _, home, _ in self.tree.calls.get(d.file, []) if home is d and id(g) not in (*above, id(d))]
        for _, kind, regs, top in sorted(self.events(d, False) + inner, key=lambda e: e[0]):
            if kind in ("get", "maybe", "below"):
                out |= regs - given
            elif kind == "set" and top:
                given |= regs
        if not above:
            self._taken_in[id(d)] = out
        return out

    def uses(self, d: Definition) -> set[str]:
        """The registers that D and the C functions below it hand to code that uses them, or read themselves."""
        import contract_outputs
        if id(d) not in self._uses:
            out, seen, todo = set(), {id(d)}, [d]
            while todo:
                f = todo.pop()
                if f.entry:
                    u = contract_outputs.used_inputs(f.name)
                    out |= {f"R{n}" for n in range(13)} if u is None else {r.upper() for r in u if r[0] == "r"}
                    continue
                out |= {r for _, kind, regs, _ in self.events(f, False) if kind == "get" for r in regs}
                todo += [g for g in self.below[id(f)] if id(g) not in seen]
                seen |= {id(g) for g in self.below[id(f)]}
            self._uses[id(d)] = out
        return self._uses[id(d)]

    def through(self, d: Definition, seen: tuple = ()) -> bool:
        """Whether D or a C function below it calls through a code address."""
        if id(d) not in self._through:
            self._through[id(d)] = "GUEST_CALL_ADDR" in self.tree.blank[d.file][slice(*d.body)] or any(
                self.through(g, (*seen, id(d))) for g in self.below[id(d)] if not g.entry and id(g) not in (*seen, id(d)))
        return self._through[id(d)]

    def read_after(self, d: Definition, at: int, reg: str, seen: frozenset = frozenset()) -> bool:
        """Whether something may read REG between the offset AT of D and the next value it gets, in D or back in its callers."""
        import contract_outputs
        b = self.tree.blank[d.file]
        where, k, loop = at, at, False
        while k > d.body[0]:                       # a loop runs the code in front of AT again
            depth = 0
            while k > d.body[0] and depth >= 0:
                k -= 1
                depth += (b[k] == "}") - (b[k] == "{")
            if k > d.body[0] and re.search(r"(?:\b(?:for|while)\s*\(.*\)|\bdo)\s*$", b[max(b.rfind(x, 0, k) for x in "{}") + 1:k], re.S):
                where, loop = k, True
        for e, kind, regs, top in self.events(d):
            if e <= where or (e <= at and not loop):
                continue
            if kind in ("get", "maybe") and reg in regs:
                return True
            if kind == "return" and self.read_at_exit(d, reg, seen):
                return True
            if kind == "set" and reg in regs and top and e > at:
                return False
            if kind == "return" and top:
                return False
        return self.read_at_exit(d, reg, seen)

    def read_at_exit(self, d: Definition, reg: str, seen: frozenset) -> bool:
        import contract_outputs
        if (have := self._exit.get((id(d), reg))) is not None:
            return have
        if id(d) in seen:
            return False
        if d.entry:
            real = contract_outputs.all_real_outputs().get(d.name)
            ch = contract_outputs.may_change(d.name)       # a register the original gives back: this set may be what puts it back
            r = real is None or ch is None or reg.lower() in real or reg.lower() not in ch
        elif id(d) in self.tree.taken:
            r = True
        else:
            r = any(self.read_after(home, end, reg, seen | {id(d)}) for _, end, home in self.above[id(d)])
        if not seen:
            self._exit[id(d), reg] = r
        return r

    def carried(self, d: Definition, value: str, reg: str, at: int, seen: frozenset = frozenset()) -> bool:
        """Whether VALUE at the offset AT of D is what REG still holds: a parameter that every caller fills from REG as its own
        caller left it, with nothing in between that may change REG."""
        import contract_outputs
        b = self.tree.blank[d.file]
        if d.entry:
            if value != reg:
                return False
        elif value not in d.names or id(d) in self.tree.taken or re.search(rf"(?<![\w.>])(?:{value}\s*(?:[-+|&^*/]|<<|>>)?=(?!=)|{value}(?:\+\+|--)|&\s*{value}\b)", b[slice(*d.body)]):
            return False
        for m in re.finditer(rf"(?<![\w.>])(R\d+)\s*=(?!=)\s*(\w+)?|&(R\d+)|{unwrap.GUEST_CALLS.pattern}", b[d.body[0]:at]):
            if m[1]:
                if m[1] == reg and m[2] != value:
                    return False
            elif m[3]:
                if m[3] == reg:
                    return False
            else:
                name = m[m.re.groups - 2]
                ch = contract_outputs.may_change(name) if name else None
                if ch is None or reg.lower() in ch:
                    return False
        for x, g, _, home, _ in self.tree.calls.get(d.file, []):
            if home is d and x < at and reg in self.changes(g):
                return False
        if d.entry or id(d) in seen:
            return True
        i = d.names.index(value)
        ups = [(f, c) for f, cs in self.tree.calls.items() for c in cs if c[1] is d] if not hasattr(self, "_ups") else self._ups[id(d)]
        for f, (x, _, args, home, _) in ups:
            v = is_name(self.tree.blank[f][slice(*args[i])]) if len(args) == len(d.names) else None
            if v is None or not self.carried(home, v, reg, x, seen | {id(d)}):
                return False
        return bool(ups)

    def changes(self, d: Definition, seen: tuple = ()) -> set[str]:
        """The registers that D and the C functions below it may leave changed."""
        import contract_outputs
        self._changes = getattr(self, "_changes", {})
        if id(d) in self._changes:
            return self._changes[id(d)]
        every = {f"R{n}" for n in range(13)}
        up = lambda ch: every if ch is None else {r.upper() for r in ch if r[0] == "r"}
        if d.entry:
            return up(contract_outputs.may_change(d.name))
        out: set[str] = set()
        b = self.tree.blank[d.file][slice(*d.body)]
        for m in re.finditer(rf"(?<![\w.>])(R\d+)\s*(?:[-+|&^*/]|<<|>>)?=(?!=)|&(R\d+)|{unwrap.GUEST_CALLS.pattern}", b):
            out |= {m[1] or m[2]} if m[1] or m[2] else {"R0", "R1", "R3"} if m[m.re.groups] else up(contract_outputs.may_change(m[m.re.groups - 2]) if m[m.re.groups - 2] else None)
        for _, g, _, home, _ in self.tree.calls.get(d.file, []):
            if home is d and id(g) not in seen and g is not d:
                out |= self.changes(g, (*seen, id(d)))
        if not seen:
            self._changes[id(d)] = out
        return out


def unread_sets(tree: "Tree", regs: Registers) -> dict[str, list[tuple[int, int, str]]]:
    """file -> the statements `Rn = value;` of typed functions that can go, as edits."""
    regs._ups = collections.defaultdict(list)
    for f, cs in tree.calls.items():
        for c in cs:
            regs._ups[id(c[1])].append((f, c))
    edits: dict[str, list[tuple[int, int, str]]] = collections.defaultdict(list)
    for f, ds in tree.inside.items():
        b = tree.blank[f]
        for d in ds:
            through = "GUEST_CALL_ADDR" in b[slice(*d.body)]        # its `R0 = state; R1 = handler;` is the form dispatch_direct.py knows
            if d.entry or not regs.above[id(d)]:
                continue
            for m in REG_SET.finditer(b, *d.body):
                if not re.search(r"[;{}]\s*$", b[:m.start()][-400:]) or is_name(m[2]) not in d.names or through and int(m[1]) < 2:
                    continue
                reg = f"R{m[1]}"
                later = [e for e in regs.events(d) if e[0] > m.end() and e[1] == "get" and reg in e[2]]
                if not regs.read_after(d, m.end() - 1, reg):
                    edits[f].append((m.start(), m.end(), ""))
                elif not later and not in_loop(b, d, m.start()) and regs.carried(d, is_name(m[2]), reg, m.start()):
                    edits[f].append((m.start(), m.end(), ""))
    return edits


def in_loop(b: str, d: Definition, at: int) -> bool:
    return re.search(r"\b(?:for|while|do)\b", b[slice(*d.body)]) is not None and b.count("{", d.body[0] + 1, at) != b.count("}", d.body[0] + 1, at)


def without_results(tree: "Tree") -> tuple[dict[str, str], int]:
    """The texts with the register results nobody looks at gone: a static function whose calls are all statements returns nothing,
    and a result struct of one file loses the fields that its file never reads."""
    called = collections.defaultdict(list)
    for f, cs in tree.calls.items():
        for c in cs:
            called[id(c[1])].append((f, c))
    word = re.compile(r"\w+")
    heads = collections.Counter((f, word.match(tree.blank[f], at)[0]) for f, at in tree.heads)
    out, n = {}, 0
    for f, ds in tree.inside.items():
        b, edits = tree.blank[f], []
        for d in ds:
            head = b[d.start:d.params[0][0]] if d.params else b[d.start:d.body[0]]
            m = re.match(r"static (?:inline )?(\w+)\s+\w+\s*\(", head)
            body = b[slice(*d.body)]
            rs = list(re.finditer(r"\breturn\b([^;]*);", body))
            if not m or m[1] == "void" or d.entry or id(d) in tree.taken or not rs or not all(re.search(r"(?<![\w.])R\d+\b", x[1]) and
                    pure(re.sub(r"\b\w+_FLAG\(\)", "0", x[1])) for x in rs):
                continue
            if heads[f, d.name] != 1:
                continue
            kept = {f"R{x}" for x, v in REG_SET.findall(body) if is_name(v) in d.names}
            if kept & set(re.findall(r"\bR\d+\b", " ".join(x[1] for x in rs))) and all(g == f and re.search(r"[;{}]\s*$", b[max(0, c[0] - 300):c[0]]) and re.match(r"\s*;", b[c[4][1] + 1:]) for g, c in called[id(d)]) and called[id(d)]:
                edits.append((d.start + m.start(1), d.start + m.end(1), "void"))
                for x in rs:
                    last = not body[x.end():].strip()
                    edits.append((d.body[0] + x.start(), d.body[0] + x.end(), "" if last else "return;"))
                n += 1
        if edits:
            t = tree.texts[f]
            for x, y, new in sorted(edits, reverse=True):
                if not new and not t[t.rfind("\n", 0, x) + 1:x].strip():
                    x, y = t.rfind("\n", 0, x), y
                t = t[:x] + new + t[y:]
            out[f] = t
    for f in tree.texts:
        if not f.endswith(".h"):
            t = out.get(f, tree.texts[f])
            parts = re.split(r"(?m)^(?=/\* ── )", t)
            words = collections.Counter(re.findall(r"\w+", t))
            done = [without_fields(p, words) if "typedef struct" in p else (p, 0) for p in parts]
            if k := sum(x[1] for x in done):
                out[f] = "".join(x[0] for x in done)
                n += k
    return out, n


RESULT = re.compile(r"^typedef struct \{\n?((?:[^{}])*)\} (\w+);\n", re.M)


def without_fields(text: str, words: collections.Counter) -> tuple[str, int]:
    """The part TEXT without the fields of its register result structs (`u32 r2, r3; bool z;`, filled by `return (T){R2, R3, ...}`) that nothing reads.
    WORDS: how often its file has each word (a struct another part names stays)."""
    import struct_pass as sp
    n = 0
    for m in reversed(list(RESULT.finditer(text))):
        if len(re.findall(rf"\b{m[2]}\b", text)) != words[m[2]]:
            continue
        types = [re.fullmatch(r"\s*(u32|bool)\s+([\w\s,]+)", x) for x in m[1].split(";")[:-1]]
        b = sp.blank(text)
        fills = list(re.finditer(rf"\breturn \({m[2]}\)\{{([^;{{}}]*)\}};", b))
        uses = len(re.findall(rf"\b{m[2]}\b", b))
        if not types or not all(types) or len(fills) != 1 or "/*" in m[1]:
            if types and all(types) and not fills and uses == 1:          # what it was the result of returns nothing now
                text, n = text[:m.start()] + text[m.end():], n + 1
            continue
        names = [(k[1], x.strip()) for k in types for x in k[2].split(",")]
        values = [x.strip() for x in adapters.split_top(fills[0][1], ",")]
        if len(names) != len(values) or not all(re.fullmatch(r"R\d+|\w+_FLAG\(\)", v) for v in values) or not all(re.fullmatch(r"r\d+|[zncv]|nz", x) for _, x in names):
            continue
        # locals of the type: each is only read by field
        vs = set(re.findall(rf"\b{m[2]}\s+(\w+)\s*[=;]", b))
        if uses != 2 + len(re.findall(rf"\b{m[2]}\s+\w+\s*[=;(]", b)):
            continue
        read = {x for v in vs for x in re.findall(rf"\b{v}\.(\w+)", b)} | set(re.findall(r"\)\s*\.(\w+)", b))
        if any(re.search(rf"(?<![\w.>]){v}\b(?!\s*(?:\.|=(?!=)|;))|(?:return|=|\()\s*{v}\s*;", b) for v in vs) or re.search(rf"\breturn call_\w+\([^;]*\);", b[fills[0].end():fills[0].end()]):
            continue
        fn = home_of(b, fills[0].start())
        if not fn or re.search(rf"\breturn {fn}\(", b):
            continue
        body = b[b.rfind("\n}", 0, fills[0].start()) + 1:fills[0].start()]
        head = re.search(rf"\b{fn}\(([^)]*)\)", body)
        given = {f"R{x}" for x, v in REG_SET.findall(body) if head and re.search(rf"\b{is_name(v)}\b", head[1])}
        keep = [k for k, (_, x) in enumerate(names) if x in read or values[k] not in given]      # the others keep no set alive
        if not keep or len(keep) == len(names):
            continue
        fields = "".join(f"    {ty} {', '.join(names[k][1] for k in keep if names[k][0] == ty)};\n" for ty in ("u32", "bool") if any(names[k][0] == ty for k in keep))
        keep.sort(key=lambda k: names[k][0] != "u32")
        text = text[:fills[0].start(1)] + ", ".join(values[k] for k in keep) + text[fills[0].end(1):]
        text = text[:m.start(1)] + fields + text[m.end(1):]
        n += len(names) - len(keep)
    return text, n


def home_of(b: str, at: int) -> str | None:
    """The name of the function that the offset AT of the text B (reading layout: a head is one line) is in."""
    ms = re.findall(r"^[A-Za-z_][^\n;]*?\b(\w+)\([^\n]*\{[ \t]*$", b[max(0, b.rfind("\n}", 0, at)):at], re.M)
    return ms[-1] if ms else None


def narrow(write: bool = True) -> None:
    """The three steps over the whole tree: results nobody reads, register sets nobody reads, parameters nobody reads."""
    import lint
    fns = [f for f in lint.lint([str(unwrap.GAME)], reading=True) if f.kind != "file"]
    count = collections.Counter(f.name for f in fns)
    by_name = {f.name: f for f in fns if count[f.name] == 1} | {(f.file, f.name): f for f in fns}
    texts = {cformat.game_name(f): cformat.read(f) for f in sorted(unwrap.GAME.rglob("*.c"))}
    texts.update({f"../../include/{f.name}": f.read_text(encoding="utf-8") for f in sorted((unwrap.ROOT / "cport" / "include").glob("*.h"))})
    old = dict(texts)
    keep = undocumented(Tree(texts), by_name)
    new, n = without_results(Tree(texts))
    print("register results nobody reads:", n)
    texts.update(new)
    t = Tree(texts)
    edits = unread_sets(t, Registers(t, by_name))
    print("register sets nobody reads:", sum(map(len, edits.values())))
    for f, es in edits.items():
        for x, y, _ in sorted(es, reverse=True):
            a, z = texts[f].rfind("\n", 0, x) + 1, texts[f].find("\n", y) + 1
            whole = not texts[f][a:x].strip() and not texts[f][y:z].strip()
            texts[f] = texts[f][:a if whole else x] + texts[f][z if whole else y:]
        texts[f] = re.sub(rf"{re.escape(NOTE)}(?!    R\d+ = )", "", texts[f])
    for _ in range(4):                      # a local that only held an argument goes, and the parameter it came from
        t = Tree(texts)
        gone = unread_params(t, keep)
        print("parameters nobody reads:", sum(len(k) for _, k in gone.values()), "of", len(gone), "functions")
        if not gone:
            break
        texts.update(without_params(t, gone))
        for f in texts:
            if not f.endswith(".h"):
                texts[f] = without_locals(texts[f], old[f])
    for f, text in texts.items() if write else ():
        if text != old[f]:
            if f.endswith(".h"):
                (unwrap.GAME / f).write_text(text, encoding="utf-8")
            else:
                cformat.write(unwrap.GAME / f, text)


def without_locals(text: str, old: str) -> str:
    """TEXT without the locals that had a use in OLD and have none now, and without the `kept_rN` they were."""
    parts = re.compile(r"(?m)^(?=/\* ── \w+ ── \*/)")
    have = {p.split("\n", 1)[0]: p for p in parts.split(old)}
    out = []
    for p in parts.split(text):
        o = have.get(p.split("\n", 1)[0])
        if o is not None and o != p:
            import struct_pass as sp
            while True:
                b, bo = sp.blank(p), sp.blank(o)
                for m in re.finditer(r"(?<=[;{}])[ \t]*\n?[ \t]*(?:const )?(?:struct )?\w+ \*?(\w+) = ([^;{}]*);", b):
                    name = m[1]
                    if re.match(r"\s*(?:return|typedef|enum|static)\b", m[0]) or not pure(m[2]):
                        continue
                    end = b.find("\n}", m.end())
                    if re.search(rf"\b{name}\b", b[m.end():end]) or not re.search(rf"\b{name}\b[^;]*[;),]", bo) or len(re.findall(rf"\b{name}\b", bo)) < 2:
                        continue
                    k = m.start()
                    p = p[:k] + p[m.end():]
                    break
                else:
                    break
        out.append(p)
    return "".join(out)


def main() -> None:
    if len(sys.argv) < 2 or sys.argv[1] not in ("stats", "apply", "results", "results-stats", "tidy", "frames", "frames-stats", "narrow", "narrow-stats"):
        raise SystemExit(__doc__)
    for i in [i for i, x in enumerate(sys.argv) if x == "--as"]:
        name, r, p = re.fullmatch(r"(\w+):(R\d+)=(.+)", sys.argv[i + 1]).groups()
        AS.setdefault(name, {})[r] = p
    names = {x for i, x in enumerate(sys.argv) if i > 1 and x not in ("--named", "--as") and sys.argv[i - 1] != "--as"}
    if sys.argv[1].startswith("frames"):
        print(" ".join(run_frames(names, sys.argv[1] == "frames")))
        return
    if sys.argv[1].startswith("narrow"):
        narrow(sys.argv[1] == "narrow")
        return
    if sys.argv[1] == "tidy":
        print(" ".join(tidy()))
        return
    if sys.argv[1] in ("stats", "apply"):
        print(" ".join(run(names, sys.argv[1] == "apply", "--named" in sys.argv)))
    else:
        print(" ".join(run_results(names, sys.argv[1] == "results")))


if __name__ == "__main__":
    main()
