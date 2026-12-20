#!/usr/bin/env python3
"""Typed interfaces for dead code: a typed C function and a thin `Next` adapter for every lifted-only unit that
north_star.dead_code() lists (user, 2026-12-20: code no Falzar player can run counts at level 3 by its interface
alone, whatever its body). No model calls: each part is generated from the lifted output.

  tools/dead_interface.py --dry              count the units, how many the scheme handles and why the rest are left
  tools/dead_interface.py --list             one line per unit: NAME, handled or the reason it is left, the signature
  tools/dead_interface.py --show NAME        print the part it would install for NAME
  tools/dead_interface.py --install [--limit N] [--names NAME...]
                                             write the parts into cport/src/game (tools/layout.py places each in the
                                             file of its bn6f source), then re-run the lifter so it leaves them out

A part holds, for a unit NAME (behaviour unchanged: the lifted body runs on the same guest state as before):
  L_NAME        the lifted body as tools/lifter wrote it (static, `register form:` note), RETURN_NR made RETURN so
                that it publishes its return address (the lifter does the same for every overridden unit). L_NAME
                is the lifter's name for the lifted original of a readable NAME, so tools/abi/leftovers.py and
                preserves.py give a call of it NAME's contract
  NAME_typed    the typed function: one u32 parameter per input register of the lifter's contract (r0-r9, r11,
                r12; r10 is the toolkit and lr the return address, both read where they are) and one per input
                flag; it returns r0 when the contract lists r0 as an output, else nothing. It puts its arguments
                in the guest registers, runs L_NAME (and every tail call it makes), and gives back r0 and LR
                as GUEST_CALL does, so a typed caller can call it directly. `register form:` note: it runs guest code
  NAME          the thin adapter lint.py calls "adapter": reads the registers, calls NAME_typed, writes r0 back;
                returns DONE because the lifted body has set cpu.ret (also when it unwinds to another frame)
Parameter names come from the symbols/db entry's `interface:` line (`(r5 = battle object, ...)` -> battle_object),
else a0, a1, ... after the register.

Left out (and counted): units with more than one entry (the lifter needs every entry defined), IWRAM code, ARM
code, and units that read arguments from the caller's stack frame (a load or address at sp+N at or above what
the unit itself pushed: a typed signature would miss them).
"""
from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path[:0] = [os.path.join(ROOT, "tools"), os.path.join(ROOT, "tools", "verify"), os.path.join(ROOT, "tools", "convert")]
import funcindex  # noqa: E402
import layout  # noqa: E402
import north_star  # noqa: E402

GAME = os.path.join(ROOT, "cport", "src", "game")
INBOX = "inbox_dead.c"
IWRAM_TXT = os.path.join(ROOT, "tools", "lifter", "iwram.txt")
PARAM_REGS = [f"r{i}" for i in range(13) if i != 10]
FLAGS = ("nz", "c", "v")
KEYWORDS = set("""auto break case char const continue default do double else enum extern float for goto if inline int
long register restrict return short signed sizeof static struct switch typedef union unsigned void volatile while bool
true false u8 u16 u32 u64 s8 s16 s32 s64 sp lr pc cpu run dispatch return_address""".split())
STOP = {"with", "from", "of", "or", "and", "to", "for", "in", "on", "at", "that", "which", "as", "if", "when", "the",
        "a", "an", "is", "its", "it", "by", "into", "being", "e", "g", "ie", "i", "plus", "minus", "whose", "where",
        "s", "currently", "already"}


# ── reading the lifted output and the db ──────────────────────────────────────────────────────────────────────────

def lifted_blocks() -> dict[str, tuple[str, str]]:
    """NAME -> (lifted file, its block: header comments, SAVE/LOAD macros, the function, the #undefs), for the units
    the lifter wrote out (not the difftest copies of readable ones)."""
    out: dict[str, tuple[str, str]] = {}
    for path in funcindex.lifted_files():
        base = os.path.basename(path)
        if base.startswith("difftest_lifted"):
            continue
        text = open(path, encoding="utf-8", errors="replace").read()
        for m in funcindex.UNIT_START.finditer(text):
            end = text.find("#undef LOAD", m.start())
            if end < 0:
                continue
            out[m.group(1)] = (base, text[m.start(): end + len("#undef LOAD")])
    return out


def exclude_classes() -> dict[int, str]:
    """Start address -> the coverage-exclude class (unused, unreachable, gregar, link, wireless)."""
    out: dict[int, str] = {}
    for line in open(os.path.join(ROOT, "symbols", "coverage-exclude.tsv")):
        if line.strip() and not line.startswith("#"):
            addr, _name, reason = line.rstrip("\n").split("\t", 2)
            out[int(addr, 16) & ~1] = reason.split(":", 1)[0].strip()
    return out


def db_field(name: str, key: str) -> str:
    """A top-level field of symbols/db/NAME.yaml as one line of text ('' if none): the YAML is read with a regex,
    the way tools/north_star.py reads statuses."""
    path = os.path.join(ROOT, "symbols", "db", f"{name}.yaml")
    if not os.path.exists(path):
        return ""
    text = open(path, encoding="utf-8", errors="replace").read()
    m = re.search(rf"^{key}:[ \t]*(.*(?:\n[ \t]+.*)*)", text, re.M)
    if not m:
        return ""
    value = " ".join(m.group(1).split())
    if len(value) >= 2 and value[0] == value[-1] and value[0] in "'\"":
        value = value[1:-1].replace("''", "'")
    return value


def iwram_names() -> set[str]:
    out = set()
    if os.path.exists(IWRAM_TXT):
        for line in open(IWRAM_TXT):
            f = line.split("#")[0].split()
            if f:
                out.add(f[0])
    return out


# ── the checks ────────────────────────────────────────────────────────────────────────────────────────────────────

ASM = re.compile(r"/\* [0-9A-F]{8}: ([^*]*?)\s*\*/")
REGLIST = re.compile(r"\{([^}]*)\}")


def reglist_count(text: str) -> tuple[int, bool]:
    """(how many registers a {list} names, whether pc is one of them)."""
    m = REGLIST.search(text)
    if not m:
        return 0, False
    n, pc = 0, False
    for item in m.group(1).split(","):
        item = item.strip().lower()
        if "-" in item:
            a, b = (x.strip() for x in item.split("-", 1))
            if a[1:].isdigit() and b[1:].isdigit():
                n += int(b[1:]) - int(a[1:]) + 1
                continue
        if item:
            n += 1
            pc |= item == "pc"
    return n, pc


def stack_argument(block: str) -> str:
    """The first instruction that reaches into the caller's stack frame ('' if none): a load, store or address at
    sp+N where N is at or above the bytes the unit has pushed or reserved so far (in text order; a pop that
    returns ends its path and keeps the depth, so later paths still see the frame)."""
    depth = 0
    for m in ASM.finditer(block):
        insn = m.group(1).split("//")[0].strip().lower()
        op = insn.split(None, 1)[0] if insn else ""
        rest = insn[len(op):].strip()
        if op == "push" or (op in ("stmfd", "stmdb") and rest.startswith("sp!")):
            depth += 4 * reglist_count(rest)[0]
            continue
        if op == "pop" or (op in ("ldmfd", "ldmia") and rest.startswith("sp!")):
            n, pc = reglist_count(rest)
            if not pc:
                depth -= 4 * n
            continue
        sp_adj = re.fullmatch(r"(add|sub)\s+sp,\s*(?:sp,\s*)?#(0x[0-9a-f]+|\d+)", insn)
        if sp_adj:
            v = int(sp_adj.group(2), 0)
            depth += v if sp_adj.group(1) == "sub" else -v
            continue
        ref = re.search(r"\[sp(?:,\s*#(0x[0-9a-f]+|-?\d+))?\]", rest)
        if ref and op.startswith(("ldr", "str", "ldrh", "strh", "ldrb", "strb", "ldrsh", "ldrsb")):
            if int(ref.group(1) or "0", 0) >= depth:
                return insn
            continue
        addr = re.fullmatch(r"add\s+\w+,\s*sp,\s*#(0x[0-9a-f]+|\d+)", insn)
        if addr and int(addr.group(1), 0) >= depth and depth >= 0:
            if int(addr.group(1), 0) >= depth and int(addr.group(1), 0) > 0:
                return insn
        if re.search(r"\bsp\b", rest) and op in ("ldm", "ldmia", "stm", "stmia") and "sp!" not in rest:
            return insn
    return ""


def skip_reason(name: str, block: str, iwram: set[str]) -> str:
    entries = re.findall(r"^(?:\w+\s+)*Next\s+(\w+)\s*\(void\)\s*\{", block, re.M)
    if len(entries) != 1:
        return "more than one entry"
    head = block.split("{", 1)[0]
    first = block.split("\n", 1)[0]
    if " ARM" in first:
        return "ARM code"
    if re.search(r"\bIWRAM_\w+", block.split("Next", 1)[0] + head) or name in iwram or first.split(":")[1].strip().startswith("03"):
        return "IWRAM code"
    insn = stack_argument(block)
    if insn:
        return f"stack-passed arguments ({insn})"
    return ""


# ── the part ──────────────────────────────────────────────────────────────────────────────────────────────────────

def param_names(name: str, inputs: list[str], avoid: set[str]) -> dict[str, str]:
    """Register -> parameter name: from the db entry's `interface:` text (`r5 = battle object`), else aN."""
    described: dict[str, str] = {}
    interface = db_field(name, "interface").split("->", 1)[0]
    for m in re.finditer(r"\b(r1[0-2]|r[0-9])\s*=\s*([^,;)=]+)", interface):
        words = []
        for w in re.findall(r"[A-Za-z][A-Za-z0-9]*", m.group(2)):
            lw = w.lower()
            if lw in STOP:
                if words:
                    break
                continue
            if re.fullmatch(r"r1[0-2]|r[0-9]|0x[0-9a-f]+", lw) or re.fullmatch(r"o[A-Z]\w*", w) or len(lw) > 16:
                break
            words.append(lw)
            if len(words) == 3:
                break
        if words:
            described.setdefault(m.group(1), "_".join(words))
    out: dict[str, str] = {}
    used: set[str] = set()
    for reg in inputs:
        cand = described.get(reg, "")
        if (not cand or cand in KEYWORDS or cand in avoid or cand in used or re.fullmatch(r"r\d+|a\d+", cand)
                or not cand.isidentifier()):
            cand = ("flag_" + reg) if reg in FLAGS else "a" + reg[1:]
        used.add(cand)
        out[reg] = cand
    return out


def comment_text(text: str) -> str:
    return " ".join(text.replace("*/", "* /").replace("/*", "/ *").replace("—", ",").split())


def wrap(text: str, prefix: str, width: int = 112) -> list[str]:
    lines, cur = [], ""
    for w in text.split():
        if cur and len(prefix) + len(cur) + 1 + len(w) > width:
            lines.append(prefix + cur)
            cur = w
        else:
            cur = f"{cur} {w}" if cur else w
    if cur:
        lines.append(prefix + cur)
    return lines


def wrap_call(head: str, items: list[str], tail: str, indent: str = "", width: int = 116) -> list[str]:
    """`HEAD(a, b, ...)TAIL` on one line, or wrapped at the commas with the arguments under the first one."""
    one = f"{indent}{head}({', '.join(items)}){tail}"
    if len(one) <= width or not items:
        return [one]
    pad = " " * (len(indent) + len(head) + 1)
    lines, cur = [], f"{indent}{head}("
    for k, item in enumerate(items):
        piece = item + (", " if k + 1 < len(items) else f"){tail}")
        if cur.strip() and len(cur) + len(piece.rstrip()) > width and not cur.endswith("("):
            lines.append(cur.rstrip())
            cur = pad
        cur += piece
    lines.append(cur)
    return lines


def make_part(name: str, unit: funcindex.Unit, block: str, klass: str, avoid: set[str]) -> str:
    c = unit.contract
    inputs = [r for r in PARAM_REGS if r in c.inputs] + [f for f in FLAGS if f in c.inputs]
    names = param_names(name, inputs, avoid)
    returns = "r0" in c.outputs
    rtype = "u32" if returns else "void"
    left = [o for o in c.outputs if o != "r0"]

    # the lifted body: header rewritten (tools look for the lifter's own header in cport/src/lifted only)
    hdr = re.match(r"/\* \w+: ([0-9A-F]{8}-[0-9A-F]{8} \w+)(?:, bn6f ([\w.]+:\d+))? \*/\n/\*.*?\*/\n", block, re.S)
    assert hdr, name
    body = block[hdr.end():]
    body = re.sub(rf"^((?:\w+\s+)*)Next\s+{re.escape(name)}\s*\(void\)\s*\{{",
                  f"/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is {name}_typed) */\n"
                  f"static Next L_{name}(void) {{", body, count=1, flags=re.M)
    body = re.sub(r"\bRETURN_NR\(", "RETURN(", body)
    # the SAVE and LOAD macros go inside the function: their register names then belong to it (and its note),
    # not to the file scope, which lint.py cannot excuse
    defines = re.findall(r"^#define (?:SAVE|LOAD) .*\n", body, re.M)
    body = re.sub(r"^#define (?:SAVE|LOAD) .*\n", "", body, flags=re.M)
    body = re.sub(rf"(static Next L_{re.escape(name)}\(void\) \{{\n)", lambda m: m.group(1) + "".join(defines),
                  body, count=1)
    where = f"{hdr.group(1)}" + (f", bn6f {hdr.group(2)}" if hdr.group(2) else "")

    summary = comment_text(db_field(name, "summary"))
    shown_in = ", ".join(f"{'flag ' + r if r in FLAGS else r} = {names[r]}" for r in inputs)
    out = [f"/* ── {name} ── */", "/*"]
    out += wrap(f"{name}: {summary}" if summary else name, " * ")
    out += [" *"]
    out += wrap(f"Dead code: symbols/coverage-exclude.tsv marks it {klass}, so no Falzar player runs it and only its "
                f"interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit "
                f"({where}). Contract: inputs {' '.join(c.inputs) or '-'}; outputs {' '.join(c.outputs) or '-'}.", " * ")
    out += [" */"]
    out.append(body.rstrip())
    out.append("")
    note = (f"register form: dead code ({klass}); runs the lifted body on the guest registers: the arguments go in"
            f" {', '.join(('flag ' + r) if r in FLAGS else r for r in inputs) or 'no register'}"
            f"{', the result comes from r0' if returns else ''}, and LR is kept as GUEST_CALL keeps it")
    out += ["/*"] + wrap(comment_text(note), " * ") + [" */"]
    out += wrap_call(f"static {rtype} {name}_typed", [f"u32 {names[r]}" for r in inputs] or ["void"], " {")
    for r in inputs:
        out.append(f"    cpu.{r} = {names[r]};" if r in FLAGS else f"    {r.upper()} = {names[r]};")
    out.append("    u32 return_address = LR;")
    out.append(f"    run(L_{name});")
    out.append("    LR = return_address;")
    if returns:
        out.append("    return R0;")
    out.append("}")
    out.append("")
    doc = (f"{name}({shown_in}) -> {'r0' if returns else 'nothing'}. "
           + (f"The other results its contract lists ({' '.join(left)}) stay in the guest registers as the lifted body "
              "leaves them. " if left else "")
           + "The lifted body has set cpu.ret, so the adapter returns DONE.")
    out += ["/*"] + wrap(comment_text(doc), " * ") + [" */"]
    out.append(f"Next {name}(void) {{")
    out += wrap_call(f"{'R0 = ' if returns else ''}{name}_typed", [f"cpu.{r}" if r in FLAGS else r.upper() for r in inputs],
                     ";", indent="    ")
    out.append("    return DONE;")
    out.append("}")
    return "\n".join(out)


# ── the plan ──────────────────────────────────────────────────────────────────────────────────────────────────────

def survey() -> tuple[list[tuple[str, str]], dict[str, tuple[funcindex.Unit, str, str]]]:
    """([(NAME, skip reason)], {NAME: (unit, block, class)} of the handled ones), for every dead lifted-only unit."""
    dead = north_star.dead_code()
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    units = funcindex.lifted_units()
    blocks = lifted_blocks()
    classes = exclude_classes()
    iwram = iwram_names()
    skipped: list[tuple[str, str]] = []
    handled: dict[str, tuple[funcindex.Unit, str, str]] = {}
    for name in sorted(dead - readable):
        if name not in blocks or name not in units:
            skipped.append((name, "no lifted block"))
            continue
        why = skip_reason(name, blocks[name][1], iwram)
        if why:
            skipped.append((name, why))
        else:
            handled[name] = (units[name], blocks[name][1], classes.get(units[name].lo & ~1, "dead"))
    return skipped, handled


def reason_key(why: str) -> str:
    return why.split(" (", 1)[0]


def install(parts: dict[str, str]) -> tuple[list[str], dict[str, str]]:
    """Lay the parts out into cport/src/game (an inbox file, then tools/layout.py places each one in the file of its
    bn6f source, as claude_convert.install does). A part the layout blames is dropped and the layout retried."""
    dropped: dict[str, str] = {}
    todo = dict(parts)
    while todo:
        text = ('/*\n * Typed interfaces of dead code (tools/dead_interface.py).\n */\n#include "game.h"\n'
                '#include "runtime.h"\n\n' + "\n\n".join(todo[n] for n in sorted(todo)) + "\n")
        files = layout.read_game(game_dir=GAME)
        files[INBOX] = text
        plan = layout.plan(files, inbox=(INBOX,))
        if not plan.problems:
            layout.write_game(plan, GAME)
            break
        blamed = {b for cf in plan.conflicts for b in cf.blame} & set(todo)
        if not blamed:
            raise SystemExit("layout problems: " + "; ".join(plan.problems)[:2000])
        for n in blamed:
            dropped[n] = "; ".join(cf.text for cf in plan.conflicts if n in cf.blame)[:300]
            del todo[n]
    return sorted(todo), dropped


def relift() -> None:
    done = subprocess.run([sys.executable, "tools/lifter/lift.py", "--bn6f", "bn6f", "--out", "cport/src/lifted",
                           "--inc", "cport/include", "--overrides", "cport/src/game"], cwd=ROOT, capture_output=True,
                          text=True, timeout=1800)
    if done.returncode:
        raise SystemExit("lift.py failed:\n" + done.stdout[-2000:] + done.stderr[-2000:])


def main() -> int:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("--dry", action="store_true", help="counts only")
    ap.add_argument("--list", action="store_true", help="one line per unit")
    ap.add_argument("--show", metavar="NAME", help="print the part for NAME")
    ap.add_argument("--install", action="store_true", help="write the parts into cport/src/game and re-lift")
    ap.add_argument("--limit", type=int, default=0, help="at most N units (in name order)")
    ap.add_argument("--names", nargs="*", default=None, help="only these units")
    ap.add_argument("--exclude", nargs="*", default=(), help="leave these units out")
    ap.add_argument("--no-relift", action="store_true", help="do not re-run the lifter after --install")
    args = ap.parse_args()

    skipped, handled = survey()
    names = sorted(handled)
    if args.names is not None:
        names = [n for n in names if n in set(args.names)]
    names = [n for n in names if n not in set(args.exclude)]
    if args.limit:
        names = names[:args.limit]
    avoid = set(layout.header_macros())
    if args.show:
        if args.show not in handled:
            print(dict(skipped).get(args.show, "not a dead lifted-only unit"))
            return 1
        u, block, klass = handled[args.show]
        print(make_part(args.show, u, block, klass, avoid))
        return 0
    if args.list:
        for n, why in skipped:
            print(f"{n}\tleft: {why}")
        for n in sorted(handled):
            u = handled[n][0]
            print(f"{n}\ttyped\t{' '.join(u.contract.inputs)} -> {' '.join(u.contract.outputs) or '-'}")
        return 0
    counts = Counter(reason_key(w) for _, w in skipped)
    print(f"dead lifted-only units: {len(skipped) + len(handled)}; the scheme handles {len(handled)}; left {len(skipped)}"
          + "".join(f"\n  {k}: {v}" for k, v in counts.most_common()))
    if args.dry or not args.install:
        return 0
    parts = {n: make_part(n, handled[n][0], handled[n][1], handled[n][2], avoid) for n in names}
    installed, dropped = install(parts)
    for n, why in sorted(dropped.items()):
        print(f"not installed {n}: {why}")
    print(f"installed {len(installed)} parts")
    if installed and not args.no_relift:
        relift()
        print("re-lifted cport/src/lifted")
    return 0


if __name__ == "__main__":
    sys.exit(main())
