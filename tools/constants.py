#!/usr/bin/env python3
"""Constants pipeline: name the numbers of the typed C (docs/PROCESS.md, "Magic numbers").

  tools/constants.py inventory                every magic literal of the typed functions with its context,
                                              grouped per context, plus the numbers the assembly stores/compares;
                                              prints the sizes, writes build/constants-inventory.tsv
  tools/constants.py map                      per context group: which values already have a name in bn6f
  tools/constants.py top [N]                  the N largest context groups by uses (default 30)
  tools/constants.py show KEY                 the uses of one context group (C lines, asm lines)
  tools/constants.py propose KEY... [--model haiku]   ask Claude for names of the unnamed values of a group,
                                              check them mechanically, write symbols/constants/GROUP.yaml
  tools/constants.py generate [--check]       symbols/constants/*.yaml -> bn6f/constants/enums/recomp_constants.inc,
                                              cport/include/bn6f_constants.h and symbols/db/NAME.yaml entries

The context of a literal is what it is compared with, assigned to, passed as or returned as:
  field:CurAction     `x->CurAction = 4`, `x->CurAction == 4`, `x->CurAction & 4` (the field name; the asm side is
                      `strb r0, [r5, #oBattleObject_CurAction]` after `mov r0, #4`)
  arg:NAME#K          the K-th argument (from 0) of a call of NAME, when the literal is the whole argument
  ret:NAME            a value NAME returns
  var:NAME.v          a local or parameter v of NAME assigned or compared
  idx / scale / add / other   an array index or size, a stride or divisor, a sum, anything else
Only the first three can be named mechanically; the others are counted so the size of the job is known.

A group file (symbols/constants/GROUP.yaml) is the source of truth for new names:
  group: BattleObjectAction
  contexts: [field:CurAction]      # the literals it names; a literal of another context never changes
  structs: [BattleObject]          # the field must belong to these structs only
  prefix: BATTLE_ACTION_           # every name starts with it
  constants: [{name, value, status, summary, uses: [function names], evidence: [...]}]
Existing constants (bn6f equates, struct_const, enums) need no entry: `map` finds them.
"""
from __future__ import annotations

import argparse
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
BN6F = ROOT / "bn6f"
GROUPS = ROOT / "symbols" / "constants"
INC = BN6F / "constants" / "enums" / "recomp_constants.inc"
HEADER = ROOT / "cport" / "include" / "bn6f_constants.h"
INVENTORY = ROOT / "build" / "constants-inventory.tsv"
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "else", "case"}
CAST = re.compile(r"\(\s*(?:const\s+)?(?:u8|u16|u32|s8|s16|s32|int|unsigned|bool)\s*\)\s*$")
COMPARE = r"(?:==|!=|<=|>=|<|>|\|=|&=|\^=|\+=|-=|=)"
FIELD_OP = re.compile(r"(\w+|\))\s*(?:->|\.)\s*(\w+)\s*(" + COMPARE + r"|[&|^])$")
VAR_OP = re.compile(r"(?<![\w.>])(\w+)\s*(" + COMPARE + r")$")
CALL_OPEN = re.compile(r"(\w+)\s*$")
MECHANICAL = ("field", "arg", "ret")


# ── the context of one literal ─────────────────────────────────────────────────────────────────────────

def unmatched_paren(t: str, end: int) -> int | None:
    """Offset of the `(` that is still open at END (scanning back), or None."""
    depth = 0
    for i in range(end - 1, -1, -1):
        c = t[i]
        if c in ")]":
            depth += 1
        elif c in "([":
            if depth == 0:
                return i if c == "(" else None
            depth -= 1
        elif c in ";{}" and depth == 0:
            return None
    return None


def arg_position(t: str, open_at: int, end: int) -> int:
    depth = n = 0
    for c in t[open_at + 1:end]:
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "," and depth == 0:
            n += 1
    return n


OFFSET_FIELD = re.compile(r"\bo[A-Z]\w*?_\w+\b")
MEMORY = re.compile(r"^(?:LDS?|ST)(?:8|16|32)$")


def match_open(t: str, close: int) -> int | None:
    depth = 0
    for i in range(close, -1, -1):
        if t[i] == ")":
            depth += 1
        elif t[i] == "(":
            depth -= 1
            if depth == 0:
                return i
    return None


def family(name: str) -> str | None:
    """The bn6f struct family of a C struct name: BattleObject, T1BattleObject and friends are `BattleObject`."""
    import struct_pass
    m = struct_pass.model()
    st = m.struct(name)
    if not st:
        return None
    return min((x.name for x in m.structs.values() if x.macro == st.macro), key=lambda n: (len(n), n),
               default=st.name)      # a record (bn6f_records.h) has no bn6f struct: it is its own family


def owner(t: str, base: str, at: int, field: str) -> str:
    """`Family.Field` for a member access `base->field` / `base.field` at offset AT of the function text T: the
    declared type of the base variable, a `G(T, x)->` cast, a RAM global, else the one struct family that has a
    member of that name; `?.Field` when that is ambiguous."""
    import struct_pass
    m = struct_pass.model()
    fam = None
    if base == ")":
        q = match_open(t, at)
        nm = CALL_OPEN.search(t[:q].rstrip()) if q is not None else None
        if nm and nm[1] == "G":
            fam = family(t[q + 1:].split(",")[0].strip())
    elif base in m.globals:
        fam = family(m.globals[base])
    else:
        d = re.search(r"\b([A-Z]\w*)\s*\*\s*(?:const\s+)?" + re.escape(base) + r"\b", t)
        fam = family(d[1]) if d else None
    if fam and fam in m.records:
        return f"{fam}.{field}"
    if fam and any(family(s.name) == fam and field in s.members for s in m.structs.values()):
        return f"{fam}.{field}"
    fams = {family(s) for s in field_structs(field)}
    return f"{fams.pop()}.{field}" if len(fams) == 1 else f"?.{field}"


def classify(t: str, s: int, e: int, fn: str) -> str:
    """The context key of the literal t[s:e] in function FN (t: the blanked text of the function)."""
    left = t[:s].rstrip()
    left = re.sub(r"-$", "", left).rstrip()
    while CAST.search(left):
        left = CAST.sub("", left).rstrip()
    right = t[e:].lstrip()
    m = FIELD_OP.search(left)
    if m:
        return f"field:{owner(t, m[1], m.start(1), m[2])}"
    stmt = left[max(left.rfind(";"), left.rfind("{"), left.rfind("}")) + 1:]
    p = unmatched_paren(t, s)
    if p is not None and left.endswith(("(", ",")) and right[:1] in (",", ")"):
        nm = CALL_OPEN.search(t[:p].rstrip())
        if nm and nm[1] not in KEYWORDS:
            pos = arg_position(t, p, s)
            if MEMORY.match(nm[1]):          # ST8(p + oBattleObject_CurAction, 4): the field it names
                first = t[p + 1:s].split(",")[0]
                m = OFFSET_FIELD.search(first)
                return f"field:{owner_of_offset(m[0])}" if m and pos == 1 else "mem"
            return f"arg:{nm[1].removeprefix('call_')}#{pos}"
    m = re.search(r"(?:" + COMPARE + r"|[&|^])$", left)
    if m and left[:m.start()].rstrip().endswith(")"):        # LD8(p + oBattleObject_CurAction) == 4
        base = left[:m.start()].rstrip()
        q = match_open(base, len(base) - 1)
        nm = CALL_OPEN.search(base[:q].rstrip()) if q is not None else None
        if nm and MEMORY.match(nm[1]):
            mo = OFFSET_FIELD.search(base[q:])
            return f"field:{owner_of_offset(mo[0])}" if mo else "mem"
    if re.match(r"\s*return\b", stmt):
        return f"ret:{fn}"
    m = VAR_OP.search(left)
    if m and m[1] not in KEYWORDS:
        held = held_field(t[:s], m[1])
        return held or f"var:{fn}.{m[1]}"
    if left.endswith("["):
        return "idx"
    if left.endswith(("*", "/", "%")) or right[:1] in ("*", "/", "%"):
        return "scale"
    if left.endswith(("+", "-")):
        return "add"
    return "other"


def owner_of_offset(name: str) -> str:
    """oBattleObject_CurAction -> BattleObject.CurAction."""
    m = re.match(r"o([A-Z]\w*?)_(\w+)$", name)
    import struct_pass
    sm = struct_pass.model().offsets.get(name)
    return f"{family(sm[0]) or sm[0]}.{sm[1]}" if sm else (f"{m[1]}.{m[2]}" if m else name)


def held_field(before: str, var: str) -> str | None:
    """`field:S.F` when the local VAR was set from that field (`u8 action = obj->CurAction;`,
    `u32 a = LD8(p + oS_F);`) earlier in the function text BEFORE, and is not assigned anything else after."""
    sets = list(re.finditer(r"\b" + re.escape(var) + r"\s*=(?!=)\s*([^;]+);", before))
    if len(sets) != 1:
        return None
    rhs = sets[0][1].strip()
    rhs = re.sub(r"^\(\s*\w+\s*\)\s*", "", rhs)
    m = re.fullmatch(r"(\w+|\))\s*(?:->|\.)\s*(\w+)", rhs) if False else re.search(r"(\w+)\s*(?:->|\.)\s*(\w+)\s*$", rhs)
    if m and "(" not in rhs[m.end():]:
        return f"field:{owner(before, m[1], sets[0].start(1) + rhs.rfind(m[1]), m[2])}"
    m = re.match(r"LDS?(?:8|16|32)\((.*)\)$", rhs)
    mo = OFFSET_FIELD.search(m[1]) if m else None
    return f"field:{owner_of_offset(mo[0])}" if mo else None


def drop(key: str) -> bool:
    """Contexts that are not about a constant: guest registers, memory macros with no field, the register-form
    helper names."""
    return key == "mem" or bool(re.match(r"field:\??\.?r\d+$", key)) or key.startswith("var:") and ".r" in key


def field_structs(name: str) -> list[str]:
    import struct_pass
    return sorted(s.name for s in struct_pass.model().structs.values() if name in s.members)


# ── the C inventory ────────────────────────────────────────────────────────────────────────────────────

class Use:
    __slots__ = ("part", "fn", "line", "value", "literal", "key", "code", "start", "end")

    def __init__(self, **k):
        for a in self.__slots__:
            setattr(self, a, k.get(a))


def c_uses(only: set[str] | None = None) -> list[Use]:
    """Every magic literal (north_star.magic_numbers) of the typed functions north_star judges, in every part."""
    import north_star
    out: list[Use] = []
    for part, fns in north_star.typed_parts().items():
        if only is not None and part not in only:
            continue
        for fn in fns:
            for off, lit in north_star.magic_numbers(fn.text):
                end = off + len(lit)
                if drop(classify(fn.text, off, end, fn.name)):
                    continue
                a = fn.text.rfind("\n", 0, off) + 1
                b = fn.text.find("\n", off)
                out.append(Use(part=part, fn=fn.name, line=fn.line + fn.text.count("\n", 0, off),
                               value=int(re.sub(r"[uUlL]+$", "", lit), 0), literal=lit,
                               key=classify(fn.text, off, end, fn.name),
                               code=fn.text[a:b if b >= 0 else None].strip(), start=off, end=end))
    return out


# ── the assembly inventory ─────────────────────────────────────────────────────────────────────────────

IMM = re.compile(r"^\s*(?:movs?|mov\.w)\s+(r\d+),\s*#(-?(?:0x[0-9A-Fa-f]+|\d+))")
STORE = re.compile(r"^\s*(?:str|strb|strh)\s+(r\d+),\s*\[\s*r\d+\s*,\s*#?o([A-Z]\w*?)_(\w+)\s*\]")
LOAD = re.compile(r"^\s*(?:ldr|ldrb|ldrh|ldrsb|ldrsh)\s+(r\d+),\s*\[\s*r\d+\s*,\s*#?o([A-Z]\w*?)_(\w+)\s*\]")
CMP = re.compile(r"^\s*cmp\s+(r\d+),\s*#(-?(?:0x[0-9A-Fa-f]+|\d+))")
WRITES = re.compile(r"^\s*\w+\s+(r\d+)\b")
BLOCK_END = re.compile(r"^\s*(?:b\w*|bl|bx|blx|pop|\.pool)\s|^\s*(?:pop|bx)\b|^[\w.]+:|^\s*\.thumb_func")


class AsmUse:
    __slots__ = ("key", "value", "struct", "where", "how")

    def __init__(self, key, value, struct, where, how):
        self.key, self.value, self.struct, self.where, self.how = key, value, struct, where, how


def asm_uses() -> list[AsmUse]:
    """Numbers that the assembly stores into (`mov r0, #4; strb r0, [r5, #oBattleObject_CurAction]`) or compares
    with (`ldrb r0, [r5, #oX_F]; cmp r0, #4`) a named struct field, in straight-line code (a label or a branch
    ends the window; any other write to the register clears it)."""
    out: list[AsmUse] = []
    files = sorted(list((BN6F / "asm").glob("*.s")) + list((BN6F / "maps").rglob("*.s")))
    for f in files:
        imm: dict[str, int] = {}
        loaded: dict[str, tuple[str, str]] = {}
        rel = f.relative_to(BN6F)
        for n, line in enumerate(f.read_text(errors="replace").splitlines(), 1):
            code = line.split("//")[0].split("@")[0]
            if BLOCK_END.match(code):
                imm.clear()
                loaded.clear()
                continue
            m = IMM.match(code)
            if m:
                imm[m[1]] = int(m[2], 0)
                loaded.pop(m[1], None)
                continue
            m = STORE.match(code)
            if m and m[1] in imm:
                out.append(AsmUse(f"field:{owner_of_offset('o' + m[2] + '_' + m[3])}", imm[m[1]], m[2], f"bn6f/{rel}:{n}", "store"))
                continue
            m = CMP.match(code)
            if m and m[1] in loaded:
                st, fld = loaded[m[1]]
                out.append(AsmUse(f"field:{owner_of_offset('o' + st + '_' + fld)}", int(m[2], 0), st, f"bn6f/{rel}:{n}", "compare"))
                continue
            m = LOAD.match(code)
            if m:
                loaded[m[1]] = (m[2], m[3])
                imm.pop(m[1], None)
                continue
            m = WRITES.match(code)
            if m and not code.lstrip().startswith(("str", "cmp", "tst", "push")):
                imm.pop(m[1], None)
                loaded.pop(m[1], None)
    return out


# ── existing names ─────────────────────────────────────────────────────────────────────────────────────

def tokens(name: str) -> set[str]:
    """`CurAction`, `BATTLE_ACTION_FLINCH` -> lower-case word set."""
    parts = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", name).lower().split("_")
    return {p for p in parts if p and not p.isdigit()}


class Existing:
    """The names bn6f already has: every constant of the include files (struct_pass.model().defines: bn6f_equates.h
    and the other headers) with its value, and the struct_const lists of bn6f/include/structs (a named bit or value of
    one field)."""

    def __init__(self) -> None:
        import struct_pass
        self.defines = {n: v for n, v in struct_pass.model().defines.items() if re.match(r"^[A-Z][A-Z0-9_]*$", n)}
        self.by_value: dict[int, list[str]] = defaultdict(list)
        for n, v in self.defines.items():
            self.by_value[v].append(n)
        self.field_consts: dict[tuple[str, str], dict[int, list[str]]] = {}   # (struct file, field) -> value -> names
        for f in sorted((BN6F / "include" / "structs").glob("*.inc")):
            field = None
            for line in f.read_text(errors="replace").splitlines():
                m = re.match(r"\s*(?:flags\d+|enum\w*|u\d+|s\d+)\s+(\w+)\b", line)
                if m:
                    field = m[1]
                m = re.match(r"\s*struct_const\s+(\w+),\s*(0[xX][0-9A-Fa-f]+|\d+)", line)
                if m and field:
                    self.field_consts.setdefault((f.stem, field), {}).setdefault(int(m[2], 0), []).append(m[1])

    def candidates(self, key: str, value: int) -> list[str]:
        """Existing names for VALUE in the context KEY, conservatively: a struct_const of that field in a struct that
        has it (OBJECT_FLAG_ACTIVE for ObjectHeader.Flags), or a constant of that value whose name starts with the
        field's own words (CUR_STATE_DESTROY for CurState; TIMER_x for Timer). A name that only shares a word
        (GFX_ANIM_LOOP for CurAnim, a different struct's field) is not a candidate."""
        if not key.startswith("field:"):
            return []
        fam, _, field = key[6:].partition(".")
        if fam == "?":
            return []
        own = sorted({n for (st, f), d in self.field_consts.items() if f == field and family(st) == fam
                      for n in d.get(value, [])})
        if own:
            return own
        stem = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", field).upper() + "_"
        return sorted(n for n in self.by_value.get(value, []) if n.startswith(stem))


# ── groups ─────────────────────────────────────────────────────────────────────────────────────────────

def load_groups() -> list[dict]:
    import yaml
    return [yaml.safe_load(p.read_text()) | {"_file": p.name} for p in sorted(GROUPS.glob("*.yaml"))]


def c_context(key: str) -> str:
    """The context as the C writes it: a group file has bn6f's field name, the C member can have another (gen_structs.C_NAMES)."""
    import gen_structs
    struct, dot, name = key.removeprefix("field:").partition(".")
    return f"field:{struct}.{gen_structs.c_name(struct, name)}" if dot and key.startswith("field:") else key


def named_values() -> dict[str, dict[int, str]]:
    """context key -> value -> the new constant name, from symbols/constants/*.yaml."""
    out: dict[str, dict[int, str]] = defaultdict(dict)
    for g in load_groups():
        for c in g["constants"]:
            for key in map(c_context, g["contexts"]):
                out[key][int(c["value"])] = c["name"]
    return out


# ── inventory and map ──────────────────────────────────────────────────────────────────────────────────

_INV: tuple | None = None


def inventory(only: set[str] | None = None):
    global _INV
    if only is None and _INV is not None:
        return _INV
    _INV = _inventory(only) if only is None else None
    return _INV or _inventory(only)


def _inventory(only: set[str] | None = None):
    cu = c_uses(only)
    au = asm_uses()
    groups: dict[str, dict[int, dict]] = defaultdict(dict)
    for u in cu:
        d = groups[u.key].setdefault(u.value, {"c": 0, "asm": 0, "parts": set()})
        d["c"] += 1
        d["parts"].add(u.part)
    for a in au:
        if a.key in groups:                    # the assembly only adds to a context the C also uses
            groups[a.key].setdefault(a.value, {"c": 0, "asm": 0, "parts": set()})["asm"] += 1
    return cu, au, Existing(), named_values(), groups


def status_of(ex: Existing, new: dict, key: str, value: int) -> tuple[str, list[str]]:
    names = ex.candidates(key, value)
    if len(names) == 1:
        return "existing", names
    if len(names) > 1:
        return "ambiguous", names
    if value in new.get(key, {}):
        return "new", [new[key][value]]
    return "unnamed", []


def cmd_inventory(a) -> None:
    cu, au, ex, new, groups = inventory()
    INVENTORY.parent.mkdir(parents=True, exist_ok=True)
    kinds = Counter(u.key.split(":")[0] for u in cu)
    stat = Counter()
    with INVENTORY.open("w") as f:
        f.write("context\tvalue\tc_uses\tasm_uses\tparts\tstatus\tnames\n")
        for key in sorted(groups, key=lambda k: -sum(v["c"] + v["asm"] for v in groups[k].values())):
            for value, v in sorted(groups[key].items()):
                st, names = status_of(ex, new, key, value)
                if key.split(":")[0] in MECHANICAL:
                    stat[st] += v["c"]
                f.write(f"{key}\t{value:#x}\t{v['c']}\t{v['asm']}\t{len(v['parts'])}\t{st}\t{','.join(names)}\n")
    mech = [k for k in groups if k.split(":")[0] in MECHANICAL]
    print(f"{len(cu)} magic literals in {len({u.part for u in cu})} typed parts; {len(groups)} context groups "
          f"({', '.join(f'{k} {n}' for k, n in kinds.most_common())})")
    print(f"asm: {len(au)} numbers stored into / compared with a named struct field; "
          f"{sum(1 for x in au if x.key in groups)} in a context the C also uses")
    print(f"nameable contexts (field, arg, ret): {len(mech)} groups, {sum(stat.values())} literals: "
          + ", ".join(f"{k} {n}" for k, n in stat.most_common()))
    print(f"-> {INVENTORY.relative_to(ROOT)}")


def cmd_top(a) -> None:
    cu, au, ex, new, groups = inventory()
    rows = sorted(((sum(v["c"] for v in g.values()), sum(v["asm"] for v in g.values()), k, len(g))
                   for k, g in groups.items() if k.split(":")[0] in MECHANICAL), reverse=True)
    for c, asm, k, nv in rows[:a.n]:
        st = Counter(status_of(ex, new, k, v)[0] for v in groups[k])
        print(f"{c:5d} C {asm:5d} asm  {nv:3d} values  {k:<48} " + " ".join(f"{s} {n}" for s, n in st.items()))


def cmd_map(a) -> None:
    cu, au, ex, new, groups = inventory()
    tot = Counter()
    for key, g in groups.items():
        if key.split(":")[0] in MECHANICAL:
            for v, d in g.items():
                tot[status_of(ex, new, key, v)[0]] += d["c"]
    print("literals in field/arg/ret contexts by status:", dict(tot))
    for key, g in sorted(groups.items(), key=lambda kv: -sum(d["c"] for d in kv[1].values())):
        hits = [(v, status_of(ex, new, key, v)) for v in sorted(g)]
        if key.startswith("field:") and any(s[0] != "unnamed" for _, s in hits):
            print(key, " ".join(f"{v:#x}={'/'.join(s[1])}" for v, s in hits if s[0] != "unnamed"))


def cmd_show(a) -> None:
    cu, au, ex, new, groups = inventory()
    for u in cu:
        if u.key == a.key:
            print(f"C   {u.value:#x}  {u.fn} ({u.part}:{u.line})  {u.code[:100]}")
    for x in au:
        if x.key == a.key:
            print(f"asm {x.value:#x}  {x.where} {x.how} o{x.struct}")


# ── proposing names (Claude Haiku), checked mechanically ──────────────────────────────────────────────

_ASM_LINES: dict[str, list[str]] = {}


def asm_function(where: str) -> str:
    """The global label that starts the function of an asm use `bn6f/asm/object.s:5785`."""
    path, _, n = where.rpartition(":")
    lines = _ASM_LINES.setdefault(path, (ROOT / path).read_text(errors="replace").splitlines())
    for i in range(int(n) - 1, -1, -1):
        m = re.match(r"([A-Za-z_]\w*)::", lines[i])
        if m:
            return m[1]
    return "?"


def used_identifiers() -> set[str]:
    """Every identifier that cport/src, cport/include and the bn6f ELF already use: a new constant must not be one."""
    import subprocess
    ids: set[str] = set()
    for d in ("cport/src", "cport/include"):
        for f in (ROOT / d).rglob("*"):
            if f.suffix in (".c", ".h"):
                ids.update(re.findall(r"[A-Za-z_]\w*", f.read_text(errors="replace")))
    nm = subprocess.run(["arm-none-eabi-nm", str(BN6F / "bn6f.elf")], capture_output=True, text=True, timeout=120).stdout
    ids.update(l.split()[-1] for l in nm.splitlines() if l.split())
    return ids


SYSTEM = """You name magic numbers of a decompiled Game Boy Advance game (Mega Man Battle Network 6). You are given a
context (a struct field, a call argument or a return value), and for every value that is used there: the C functions
and the assembly functions that use it, with the code. Propose one constant name per value. Rules: the name is the
group prefix plus an UPPER_SNAKE suffix that says what the value means in the game or what it makes the code do,
read from the uses (what the functions around it are named, what they do next). A value used by functions of different
object types often has no single game meaning (an index into each object's own table of handlers): then name
it by the role it has in the mechanism that the uses share (a wait, a first or next step, an end), say in
"meaning" that the game meaning differs by object, and still cite the functions. Never name a value by its digits
alone (STATE_4 is not a name), and never invent a meaning no use shows. A value with one or two uses that you
cannot read: leave it out of the reply. No em-dashes. Reply with JSON only, no prose around it:
{"group": "CamelCaseGroupName", "prefix": "UPPER_PREFIX_", "constants": [{"value": 4, "suffix": "FLINCH",
 "meaning": "one plain sentence", "cited_functions": ["names of functions from the uses that show it"]}]}"""


def gather(key: str, only_unnamed: bool = True) -> dict:
    cu, au, ex, new, groups = inventory()
    g = groups.get(key, {})
    values: dict[int, dict] = {}
    for v, d in sorted(g.items()):
        if only_unnamed and status_of(ex, new, key, v)[0] != "unnamed":
            continue
        values[v] = {"c": [], "asm": [], "n_c": d["c"], "n_asm": d["asm"]}
    for u in cu:
        if u.key == key and u.value in values and len(values[u.value]["c"]) < 5:
            values[u.value]["c"].append({"function": u.fn, "part": u.part, "code": u.code[:110]})
    seen: Counter = Counter()
    for a in au:
        if a.key == key and a.value in values and len(values[a.value]["asm"]) < 6:
            fn = asm_function(a.where)
            if seen[(a.value, fn)] == 0:
                values[a.value]["asm"].append({"function": fn, "where": a.where, "how": a.how})
            seen[(a.value, fn)] += 1
    return values


def check_proposal(key: str, values: dict, reply: dict, taken: set[str]) -> tuple[dict | None, list[str]]:
    """The group of a reply, or None, and why anything was refused."""
    why: list[str] = []
    prefix = str(reply.get("prefix") or "")
    if not re.fullmatch(r"[A-Z][A-Z0-9]*(?:_[A-Z0-9]+)*_", prefix):
        return None, [f"prefix {prefix!r} is not UPPER_SNAKE_"]
    out, names = [], set()
    for c in reply.get("constants") or []:
        try:
            v = int(c["value"])
        except (KeyError, TypeError, ValueError):
            why.append(f"value {c.get('value')!r} is not a number")
            continue
        suffix = str(c.get("suffix") or "")
        name = prefix + suffix
        if v not in values:
            why.append(f"{name}: value {v} is not used in this context")
        elif not re.fullmatch(r"[A-Z][A-Z0-9_]*", suffix) or suffix.endswith("_") or "__" in suffix:
            why.append(f"{name}: not an UPPER_SNAKE suffix")
        elif re.fullmatch(r"(?:0X)?[0-9A-F_]+", suffix) or suffix in (f"{v}", f"{v:X}", f"STATE_{v}"):
            why.append(f"{name}: the name is only the digits")
        elif name in taken or name in names:
            why.append(f"{name}: identifier already in use")
        else:
            users = {x["function"] for x in values[v]["c"] + values[v]["asm"]
                     if x["function"] != "?" and not re.match(r"(?:sub|loc|nullsub|thumb|byte|word|off)_", x["function"])}
            cited = [f for f in c.get("cited_functions") or [] if f in users]
            if not cited:
                why.append(f"{name}: no cited function uses {v} in this context")
                continue
            names.add(name)
            out.append({"name": name, "value": v, "status": "hypothesis",
                        "summary": " ".join(str(c.get("meaning") or "").replace("\u2014", ", ").replace("\u2013", "-").split()),
                        "uses": cited})
    if not out:
        return None, why or ["no constants in the reply"]
    return {"group": re.sub(r"\W", "", str(reply.get("group") or "Group")), "prefix": prefix,
            "contexts": [key], "constants": sorted(out, key=lambda c: c["value"])}, why


def cmd_propose(a) -> None:
    import json
    import name_data
    import yaml
    taken = used_identifiers()
    for key in a.keys:
        values = gather(key)
        if not values:
            print(f"{key}: no unnamed values")
            continue
        f = GROUPS / (re.sub(r"[^A-Za-z0-9]+", "_", key.removeprefix("field:")).strip("_") + ".yaml")
        old = yaml.safe_load(f.read_text()) if f.exists() else None
        prompt = f"Context: {key}\n" + (f"Names already exist for other values of this context; use the prefix {old['prefix']}\n" if old else "") + json.dumps(
            {f"{v:#x}": {"uses": d["n_c"] + d["n_asm"], "c_examples": d["c"], "asm_examples": d["asm"]}
             for v, d in list(values.items())[:a.max_values]}, indent=1)
        text, usage = name_data.ask(a.model, prompt, SYSTEM)
        a0, b0 = text.find("{"), text.rfind("}")
        try:
            reply = json.loads(text[a0:b0 + 1])
        except json.JSONDecodeError:
            print(f"{key}: the reply is not JSON")
            continue
        if old:
            reply["prefix"] = old["prefix"]
        group, why = check_proposal(key, values, reply, taken)
        for w in why:
            print(f"  refused {w}")
        if group:
            group["model"] = a.model
            group["proposed"] = __import__("datetime").date.today().isoformat()
            GROUPS.mkdir(parents=True, exist_ok=True)
            if old:   # a later round adds values to the group; the names already there stay as they are
                have = {c["value"] for c in old["constants"]}
                group["constants"] = sorted(old["constants"] + [c for c in group["constants"] if c["value"] not in have],
                                            key=lambda c: c["value"])
                group = {**old, "constants": group["constants"]}
            f.write_text(yaml.safe_dump(group, sort_keys=False, width=110))
            print(f"{key}: {len(group['constants'])} of {len(values)} unnamed values named -> {f.relative_to(ROOT)}")


# ── generate: bn6f constants, the C header, symbols/db entries ────────────────────────────────────────

def evidence_command(key: str, value: int) -> str | None:
    """A command that counts, in the assembly, the `mov rN, #VALUE` lines directly before a line that names the field."""
    if not key.startswith("field:") or key.startswith("field:?"):
        return None
    st, _, field = key[6:].partition(".")
    return (f"grep -rn --include='*.s' -B1 -E 'o(T[0-9])?{st}_{field}\\b' bn6f/asm bn6f/maps | "
            f"grep -cE '[0-9]-[[:space:]]*movs?[[:space:]]+r[0-7],[[:space:]]*#({value}|{value:#x})$'")


def entry_for(g: dict, c: dict) -> dict:
    import subprocess
    key = g["contexts"][0]
    date = g.get("proposed") or __import__("datetime").date.today().isoformat()
    cmd = evidence_command(key, c["value"])
    ev = []
    if cmd:
        out = subprocess.run(["bash", "-c", cmd], cwd=ROOT, capture_output=True, text=True, timeout=120).stdout.strip()
        ev.append({"method": "assembly-reading", "date": date,
                   "detail": f"The assembly loads {c['value']:#x} into a register right before it touches {key.removeprefix('field:')}, "
                             f"so this value is stored into the field (or compared with it) as a literal.",
                   "reproduce": cmd, "result": f"{out} lines"})
    ev.append({"method": "caller-analysis", "date": date,
               "detail": f"Functions that use {c['value']:#x} for {key}: {', '.join(c['uses'])}. {c['summary']}".strip()})
    return {"name": c["name"], "address": f"{c['value']:#x}", "kind": "constant", "status": c["status"],
            "summary": f"{c['summary'] or c['name']} (the value {c['value']:#x} of {key}).".replace("..", "."),
            "evidence": ev, "related": [],
            "sources": [f"tools/constants.py propose ({g.get('model', 'claude haiku')}, {date}); nothing run, so a hypothesis"],
            "changes": [{"date": date, "what": f"new constant {c['name']} = {c['value']:#x} in bn6f/constants/enums/recomp_constants.inc "
                                              f"and cport/include/bn6f_constants.h", "where": "bn6f recomp-fixes",
                         "tool": "tools/constants.py generate"}],
            "open_questions": []}


def render_inc(groups: list[dict]) -> str:
    out = ["// Generated by tools/constants.py generate from symbols/constants/*.yaml. Constants only: no code or data.\n"]
    for g in groups:
        out.append(f"\n// {g['group']}: {', '.join(g['contexts'])}")
        out += [f"\t.equiv {c['name']}, {c['value']:#x}" for c in g["constants"]]
    return "\n".join(out) + "\n"


def render_header(groups: list[dict]) -> str:
    out = ["/* Generated by tools/constants.py generate from symbols/constants/*.yaml (names proposed from the uses of each\n"
           " * value; each has a symbols/db entry). Do not edit. */\n#pragma once\n"]
    for g in groups:
        out.append(f"\n/* {g['group']}: {', '.join(map(c_context, g['contexts']))} */")
        for c in g["constants"]:
            out.append(f"#ifndef {c['name']}\n#define {c['name']} {c['value']:#x}u\t/* {c['summary'][:80]} */\n#endif")
    return "\n".join(out) + "\n"


def cmd_generate(a) -> None:
    import yaml
    groups = load_groups()
    names = [c["name"] for g in groups for c in g["constants"]]
    dup = sorted({n for n in names if names.count(n) > 1})
    if dup:
        sys.exit(f"duplicate constant names: {dup}")
    files = {INC: render_inc(groups), HEADER: render_header(groups)}
    for g in groups:
        for c in g["constants"]:
            files[ROOT / "symbols" / "db" / f"{c['name']}.yaml"] = yaml.safe_dump(entry_for(g, c), sort_keys=False, width=110)
    stale = [f for f, t in files.items() if not f.exists() or f.read_text() != t]
    if a.check:
        for f in stale:
            print("out of date:", f.relative_to(ROOT))
        sys.exit(1 if stale else 0)
    for f in stale:
        f.write_text(files[f])
    enums = BN6F / "constants" / "enums" / "enums.inc"
    line = '\t.include "constants/enums/recomp_constants.inc"\n'
    if groups and line not in enums.read_text():
        enums.write_text(enums.read_text() + line)
    print(f"{len(names)} constants in {len(groups)} groups; wrote {len(stale)} files")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("inventory")
    sub.add_parser("map")
    t = sub.add_parser("top")
    t.add_argument("n", nargs="?", type=int, default=30)
    s = sub.add_parser("show")
    s.add_argument("key")
    pr = sub.add_parser("propose")
    pr.add_argument("keys", nargs="+")
    pr.add_argument("--model", default="haiku")
    pr.add_argument("--max-values", type=int, default=60)
    g = sub.add_parser("generate")
    g.add_argument("--check", action="store_true", help="exit 1 when a generated file is out of date")
    a = ap.parse_args()
    {"inventory": cmd_inventory, "map": cmd_map, "top": cmd_top, "show": cmd_show, "propose": cmd_propose,
     "generate": cmd_generate}[a.cmd](a)


if __name__ == "__main__":
    main()
