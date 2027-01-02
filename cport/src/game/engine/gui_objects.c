/*
 * engine/gui_objects.c
 * The list of 15 menu sprite objects: spawn, update, draw and clear.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── entity_runStateHandler_8046450 ── */
enum {
    INSERT_KIND_TABLE = 1, /* the only kind: a text chosen by a table */
    INSERT_COMMAND_SIZE = 3
};

/* The insert command: the text goes on in a copy of another text, chosen by the command. */
const u8 *text_insert(const u8 *command) {
    const TextInsertCommand *insert = (const TextInsertCommand *)command;

    if (insert->kind != INSERT_KIND_TABLE) {
        return command + INSERT_COMMAND_SIZE; /* no handler in the table: out of domain */
    }
    return (const u8 *)(uintptr_t)copy_table_block((Rec_copy_table_block_request *)command);
}

/* entity_runStateHandler_8046450(r0 = command) -> r0 = the next command */
Next entity_runStateHandler_8046450(void) {
    R0 = (uintptr_t)text_insert(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── battle_initEStructArr_804657C ── */
/* battle_initEStructArr_804657C: 0804657C-080465A0 THUMB, bn6f asm03_2.s:745
 *
 * Clears the 15-entry eStruct array, then stamps each entry with the init
 * marker as its type and with its own slot index. */
enum {
    ESTRUCT_ENTRY_COUNT = 15,
    ESTRUCT_INIT_MARK = 0x20,
    ESTRUCT_ARRAY_BYTES = ESTRUCT_ENTRY_COUNT * sizeof(Rec_eStructArr2008450)
};

void zero_fill_by_word(u32 dest, u32 size);

void init_eStructArr(void) {
    zero_fill_by_word((uintptr_t)eStructArr2008450, ESTRUCT_ARRAY_BYTES);

    for (u32 index = 0; index < ESTRUCT_ENTRY_COUNT; index++) {
        eStructArr2008450[index].Type = ESTRUCT_INIT_MARK;
        eStructArr2008450[index].ListIndex = index;
    }
}

/* Flags are those of the loop's final compare of the index with the entry count (equal). */
Next battle_initEStructArr_804657C(void) {
    init_eStructArr();
    SET_FLAGS_CMP(ESTRUCT_ENTRY_COUNT, ESTRUCT_ENTRY_COUNT);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStructRecordsFromTable_80465A0 ── */

enum {
    EMOTION_LIST_END = 0xFF /* kind byte of the entry that ends a table */
};

/* What a walk over an emotion table leaves behind. */

EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);

/* Initialises one eStruct record for each table entry up to the terminator.
 * With an empty table, entry_offset and value come back as passed in. */
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value) {
    for (;;) {
        const EmotionRecord *entry = record;

        if (entry->kind == EMOTION_LIST_END) {
            break;
        }
        value = entry->value;
        entry_offset = init_emotion_table_entry(entry->kind, entry->slot, value).offset;
        record = (EmotionRecord *)((u8 *)record + sizeof(EmotionRecord));
    }
    return (EmotionWalkResult){(uintptr_t)record, entry_offset, value};
}

/* Sets up the records of an emotion table and returns the address of its terminator. */
u32 spawn_emotion_records(EmotionRecord *record) {
    return walk_emotion_records(record, 0, 0).terminator;
}

/* The walk only ends on the terminator check, so the flags are always those of
 * comparing the end marker with itself. */
Next battle_spawnEStructRecordsFromTable_80465A0(void) {
    EmotionWalkResult result = walk_emotion_records(G(EmotionRecord, R0), R1, R2);
    R2 = result.value;
    RETURN_TO_CALLER();
}

/* ── entity_runAllUpdateHandlers_80465BC ── */
enum {
    UPDATE_RECORD_COUNT = 15,
    UPDATE_RECORD_SIZE = 0x58,
    UPDATE_RECORD_FLAGS = 0x00,      /* bit 0: record is active */
    UPDATE_RECORD_HANDLER_ID = 0x01, /* index into off_804646C */
    UPDATE_RECORD_ACTIVE = 1
};

/* register form: the handler is called through a code address and takes its
 * record in r5 (with r4 = r8, r6 = r12, r7 = record index, as the original
 * has them live). The registers this function must preserve are restored. */
static void call_update_handler(u32 handler, u32 table_offset, u32 record, u32 index) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    R0 = handler;
    R1 = table_offset;
    SET_FLAGS_NZ(table_offset); /* from the shift that scales the handler ID */
    cpu.c = 0;
    R4 = saved_r8;
    R5 = record;
    R6 = saved_r12;
    R7 = index;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

/* Run the update handler of every active record in eStructArr2008450. */
void run_all_update_handlers(void) {
    u32 record = A_eStructArr2008450;

    for (u32 i = 0; i < UPDATE_RECORD_COUNT; i++, record += UPDATE_RECORD_SIZE) {
        if (LD8(record + UPDATE_RECORD_FLAGS) & UPDATE_RECORD_ACTIVE) {
            u32 table_offset = LD8(record + UPDATE_RECORD_HANDLER_ID) * 4;
            u32 handler = LD32(A_off_804646C + table_offset);
            call_update_handler(handler, table_offset, record, i);
        }
    }
}

Next entity_runAllUpdateHandlers_80465BC(void) {
    run_all_update_handlers();
    RETURN_TO_CALLER();
}

/* ── battle_updateEStructSprites_80465F8 ── */
HitboxScan scan_hitboxes(S2008450 *obj);
u32 load_sprite_palette(ObjectSprite *sprite);
u32 upload_changed_frame_tiles(Rec_load_anim_frame_tiles_obj *obj, u32 queue_word);
void queue_sprite_pieces(u32 layer, u32 list_bias, ObjectSprite *sprite);

enum {
    ESTRUCT_COUNT = 15,
    /* bits of an entry's flags */
    ESTRUCT_ACTIVE = 0x02,     /* slot is drawn this frame */
    ESTRUCT_LOAD_TILES = 0x20, /* upload the current animation frame's tiles */
    ESTRUCT_QUEUE_ONLY = 0x40, /* skip palette and tile uploads */
    ESTRUCT_SKIP_PALETTE = 0x80
};

/* One entry of eStructArr2008450; layout as this function uses it. */
typedef struct {
    u8 flags;
    u8 pad_01[0x1F];
    u8 sprite[0x38]; /* the embedded sprite object */
} EStructSpriteSlot;

/* For each active entry of eStructArr2008450: scan its hitboxes, upload its
 * palette and tiles as its flags ask, and queue its sprite for drawing.
 * *queue_word receives the last of the hitbox flags, the palette value and the tile queue word; it stays as it is
 * when no entry is active. */
EStructLastValues update_estruct_sprites_with_queue_word(u32 *queue_word) {
    EStructLastValues last;
    EStructSpriteSlot *entry = (EStructSpriteSlot *)eStructArr2008450;

    for (s32 i = 0; i < ESTRUCT_COUNT; i++, entry++) {
        u32 flags = entry->flags;

        /* an inactive slot leaves its flag byte and the tested mask behind */
        last.flags_or_layer = flags;
        last.mask_or_bias = ESTRUCT_ACTIVE;
        if (!(flags & ESTRUCT_ACTIVE)) {
            continue;
        }

        *queue_word = scan_hitboxes((S2008450 *)entry->sprite).flags;
        if (!(flags & ESTRUCT_QUEUE_ONLY)) {
            if (!(flags & ESTRUCT_SKIP_PALETTE)) {
                *queue_word = load_sprite_palette((ObjectSprite *)entry->sprite);
            }
            if (flags & ESTRUCT_LOAD_TILES) {
                *queue_word = upload_changed_frame_tiles((Rec_load_anim_frame_tiles_obj *)entry->sprite, *queue_word);
            }
        }

        queue_sprite_pieces(0, 0, (ObjectSprite *)entry->sprite);
        last.flags_or_layer = 0;
        last.mask_or_bias = 0;
    }
    return last;
}

/* The same for callers that do not need queue_word. */
EStructLastValues update_estruct_sprites(void) {
    u32 queue_word = 0;
    return update_estruct_sprites_with_queue_word(&queue_word);
}

/* battle_updateEStructSprites_80465F8() -> r0, r1 from the last slot, r3; flags from the loop end */
Next battle_updateEStructSprites_80465F8(void) {
    /* the sprite routines overwrite registers that this function preserves */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    EStructLastValues last = update_estruct_sprites_with_queue_word(&R3);
    R0 = last.flags_or_layer;
    R1 = last.mask_or_bias;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    SET_FLAGS_CMP(ESTRUCT_COUNT, ESTRUCT_COUNT);
    RETURN_TO_CALLER();
}

/* ── battle_resetEStructRecords_8046664 ── */
void clear_all_entity_sprite_scales(u32 *flag_word);
void init_eStructArr(void);

/* Reset the battle entity records: clear every entity's sprite scale,
 * then re-initialize the entity struct array. The sprite scale sweep
 * updates the flag word. */
void reset_records(u32 *flag_word) {
    clear_all_entity_sprite_scales(flag_word);
    init_eStructArr();
}

void reset_entity_records(void) {
    u32 flag_word = 0;
    reset_records(&flag_word);
}

/* battle_resetEStructRecords_8046664(void): no arguments, no return value.
 * The sprite scale sweep's flag word is left for the caller, and carry is set
 * as the record array init's final loop compare leaves it. */
Next battle_resetEStructRecords_8046664(void) {
    u32 flag_word = R2;
    reset_records(&flag_word);
    R2 = flag_word;
    SET_FLAGS_CMP(0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_initEmotionTableEntry_8046670 ── */
/* Size of one emotion-table entry in eStructArr2008450. */
#define EMOTION_ENTRY_SIZE 0x58
/* Tag byte written at the start of every initialized entry. */
#define EMOTION_ENTRY_TAG 9

/* Start of an emotion-table entry, layout as this function uses it. */
typedef struct {
    u8 Tag;
    u8 Kind;
    u8 pad_02[2];
    u32 Value;
    u32 unk_08;
} EmotionSlotHeader;

/* Initialize emotion-table slot `index`: store the type byte `kind`, then the
 * tag, the flags word `value`, and clear the word after it.
 * Returns the entry address and the slot offset. */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value) {
    EmotionEntryResult result;
    u32 offset = index * EMOTION_ENTRY_SIZE;
    EmotionSlotHeader *entry = (EmotionSlotHeader *)&eStructArr2008450[index];

    entry->Kind = kind;
    entry->Tag = EMOTION_ENTRY_TAG;
    entry->Value = value;
    entry->unk_08 = 0;

    result.entry = (S2008450 *)&eStructArr2008450[index];
    result.offset = offset;
    return result;
}

Next battle_initEmotionTableEntry_8046670(void) {
    EmotionEntryResult res = init_emotion_table_entry((u8)R0, R1, R2);
    R0 = (u32)(uintptr_t)res.entry;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleCounterAndMakeUnscalable_804668A ── */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 flag_word);

/* Clear the sprite's scale counter (the first header byte), then make the sprite unscalable.
 * Returns what sprite_makeUnscalable produces; flag_word only feeds its third result. */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word) {
    sprite->Flags = 0;
    return sprite_makeUnscalable_body(sprite, flag_word);
}

/* The same for C callers, which get none of the sprite_makeUnscalable results. */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr) {
    clear_counter_and_unscale(scale_counter_addr, 0);
}

/* sprite_clearScaleCounterAndMakeUnscalable_804668A: r5 = scale counter address -> r0-r3, flags from callee */
Next sprite_clearScaleCounterAndMakeUnscalable_804668A(void) {
    UnscalableResult res = clear_counter_and_unscale(G(ObjectHeader, R5), R2);
    R0 = res.value;
    R1 = res.mask_or_addr;
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    SET_FLAGS_ADD(res.flags_a, res.flags_b);
    RETURN_TO_CALLER();
}

/* ── sprite_clearSlotByte0AndMakeUnscalable_8046696 ── */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);

/* Clear the first byte of sprite slot #index (its scale state) and strip the
 * "scalable" state from that slot's sprite. The pass-through value is handed on
 * to sprite_makeUnscalable, whose result is returned. */
UnscalableResult clear_sprite_slot_scale(u32 index, u32 pass_through) {
    Rec_eStructArr2008450 *slot = &eStructArr2008450[index];

    slot->unk_00 = 0;

    return sprite_makeUnscalable_body((ObjectHeader *)slot, pass_through);
}

Next sprite_clearSlotByte0AndMakeUnscalable_8046696(void) {
    UnscalableResult res = clear_sprite_slot_scale(R0, R2);
    R2 = res.flag_word;
    RETURN_TO_CALLER();
}

/* ── e_clearAllEntitySpriteScales ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A(Rec_eStructArr2008450 *scale_counter_addr,
                                                                          u32 *flag_word) {
    *flag_word = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, *flag_word).flag_word;
}

#define SPRITE_SLOT_COUNT 15

/* Clear the scale counter and disable scaling on every active entry of
 * eStructArr2008450. The first byte of an entry is nonzero while it is in use.
 * r2/r3 are left as the last per-entry call leaves them.
 * flag_word is set from the last clear_scale_counter_and_make_unscalable call; it stays as it is when there is none. */
void clear_all_entity_sprite_scales(u32 *flag_word) {
    for (s32 slot = 0; slot < SPRITE_SLOT_COUNT; slot++) {
        Rec_eStructArr2008450 *entry = &eStructArr2008450[slot];

        if (entry->unk_00 != 0) {
            call_sprite_clearScaleCounterAndMakeUnscalable_804668A(entry, flag_word);
        }
    }
}

/* e_clearAllEntitySpriteScales() */
/* register form: the per-entry callee takes its argument in r5, which its wrapper
 * overwrites, while this function must preserve the caller's r5. */
Next e_clearAllEntitySpriteScales(void) {
    u32 caller_r5 = R5;
    clear_all_entity_sprite_scales(&R2);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── getStructFrom2008450 ── */
/* Result of looking up one 0x58-byte entry in eStructArr2008450. */

/* Return the entry's address, its byte offset in the array and its first byte (in-use/status flags). */
StructEntryLookup lookup_struct_entry(u32 index) {
    StructEntryLookup entry;
    entry.offset = index * sizeof(eStructArr2008450[0]);
    entry.address = (BattleObject *)&eStructArr2008450[index];
    entry.flagByte = eStructArr2008450[index].unk_00;
    return entry;
}

/* getStructFrom2008450(r0 = index) -> r0 = first byte, r1 = entry address, r2 = offset.
 * The original's ADD r1, r1, r2 is a flag-setting Thumb ADD, so C and V come from
 * base + offset (unsigned carry and signed overflow). The TST afterwards sets N and Z
 * from the loaded byte, which overrides the N and Z from the ADD. */
Next getStructFrom2008450(void) {
    StructEntryLookup entry = lookup_struct_entry(R0);
    R0 = entry.flagByte;
    R1 = (u32)(uintptr_t)entry.address;
    R2 = entry.offset;
    SET_FLAGS_ADD((u32)A_eStructArr2008450, entry.offset);
    SET_FLAGS_NZ(entry.flagByte);
    RETURN_TO_CALLER();
}

/* ── battleObject_scanHitboxesAndSetFlags_80466D8 ── */
/* battleObject_scanHitboxesAndSetFlags_80466D8: walks a battle-object's hitbox list and marks which entries
 * fall inside the screen bounds (with mirror adjustments), then updates
 * the object's on-screen / collision flags byte and bitmask. */

enum {
    SPRITE_MIRROR_X = 0x10,
    SPRITE_MIRROR_Y = 0x20,

    HITBOX_LIST_END = 0xFF,

    /* visible area: x in [MIN, END), y in [MIN, END) */
    VISIBLE_X_MIN = -64,
    VISIBLE_X_END = 305,
    VISIBLE_Y_MIN = -32,
    VISIBLE_Y_END = 193,

    FLAG_ANY_VISIBLE = 0x02,
    FLAG_COMBINED_MODE = 0x04,
    FLAG_LATER_VISIBLE = 0x08
};

/* mask bit of the first list entry; each following entry takes the next lower bit */
#define FIRST_ENTRY_BIT 0x80000000u

/* one hitbox list entry, layout as this function uses it */
typedef struct {
    u8 id;
    s8 x;
    s8 y;
    u8 pad_03[2];
} HitboxEntry;

/* the parts of the object that S2008450 does not name, layout as this function uses it */
typedef struct {
    u8 pad_00[0x13];
    u8 mirrorFlags;
    u8 pad_14[8];
    Rec_Rec_scan_hitboxes_obj_unk_1C *frame;
    u8 *listIndex;
    u8 pad_24[4];
    u32 visibleMask;
} HitboxSpriteGaps;

HitboxScan scan_hitboxes(S2008450 *obj) {
    HitboxSpriteGaps *gaps = (HitboxSpriteGaps *)obj;

    /* signed screen position of the object */
    s16 originX = obj->ItemCount;
    s16 originY = obj->ChipIndex;

    u32 mirrorX = (gaps->mirrorFlags & SPRITE_MIRROR_X) ? 1 : 0;
    u32 mirrorY = (gaps->mirrorFlags & SPRITE_MIRROR_Y) ? 1 : 0;

    /* the table starts with one offset per hitbox list, relative to the table itself */
    u8 listIndex = *gaps->listIndex;
    u8 *table = *(u8 **)&obj->TickCount;
    table += gaps->frame->unk_0C;
    const u32 *listOffsets = (const u32 *)table;
    const HitboxEntry *entry = (const HitboxEntry *)(table + listOffsets[listIndex]);

    /* build a 32-bit mask of the entries whose position is inside the visible area */
    u32 visibleMask = 0;
    u32 bit = FIRST_ENTRY_BIT;

    while (entry->id != HITBOX_LIST_END) {
        s32 entryX = entry->x;
        if (mirrorX) {
            entryX = -entryX;
        }
        entryX += originX;

        s32 entryY = entry->y;
        if (mirrorY) {
            entryY = -entryY;
        }
        entryY += originY;

        if (entryX >= VISIBLE_X_MIN && entryX < VISIBLE_X_END && entryY >= VISIBLE_Y_MIN && entryY < VISIBLE_Y_END) {
            visibleMask |= bit;
        }

        bit >>= 1;
        entry++;
    }

    /* the byte S2008450 calls ListIndex holds this object's visibility flags */
    u32 flags = obj->ListIndex;
    u32 laterMask;

    if (flags & FLAG_COMBINED_MODE) {
        /* both visibility flags follow the full mask */
        laterMask = originY;
        flags &= ~(FLAG_ANY_VISIBLE | FLAG_LATER_VISIBLE);
        if (visibleMask) {
            flags |= FLAG_ANY_VISIBLE | FLAG_LATER_VISIBLE;
        }
    } else {
        /* one flag ignores the first entry, the other follows the full mask */
        laterMask = visibleMask & ~FIRST_ENTRY_BIT;
        flags &= ~FLAG_LATER_VISIBLE;
        if (laterMask) {
            flags |= FLAG_LATER_VISIBLE;
        }
        flags &= ~FLAG_ANY_VISIBLE;
        if (visibleMask) {
            flags |= FLAG_ANY_VISIBLE;
        }
    }

    obj->ListIndex = flags;
    gaps->visibleMask = visibleMask;

    HitboxScan result = {flags, laterMask, mirrorX, mirrorY, originY};
    return result;
}

/* battleObject_scanHitboxesAndSetFlags_80466D8(r5 = battle object pointer) -> r3, r6, r8, r9, r12 */
Next battleObject_scanHitboxesAndSetFlags_80466D8(void) {
    HitboxScan res = scan_hitboxes(G(S2008450, R5));
    R3 = res.flags;
    R6 = res.laterMask;
    R8 = res.mirrorX;
    R9 = res.mirrorY;
    R12 = res.originY;
    RETURN_TO_CALLER();
}

/* ── initWorkArea5Entries_80467D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_initWorkArea5Entries_80467D8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Work area 5 layout: five entries of 0x58 bytes each, starting at byte_2011860. */
#define WORK_AREA5_SIZE          0x1B8
#define WORK_AREA5_ENTRY_COUNT   5
#define WORK_AREA5_DEFAULT_STATE 0x20

/* One entry of work area 5, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 State;
    u8 Index; /* the entry's own position in the work area */
    u8 pad_04[0x54];
} WorkArea5Entry;

/* Clears all of work area 5, then gives each entry the default state and stores its own index. */
u32 init_work_area5_entries(void) {
    WorkArea5Entry *entries = (WorkArea5Entry *)byte_2011860;

    call_ZeroFillByWord_initWorkArea5Entries_80467D8((uintptr_t)entries, WORK_AREA5_SIZE);

    for (u32 i = 0; i < WORK_AREA5_ENTRY_COUNT; i++) {
        entries[i].State = WORK_AREA5_DEFAULT_STATE;
        entries[i].Index = i;
    }
    return WORK_AREA5_DEFAULT_STATE;
}

/* initWorkArea5Entries_80467D8: no arguments. */
Next initWorkArea5Entries_80467D8(void) {
    init_work_area5_entries();
    RETURN_TO_CALLER();
}

/* ── battle_initAIChipQueueList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
/* generated wrapper: battleObject_initAIChipQueueSlot_80468C6 calls its typed function init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6 directly (C values, no guest registers) */
static inline void call_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data) {
    init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(owner, index, data);
}

/* One entry of the AI chip queue list, layout as this function uses it. */

enum {
    AI_CHIP_QUEUE_END = 0xFF /* Owner value that terminates the list */
};

/* battle_initAIChipQueueList: 080467FC-08046818 THUMB, bn6f asm03_2.s:1175
 *
 * Walks the AI chip queue list, which is terminated by an entry whose owner
 * is 0xFF, and initializes one AI chip queue slot per entry.
 *
 * Returns the data halfword of the last entry processed, or the value passed
 * in if the list is empty.
 */
u32 init_ai_chip_queue_list(const AiChipQueueEntry *list, u32 last_data) {
    for (const AiChipQueueEntry *entry = list; entry->Owner != AI_CHIP_QUEUE_END; entry++) {
        last_data = entry->Data;
        call_battleObject_initAIChipQueueSlot_80468C6(entry->Owner, entry->Index, last_data);
    }
    return last_data;
}

/* battle_initAIChipQueueList(r0 = queue pointer, r2 = incoming r2) -> r2 */
Next battle_initAIChipQueueList(void) {
    R2 = init_ai_chip_queue_list(G(AiChipQueueEntry, R0), R2);
    RETURN_TO_CALLER();
}

/* ── battle_callAIDispatch_8046818 ── */
void dispatch_weather_comp_handler(BattleObject *obj, BattleObject *weather_state, u32 *first_update_value,
                                   u32 *second_update_value);
void dispatch_object_state_battle_dispatchObjectState_811E024(S2008450 *object, u32 *palette_record, u32 *last_value);
u32 dispatch_ai_state(S2008450 *obj, BattleObject *object_addr, u32 *palette_record, u32 *last_sub_frame);
SpriteUpdateResult update_scenario_effect(BattleObject *object, SpriteUpdateResult update);
void dispatch_cur_state_action(S2008450 *battleObject, u32 *last_param, u32 *last_address);
SpriteUpdateResult run_object_mode_handler(BattleObject *object, SpriteUpdateResult kept);
void dispatch_gui_sprite_substate(BattleObject *obj, u32 *paletteRecord, u32 *lastSubFrame);
void run_object_handler_battleObject_dispatchSpriteInitByMode_811E61C(S2008450 *object, u32 *palette_record,
                                                                      u32 *left_over);
void dispatch_by_state_e_dispatchByState(BattleObject *object, u32 object_address, u32 *palette_record,
                                         u32 *last_sub_frame);
void dispatch_sprite_update(S2008450 *object, u32 *last_param, u32 *last_address);
void update_sprite65(S2008450 *object, u32 *palette_record, u32 *last_sub_frame);
void init_kind23_variant(BattleObject *object, u32 *last_param, u32 *last_address);
void dispatch_object_kind23(S2008450 *object, u32 *last_param, u32 *last_address);
enum { DISPLAY_OBJECT_COUNT = 5, DISPLAY_OBJECT_IN_USE = 1 };

/* Selectors of off_804679C (an index; the ROM words, in order: 0x0811df1d, 0x0811e025, 0x0811e169, 0x0811e249, 0x0811e361, 0x00000000, 0x0811e419, 0x00000000, 0x0811e57d, 0x0811e61d, 0x0811e6c1, 0x0811e7d5, 0x0811e859, 0x0811e915, 0x0811e9a1). */
enum {
    RUN_BATTLE_DISPATCH_WEATHER_COMP_HANDLER = 0,
    RUN_BATTLE_DISPATCH_OBJECT_STATE = 1,
    RUN_BATTLE_AI_STATE_DISPATCH_STATE_MACHINE = 2,
    RUN_BATTLE_DISPATCH_SCENARIO_EFFECT = 3,
    RUN_BATTLE_OBJECT_DISPATCH_CUR_STATE_ACTION = 4,
    RUN_OBJECT_DISPATCH_MODE_HANDLER = 6,
    RUN_BATTLE_OBJECT_DISPATCH_GUI_SPRITE_SUBSTATE = 8,
    RUN_BATTLE_OBJECT_DISPATCH_SPRITE_INIT_BY_MODE = 9,
    RUN_E_DISPATCH_BY_STATE = 10,
    RUN_SPRITE_DISPATCH_UPDATE = 11,
    RUN_OBJECT_DISPATCH_KIND23_SPRITE65 = 12,
    RUN_OBJECT_INIT_KIND23_VARIANT = 13,
    RUN_OBJECT_DISPATCH_KIND23_SPRITE67 = 14,
};

/* Run the update handler of each of the five display objects that is in use. Index picks the handler. */
void run_ai_dispatch(void) {
    /* what the handlers leave in these is not read after the call */
    u32 first_update_value = 0;
    u32 second_update_value = 0;
    SpriteUpdateResult before = {0};
    SpriteUpdateResult kept = {0};
    S2008450 *objects = (S2008450 *)byte_2011860;
    for (S2008450 *object = objects; object < objects + DISPLAY_OBJECT_COUNT; object++) {
        if ((object->Flags & DISPLAY_OBJECT_IN_USE) == 0) {
            continue;
        }
        switch (object->Index) {
        case RUN_BATTLE_DISPATCH_WEATHER_COMP_HANDLER:
            dispatch_weather_comp_handler((BattleObject *)object, (BattleObject *)eWeatherCompState,
                                          &first_update_value, &second_update_value);
            break;
        case RUN_BATTLE_DISPATCH_OBJECT_STATE:
            dispatch_object_state_battle_dispatchObjectState_811E024(object, &first_update_value, &second_update_value);
            break;
        case RUN_BATTLE_AI_STATE_DISPATCH_STATE_MACHINE:
            dispatch_ai_state(object, (BattleObject *)object, &first_update_value, &second_update_value);
            break;
        case RUN_BATTLE_DISPATCH_SCENARIO_EFFECT:
            update_scenario_effect((BattleObject *)object, before);
            break;
        case RUN_BATTLE_OBJECT_DISPATCH_CUR_STATE_ACTION:
            dispatch_cur_state_action(object, &first_update_value, &second_update_value);
            break;
        case RUN_OBJECT_DISPATCH_MODE_HANDLER:
            run_object_mode_handler((BattleObject *)object, kept);
            break;
        case RUN_BATTLE_OBJECT_DISPATCH_GUI_SPRITE_SUBSTATE:
            dispatch_gui_sprite_substate((BattleObject *)object, &first_update_value, &second_update_value);
            break;
        case RUN_BATTLE_OBJECT_DISPATCH_SPRITE_INIT_BY_MODE:
            run_object_handler_battleObject_dispatchSpriteInitByMode_811E61C(object, &first_update_value,
                                                                             &second_update_value);
            break;
        case RUN_E_DISPATCH_BY_STATE:
            dispatch_by_state_e_dispatchByState((BattleObject *)object, (uintptr_t)object, &first_update_value,
                                                &second_update_value);
            break;
        case RUN_SPRITE_DISPATCH_UPDATE:
            dispatch_sprite_update(object, &first_update_value, &second_update_value);
            break;
        case RUN_OBJECT_DISPATCH_KIND23_SPRITE65:
            update_sprite65(object, &first_update_value, &second_update_value);
            break;
        case RUN_OBJECT_INIT_KIND23_VARIANT:
            init_kind23_variant((BattleObject *)object, &first_update_value, &second_update_value);
            break;
        case RUN_OBJECT_DISPATCH_KIND23_SPRITE67:
            dispatch_object_kind23(object, &first_update_value, &second_update_value);
            break;
        default: /* past the handler table */
            break;
        }
    }
}

/* battle_callAIDispatch_8046818(no arguments) */
Next battle_callAIDispatch_8046818(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_ai_dispatch();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteGfxForAll_8046854 ── */
u32 update_hitbox_panel_overlap(Rec_update_hitbox_panel_overlap_obj *obj);

void queue_sprite_pieces(u32 layer, u32 list_bias, ObjectSprite *sprite);

enum {
    SPRITE_OBJECT_COUNT = 5,
    SPRITE_OBJECT_ACTIVE = 0x02,       /* the object takes part in the sprite update */
    SPRITE_OBJECT_LOAD_TILES = 0x20,   /* load the tiles of its animation frame */
    SPRITE_OBJECT_LOAD_NOTHING = 0x40, /* neither palette nor tiles */
    SPRITE_OBJECT_KEEP_PALETTE = 0x80
};

/* Update the sprites of the active objects at byte_2011860: what of the panels they cover, their palettes and tiles as
 * their flags allow, and their pieces in the sprite queue. */
void battleObject_updateSpriteGfxForAll(void) {
    SpriteObject2011860 *objects = (SpriteObject2011860 *)byte_2011860;

    for (u32 i = 0; i < SPRITE_OBJECT_COUNT; i++) {
        SpriteObject2011860 *object = &objects[i];
        u32 flags = object->Flags; /* as they are before the panel check */
        if (!(flags & SPRITE_OBJECT_ACTIVE)) {
            continue;
        }

        update_hitbox_panel_overlap((Rec_update_hitbox_panel_overlap_obj *)object->Sprite);
        if (!(flags & SPRITE_OBJECT_LOAD_NOTHING)) {
            if (!(flags & SPRITE_OBJECT_KEEP_PALETTE)) {
                load_sprite_palette((ObjectSprite *)object->Sprite);
            }
            if (flags & SPRITE_OBJECT_LOAD_TILES) {
                upload_changed_frame_tiles((Rec_load_anim_frame_tiles_obj *)object->Sprite, 0);
            }
        }
        queue_sprite_pieces(0, 0, (ObjectSprite *)object->Sprite);
    }
}

Next battleObject_updateSpriteGfxForAll_8046854(void) {
    battleObject_updateSpriteGfxForAll();
    RETURN_TO_CALLER();
}

/* ── initWorkArea5_80468BA ── */
void clear_scale_of_active_slots_with_offset_or_mask(u32 *offset_or_mask);
u32 init_work_area5_entries(void);

/* Initialize work area 5: clear the scaling of every active sprite slot, then
 * zero the work area and give each of its entries its default state and index.
 * Only the entry initializer's value is carried in the result; the other result
 * members are zero.
 * offset_or_mask is set from the last clear_scale_of_active_slots call; it stays as it is when there is none. */
work_area_init_result do_work_area_init_with_offset_or_mask(u32 *offset_or_mask) {
    clear_scale_of_active_slots_with_offset_or_mask(offset_or_mask);
    return (work_area_init_result){init_work_area5_entries()};
}

/* The same for callers that do not need offset_or_mask. */
work_area_init_result do_work_area_init(void) {
    u32 offset_or_mask = 0;
    return do_work_area_init_with_offset_or_mask(&offset_or_mask);
}

/* initWorkArea5_80468BA: runs the two initializers.
 * The original preserves r5 (push/pop), but clearing the sprite scales leaves it changed,
 * so it is saved and restored here. Code that calls do_work_area_init directly does not
 * get this restore. */
Next initWorkArea5_80468BA(void) {
    u32 caller_r5 = R5;
    do_work_area_init_with_offset_or_mask(&R3);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_initAIChipQueueSlot_80468C6 ── */
/* AI chip queue: 0x58-byte slots in byte_2011860; layout of a slot's head as
 * this function uses it is Rec_AiChipQueueSlot_entry. */
enum {
    AI_CHIP_QUEUE_ENTRY_SIZE = 0x58,
    AI_CHIP_QUEUE_KIND = 9 /* entry kind stored in every initialized slot */
};

/* Initialize the AI chip queue slot at `index` and return its address and offset. */
AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data) {
    AiChipQueueSlot slot;
    slot.offset = index * AI_CHIP_QUEUE_ENTRY_SIZE;
    slot.entry = (Rec_AiChipQueueSlot_entry *)&byte_2011860[slot.offset];

    slot.entry->unk_01 = owner;
    slot.entry->unk_00 = AI_CHIP_QUEUE_KIND;
    slot.entry->unk_04 = data;
    slot.entry->unk_08 = 0;
    return slot;
}

/* r4 and r5-r7 are restored by the original's pop, so they are not written here. */
Next battleObject_initAIChipQueueSlot_80468C6(void) {
    AiChipQueueSlot slot = init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleAndMakeUnscalable_80468E0 ── */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 flag_word);

/* Clear the byte at the head of the sprite object, then strip the sprite's scalable
 * state. Returns what sprite_makeUnscalable produces. */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word) {
    *ptr = 0;
    return sprite_makeUnscalable_body((ObjectHeader *)ptr, flag_word);
}

/* Entry for callers that only need the memory effects. The flag word only
 * shows up in the result, which is discarded here. */
void clear_byte_and_make_unscalable(u8 *ptr) {
    clear_head_byte_and_unscale(ptr, 0);
}

/* sprite_clearScaleAndMakeUnscalable_80468E0(r5 = sprite object, r2 = flag word) -> r0 r1 r2 r3 nz c v (from sprite_makeUnscalable) */
Next sprite_clearScaleAndMakeUnscalable_80468E0(void) {
    UnscalableResult res = clear_head_byte_and_unscale(G(u8, R5), R2);
    R0 = res.value;
    R1 = res.mask_or_addr;
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    SET_FLAGS_ADD(res.flags_a, res.flags_b);
    RETURN_TO_CALLER();
}

/* ── battle_clearEntryFlagAndMakeUnscalable_80468EC ── */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);

enum {
    BATTLE_ENTRY_SIZE = 0x58 /* stride of the entries in the battle array at byte_2011860 */
};

/* Clear the flag byte of one battle entry, then mark its sprite unscalable.
 * Returns what sprite_makeUnscalable reports; pass_through is the value it may hand back. */
UnscalableResult clear_entry_flag_and_unscale(u32 index, u32 pass_through) {
    ObjectHeader *entry = (ObjectHeader *)&byte_2011860[index * BATTLE_ENTRY_SIZE];

    entry->Flags = 0;
    return sprite_makeUnscalable_body(entry, pass_through);
}

/* The same for callers that have no use for the sprite routine's report.
 * saved_value is handed back unchanged. */
CutsceneState *clear_entry_and_make_unscalable(u32 index, CutsceneState *saved_value) {
    clear_entry_flag_and_unscale(index, 0);
    return saved_value;
}

Next battle_clearEntryFlagAndMakeUnscalable_80468EC(void) {
    UnscalableResult res = clear_entry_flag_and_unscale(R0, R2);
    R2 = res.flag_word;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleOfActiveSlots_8046900 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_head_byte_and_unscale(u8 *ptr, u32 flag_word);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0(u8 *ptr, u32 *offset_or_mask) {
    *offset_or_mask = clear_head_byte_and_unscale(ptr, 0).offset_or_mask;
}

enum { SCALED_SLOT_COUNT = 5, SCALED_SLOT_SIZE = 0x58 };

/* Clear the sprite scaling of every active slot in the table at byte_2011860.
 * A slot is active when its first byte is non-zero.
 * The walk covers all the slots, past the length declared for byte_2011860.
 * offset_or_mask is set from the last clear_byte_and_make_unscalable call; it stays as it is when there is none. */
void clear_scale_of_active_slots_with_offset_or_mask(u32 *offset_or_mask) {
    for (s32 i = 0; i < SCALED_SLOT_COUNT; i++) {
        u8 *slot = &byte_2011860[i * SCALED_SLOT_SIZE];

        if (*slot != 0) {
            call_sprite_clearScaleAndMakeUnscalable_80468E0(slot, offset_or_mask);
        }
    }
}

/* The same for callers that do not need offset_or_mask. */
void clear_scale_of_active_slots(void) {
    u32 offset_or_mask = 0;
    clear_scale_of_active_slots_with_offset_or_mask(&offset_or_mask);
}

/* sprite_clearScaleOfActiveSlots_8046900() -> r2, r3 as left by the last callee (unchanged if no slot is active) */
Next sprite_clearScaleOfActiveSlots_8046900(void) {
    u32 caller_r5 = R5;
    clear_scale_of_active_slots_with_offset_or_mask(&R3);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battle_testEntityStateFlag ── */
/* Size of one entity's state record in the table at byte_2011860. */
#define ENTITY_STATE_SIZE 0x58

/* Read the flag byte at the start of an entity's state record.
 * Callers only check whether it is zero. */
u8 test_entity_state_flag(u32 entity_index) {
    /* Byte_2011860 is a table of 0x58-byte entity state records */
    return byte_2011860[entity_index * ENTITY_STATE_SIZE];
}

/* battle_testEntityStateFlag(entity index in R0) -> Z set when the flag is clear */
Next battle_testEntityStateFlag(void) {
    u8 flag = test_entity_state_flag(R0);
    SET_FLAGS_NZ(flag);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateHitboxPanelOverlap_804692C ── */
/* One entry of a frame's hitbox point list; layout as this function uses it. */
typedef struct {
    u8 kind; /* HITBOX_LIST_END_battleObject_updateHitboxPanelOverlap_804692C terminates the list */
    s8 dx;
    s8 dy;
    u8 pad_03[2];
} HitboxPoint;

enum {
    HITBOX_LIST_END_battleObject_updateHitboxPanelOverlap_804692C = 0xFF,

    /* bits of the object's flip byte */
    HITBOX_FLIP_X = 0x10,
    HITBOX_FLIP_Y = 0x20,

    /* visible panel grid rectangle: minimum inclusive, end exclusive */
    PANEL_AREA_MIN_X = -0x40,
    PANEL_AREA_END_X = 0x131,
    PANEL_AREA_MIN_Y = -0x20,
    PANEL_AREA_END_Y = 0xC1,

    /* bits of the object's control byte */
    CONTROL_COMBINED_OVERLAP = 0x04, /* report both overlap bits together */
    CONTROL_ANY_OVERLAP = 0x02,
    CONTROL_LATER_OVERLAP = 0x08 /* a point other than the first overlaps */
};

/* The first point of the list takes the top bit of the mask. */
#define FIRST_POINT_BIT 0x80000000u

/* Test each point of the current frame's hitbox list (optionally mirrored)
 * against the visible panel area, one mask bit per point. Fold the mask into
 * the object's control byte, store both and return the control byte. */
u32 update_hitbox_panel_overlap(Rec_update_hitbox_panel_overlap_obj *obj) {
    s32 origin_x = obj->unk_0C;
    s32 origin_y = obj->unk_0E;
    bool flip_x = (obj->unk_13 & HITBOX_FLIP_X) != 0;
    bool flip_y = (obj->unk_13 & HITBOX_FLIP_Y) != 0;

    /* The table holds, per frame, the offset of its point list from the table start. */
    u8 frame = *obj->unk_20;
    u32 *list_offsets = (u32 *)(obj->PointLists + obj->unk_1C->unk_0C);
    const HitboxPoint *point = (const HitboxPoint *)((const u8 *)list_offsets + list_offsets[frame]);

    u32 hit_mask = 0;
    u32 point_bit = FIRST_POINT_BIT;

    for (; point->kind != HITBOX_LIST_END_battleObject_updateHitboxPanelOverlap_804692C; point++, point_bit >>= 1) {
        s32 x = point->dx;
        if (flip_x) {
            x = -x;
        }
        x += origin_x;
        if (x < PANEL_AREA_MIN_X || x >= PANEL_AREA_END_X) {
            continue;
        }

        s32 y = point->dy;
        if (flip_y) {
            y = -y;
        }
        y += origin_y;
        if (y < PANEL_AREA_MIN_Y || y >= PANEL_AREA_END_Y) {
            continue;
        }

        hit_mask |= point_bit;
    }

    u8 control = obj->unk_03;

    if ((control & CONTROL_COMBINED_OVERLAP) == 0) {
        control &= ~CONTROL_LATER_OVERLAP;
        if ((hit_mask & ~FIRST_POINT_BIT) != 0) {
            control |= CONTROL_LATER_OVERLAP;
        }

        control &= ~CONTROL_ANY_OVERLAP;
        if (hit_mask != 0) {
            control |= CONTROL_ANY_OVERLAP;
        }
    } else {
        control &= ~(CONTROL_LATER_OVERLAP | CONTROL_ANY_OVERLAP);
        if (hit_mask != 0) {
            control |= CONTROL_LATER_OVERLAP | CONTROL_ANY_OVERLAP;
        }
    }

    obj->unk_03 = control;
    obj->unk_28 = hit_mask;
    return control;
}

/* battleObject_updateHitboxPanelOverlap_804692C(r5 = obj pointer) -> r3 */
Next battleObject_updateHitboxPanelOverlap_804692C(void) {
    R3 = update_hitbox_panel_overlap(G(Rec_update_hitbox_panel_overlap_obj, R5));
    RETURN_TO_CALLER();
}
