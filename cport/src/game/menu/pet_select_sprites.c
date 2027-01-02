/*
 * menu/pet_select_sprites.c
 * Icon and cursor sprites of the request board and of the PET select screen.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── object_runStateHandler_8116894 ── */
SpriteUpdateResult init_gui_sprite_at_pos(S2008450 *object, u32 spriteArg);
SpriteUpdateResult update_bbs_request_and_sprite(S2008450 *object);
void clear_scale_and_return(S2008450 *sprite);

/* The object's state byte, already scaled by 4 as a handler table offset. */
enum {
    STATE_INIT_SPRITE = 0,
    STATE_UPDATE_BBS = 4,
    STATE_CLEAR_SCALE = 8,
};

/* Run the handler for the object's current state and hand back what its sprite update reports. */
SpriteUpdateResult run_object_state_object_runStateHandler_8116894(S2008450 *object, SpriteUpdateResult kept) {
    u32 state = object->CurState;

    switch (state) {
    case STATE_INIT_SPRITE:
        return init_gui_sprite_at_pos(object, state);
    case STATE_UPDATE_BBS:
        return update_bbs_request_and_sprite(object);
    case STATE_CLEAR_SCALE:
        clear_scale_and_return(object);
        return kept;
    default: /* no handler: the state is outside the table */
        return kept;
    }
}

/* object_runStateHandler_8116894(r5 = object); r2, r3, r5, r10, r11 are whatever the handler leaves */
Next object_runStateHandler_8116894(void) {
    SpriteUpdateResult kept = {.palette_record = R2, .last_sub_frame = R3};
    SpriteUpdateResult update = run_object_state_object_runStateHandler_8116894(G(S2008450, R5), kept);
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battleObject_initGuiSpriteAtPos_81168B4 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult update_bbs_request_and_sprite(S2008450 *object);

enum {
    BBS_GUI_SPRITE = 0x3E,       /* GUI sprite table entry used by this object */
    BBS_GUI_SPRITE_BYTE3 = 0x80, /* initial value of byte 3 of the GUI sprite's data */
    BBS_SPRITE_ANIMATION = 0,
    BBS_SPRITE_PALETTE_BANK = 0,
    BBS_SPRITE_PALETTE = 0,
    BBS_SPRITE_PRIORITY = 3,
    BBS_SPRITE_SLOT_VALUE = 0x390, /* halfword stored in the sprite's slot */
    BBS_SPRITE_FIELD_A = 0,
    BBS_STATE_SPRITE_READY = 4, /* state once the sprite is set up */
    BBS_SPRITE_X = 200,         /* near the top-right of the screen */
    BBS_SPRITE_Y = 7
};

/* Initialize the GUI sprite and place it near the top-right of the screen. */
SpriteUpdateResult init_gui_sprite_at_pos(S2008450 *object, u32 spriteArg) {
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(BBS_GUI_SPRITE, spriteArg, (uintptr_t)object, BBS_GUI_SPRITE_BYTE3);

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, BBS_SPRITE_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);

    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(BBS_SPRITE_PALETTE_BANK, (ObjectHeader *)object,
                                                                     (uintptr_t)object);
    set_sprite_palette(BBS_SPRITE_PALETTE, (ObjectHeader *)object);
    set_sprite_priority_sprite_setPriority_8002E14(BBS_SPRITE_PRIORITY, (ObjectHeader *)object);
    slot_store_halfword_and_clear_field(BBS_SPRITE_SLOT_VALUE, object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)object, BBS_SPRITE_FIELD_A);

    object->CurState = BBS_STATE_SPRITE_READY;
    set_sprite_coordinates(BBS_SPRITE_X, BBS_SPRITE_Y, (BattleObject *)object);
    return update_bbs_request_and_sprite(object);
}

Next battleObject_initGuiSpriteAtPos_81168B4(void) {
    SpriteUpdateResult update = init_gui_sprite_at_pos(G(S2008450, R5), R1);
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── reqBBS_runRoutineAndUpdateSprite_8116904 ── */
void reqBBS_set_timer_mask(Rec_reqBBS_build_mask_battle_object *battle_object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Run the BBS request routine on its request data, then update the sprite of
 * the object that the caller passed in. */
SpriteUpdateResult update_bbs_request_and_sprite(S2008450 *object) {
    reqBBS_set_timer_mask((Rec_reqBBS_build_mask_battle_object *)&eReqBBS2001150);
    return sprite_update_frame((ObjectHeader *)object);
}

/* reqBBS_runRoutineAndUpdateSprite_8116904(r5 = object) -> r2 = palette record address,
 * r3 = last sub-frame index */
Next reqBBS_runRoutineAndUpdateSprite_8116904(void) {
    SpriteUpdateResult update = update_bbs_request_and_sprite(G(S2008450, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleStep_811691C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811691C(S2008450 *scale_counter_addr,
                                                                                      u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Sub-state handler: zero the sprite's scale counter and rebuild the sprite
 * as unscalable.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void clear_scale_and_return_with_offset_or_mask(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811691C(sprite, offset_or_mask);
}

/* The same for callers that do not need offset_or_mask. */
void clear_scale_and_return(S2008450 *sprite) {
    u32 offset_or_mask = 0;
    clear_scale_and_return_with_offset_or_mask(sprite, &offset_or_mask);
}

/* sprite_clearScaleStep_811691C: the callee's results are left as they are. */
Next sprite_clearScaleStep_811691C(void) {
    clear_scale_and_return_with_offset_or_mask(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── petMenu_dispatchObjectState_8116924 ── */
/* the handlers of off_8116938 (typed functions, called directly) */
void pet_menu_init_sprite(S2008450 *obj, u32 object_addr, u32 gui_type);
void pet_menu_update_object_petMenu_updateObject_81169B0(S2008450 *object);
u32 clear_sprite_scale_counter_sprite_clearScaleCounterAndReturn_8116A3C(ObjectHeader *scale_counter_addr);
/* Pet-menu object dispatcher (petMenu_dispatchObjectState_8116924).
 *
 * A trampoline: it reads the pet-menu object's state byte at [r5+8], picks
 * a handler address from the three-entry table at off_8116938, and calls
 * it with LR pointing back here, so the handler returns straight through
 * to petMenu_dispatchObjectState_8116924's caller. The handler is entered with r0 = its own
 * address (r0 still holds the table entry when `bx r0` executes) and
 * r1 = the state byte; its register results (r2, r3, r5, r10, r11) flow
 * unchanged to the caller, and the flags are whatever the handler left. */

/* Selectors of off_8116938 (a byte offset; the ROM words, in order: 0x08116945, 0x081169b1, 0x08116a3d). */
enum {
    RUN_PET_MENU_INIT_SPRITE_8116944 = 0,
    RUN_PET_MENU_UPDATE_OBJECT_81169B0 = 4,
    RUN_SPRITE_CLEAR_SCALE_COUNTER_AND_RETURN_8116A3C = 8,
};

/* Run one pet-menu object step: dispatch on the state byte at [object+8]
 * (an index into the handler table at off_8116938).
 * clear is set from the last clear_sprite_scale_counter_sprite_clearScaleCounterAndReturn_8116A3C call; it stays as it is when there is none. */
void run_pet_menu_object(S2008450 *object, u32 *clear) {
    u32 state = object->CurState;
    switch (state) {
    case RUN_PET_MENU_INIT_SPRITE_8116944:
        pet_menu_init_sprite(object, (uintptr_t)object, state);
        break;
    case RUN_PET_MENU_UPDATE_OBJECT_81169B0:
        pet_menu_update_object_petMenu_updateObject_81169B0(object);
        break;
    case RUN_SPRITE_CLEAR_SCALE_COUNTER_AND_RETURN_8116A3C:
        *clear = clear_sprite_scale_counter_sprite_clearScaleCounterAndReturn_8116A3C((ObjectHeader *)object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2001b500) */
        break;
    }
}

/* petMenu_dispatchObjectState_8116924(r5 = pet-menu object) -> r2 r3 r5 r10 r11 left by the handler */
Next petMenu_dispatchObjectState_8116924(void) {
    run_pet_menu_object(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── petMenu_initSprite_8116944 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
void pet_menu_update_object_petMenu_updateObject_81169B0(S2008450 *object);

enum {
    GUI_SPRITE_TABLE_ENTRY = 1,        /* guiSpritePtrs entry of the pet-menu sprite */
    PET_MENU_SPRITE_INIT_BYTE3 = 0x80, /* initial value for byte 3 of the GUI sprite */
    PET_MENU_PALETTE_BANK = 0xC,
    PET_MENU_PALETTE = 0,
    PET_MENU_PRIORITY = 0,
    PET_MENU_SLOT_VALUE = 0x2D4, /* halfword stored in the sprite's slot */
    PET_MENU_SUB_RECORD_VALUE = 0,
    PET_MENU_STATE_UPDATE = 4, /* CurState of the pet-menu record (not a battle object) */
    PET_MENU_ACTION_DEFAULT = 0,
    PET_MENU_ACTION_ALTERNATE = 8,   /* used when Param2 is set */
    PET_MENU_FLAGS_ALTERNATE = 0x23, /* used when Param2 is set */
    PET_MENU_SPRITE_X = 0xB0,
    PET_MENU_SPRITE_Y = 0x40,
    PET_MENU_PARAM1_CONSUMED = 0xFF, /* the initial animation in Param1 has been applied */
    PET_MENU_INITIAL_ANIMATION = 6
};

/* Initialize a pet-menu sprite record: GUI sprite, animation, palette, state and position,
 * then run its first update. */
void pet_menu_init_sprite(S2008450 *obj, u32 object_addr, u32 gui_type) {
    ObjectHeader *header = (ObjectHeader *)obj;

    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_TABLE_ENTRY, gui_type, object_addr, PET_MENU_SPRITE_INIT_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, obj->Param1);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(PET_MENU_PALETTE_BANK, header, object_addr);
    set_sprite_palette(PET_MENU_PALETTE, header);
    set_sprite_priority_sprite_setPriority_8002E14(PET_MENU_PRIORITY, header);
    slot_store_halfword_and_clear_field(PET_MENU_SLOT_VALUE, obj);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, PET_MENU_SUB_RECORD_VALUE);

    obj->CurState = PET_MENU_STATE_UPDATE;

    u8 action = PET_MENU_ACTION_DEFAULT;
    u8 flags = OBJECT_FLAG_ACTIVE;
    if (obj->Param2 != 0) {
        action = PET_MENU_ACTION_ALTERNATE;
        flags = PET_MENU_FLAGS_ALTERNATE;
    }
    obj->CurAction = action;
    obj->Flags = flags;

    set_sprite_coordinates(PET_MENU_SPRITE_X, PET_MENU_SPRITE_Y, (BattleObject *)obj);
    obj->Param1 = PET_MENU_PARAM1_CONSUMED;
    obj->Animation = PET_MENU_INITIAL_ANIMATION;
    pet_menu_update_object_petMenu_updateObject_81169B0(obj);
}

/* petMenu_initSprite_8116944(r1 = gui type, r5 = pet-menu object) */
Next petMenu_initSprite_8116944(void) {
    u32 entry_r7 = R7;
    pet_menu_init_sprite(G(S2008450, R5), R5, R1);
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── petMenu_updateObject_81169B0 ── */
void npc_tick_disappear_timer(S2008450 *npc, Rec_npc_tick_disappear_timer_ctrl *ctrl);
void reload_battle_object_sprite(BattleObject *obj);
void set_cur_state_and_queue_shadow_oam(BattleObject *battle_object, const u8 *state_byte);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* The actions of the sprite: byte offsets into off_81169CC (npc_tickDisappearTimer_81169D8,
 * battle_reloadObjectSprite_8116A04, battleObject_setCurStateAndQueueOamForShadow_8116A28) */
enum { PET_ACTION_DISAPPEAR = 0, PET_ACTION_RELOAD = 4, PET_ACTION_SHADOW = 8 };

/* One frame of a sprite in the PET menu: run its action and update the sprite. */
void pet_menu_update_object_petMenu_updateObject_81169B0(S2008450 *sprite) {
    switch (sprite->CurAction) {
    case PET_ACTION_DISAPPEAR:
        npc_tick_disappear_timer(sprite, (Rec_npc_tick_disappear_timer_ctrl *)ePETMenuData);
        break;
    case PET_ACTION_RELOAD:
        reload_battle_object_sprite((BattleObject *)sprite);
        break;
    case PET_ACTION_SHADOW:
        set_cur_state_and_queue_shadow_oam((BattleObject *)sprite, ePETMenuData);
        break;
    default: /* no such entry in the table */
        break;
    }
    sprite_update_frame((ObjectHeader *)sprite);
}

Next petMenu_updateObject_81169B0(void) {
    pet_menu_update_object_petMenu_updateObject_81169B0(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── npc_tickDisappearTimer_81169D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_npc_tickDisappearTimer_81169D8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_npc_tickDisappearTimer_81169D8(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_npc_tickDisappearTimer_81169D8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

enum {
    /* NPC state entered when the disappear timer runs out; the shared names for
     * this value belong to battle objects and to NPC movement. */
    NPC_ACTION_VANISH = 4
};

/* npc_tickDisappearTimer_81169D8 (0x081169D8).
 * Counts down the NPC's disappear timer while the controller's delay is zero.
 * When the timer reaches zero, the NPC switches to its vanish state and
 * animation and hides its shadow. */
void npc_tick_disappear_timer(S2008450 *npc, Rec_npc_tick_disappear_timer_ctrl *ctrl) {
    /* Wait while the controller's delay is still running. */
    if (ctrl->unk_10 != 0) {
        return;
    }

    /* Count the disappear timer down by one. */
    if (--npc->Animation != 0) {
        return;
    }

    /* Timer expired: set the vanish state and play its animation. */
    npc->CurAction = NPC_ACTION_VANISH;
    npc->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    call_sprite_setAnimation_npc_tickDisappearTimer_81169D8(1, (ObjectHeader *)npc);
    call_sprite_loadAnimationData_npc_tickDisappearTimer_81169D8((ObjectHeader *)npc);
    call_sprite_noShadow_npc_tickDisappearTimer_81169D8((ObjectHeader *)npc);
}

/* npc_tickDisappearTimer_81169D8: takes the NPC and its controller. */
Next npc_tickDisappearTimer_81169D8(void) {
    npc_tick_disappear_timer(G(S2008450, R5), G(Rec_npc_tick_disappear_timer_ctrl, R7));
    RETURN_TO_CALLER();
}

/* ── battle_reloadObjectSprite_8116A04 ── */
/* Constant for the frame flag bits (6 and 7) that request a sprite reload. */
enum { FRAME_RELOAD_FLAG_MASK = 0xC0 };

/* Action the object enters after its sprite is reloaded. */
enum { ACTION_AFTER_SPRITE_RELOAD = 8 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battle_reloadObjectSprite_8116A04(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_reloadObjectSprite_8116A04(u32 animationIndex,
                                                                              ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_reloadObjectSprite_8116A04(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void init_three_tables(void);

/* Reloads a battle object's sprite when its frame flags have bits 6 or 7 set:
 * restarts animation 0, loads its data, removes the shadow, queues the OAM
 * entries and moves the object to its post-reload action.
 * Original: battle_reloadObjectSprite_8116A04 (0x08116A04). */
void reload_battle_object_sprite(BattleObject *obj) {
    u32 frameFlags = call_sprite_getFrameParameters_battle_reloadObjectSprite_8116A04((ObjectHeader *)obj);

    /* Nothing to reload unless bit 6 or 7 of the frame flags is set. */
    if ((frameFlags & FRAME_RELOAD_FLAG_MASK) == 0) {
        return;
    }

    call_sprite_setAnimation_battle_reloadObjectSprite_8116A04(0, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    call_sprite_noShadow_battle_reloadObjectSprite_8116A04((ObjectHeader *)obj);
    init_three_tables();

    /* Set the object's current action to the state used after a sprite reload. */
    obj->CurAction = ACTION_AFTER_SPRITE_RELOAD;
}

Next battle_reloadObjectSprite_8116A04(void) {
    reload_battle_object_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setCurStateAndQueueOamForShadow_8116A28 ── */
void init_three_tables(void);

/* Set the object's CurState to destroy when the state byte the caller points at
 * already says destroy, then queue the shadow's OAM entries. */
void set_cur_state_and_queue_shadow_oam(BattleObject *battle_object, const u8 *state_byte) {
    if (*state_byte == CUR_STATE_DESTROY) {
        battle_object->CurState = CUR_STATE_DESTROY;
    }
    init_three_tables();
}

/* battleObject_setCurStateAndQueueOamForShadow_8116A28 (08116A28):
 * inputs r5 = battle object, r7 = pointer to its state byte; output r5 (left unchanged). */
Next battleObject_setCurStateAndQueueOamForShadow_8116A28(void) {
    set_cur_state_and_queue_shadow_oam(G(BattleObject, R5), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleCounterAndReturn_8116A3C ── */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);

/* Clears the sprite's scale counter and rebuilds the sprite as unscalable.
 * Returns offset_or_mask, from clear_counter_and_unscale(). */
u32 clear_sprite_scale_counter_sprite_clearScaleCounterAndReturn_8116A3C(ObjectHeader *scale_counter_addr) {
    return clear_counter_and_unscale(scale_counter_addr, 0).offset_or_mask;
}

/* sprite_clearScaleCounterAndReturn_8116A3C: clears the scale counter and returns to the caller.
 * The return address is held across the call. */
Next sprite_clearScaleCounterAndReturn_8116A3C(void) {
    u32 return_address = LR;
    R3 = clear_sprite_scale_counter_sprite_clearScaleCounterAndReturn_8116A3C(G(ObjectHeader, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_queueOamEntriesForBattleObjectStateShadow_8116A44 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sub_802FE28(u32 a1, u32 a2, u32 notUsed, u32 a4) {
    queue_sprite_oam_entry(a1, a2, notUsed, a4);
}

/* Number of OAM entries in each of the three fixed tables. */
enum {
    FIRST_TABLE_ENTRIES = 3,
    SECOND_TABLE_ENTRIES = 3,
    THIRD_TABLE_ENTRIES = 2,
};

/* Queue every entry of a table of (attr01, attr2) pairs, each on layer 0 at list position 1. */
static void run_table(Rec_dword_8116A94 *table, u32 count) {
    for (u32 i = 0; i < count; i++) {
        call_sub_802FE28(table[i].unk_00, table[i].unk_04, 0, 1);
    }
}

/* Queue the three fixed groups of OAM entries. */
void init_three_tables(void) {
    run_table(dword_8116A94, FIRST_TABLE_ENTRIES);
    run_table(dword_8116AB0, SECOND_TABLE_ENTRIES);
    run_table(dword_8116ACC, THIRD_TABLE_ENTRIES);
}

Next battle_queueOamEntriesForBattleObjectStateShadow_8116A44(void) {
    init_three_tables();
    RETURN_TO_CALLER();
}

/* ── epetMenuVariantDispatch_8116ADC ── */
VariantUpdateResult init_sprite_variant(S2008450 *spr, Rec_init_sprite_variant_player_slot *player_slot);
VariantUpdateResult dispatch_variant_then_update(BattleObject *obj,
                                                 Rec_sprite_scrollStepAndCullOffscreen_spriteRecord *record);
void reset_sprite_unscalable(S2008450 *sprite, u32 *offset_or_mask);

/* Per-frame update of a sprite of the PET menu.
 * Returns what the sprite update leaves; an ending object only changes the last of it. */
SpriteUpdateResult update_epet_menu_sprite(BattleObject *object, SpriteUpdateResult update) {
    S2008450 *sprite = (S2008450 *)object;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        update = init_sprite_variant(sprite, (Rec_init_sprite_variant_player_slot *)ePETMenuData).update;
        break;
    case CUR_STATE_UPDATE:
        update =
            dispatch_variant_then_update(object, (Rec_sprite_scrollStepAndCullOffscreen_spriteRecord *)ePETMenuData)
                .update;
        break;
    case CUR_STATE_DESTROY:
        reset_sprite_unscalable(sprite, &update.last_sub_frame);
        break;
    default: /* past the handler table */
        break;
    }
    return update;
}

/* epetMenuVariantDispatch_8116ADC(r5 = object, r2, r3) -> r2, r3 */
Next epetMenuVariantDispatch_8116ADC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SpriteUpdateResult before = {.palette_record = R2, .last_sub_frame = R3};
    SpriteUpdateResult update = update_epet_menu_sprite(G(BattleObject, R5), before);
    R2 = update.palette_record, R3 = update.last_sub_frame;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_navigationArrowInit_8116B00 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
CurPETNaviInfo read_cur_pet_navi(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
VariantUpdateResult dispatch_variant_then_update(BattleObject *obj,
                                                 Rec_sprite_scrollStepAndCullOffscreen_spriteRecord *record);

/* Team byte values stored at sprite offset 0. */
#define TEAM_A 0x23
#define TEAM_B 0x43

/* Animation index overrides. */
#define ANIM_DEFAULT_KIND 3
#define ANIM_PET_NAVI     8

enum {
    GUI_SPRITE_FROM_FALLBACK = 0, /* no sprite id of its own: the arrow's kind picks the sprite */
    GUI_SPRITE_BYTE3 = 0,
    ARROW_PALETTE_BANK = 0xD,
    ARROW_PALETTE = 1,
    ARROW_PRIORITY = 0,
    ARROW_X = 0x16,
    ARROW_X_MATCHING_SLOT = 0x1E, /* the player slot holds this arrow's kind */
    ARROW_Y = 0x20
};

/* Initialize a navigation arrow sprite: pack team byte, set animation,
 * configure palette/priority/coordinates, then dispatch its variant update. */
VariantUpdateResult init_sprite_variant(S2008450 *spr, Rec_init_sprite_variant_player_slot *player_slot) {
    ObjectHeader *header = (ObjectHeader *)spr;

    /* Store team byte: TEAM_B if kind is set, else TEAM_A. */
    u8 kind = spr->Param1;
    spr->Flags = kind ? TEAM_B : TEAM_A;

    /* Initialize the GUI sprite. */
    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_FROM_FALLBACK, kind, (uintptr_t)spr, GUI_SPRITE_BYTE3);

    /* Determine animation index; override for current PET navi. */
    u8 anim = spr->Param1;
    if (anim == ANIM_DEFAULT_KIND && read_cur_pet_navi().navi != 0) {
        anim = ANIM_PET_NAVI;
    }

    /* Configure sprite appearance. */
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(ARROW_PALETTE_BANK, header, (uintptr_t)spr);
    set_sprite_palette(ARROW_PALETTE, header);
    set_sprite_priority_sprite_setPriority_8002E14(ARROW_PRIORITY, (ObjectHeader *)spr);
    slot_store_halfword_and_clear_field(off_8116B90, spr);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);

    /* Enter the update state at its first action. */
    spr->CurState = CUR_STATE_UPDATE;
    spr->CurAction = 0;

    /* Compute display coordinates based on arrow kind and slot alignment. */
    u32 x, y;
    if (spr->Param2 != 0) {
        u8 k = spr->Param1;
        y = byte_8116BEC[k].unk_00_u8;
        x = (player_slot->unk_04 == k) ? ARROW_X_MATCHING_SLOT : ARROW_X;
    } else {
        x = ARROW_X;
        y = ARROW_Y;
    }
    set_sprite_coordinates(x, y, (BattleObject *)spr);

    /* Mark sprite as visible and active. */
    spr->AnimationLoaded = 1;
    spr->Animation = 0;

    /* Final variant dispatch; produces the output values. */
    return dispatch_variant_then_update((BattleObject *)spr,
                                        (Rec_sprite_scrollStepAndCullOffscreen_spriteRecord *)player_slot);
}

/* battleObject_navigationArrowInit_8116B00(r5 = sprite, r7 = player slot, r10, lr) -> r2 r3 r5 r10 r11 */
Next battleObject_navigationArrowInit_8116B00(void) {
    u32 saved = R4;
    VariantUpdateResult res = init_sprite_variant(G(S2008450, R5), G(Rec_init_sprite_variant_player_slot, R7));
    R2 = res.update.palette_record;
    R3 = res.update.last_sub_frame;
    R4 = saved;
    R5 = res.object;
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchVariantUpdate_8116B9C ── */
u32 sprite_fallingObjectStepDown(BattleObject *obj);
u32 battleObject_sprOutWindTick(BattleObject *obj, const u8 *windState);
u32 sprite_scrollStepAndCullOffscreen(Rec_sprite_scrollStepAndCullOffscreen_spriteRecord *spriteRecord,
                                      BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Variant numbers are byte offsets into the original handler table. */
enum { VARIANT_FALLING_OBJECT = 0, VARIANT_SPROUT_WIND = 4, VARIANT_SCROLLING_SPRITE = 8 };

/* Run the handler for this object's variant, then the common sprite update.
 * The handlers work on the same object that is then animated. The record is
 * read by the wind and scrolling variants only. */
VariantUpdateResult dispatch_variant_then_update(BattleObject *obj,
                                                 Rec_sprite_scrollStepAndCullOffscreen_spriteRecord *record) {
    VariantUpdateResult result;

    result.object = (uintptr_t)obj;
    switch (obj->CurAction) {
    case VARIANT_FALLING_OBJECT:
        result.object = sprite_fallingObjectStepDown(obj);
        break;
    case VARIANT_SPROUT_WIND:
        battleObject_sprOutWindTick(obj, (const u8 *)record);
        break;
    case VARIANT_SCROLLING_SPRITE:
        result.object = sprite_scrollStepAndCullOffscreen(record, obj);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    result.update = sprite_update_frame((ObjectHeader *)obj);
    return result;
}

/* sprite_dispatchVariantUpdate_8116B9C: r5 = object, r7 = variant record -> r2 r3 (from sprite_update), r5 */
Next sprite_dispatchVariantUpdate_8116B9C(void) {
    VariantUpdateResult result =
        dispatch_variant_then_update(G(BattleObject, R5), G(Rec_sprite_scrollStepAndCullOffscreen_spriteRecord, R7));
    R2 = result.update.palette_record;
    R3 = result.update.last_sub_frame;
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── sprite_fallingObjectStepDown_8116BC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_add_coordinates(u32 dx, u32 dy, BattleObject *obj_addr);

/* Position read back from sprite_getCoordinates. The wrapper below is register
 * form because sprite_getCoordinates has no typed C interface yet. */
SpriteCoords sprite_get_coordinates(BattleObject *sprite);
typedef struct {
    u32 x;
    u32 y;
} call_sprite_getCoordinates_result_sprite_fallingObjectStepDown_8116BC0;
/* generated wrapper: sprite_getCoordinates calls its typed function sprite_get_coordinates directly (C values, no guest registers) */
static inline call_sprite_getCoordinates_result_sprite_fallingObjectStepDown_8116BC0
call_sprite_getCoordinates_sprite_fallingObjectStepDown_8116BC0(BattleObject *sprite) {
    SpriteCoords result = sprite_get_coordinates(sprite);
    return (call_sprite_getCoordinates_result_sprite_fallingObjectStepDown_8116BC0){(u32)result.x, (u32)result.y};
}

/* Result of sprite_setCoordinates. Its fields are not used by this function. */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_fallingObjectStepDown_8116BC0(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Falling object: each step it moves FALL_STEP_UNITS down. Once its Y reaches the
 * landing row for its fall index (a halfword table at byte_8116BEC), it snaps
 * onto that row and moves to the landed state. */
#define FALL_STEP_UNITS   8 /* distance moved down per step */
#define FALL_STATE_LANDED 4 /* phase value: object has landed */

/* Returns the object's address, which is the value the object register holds after the step. */
u32 sprite_fallingObjectStepDown(BattleObject *obj) {
    BattleObject *obj_addr = obj;

    sprite_add_coordinates(0, FALL_STEP_UNITS, obj_addr);

    call_sprite_getCoordinates_result_sprite_fallingObjectStepDown_8116BC0 pos =
        call_sprite_getCoordinates_sprite_fallingObjectStepDown_8116BC0(obj_addr);

    /* Landing row for this fall index (halfword table, signed compare). */
    u32 fall_index = obj->Param1;
    s32 landing_y = byte_8116BEC[fall_index].unk_00;

    /* Reached the landing row: snap onto it and mark the object landed.
     * Otherwise the object is not down far enough yet and keeps falling. */
    if (landing_y <= (s32)pos.y) {
        call_sprite_setCoordinates_sprite_fallingObjectStepDown_8116BC0(pos.x, landing_y, obj_addr);
        obj->CurAction = FALL_STATE_LANDED;
    }

    return (uintptr_t)obj_addr;
}

Next sprite_fallingObjectStepDown_8116BC0(void) {
    R5 = sprite_fallingObjectStepDown(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_sprOutWindTick_8116BFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *adjust_sub_record_field_c(BattleObject *record_a, Rec_adjust_sub_record_field_c_record_b *record_b);
/* generated wrapper: record_adjustNthSubRecordFieldC_8116C40 calls its typed function adjust_sub_record_field_c directly (C values, no guest registers) */
static inline BattleObject *call_record_adjustNthSubRecordFieldC_8116C40(
    BattleObject *record_a, Rec_adjust_sub_record_field_c_record_b *record_b) {
    return adjust_sub_record_field_c(record_a, record_b);
}

void sub_8116C78_impl(BattleObject *sprite_ptr, Rec_sub_8116C78_impl_related_ptr *related_ptr);
/* generated wrapper: sprite_tickMatchPaletteAnim_8116C78 calls its typed function sub_8116C78_impl directly (C values, no guest registers) */
static inline BattleObject *call_sprite_tickMatchPaletteAnim_8116C78(BattleObject *sprite_ptr,
                                                                     Rec_sub_8116C78_impl_related_ptr *related_ptr) {
    sub_8116C78_impl(sprite_ptr, related_ptr);
    return sprite_ptr;
}

enum {
    WIND_STATE_EXPIRED = 8 /* wind state byte once the wind-out has fully run */
};

/* Advance the sprite-out wind effect of a battle object by one tick:
 * nudge the wind sub-record, then step the palette animation. Once the wind
 * has expired, queue the object for destruction.
 * Returns the wind state's address. */
u32 battleObject_sprOutWindTick(BattleObject *obj, const u8 *windState) {
    obj = call_record_adjustNthSubRecordFieldC_8116C40(obj, (Rec_adjust_sub_record_field_c_record_b *)windState);
    obj = call_sprite_tickMatchPaletteAnim_8116C78(obj, (Rec_sub_8116C78_impl_related_ptr *)windState);

    if (*windState == WIND_STATE_EXPIRED) {
        obj->CurAction = CUR_STATE_DESTROY;
    }

    return (uintptr_t)windState;
}

/* battleObject_sprOutWindTick_8116BFC(r5 = object, r7 = windState) -> r7; r5 is preserved */
Next battleObject_sprOutWindTick_8116BFC(void) {
    R7 = battleObject_sprOutWindTick(G(BattleObject, R5), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_scrollStepAndCullOffscreen_8116C14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_add_coordinates(u32 dx, u32 dy, BattleObject *obj);
/* generated wrapper: sprite_addCoordinates calls its typed function sprite_add_coordinates directly (C values, no guest registers) */
static inline void call_sprite_addCoordinates_sprite_scrollStepAndCullOffscreen_8116C14(u32 dx, u32 dy,
                                                                                        BattleObject *obj) {
    sprite_add_coordinates(dx, dy, obj);
}

SpriteCoords sprite_get_coordinates(BattleObject *sprite);
/* generated wrapper: sprite_getCoordinates calls its typed function sprite_get_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_getCoordinates_sprite_scrollStepAndCullOffscreen_8116C14(BattleObject *sprite) {
    SpriteCoords result = sprite_get_coordinates(sprite);
    return (u32)result.x;
}

void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);

enum {
    SCROLL_STEP_SCALE = 8, /* X distance moved per unit of the record's step value */
};

/* Scroll the sprite by its per-frame X step (the record's signed step value,
 * times 8), then check its resulting X coordinate. If it has moved past the
 * left edge (negative), clear its scale counter and make it unscalable.
 * Returns the sprite handle. */
u32 sprite_scrollStepAndCullOffscreen(Rec_sprite_scrollStepAndCullOffscreen_spriteRecord *spriteRecord,
                                      BattleObject *sprite) {
    s32 stepX = spriteRecord->unk_10 * SCROLL_STEP_SCALE;

    call_sprite_addCoordinates_sprite_scrollStepAndCullOffscreen_8116C14(stepX, 0, sprite);

    s32 posX = call_sprite_getCoordinates_sprite_scrollStepAndCullOffscreen_8116C14(sprite);
    if (posX < 0) {
        clear_scale_counter_and_make_unscalable((ObjectHeader *)sprite);
    }

    return (uintptr_t)sprite;
}

/* sprite_scrollStepAndCullOffscreen_8116C14: r5 = sprite, r7 = sprite record -> r5 */
Next sprite_scrollStepAndCullOffscreen_8116C14(void) {
    R5 = sprite_scrollStepAndCullOffscreen(G(Rec_sprite_scrollStepAndCullOffscreen_spriteRecord, R7),
                                           G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── epetMenu_resetSpriteUnscalable_8116C38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_epetMenu_resetSpriteUnscalable_8116C38(
    S2008450 *scale_counter_addr, u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Reset a sprite's scale counter and make it unscalable. The callee leaves the
 * sprite state, r0-r7 and the flags in place, so nothing is returned here.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void reset_sprite_unscalable(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_epetMenu_resetSpriteUnscalable_8116C38(sprite,
                                                                                                  offset_or_mask);
}

/* epetMenu_resetSpriteUnscalable_8116C38(r5 = sprite) -> returns to caller.
 * Original: push {lr}; bl sprite_clearScaleCounterAndMakeUnscalable_804668A; pop {pc} */
Next epetMenu_resetSpriteUnscalable_8116C38(void) {
    reset_sprite_unscalable(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── record_adjustNthSubRecordFieldC_8116C40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_adjust_sub_record_field_c_sub *record_getNthSubRecordPtr(BattleObject *record);
/* generated wrapper: record_getNthSubRecordPtr_8116CD4 calls its typed function record_getNthSubRecordPtr directly (C values, no guest registers) */
static inline Rec_adjust_sub_record_field_c_sub *call_record_getNthSubRecordPtr_8116CD4(BattleObject *record) {
    return record_getNthSubRecordPtr(record);
}

/* Bounds of the sub-record's field at +0xC and how far it moves per call. */
enum { SUB_FIELD_C_LOWER_BOUND = 22, SUB_FIELD_C_UPPER_BOUND = 30, SUB_FIELD_C_STEP = 2 };

/* Steps a sub-record's field at +0xC toward a bound, once per call.
 * If both records have the same byte at +4, the field rises toward the upper
 * bound and is clamped there. Otherwise it falls toward the lower bound and is
 * clamped there. Returns record_a unchanged. */
BattleObject *adjust_sub_record_field_c(BattleObject *record_a, Rec_adjust_sub_record_field_c_record_b *record_b) {
    Rec_adjust_sub_record_field_c_sub *sub = call_record_getNthSubRecordPtr_8116CD4(record_a);
    s32 limit;
    s32 step;
    bool rising;

    if (record_b->unk_04 == record_a->Param1) {
        limit = SUB_FIELD_C_UPPER_BOUND;
        step = SUB_FIELD_C_STEP;
        rising = true;
    } else {
        limit = SUB_FIELD_C_LOWER_BOUND;
        step = -SUB_FIELD_C_STEP;
        rising = false;
    }

    /* The sum is signed, so the clamp compares signed values. */
    s32 next = sub->unk_0C + step;

    s32 value;
    if (rising) {
        value = (next >= limit) ? limit : next; /* clamp at the upper bound */
    } else {
        value = (next <= limit) ? limit : next; /* clamp at the lower bound */
    }

    sub->unk_0C = value;
    return record_a;
}

/* record_adjustNthSubRecordFieldC_8116C40: the first record is passed through as the result. */
Next record_adjustNthSubRecordFieldC_8116C40(void) {
    R5 = (u32)(uintptr_t)adjust_sub_record_field_c(G(BattleObject, R5), G(Rec_adjust_sub_record_field_c_record_b, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_tickMatchPaletteAnim_8116C78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_sub_8116C78(u32 bank, ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_8116C78(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

/* Palette bank used by the match animation and by the default (non-matching) state. */
enum {
    PALETTE_BANK_NO_MATCH = 0xD,
    PALETTE_BANK_MATCH = 0xC,
};

/* Bit 6 of the sprite's control byte: set while the sprite takes part in a match. */
#define SPRITE_FLAG_MATCH 0x40

/* Layout of one entry in the two-entry animation table byte_8116CCC. */
enum {
    TABLE_ENTRY_BANK = 0,
    TABLE_ENTRY_PALETTE = 1,
    TABLE_ENTRY_NEXT_FRAME = 2,
    TABLE_ENTRY_NEXT_TIMER = 3,
    TABLE_ENTRY_SIZE = 4,
};

/* Advance a battle sprite's sub-palette animation state and apply the result.
 *
 * sprite_ptr (r5): the sprite's state block.  Byte 0 bit 6 is a "match"
 * flag, byte 4 is the alliance ID, byte 0xC is the current frame index,
 * byte 0xD is a per-frame countdown timer.
 * related_ptr (r7): a second object whose byte 4 is compared against
 * the sprite's alliance to decide whether the sprite participates in the
 * match animation.
 *
 * If the alliances match we switch to an animated palette-bank pair and
 * tick the timer from a small two-entry table (byte_8116CCC).  If the
 * timer reaches zero we load the next entry's frame/timer pair.  Either
 * way the (possibly default) bank and palette are handed to the sprite
 * helpers, and bit 6 of byte 0 is cleared. */
void sub_8116C78_impl(BattleObject *sprite_ptr, Rec_sub_8116C78_impl_related_ptr *related_ptr) {
    u32 bank = PALETTE_BANK_NO_MATCH;
    u32 palette = 1;
    bool animate = false;

    if (related_ptr->unk_04 == sprite_ptr->Param1) {
        bank = PALETTE_BANK_MATCH;
        palette = 0;
        animate = true;
    }

    /* Clear the match flag (bit 6) in the sprite's control byte. */
    sprite_ptr->Flags = sprite_ptr->Flags & ~SPRITE_FLAG_MATCH;

    if (animate) {
        const u8 *tbl = byte_8116CCC;
        u32 off = sprite_ptr->DirectionAngle * TABLE_ENTRY_SIZE;
        bank = tbl[off + TABLE_ENTRY_BANK];
        palette = tbl[off + TABLE_ENTRY_PALETTE];

        /* Decrement the frame timer (32-bit wrap mirrors the original SUBS). */
        u32 new_timer = sprite_ptr->MoveSubState - 1;
        sprite_ptr->MoveSubState = new_timer;

        /* On underflow (timer was 0) load the next frame/timer pair. */
        if ((s32)new_timer < 0) {
            sprite_ptr->DirectionAngle = tbl[off + TABLE_ENTRY_NEXT_FRAME];
            sprite_ptr->MoveSubState = tbl[off + TABLE_ENTRY_NEXT_TIMER];
        }
    }

    call_sprite_setSubEntryPaletteBank_800304A_sub_8116C78(bank, (ObjectHeader *)sprite_ptr);
    call_sprite_setPalette_sub_8116C78(palette, (ObjectHeader *)sprite_ptr);
}

Next sprite_tickMatchPaletteAnim_8116C78(void) {
    sub_8116C78_impl(G(BattleObject, R5), G(Rec_sub_8116C78_impl_related_ptr, R7));
    RETURN_TO_CALLER();
}

/* ── record_getNthSubRecordPtr_8116CD4 ── */
enum { SUB_RECORD_STRIDE = 16 };

/* One of the sixteen equally sized sub-record slots inside a record; layout as this function uses it. */
typedef union {
    Rec_adjust_sub_record_field_c_sub sub;
    u8 bytes[SUB_RECORD_STRIDE];
} SubRecordSlot;

/* Return the address of the Nth sub-record of a record. The sub-record index is
 * the high nibble of the header byte at +2, and each sub-record is 16 bytes. */
Rec_adjust_sub_record_field_c_sub *record_getNthSubRecordPtr(BattleObject *record) {
    SubRecordSlot *slots = (SubRecordSlot *)record;
    return &slots[record->SpriteOffset >> 4].sub;
}

/* record_getNthSubRecordPtr_8116CD4(r5 = record) -> r0 = sub-record pointer */
Next record_getNthSubRecordPtr_8116CD4(void) {
    R0 = (u32)(uintptr_t)record_getNthSubRecordPtr(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchBehaviorStep_8116CE0 ── */
SpriteUpdateResult init_battle_sprite_and_run_step(u32 fallback_sprite, S2008450 *obj, u32 object_addr);
SpriteUpdateResult battle_run_behavior_step(BattleObject *object);
void forward_clear_scale_unscalable(S2008450 *sprite, u32 *offset_or_mask);

/* Per-frame update of a menu sprite that runs a behaviour step.
 * Returns what the sprite update leaves; an ending object only changes the last of it. */
SpriteUpdateResult update_behavior_sprite(BattleObject *object, SpriteUpdateResult update) {
    S2008450 *sprite = (S2008450 *)object;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        update = init_battle_sprite_and_run_step(CUR_STATE_INITIALIZE, sprite, (uintptr_t)object);
        break;
    case CUR_STATE_UPDATE:
        update = battle_run_behavior_step(object);
        break;
    case CUR_STATE_DESTROY:
        forward_clear_scale_unscalable(sprite, &update.last_sub_frame);
        break;
    default: /* past the handler table */
        break;
    }
    return update;
}

/* battleObject_dispatchBehaviorStep_8116CE0(r5 = object, r2, r3) -> r2, r3 */
Next battleObject_dispatchBehaviorStep_8116CE0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SpriteUpdateResult before = {.palette_record = R2, .last_sub_frame = R3};
    SpriteUpdateResult update = update_behavior_sprite(G(BattleObject, R5), before);
    R2 = update.palette_record, R3 = update.last_sub_frame;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteType23_8116D00 ── */
enum {
    GUI_SPRITE_ID = 2,                                       /* entry of the GUI sprite table */
    GUI_SPRITE_BYTE3_battle_initSpriteType23_8116D00 = 0x80, /* initial value of the sprite's byte +3 */
    SPRITE_PALETTE_BANK = 0xC,
    SPRITE_SLOT_VALUE = 0x38B, /* halfword stored in the sprite's sub-entry slot */

    START_ACTION_DEFAULT = 0,
    START_ACTION_VARIANT = 4,

    SPRITE_X_DEFAULT = 0x11A,
    SPRITE_X_VARIANT = 0xAA,
    SPRITE_Y = 0x97,
};

void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult battle_run_behavior_step(BattleObject *object);

/* Initialize a battle sprite object (type 0x23) with its animation, palette and
 * slot settings, put it on screen, then run its first behavior step.
 * fallback_sprite is used by initGuiSprite when the table entry asks for it. */
SpriteUpdateResult init_battle_sprite_and_run_step(u32 fallback_sprite, S2008450 *obj, u32 object_addr) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_ID, fallback_sprite, object_addr,
                                          GUI_SPRITE_BYTE3_battle_initSpriteType23_8116D00);

    /* Start the animation chosen by the object's first parameter */
    u8 anim_id = obj->Param1;
    obj->Animation = anim_id;
    obj->AnimationLoaded = anim_id;

    set_sprite_animation_sprite_setAnimation(header, anim_id);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(SPRITE_PALETTE_BANK, header, object_addr);
    set_sprite_palette(0, header);
    set_sprite_priority_sprite_setPriority_8002E14(0, header);

    slot_store_halfword_and_clear_field(SPRITE_SLOT_VALUE, obj);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);

    obj->CurState = CUR_STATE_UPDATE;

    /* The second parameter selects the other screen position and starting action */
    u32 x_coord = SPRITE_X_DEFAULT;
    u8 start_action = START_ACTION_DEFAULT;
    if (obj->Param2 != 0) {
        x_coord = SPRITE_X_VARIANT;
        start_action = START_ACTION_VARIANT;
    }
    obj->CurAction = start_action;

    set_sprite_coordinates(x_coord, SPRITE_Y, (BattleObject *)obj);

    return battle_run_behavior_step((BattleObject *)obj);
}

/* battle_initSpriteType23_8116D00(r5 = battle sprite ptr, r1 = gui arg) */
Next battle_initSpriteType23_8116D00(void) {
    SpriteUpdateResult update = init_battle_sprite_and_run_step(R1, G(S2008450, R5), R5);
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_objectRunBehaviorStep_8116D6C ── */
u32 move_sprite_left_until_x170(BattleObject *obj);
u32 petMenu_updateSpriteVisibility(S2008450 *sprite);
BattleObject *battle_stepForwardAnimWait(BattleObject *sprite);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Behavior byte of the object: a byte offset into the behavior handler table. */
enum { BEHAVIOR_DRIFT_LEFT = 0, BEHAVIOR_PET_MENU_VISIBILITY = 4, BEHAVIOR_STEP_FORWARD_WAIT = 8 };

/* Runs the object's behavior handler, then updates its sprite. */
SpriteUpdateResult battle_run_behavior_step(BattleObject *object) {
    switch (object->CurAction) {
    case BEHAVIOR_DRIFT_LEFT:
        move_sprite_left_until_x170(object);
        break;
    case BEHAVIOR_PET_MENU_VISIBILITY:
        petMenu_updateSpriteVisibility((S2008450 *)object);
        break;
    case BEHAVIOR_STEP_FORWARD_WAIT:
        battle_stepForwardAnimWait(object);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
    return sprite_update_frame((ObjectHeader *)object);
}

/* battle_objectRunBehaviorStep_8116D6C(the battle object). Outputs are what the sprite update leaves. */
Next battle_objectRunBehaviorStep_8116D6C(void) {
    SpriteUpdateResult update = battle_run_behavior_step(G(BattleObject, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_moveSpriteLeftUntilX170_8116D90 ── */
SpriteCoords sprite_get_coordinates(BattleObject *sprite);
typedef struct {
    u32 x;
    u32 y;
} call_sprite_getCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90;
/* generated wrapper: sprite_getCoordinates calls its typed function sprite_get_coordinates directly (C values, no guest registers) */
static inline call_sprite_getCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90
call_sprite_getCoordinates_battle_moveSpriteLeftUntilX170_8116D90(BattleObject *sprite) {
    SpriteCoords result = sprite_get_coordinates(sprite);
    return (call_sprite_getCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90){(u32)result.x, (u32)result.y};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_battle_moveSpriteLeftUntilX170_8116D90(u32 x, u32 y,
                                                                                     BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

u32 sprite_add_coordinates(u32 dx, u32 dy, BattleObject *obj);

/* battle_moveSpriteLeftUntilX170_8116D90 at 0x08116D90.
 * Moves the sprite 16 px left. Once its X is at or left of 170,
 * it snaps X to 170 and advances the object's action to 4.
 * Returns the address of the object, which the caller keeps using. */

#define MOVE_STEP_LEFT        0xFFFFFFF0u /* -16 */
#define MOVE_STOP_X           0xAA        /* 170 */
#define ACTION_REACHED_STOP_X 4

u32 move_sprite_left_until_x170(BattleObject *obj) {
    sprite_add_coordinates(MOVE_STEP_LEFT, 0, obj);

    call_sprite_getCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90 pos =
        call_sprite_getCoordinates_battle_moveSpriteLeftUntilX170_8116D90(obj);

    /* Signed compare: keep drifting while X is still right of the stop point. */
    if ((s32)pos.x > MOVE_STOP_X) {
        return (uintptr_t)obj;
    }

    call_sprite_setCoordinates_battle_moveSpriteLeftUntilX170_8116D90(MOVE_STOP_X, pos.y, obj);
    obj->CurAction = ACTION_REACHED_STOP_X;
    return (uintptr_t)obj;
}

/* Adapter: the object comes in the object register and is written back. */
Next battle_moveSpriteLeftUntilX170_8116D90(void) {
    R5 = move_sprite_left_until_x170(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── petMenu_updateSpriteVisibility_8116DB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_petMenu_updateSpriteVisibility_8116DB4(u32 animationIndex,
                                                                                   ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_loadAnimationData_petMenu_updateSpriteVisibility_8116DB4(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_petMenu_updateSpriteVisibility_8116DB4(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_update_petMenu_updateSpriteVisibility_8116DB4(ObjectHeader *header) {
    sprite_update_frame(header);
    return header;
}

enum {
    /* position of the menu substate byte within the PET menu data */
    PET_MENU_SUBSTATE_INDEX = A_byte_200DF24 - A_ePETMenuData,
    /* substate during which the sprite is shown */
    PET_MENU_SUBSTATE_SPRITE_VISIBLE = 8,
    /* value of the first PET menu data byte that marks the sprite */
    PET_MENU_STATE_DONE = 8,
    /* mark stored in the sprite's action byte; a menu sprite, not a battle object's delay wait */
    PET_SPRITE_ACTION_DONE = 8
};

/* Pet menu sprite: visible only while the pet menu substate is the sprite's one.
 * Each visibility change resets the sprite's animation. Returns the sprite
 * pointer, which the callees may update. */
u32 petMenu_updateSpriteVisibility(S2008450 *sprite) {
    u8 visible = 0;
    if (ePETMenuData[PET_MENU_SUBSTATE_INDEX] == PET_MENU_SUBSTATE_SPRITE_VISIBLE) {
        visible = 1;
    }

    sprite->Animation = visible;
    if (visible != sprite->AnimationLoaded) {
        sprite->AnimationLoaded = visible;
        call_sprite_setAnimation_petMenu_updateSpriteVisibility_8116DB4(visible, ((ObjectHeader *)sprite));
        sprite =
            (S2008450 *)call_sprite_loadAnimationData_petMenu_updateSpriteVisibility_8116DB4(((ObjectHeader *)sprite));
        call_sprite_noShadow_petMenu_updateSpriteVisibility_8116DB4(((ObjectHeader *)sprite));
    }

    sprite = (S2008450 *)call_sprite_update_petMenu_updateSpriteVisibility_8116DB4(((ObjectHeader *)sprite));

    /* Once the menu reaches its done state, mark the sprite as done too. */
    if (ePETMenuData[0] == PET_MENU_STATE_DONE) {
        sprite->CurAction = PET_SPRITE_ACTION_DONE;
    }
    return (uintptr_t)sprite;
}

/* petMenu_updateSpriteVisibility_8116DB4: r5 -> r5 */
Next petMenu_updateSpriteVisibility_8116DB4(void) {
    R5 = petMenu_updateSpriteVisibility(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepForwardAnimWait_8116DEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_add_coordinates(u32 dx, u32 dy, BattleObject *obj);
/* generated wrapper: sprite_addCoordinates calls its typed function sprite_add_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_addCoordinates_battle_stepForwardAnimWait_8116DEC(u32 dx, u32 dy, BattleObject *obj) {
    return sprite_add_coordinates(dx, dy, obj);
}

/* Pose of the step-forward animation, passed to sprite_addCoordinates. */
enum { STEP_FORWARD_POSE = 0x16 };

/* Sprite X coordinate at which the step-forward animation is finished. */
enum { STEP_FORWARD_END_X = 0x11A };

/* Object state once the step-forward animation has finished. */
enum { STATE_STEP_FORWARD_DONE = 8 };

/* Step the object forward (pose STEP_FORWARD_POSE, X offset 0, Y offset 0).
 * Once the returned X reaches STEP_FORWARD_END_X, mark the object finished.
 * Returns the object, which the call leaves unchanged. */
BattleObject *battle_stepForwardAnimWait(BattleObject *sprite) {
    u32 newX = call_sprite_addCoordinates_battle_stepForwardAnimWait_8116DEC(STEP_FORWARD_POSE, 0, sprite);
    if ((s32)newX < STEP_FORWARD_END_X) {
        return sprite;
    }
    sprite->CurState = STATE_STEP_FORWARD_DONE;
    return sprite;
}

/* battle_stepForwardAnimWait_8116DEC: the sprite object comes in and is returned unchanged. */
Next battle_stepForwardAnimWait_8116DEC(void) {
    R5 = (u32)battle_stepForwardAnimWait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleAndMakeUnscalable_8116E08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8116E08(S2008450 *scale_counter_addr,
                                                                                      u32 *offset_or_mask) {
    *offset_or_mask = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, 0).offset_or_mask;
}

/* Tail-forwards to sprite_clearScaleCounterAndMakeUnscalable_804668A with r5 as its argument.
 * The callee leaves r2, r3 and r5 as its own results, so nothing is copied back here.
 * offset_or_mask is set from the last clear_scale_counter_and_make_unscalable call. */
void forward_clear_scale_unscalable(S2008450 *sprite, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8116E08(sprite, offset_or_mask);
}

/* sprite_clearScaleAndMakeUnscalable_8116E08(r5 = sprite) -> r2, r3 */
Next sprite_clearScaleAndMakeUnscalable_8116E08(void) {
    forward_clear_scale_unscalable(G(S2008450, R5), &R3);
    RETURN_TO_CALLER();
}
