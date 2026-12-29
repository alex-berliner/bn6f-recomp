#!/usr/bin/env python3
"""Give functions that still make guest calls inside a C interface that needs nothing from guest registers. No model.

  tools/close_interfaces.py stats            the functions it would change, and why the others stay
  tools/close_interfaces.py apply [--named] [NAME...]  give them their inputs, in cport/src/game; --named: only the
                                             functions that have a parameter for every one (none becomes `entry_rN`)
  tools/close_interfaces.py results [NAME...]  then the registers their callers read as results
  tools/close_interfaces.py frames [NAME...]  functions whose adapter reserves memory on the guest stack for them (`SP -= 0x2C`):
                                             the memory becomes a local array
  tools/close_interfaces.py tidy             after tools/direct_calls.py: take the inputs back out where no guest call needs them

A typed function can be called directly once no register of its caller reaches it past its parameters
(unwrap.self_contained()). Two shapes miss that by a line, and both are only a matter of saying what the function takes:

  inputs   a guest call below takes a register that holds one of the function's own parameters (`exit_attack_state(battle_object)`
           runs the teardown, which reads r5): the function sets it (`R5 = (u32)(uintptr_t)battle_object;`). A register that
           is no parameter becomes one, when only the adapter calls the function.
  results  callers read a register that a guest call below leaves, and the function returns void: it returns that register.

What the program does stays the same: the register already held the value. Afterwards tools/direct_calls.py makes the calls."""
from __future__ import annotations

import collections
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
    for f in unwrap.GAME.glob("*.c"):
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


def main() -> None:
    if len(sys.argv) < 2 or sys.argv[1] not in ("stats", "apply", "results", "results-stats", "tidy", "frames", "frames-stats"):
        raise SystemExit(__doc__)
    for i in [i for i, x in enumerate(sys.argv) if x == "--as"]:
        name, r, p = re.fullmatch(r"(\w+):(R\d+)=(.+)", sys.argv[i + 1]).groups()
        AS.setdefault(name, {})[r] = p
    names = {x for i, x in enumerate(sys.argv) if i > 1 and x not in ("--named", "--as") and sys.argv[i - 1] != "--as"}
    if sys.argv[1].startswith("frames"):
        print(" ".join(run_frames(names, sys.argv[1] == "frames")))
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
