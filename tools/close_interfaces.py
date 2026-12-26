#!/usr/bin/env python3
"""Give functions that still make guest calls inside a C interface that needs nothing from guest registers. No model.

  tools/close_interfaces.py stats            the functions it would change, and why the others stay
  tools/close_interfaces.py apply [--named] [NAME...]  give them their inputs, in cport/src/game; --named: only the
                                             functions that have a parameter for every one (none becomes `entry_rN`)
  tools/close_interfaces.py results [NAME...]  then the registers their callers read as results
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


def with_inputs(entry: str, typed: str, need: set[str], text: str, uses: int, named: bool = False) -> str:
    """TEXT with TYPED setting the registers NEED from its parameters; the ones it has none for become parameters.
    USES: how often the tree names TYPED."""
    start, op, cl = call_in(entry, typed, text)
    args = adapters.split_top(text[op + 1:cl], ",")
    d = find(typed, text)
    params = [p.strip() for p in adapters.split_top(d[3], ",") if p.strip() != "void"]
    if len(args) != len(params):
        raise No("the call and the definition disagree")
    sets, extra = [], []
    before = text[start:op]
    for r in sorted(need, key=lambda x: int(x[1:])):
        if re.search(rf"\b{r}\b\s*=(?!=)", before):
            raise No(f"the adapter sets {r} first")
        for a, p in zip(args, params):
            if a == r and re.fullmatch(r"(?:const )?(?:u32|s32) \w+", p) or re.fullmatch(rf"G\(\w+, {r}\)", a) and "*" in p:
                name = re.findall(r"\w+", p)[-1]
                sets.append(f"    {r} = {'(u32)(uintptr_t)' if '*' in p else ''}{name};\n")
                break
        else:
            extra.append(r)
            sets.append(f"    {r} = entry_{r.lower()};\n")
    if named and extra:
        raise No("Rn would become parameters without a meaning")
    if len(extra) > MOST_EXTRA:
        raise No(f"{len(extra)} registers are no parameter")
    if extra and uses > 2:
        raise No(f"{', '.join(extra)} would become parameters, and others call it")
    if any(re.search(rf"\bentry_{r.lower()}\b", d[3]) for r in extra):
        raise No("has such a parameter")
    if extra:
        text = text[:op + 1] + ", ".join([*args, *extra]) + text[cl:]
        d = find(typed, text)
    plist = ", ".join([*params, *(f"u32 entry_{r.lower()}" for r in extra)]) or "void"
    note = NOTE
    if extra:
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
    return text[:d.start()] + f"{WHY}{d[1]}{d[2]}{typed}({d[3]}){d[4]}{{\n{body}" + text[close:]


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
    fns = lint.lint([str(unwrap.GAME)])
    count = collections.Counter(f.name for f in fns if f.kind != "file")
    by_name = {f.name: f for f in fns if f.kind != "file" and count[f.name] == 1}
    by_name.update({(f.file, f.name): f for f in fns if f.kind != "file"})
    words: collections.Counter = collections.Counter()
    for f in unwrap.GAME.glob("*.c"):
        words.update(re.findall(r"\b[a-z_A-Z]\w*(?=\s*\()", re.sub(r"/\*.*?\*/", " ", f.read_text(errors="replace"), flags=re.S)))
    return by_name, unwrap.callees(unwrap.GAME), words


def edit_part(entry: str, file: str, change) -> None:
    """Run CHANGE on the text of ENTRY's part."""
    path = unwrap.GAME / file
    text = path.read_text(errors="replace")
    m = re.search(rf"^/\* ── {re.escape(entry)} ── \*/\n.*?(?=^/\* ── \w+ ── \*/|\Z)", text, re.M | re.S)
    if not m:
        raise No("no part of its own")
    path.write_text(text[:m.start()] + change(m[0]) + text[m.end():])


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
            if not need:
                raise No("no contract to go by")
            change = lambda t: with_inputs(n, c.typed, need, t, words[c.typed], named)
            if write:
                edit_part(n, c.file, change)
            else:
                change((unwrap.GAME / c.file).read_text(errors="replace"))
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
                change((unwrap.GAME / cs[n].file).read_text(errors="replace"))
            done.append(n)
        except No as e:
            why[str(e)] += sum(regs.values())
            print(f"  {n}: {dict(regs)}: {e}")
    print("results:", len(done), "functions;", ", ".join(f"{k}: {v}" for k, v in why.most_common(9)))
    return done


def main() -> None:
    if len(sys.argv) < 2 or sys.argv[1] not in ("stats", "apply", "results", "results-stats", "tidy"):
        raise SystemExit(__doc__)
    names = set(sys.argv[2:]) - {"--named"}
    if sys.argv[1] == "tidy":
        print(" ".join(tidy()))
        return
    if sys.argv[1] in ("stats", "apply"):
        print(" ".join(run(names, sys.argv[1] == "apply", "--named" in sys.argv)))
    else:
        print(" ".join(run_results(names, sys.argv[1] == "results")))


if __name__ == "__main__":
    main()
