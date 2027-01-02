#!/usr/bin/env python3
"""Shared constants: find and remove part-local names for values that already have (or need) one shared name.

  tools/dedup_constants.py count [--all] [--list]   duplicates per field (the goal-2026-12-15 item 6b count)
  tools/dedup_constants.py apply [--dry]            replace the duplicates of single-meaning fields with the
                                                    shared name and drop the local definition

An idiomatic rewrite names its numbers (tools/north_star.py, magic numbers) in an anonymous enum or a #define of
its own part. Rewrites made one part at a time gave one value of one field several names
(aiAttack_initTenDamageVars_80122F2 ATTACK_BASE_DAMAGE, sub_801230C AI_ATTACK_DAMAGE, ai_setupAttackVars
AI_SETUP_BASE_DAMAGE: AIAttackVars.Damage = 10 in all three).

A local constant's context is the field it is stored into or compared with (tools/constants.py classify(), run on
each use with the name put back as its number). A duplicate is
  shared  a local name for (field, value) that cport/include/bn6f_constants.h names otherwise
          (symbols/constants/*.yaml, tools/constants.py generate);
  multi   (field, value) with no shared name that two or more parts name differently.
Only SINGLE_MEANING fields count: there a value means the same everywhere. Most BattleObject fields (CurAction,
CurAnim, CurPhase, Timer, Param1 ...) are per-object state: CurAnim = 4 is LIFT_OFF_ANIM in
battle_objLiftOffPhase and ANIM_IDLE in aiAttackStepChooseMovePanel_80FEE44, so a shared name there would be
wrong for most of its users (user decision 2026-12-15: scope by meaning). Their local names stay.

`apply` writes the new groups of NEW_GROUPS (multi duplicates) to symbols/constants, runs tools/constants.py
generate, then rewrites the parts. A local name used outside its own part, or used for anything but that field,
stays (listed). The values do not change, so the machine code does not either.
"""
from __future__ import annotations

import argparse
import collections
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402

# field -> why a value of it means the same thing in every function that stores or compares it
SINGLE_MEANING = {
    "BattleState.SubPhaseInitFlag": "the one battle state machine (eBattleState); its phase steps are global",
    "GameState.MapGroup": "a map group number names one area of the game",
    "AIState.ScriptId": "an AI script id selects one entry of the shared AI script table",
    "BattleObject.Flags": "bit flags of every battle object; a bit means the same for all objects",
    "ObjectHeader.Flags": "bit flags of the object header; a bit means the same for all objects",
    "AIAttackVars.ExtraDamage": "damage values the shared AI attack setup functions write",
    "AIAttackVars.Damage": "damage values the shared AI attack setup functions write",
    "AIAttackVars.AttackBoost2": "the starting value the shared AI attack setup functions write",
    "AIAttackVars.TimerOrCycles": "the starting value the shared AI attack setup functions write",
    "AIAttackVars.ChipUseDelay": "chip use delays the shared AI attack setup functions write",
}

# (field, value) -> (name, meaning): shared names for values that two or more parts named differently.
# The name is the clearest of the local names already in the tree; the meaning comes from those parts' code.
NEW_GROUPS: dict[str, dict] = {
    "AIAttackVars.Damage": {"group": "AIAttackVarsDamage", "prefix": "AI_ATTACK_DAMAGE_", "values": {
        0xA: ("AI_ATTACK_DAMAGE_BASE", "The 10 damage the small AI attack setups write (aiAttack_initTenDamageVars_80122F2, "
                                       "ai_setupAttackVars, sub_801230C)."),
        0x32: ("AI_ATTACK_DAMAGE_DEFAULT", "The 50 damage the default AI attack resets write (aiAttack_resetAttackVarsDefault_80121BC, "
                                           "battle_aiAttackVarsInitDefaults_8012586)."),
        0x64: ("AI_ATTACK_DAMAGE_TIER8", "The 100 damage the tier-8 AI attack resets write (aiAttack_resetVarsToTier8Defaults_8011EAC, "
                                         "battle_resetAIAttackVars, sub_8011F10)."),
    }},
    "AIAttackVars.AttackBoost2": {"group": "AIAttackVarsAttackBoost2", "prefix": "AI_ATTACK_BOOST2_", "values": {
        0x6: ("AI_ATTACK_BOOST2_DEFAULT", "The second attack boost the small AI attack setups start with (6)."),
    }},
    "AIAttackVars.TimerOrCycles": {"group": "AIAttackVarsTimerOrCycles", "prefix": "AI_ATTACK_TIMER_", "values": {
        0x6: ("AI_ATTACK_TIMER_DEFAULT", "The timer or cycle count the small AI attack setups start with (6)."),
        0x10: ("AI_ATTACK_TIMER_RESET", "The 16-frame timer battle_resetAIAttackVars starts a fresh attack with; "
               "ai_attackVarsTimerTick16 reloads the same 16-frame period when its countdown ends."),
    }},
    "AIAttackVars.ChipUseDelay": {"group": "AIAttackVarsChipUseDelay", "prefix": "AI_CHIP_USE_DELAY_", "values": {
        0x14: ("AI_CHIP_USE_DELAY_SHORT", "The 20-frame chip use delay of the tier-8 and beast power alliance setups."),
        0x28: ("AI_CHIP_USE_DELAY_NORMAL", "The 40-frame chip use delay the default, tier-3 and first AI attack setups write."),
    }},
}

LIT = r"(0[xX][0-9A-Fa-f]+|\d+)[uU]?"
DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Z][A-Z0-9_]*)[ \t]+\(?[ \t]*" + LIT + r"[ \t]*\)?[ \t]*$", re.M)
ENUM = re.compile(r"\benum\s*\{([^{}]*)\}\s*;")
MEMBER = re.compile(r"\b([A-Z][A-Z0-9_]*)\s*=\s*" + LIT + r"\s*(?:,|(?=\s*$))")


def blank(text: str) -> str:
    """TEXT with comments and strings as spaces (same length, newlines kept)."""
    def sp(m: re.Match) -> str:
        return re.sub(r"[^\n]", " ", m[0])
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', sp, text, flags=re.S)


class Local:
    __slots__ = ("part", "file", "name", "value", "keys", "span", "kind", "outside")

    def __init__(self, **k):
        for a in self.__slots__:
            setattr(self, a, k.get(a))

    @property
    def key(self) -> str | None:
        return next(iter(self.keys)) if len(self.keys) == 1 else None


def locals_of(part: str, file: str, text: str, file_text: str) -> list[Local]:
    import constants
    b = blank(text)
    defs: list[tuple[str, int, tuple[int, int], str]] = []
    for m in DEFINE.finditer(b):
        defs.append((m[1], int(m[2], 0), (m.start(), m.end()), "define"))
    for e in ENUM.finditer(b):
        for m in MEMBER.finditer(e[1]):
            s = e.start(1) + m.start()
            defs.append((m[1], int(m[2], 0), (s, e.start(1) + m.end()), "enum"))
    out = []
    fb = blank(file_text)
    for name, value, span, kind in defs:
        keys = set()
        for u in re.finditer(rf"\b{name}\b", b):
            if span[0] <= u.start() < span[1]:
                continue
            lit = str(value)
            t = b[:u.start()] + lit + b[u.end():]
            keys.add(constants.classify(t, u.start(), u.start() + len(lit), part))
        outside = len(re.findall(rf"\b{name}\b", fb)) - len(re.findall(rf"\b{name}\b", b))
        out.append(Local(part=part, file=file, name=name, value=value, keys=keys, span=span, kind=kind,
                         outside=outside))
    return out


# recomp groups that named bits bn6f already names: BattleObject.Flags is ObjectHeader.Flags (BattleObject.inc
# expands object_header_struct), whose bits are bn6f's OBJECT_FLAG_* struct_consts; bit 0x02 is OBJECT_FLAG_VISIBLE,
# not a "wait" flag, and 3 and 0x14 are two bits each. Their uses become bn6f's names (`apply` removes the groups).
RETIRED_GROUPS = ("BattleObject_Flags.yaml", "ObjectHeader_Flags.yaml")


class Names:
    """The shared spelling of (Family.Field, value): bn6f's own name (a struct_const of the field, also through a
    struct that includes another, or an equate starting with the field's words: tools/constants.py Existing), a sum
    of bn6f's bit names for a bit-flag field, else the recomp group name (symbols/constants)."""

    def __init__(self) -> None:
        import constants
        self.ex = constants.Existing()
        self.groups = {(constants.c_context(g["contexts"][0]).removeprefix("field:"), c["value"]): c["name"]
                       for g in constants.load_groups() if g["_file"] not in RETIRED_GROUPS
                       for c in g["constants"] if g["contexts"][0].startswith("field:")}
        self.retired = {c["name"]: (constants.c_context(g["contexts"][0]).removeprefix("field:"), c["value"])
                        for g in constants.load_groups() if g["_file"] in RETIRED_GROUPS for c in g["constants"]}
        # family -> the families whose struct macro its .inc expands (BattleObject -> ObjectHeader)
        structs = ROOT / "bn6f" / "include" / "structs"
        macro_of = {}
        for f in structs.glob("*.inc"):
            for m in re.finditer(r"^\s*\.macro\s+(\w+)", f.read_text(errors="replace"), re.M):
                macro_of[m[1]] = f.stem
        self.includes: dict[str, set[str]] = collections.defaultdict(set)
        for f in structs.glob("*.inc"):
            text = f.read_text(errors="replace")
            for m in re.finditer(r"^\s*(\w+_struct)\b(?!\s*,)", text, re.M):
                if macro_of.get(m[1]) not in (None, f.stem):
                    self.includes[constants.family(f.stem) or f.stem].add(constants.family(macro_of[m[1]]) or macro_of[m[1]])

    def own(self, field: str, value: int) -> list[str]:
        fam, _, name = field.partition(".")
        out = set(self.ex.candidates(f"field:{field}", value))
        for inc in self.includes.get(fam, ()):
            out |= set(self.ex.candidates(f"field:{inc}.{name}", value))
        return sorted(out)

    def bits(self, field: str) -> dict[int, str]:
        """bit value -> name, when every named value of the field is one bit and each has one name."""
        fam, _, name = field.partition(".")
        import constants
        vals: dict[int, set[str]] = collections.defaultdict(set)
        for (st, f), d in self.ex.field_consts.items():
            if f == name and (constants.family(st) == fam or constants.family(st) in self.includes.get(fam, ())):
                for v, ns in d.items():
                    vals[v] |= set(ns)
        if not vals or any(v & (v - 1) or len(ns) != 1 for v, ns in vals.items()):
            return {}
        return {v: next(iter(ns)) for v, ns in vals.items()}

    def __call__(self, field: str, value: int) -> str | None:
        own = self.own(field, value)
        if len(own) == 1:
            return own[0]
        bits = self.bits(field)
        if bits and value and all(1 << i in bits for i in range(value.bit_length()) if value >> i & 1):
            parts = [bits[1 << i] for i in range(value.bit_length()) if value >> i & 1]
            return parts[0] if len(parts) == 1 else "(" + " | ".join(parts) + ")"
        return self.groups.get((field, value))


def shared_names() -> "Names":
    return Names()


def survey():
    import claude_convert
    claude_convert.index_sources()
    files: dict[str, str] = {}
    out: list[Local] = []
    for part, (file, p) in claude_convert.typed_file_parts().items():
        if file not in files:
            files[file] = cformat.read(claude_convert.GAME / file)
        out += locals_of(part, file, p.text, files[file])
    return out


def classify_all(ls: list[Local], shared: "Names"):
    """(shared duplicates, multi duplicates, per-object duplicates) among the locals LS."""
    on_field = [l for l in ls if l.key and l.key.startswith("field:") and not l.key.startswith("field:?")]
    names = collections.defaultdict(set)
    for l in on_field:
        names[(l.key[6:], l.value)].add(l.name)
    dup_shared, dup_multi, per_object = [], [], []
    for l in on_field:
        fv = (l.key[6:], l.value)
        target = shared(*fv)
        if target == l.name:
            continue
        if target or len(names[fv]) > 1:
            single = fv[0] in SINGLE_MEANING
            (dup_shared if single and target else dup_multi if single else per_object).append(l)
    return dup_shared, dup_multi, per_object


def cmd_count(a) -> None:
    ls = survey()
    shared = shared_names()
    ds, dm, po = classify_all(ls, shared)
    print(f"{len(ls)} local constants in typed parts; {sum(1 for l in ls if l.key and l.key.startswith('field:'))} name a field value")
    print(f"single-meaning fields: {len(ds)} duplicate a shared name, {len(dm)} name a value other parts name differently "
          f"(no shared name yet); per-object fields (kept): {len(po)}")
    rows = collections.Counter((l.key[6:], "shared" if l in ds else "multi") for l in ds + dm)
    for (f, kind), n in sorted(rows.items()):
        print(f"  {f:32s} {kind:6s} {n}")
    if a.all:
        po_rows = collections.Counter(l.key[6:] for l in po)
        print("per-object fields (not counted): " + ", ".join(f"{f} {n}" for f, n in po_rows.most_common()))
    if a.list:
        for l in sorted(ds + dm, key=lambda l: (l.key, l.value, l.part)):
            print(f"  {l.key[6:]}={l.value:#x} {l.name} in {l.part} ({l.file})"
                  f"{' -> ' + shared(l.key[6:], l.value) if shared(l.key[6:], l.value) else ''}"
                  f"{'; used outside its part' if l.outside else ''}")


def write_groups() -> list[Path]:
    """symbols/constants files for NEW_GROUPS; returns the files written."""
    import constants
    import datetime
    import yaml
    ls = [l for l in survey() if l.key and l.key[6:] in NEW_GROUPS]
    uses = collections.defaultdict(set)
    for l in ls:
        uses[(l.key[6:], l.value)].add(l.part)
    written = []
    for field, g in NEW_GROUPS.items():
        f = constants.GROUPS / (field.replace(".", "_") + ".yaml")
        old = yaml.safe_load(f.read_text()) if f.exists() else {"group": g["group"], "prefix": g["prefix"],
                                                                     "contexts": [f"field:{field}"], "constants": []}
        have = {c["value"] for c in old["constants"]}
        for value, (name, meaning) in sorted(g["values"].items()):
            if value in have:
                continue
            old["constants"].append({"name": name, "value": value, "status": "hypothesis", "summary": meaning,
                                     "uses": sorted(uses[(field, value)])})
        old["constants"].sort(key=lambda c: c["value"])
        old.setdefault("proposed", datetime.date.today().isoformat())
        old.setdefault("model", "claude opus (orchestrator), from the local names of tools/dedup_constants.py")
        f.write_text(yaml.safe_dump(old, sort_keys=False, width=110))
        written.append(f)
    return written


def retire() -> None:
    """Remove the RETIRED_GROUPS: their uses in cport/src/game become bn6f's names, their files and symbols/db
    entries go (tools/constants.py generate then drops them from the header and from bn6f)."""
    import constants
    names = Names()
    for name, (field, value) in names.retired.items():
        target = names(field, value)
        if not target or target == name:
            sys.exit(f"{name}: no bn6f name for {field} = {value:#x}")
        for f in sorted(constants.ROOT.joinpath("cport/src/game").rglob("*.c")):
            text = cformat.read(f)
            new = re.sub(rf"\b{name}\b", target, text)
            if new != text:
                cformat.write(f, new)
                print(f"retired {name} -> {target} in {f.name}")
        (ROOT / "symbols" / "db" / f"{name}.yaml").unlink(missing_ok=True)
    for g in RETIRED_GROUPS:
        (constants.GROUPS / g).unlink(missing_ok=True)


def cmd_apply(a) -> None:
    import claude_convert
    if not a.dry:
        retire()
        write_groups()
        subprocess.run([sys.executable, str(ROOT / "tools/constants.py"), "generate"], check=True, timeout=1800)
    ls = survey()
    shared = shared_names()
    ds, dm, _ = classify_all(ls, shared)
    todo = collections.defaultdict(list)
    kept = []
    for l in ds + dm:
        target = shared(l.key[6:], l.value)
        if not target:
            kept.append((l, "no shared name"))
        elif l.outside:
            kept.append((l, "used outside its part"))
        else:
            todo[(l.file, l.part)].append((l, target))
    parts = claude_convert.typed_file_parts()
    by_file = collections.defaultdict(list)
    for (file, part), items in todo.items():
        by_file[file].append((part, items))
    changed = 0
    for file, plist in sorted(by_file.items()):
        path = claude_convert.GAME / file
        text = cformat.read(path)
        for part, items in plist:
            old = parts[part][1].text
            new = rewrite(old, items)
            if new != old and text.count(old) == 1:
                text = text.replace(old, new)
                changed += len(items)
            else:
                kept += [(l, "part text not found once") for l, _ in items]
        if not a.dry:
            cformat.write(path, text)
    print(f"replaced {changed} local names with shared ones in {len(by_file)} files{' (dry)' if a.dry else ''}; "
          f"kept {len(kept)}")
    for l, why in kept:
        print(f"  kept {l.name} ({l.key[6:]}={l.value:#x}) in {l.part}: {why}")


def rewrite(text: str, items: list[tuple[Local, str]]) -> str:
    """TEXT with each local of ITEMS renamed to its shared name and its definition removed (an enum left empty goes
    too, with its comment on the line above when that comment is about the enum alone)."""
    b = blank(text)
    for l, name in sorted(items, key=lambda x: -x[0].span[0]):
        s, e = l.span
        if l.kind == "define":                       # the whole line, its comment included
            ls = text.rfind("\n", 0, s) + 1
            le = text.find("\n", e)
            le = len(text) if le < 0 else le + 1
            text = text[:ls] + text[le:]
        else:
            ls = text.rfind("\n", 0, s) + 1
            le = text.find("\n", e)
            le = len(text) if le < 0 else le
            line_code = b[ls:le]
            if line_code.strip() == b[s:e].strip():      # the member is alone on its line: drop the line
                text = text[:ls] + text[le + 1:]
            else:
                text = text[:s] + text[e:]
        b = blank(text)
    for l, name in items:
        text = re.sub(rf"\b{l.name}\b", name, text)
    # an enum with no members left, and a comment line right above it that is not a function's comment
    text = re.sub(r"(?:^/\*[^\n]*\*/\n)?^enum\s*\{\s*(?:/\*.*?\*/\s*)*\}\s*;\n\n?", "", text, flags=re.M | re.S)
    return text


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("count")
    c.add_argument("--all", action="store_true")
    c.add_argument("--list", action="store_true")
    p = sub.add_parser("apply")
    p.add_argument("--dry", action="store_true")
    a = ap.parse_args()
    {"count": cmd_count, "apply": cmd_apply}[a.cmd](a)


if __name__ == "__main__":
    main()
