/*
 * overworld/object_lists.c
 * Spawns, updates and draws the three kinds of overworld objects: player, NPCs and map objects.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── SpawnOWPlayerObject ── */
#define OW_PLAYER_OBJECT_INUSE   9           /* header flags of a freshly spawned object */
#define OW_PLAYER_FIRST_SLOT_BIT 0x80000000u /* bit of slot 0 in the active-object bitfield */

/* Words of an overworld player object after its header bytes; layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u32 Param;
    u32 State;
} OWPlayerSpawnRecord;

/* Claim the first free overworld player object slot and initialize it with its
 * type, parameter word and position. Slot n is marked by bit (31 - n) of the
 * active-object bitfield. Returns NULL if the pool is full. */
OWPlayerObject *spawn_ow_player_object(u32 type, u32 x, u32 y, u32 z, u32 param, bool overflow_in) {
    u32 active = eActiveOWPlayerObjectBitfield;
    u32 slot_bit = OW_PLAYER_FIRST_SLOT_BIT;
    OWPlayerObject *object = &eOWPlayerObject;

    while (active & slot_bit) {
        slot_bit >>= 1;
        object++;
        if (object >= &eOWPlayerObjectEnd) {
            return NULL;
        }
    }

    eActiveOWPlayerObjectBitfield = active | slot_bit;

    object->Flags = OW_PLAYER_OBJECT_INUSE;
    object->Index = type;
    object->X = x;
    object->Y = y;
    object->Z = z;

    OWPlayerSpawnRecord *record = (OWPlayerSpawnRecord *)object;
    record->Param = param;
    record->State = 0; /* reset the object's state */

    return object;
}

Next SpawnOWPlayerObject(void) {
    OWPlayerObject *spawn = spawn_ow_player_object(R0, R1, R2, R3, R4, OVERFLOW_FLAG() != 0);
    R5 = (u32)(uintptr_t)spawn;
    RETURN_TO_CALLER();
}

/* ── FreeOWPlayerObject ── */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);

#define FIRST_SLOT_BIT_FreeOWPlayerObject 0x80000000u /* bit of slot 0 in the active-object bitmask */

enum {
    SLOT_BIT_COUNT = 32 /* slots from this index on have no bit in the bitmask */
};

/* Release an overworld player object: free its slot in the active-object
 * bitmask, clear its header flags and make its sprite unscalable.
 * `object` is the address of the object's header. Returns what making the
 * sprite unscalable leaves behind. */
UnscalableResult release_ow_player_object(ObjectHeader *object) {
    /* NOT LEVEL 1: the exported free_ow_player_object takes the header's address
     * as a number. This cast can only go once that prototype and its callers
     * take ObjectHeader *. */
    ObjectHeader *header = object;

    /* Slot N owns bit (31 - N); an index past the bitmask clears no bit. */
    u8 list_index = header->ListIndex;
    u32 slot_bit = list_index < SLOT_BIT_COUNT ? FIRST_SLOT_BIT_FreeOWPlayerObject >> list_index : 0;
    u32 active_objects = eActiveOWPlayerObjectBitfield & ~slot_bit;

    eActiveOWPlayerObjectBitfield = active_objects;
    header->Flags = 0;

    /* The new bitmask is the value the sprite routine can pass through. */
    return sprite_makeUnscalable_body(header, active_objects);
}

void free_ow_player_object(ObjectHeader *object) {
    release_ow_player_object(object);
}

/* FreeOWPlayerObject(r5 = player object header) */
Next FreeOWPlayerObject(void) {
    UnscalableResult res = release_ow_player_object(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── TryUpdateEachOWPlayerObject_8003BA2 ── */
GameState *update_ow_player(OWPlayerObject *player, u32 *spritePtr, u32 *scratchValue);

enum { OW_PLAYER_MAIN = 0 }; /* the only entry of off_8003B48 */

/* Update every active player object of the overworld. While the game is paused, only the objects that ask for it
 * keep going. */
void try_update_ow_players(void) {
    const OWPlayerObject *end = (const OWPlayerObject *)&eOWPlayerObjectEnd;

    for (OWPlayerObject *player = &eOWPlayerObject; player < end; player++) {
        const ObjectHeader *header = (const ObjectHeader *)player;
        u32 sprite_address, scratch = 0; /* what the update leaves: nobody needs it here */

        if (!(header->Flags & OBJECT_FLAG_ACTIVE) ||
            (eToolkit.GameStatePtr->BattlePaused && !(header->Flags & OBJECT_FLAG_PAUSE_UPDATE))) {
            continue;
        }
        if (header->Index == OW_PLAYER_MAIN) {
            update_ow_player(player, &sprite_address, &scratch);
        }
    }
}

Next TryUpdateEachOWPlayerObject_8003BA2(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    try_update_ow_players();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── owMapObject_renderAll_8003BF4 ── */
void draw_object_sprite(u8 *object, const void *position, ObjectSprite *sprite, u32 group, u32 list_bias);
u32 record_palette_count(u32 slot);

enum { OW_PLAYER_SPRITE_GROUP = 0, OW_PLAYER_LIST_BIAS = 0x60 };

/* Per-frame sprite update for the overworld object list that starts at the player: the original's list has one
 * entry, the player itself. */
void update_overworld_player_sprites(void) {
    OWPlayerObject *player = &eOWPlayerObject;

    draw_object_sprite(&player->Flags, &player->X, &player->SpriteData, OW_PLAYER_SPRITE_GROUP, OW_PLAYER_LIST_BIAS);
    record_palette_count(OW_PLAYER_SPRITE_GROUP);
}

/* owMapObject_renderAll_8003BF4() */
Next owMapObject_renderAll_8003BF4(void) {
    update_overworld_player_sprites();
    RETURN_TO_CALLER();
}

/* ── battle_resetSpritePaletteCount_8003C70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_battle_resetSpritePaletteCount_8003C70(u32 slot) {
    record_palette_count(slot);
}

/* Reset the sprite palette count for group slot 0.
 * The original calls sprite_recordPaletteCountToGroupSlot with r0 = 0. */
void reset_sprite_palette_count(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_battle_resetSpritePaletteCount_8003C70(0);
}

/* battle_resetSpritePaletteCount_8003C70(lr) -> - */
Next battle_resetSpritePaletteCount_8003C70(void) {
    reset_sprite_palette_count();
    RETURN_TO_CALLER();
}

/* ── ow_playerObjectClearWordB4_8003C7A ── */
/*
 * ow_playerObjectClearWordB4_8003C7A: Proposed name: ow_playerObject_clearSlotField_8003C7A. Clears a word field at offset 0xB4 in the
 * overworld player object slot array.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08003C7A-08003E18 THUMB, bn6f asm00_1.s:2086). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8003C7A_typed) */
static Next L_ow_playerObjectClearWordB4_8003C7A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 08003C7A: mov r0, #0 */
    r0 = 0;
    /* 08003C7C: ldr r3, off_8003C94 // =eOWPlayerObject */
    r3 = A_eOWPlayerObject;
L_08003C7E:;
    /* 08003C7E: mov r1, r3 */
    r1 = r3;
    /* 08003C80: add r1, #0x90 */
    r1 = r1 + 0x90;
    /* 08003C82: mov r2, #0 */
    r2 = 0;
    /* 08003C84: str r2, [r1,#0x24] */
    ST32(r1 + 0x24, r2);
    /* 08003C86: add r3, #0xc8 */
    r3 = r3 + 0xC8;
    /* 08003C88: add r0, #1 */
    r0 = r0 + 1;
    /* 08003C8A: cmp r0, #1 */
    if ((s32)r0 < (s32)1) {
        goto L_08003C7E;
    }
    /* 08003C8C: blt loc_8003C7E */
    /* 08003C8E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8003C7A_typed(void) {
    u32 return_address = LR;
    run(L_ow_playerObjectClearWordB4_8003C7A);
    LR = return_address;
}

/*
 * ow_playerObjectClearWordB4_8003C7A() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ow_playerObjectClearWordB4_8003C7A(void) {
    sub_8003C7A_typed();
    return DONE;
}

/* ── battleObject_projectAndQueueSprites_8003E18 ── */
void draw_object_sprite(u8 *object, const void *position, ObjectSprite *sprite, u32 group, u32 list_bias);
u32 record_palette_count(u32 slot);

enum { BATTLE_ACTOR_SPRITE_GROUP = 1, BATTLE_ACTOR_LIST_BIAS = 0x40 };

/* A battle actor, as the sprite pass sees it */
typedef struct {
    u8 Flags;
    u8 pad_01[0x33];
    s32 Position[3];
    u8 pad_40[0x50];
    ObjectSprite Sprite;
} DrawnBattleActor;

/* Sprite update pass over the battle actor list: byte_2036778 pointers at object_PtrPairs. */
void update_sprites(void) {
    u32 count = byte_2036778;

    for (u32 i = 0; i < count; i++) {
        DrawnBattleActor *actor = (DrawnBattleActor *)(uintptr_t)object_PtrPairs[i];
        draw_object_sprite(&actor->Flags, actor->Position, &actor->Sprite, BATTLE_ACTOR_SPRITE_GROUP,
                           BATTLE_ACTOR_LIST_BIAS);
    }
    record_palette_count(BATTLE_ACTOR_SPRITE_GROUP);
}

/* battleObject_projectAndQueueSprites_8003E18() */
Next battleObject_projectAndQueueSprites_8003E18(void) {
    update_sprites();
    RETURN_TO_CALLER();
}

/* ── scene_perFrame_paletteGroupRecordInit_8003E98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_scene_perFrame_paletteGroupRecordInit_8003E98(
    u32 slot) {
    record_palette_count(slot);
}

/* Record the current sprite palette count in group slot 1 for this frame. */
void init_frame_palette_group_record(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_scene_perFrame_paletteGroupRecordInit_8003E98(1);
}

Next scene_perFrame_paletteGroupRecordInit_8003E98(void) {
    init_frame_palette_group_record();
    RETURN_TO_CALLER();
}

/* ── battle_renderObjectSprites_8004218 ── */
void draw_object_sprite(u8 *object, const void *position, ObjectSprite *sprite, u32 group, u32 list_bias);
u32 record_palette_count(u32 slot);

enum { BATTLE_OBJECT_SPRITE_GROUP = 3, BATTLE_OBJECT_LIST_BIAS = 0x40 };

/* A battle object, as the sprite pass sees it */
typedef struct {
    u8 Flags;
    u8 pad_01[0x33];
    s32 Position[3];
    u8 pad_40[0x50];
    ObjectSprite Sprite;
} DrawnBattleObject;

/* Render every battle object in the list, then record the palette count of their sprite group. */
void render_object_sprites(void) {
    u32 count = dword_203CA7C;

    for (u32 i = 0; i < count; i++) {
        DrawnBattleObject *object = (DrawnBattleObject *)(uintptr_t)dword_203A010[i];
        draw_object_sprite(&object->Flags, object->Position, &object->Sprite, BATTLE_OBJECT_SPRITE_GROUP,
                           BATTLE_OBJECT_LIST_BIAS);
    }
    record_palette_count(BATTLE_OBJECT_SPRITE_GROUP);
}

/* battle_renderObjectSprites_8004218() */
Next battle_renderObjectSprites_8004218(void) {
    render_object_sprites();
    RETURN_TO_CALLER();
}

/* ── sprite_finalizeBattleSpriteGroupQueue_8004298 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_sprite_finalizeBattleSpriteGroupQueue_8004298(
    u32 slot) {
    record_palette_count(slot);
}

/* Byte slot of the battle sprite group's palette count in the per-group counter array. */
enum { BATTLE_GROUP_PALETTE_COUNT_SLOT = 3 };

/* Queues the battle sprite group's palette count into its slot and finishes the queue. */
void finalize_battle_sprite_group_queue(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_sprite_finalizeBattleSpriteGroupQueue_8004298(
        BATTLE_GROUP_PALETTE_COUNT_SLOT);
}

/* sprite_finalizeBattleSpriteGroupQueue_8004298: 08004298-080042A6 THUMB
 *   inputs:  lr
 *   outputs: -
 *   clobbers: nz r0 r1 r2 lr
 *   preserved: - */
Next sprite_finalizeBattleSpriteGroupQueue_8004298(void) {
    finalize_battle_sprite_group_queue();
    RETURN_TO_CALLER();
}

/* ── sub_80042A6 ── */
/* One battle-object slot, 0xD8 bytes; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xB4];
    u32 unk_B4;
    u8 pad_B8[0x20];
} BattleObjectSlot;

enum { BATTLE_OBJECT_SLOT_COUNT = 0x20 };

/* Clear the 0xB4 word of the battle-object slots from index `index` up to the last one,
 * `slot` pointing at the first of them. Always clears at least one slot. */
static void clear_battle_object_field(u32 index, BattleObjectSlot *slot) {
    do {
        slot->unk_B4 = 0;
        slot++;
        index++;
    } while ((s32)index < BATTLE_OBJECT_SLOT_COUNT);
}

/* sub_80042A6(r0 = first slot index, r3 = first slot) -> no outputs */
Next sub_80042A6(void) {
    clear_battle_object_field(R0, G(BattleObjectSlot, R3));
    RETURN_TO_CALLER();
}

/* ── battle_updateSprites_8004510 ── */
void draw_object_sprite(u8 *object, const void *position, ObjectSprite *sprite, u32 group, u32 list_bias);
u32 record_palette_count(u32 slot);

enum { BATTLE_EFFECT_SPRITE_GROUP = 4, BATTLE_EFFECT_LIST_BIAS = 0x40 };

/* A battle effect, as the sprite pass sees it */
typedef struct {
    u8 Flags;
    u8 pad_01[0x33];
    s32 Position[3];
    u8 pad_40[0x40];
    ObjectSprite Sprite;
} DrawnBattleEffect;

/* Render every battle effect in the list, then record the palette count of their sprite group. */
void update_battle_sprites(void) {
    u32 count = byte_2036830;

    for (u32 i = 0; i < count; i++) {
        DrawnBattleEffect *effect = (DrawnBattleEffect *)(uintptr_t)byte_203F750[i];
        draw_object_sprite(&effect->Flags, effect->Position, &effect->Sprite, BATTLE_EFFECT_SPRITE_GROUP,
                           BATTLE_EFFECT_LIST_BIAS);
    }
    record_palette_count(BATTLE_EFFECT_SPRITE_GROUP);
}

/* battle_updateSprites_8004510() */
Next battle_updateSprites_8004510(void) {
    update_battle_sprites();
    RETURN_TO_CALLER();
}

/* ── sprite_finishGroup_8004590 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_sprite_finishGroup_8004590(u32 slot) {
    record_palette_count(slot);
}

/* Slot argument that sprite_finishGroup passes to the record routine. */
#define FINISH_GROUP_SLOT 4

/* Record the finished palette count for the group slot. */
void finish_sprite_group(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_sprite_finishGroup_8004590(FINISH_GROUP_SLOT);
}

/* sprite_finishGroup_8004590(lr = return address) -> - */
Next sprite_finishGroup_8004590(void) {
    finish_sprite_group();
    RETURN_TO_CALLER();
}

/* ── dead_800459A ── */
/*
 * dead_800459A: Clears one word at offset 0xA4 in each of the 32 entries of the eT4BattleObject0 table, which
 * looks like a battle object reset loop.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800459A-080045C0 THUMB, bn6f asm00_1.s:2877). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_800459A_typed) */
static Next L_dead_800459A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 0800459A: mov r0, #0 */
    r0 = 0;
    /* 0800459C: ldr r3, off_80045B0 // =eT4BattleObject0 */
    r3 = A_eT4BattleObject0;
L_0800459E:;
    /* 0800459E: mov r1, r3 */
    r1 = r3;
    /* 080045A0: add r1, #0x80 */
    r1 = r1 + 0x80;
    /* 080045A2: mov r2, #0 */
    r2 = 0;
    /* 080045A4: str r2, [r1,#0x24] */
    ST32(r1 + 0x24, r2);
    /* 080045A6: add r3, #0xc8 */
    r3 = r3 + 0xC8;
    /* 080045A8: add r0, #1 */
    r0 = r0 + 1;
    /* 080045AA: cmp r0, #0x20 */
    if ((s32)r0 < (s32)0x20) {
        goto L_0800459E;
    }
    /* 080045AC: blt loc_800459E */
    /* 080045AE: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void dead_800459A_typed(void) {
    u32 return_address = LR;
    run(L_dead_800459A);
    LR = return_address;
}

/*
 * dead_800459A() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_800459A(void) {
    dead_800459A_typed();
    return DONE;
}

/* ── SpawnOverworldNPCObject ── */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_SpawnOverworldNPCObject(u32 address, u32 byte_count) {
    zero_fill_by_word(address, byte_count);
}

#define FIRST_SLOT_BIT_SpawnOverworldNPCObject 0x80000000u /* slot 0 owns the top bit of the active bitfield */

enum {
    NPC_CLEAR_BYTES = 0x9C /* bytes wiped from the movement word onward */
};

/* Claim the first free slot in the overworld NPC table (one bit per object in
 * eActiveOverworldNPCObjectsBitfield, scanned from slot 0 = top bit), clear the
 * object's state and fill in its placement: index, x, y, z and the movement
 * word (speed/timer bytes). Returns the claimed object's address, or 0 when
 * every slot is already in use. */
OverworldNPCObject *spawn_overworld_npc(u32 index, u32 x, u32 y, u32 z, u32 movement) {
    u32 active = eActiveOverworldNPCObjectsBitfield;
    u32 slotBit = FIRST_SLOT_BIT_SpawnOverworldNPCObject;
    OverworldNPCObject *npc = &eOverworldNPCObject0;

    while (active & slotBit) { /* skip objects that are spawned */
        slotBit >>= 1;
        npc++;
        if (npc >= byte_2006530) { /* walked past the table: it is full */
            return NULL;
        }
    }

    eActiveOverworldNPCObjectsBitfield = active | slotBit;

    /* wipe everything from the movement byte to the end of the object,
     * then fill in the header and the placement fields */
    call_zero_fill_by_word_SpawnOverworldNPCObject((uintptr_t)&npc->MovementSpeed_MovementTimer_Undetected_06_Unk_07,
                                                   NPC_CLEAR_BYTES);
    npc->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_STOP_SPRITE_UPDATE;
    npc->Index = index;
    /* each coordinate is stored as a whole word */
    *(u32 *)&npc->X = x;
    *(u32 *)&npc->Y = y;
    *(u32 *)&npc->Z = z;
    npc->MovementSpeed_MovementTimer_Undetected_06_Unk_07 = movement;
    return npc;
}

/* SpawnOverworldNPCObject(r0 = index, r1 = x, r2 = y, r3 = z, r4 = movement)
 * -> r5 = new object (0 if the table is full); r0-r4 come back unchanged. */
Next SpawnOverworldNPCObject(void) {
    u32 index = R0, x = R1, y = R2, z = R3, movement = R4;
    R5 = (u32)(uintptr_t)spawn_overworld_npc(index, x, y, z, movement);
    R0 = index, R1 = x, R2 = y, R3 = z; /* r0-r3 die in ZeroFillByWord, r4 survives it */
    RETURN_TO_CALLER();
}

/* ── FreeOverworldNPCObject ── */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);

enum {
    NPC_BITFIELD_FIRST = 0x80000000, /* bit of list index 0; the later ones follow downwards */
    NPC_BITFIELD_BITS = 32
};

/* Free an overworld NPC object: clear its bit in the active-NPC bitfield (an index past the
 * bitfield clears none), mark its slot free and take its sprite's scale away. */
UnscalableResult free_overworld_npc_object_FreeOverworldNPCObject(OverworldNPCObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    u32 slot_bit = 0;

    if (header->ListIndex < NPC_BITFIELD_BITS) {
        slot_bit = NPC_BITFIELD_FIRST >> header->ListIndex;
    }
    eActiveOverworldNPCObjectsBitfield &= ~slot_bit;
    header->Flags = 0;
    return sprite_makeUnscalable_body(header, eActiveOverworldNPCObjectsBitfield);
}

/* FreeOverworldNPCObject(r5 = object) */
Next FreeOverworldNPCObject(void) {
    UnscalableResult freed = free_overworld_npc_object_FreeOverworldNPCObject(G(OverworldNPCObject, R5));
    R2 = freed.flag_word;
    R3 = freed.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── TryUpdateEachOverworldNPCObject_800461E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3;
    bool z, n, v;
} call_TestEventFlagFromImmediate_result_TryUpdateEachOverworldNPCObject_800461E;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_TryUpdateEachOverworldNPCObject_800461E
call_TestEventFlagFromImmediate_TryUpdateEachOverworldNPCObject_800461E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_TryUpdateEachOverworldNPCObject_800461E){
        R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG()};
}

/* register form: the NPC update handler is reached through a jump table and takes
 * the object in r5 (and the game state in r7). A handler may overwrite the
 * registers this function has to preserve, so they are saved around the call. */
static void run_npc_handler(u32 handler, u32 table_offset, u32 npc, u32 game_state) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    R0 = handler;
    R1 = table_offset;
    R5 = npc;
    R7 = game_state;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

/* Run the update handler of every active overworld NPC. Nothing is updated while
 * NPC objects are disabled by their event flag. While battle-paused, only NPCs
 * marked to update during a pause are run. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_overworld_npcs(u32 entry_r2) {
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    if (!call_TestEventFlagFromImmediate_TryUpdateEachOverworldNPCObject_800461E(EVENT_NPC_OBJECTS_DISABLED >> 8,
                                                                                 EVENT_NPC_OBJECTS_DISABLED & 0xFF)
             .z) {
        return;
    }

    for (u32 npc = A_eOverworldNPCObjects; npc < A_byte_2006530; npc += oOverworldNPCObject_Size) {
        u32 flags = LD8(npc + oObjectHeader_Flags);
        if (!(flags & OBJECT_FLAG_ACTIVE)) {
            continue;
        }

        u32 game_state = LD32(A_eToolkit + oToolkit_GameStatePtr);
        if (LD8(game_state + oGameState_BattlePaused) && !(flags & OBJECT_FLAG_PAUSE_UPDATE)) {
            continue;
        }

        /* the byte after the flags is the object's index into the handler table */
        u32 table_offset = LD8(npc + 1) << 2;
        u32 handler = LD32(A_off_80045BC + table_offset);
        run_npc_handler(handler, table_offset, npc, game_state);
    }
}

Next TryUpdateEachOverworldNPCObject_800461E(void) {
    update_overworld_npcs(R2);
    RETURN_TO_CALLER();
}

/* ── npc_drawSprites_800467C ── */
void draw_object_sprite(u8 *object, const void *position, ObjectSprite *sprite, u32 group, u32 list_bias);
u32 record_palette_count(u32 slot);

enum { NPC_DRAW_SLOTS = 16, NPC_SPRITE_GROUP = 2, NPC_LIST_BIAS = 0x60 };

/* Draw the overworld NPCs, then record the palette count of their sprite group. */
void draw_npc_sprites(void) {
    OverworldNPCObject *npc = (OverworldNPCObject *)eOverworldNPCObjects;

    for (u32 slot = 0; slot < NPC_DRAW_SLOTS; slot++, npc++) {
        draw_object_sprite(&npc->Flags, &npc->X, &npc->SpriteData, NPC_SPRITE_GROUP, NPC_LIST_BIAS);
    }
    record_palette_count(NPC_SPRITE_GROUP);
}

/* npc_drawSprites_800467C() */
Next npc_drawSprites_800467C(void) {
    draw_npc_sprites();
    RETURN_TO_CALLER();
}

/* ── gameMode_switchToMode2_80046F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0_gameMode_switchToMode2_80046F8(u32 slot) {
    record_palette_count(slot);
}

/* Index of the palette-count group slot that the mode 2 switch records into. */
enum { PALETTE_GROUP_SLOT_MODE2 = 2 };

/* Switch the game to mode 2 by recording the palette count into its group slot. */
void switch_to_mode2(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0_gameMode_switchToMode2_80046F8(PALETTE_GROUP_SLOT_MODE2);
}

/* gameMode_switchToMode2_80046F8: inputs lr, no outputs */
Next gameMode_switchToMode2_80046F8(void) {
    switch_to_mode2();
    RETURN_TO_CALLER();
}

/* ── npc_clearOverworldNpcStateWord_8004702 ── */
/* ---------------------------------------------------------------------------
 * npc_clearOverworldNpcStateWord_8004702 — reset one state word of every overworld NPC object.
 *
 * Walks the fixed slots of the overworld NPC object table and clears the
 * active/behavior word (slot + 0xC4) of each one, before the overworld map
 * is (re)loaded. The per-slot base used for the store is slot + 0xA0.
 * ------------------------------------------------------------------------- */

enum {
    NPC_SLOT_COUNT = 16,
    NPC_SLOT_WORDS = 0xD8 / 4,        /* one overworld NPC object: 54 u32 words */
    NPC_SLOT_BASE_WORD = 0xA0 / 4,    /* word index of the per-slot base (slot + 0xA0) */
    NPC_ACTIVE_WORD_DELTA = 0x24 / 4, /* active word lies this many words past that base */
};

/* Values the typed worker hands back to the adapter. */

/* Clear the active/behavior word of all NPC_SLOT_COUNT overworld NPC slots. */
NpcResetResult clear_overworld_npc_active_words(void) {
    u32 tableBase = A_eOverworldNPCObjects;
    u32 lastSlotBaseWord = 0;

    for (u32 slot = 0; slot < NPC_SLOT_COUNT; slot++) {
        u32 slotFirstWord = slot * NPC_SLOT_WORDS;

        lastSlotBaseWord = slotFirstWord + NPC_SLOT_BASE_WORD;
        eOverworldNPCObjects[lastSlotBaseWord + NPC_ACTIVE_WORD_DELTA] = 0; /* clear active word */
    }

    NpcResetResult result;
    result.count = NPC_SLOT_COUNT;
    result.lastSlotBaseAddr = tableBase + lastSlotBaseWord * sizeof(u32);
    result.storedValue = 0;
    result.tableEnd = tableBase + NPC_SLOT_COUNT * NPC_SLOT_WORDS * sizeof(u32);
    return result;
}

/* npc_clearOverworldNpcStateWord_8004702() -> r0, r1, r3 */
Next npc_clearOverworldNpcStateWord_8004702(void) {
    NpcResetResult result = clear_overworld_npc_active_words();

    R0 = result.count;
    R1 = result.lastSlotBaseAddr;
    R3 = result.tableEnd;

    /* The loop's final compare of the count against the slot count sets the flags. */
    RETURN_TO_CALLER();
}

/* ── SpawnOverworldMapObject ── */

static const u32 FIRST_MAP_OBJECT_SLOT_MASK = 0x80000000u;
static const u32 MAP_SPAWN_OVERFLOW_ADDEND = 0x7FFFFFFFu;
static const u32 MAP_SPAWN_CARRY_ADDEND = 0xFFFFFFFFu;

/* Claim the first free overworld map object slot and initialize it. */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn) {
    MapObjectSpawn result;
    u32 slotMask = FIRST_MAP_OBJECT_SLOT_MASK;

    for (u32 slot = 0; slot < NUM_OVERWORLD_MAP_OBJECTS; slot++) {
        u32 *activeWord = &eActiveOverworldMapObjectsBitfield[slot >> 5];
        u32 activeBits = *activeWord;

        if ((activeBits & slotMask) == 0) {
            Rec_eOverworldMapObjects *record = &eOverworldMapObjects[slot];
            OverworldMapObject *object = (OverworldMapObject *)record;
            bool preserveOverflow = slot == 0 && overflowIn;

            *activeWord = activeBits | slotMask;
            object->Flags = OBJECT_FLAG_STOP_SPRITE_UPDATE | OBJECT_FLAG_ACTIVE;
            object->Index = index;
            object->X = x;
            object->Y = y;
            object->Z = z;
            object->SpawnParams = objectId;
            object->ObjectPtr = 0;

            result.resultIndex = 0;
            result.object = record;
            /* Only the first slot preserves incoming overflow. */
            result.flagAddendA = preserveOverflow ? MAP_SPAWN_OVERFLOW_ADDEND : 0;
            result.flagAddendB = preserveOverflow ? 1 : 0;
            return result;
        }

        /* Slots run from the high bit to the low bit of each word. */
        slotMask = (slotMask >> 1) | (slotMask << 31);
    }

    /* The pool is full. Return the original index and set carry. */
    result.resultIndex = index;
    result.object = 0;
    result.flagAddendA = MAP_SPAWN_CARRY_ADDEND;
    result.flagAddendB = 1;
    return result;
}

/* SpawnOverworldMapObject(r0 = index, r1 = x, r2 = y, r3 = z, r4 = object ID) -> r5 = object */
Next SpawnOverworldMapObject(void) {
    MapObjectSpawn spawn = spawn_overworld_map_object(R0, R1, R2, R3, R4, OVERFLOW_FLAG());
    R5 = (u32)(uintptr_t)spawn.object;
    RETURN_TO_CALLER();
}

/* ── map_allocObject_8004822 ── */
/* Allocate an overworld map object: scan the 56-slot pool from slot 55 down to 0
 * for a slot whose bit is clear in eActiveOverworldMapObjectsBitfield.  If one
 * is found, claim the bit, initialise the object and return its address.  If
 * every slot is taken, return 0.
 *
 * The header (flags, index, parameter word, state word) matches the battle
 * object layout.  The three words after it are taken to be the map position.
 * All values stored are the caller's originals. */
enum { LAST_MAP_OBJECT_SLOT = 55, SLOT_BIT_INDEX_MASK = 31 };

#define FIRST_SLOT_BIT_map_allocObject_8004822 0x80000000u

/* Overworld map object, layout as this function uses it (one 0x78-byte pool slot). */
typedef struct {
    u8 Flags; /* 0x00 */
    u8 Index; /* 0x01 */
    u8 pad_02[2];
    u32 Params;    /* 0x04 */
    u32 StateWord; /* 0x08 */
    u32 PosX;      /* 0x0C */
    u32 PosY;      /* 0x10 */
    u32 PosZ;      /* 0x14 */
    u8 pad_18[0x60];
} MapObjectRecord;

u32 alloc_overworld_map_object(u32 object_index, u32 pos_x, u32 pos_y, u32 pos_z, u32 param) {
    for (s32 slot = LAST_MAP_OBJECT_SLOT; slot >= 0; slot--) {
        u32 slot_mask = FIRST_SLOT_BIT_map_allocObject_8004822 >> (slot & SLOT_BIT_INDEX_MASK);
        s32 word_index = slot >> 5;
        u32 used_slots = eActiveOverworldMapObjectsBitfield[word_index];

        if ((used_slots & slot_mask) == 0) {
            /* Claim the slot */
            eActiveOverworldMapObjectsBitfield[word_index] = used_slots | slot_mask;

            /* Slot 55 is the anchor; each lower slot is one object earlier */
            MapObjectRecord *object = (MapObjectRecord *)&eOverworldMapObject55 - (LAST_MAP_OBJECT_SLOT - slot);

            object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_STOP_SPRITE_UPDATE;
            object->Index = object_index;
            object->Params = param;
            object->StateWord = 0;
            object->PosX = pos_x;
            object->PosY = pos_y;
            object->PosZ = pos_z;
            return (uintptr_t)object;
        }
    }

    return 0;
}

/* map_allocObject_8004822(r0..r4 = init data) -> r5 = object address or 0 */
Next map_allocObject_8004822(void) {
    R5 = alloc_overworld_map_object(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── sub_8004864 ── */
/*
 * sub_8004864: Proposed name: ow_allocMapObjectSlot_8004864. Finds a free overworld map object slot in the
 * active bitfield, claims it, and initializes its fields.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08004864-080048B2
 * THUMB, bn6f asm00_1.s:3322). Contract: inputs r0 r1 r2 r3 r4 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8004864_typed) */
static Next L_sub_8004864(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR, c = cpu.c;
    /* 08004864: push {r0-r4,r6,lr} */
    {
        u32 a = SP - 28;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r3);
        ST32(a + 16, r4);
        ST32(a + 20, r6);
        ST32(a + 24, lr);
    }
    /* 08004866: mov r1, #0x80 */
    r1 = 0x80;
    /* 08004868: lsl r1, r1, #0x18 */
    {
        u32 t = (r1 << 24);
        c = ((r1 >> 8) & 1);
        r1 = t;
    }
    /* 0800486A: mov r6, #0x1f */
    r6 = 0x1F;
    /* 0800486C: and r6, r5 */
    r6 = r6 & r5;
    /* 0800486E: lsr r1, r6 */
    r1 = LSR_REG(r1, (r6 & 0xFF));
    /* 08004870: mov r6, r5 */
    r6 = r5;
    /* 08004872: ldr r5, off_80049D4 // =eOverworldMapObjects */
    r5 = A_eOverworldMapObjects;
    /* 08004874: mov r3, #0x78 */
    r3 = 0x78;
    /* 08004876: mul r3, r6 */
    r3 = r3 * r6;
    /* 08004878: add r5, r5, r3 */
    r5 = r5 + r3;
L_0800487A:;
    /* 0800487A: ldr r0, off_80049D0 // =eActiveOverworldMapObjectsBitfield */
    r0 = A_eActiveOverworldMapObjectsBitfield;
    /* 0800487C: lsr r3, r6, #5 */
    r3 = (r6 >> 5);
    /* 0800487E: lsl r3, r3, #2 */
    {
        u32 t = (r3 << 2);
        c = ((r3 >> 30) & 1);
        r3 = t;
    }
    /* 08004880: ldr r2, [r0,r3] */
    r2 = LD32(r0 + r3);
    /* 08004882: tst r2, r1 */
    if ((r2 & r1) == 0) {
        goto L_08004894;
    }
    /* 08004884: beq loc_8004894 */
    /* 08004886: mov r2, #1 */
    r2 = 1;
    /* 08004888: ror r1, r2 */
    r1 = ROR_REG(r1, (r2 & 0xFF));
    /* 0800488A: add r5, #0x78 */
    r5 = r5 + 0x78;
    /* 0800488C: add r6, #1 */
    r6 = r6 + 1;
    /* 0800488E: cmp r6, #0x38 */
    if ((s32)r6 >= (s32)0x38) {
        goto L_080048AE;
    }
    /* 08004890: bge loc_80048AE */
    /* 08004892: b loc_800487A */
    goto L_0800487A;
L_08004894:;
    /* 08004894: orr r2, r1 */
    r2 = r2 | r1;
    /* 08004896: str r2, [r0,r3] */
    ST32(r0 + r3, r2);
    /* 08004898: mov r0, #9 */
    r0 = 9;
    /* 0800489A: strb r0, [r5] */
    ST8(r5, r0);
    /* 0800489C: pop {r0-r4,r6} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        r3 = LD32(a + 12);
        r4 = LD32(a + 16);
        r6 = LD32(a + 20);
        SP = a + 24;
    }
    /* 0800489E: strb r0, [r5,#1] */
    ST8(r5 + 1, r0);
    /* 080048A0: str r1, [r5,#0xc] */
    ST32(r5 + 0xC, r1);
    /* 080048A2: str r2, [r5,#0x10] */
    ST32(r5 + 0x10, r2);
    /* 080048A4: str r3, [r5,#0x14] */
    ST32(r5 + 0x14, r3);
    /* 080048A6: str r4, [r5,#4] */
    ST32(r5 + 4, r4);
    /* 080048A8: mov r0, #0 */
    r0 = 0;
    /* 080048AA: str r0, [r5,#8] */
    ST32(r5 + 8, r0);
    /* 080048AC: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080048AE:;
    /* 080048AE: mov r5, #0 */
    r5 = 0;
    /* 080048B0: pop {r0-r4,r6,pc} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        r3 = LD32(a + 12);
        r4 = LD32(a + 16);
        r6 = LD32(a + 20);
        u32 t = LD32(a + 24);
        SP = a + 28;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8004864_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8004864);
    LR = return_address;
}

/*
 * sub_8004864(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next sub_8004864(void) {
    sub_8004864_typed(R0, R1, R2, R3, R4, R5);
    return DONE;
}

/* ── FreeOverworldMapObject ── */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);

#define FIRST_SLOT_BIT_FreeOverworldMapObject 0x80000000u /* slot 0 of a bitfield word is its top bit */

enum {
    SLOTS_PER_WORD = 32 /* slots covered by each word of the active-objects bitfield */
};

/* Free an overworld map object's slot: clear its bit in the active-objects
 * bitfield (indexed by ListIndex), zero the object's flags to mark the slot free,
 * then make its sprite unscalable. */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object) {
    ObjectHeader *header = object;
    u32 list_index = header->ListIndex;
    u32 slot_bit = FIRST_SLOT_BIT_FreeOverworldMapObject >> (list_index % SLOTS_PER_WORD);

    eActiveOverworldMapObjectsBitfield[list_index / SLOTS_PER_WORD] &= ~slot_bit;

    header->Flags = 0;

    /* The bitfield's address is passed through: it is returned when the sprite is not scaled. */
    return sprite_makeUnscalable_body(header, A_eActiveOverworldMapObjectsBitfield);
}

Next FreeOverworldMapObject(void) {
    UnscalableResult res = free_overworld_map_object_FreeOverworldMapObject(G(ObjectHeader, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── TryUpdateEachOverworldMapObject_80048D2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 flag_value;
    bool z, n, v;
} call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG()};
}

/* EVENT_NON_NPC_ANIMATION_LOCKED, given as two bytes */
enum { NON_NPC_ANIMATION_LOCKED_FLAG_HI = 0x17, NON_NPC_ANIMATION_LOCKED_FLAG_LO = 2 };

/* Run one map object's update routine. The routine takes the object in r5 and
 * the game state in r7.
 * Returns r5 as the routine leaves it, which the caller's loop continues from.
 *
 * register form: the routine takes its arguments in r5/r7 and may overwrite
 * r4-r9 and r12, which this function's callers expect to be preserved. */
static ObjectHeader *run_map_object_update(u32 handler, u32 type_offset, u32 object, u32 game_state) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    R0 = handler;
    R1 = type_offset;
    R5 = object;
    R7 = game_state;
    GUEST_CALL_ADDR(handler);
    ObjectHeader *object_after = G(ObjectHeader, R5);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    return object_after;
}

/* Update every active overworld map object, unless non-NPC animation is locked.
 * While the game is paused, only objects flagged to keep updating are run. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_overworld_map_objects(u32 entry_r2) {
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    /* EVENT_NON_NPC_ANIMATION_LOCKED: Z clear when the flag is set */
    if (!call_TestEventFlagFromImmediate(NON_NPC_ANIMATION_LOCKED_FLAG_HI, NON_NPC_ANIMATION_LOCKED_FLAG_LO).z) {
        return;
    }

    ObjectHeader *object = (ObjectHeader *)(uintptr_t)A_eOverworldMapObjects;
    do {
        u32 flags = object->Flags;

        if (flags & OBJECT_FLAG_ACTIVE) {
            GameState *game_state = eToolkit.GameStatePtr;
            bool paused = game_state->BattlePaused != 0;

            if (!paused || (flags & OBJECT_FLAG_PAUSE_UPDATE)) {
                /* dispatch on the object's type byte */
                u32 type_offset = (u32)object->Index << 2;
                /* Overworld map object update jump table (ROM) */
                u32 handler =
                    OverworldMapObjectUpdateJumptable[type_offset / sizeof(*OverworldMapObjectUpdateJumptable)];

                object = (ObjectHeader *)(uintptr_t)run_map_object_update(handler, type_offset, (u32)(uintptr_t)object,
                                                                          (u32)(uintptr_t)game_state);
            }
        }

        object = (ObjectHeader *)((u8 *)object + sizeof(OverworldMapObject));
    } while ((s32)(uintptr_t)object < (s32)A_dword_2013920); /* end of the object array */
}

/* TryUpdateEachOverworldMapObject_80048D2() */
Next TryUpdateEachOverworldMapObject_80048D2(void) {
    update_overworld_map_objects(R2);
    RETURN_TO_CALLER();
}

/* ── owMapObject_queueSprites_8004934 ── */
void draw_object_sprite(u8 *object, const void *position, ObjectSprite *sprite, u32 group, u32 list_bias);
u32 record_palette_count(u32 slot);

enum { OW_MAP_OBJECT_COUNT = 56, OW_MAP_OBJECT_SPRITE_GROUP = 5, OW_MAP_OBJECT_LIST_BIAS = 0x60 };

/* Draw the overworld map objects, then record the palette count of their sprite group. */
void queue_overworld_map_object_sprites(void) {
    OverworldMapObject *object = (OverworldMapObject *)eOverworldMapObjects;

    for (u32 i = 0; i < OW_MAP_OBJECT_COUNT; i++, object++) {
        draw_object_sprite(&object->Flags, &object->X, &object->SpriteData, OW_MAP_OBJECT_SPRITE_GROUP,
                           OW_MAP_OBJECT_LIST_BIAS);
    }
    record_palette_count(OW_MAP_OBJECT_SPRITE_GROUP);
}

/* owMapObject_queueSprites_8004934() */
Next owMapObject_queueSprites_8004934(void) {
    queue_overworld_map_object_sprites();
    RETURN_TO_CALLER();
}

/* ── battleObject_finishQueuedSpriteGroup_80049B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_palette_count(u32 slot);
/* generated wrapper: sprite_recordPaletteCountToGroupSlot_80028C0 calls its typed function record_palette_count directly (C values, no guest registers) */
static inline void call_sprite_recordPaletteCountToGroupSlot_80028C0(u32 slot) {
    record_palette_count(slot);
}

/* Index of the per-group palette count slot that a finished queued sprite group records into. */
enum { PALETTE_COUNT_SLOT_QUEUED_GROUP = 5 };

/* Finishes a queued sprite group by recording its palette count in group slot 5.
 * The result is left in r2 by the callee, so the adapter writes nothing itself. */
void finish_queued_sprite_group(void) {
    call_sprite_recordPaletteCountToGroupSlot_80028C0(PALETTE_COUNT_SLOT_QUEUED_GROUP);
}

/* battleObject_finishQueuedSpriteGroup_80049B0(lr) */
Next battleObject_finishQueuedSpriteGroup_80049B0(void) {
    finish_queued_sprite_group();
    RETURN_TO_CALLER();
}

/* ── ow_clearMapObjectsField64 ── */
/*
 * ow_clearMapObjectsField64: Clears the word at offset 0x64 of all 56 overworld map objects (likely a
 * per-object counter/timer reset).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080049BA-080049E0
 * THUMB, bn6f asm00_1.s:3550). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_clearMapObjectsField64_typed) */
static Next L_ow_clearMapObjectsField64(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 080049BA: mov r0, #0 */
    r0 = 0;
    /* 080049BC: ldr r3, off_80049D4 // =eOverworldMapObjects */
    r3 = A_eOverworldMapObjects;
L_080049BE:;
    /* 080049BE: mov r1, r3 */
    r1 = r3;
    /* 080049C0: add r1, #0x40 */
    r1 = r1 + 0x40;
    /* 080049C2: mov r2, #0 */
    r2 = 0;
    /* 080049C4: str r2, [r1,#0x24] */
    ST32(r1 + 0x24, r2);
    /* 080049C6: add r3, #0x78 */
    r3 = r3 + 0x78;
    /* 080049C8: add r0, #1 */
    r0 = r0 + 1;
    /* 080049CA: cmp r0, #0x38 */
    if ((s32)r0 < (s32)0x38) {
        goto L_080049BE;
    }
    /* 080049CC: blt loc_80049BE */
    /* 080049CE: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void ow_clearMapObjectsField64_typed(void) {
    u32 return_address = LR;
    run(L_ow_clearMapObjectsField64);
    LR = return_address;
}

/*
 * ow_clearMapObjectsField64() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ow_clearMapObjectsField64(void) {
    ow_clearMapObjectsField64_typed();
    return DONE;
}

/* ── init_zeroWorkBuffer ── */
/*
 * init_zeroWorkBuffer: Zero-fills a 0x400-byte work buffer and publishes its address through a global pointer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080049E0-080049F8
 * THUMB, bn6f asm00_1.s:3580). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is init_zeroWorkBuffer_typed) */
static Next L_init_zeroWorkBuffer(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080049E0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080049E2: ldr r0, off_8004D2C // =byte_2006848 */
    r0 = A_byte_2006848;
    /* 080049E4: ldr r1, off_80049F4 // =0x400 */
    r1 = 0x400;
    /* 080049E6: bl ZeroFillByEightWords // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        LR = (u32)0x80049EA | 1u;
        CALL_LEAF(ZeroFillByEightWords, 0x80049EA);
        lr = LR;
        RET_ASSERT(0x80049EA);
    }
    /* 080049EA: ldr r0, off_8004D28 // =tileStreamCursor */
    r0 = A_tileStreamCursor;
    /* 080049EC: ldr r1, off_8004D2C // =byte_2006848 */
    r1 = A_byte_2006848;
    /* 080049EE: str r1, [r0] */
    ST32(r0, r1);
    /* 080049F0: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void init_zeroWorkBuffer_typed(void) {
    u32 return_address = LR;
    run(L_init_zeroWorkBuffer);
    LR = return_address;
}

/*
 * init_zeroWorkBuffer() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next init_zeroWorkBuffer(void) {
    init_zeroWorkBuffer_typed();
    return DONE;
}

/* ── sub_80049F8_emptyStub_80049F8 ── */
/*
 * sub_80049F8_emptyStub_80049F8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080049F8-080049FC
 * THUMB, bn6f asm00_1.s:3597). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80049F8_typed) */
static Next L_sub_80049F8_emptyStub_80049F8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 080049F8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080049FA: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80049F8_typed(void) {
    u32 return_address = LR;
    run(L_sub_80049F8_emptyStub_80049F8);
    LR = return_address;
}

/*
 * sub_80049F8_emptyStub_80049F8() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80049F8_emptyStub_80049F8(void) {
    sub_80049F8_typed();
    return DONE;
}
