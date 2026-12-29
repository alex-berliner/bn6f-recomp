#!/usr/bin/env python3
"""Hand-written part of tools/direct_calls.py: much-called functions whose C kept guest registers for a reason that a
person has to take away (a callee behind a code address, an argument block on the guest stack, flags worked out by a second
function). After these edits their typed functions use C values only, and the mechanical passes can call them directly.

  tools/direct_call_interfaces.py apply     make the edits in cport/src/game and typed_calls.h
  tools/direct_call_interfaces.py check     say which would apply, change nothing

EDITS: name -> (file, [(old text, new text), ...]). All of an entry's old texts must be there exactly once, or the
entry is left out with a message (a later master may have rewritten the part); an entry whose new texts are there is done.
In a new text `@<X: a; b>@` is a call of X's typed function with the values a, b (a pointer parameter gets G(T, a);
`=a`: as it is),
`@<proto X>@` its prototype and `@<type X>@` its result type, as they are named once other parts may call it."""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools/convert", "tools/verify", "tools/abi", "tools"):
    if str(ROOT / sub) not in sys.path:
        sys.path.insert(0, str(ROOT / sub))
import cformat  # noqa: E402
GAME = ROOT / "cport" / "src" / "game"
TYPES = ROOT / "cport" / "include" / "typed_calls.h"

SPAWN_BODY = """SpawnedBattleObject spawn_and_attach_battle_object(u32 obj_type, u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn a type %(n)s battle object. */
static SpawnedBattleObject spawn_type%(n)s(u32 index, u32 x, u32 y, u32 z, u32 params) {
    return spawn_and_attach_battle_object(%(n)s, index, x, y, z, params);
}

/* object_spawnType%(n)s(r0 = index, r1 = x, r2 = y, r3 = z, r4 = params) -> r5 = object or 0, r0-r3, flags */
Next object_spawnType%(n)s(void) {
    SpawnedBattleObject out = spawn_type%(n)s(R0, R1, R2, R3, R4);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    R5 = out.object;
    SET_FLAGS_ADD(out.flag_a, out.flag_b);
    RETURN_TO_CALLER();
}"""
SPAWN_SHARED = """

@<proto object_attachToEUnkBattleObjectLinkedList_8003400>@;

/* Operands of an addition whose result has the N and Z of NZ_VALUE and whose carry is that of the compare CMP_A, CMP_B.
 * V is clear: both compares are of two addresses in the same memory region. */
static void set_spawn_flags(SpawnedBattleObject *out, u32 nz_value, u32 cmp_a, u32 cmp_b) {
    u32 result = nz_value == 0 ? 0u : ((s32)nz_value < 0 ? 0x80000000u : 1u);
    out->flag_a = cmp_a < cmp_b ? 0u : (result == 0x80000000u ? 0xC0000000u : 0xFFFFFFFFu);
    out->flag_b = result - out->flag_a;
}

/* Spawn a battle object of OBJ_TYPE from the five words of its record and attach it to the linked list, if a slot was free. */
SpawnedBattleObject spawn_and_attach_battle_object(u32 obj_type, u32 index, u32 x, u32 y, u32 z, u32 params) {
    BattleObjectSpawn spawned = spawn_battle_object_from_words(obj_type, index, x, y, z, params);
    SpawnedBattleObject out = { .r0 = spawned.r0, .r1 = spawned.r1, .r2 = spawned.r2, .r3 = spawned.r3, .object = spawned.r5 };

    if (spawned.r5 == 0) {
        set_spawn_flags(&out, 0, spawned.cmp_a, spawned.cmp_b);
    } else {
        @<type object_attachToEUnkBattleObjectLinkedList_8003400>@ attached = @<object_attachToEUnkBattleObjectLinkedList_8003400: spawned.r5>@;
        out.r0 = attached.r0;
        out.r1 = attached.r1;
        out.r2 = attached.r2;
        set_spawn_flags(&out, attached.nz_value, attached.cmp_a, attached.cmp_b);
    }
    return out;
}
"""

# name -> (file, [(old, new), ...]); `WHOLE` as the old text: the whole part of that name
WHOLE = object()
EDITS: dict[str, tuple[str, list]] = {
    # the argument block: five words by value, not a guest stack address
    "typed_calls.h BattleObjectSpawn": ("typed_calls.h", [
        ("\n#endif\n", "\n/* SpawnBattleObjectCommon */\ntypedef struct {\n    u32 r0, r1, r2, r3, r5;  /* r5: the object, or 0; the others as the original leaves them */\n"
                       "    u32 cmp_a, cmp_b;        /* compare operands that give C and V */\n} BattleObjectSpawn;\n"
                       "\n/* object_spawnType1, 3, 4 */\ntypedef struct {\n    u32 r0, r1, r2, r3;  /* what the last callee left: the attach, or the spawn when no slot was free */\n"
                       "    u32 object;          /* the new battle object, or 0 */\n    u32 flag_a, flag_b;  /* operands of the addition that gives the flags */\n} SpawnedBattleObject;\n#endif\n")]),
    "SpawnBattleObjectCommon": ("asm00_1.c", [
        ("""typedef struct {
    u32 r0, r1, r2, r3, r5;
    u32 cmp_a, cmp_b;
} SpawnResult;

""", ""),
        ("static SpawnResult spawn_battle_object(u32 obj_type, Rec_spawn_battle_object_ctx_stack *ctx_stack) {\n    SpawnResult res;",
         "BattleObjectSpawn spawn_battle_object_from_words(u32 obj_type, u32 init0, u32 init1, u32 init2, u32 init3, u32 init4) {\n    BattleObjectSpawn res;"),
        ("""    /* Copy the 5-word init record from the caller's stack frame. */
    u32 init0 = ctx_stack->unk_00;
    u32 init1 = ctx_stack->unk_04;
    u32 init2 = ctx_stack->unk_08;
    u32 init3 = ctx_stack->unk_0C;
    u32 init4 = ctx_stack->unk_10;

""", "    /* The five words of the caller's init record. */\n"),
        ("    SpawnResult res = spawn_battle_object(R0, G(Rec_spawn_battle_object_ctx_stack, R1));",
         "    BattleObjectSpawn res = spawn_battle_object_from_record(R0, G(Rec_spawn_battle_object_ctx_stack, R1));"),
        ("Next SpawnBattleObjectCommon(void) {", """/* Spawn a battle object of OBJ_TYPE from a record of five words in memory. */
static BattleObjectSpawn spawn_battle_object_from_record(u32 obj_type, const Rec_spawn_battle_object_ctx_stack *record) {
    return spawn_battle_object_from_words(obj_type, record->unk_00, record->unk_04, record->unk_08, record->unk_0C, record->unk_10);
}

Next SpawnBattleObjectCommon(void) {"""),
        ("""    R5 = res.r5;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}
""", """    R5 = res.r5;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}
""" + SPAWN_SHARED),
    ]),
    "object_spawnType1": ("asm00_1.c", [(WHOLE, SPAWN_BODY % {"n": 1})]),
    "object_spawnType3": ("asm00_1.c", [(WHOLE, SPAWN_BODY % {"n": 3})]),
    "object_spawnType4": ("asm00_1.c", [(WHOLE, SPAWN_BODY % {"n": 4})]),
    # its one callee reads r2 (handed on when the sprite is not scaled): the bitfield's address here
    "FreeOverworldMapObject": ("asm00_1.c", [(WHOLE, """@<proto sprite_makeUnscalable>@;

/* Free an overworld map object's slot: clear its bit in the active-objects
 * bitfield (bit = ListIndex, 32 bits per word), zero the object's first byte,
 * then make its sprite unscalable. */
static @<type sprite_makeUnscalable>@ free_overworld_map_object(u32 object) {
    u32 list_index = LD8(object + oOverworldMapObject_ListIndex);

    /* Bit for this slot: the top bit rotated right by list_index (mod 32) */
    u32 bit = 1u << (31u - (list_index & 31u));

    /* Each 32-bit word of the bitfield covers 32 slots */
    u32 word_addr = A_eActiveOverworldMapObjectsBitfield + ((list_index >> 5) << 2);
    ST32(word_addr, LD32(word_addr) & ~bit);

    ST8(object, 0);

    /* The bitfield's address is what the original has in r2 here: it comes back when the sprite is not scaled. */
    return @<sprite_makeUnscalable: object; A_eActiveOverworldMapObjectsBitfield>@;
}

Next FreeOverworldMapObject(void) {
    @<type sprite_makeUnscalable>@ res = free_overworld_map_object(R5);
    R0 = res.value;
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    SET_FLAGS_ADD(res.flags_a, res.flags_b);
    RETURN_TO_CALLER();
}""")]),
    # `ldr r4, =_sprite_loadAnimationData+1; bx r4` is a plain call
    "sprite_loadAnimationData": ("sprite.c", [(WHOLE, """@<proto _sprite_loadAnimationData>@;

/* Load the animation data of an object's sprite: the sprite block sits at an offset from the object, given by the
 * high nibble of its type byte, in 16-byte units. */
static @<type _sprite_loadAnimationData>@ load_sprite_animation_data(ObjectHeader *object) {
    return @<_sprite_loadAnimationData: =object_sprite(object)>@;
}

/* sprite_loadAnimationData(r5 = object) -> r0-r3 and the flags, as the loader leaves them */
Next sprite_loadAnimationData(void) {
    @<type _sprite_loadAnimationData>@ res = load_sprite_animation_data(G(ObjectHeader, R5));
    R0 = res.palette_offset;
    R1 = res.palette_row;
    R2 = res.sum;
    R3 = res.subframe;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}""")]),
    # the operand C and V come from is part of the result: one call per adapter
    "typed_calls.h SpriteUpdateResult": ("typed_calls.h", [
        ("    u32 r3;   /* last r3 value left by the original */\n} SpriteUpdateResult;",
         "    u32 r3;   /* last r3 value left by the original */\n"
         "    u32 carry_overflow;  /* x such that x + x gives the C and V it leaves (N and Z: r1) */\n} SpriteUpdateResult;"),
    ]),
    "_sprite_update": ("asm38.c", [
        ("""/* Tick the sprite's animation, stepping frames as they run out, then pick up the
""", """/* The C and V the update leaves: x such that x + x produces them. C is the last bit shifted out of the palette byte, V the
 * signed overflow of the addition that gave the record's address. */
static u32 sprite_update_carry_overflow(u32 record, u32 table) {
    u32 record_offset = record - table;
    u32 overflow = (~(record_offset ^ table) & (table ^ record)) >> 31;
    u32 carry = (LD8(record + 4) >> 3) & 1;
    return carry << 31 | (carry ^ overflow) << 30;
}

/* Tick the sprite's animation, stepping frames as they run out, then pick up the
"""),
        ("    SpriteUpdateResult result = { table_offset, palette_row, record, r3 };",
         "    SpriteUpdateResult result = { table_offset, palette_row, record, r3, sprite_update_carry_overflow(record, table) };"),
        ("""typedef struct {
    SpriteUpdateResult regs;
    bool carry;
    bool overflow;
} SpriteUpdateWithFlags;

/* Run the animation update and also work out the C and V flags it leaves. */
static SpriteUpdateWithFlags update_sprite_with_flags(u32 address, u32 r3) {
    ObjectSprite *sprite = G(ObjectSprite, address);
    SpriteUpdateWithFlags result;
    result.regs = update_sprite_animation(sprite, r3);

    /* V: signed overflow of (table address + record offset), which gave the record. */
    u32 record = result.regs.r2;
    u32 table = sprite->AnimationResourcePtr + result.regs.r0;
    u32 record_offset = record - table;
    result.overflow = (~(record_offset ^ table) & (table ^ record)) >> 31;

    /* C: last bit shifted out of the palette byte. */
    result.carry = (LD8(record + 4) >> 3) & 1;
    return result;
}

/* _sprite_update(r5 = sprite) -> r0, r1, r2, r3, flags */
Next _sprite_update(void) {
    SpriteUpdateWithFlags r = update_sprite_with_flags(R5, R3);
    R0 = r.regs.r0;
    R1 = r.regs.r1;
    R2 = r.regs.r2;
    R3 = r.regs.r3;
    SET_FLAGS_NZ(r.regs.r1);
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}""",
         """/* _sprite_update(r5 = sprite) -> r0, r1, r2, r3, flags */
Next _sprite_update(void) {
    SpriteUpdateResult regs = update_sprite_animation(G(ObjectSprite, R5), R3);
    R0 = regs.r0;
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
    SET_FLAGS_ADD(regs.carry_overflow, regs.carry_overflow);  /* C and V */
    SET_FLAGS_NZ(regs.r1);
    RETURN_TO_CALLER();
}"""),
    ]),
    # it called _sprite_update through its code address; sprite_update_frame() is that call, typed
    "sprite_setPalette": ("sprite_api.c", [
        ("u32 sprite_update_carry_overflow(const ObjectSprite *sprite, SpriteUpdateResult regs);\n\n"
         "SpriteUpdateResult sprite_update_frame(ObjectHeader *header) {\n"
         "    return update_sprite_animation(object_sprite(header), object_sprite_offset(header));\n}\n\n", ""),
        ("SpriteUpdateResult update_sprite_animation(ObjectSprite *sprite, u32 r3);\n", ""),
        ("""/* sprite_update(r5 = object header, r4 = caller's saved register):
 * Dispatch to the per-type sprite updater. The high nibble of the header's
 * type/sprite-offset byte selects one of the 16-byte sprite records stored
 * inside the object; r5 is advanced to that record and _sprite_update is
 * called on it, with the record offset also passed in r3. r4 and r5 are
 * restored afterwards (the original pushes/pops them around the call), while
 * r0-r3, LR and the condition flags are handed back exactly as the callee
 * left them. */
""", ""),
    ]),
    "sprite_update": ("sprite.c", [(WHOLE, """SpriteUpdateResult update_sprite_animation(ObjectSprite *sprite, u32 r3);

/* Update the animation of an object's sprite. */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header) {
    return update_sprite_animation(object_sprite(header), object_sprite_offset(header));
}

/* sprite_update(r5 = object) -> r0-r3 and the flags, as _sprite_update leaves them */
Next sprite_update(void) {
    SpriteUpdateResult update = sprite_update_frame(G(ObjectHeader, R5));
    R0 = update.r0;
    R1 = update.r1;
    R2 = update.r2;
    R3 = update.r3;
    SET_FLAGS_ADD(update.carry_overflow, update.carry_overflow);  /* C and V */
    SET_FLAGS_NZ(update.r1);
    RETURN_TO_CALLER();
}""")]),
    # a result without a struct inside it
    "QueueEightWordAlignedGFXTransfer": ("asm00_0.c", [
        ("""typedef struct {
    u32 r3;               /* r3 on return */
    AddOperands flags;    /* flag source for the adapter */
} GfxQueueResult_QueueEightWordAlignedGFXTransfer;""", """typedef struct {
    u32 r3;               /* r3 on return */
    u32 flag_a, flag_b;   /* flag source for the adapter */
} GfxQueueResult_QueueEightWordAlignedGFXTransfer;"""),
        ("""        res.r3 = A_eGfxTransferQueueCount;
        res.flags.a = count;
        res.flags.b = -GFX_QUEUE_CAPACITY_QueueEightWordAlignedGFXTransfer;
""", """        res.r3 = A_eGfxTransferQueueCount;
        res.flag_a = count;
        res.flag_b = -GFX_QUEUE_CAPACITY_QueueEightWordAlignedGFXTransfer;
"""),
        ("""    res.r3 = table_word;
    res.flags = operands_for_flags(copy_offset, (copy_type >> 30) & 1);
    return res;
}

/* Typed head of QueueEightWordAlignedGFXTransfer""", """    AddOperands flags = operands_for_flags(copy_offset, (copy_type >> 30) & 1);
    res.r3 = table_word;
    res.flag_a = flags.a;
    res.flag_b = flags.b;
    return res;
}

/* Typed head of QueueEightWordAlignedGFXTransfer"""),
        ("""= queue_eight_word_transfer(R0, R1, R2);
    R3 = res.r3;
    SET_FLAGS_ADD(res.flags.a, res.flags.b);""", """= queue_eight_word_transfer(R0, R1, R2);
    R3 = res.r3;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);"""),
        ("""= queue_gfx_transfer_QueueEightWordAlignedGFXTransfer(R0, R1, R2, R3);
    R3 = res.r3;
    SET_FLAGS_ADD(res.flags.a, res.flags.b);""", """= queue_gfx_transfer_QueueEightWordAlignedGFXTransfer(R0, R1, R2, R3);
    R3 = res.r3;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);"""),
    ]),
    # a typed function of its own: the one it used is in the part of the routine in IWRAM
    "CopyBackgroundTiles": ("asm00_0.c", [
        ("""/* CopyBackgroundTiles(j, i, which_tile_block_32x32, tile_ids, j_size, i_size): copies""",
         """static CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width, u32 height) {
    return copy_background_tiles(start_col, start_row, block_index, tile_ids_addr, width, height);
}

/* CopyBackgroundTiles(j, i, which_tile_block_32x32, tile_ids, j_size, i_size): copies"""),
        ("    CopyTilesResult copy = copy_background_tiles(R0, R1, R2, R3, R4, R5);\n    R1 = copy.row;",
         "    CopyTilesResult copy = copy_background_tile_block(R0, R1, R2, R3, R4, R5);\n    R1 = copy.row;"),
    ]),
    # the callee's r2 is the old next pointer: a parameter, and one call per adapter
    "object_freeMemory": ("asm00_1.c", [
        ("""typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_makeUnscalable_result;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result call_sprite_makeUnscalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}
""", "@<proto sprite_makeUnscalable>@;\n"),
        ("""/* object_freeMemory: r5 = battle object. The original sets r2 to the old
 * next pointer before calling sprite_makeUnscalable, which leaves r2 as it
 * found it, so r2 is written before the call. Results and flags come from
 * sprite_makeUnscalable. */
Next object_freeMemory(void) {
    R2 = unlink_battle_object(G(BattleObject, R5));
    call_sprite_makeUnscalable(R5);
""", """/* Unlink a battle object and make its sprite unscalable. The old next pointer comes back when the sprite is not scaled. */
static @<type sprite_makeUnscalable>@ release_battle_object_memory(BattleObject *obj) {
    u32 next = unlink_battle_object(obj);
    return @<sprite_makeUnscalable: (u32)(uintptr_t)obj; next>@;
}

/* object_freeMemory(r5 = battle object) -> r0-r3 and the flags, as sprite_makeUnscalable leaves them */
Next object_freeMemory(void) {
    @<type sprite_makeUnscalable>@ res = release_battle_object_memory(G(BattleObject, R5));
    R0 = res.value;
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    SET_FLAGS_ADD(res.flags_a, res.flags_b);
"""),
    ]),
    # the table as words: a parameter type every part knows
    "GetAllianceDependentPanelParamArgs": ("asm31_80EBE00.c", [
        ("""get_alliance_dependent_panel_param_args(const PanelParamPair *table, BattleObject *object) {
    PanelParamPair pair;
    pair.param = table[object->Alliance].param;
    pair.args = table[object->Alliance].args;
""", """get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object) {
    const u32 *words = &table[object->Alliance * 2];
    PanelParamPair pair;
    pair.param = words[0];
    pair.args = words[1];
"""),
        ("get_alliance_dependent_panel_param_args(G(PanelParamPair, R3), G(BattleObject, R5));",
         "get_alliance_dependent_panel_param_args(G(u32, R3), G(BattleObject, R5));"),
    ]),
}
# entries that only work together
GROUPS = [["typed_calls.h BattleObjectSpawn", "SpawnBattleObjectCommon", "object_spawnType1", "object_spawnType3", "object_spawnType4"],
          ["typed_calls.h SpriteUpdateResult", "_sprite_update", "sprite_setPalette", "sprite_update"],
          ["FreeOverworldMapObject"], ["sprite_loadAnimationData"], ["object_freeMemory"], ["QueueEightWordAlignedGFXTransfer"],
          ["CopyBackgroundTiles"], ["GetAllianceDependentPanelParamArgs"]]


def path_of(file: str) -> Path:
    return TYPES if file == "typed_calls.h" else GAME / file


def read(file: str) -> str:
    return TYPES.read_text() if path_of(file) == TYPES else cformat.read(GAME / file)


def save(file: str, text: str) -> None:
    if path_of(file) == TYPES:
        TYPES.write_text(text)
    else:
        cformat.write(GAME / file, text)


def expand(text: str, cs: dict, used: set[str]) -> str:
    """TEXT with its @<...>@ filled in from the callees' prototypes; the callees go into USED."""
    def names(c) -> tuple[str, str]:
        ret = c.prototype.split("(")[0].rsplit(" ", 1)[0].strip()
        for old, shared, _ in c.types:
            ret = shared if ret == old else ret
        return ret, c.new_name or c.typed

    def one(m: re.Match) -> str:
        word = m[1].strip()
        for k in ("proto ", "type "):
            if word.startswith(k):
                c = cs[word[len(k):]]
                used.add(c.name)
                ret, fn = names(c)
                return ret if k == "type " else f"{ret} {fn}({c.prototype.split('(', 1)[1]}"
        x, _, rest = word.partition(":")
        c = cs[x.strip()]
        used.add(c.name)
        params = [p.strip() for p in c.prototype.split("(", 1)[1].rstrip(")").split(",")]
        args = [a.strip() for a in rest.split(";")]
        if len(args) != len(params):
            raise SystemExit(f"{x}: {len(args)} values for {params}")
        out = []
        for a, p in zip(args, params):
            t = re.match(r"(?:const |volatile )*(?:struct )?(\w+) \*", p)
            out.append(a[1:] if a[0] == "=" else f"G({t[1]}, {a})" if t else a)
        return f"{names(c)[1]}({', '.join(out)})"
    return re.sub(r"@<(.+?)>@", one, text)


def part_text(name: str, text: str) -> str | None:
    m = re.search(rf"^/\* ── {re.escape(name)} ── \*/\n(.*?)(?=^/\* ── \w+ ── \*/|\Z)", text, re.M | re.S)
    return m[1].strip("\n") if m else None


def apply(write: bool = True, groups: list | None = None) -> list[str]:
    import unwrap
    done = []
    for group in GROUPS if groups is None else groups:
        todo, why = {}, ""
        for name in group:
            file, edits = EDITS[name]
            t = todo.get(file) or read(file)
            for old, new in edits:
                if old is WHOLE:
                    old = part_text(name, t)
                    if old is None or not re.search(r"register form|GUEST_CALL", old):
                        why = why or f"{name}: its part has no guest call left"
                        continue
                if t.count(old) != 1:
                    why = why or f"{name}: {t.count(old)} places have the old text `{old.strip().splitlines()[0][:70]}`"
                    continue
                t = t.replace(old, new)
            todo[file] = t
        if why:
            print("left as it is:", ", ".join(group), "|", why)
            continue
        done += group
        if not write:
            continue
        # plain edits first: a prototype that this group changes is read from the edited files
        for file, t in todo.items():
            save(file, t)
        if any("@<" in t for t in todo.values()):
            kept = {f: t for f, t in todo.items() if "@<" in t}
            stub = {f: re.sub(r"@<.*?>@", "0", t) for f, t in kept.items()}
            for f, t in stub.items():
                save(f, t)
            cs = unwrap.callees(GAME)
            for f, t in kept.items():
                save(f, t)
            used: set[str] = set()
            for f, t in kept.items():
                save(f, expand(t, cs, used))
            import layout
            files = layout.read_game(game_dir=str(GAME))
            unwrap.export(used, cs, unwrap.parts_by_file(GAME), files, {}, [], GAME)
    print("hand-written interfaces:", ", ".join(done) or "none", flush=True)
    return done


if __name__ == "__main__":
    if sys.argv[1:] == ["apply"]:
        for i in range(len(GROUPS)):        # one process each: the readers cache by file name
            subprocess.run([sys.executable, __file__, "_group", str(i)], check=True, cwd=ROOT)
    elif sys.argv[1:2] == ["_group"]:
        apply(True, [GROUPS[int(sys.argv[2])]])
    elif sys.argv[1:] == ["check"]:
        apply(False)
    else:
        raise SystemExit(__doc__)
