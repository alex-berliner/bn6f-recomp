#!/usr/bin/env python3
"""Typed C structs for the game's memory, generated from bn6f/include/structs/*.inc.

    python3 tools/abi/gen_structs.py [--bn6f bn6f] [--out cport/include/bn6f_structs.h] [--ld cport/bn6f_globals.ld] [--json]

Each `.inc` defines a struct as an assembler macro (`u8 Name`, `ptr Name`,
`union`/`nextu`/`endu`, `struct_org`, `.space`, nested `*_struct` macros) and
instantiates its field offsets with `def_struct_offsets MACRO, oPrefix`. This
script expands those macros the way the assembler does (a location counter per
instantiation), then checks every field offset against the assembler's own
result: the absolute `oPrefix_Field` symbols in bn6f/bn6f.elf. A struct whose
layout disagrees anywhere is left out and reported, never guessed.

The header (doc: docs/C_CALLING_CONVENTION.md §3.5) has:
  - one `typedef struct` per instantiation prefix (`oToolkit` -> `Toolkit`),
    with explicit `pad_XX` gaps, C unions for `union`/`nextu`/`endu`, nested
    struct members (`ObjectSprite SpriteData`) and bn6f's field names;
  - `_Static_assert(offsetof(...))` on every field and on `sizeof` where the
    struct has a `Size` marker, so a wrong layout cannot compile;
  - guest pointers (`ptr`) as `u32`: the host difftest build is 64-bit;
  - fields the assembler placed off their natural alignment get an
    `aligned(1|2)` type (byte access) so the C layout still matches;
  - `G(T, addr)`: a guest address as a `T *` (plain, non-volatile access);
  - named globals for the RAM instances in bn6f/ewram.s and iwram.s
    (`eToolkit`, alias `toolkit`, `eMapTilesState200be70`, ...), each checked
    against the instance's own field labels in the ELF;
  - `struct_const`/`.equiv` constants, `#ifndef`-guarded and spelled as the
    lifter's bn6f_syms.h spells them, so both headers can be included.

The output is generated, not committed. Nothing includes it yet.
`--json` prints what was generated and skipped.
"""
from __future__ import annotations

import argparse
import glob
import json
import os
import re
import subprocess
import sys
from dataclasses import dataclass, field

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

# field macro -> (size, C type); u8_arr is handled on its own
PRIMS: dict[str, tuple[int, str]] = {
    "u0": (0, ""), "u8": (1, "u8"), "u16": (2, "u16"), "u32": (4, "u32"),
    "s8": (1, "s8"), "s16": (2, "s16"), "s32": (4, "s32"), "ptr": (4, "ptr"),
    "enum8": (1, "u8"), "enum16": (2, "u16"), "enum32": (4, "u32"),
    "flags8": (1, "u8"), "flags16": (2, "u16"), "flags32": (4, "u32"),
    "bool": (1, "u8"), "bool8": (1, "u8"),
}
STD_PARAMS = 3          # label, struct_entry, set_struct_start_address
INSTANCE_FILES = ("ewram.s", "iwram.s", "iwram_data.s")

# ROM tables of bytes that typed code hands to a callee which may read past the table's end (read_ai_tier_byte with an AI
# version above the last tier): the game's own bytes, never a copy in C. The address is in the label.
ROM_BYTE_TABLES = """
dword_80F2CE0 dword_80F2D28 dword_80F4A50 dword_80F5A9C dword_80F77D0 dword_80F77E4
dword_80F85E4 dword_80F85F8 dword_80F9E68 dword_80FAF9C dword_80FBD14 dword_80FD318
dword_80FDF5C byte_80FFA9C dword_80FFAC0 dword_80FFAE8 dword_810041C byte_8100464
dword_81004A0 dword_81014A8
""".split()


@dataclass
class Macro:
    name: str
    params: list[tuple[str, str | None]]
    body: list[str]
    file: str


@dataclass
class Field:
    label: str              # struct label in effect (oPrefix, or oPrefix_SpriteData)
    name: str
    offset: int
    size: int
    ctype: str              # "" for u0 markers
    count: int = 0          # array length (u8_arr), 0 = scalar
    union: int = -1         # union id, -1 = none
    branch: int = 0


@dataclass
class Member:
    """A nested struct macro expanded under its own label (oPrefix_SpriteData)."""
    label: str
    macro: str
    extras: tuple[str, ...]
    offset: int
    reset: bool             # it restarted the location counter (lives elsewhere)


@dataclass
class Union:
    base: int
    size: int = 0
    branches: int = 1


@dataclass
class Expansion:
    prefix: str
    macro: str
    extras: tuple[str, ...]
    file: str
    fields: list[Field] = field(default_factory=list)
    members: list[Member] = field(default_factory=list)
    unions: list[Union] = field(default_factory=list)


# ── reading the .inc files ──────────────────────────────────────────────────

def statements(text: str) -> list[str]:
    """Lines without comments (`/* */` and `//`), blank ones dropped."""
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group().count("\n"), text, flags=re.S)
    out = []
    for line in text.split("\n"):
        s = line.split("//")[0].strip()
        if s:
            out.append(s)
    return out


def split_args(rest: str) -> list[str]:
    return [a for a in re.split(r"\s*,\s*|\s+", rest.strip()) if a]


def parse_incs(paths: list[str]) -> tuple[dict[str, Macro], list[tuple[str, list[str], str]], list[tuple[str, str, str]]]:
    """Macros, top-level macro invocations (name, args, file) and top-level
    `.equiv`/`.set` constants (name, expression, file)."""
    macros: dict[str, Macro] = {}
    calls: list[tuple[str, list[str], str]] = []
    consts: list[tuple[str, str, str]] = []
    for path in paths:
        fname = os.path.basename(path)
        stack: list[Macro] = []
        for s in statements(open(path, encoding="utf-8", errors="replace").read()):
            word, _, rest = s.partition(" ")
            word = word.rstrip(",")
            if word == ".macro":
                m = re.match(r"\s*(\w+)\s*,?\s*(.*)", rest.replace("\t", " "))
                assert m, s
                params = []
                for p in split_args(m.group(2)):
                    name, _, default = p.partition("=")
                    params.append((name.split(":")[0], default if "=" in p else None))
                stack.append(Macro(m.group(1), params, [], fname))
            elif word == ".endm":
                mac = stack.pop()
                macros[mac.name] = mac
            elif stack:
                stack[-1].body.append(s.replace("\t", " "))
            elif word in (".equiv", ".set"):
                name, _, expr = rest.partition(",")
                consts.append((name.strip(), expr.strip(), fname))
            elif word == "def_struct_offsets":
                mac, prefix = split_args(rest)
                calls.append((mac, [prefix, "offset_struct_entry", "set_offset_struct_start_address"], fname))
            elif not word.startswith("."):
                calls.append((word, split_args(rest), fname))
    return macros, calls, consts


def evaluate(expr: str, known: dict[str, int]) -> int | None:
    """Value of a constant expression of literals, known names and | & + - << >>."""
    expr = re.sub(r"\b[A-Za-z_]\w*\b", lambda m: str(known[m.group()]) if m.group() in known else "?", expr)
    if "?" in expr or not re.fullmatch(r"[0-9a-fA-FxX\s|&+\-<>()~*]+", expr):
        return None
    try:
        return int(eval(expr, {"__builtins__": {}}))  # noqa: S307 - digits and operators only
    except (SyntaxError, ValueError, TypeError):
        return None


# ── expanding a struct macro like the assembler ─────────────────────────────

class Expander:
    def __init__(self, macros: dict[str, Macro], consts: dict[str, int]):
        self.macros = macros
        self.consts = consts

    def run(self, macro: str, args: list[str], file: str) -> Expansion:
        mac = self.macros[macro]
        bound = self.bind(mac, args)
        extras = tuple(bound[p] for p, _ in mac.params[STD_PARAMS:])
        exp = Expansion(prefix=bound[mac.params[0][0]], macro=macro, extras=extras, file=file)
        self.exp = exp
        self.loc = 0
        self.start = 0
        self.labels: list[str] = []
        self.union: Union | None = None
        self.union_off = 0
        self.resets = 0
        self.expand(mac, bound)
        return exp

    @staticmethod
    def bind(mac: Macro, args: list[str]) -> dict[str, str]:
        bound = {}
        for k, (p, default) in enumerate(mac.params):
            v = args[k] if k < len(args) else default
            if v is None:
                raise ValueError(f"{mac.name}: missing argument {p}")
            bound[p] = v
        return bound

    def expand(self, mac: Macro, bound: dict[str, str]) -> None:
        names = sorted(bound, key=len, reverse=True)
        for line in mac.body:
            for p in names:
                line = line.replace("\\" + p, bound[p])
            line = line.replace("\\()", "")
            self.statement(line.strip())

    def number(self, s: str) -> int:
        v = evaluate(s, self.consts)
        if v is None:
            raise ValueError(f"not a constant: {s}")
        return v

    def add(self, name: str, size: int, ctype: str, count: int = 0) -> None:
        label = self.labels[-1]
        if self.union is not None:
            off = self.union.base + self.union_off
            self.union_off += size
            self.union.size = max(self.union.size, self.union_off)
            u, b = len(self.exp.unions) - 1, self.union.branches - 1
        else:
            off = self.loc
            self.loc += size
            u, b = -1, 0
        self.exp.fields.append(Field(label, name, off, size, ctype, count, u, b))

    def statement(self, s: str) -> None:
        word, _, rest = s.partition(" ")
        word = word.rstrip(",")
        args = split_args(rest)
        if word.endswith(":") or word in (".struct",):
            return                                  # a label, or the offset section itself
        if word in PRIMS:
            size, ctype = PRIMS[word]
            self.add(args[0], size, ctype)
        elif word == "u8_arr":
            n = self.number(args[1])
            self.add(args[0], n, "u8" if n else "", n)
        elif word == "set_struct_label":
            self.labels.append(args[1])
        elif word == "restore_struct_label":
            self.labels.pop()
        elif word == "set_offset_struct_start_address":
            self.loc = self.start = 0
            self.resets += 1
        elif word == "set_struct_start_address":
            self.start = self.loc
        elif word == "struct_org":
            new = self.start + self.number(args[0])
            if new < self.loc:
                raise ValueError(f"struct_org {args[0]} goes back from {self.loc:#x}")
            self.loc = new
        elif word == ".space":
            if self.union is not None:
                raise ValueError(".space inside a union")
            self.loc += self.number(args[0])
        elif word == "union":
            self.union = Union(self.loc)
            self.union_off = 0
            self.exp.unions.append(self.union)
        elif word == "nextu":
            assert self.union is not None
            self.union.branches += 1
            self.union_off = 0
        elif word == "endu":
            assert self.union is not None
            self.loc += self.union.size
            self.union = None
        elif word == "struct_const":
            name, _, expr = rest.partition(",")
            v = evaluate(expr.strip(), self.consts)
            if v is not None:
                self.consts.setdefault(name.strip(), v)
        elif word in self.macros:
            mac = self.macros[word]
            bound = self.bind(mac, args)
            label = bound.get("label", self.labels[-1] if self.labels else "")
            if mac.params and mac.params[0][0] == "label" and label != (self.labels[-1] if self.labels else None):
                resets, at = self.resets, self.loc
                member = Member(label, word, tuple(bound[p] for p, _ in mac.params[STD_PARAMS:]), at, False)
                self.exp.members.append(member)
                self.expand(mac, bound)
                member.reset = self.resets != resets
                member.offset = 0 if member.reset else at
            else:
                self.expand(mac, bound)                 # same label: its fields join this struct
        else:
            raise ValueError(f"unknown statement: {s}")


# ── the ELF: the assembler's own offsets ────────────────────────────────────

def elf_symbols(elf: str) -> tuple[dict[str, set[int]], dict[str, int]]:
    """Absolute symbols (name -> values; object files define them repeatedly)
    and address labels (name -> address)."""
    out = subprocess.run(["readelf", "-sW", elf], capture_output=True, text=True, check=True).stdout
    absolute: dict[str, set[int]] = {}
    labels: dict[str, int] = {}
    for line in out.splitlines():
        f = line.split()
        if len(f) < 8 or not f[0].endswith(":") or not f[0][:-1].isdigit():
            continue
        value, ndx, name = int(f[1], 16), f[6], f[7]
        if ndx == "ABS":
            absolute.setdefault(name, set()).add(value)
        elif ndx != "UND":
            labels.setdefault(name, value)
    return absolute, labels


# What a `ptr` field points to: the struct its name says (RenderInfoPtr -> RenderInfo), or an entry here.
# Resolved against the structs that were generated; anything else is `void *`.
PTR_OVERRIDES = {
    "RelatedObject1Ptr": "BattleObject", "RelatedObject2Ptr": "BattleObject", "BattleObjectPtr": "BattleObject",
    "ReserverObjectPtr": "BattleObject", "OverworldPlayerObjectPtr": "OWPlayerObject",
    "Prev": "BattleObjectsLinkedListSentinel", "Next": "BattleObjectsLinkedListSentinel",
    "CurBattleDataPtr": "BattleState", "SubmenuPtr": "SubMenu", "S2001c04_Ptr": "S2001c04",
    "Warp2011bb0_Ptr": "Warp2011bb0",
    # captured calls hold battle-object addresses or 0 there (symbols/db)
    "TargetObjectPtr": "BattleObject", "SubordinateAIObjectPtr": "BattleObject", "SubordinateObjectPtr": "BattleObject",
    "TempAttackObjectPtr": "BattleObject", "SpawnedSourceObjectPtr": "BattleObject", "ParentObjectPtr": "BattleObject",
    "Unk2009740_Ptr": "S2009740", "Unk200f3a0_Ptr": "S200F3A0", "Unk200a220_Ptr": "S200A220",
}


# Fields that hold an address of elements or of a layout record (cport/include/bn6f_records.h), as `STRUCT.FIELD`: always a
# C pointer, whatever bn6f calls the field (`ptr` or `u32`). The evidence is in the code that reads them.
FIELD_TYPES: dict[str, str] = {
    "AIData.AIScriptOffset": "Rec_object_reset_anim_frame_obj",
    "AIData.BubbleSourceObjectPtr": "BattleObject",
    "BattleState.BattleSettings": "BattleSettingsRecord",
    "CollisionData.StatusEffectObjectPtr": "ObjectHeader",
    "LinkState.BlockSourcePtr": "LinkSyncRecord",
    "LinkState.ReceivedRecordsPtr": "LinkSyncRecord",
    "MapTilesState200be70.TilemapPtr": "TilemapHeader",
    "OWObjectInteractionArea.InteractionFlagsPtr": "u32",
    "ObjectSprite.AnimFrameDataPtr": "u8",
    "ObjectSprite.AnimationResourcePtr": "u8",
    "ObjectSprite.AnimationSubFramePtr": "Rec_get_shadow_offset_subframe",
    "OverworldNPCObject.TextScriptPtr": "u16",
    "ReqBBSGui.TwoTextRelatedPointers": "ReqBBSTextPointers",
    "S200A220.TextArchivePtr": "u16",
    "Toolkit.CurFramePtr": "u16",
    "Toolkit.EventFlagsPtr": "u8",
    "Toolkit.KeyItemsPtr": "u8",
    "Toolkit.MainJumptableIndexPtr": "u8",
    "Toolkit.S_Chip_2002178_Ptr": "u8",
    "Toolkit.ShopDataPtr": "u8",
    "Toolkit.Unk2002230_Ptr": "ChipCountRow",
    "Toolkit.Unk200414c_Ptr": "u8",
    "Toolkit.Unk2004190_Ptr": "u8",
    "Toolkit.Unk200431c_Ptr": "u8",
    "Toolkit.Unk2004334_Ptr": "u16",
    "Toolkit.Unk2004a8c_Ptr": "u8",
    "Toolkit.Unk2004c20_Ptr": "u8",
    "Toolkit.Unk2004e24_Ptr": "u8",
    "Toolkit.Unk2005028_Ptr": "u32",
    "Toolkit.Unk2005030_Ptr": "u32",
    "Toolkit.Unk2005038_Ptr": "u8",
    "Toolkit.iBGTileIdBlocks_Ptr": "u16",
    "Warp2011bb0.WarpDataPtr": "WarpDataEntry",
}


def pointer(pointee: str, name: str) -> str:
    """The declarator of a pointer to POINTEE: `BattleObject *` gives `BattleObject **name`."""
    return f"{pointee}{'' if pointee.endswith('*') else ' '}*{name}"


# views that only a few captured calls support: the header says so
THIN_VIEWS = dict.fromkeys(("ExtraObjects6c", "EnemyInitParams"), "; the evidence is few captures")
# Words that hold a different address in each kind of object: the word keeps its name, and a union gives it one more name per
# pointer type, `STRUCT.FIELD` -> [(type, name)]. Code uses the member of the type that its object keeps there.
FIELD_VIEWS: dict[str, list[tuple[str, str]]] = {
    # the records: an object's parameters in ROM, one layout for each object that has them
    "BattleObject.ExtraWord60": [("BattleObject", "ExtraObject60"), ("u8", "ExtraBytes60"), ("u32", "ExtraWords60"),
                                 ("Rec_destroy_object_with_panel_effect_extra_vars", "PanelEffectParams"),
                                 ("Rec_begin_phase_with_owned_object_params", "OwnedObjectParams"),
                                 ("Rec_falling_object_impact_vars", "FallingImpactParams"),
                                 ("Rec_refresh_object_collision_battle_refreshObjectCollisionFromExtraVars_80C6AB8_extraVars", "CollisionRefreshParams"),
                                 ("Rec_step_reappear_extra_vars", "ReappearParams"),
                                 ("Rec_tick_battle_object_extra", "PanelHighlightParams"),
                                 ("Rec_tick_phase_timer_sub_80CDB50_extra_vars", "PhaseTimerParams"),
                                 ("Rec_byte_80CF0C0", "EnemyInitParams"),
                                 ("PanelTrailParams", "PanelTrail"),
                                 ("DestroyBurstParams", "BurstParams"), ("PanelDestroyParams", "PanelDestroy"), ("DestroySequenceParams", "DestroySequence"),
                                 ("PanelChangeParams", "PanelChange"), ("HopParams", "Hop"), ("Rec_byte_80DBEE0", "LaunchParams"),
                                 ("Rec_byte_80CF3AC", "SpawnLaunchParams"), ("Rec_byte_80CCFD4", "VariantParams")],
    "GameState.Unk_64": [("u8", "MapTable")],         # the table that the map loader picks by map number
    "BattleObject.ExtraWord64": [("BattleObject", "ExtraObject64"), ("u8", "ExtraBytes64"), ("u16", "ExtraHalfwords64"), ("u32", "ExtraWords64")],
    "BattleObject.ExtraWord68": [("BattleObject", "ExtraObject68"), ("u8", "ExtraBytes68"), ("u32", "ExtraWords68")],
    "BattleObject.ExtraWord6c": [("BattleObject", "ExtraObject6c"), ("u32", "ExtraWords6c"), ("BattleObject *", "ExtraObjects6c")],
    "BattleObject.XVelocity": [("u8", "XVelocityBytes")],
    "BattleObject.ExtraWord70": [("BattleObject", "ExtraObject70"), ("u32", "ExtraWords70")],
    "BattleObject.ExtraWord78": [("BattleObject", "ExtraObject78")],
    "BattleObject.ExtraWord74": [("BattleObject", "ExtraObject74")],
    "BattleObject.ExtraWord84": [("u32", "ExtraWords84")],
    "AIAttackVars.ScratchVarWord": [("u32", "ScratchWords"), ("BattleObject", "ScratchObject"), ("BattleObject *", "ScratchObjects")],
    "AIAttackVars.PanelParamFlags2": [("BattleObject", "PanelParamObject")],
    "AIAttackVars.ScratchPointerOrPanel": [("BattleObject", "ScratchObjectPtr")],
    "AIAttackVars.PanelChooseCallback": [("BattleObject", "PanelChooseObject"), ("BattleObject *", "PanelChooseObjects"), ("u32", "PanelChooseWords")],
    "AIAttackVars.AiAttackParamWord": [("u32", "AiAttackParams"), ("BattleObject", "AiAttackParamObject"), ("BattleObject *", "AiAttackParamObjects")],
    "CutsceneState.DefaultScriptTable": [("Rec_step_phase_table_table", "DefaultPhaseTable")],
    "CutsceneState.TextArchivePtr": [("u16", "TextArchive")],
    "Camera.PositionSrcPtr": [("Rec_camera_load_position_from_source_source", "PositionSrc")],
    "OWPlayerObject.interactedNPCObject_58": [("OverworldNPCObject", "interactedNPC")],
    "S2001c04.OptCurBattleDataPtr": [("BattleState", "OptCurBattleData")],
    "CutsceneCameraInfo.NewZ": [("Rec_purchase_flag_if_not_owned_record", "ShopItemRecord")],
    "CutsceneCameraInfo.CutsceneCameraBackupZ": [("u16", "DescriptionArchive")],
    "OverworldNPCObject.DeltaX": [("u8", "DeltaXBytes")],
    "S200A220.GlyphTilesPtr": [("u32", "GlyphTiles")],
    "S200A220.BitmapPtr": [("u8", "BitmapBytes")],
    "GFXAnimState.ScriptParam0": [("u8", "ScriptParam0Bytes")],
    "Toolkit.Unk2004348_Ptr": [("u8", "Unk2004348Bytes")],
    "S200ace0.AnimTableOverride": [("Rec_set_player_anim_by_direction_entry", "AnimOverride")],
    "S2008450.FlagsPtr": [("u8", "FlagBytes")],
    "S2008450.AnimationWord": [("Rec_update_battle_object_state_record", "StateRecord")],         # battleObject_runStateMachineTick_811CA94
}


def pointee(field_name: str) -> str:
    if field_name in PTR_OVERRIDES:
        return PTR_OVERRIDES[field_name]
    return field_name[:-3] if field_name.endswith("Ptr") else ""


# A pointer field becomes a real C pointer only where no code in cport/src uses it as a number: `p->F + 0xA0`
# would then scale by sizeof(*F), and `u32 x = p->F` / `p->F = x` stop compiling. A use is safe when it names
# the pointer for what it is: `G(T, path.F)` (still a valid cast of a pointer), `path.F->member`, a cast to an
# integer type, `!path.F`, `path.F == 0`. Every other use keeps the field a u32 (its comment names the pointee)
# until a pass has rewritten those uses (tools/struct_pass.py). A name shared by several structs is typed only if
# every use of the name is safe.
SAFE_USE_BEFORE = re.compile(r"(?:\bG\(\s*\w+\s*,\s*|\(\s*(?:u32|uintptr_t|s32|int|unsigned)\s*\)\s*|!\s*|\bif\s*\(\s*|&&\s*|\|\|\s*)$")
SAFE_USE_AFTER = re.compile(r"\s*(?:->|\)|==\s*(?:0|NULL)\b|!=\s*(?:0|NULL)\b|&&|\|\||;)")
# 2026-12-11: two more safe forms (tools/ptr_pass.py makes them): an integer cast before the field is safe whatever
# follows (`(uintptr_t)p->F + 4` casts p->F first: integer arithmetic, no scaling), and a store of the null pointer
# constant (`p->F = 0;` compiles for a u32 and for a `T *`)
INT_CAST_BEFORE = re.compile(r"\(\s*(?:u32|uintptr_t|s32|int|unsigned)\s*\)\s*$")
NULL_STORE_AFTER = re.compile(r"\s*=(?!=)\s*(?:\(\s*0\s*\)|0|NULL)\s*;")


# A use only a typed field allows: the declaration of a pointer local from the field (`Joypad *joypad = toolkit->JoypadPtr;`,
# what the struct pass writes when it drops a G(T, ...)). It cannot be in a tree whose field is still a u32 (it would not
# compile), so it keeps a typed field typed; tools/header_sync.py's compile check settles the rest.
TYPED_DECL_BEFORE = re.compile(r"\b[A-Za-z_]\w*\s*\*+\s*\w+\s*=\s*(?:\(\s*\w+\s*\*\s*\)\s*)?$")


def safe_use(before: str, after: str) -> bool:
    """Whether a use of a pointer field compiles and means the same for a u32 field and for a `T *` field.
    BEFORE is the text before the access path (at least 40 characters), AFTER the text after it (at least 12)."""
    return bool(INT_CAST_BEFORE.search(before) or NULL_STORE_AFTER.match(after)
                or (TYPED_DECL_BEFORE.search(before) and re.match(r"\s*;", after))
                or (SAFE_USE_BEFORE.search(before) and SAFE_USE_AFTER.match(after)))


MEMBER = re.compile(r"(?:\.|->)\s*(\w+)\b")


def blank_comments(text: str) -> str:
    """TEXT with every comment replaced by spaces (newlines kept, so offsets and line numbers stay)."""
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)


def field_uses(text: str, names: set[str]):
    """Each use of a member in NAMES in TEXT (comments already blanked): (name, start, member_start, end): the
    expression starts at START (`G(T, obj)->F`, `eToolkit.F`, `p->a.F`), the `.F` / `->F` at MEMBER_START, and the
    use ends at END (after an index `[i]` of an array of pointers)."""
    for m in MEMBER.finditer(text):
        if m[1] not in names:
            continue
        start = m.start()
        while start > 0:
            if re.match(r"[\w.\]\[>\-]", text[start - 1]):
                start -= 1
            elif text[start - 1] == ")":                 # `G(T, obj)->F`, `f(x).F`: the call is part of the path
                depth, k = 0, start - 1
                while k >= 0:
                    depth += text[k] == ")"
                    depth -= text[k] == "("
                    if depth == 0:
                        break
                    k -= 1
                if k <= 0 or not re.match(r"\w", text[k - 1]):
                    break
                start = k
            else:
                break
        end = m.end()
        if text[end:end + 1] == "[":                 # an element of an array of pointers
            depth = 0
            while end < len(text):
                depth += text[end] == "["
                depth -= text[end] == "]"
                end += 1
                if depth == 0:
                    break
        yield m[1], start, m.start(), end


def source_files(game: str | None = None) -> list[str]:
    """The hand-written C a pointer field is used in (cport/src/{game,gba,runtime}, cport/include except the
    generated headers); GAME replaces cport/src/game."""
    files = []
    for d in ("src/game", "src/gba", "src/runtime"):
        files += glob.glob(os.path.join(game if (game and d == "src/game") else os.path.join(ROOT, "cport", d), "*.c"))
    files += [f for f in glob.glob(os.path.join(ROOT, "cport", "include", "*.h"))
              if os.path.basename(f) not in ("bn6f_structs.h", "bn6f_syms.h", "bn6f_equates.h", "lifted.h")]
    return files


def pointer_uses(names: set[str], game: str | None = None) -> dict[str, list[tuple[bool, str]]]:
    """Field name -> for each use in the hand-written C (see source_files): (whether it is a safe one (see above),
    `file:line code`)."""
    uses: dict[str, list[tuple[bool, str]]] = {n: [] for n in names}
    for f in source_files(game):
        text = blank_comments(open(f, errors="replace").read())
        for name, start, at, end in field_uses(text, names):
            safe = safe_use(text[max(0, start - 40):start], text[end:end + 40])
            line = text.count("\n", 0, at) + 1
            uses[name].append((safe, f"{os.path.relpath(f, ROOT)}:{line} {text[start:end + 12].splitlines()[0].strip()}"))
    return uses


GAME_DIR: str | None = None      # --game DIR: the tree whose uses decide (default cport/src/game)
# --hold-typed / --hold-u32: fields kept as they are whatever the static rule says (tools/header_sync.py holds the
# ones whose flip did not compile: the rule reads uses by their text, the compiler has the last word)
HOLD_TYPED: set[str] = set()
HOLD_U32: set[str] = set()


def typable_pointer_fields(types: list["CType"]) -> set[str]:
    """The pointer fields (by name) that may be typed: a known pointee and only safe uses."""
    names = {f.name for ct in types for f in ct.exp.fields if f.ctype == "ptr"}
    ok = {n for n, u in pointer_uses(names, GAME_DIR).items() if all(ok for ok, _ in u)}
    return (ok - HOLD_U32) | (HOLD_TYPED & names)


# GBA I/O registers (GBATEK, libgba/tonc names): name, offset from 0x04000000, bits.
IO_REGS = [
    ("DISPCNT", 0x000, 16), ("DISPSTAT", 0x004, 16), ("VCOUNT", 0x006, 16),
    ("BG0CNT", 0x008, 16), ("BG1CNT", 0x00A, 16), ("BG2CNT", 0x00C, 16), ("BG3CNT", 0x00E, 16),
    ("BG0HOFS", 0x010, 16), ("BG0VOFS", 0x012, 16), ("BG1HOFS", 0x014, 16), ("BG1VOFS", 0x016, 16),
    ("BG2HOFS", 0x018, 16), ("BG2VOFS", 0x01A, 16), ("BG3HOFS", 0x01C, 16), ("BG3VOFS", 0x01E, 16),
    ("BG2PA", 0x020, 16), ("BG2PB", 0x022, 16), ("BG2PC", 0x024, 16), ("BG2PD", 0x026, 16),
    ("BG2X", 0x028, 32), ("BG2Y", 0x02C, 32),
    ("BG3PA", 0x030, 16), ("BG3PB", 0x032, 16), ("BG3PC", 0x034, 16), ("BG3PD", 0x036, 16),
    ("BG3X", 0x038, 32), ("BG3Y", 0x03C, 32),
    ("WIN0H", 0x040, 16), ("WIN1H", 0x042, 16), ("WIN0V", 0x044, 16), ("WIN1V", 0x046, 16),
    ("WININ", 0x048, 16), ("WINOUT", 0x04A, 16), ("MOSAIC", 0x04C, 16),
    ("BLDCNT", 0x050, 16), ("BLDALPHA", 0x052, 16), ("BLDY", 0x054, 16),
    ("SOUND1CNT_L", 0x060, 16), ("SOUND1CNT_H", 0x062, 16), ("SOUND1CNT_X", 0x064, 16),
    ("SOUND2CNT_L", 0x068, 16), ("SOUND2CNT_H", 0x06C, 16),
    ("SOUND3CNT_L", 0x070, 16), ("SOUND3CNT_H", 0x072, 16), ("SOUND3CNT_X", 0x074, 16),
    ("SOUND4CNT_L", 0x078, 16), ("SOUND4CNT_H", 0x07C, 16),
    ("SOUNDCNT_L", 0x080, 16), ("SOUNDCNT_H", 0x082, 16), ("SOUNDCNT_X", 0x084, 16), ("SOUNDBIAS", 0x088, 16),
    ("WAVE_RAM", 0x090, 32), ("FIFO_A", 0x0A0, 32), ("FIFO_B", 0x0A4, 32),
    ("DMA0SAD", 0x0B0, 32), ("DMA0DAD", 0x0B4, 32), ("DMA0CNT_L", 0x0B8, 16), ("DMA0CNT_H", 0x0BA, 16),
    ("DMA1SAD", 0x0BC, 32), ("DMA1DAD", 0x0C0, 32), ("DMA1CNT_L", 0x0C4, 16), ("DMA1CNT_H", 0x0C6, 16),
    ("DMA2SAD", 0x0C8, 32), ("DMA2DAD", 0x0CC, 32), ("DMA2CNT_L", 0x0D0, 16), ("DMA2CNT_H", 0x0D2, 16),
    ("DMA3SAD", 0x0D4, 32), ("DMA3DAD", 0x0D8, 32), ("DMA3CNT_L", 0x0DC, 16), ("DMA3CNT_H", 0x0DE, 16),
    ("TM0CNT_L", 0x100, 16), ("TM0CNT_H", 0x102, 16), ("TM1CNT_L", 0x104, 16), ("TM1CNT_H", 0x106, 16),
    ("TM2CNT_L", 0x108, 16), ("TM2CNT_H", 0x10A, 16), ("TM3CNT_L", 0x10C, 16), ("TM3CNT_H", 0x10E, 16),
    ("SIOMULTI0", 0x120, 16), ("SIOMULTI1", 0x122, 16), ("SIOMULTI2", 0x124, 16), ("SIOMULTI3", 0x126, 16),
    ("SIOCNT", 0x128, 16), ("SIOMLT_SEND", 0x12A, 16), ("KEYINPUT", 0x130, 16), ("KEYCNT", 0x132, 16),
    ("RCNT", 0x134, 16), ("JOYCNT", 0x140, 16), ("JOY_RECV", 0x150, 32), ("JOY_TRANS", 0x154, 32),
    ("JOYSTAT", 0x158, 16), ("IE", 0x200, 16), ("IF", 0x202, 16), ("WAITCNT", 0x204, 16), ("IME", 0x208, 16),
    ("POSTFLG", 0x300, 8), ("HALTCNT", 0x301, 8),
]

# ── C layout ────────────────────────────────────────────────────────────────

NATURAL = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "ptr": 4}


def align_for(ctype: str, *offsets: int) -> int:
    """The largest alignment up to ctype's natural one that divides every offset."""
    a = NATURAL[ctype]
    while any(o % a for o in offsets):
        a //= 2
    return a


@dataclass
class CType:
    name: str
    exp: Expansion
    align: int = 1
    size: int = 0
    lines: list[str] = field(default_factory=list)
    asserts: list[tuple[str, int]] = field(default_factory=list)   # (member designator, offset)


class Layout:
    """Writes one struct from an expansion; types[] holds the structs made so far."""

    def __init__(self, types: dict[tuple[str, tuple[str, ...]], CType], used_aligned: set[str]):
        self.types = types
        self.used_aligned = used_aligned

    def decl(self, f: Field, *offsets: int) -> tuple[str, int]:
        a = align_for(f.ctype, f.offset, *offsets)
        t = f.ctype
        if t == "ptr":
            # a guest pointer: a u32, the pointee named in a comment; it is
            # resolved when the header is written, once every struct exists
            # a guest pointer is a u32 (the 64-bit host build); the pointee goes in the comment
            t = "u32" if a == 4 else f"u32_a{a}"
            if a < 4:
                self.used_aligned.add(t)
            mark = f"@PTR({pointee(f.name)})@"
            if f.count:
                return f"{t} {mark}{f.name}[{f.count}];", a
            return f"{t} {mark}{f.name};", a
        elif a < NATURAL[t]:
            t = f"{t}_a{a}"
            self.used_aligned.add(t)
        if f.count:
            return f"{t} {f.name}[{f.count}];", a
        return f"{t} {f.name};", a

    def build(self, name: str, exp: Expansion) -> CType:
        ct = CType(name, exp)
        own = [f for f in exp.fields if f.label == exp.prefix]
        sizef = next((f for f in own if f.name == "Size" and not f.ctype), None)
        items: list[tuple[int, str, object]] = []          # (offset, kind, item)
        for f in own:
            if f.ctype and f.union < 0:
                items.append((f.offset, "field", f))
        for u, un in enumerate(exp.unions):
            if any(f.union == u for f in own if f.ctype):
                items.append((un.base, "union", u))
        for m in exp.members:
            if m.reset:
                ct.lines.append(f"    /* {m.label}: a {m.macro} that restarts at offset 0 (it lives before "
                                f"the struct): not a member */")
                continue
            items.append((m.offset, "member", m))
        items.sort(key=lambda x: (x[0], x[1] != "union"))
        loc = 0
        for off, kind, item in items:
            if off < loc:
                raise ValueError(f"{exp.prefix}: overlapping {kind} at {off:#x} (layout ends at {loc:#x})")
            if off > loc:
                ct.lines.append(f"    u8 pad_{loc:02X}[0x{off - loc:X}];")
            if kind == "field":
                text, a = self.decl(item, sizef.offset if sizef else 0)  # type: ignore[arg-type]
                alias = [g.name for g in own if not g.ctype and g.name != "Size" and g.union < 0
                         and g.offset == off and g.name != item.name]  # type: ignore[union-attr]
                if alias and not item.count:  # type: ignore[union-attr]
                    # u0 names for the same bytes (Type, TypeAndSpriteOffset): one union, one member each
                    typ = text.rsplit(" ", 1)[0]
                    ct.lines.append("    union {")
                    ct.lines.append(f"        {text:<36} /* 0x{off:02X} */")
                    for al in alias:
                        ct.lines.append(f"        {typ + ' ' + al + ';':<36} /* 0x{off:02X}: alias */")
                    ct.lines.append("    };")
                    ct.asserts += [(al, off) for al in alias]
                else:
                    ct.lines.append(f"    {text:<40} /* 0x{off:02X} */")
                if views := FIELD_VIEWS.get(f"{name}.{item.name}"):  # type: ignore[union-attr]
                    word = ct.lines.pop().strip()
                    ct.lines += ["    union {", "        " + word]
                    ct.lines += [f"        {pointer(t, n) + ';':<36} /* 0x{off:02X}: the same word{THIN_VIEWS.get(n, '')} */" for t, n in views]
                    ct.lines.append("    };")
                    ct.asserts += [(n, off) for _, n in views]
                ct.asserts.append((item.name, off))  # type: ignore[union-attr]
                loc = off + item.size  # type: ignore[union-attr]
            elif kind == "union":
                loc = self.union(ct, item, own)  # type: ignore[arg-type]
                a = 1
            else:
                m: Member = item  # type: ignore[assignment]
                sub = self.types.get((m.macro, m.extras))
                if sub is None:
                    raise ValueError(f"{exp.prefix}: member {m.label} has no struct type ({m.macro})")
                mname = m.label[len(exp.prefix) + 1:]
                if off % sub.align:
                    raise ValueError(f"{exp.prefix}: member {mname} at {off:#x} is not {sub.align}-aligned")
                self.check_member(exp, m, sub)
                ct.lines.append(f"    {sub.name + ' ' + mname + ';':<40} /* 0x{off:02X} */")
                ct.asserts.append((mname, off))
                ct.asserts += [(f"{mname}.{d}", off + o) for d, o in sub.asserts]
                loc = off + sub.size
                a = sub.align
            ct.align = max(ct.align, a)
        end = sizef.offset if sizef else loc
        if end < loc:
            raise ValueError(f"{exp.prefix}: fields end at {loc:#x}, after Size {end:#x}")
        if end > loc:
            ct.lines.append(f"    u8 pad_{loc:02X}[0x{end - loc:X}];")
        if end % ct.align:
            raise ValueError(f"{exp.prefix}: size {end:#x} is not a multiple of its alignment {ct.align}")
        ct.size = end
        return ct

    def union(self, ct: CType, u: int, own: list[Field]) -> int:
        un = ct.exp.unions[u]
        ct.lines.append("    union {")
        for b in range(un.branches):
            fs = [f for f in own if f.union == u and f.branch == b and f.ctype]
            if not fs:
                continue
            if len(fs) == 1 and fs[0].offset == un.base:
                text, a = self.decl(fs[0], un.base, un.size)
                ct.lines.append(f"        {text:<36} /* 0x{fs[0].offset:02X} */")
                for t, n in FIELD_VIEWS.get(f"{ct.name}.{fs[0].name}", ()):
                    ct.lines.append(f"        {pointer(t, n) + ';':<36} /* 0x{fs[0].offset:02X}: the same word */")
                    ct.asserts.append((n, fs[0].offset))
                ct.align = max(ct.align, a)
            else:
                ct.lines.append("        struct {")
                loc = un.base
                for f in fs:
                    if f.offset > loc:
                        ct.lines.append(f"            u8 pad_{loc:02X}[0x{f.offset - loc:X}];")
                    text, a = self.decl(f, un.base, un.size)
                    if views := FIELD_VIEWS.get(f"{ct.name}.{f.name}"):
                        ct.lines += ["            union {", f"                {text:<28} /* 0x{f.offset:02X} */"]
                        ct.lines += [f"                {pointer(t, n) + ';':<28} /* 0x{f.offset:02X}: the same word{THIN_VIEWS.get(n, '')} */" for t, n in views]
                        ct.lines.append("            };")
                        ct.asserts += [(n, f.offset) for _, n in views]
                    else:
                        ct.lines.append(f"            {text:<32} /* 0x{f.offset:02X} */")
                    ct.align = max(ct.align, a)
                    loc = f.offset + f.size
                ct.lines.append("        };")
            ct.asserts += [(f.name, f.offset) for f in fs]
        ct.lines.append("    };")
        return un.base + un.size

    @staticmethod
    def check_member(exp: Expansion, m: Member, sub: CType) -> None:
        """The nested fields sit where the standalone struct has them."""
        mine = {f.name: f.offset - m.offset for f in exp.fields if f.label == m.label}
        theirs = {f.name: f.offset for f in sub.exp.fields if f.label == sub.exp.prefix}
        if mine != theirs:
            raise ValueError(f"{exp.prefix}: member {m.label} differs from {sub.name}")


# ── checks against the ELF ──────────────────────────────────────────────────

def check_offsets(exp: Expansion, absolute: dict[str, set[int]]) -> tuple[int, list[str]]:
    """(fields confirmed by an ELF symbol, mismatches)."""
    ok, bad = 0, []
    for f in exp.fields:
        if f.label != exp.prefix and any(m.label == f.label and m.reset for m in exp.members):
            continue
        vals = absolute.get(f"{f.label}_{f.name}")
        if vals is None:
            continue
        if vals != {f.offset}:
            bad.append(f"{f.label}_{f.name}: generated {f.offset:#x}, ELF {sorted(hex(v) for v in vals)}")
        else:
            ok += 1
    return ok, bad


def instance_type(macro: str, macros: dict[str, Macro]) -> tuple[str, tuple[str, ...]]:
    """The struct key an instance macro makes: the macro itself, or the struct
    macro a one-line wrapper calls (t1_battle_object_struct -> battle_object_struct
    with extra_vars_size 0x2c)."""
    mac = macros[macro]
    if len(mac.body) == 1:
        word, _, rest = mac.body[0].partition(" ")
        if word in macros:
            inner = macros[word]
            bound = Expander.bind(inner, split_args(rest))
            return word, tuple(bound[p] for p, _ in inner.params[STD_PARAMS:])
    return macro, tuple(d or "" for _p, d in mac.params[STD_PARAMS:])


def instance_check(label: str, ct: CType, labels: dict[str, int]) -> tuple[int | None, int, list[str]]:
    """(address, fields confirmed, mismatches): the instance's own field labels
    (eToolkit_JoypadPtr) must sit at address + offset. The address comes from
    them, not from the instance label: a battle object's label is its linked
    list node, 0x10 bytes before the object."""
    syms = [(f"{label}_{d.replace('.', '_')}", off) for d, off in ct.asserts]
    addr = next((labels[sym] - off for sym, off in syms if sym in labels), None)
    if addr is None:
        return None, 0, []
    ok, bad = 0, []
    for sym, off in syms:
        if sym in labels:
            if labels[sym] != addr + off:
                bad.append(f"{sym}: {labels[sym]:#x} != {addr + off:#x}")
            else:
                ok += 1
    return addr, ok, bad


# ── output ──────────────────────────────────────────────────────────────────

HEADER = """\
/* Generated by tools/abi/gen_structs.py from the bn6f/include/structs .inc files: do not edit
 * (regenerate: python3 tools/abi/gen_structs.py).
 * Every offset below is asserted against the one the assembler gave the field (the oStruct_Field
 * symbols in bn6f.elf), and against cport/include/bn6f_syms.h when the generator ran.
 *
 * Idiomatic code reads and writes memory through these types (eToolkit.Field, G(Joypad, eToolkit.JoypadPtr)->Field), not
 * the LD and ST macros with a base plus an oStruct_Field offset.
 *  - A `ptr` field whose pointee is a struct here is a C pointer (`RenderInfo *RenderInfoPtr`):
 *    `eToolkit.RenderInfoPtr->BGScrollXOffset`, no cast. It is 4 bytes because every host build is -m32
 *    (tools/convert/farm.py, cport/host/Makefile; asserted below). A pointer whose pointee is unknown, or
 *    that the assembler put off its alignment, stays a u32 and its comment says `-> void`.
 *  - RAM globals (eToolkit, ...): `extern` on the GBA, placed by cport/bn6f_globals.ld (gba.ld
 *    INCLUDEs it; it allocates nothing); a `*G(T, addr)` macro on the host, whose memory is mapped
 *    at the GBA addresses.
 *  - ObjectHeader is the prefix of BattleObject and the overworld objects: a function that only
 *    touches the header takes `ObjectHeader *` and its callers pass `(ObjectHeader *)obj` (the
 *    prefix asserts below pin that). */
#pragma once
#include <stdint.h>
#include "cpu.h"

/* The pointer fields below are 4 bytes on the GBA; the host test builds (difftest, farm.test) are -m32 for that. */
_Static_assert(sizeof(void *) == 4, "guest pointers are 4 bytes: build the host with -m32");

/* Not <stddef.h>: it would redefine NULL, which bn6f_equates.h defines as the constant 0. */
#ifndef offsetof
#define offsetof(T, member) __builtin_offsetof(T, member)
#endif

/* A guest address as a typed pointer. Guest memory sits at its GBA
 * addresses on hardware and in the host test build (TARGET_FLAT), so this
 * is a cast (ordinary, non-volatile access: use REG_* for I/O registers). */
#ifndef G
#define G(T, addr) ((T *)(uintptr_t)(u32)(addr))
#endif
"""


# Struct.Field of bn6f -> the C member's name, where bn6f's name is wrong and bn6f itself is not renamed yet (evidence: the field's
# symbols/db entry). The offsets keep bn6f's names (oAIAttackVars_AttackElement). A line goes when bn6f gets the new name.
C_NAMES = {
    "AIAttackVars.HitElement": "AttackStep",
    "AIAttackVars.AttackElement": "StepInitialized",
}


def c_name(struct: str, field: str) -> str:
    return C_NAMES.get(f"{struct}.{field}", field)


def bn6f_names(struct: str, member: str) -> list[str]:
    """The names bn6f can have for a C member: its own, and the one C_NAMES replaces."""
    return [member, *(k.partition(".")[2] for k, v in C_NAMES.items() if v == member and k.startswith(struct + "."))]


def renamed_field(struct: str, line: str) -> str:
    """LINE of STRUCT with the C member's name; the comment keeps its column."""
    m = re.match(r"(\s*\w+ \*?)(\w+)(\S*;)( *)(/\*.*)$", line)
    if not m or c_name(struct, m[2]) == m[2]:
        return line
    new = c_name(struct, m[2])
    return f"{m[1]}{new}{m[3]}{' ' * max(1, len(m[4]) + len(m[2]) - len(new))}{m[5]}"


def typed_field(struct: str, line: str) -> str:
    """LINE of STRUCT with the pointer type FIELD_TYPES gives its field."""
    m = re.match(r"(\s*)(?:\w+ \*|u32 )(\w+);(\s*)(/\* 0x\w+).*$", line)
    t = FIELD_TYPES.get(f"{struct}.{m[2]}") if m else None
    return f"{m[1]}{f'{t} *{m[2]};':<40} {m[4]} -> {t} */" if m and t else line


def render(types: list[CType], aliases: dict[str, tuple[str, str]], consts: dict[str, int],
           instances: list[tuple[str, str, int]], used_aligned: set[str]) -> str:
    names = {ct.name for ct in types}
    safe = typable_pointer_fields(types)

    def resolve(line: str) -> str:
        m = re.search(r"@PTR\((\w*)\)@", line)
        if not m:
            return line
        to = m.group(1) if m.group(1) in names else "void"
        pad = " " * len(m.group(0))      # the marker was part of the padded text: keep the comments in a column
        line = re.sub(r"(;)( *)(/\*)", lambda x: x.group(1) + x.group(2) + pad + x.group(3), line.replace(m.group(0), ""), count=1)
        typed = re.match(r"(\s*)u32 (\S.*?;)(\s*)(/\*.*)$", line)
        if to != "void" and typed and re.match(r"\w+", typed[2])[0] in safe:
            # a known pointee is a real C pointer (4 bytes: the host build is -m32, asserted below); an unknown one,
            # and a pointer the assembler put off its alignment (u32_aN), stay u32
            code = f"{typed[1]}{to} *{typed[2]}"
            line = code + " " * max(1, len(typed[1]) + 4 + len(typed[2]) + len(typed[3]) - len(code)) + typed[4]
        return re.sub(r"\s*\*/\s*$", f" -> {to} */", line)

    out = [HEADER]
    clash = macro_clashes(types, instances)
    if clash:
        out.append("/* bn6f_equates.h defines these names as constants (I/O labels); a field has the same name, and a macro would\n"
                   " * rewrite the field. Nothing in cport/src uses the bare constants (A_<name> is the address). */")
        out += [f"#undef {n}" for n in clash]
        out.append("")
    out.append("/* Forward declarations: pointer fields name structs defined later. */")
    for ct in types:
        out.append(f"typedef struct {ct.name} {ct.name};")
    records = {t for t in FIELD_TYPES.values()} | {t.rstrip(' *') for vs in FIELD_VIEWS.values() for t, _ in vs}
    for t in sorted(records - names - set(aliases) - {"u8", "s8", "u16", "s16", "u32", "s32"}):
        out.append(f"typedef struct {t} {t};   /* bn6f_records.h */")
    out.append("")
    if used_aligned:
        out.append("/* Fields the assembler placed off their natural alignment: byte/halfword access. */")
        for t in sorted(used_aligned):
            if t.startswith("@"):
                continue
            base, a = t.split("_a")
            out.append(f"typedef {base} {t} __attribute__((aligned({a})));")
        out.append("")
    if consts:
        out.append("/* struct_const and .equiv constants (spelled as bn6f_syms.h does, so both can be included). */")
        for name, v in sorted(consts.items()):
            out.append(f"#ifndef {name}\n#define {name} 0x{v & 0xFFFFFFFF:X}u\n#endif")
        out.append("")
    for ct in types:
        out.append(f"/* {ct.exp.prefix}: {ct.exp.macro} (bn6f/include/structs/{ct.exp.file}) */")
        out.append(f"struct {ct.name} {{")
        out += [renamed_field(ct.name, typed_field(ct.name, resolve(l))) for l in ct.lines]
        out.append("};")
        for d, off in ((c_name(ct.name, d), off) for d, off in ct.asserts):
            out.append(f'_Static_assert(offsetof({ct.name}, {d}) == 0x{off:X}, "{ct.name}.{d}");')
        if any(f.name == "Size" and not f.ctype for f in ct.exp.fields if f.label == ct.exp.prefix):
            out.append(f'_Static_assert(sizeof({ct.name}) == 0x{ct.size:X}, "sizeof {ct.name}");')
        out.append("")
    for alias, (orig, why) in sorted(aliases.items()):
        out.append(f"/* {alias}: {why} */")
        out.append(f"typedef {orig} {alias};")
    if aliases:
        out.append("")
    hdr = next((ct for ct in types if ct.name == "ObjectHeader"), None)
    if hdr:
        out.append("/* ObjectHeader is the common prefix: same members at the same offsets. */")
        hdr_members = [d for d, _ in hdr.asserts]
        for ct in types:
            if ct is hdr or any(d not in {x for x, _ in ct.asserts} for d in hdr_members):
                continue
            if all(dict(ct.asserts)[d] == dict(hdr.asserts)[d] for d in hdr_members):
                for d in hdr_members:
                    out.append(f'_Static_assert(offsetof({ct.name}, {d}) == offsetof(ObjectHeader, {d}), '
                               f'"{ct.name} starts with an ObjectHeader");')
        out.append("")
    out.append("/* RAM instances (bn6f ewram.s / iwram.s / iwram_data.s), checked against their field labels. */")
    out.append("#ifdef TARGET_GBA")
    for label, tname, addr in instances:
        out.append(f"extern {tname} {label};   /* 0x{addr:08X} */")
    out.append("#else")
    for label, tname, addr in instances:
        out.append(f"#define {label} (*G({tname}, 0x{addr:08X}u))")
    out.append("#endif")
    out.append("")
    out.append("/* ROM tables of bytes, read where the game has them (a callee may read past a table's end). */")
    out.append("#ifdef TARGET_GBA")
    out += [f"extern const u8 {label}[];   /* 0x{addr:08X} */" for label, addr in rom_tables()]
    out.append("#else")
    out += [f"#define {label} G(const u8, 0x{addr:08X}u)" for label, addr in rom_tables()]
    out.append("#endif")
    out.append("")
    out.append("/* I/O registers (GBATEK names). Each is the memory-mapped register itself: `REG_DISPCNT = x`.")
    out.append(" * Host test builds map the I/O page like guest RAM (host/memmap.c), so the same cast works there. */")
    own = local_macros(r"REG_\w+")
    for name, off, bits in IO_REGS:
        if f"REG_{name}" in own:
            continue            # a file or header in cport/src defines it for itself (as an address, or as a register)
        out.append(f"#ifndef REG_{name}\n#define REG_{name} (*(volatile u{bits} *)0x{0x04000000 + off:08X}u)\n#endif")
    out.append("")
    return "\n".join(out)


def macro_clashes(types: list[CType], instances: list[tuple[str, str, int]]) -> list[str]:
    """Names this header declares (members, types, globals) that a generated header already #defines."""
    macros: set[str] = set()
    for h in ("bn6f_equates.h", "bn6f_syms.h"):
        path = os.path.join(ROOT, "cport", "include", h)
        if os.path.exists(path):
            macros |= set(re.findall(r"^#define (\w+)", open(path).read(), re.M))
    names = {ct.name for ct in types} | {l for l, _t, _a in instances}
    for ct in types:
        for d, _off in ct.asserts:
            names |= set(d.split("."))
    return sorted(names & macros)


def local_types(names: set[str]) -> set[str]:
    """The struct names among NAMES that a file in cport/src/game or cport/include defines itself."""
    found: set[str] = set()
    for sub in ("src/game", "src/runtime", "src/gba", "include"):
        d = os.path.join(ROOT, "cport", sub)
        for f in sorted(os.listdir(d)) if os.path.isdir(d) else []:
            if not f.endswith((".c", ".h")) or f == "bn6f_structs.h":
                continue
            text = open(os.path.join(d, f), errors="replace").read()
            for m in re.finditer(r"^(?:typedef\s+)?struct\s+(\w+)\s*\{|^\}\s*(\w+)\s*;", text, re.M):
                n = m.group(1) or m.group(2)
                if n in names:
                    found.add(n)
    return found


def local_macros(pattern: str) -> set[str]:
    """Macro names matching PATTERN that a file under cport/src #defines."""
    found: set[str] = set()
    for dirpath, _dirs, files in os.walk(os.path.join(ROOT, "cport", "src")):
        for f in files:
            if f.endswith((".c", ".h")) and f != "gba.h":      # gba.h repeats this header's own definitions
                found |= set(re.findall(rf"^[ \t]*#[ \t]*define[ \t]+({pattern})\b",
                                       open(os.path.join(dirpath, f), errors="replace").read(), re.M))
    return found


def rom_tables() -> list[tuple[str, int]]:
    return [(label, int(label[-7:], 16) | 0x08000000) for label in ROM_BYTE_TABLES]


def linker_fragment(instances: list[tuple[str, str, int]]) -> str:
    out = ["/* Generated by tools/abi/gen_structs.py: do not edit.",
           " * Places the typed RAM globals and ROM tables of cport/include/bn6f_structs.h at their GBA addresses.",
           " * Absolute symbols only: this allocates nothing and moves nothing. */"]
    out += [f"{label} = 0x{addr:08X};" for label, _t, addr in instances]
    out += [f"{label} = 0x{addr:08X};" for label, addr in rom_tables()]
    return "\n".join(out) + "\n"


def check_syms(types: list[CType], syms_path: str) -> tuple[int, list[str]]:
    """Every generated field offset against bn6f_syms.h's oStruct_Field (the lifter's copy of the
    assembler's values): (fields compared, mismatches)."""
    if not os.path.exists(syms_path):
        return 0, []
    have: dict[str, int] = {}
    for m in re.finditer(r"#define (o\w+) (0x[0-9A-Fa-f]+)u", open(syms_path).read()):
        have[m.group(1)] = int(m.group(2), 16)
    n, bad = 0, []
    for ct in types:
        for d, off in ct.asserts:
            sym = f"{ct.exp.prefix}_{d.replace('.', '_')}"
            if sym in have:
                n += 1
                if have[sym] != off:
                    bad.append(f"{sym}: generated {off:#x}, bn6f_syms.h {have[sym]:#x}")
    return n, bad


def generate(bn6f: str) -> tuple[str, dict]:
    paths = sorted(os.path.join(bn6f, "include", "structs", f)
                   for f in os.listdir(os.path.join(bn6f, "include", "structs")) if f.endswith(".inc"))
    macros, calls, top_consts = parse_incs(paths)
    absolute, labels = elf_symbols(os.path.join(bn6f, "bn6f.elf"))
    consts: dict[str, int] = {}
    for name, expr, _f in top_consts:
        v = evaluate(expr, consts)
        if v is not None:
            consts.setdefault(name, v)
    ex = Expander(macros, consts)
    report: dict = {"structs": [], "skipped": [], "instances": [], "skipped_instances": []}
    types: dict[tuple[str, tuple[str, ...]], CType] = {}
    by_prefix: dict[str, CType] = {}
    ordered: list[CType] = []
    aliases: dict[str, tuple[str, str]] = {}
    used_aligned: set[str] = set()
    layout = Layout(types, used_aligned)
    # nested structs first: a struct is laid out after the members it uses
    pending = [(m, a, f) for m, a, f in calls if m in macros]
    for _round in range(4):
        later = []
        for macro, args, fname in pending:
            try:
                exp = ex.run(macro, args, fname)
            except ValueError as e:
                report["skipped"].append({"struct": args[0] if args else macro, "file": fname, "why": str(e)})
                continue
            name = exp.prefix[1:] if exp.prefix.startswith("o") else exp.prefix
            if any((m.macro, m.extras) not in types for m in exp.members if not m.reset):
                later.append((macro, args, fname))
                continue
            ok, bad = check_offsets(exp, absolute)
            if not ok:
                report["skipped"].append({"struct": name, "file": fname,
                                          "why": "no oStruct_Field symbols in bn6f.elf (not assembled): unverifiable"})
                continue
            if bad:
                report["skipped"].append({"struct": name, "file": fname, "why": "offsets differ from the ELF",
                                          "details": bad[:10]})
                continue
            key = (macro, exp.extras)
            if key in types:
                aliases[name] = (types[key].name, f"same layout as {types[key].name} ({macro})")
                report["structs"].append({"struct": name, "alias_of": types[key].name, "fields_checked": ok})
                continue
            try:
                ct = layout.build(name, exp)
            except ValueError as e:
                report["skipped"].append({"struct": name, "file": fname, "why": str(e)})
                continue
            types[key] = ct
            by_prefix[exp.prefix] = ct
            ordered.append(ct)
            report["structs"].append({"struct": name, "file": fname, "size": ct.size,
                                      "fields": len(ct.asserts), "fields_checked": ok})
        pending = later
        if not pending:
            break
    for macro, args, fname in pending:
        report["skipped"].append({"struct": args[0], "file": fname, "why": "a nested struct it uses was skipped"})
    instances = []
    for fname in INSTANCE_FILES:
        path = os.path.join(bn6f, fname)
        if not os.path.exists(path):
            continue
        for s in statements(open(path, encoding="utf-8", errors="replace").read()):
            m = re.fullmatch(r"(\w+)\s+(\w+)", s)
            if not m or m.group(1) not in macros:
                continue
            macro, label = m.groups()
            ct = types.get(instance_type(macro, macros))
            if ct is None:
                report["skipped_instances"].append({"instance": label, "macro": macro, "why": "no struct type"})
                continue
            addr, ok, bad = instance_check(label, ct, labels)
            if addr is None or bad:
                report["skipped_instances"].append({"instance": label, "macro": macro,
                                                    "why": "field labels differ" if bad else "no field labels",
                                                    "details": bad[:5]})
                continue
            instances.append((label, ct.name, addr))
            entry = {"instance": label, "type": ct.name, "address": f"{addr:#010x}", "fields_checked": ok}
            if labels.get(label, addr) != addr:
                entry["label_address"] = f"{labels[label]:#010x}"
            report["instances"].append(entry)
    # a struct a game file still defines for itself (a pilot copy, start_screen.c's StartScreen) is left to
    # that file until the copy is deleted: the same typedef twice would not compile
    local = local_types({ct.name for ct in ordered})
    report["local_copies"] = sorted(local)
    ordered = [ct for ct in ordered if ct.name not in local]
    instances = [i for i in instances if i[1] not in local]
    keep = {n: v for n, v in consts.items()
            if not re.match(r"o[A-Z]", n) and not re.fullmatch(r"STRUCT_\w+_INC", n)}
    report["constants"] = len(keep)
    n, bad = check_syms(ordered, os.path.join(ROOT, "cport", "include", "bn6f_syms.h"))
    report["syms_compared"] = n
    if bad:
        raise SystemExit("bn6f_syms.h disagrees with the .inc files (regenerate it with the lifter):\n  " + "\n  ".join(bad[:20]))
    report["fields_asserted"] = sum(len(ct.asserts) for ct in ordered)
    report["linker"] = linker_fragment(instances)
    text = render(ordered, aliases, keep, instances, used_aligned)
    report["ptr_typed"] = len(re.findall(r"^\s+\w+ \*\w+(?:\[\d+\])?;.*-> \w+ \*/$", text, re.M))
    report["ptr_u32"] = len(re.findall(r"^\s+u32(?:_a\d)? \w+(?:\[\d+\])?;.*-> \w+ \*/$", text, re.M))
    return text, report


def main() -> None:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("--bn6f", default=os.path.join(ROOT, "bn6f"))
    ap.add_argument("--out", default=os.path.join(ROOT, "cport", "include", "bn6f_structs.h"))
    ap.add_argument("--ld", default=os.path.join(ROOT, "cport", "bn6f_globals.ld"),
                    help="linker script fragment placing the globals ('' to skip)")
    ap.add_argument("--json", action="store_true", help="print the report as JSON")
    ap.add_argument("--game", default=None, help="a copy of cport/src/game: its uses decide which pointer fields are typed")
    ap.add_argument("--hold-typed", default="", help="comma list of pointer fields to type whatever the uses say")
    ap.add_argument("--hold-u32", default="", help="comma list of pointer fields to keep u32 whatever the uses say")
    ap.add_argument("--ptr-uses", action="store_true",
                    help="list each pointer field with its safe and unsafe uses in cport/src (what keeps it a u32)")
    args = ap.parse_args()
    global GAME_DIR
    GAME_DIR = args.game
    HOLD_TYPED.update(x for x in args.hold_typed.split(",") if x)
    HOLD_U32.update(x for x in args.hold_u32.split(",") if x)
    if args.ptr_uses:
        names = set(re.findall(r"@PTR\(\w*\)@\s*(\w+)", open(args.out).read())) | set(
            re.findall(r"^\s+(?:\w+ \*|u32(?:_a\d)? )(\w+)(?:\[\d+\])?;\s*/\* 0x\w+ -> \w+ \*/", open(args.out).read(), re.M))
        rows = sorted(((sum(not ok for ok, _ in u), n, u) for n, u in pointer_uses(names, GAME_DIR).items()), key=lambda r: (r[0], r[1]))
        for bad, n, u in rows:
            print(f"{n}: {len(u) - bad} safe uses, {bad} unsafe" + ("" if bad else "  (typed)"))
            for ok, where in u:
                if not ok:
                    print(f"    {where}")
        return
    text, report = generate(args.bn6f)
    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    with open(args.out, "w") as fh:
        fh.write(text)
    ld = report.pop("linker")
    if args.ld:
        with open(args.ld, "w") as fh:
            fh.write(ld)
    rel = os.path.relpath(args.out, ROOT)
    report["out"] = args.out if rel.startswith("..") else rel
    if args.json:
        json.dump(report, sys.stdout, indent=1)
        print()
    else:
        print(f"{report['out']}: {len(report['structs'])} structs, {len(report['instances'])} instances, "
              f"{report['constants']} constants; skipped {len(report['skipped'])} structs, "
              f"{len(report['skipped_instances'])} instances; pointer fields: {report['ptr_typed']} typed, {report['ptr_u32']} u32")
        for s in report["skipped"]:
            print(f"  skipped {s['struct']} ({s['file']}): {s['why']}")


if __name__ == "__main__":
    main()
