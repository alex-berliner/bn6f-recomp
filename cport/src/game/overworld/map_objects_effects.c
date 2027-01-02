/*
 * overworld/map_objects_effects.c
 * UNSURE: Map objects of types 9 to 0x10: small effects and moving scenery.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_ai_dispatchBeastSp_80A6E98 ── */
/* Prototypes of the three beast-SP state handlers. */
void init_beast_sp_enemy(OverworldMapObject *obj);
u32 battleObject_updateAnimationBody(OverworldMapObject *object, Rec_battleObject_updateAnimationBody_record *record);
UnscalableResult free_map_object_slot(OverworldMapObject *object_slot);

/* Byte offsets into the handler table, as held in the object's current state. */
enum {
    STATE_INIT_battle_ai_dispatchBeastSp_80A6E98 = 0,
    STATE_UPDATE_battle_ai_dispatchBeastSp_80A6E98 = 4,
    STATE_RELEASE_battle_ai_dispatchBeastSp_80A6E98 = 8
};

/* Runs the beast-SP handler for this object's current state: initialize the enemy,
 * update its animation, or release its map object slot. */
static void battle_ai_dispatchBeastSp(BattleObject *obj, OverworldMapObject *object_address) {
    switch (obj->CurState) {
    case STATE_INIT_battle_ai_dispatchBeastSp_80A6E98:
        init_beast_sp_enemy((OverworldMapObject *)obj);
        break;
    case STATE_UPDATE_battle_ai_dispatchBeastSp_80A6E98:
        /* The update handler works from the beast-SP record. */
        battleObject_updateAnimationBody(object_address, (Rec_battleObject_updateAnimationBody_record *)&unk_2011A90);
        break;
    case STATE_RELEASE_battle_ai_dispatchBeastSp_80A6E98:
        free_map_object_slot((OverworldMapObject *)obj);
        break;
    default:
        break; /* past the handler table: not a valid state */
    }
}

/* battle_ai_dispatchBeastSp_80A6E98: r5 = battle object. Leaves r6 = unk_2011A90 for the handlers. */
Next battle_ai_dispatchBeastSp_80A6E98(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    R6 = A_unk_2011A90;
    battle_ai_dispatchBeastSp(G(BattleObject, R5), G(OverworldMapObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastSpEnemy_80A6EBC ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 lookup_map_table_value(BattleObject *obj);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void load_beast_sp_enemy_stats(OverworldMapObject *obj);
u32 battleObject_stepAnimation(OverworldMapObject *obj, Rec_battleObject_updateAnimationBody_record *record);

enum {
    BEAST_SP_SPRITE_FLAGS = 0x80,
    BEAST_SP_MAP_SPRITE_CATEGORY = 0x1C,
    BEAST_SP_MAP_SPRITE_INDEX = 0x2F,
    BEAST_SP_PALETTE = 1,
    BEAST_SP_ANIMATION = 0x11,
    BEAST_SP_MAP_STATE_UPDATE = 4,
    EVENT_5E5_HIGH = 0x05,
    EVENT_5E5_LOW = 0xE5
};

/* A place on a map, in pixels */
typedef struct {
    u16 X, Y;
} MapPlace;

/* Set up the beast that stands on the map, at the place that the map's table gives. A map without one leaves it without
 * a place. */
void init_beast_sp_enemy(OverworldMapObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(BEAST_SP_SPRITE_FLAGS, BEAST_SP_MAP_SPRITE_CATEGORY, BEAST_SP_MAP_SPRITE_INDEX,
                                   header);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_priority_sprite_setPriority_8002E14(apply_layer_effect_to_ow_object((LayerPoint *)&obj->X), header);
    set_sprite_palette(BEAST_SP_PALETTE, header);

    const MapPlace *place = (const MapPlace *)(uintptr_t)lookup_map_table_value((BattleObject *)obj);
    if (place == NULL) {
        return;
    }
    obj->X = place->X << 16;
    obj->Y = place->Y << 16;
    obj->Z = 0;
    obj->ExtraWord2c = 0;
    obj->ExtraWord34 = 0;
    obj->Param3 = 0;
    obj->ExtraWord38 = BEAST_SP_ANIMATION;

    EventFlagByte flag = story_flag_test_from_immediate(EVENT_5E5_HIGH, EVENT_5E5_LOW);
    if (flag.value & flag.mask) {
        load_beast_sp_enemy_stats(obj);
    }
    obj->CurState = BEAST_SP_MAP_STATE_UPDATE;
    battleObject_stepAnimation(obj, (Rec_battleObject_updateAnimationBody_record *)&unk_2011A90);
}

/* battleObject_initBeastSpEnemy_80A6EBC(r5 = object); its dispatcher always has r6 = unk_2011A90 */
Next battleObject_initBeastSpEnemy_80A6EBC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_beast_sp_enemy(G(OverworldMapObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateAnimation_80A6F2C ── */
u32 cutscene_isAtOriginalScriptPos(void);
u32 cutscene_checkOriginalCutsceneScriptPos(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
void battle_object_step_reqBBS_stepTwoAnimSequence_80A7160(OverworldMapObject *obj, LogoScreenState *owner,
                                                           u32 timer_arg);
void battleObject_stepBeastOut(OverworldMapObject *obj);
void check_player_in_box_trigger(OverworldMapObject *obj, Rec_check_player_in_box_trigger_state *state);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 copy_pwr_atk_fields_to_temp_buffer(BattleObject *obj);

enum {
    ANIMATION_HOLD_CHATBOX_FLAGS = 0x80, /* chatbox event flag that holds back the Beast Out step */
    STEP_TYPE_TWO_ANIM_SEQUENCE = 1,     /* record type that plays the two-animation sequence */
    BEAST_OBJECT_STATE_DONE = 8          /* object state set when there is no sequence to play */
};

/* battleObject_updateAnimation_80A6F2C (0x080A6F2C) and its shared tail at loc_80A6F66. */

/* Shared tail (loc_80A6F66): run the sprite update, then copy the power/attack fields.
 * Returns what the copy returns. */
static u32 battleObject_animTail(OverworldMapObject *obj) {
    sprite_update_frame((ObjectHeader *)obj);
    return copy_pwr_atk_fields_to_temp_buffer((BattleObject *)obj);
}

/* Animation step for one battle object. */
u32 battleObject_stepAnimation(OverworldMapObject *obj, Rec_battleObject_updateAnimationBody_record *record) {
    /* Skip the animation step while a cutscene script or the chatbox is active. */
    if (cutscene_isAtOriginalScriptPos() != 0) {
        return battleObject_animTail(obj);
    }

    u32 script_match = cutscene_checkOriginalCutsceneScriptPos();
    if (script_match != 0) {
        return battleObject_animTail(obj);
    }

    if (chatbox_mask_eFlags(ANIMATION_HOLD_CHATBOX_FLAGS) != 0) {
        return battleObject_animTail(obj);
    }

    if (record->unk_09 == STEP_TYPE_TWO_ANIM_SEQUENCE) {
        /* Play the sequence if the object's extra word is set, else finish the object. */
        if (obj->ExtraWord34 != 0) {
            battle_object_step_reqBBS_stepTwoAnimSequence_80A7160(obj, (LogoScreenState *)record, script_match);
        } else {
            obj->CurState = BEAST_OBJECT_STATE_DONE;
        }
        return battleObject_animTail(obj);
    }

    /* Any other type: step the beast out, then check the player's trigger box. */
    battleObject_stepBeastOut(obj);
    check_player_in_box_trigger(obj, (Rec_check_player_in_box_trigger_state *)record);
    return battleObject_animTail(obj);
}

/* Entry used by other files, which hold the object as an address. */
u32 battleObject_updateAnimationBody(OverworldMapObject *object, Rec_battleObject_updateAnimationBody_record *record) {
    return battleObject_stepAnimation(object, record);
}

/* battleObject_updateAnimation_80A6F2C: the original's push/pop keeps the saved registers. */
Next battleObject_updateAnimation_80A6F2C(void) {
    u32 saved_r4 = R4;
    R2 = battleObject_stepAnimation(G(OverworldMapObject, R5), G(Rec_battleObject_updateAnimationBody_record, R6));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* Entry at loc_80A6F66. The caller's pushed frame is popped here. */
Next loc_80A6F66(void) {
    R2 = battleObject_animTail(G(OverworldMapObject, R5));
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── battleObject_releaseMapObjectSlot_80A6F70 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free the overworld map object slot and hand back what the free routine reports. */
UnscalableResult free_map_object_slot(OverworldMapObject *object_slot) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object_slot);
}

/* Free the overworld map object slot used by a battle object. */
void release_map_object_slot(OverworldMapObject *object_slot) {
    free_map_object_slot(object_slot);
}

Next battleObject_releaseMapObjectSlot_80A6F70(void) {
    u32 return_addr = LR;
    UnscalableResult freed = free_map_object_slot(G(OverworldMapObject, R5));
    R2 = freed.flag_word;
    R3 = freed.offset_or_mask;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepBeastOut_80A6F78 ── */
void set_charge_params_from_table(BattleObject *obj_addr);
void update_beast_out_sprite(OverworldMapObject *obj);
u32 pick_beast_sp_face(OverworldMapObject *obj);

/* Moves one coordinate toward its target by step. Returns true if it moved.
 * Does nothing if already at the target or if the remaining distance is smaller than step. */
static bool step_coordinate_toward_target(s32 *coordinate, s32 target, s32 step) {
    s32 position = *coordinate;

    if (position == target) {
        return false;
    }

    if (position < target) {
        if (target - position < step) {
            return false;
        }
        position += step;
    } else {
        if (position - target < step) {
            return false;
        }
        position -= step;
    }

    *coordinate = position;
    return true;
}

/* Beast-out movement step. Each axis moves toward its target by the step size the
 * Beast SP face picker returns. If an axis would overshoot, it is left alone.
 * If neither axis moved, the phase counter (Param3) advances.
 * Here the Timer word holds the X target and ExtraWord28 the Y target. */
void battleObject_stepBeastOut(OverworldMapObject *obj) {
    set_charge_params_from_table((BattleObject *)obj);
    update_beast_out_sprite(obj);

    s32 step = pick_beast_sp_face(obj);

    bool moved_x = step_coordinate_toward_target(&obj->X, obj->Timer, step);
    bool moved_y = step_coordinate_toward_target(&obj->Y, obj->ExtraWord28, step);

    if (!moved_x && !moved_y) {
        obj->Param3++;
    }
}

/* battleObject_stepBeastOut_80A6F78(r5 = object) -> no results; r5/r6 are preserved. */
Next battleObject_stepBeastOut_80A6F78(void) {
    battleObject_stepBeastOut(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setObjectChargeParamsFromTable_80A6FDC ── */
/* Charge-parameter table, indexed as table[kind][variant][step], where the
 * object's Param2 is the kind, Param1 the variant and Param3 the step. A value
 * of CHARGE_LIST_END in a at a step marks the end of that list: the step
 * counter in the object resets to 0 and the lookup is retried. */
#define CHARGE_LIST_END 0xFF

/* One step of a charge list, layout as this function uses it. */
typedef struct {
    u16 a;
    u16 b;
} ChargeParamEntry;

/* Loads the charge parameters for the object's current kind, variant and step
 * into the object. If the step points at the list terminator, the step is
 * reset to 0 and the lookup is repeated. */
void set_charge_params_from_table(BattleObject *obj) {
    for (;;) {
        /* Each word of a kind's table is the address of one variant's list. */
        ChargeParamEntry **variantLists = (ChargeParamEntry **)off_80A7010[obj->Param2];
        ChargeParamEntry *list = variantLists[obj->Param1];
        ChargeParamEntry *entry = &list[obj->Param3];

        u16 paramA = entry->a;
        if (paramA == CHARGE_LIST_END) {
            obj->Param3 = 0; /* wrap to start of list and retry */
            continue;
        }

        u16 paramB = entry->b;
        /* The words at the HP and NameID offsets receive param a and b << 16
         * (the first is one word store starting at HP). */
        *(u32 *)&obj->HP = paramA << 16;
        obj->NameIDAndChip = paramB << 16;
        return;
    }
}

/* Entry point: takes the battle object. No outputs. */
Next battle_setObjectChargeParamsFromTable_80A6FDC(void) {
    set_charge_params_from_table(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateBeastOutSprite_80A704C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_updateBeastOutSprite_80A704C(u32 animationIndex,
                                                                                      ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_updateBeastOutSprite_80A704C(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_updateBeastOutSprite_80A704C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Turns a beast-out sprite to face its target: looks up the animation for the
 * angle from the reference point (fields 0xC/0x10) to the position (0x24/0x28)
 * and, if it differs from the current one (0x2C), switches to it. */
void update_beast_out_sprite(OverworldMapObject *obj) {
    u32 dx = obj->Timer - obj->X;
    u32 dy = obj->ExtraWord28 - obj->Y;

    u32 octant = call_battle_calcAngleOctant_800118A(dx, dy);
    if (octant == 0) {
        return;
    }

    /* Animation id for this octant, from the table at byte_80A7084. */
    u8 anim = byte_80A7084[octant];
    if (anim == obj->ExtraWord2c) {
        return;
    }

    call_sprite_setAnimation_battleObject_updateBeastOutSprite_80A704C(anim, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battleObject_updateBeastOutSprite_80A704C((ObjectHeader *)obj);
    call_sprite_noShadow_battleObject_updateBeastOutSprite_80A704C((ObjectHeader *)obj);
    obj->ExtraWord2c = anim;
}

/* battleObject_updateBeastOutSprite_80A704C: r5 = battle object; r5 is preserved. */
Next battleObject_updateBeastOutSprite_80A704C(void) {
    update_beast_out_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_pickBeastSpFace_80A708C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AngleResult calc_angle(u32 first, u32 second);
/* generated wrapper: calcAngle_800117C calls its typed function calc_angle directly (C values, no guest registers) */
static inline u32 call_calcAngle_800117C(u32 first, u32 second) {
    return calc_angle(first, second).angle;
}

/* Angles (256 units per full turn) that select the alternate face. */
enum {
    ALT_FACE_ANGLE = 0x20,         /* an eighth of a turn */
    ALT_FACE_OPPOSITE_ANGLE = 0xA0 /* half a turn further */
};

/* Picks the face word for a beast-SP object from the angle between two
 * coordinate pairs. The two alternate-face angles select table entry 1,
 * anything else selects entry 0. The chosen word is stored on the object
 * and returned. */
u32 pick_beast_sp_face(OverworldMapObject *obj) {
    u32 dx = obj->Timer - obj->X;
    u32 dy = obj->ExtraWord28 - obj->Y;
    u32 angle = call_calcAngle_800117C(dx, dy);

    u32 index = 0;
    if (angle == ALT_FACE_ANGLE || angle == ALT_FACE_OPPOSITE_ANGLE) {
        index = 1;
    }

    u32 face = byte_80A70B8[index];
    obj->ExtraWord30 = face;
    return face;
}

/* battleObject_pickBeastSpFace_80A708C: r5 = object -> r0 = picked face word.
 * The store to the object happens inside the typed function. */
Next battleObject_pickBeastSpFace_80A708C(void) {
    R0 = pick_beast_sp_face(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_resolveMapTableEntry_80A70C0 ── */
enum { DEFAULT_MAP_SLOT = 3, MAP_TABLE_ROW_SIZE = 4 };

/* Beast Out maps use their map number. Other maps share the default slot. */
u32 lookup_map_table_value(BattleObject *obj) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_index;

    if (game_state->MapGroup == MAP_GROUP_BEAST_OUT) {
        map_index = game_state->MapNumber;
    } else {
        map_index = DEFAULT_MAP_SLOT;
    }

    obj->Param2 = map_index;

    u32 table_entry = off_80A70EC[map_index];
    u32 row_offset = obj->Param1 * MAP_TABLE_ROW_SIZE;
    return table_entry + row_offset;
}

/* battleObject_resolveMapTableEntry_80A70C0(object) -> r0 */
Next battleObject_resolveMapTableEntry_80A70C0(void) {
    R0 = lookup_map_table_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastOut_checkPlayerInBoxTrigger_80A70FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} call_ReadOWPlayerObjectCoords_result_battle_beastOut_checkPlayerInBoxTrigger_80A70FC;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_battle_beastOut_checkPlayerInBoxTrigger_80A70FC
call_ReadOWPlayerObjectCoords_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_battle_beastOut_checkPlayerInBoxTrigger_80A70FC){result.x, result.y,
                                                                                                  result.z};
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline u32 call_overworldObject_withinBoxCheck_signed_80011D6(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
    return overworld_box_check(x, y, box_x, box_y, size).inside;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

#define BEASTOUT_TRIGGER_BOX_SIZE 0x120000
#define BEASTOUT_EVENT_HI         5
#define BEASTOUT_EVENT_LO         0xF1

/* If the beast-out trigger flag (EVENT_5F1) isn't set yet, check whether the
 * trigger box around the object contains the player (when the player's
 * coordinate flag is 0) or the stored position, and if so set the flag and
 * mark the object as triggered. */
void check_player_in_box_trigger(OverworldMapObject *obj, Rec_check_player_in_box_trigger_state *state) {
    u32 boxX, boxY;
    bool triggered = false;

    if (!call_TestEventFlagFromImmediate_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(BEASTOUT_EVENT_HI,
                                                                                         BEASTOUT_EVENT_LO)) {
        return;
    }

    call_ReadOWPlayerObjectCoords_result_battle_beastOut_checkPlayerInBoxTrigger_80A70FC player =
        call_ReadOWPlayerObjectCoords_battle_beastOut_checkPlayerInBoxTrigger_80A70FC();

    if (player.z == 0) {
        boxX = obj->X;
        boxY = obj->Y;
        if (call_overworldObject_withinBoxCheck_signed_80011D6(boxX, boxY, player.x, player.y,
                                                               BEASTOUT_TRIGGER_BOX_SIZE) == 1 &&
            state->unk_84 == 0) {
            triggered = true;
        }
    }

    if (!triggered) {
        boxX = obj->X;
        boxY = obj->Y;
        if (state->unk_84 != 0) {
            return;
        }
        if (call_overworldObject_withinBoxCheck_signed_80011D6(boxX, boxY, state->unk_7C, state->unk_80,
                                                               BEASTOUT_TRIGGER_BOX_SIZE) != 1) {
            return;
        }
    }

    call_SetEventFlagFromImmediate_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(BEASTOUT_EVENT_HI,
                                                                                   BEASTOUT_EVENT_LO);
    obj->ExtraWord34 = 1;
}

/* battle_beastOut_checkPlayerInBoxTrigger_80A70FC(r5 = object, r6 = state)
 * register form: the original pushes/pops r4, but the box-check wrapper
 * overwrites R4, so it is saved here and restored before returning. */
Next battle_beastOut_checkPlayerInBoxTrigger_80A70FC(void) {
    u32 savedR4 = R4;
    check_player_in_box_trigger(G(OverworldMapObject, R5), G(Rec_check_player_in_box_trigger_state, R6));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── reqBBS_stepTwoAnimSequence_80A7160 ── */
/* Stages and constants of the two-animation sequence. */
enum {
    STAGE_SETUP = 0,
    STAGE_WAIT_FRAME = 1,
    STAGE_SPAWN = 2,
    STAGE_COUNTDOWN = 3,
    INTRO_ANIMATION_BASE = 0xA,
    SPAWN_ANIMATION = 9,
    SPAWN_SOUND = 0xE1,
    FRAME_END_FLAG_reqBBS_stepTwoAnimSequence_80A7160 = 0x80,
    OWNER_COUNTDOWN_MARK = 3,   /* stored in the owner's unk_07 while counting down */
    OWNER_FINISHED_MARK_05 = 3, /* stored in the owner's byte 0x05 when the sequence ends */
    OWNER_FINISHED_MARK_09 = 2  /* stored in the owner's unk_09 when the sequence ends */
};

/* The owner's fields that LogoScreenState does not name; layout as this function uses it. */
typedef struct {
    u8 pad_00[7];
    u8 unk_07;
    u8 pad_08[1];
    u8 unk_09;
    u8 pad_0A[0x72];
    s32 X;
    s32 Y;
    s32 Z;
} BbsSequenceOwner;

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A7160(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sub_80A7160(ObjectHeader *object) {
    return load_sprite_animation_data_sprite_loadAnimationData(object).sum;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A7160(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_sub_80A7160(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80A7160(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void tick_object_sfx_timer(OverworldMapObject *object, u32 sfx_r2);
/* generated wrapper: object_timerCountdownPlaySfx calls its typed function tick_object_sfx_timer directly (C values, no guest registers) */
static inline void call_object_timerCountdownPlaySfx(u32 sfx_r2, OverworldMapObject *object) {
    tick_object_sfx_timer(object, sfx_r2);
}

BbsClearResult bbs_clear_request_flag(void);
/* generated wrapper: reqBBS_clearFlag_8140A0C calls its typed function bbs_clear_request_flag directly (C values, no guest registers) */
static inline void call_reqBBS_clearFlag_8140A0C_sub_80A7160(void) {
    bbs_clear_request_flag();
}

void release_map_object_slot(OverworldMapObject *object_slot);
/* generated wrapper: battleObject_releaseMapObjectSlot_80A6F70 calls its typed function release_map_object_slot directly (C values, no guest registers) */
static inline void call_battleObject_releaseMapObjectSlot_80A6F70(OverworldMapObject *object_slot) {
    release_map_object_slot(object_slot);
}

/* One step of a map object's intro/exit sequence. The stage is the object's current action:
 *   setup:      set up the first animation
 *   wait frame: wait for the sprite's frame flag
 *   spawn:      copy the owner's position, play the spawn animation and sound
 *   countdown:  count down, then release the object's map slot */
void battle_object_step_reqBBS_stepTwoAnimSequence_80A7160(OverworldMapObject *obj, LogoScreenState *owner,
                                                           u32 timer_arg) {
    ObjectHeader *header = (ObjectHeader *)obj;
    BbsSequenceOwner *owner_fields = (BbsSequenceOwner *)owner;
    u8 stage = obj->CurAction;

    if (stage == STAGE_SETUP) {
        call_sprite_setAnimation_sub_80A7160(obj->ExtraWord2c + INTRO_ANIMATION_BASE, header);
        call_sprite_loadAnimationData_sub_80A7160((ObjectHeader *)obj);
        call_sprite_noShadow_sub_80A7160(header);
        obj->CurAction = stage + 1;
        return;
    }

    if (stage == STAGE_WAIT_FRAME) {
        /* Wait until the sprite reports its frame is ready. */
        if ((call_sprite_getFrameParameters_sub_80A7160(header) & FRAME_END_FLAG_reqBBS_stepTwoAnimSequence_80A7160) ==
            0) {
            return;
        }
        stage = STAGE_SPAWN;
        obj->CurAction = stage;
    }

    if (stage == STAGE_SPAWN) {
        /* Copy the owner's position into the object, then start the spawn animation. */
        s32 pos_x = owner_fields->X;
        s32 pos_y = owner_fields->Y;
        s32 pos_z = owner_fields->Z;
        obj->X = pos_x;
        obj->Y = pos_y;
        obj->Z = pos_z;

        call_sprite_setAnimation_sub_80A7160(SPAWN_ANIMATION, header);
        u32 anim_data = call_sprite_loadAnimationData_sub_80A7160((ObjectHeader *)obj);
        call_sprite_noShadow_sub_80A7160(header);
        call_PlaySoundEffect_sub_80A7160(SPAWN_SOUND, anim_data);

        obj->CurAction = STAGE_COUNTDOWN;
        return;
    }

    /* Countdown stage and later: count down, then release the object. */
    owner_fields->unk_07 = OWNER_COUNTDOWN_MARK;
    call_object_timerCountdownPlaySfx(timer_arg, obj);
    if ((call_sprite_getFrameParameters_sub_80A7160(header) & FRAME_END_FLAG_reqBBS_stepTwoAnimSequence_80A7160) == 0) {
        return;
    }

    owner->AltFadeFlag = OWNER_FINISHED_MARK_05;
    call_reqBBS_clearFlag_8140A0C_sub_80A7160();
    obj->CurAction = STAGE_SETUP;
    obj->ExtraWord34 = 0;
    owner_fields->unk_09 = OWNER_FINISHED_MARK_09;
    call_battleObject_releaseMapObjectSlot_80A6F70(obj);
}

/* reqBBS_stepTwoAnimSequence_80A7160: r2 = timer argument, r5 = map object, r6 = owner object. Preserves r5 and r10. */
Next reqBBS_stepTwoAnimSequence_80A7160(void) {
    battle_object_step_reqBBS_stepTwoAnimSequence_80A7160(G(OverworldMapObject, R5), G(LogoScreenState, R6), R2);
    RETURN_TO_CALLER();
}

/* ── object_timerCountdownPlaySfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_timerCountdownPlaySfx(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define OBJECT_TIMER_SFX 0xE2 /* sound effect played when the timer runs out */

/* Tick the object's sound timer, if it is running. On its last frame, play the sound.
 * PlaySoundEffect leaves r0 holding the sound ID, and the original decrements that,
 * so the timer restarts at OBJECT_TIMER_SFX - 1 and the sound repeats. */
void tick_object_sfx_timer(OverworldMapObject *object, u32 sfx_r2) {
    u32 timer = object->ExtraWord38;

    if (timer == 0) {
        return;
    }

    if (timer == 1) {
        call_PlaySoundEffect_object_timerCountdownPlaySfx(OBJECT_TIMER_SFX, sfx_r2);
        timer = OBJECT_TIMER_SFX;
    }

    object->ExtraWord38 = timer - 1;
}

/* object_timerCountdownPlaySfx(r5 = object, r2 = passed on to PlaySoundEffect) */
Next object_timerCountdownPlaySfx(void) {
    tick_object_sfx_timer(G(OverworldMapObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_loadBeastSpEnemyStats ── */
enum {
    PARAM3_ENTRIES = 15, /* room between the two byte arrays */
    BEAST_SP_SLOTS = 6
};

/* Beast SP enemy stats at byte_2000EC0, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x17];
    u8 Param3[PARAM3_ENTRIES];
    u8 ExtraWord34[BEAST_SP_SLOTS];
    u32 X[BEAST_SP_SLOTS];
    u32 Y[BEAST_SP_SLOTS];
} BeastSpStatsTable;

/* battle_loadBeastSpEnemyStats (0x080A7208): fills in the beast SP enemy
 * stats of the battle object at obj from the table at byte_2000EC0,
 * indexed by the object's slot number in byte 4. */
void load_beast_sp_enemy_stats(OverworldMapObject *obj) {
    const BeastSpStatsTable *stats = (const BeastSpStatsTable *)&byte_2000EC0;
    u32 slot;

    obj->Param2 = byte_2000ED6; /* shared by all slots */

    slot = obj->Param1;
    obj->Param3 = stats->Param3[slot];
    obj->ExtraWord34 = stats->ExtraWord34[slot];
    obj->X = stats->X[slot];
    obj->Y = stats->Y[slot];
}

/* Thin adapter: takes the battle object and preserves the caller's registers. */
Next battle_loadBeastSpEnemyStats(void) {
    load_beast_sp_enemy_stats(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_copyPwrAtkFieldsToTempBuffer_80A7238 ── */
/* Layout of the temp buffer at byte_2000EC0 as this function uses it: one
 * table per copied field, each indexed by the object's slot. */
typedef struct {
    u8 pad_00[0x17];
    u8 Param3[0xF];
    u8 XCoord[6];
    u32 DirectionWord[6]; /* the word starting at DirectionAngle */
    u32 AnimWord[6];      /* the word starting at CurAnim */
} PwrAtkTempBuffer;

/* Copies a battle object's power/attack fields into the temp buffer at
 * byte_2000EC0, indexed by the object's slot (Param1). Returns the last value
 * loaded from the object (the word at CurAnim). */
u32 copy_pwr_atk_fields_to_temp_buffer(BattleObject *obj) {
    PwrAtkTempBuffer *buffer = (PwrAtkTempBuffer *)&byte_2000EC0;
    u32 slot = obj->Param1;
    u32 anim_word;

    byte_2000ED6 = obj->Param2;
    buffer->Param3[slot] = obj->Param3;
    buffer->XCoord[slot] = obj->XCoord;
    buffer->DirectionWord[slot] = *(u32 *)&obj->DirectionAngle;
    anim_word = *(u32 *)&obj->CurAnim;
    buffer->AnimWord[slot] = anim_word;
    return anim_word;
}

/* battleObject_copyPwrAtkFieldsToTempBuffer_80A7238: 080A7238-080A72B4 THUMB
 *   inputs:  r5 lr
 *   outputs: r2
 *   clobbers: nz c v r0 r1 r3
 *   preserved: r4 r5 r6 r7 */
Next battleObject_copyPwrAtkFieldsToTempBuffer_80A7238(void) {
    R2 = copy_pwr_atk_fields_to_temp_buffer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchAIData_80A72B4 ── */
/* battleObject_dispatchAIData_80A72B4 (080A72B4): runs the AI handler selected by the
 * map object's state byte. The state is a byte offset into the handler table. */

void spawn_beast_out(OverworldMapObject *object, BoardCutsceneContext *actionContext);
void battle_object_update_from_cur_action(OverworldMapObject *obj, BoardCutsceneContext *action);
UnscalableResult release_map_object_sub_80A7398(OverworldMapObject *map_object);

enum { AI_STATE_SPAWN_BEAST_OUT = 0, AI_STATE_UPDATE = 4, AI_STATE_RELEASE = 8 };

/* Every handler that takes a context gets the AI block. Only the release handler
 * stores a value in *flag_word_after: the flag word after its bit is cleared. */
static void battleObject_dispatchAIData(OverworldMapObject *battleObject, u32 *flag_word_after) {
    switch (battleObject->CurState) {
    case AI_STATE_SPAWN_BEAST_OUT:
        spawn_beast_out(battleObject, (BoardCutsceneContext *)&unk_2011A90);
        break;
    case AI_STATE_UPDATE:
        battle_object_update_from_cur_action(battleObject, (BoardCutsceneContext *)&unk_2011A90);
        break;
    case AI_STATE_RELEASE: {
        UnscalableResult released = release_map_object_sub_80A7398(battleObject);
        *flag_word_after = released.flag_word;
        break;
    }
    default: /* past the handler table: out of domain */
        break;
    }
}

/* battleObject_dispatchAIData_80A72B4(r5 = battle object) */
Next battleObject_dispatchAIData_80A72B4(void) {
    u32 entryR4 = R4;
    u32 object = R5;
    R6 = A_unk_2011A90;
    battleObject_dispatchAIData(G(OverworldMapObject, R5), &R2);
    R4 = entryR4;
    R5 = object;
    R6 = A_unk_2011A90;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutSpawn_80A72D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 lookup_map_table_entry(BattleObject *entity);
/* generated wrapper: battleObject_lookupBeastOutRow_80A75A4 calls its typed function lookup_map_table_entry directly (C values, no guest registers) */
static inline Rec_spawn_beast_out_row *call_battleObject_lookupBeastOutRow_80A75A4(u32 entity) {
    return G(Rec_spawn_beast_out_row, lookup_map_table_entry(G(BattleObject, entity)));
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);

void copy_map_group_extents(OverworldMapObject *obj);
/* generated wrapper: battleObject_loadMapGroupExtents_80A7514 calls its typed function copy_map_group_extents directly (C values, no guest registers) */
static inline void call_battleObject_loadMapGroupExtents_80A7514(OverworldMapObject *obj) {
    copy_map_group_extents(obj);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 refresh_battle_object_sprite(OverworldMapObject *obj);
/* generated wrapper: battleObject_loadFieldsFrom2000EC0_80A76E8 calls its typed function refresh_battle_object_sprite directly (C values, no guest registers) */
static inline void call_sub_80A76E8(OverworldMapObject *obj) {
    refresh_battle_object_sprite(obj);
}

void battle_object_update_from_cur_action(OverworldMapObject *obj, BoardCutsceneContext *action);

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

enum {
    BEAST_OUT_SPRITE_FLAGS = 0x80,
    BEAST_OUT_SPRITE_CATEGORY_battleObject_beastOutSpawn_80A72D8 = 0x1C,
    BEAST_OUT_SPRITE_INDEX_battleObject_beastOutSpawn_80A72D8 = 0x2F,
    BEAST_OUT_INITIAL_EXTRA_WORD34 = 0x11
};

void spawn_beast_out(OverworldMapObject *object, BoardCutsceneContext *actionContext) {
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    Rec_spawn_beast_out_row *row = call_battleObject_lookupBeastOutRow_80A75A4((uintptr_t)object);

    /* Load the Beast Out sprite and its initial animation. */
    load_object_sprite_sprite_load(BEAST_OUT_SPRITE_FLAGS, BEAST_OUT_SPRITE_CATEGORY_battleObject_beastOutSpawn_80A72D8,
                                   BEAST_OUT_SPRITE_INDEX_battleObject_beastOutSpawn_80A72D8, (ObjectHeader *)object);
    u32 animation = row->unk_04;
    object->Param2 = animation;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);

    /* The draw layer is decided from the object's position. */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&object->X);
    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)object);
    set_sprite_palette(0, (ObjectHeader *)object);

    /* Convert the spawn coordinates to 16.16 fixed point. */
    object->X = row->unk_00 << 16;
    object->Y = row->unk_02 << 16;
    object->Z = 0;
    object->ExtraWord2c = row->unk_06;
    object->ExtraWord30 = row->unk_07;
    call_battleObject_loadMapGroupExtents_80A7514(object);

    object->Timer = 0;
    object->ExtraWord34 = BEAST_OUT_INITIAL_EXTRA_WORD34;
    if (!call_TestEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(EVENT_5E5 >> 8, EVENT_5E5 & 0xFF)) {
        call_sub_80A76E8(object);
    }

    /* Run the first action immediately and mark the spawn complete. */
    object->CurState = CUR_STATE_UPDATE;
    battle_object_update_from_cur_action(object, actionContext);
    call_SetEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(EVENT_5FF >> 8, EVENT_5FF & 0xFF);
}

Next battleObject_beastOutSpawn_80A72D8(void) {
    u32 entryR4 = R4;
    u32 entryR5 = R5;
    u32 entryR6 = R6;
    spawn_beast_out(G(OverworldMapObject, R5), G(BoardCutsceneContext, R6));
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateFromCurAction_80A7354 ── */

u32 cutscene_isAtOriginalScriptPos(void);
u32 cutscene_checkOriginalCutsceneScriptPos(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
void step_board_cutscene_anim(OverworldMapObject *obj, BoardCutsceneContext *context, u32 sfx_arg);
void beast_step_update(AIData *obj);
void event_5F1_trigger(OverworldMapObject *obj, Rec_event_5F1_trigger_state *state);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void store_ai_template_stats(AIData *src, AIData *tmpl);

/* battleObject_updateFromCurAction_80A7354: 080A7354-080A7398 THUMB, bn6f asm29.s:4250
 *
 * Per-frame update of a battle object's current action. The action runs only when no
 * cutscene script is active and the chatbox flag is clear. Otherwise it is skipped.
 * The sprite and AI template refresh runs on every path.
 */

enum {
    CHATBOX_FLAG_80 = 0x80,   /* chatbox_mask_eFlags2009F38 mask */
    ACTION_STATE_ACTIVE = 1,  /* BoardCutsceneContext.unk_09 */
    OBJ_STATE_ACTION_DONE = 8 /* object state when no anim is pending */
};

/* Sprite refresh and AI template update: the tail that every path of the action runs. */
static void refresh_object_sprite_and_ai(OverworldMapObject *obj, BoardCutsceneContext *context) {
    sprite_update_frame((ObjectHeader *)obj);
    store_ai_template_stats((AIData *)obj, (AIData *)context);
}

static void run_cur_action(OverworldMapObject *obj, BoardCutsceneContext *context) {
    /* Skip the action while a cutscene script is still running. */
    if (cutscene_isAtOriginalScriptPos() != 0) {
        refresh_object_sprite_and_ai(obj, context);
        return;
    }

    /* Skip the action while the second cutscene check is blocked. */
    u32 script_check = cutscene_checkOriginalCutsceneScriptPos();
    if (script_check != 0) {
        refresh_object_sprite_and_ai(obj, context);
        return;
    }

    /* Skip the action while the chatbox flag is set. */
    if (chatbox_mask_eFlags(CHATBOX_FLAG_80) != 0) {
        refresh_object_sprite_and_ai(obj, context);
        return;
    }

    if (context->unk_09 == ACTION_STATE_ACTIVE) {
        if (obj->Timer != 0) {
            /* A board cutscene animation is pending: step it. */
            step_board_cutscene_anim(obj, context, script_check);
        } else {
            obj->CurState = OBJ_STATE_ACTION_DONE;
        }
    } else {
        /* Any other action state: run the beast step, then the event trigger. */
        beast_step_update((AIData *)obj);
        event_5F1_trigger(obj, (Rec_event_5F1_trigger_state *)context);
    }

    refresh_object_sprite_and_ai(obj, context);
}

void battle_object_update_from_cur_action(OverworldMapObject *obj, BoardCutsceneContext *action) {
    run_cur_action(obj, action);
}

/* Thin adapter: takes the battle object and its action context. The original restores
 * the entry values of the registers it saved, so they are put back after the call. */
Next battleObject_updateFromCurAction_80A7354(void) {
    u32 entryR4 = R4;
    u32 entryR5 = R5;
    u32 entryR6 = R6;
    battle_object_update_from_cur_action(G(OverworldMapObject, R5), G(BoardCutsceneContext, R6));
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── overworld_freeMapObjectWrapper_80A7398 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release the overworld map object and hand back what the release routine computed. */
UnscalableResult release_map_object_sub_80A7398(OverworldMapObject *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
}

/* Free an overworld map object; this is only a forwarder to FreeOverworldMapObject. */
void free_overworld_map_object_sub_80A7398(OverworldMapObject *map_object) {
    release_map_object_sub_80A7398(map_object);
}

Next overworld_freeMapObjectWrapper_80A7398(void) {
    UnscalableResult released = release_map_object_sub_80A7398(G(OverworldMapObject, R5));
    R2 = released.flag_word;
    R3 = released.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastStepUpdate_80A73A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ProjectionResult project_object_to_screen_sub_8003694(Rec_project_object_to_screen_sub_8003694_obj_ptr *obj_ptr);
/* generated wrapper: cameraProjectObject_8003694 calls its typed function project_object_to_screen_sub_8003694 directly (C values, no guest registers) */
static inline u32 call_sub_8003694(u32 obj_ptr) {
    return project_object_to_screen_sub_8003694(G(Rec_project_object_to_screen_sub_8003694_obj_ptr, obj_ptr)).visible;
}

u32 battleObject_panelsMatch(OverworldMapObject *obj);
/* generated wrapper: battleObject_checkPanelMatch_80A743C calls its typed function battleObject_panelsMatch directly (C values, no guest registers) */
static inline u32 call_battleObject_checkPanelMatch_80A743C(AIData *obj) {
    return battleObject_panelsMatch((OverworldMapObject *)obj);
}

void ow_face_player_set_anim(OverworldNPCObject *actor);
/* generated wrapper: ow_facePlayerSetAnim calls its typed function ow_face_player_set_anim directly (C values, no guest registers) */
static inline void call_ow_facePlayerSetAnim(u32 actor) {
    ow_face_player_set_anim(G(OverworldNPCObject, actor));
}

void copy_map_group_extents(OverworldMapObject *obj);
/* generated wrapper: battleObject_loadMapGroupExtents_80A7514 calls its typed function copy_map_group_extents directly (C values, no guest registers) */
static inline void call_sub_80A7514(AIData *obj) {
    copy_map_group_extents((OverworldMapObject *)obj);
}

void set_anim_from_dir_table(OverworldNPCObject *object);
/* generated wrapper: ow_setAnimFromDirTable calls its typed function set_anim_from_dir_table directly (C values, no guest registers) */
static inline void call_ow_setAnimFromDirTable(u32 object) {
    set_anim_from_dir_table(G(OverworldNPCObject, object));
}

u32 select_ai_ptr_from_table(AIData *battle_obj);
/* generated wrapper: battle_ai_selectAIPtrFromTable_80A7590 calls its typed function select_ai_ptr_from_table directly (C values, no guest registers) */
static inline u32 call_battle_ai_selectAIPtrFromTable_80A7590(AIData *battle_obj) {
    return select_ai_ptr_from_table(battle_obj);
}

/* battleObject_beastStepUpdate_80A73A0 (080A73A0-080A743C): per-frame update of a beast
 * battle object. It refreshes the animation-variant flag, advances the step counter and
 * animation when the object is at its target position, then moves the object along its
 * current axis by the AI-selected step, clamped to its target.
 *
 * Fields of the map object as used here: Param2 is the movement mode, Param3 the number
 * of targets reached, Param4 the animation-variant flag. */

enum {
    BEAST_MOVE_PLUS_X = 0,
    BEAST_MOVE_PLUS_Y = 1,
    BEAST_MOVE_MINUS_X = 2, /* any higher mode moves -Y */
    BEAST_STEPS_FOR_VARIANT = 3
};

/* Sets the anim-variant flag: on when the object is visible to the camera and has taken
 * enough steps. */
static void beast_update_anim_variant(AIData *obj) {
    OverworldMapObject *object = (OverworldMapObject *)obj;
    u8 variant = 0;

    if (call_sub_8003694((uintptr_t)&object->X) != 0 && object->Param3 >= BEAST_STEPS_FOR_VARIANT) {
        variant = 1;
    }
    object->Param4 = variant;
}

/* Called when the object is at its target position: count the step and play the
 * matching animation. A variant object also resets its step counter. */
static void beast_on_panel_match(AIData *obj) {
    OverworldMapObject *object = (OverworldMapObject *)obj;

    object->Param3++;

    if (object->Param4 == 0) {
        call_ow_facePlayerSetAnim((uintptr_t)obj);
        call_sub_80A7514(obj);
    } else {
        call_ow_setAnimFromDirTable((uintptr_t)obj);
        call_sub_80A7514(obj);
        object->Param3 = 0;
    }
}

/* Moves the object along its axis by moveStep. Forward moves stop at the target as an
 * upper limit, backward moves stop at it as a lower limit. */
static void beast_advance_position(OverworldMapObject *object, s32 moveStep) {
    s32 limitX = object->TargetX;
    s32 limitY = object->TargetY;
    u8 mode = object->Param2;

    if (mode == BEAST_MOVE_PLUS_X) {
        s32 x = object->X + moveStep;
        if (x >= limitX) {
            x = limitX;
        }
        object->X = x;
    } else if (mode == BEAST_MOVE_PLUS_Y) {
        s32 y = object->Y + moveStep;
        if (y >= limitY) {
            y = limitY;
        }
        object->Y = y;
    } else if (mode == BEAST_MOVE_MINUS_X) {
        s32 x = object->X - moveStep;
        if (x <= limitX) {
            x = limitX;
        }
        object->X = x;
    } else {
        s32 y = object->Y - moveStep;
        if (y <= limitY) {
            y = limitY;
        }
        object->Y = y;
    }
}

void beast_step_update(AIData *obj) {
    beast_update_anim_variant(obj);

    if (call_battleObject_checkPanelMatch_80A743C(obj) == 1) {
        beast_on_panel_match(obj);
    }

    s32 moveStep = call_battle_ai_selectAIPtrFromTable_80A7590(obj);
    beast_advance_position((OverworldMapObject *)obj, moveStep);
}

/* The object pointer is only read, and the other saved registers come back unchanged. */
Next battleObject_beastStepUpdate_80A73A0(void) {
    beast_step_update(G(AIData, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_checkPanelMatch_80A743C ── */
/* Returns 1 when the object's position (X, Y) has reached its target
 * (TargetX, TargetY), else 0. The exported interface passes the object
 * as a u32 address, so it is converted to the struct pointer here. */
u32 battleObject_panelsMatch(OverworldMapObject *obj) {
    OverworldMapObject *object = obj;

    if (object->TargetX != object->X) {
        return 0;
    }
    if (object->TargetY != object->Y) {
        return 0;
    }
    return 1;
}

/* battleObject_checkPanelMatch_80A743C: returns 1 if the object is at its target, else 0 */
Next battleObject_checkPanelMatch_80A743C(void) {
    R0 = battleObject_panelsMatch(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_facePlayerSetAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
} call_ReadOWPlayerObjectCoords_result_ow_facePlayerSetAnim;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_ow_facePlayerSetAnim
call_ReadOWPlayerObjectCoords_ow_facePlayerSetAnim(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_ow_facePlayerSetAnim){result.x, result.y};
}

u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A_ow_facePlayerSetAnim(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

u8 *map_dir_anim_table_entry(OverworldNPCObject *overworld_object_addr);
/* generated wrapper: ow_getMapDirAnimTableEntry calls its typed function map_dir_anim_table_entry directly (C values, no guest registers) */
static inline u8 *call_ow_getMapDirAnimTableEntry(OverworldNPCObject *overworld_object_addr) {
    return map_dir_anim_table_entry(overworld_object_addr);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_facePlayerSetAnim(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_ow_facePlayerSetAnim(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_facePlayerSetAnim(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Animation table entries are (animation index, facing) byte pairs. An animation index
 * of 0xFF marks an entry to skip. The table holds 4 pairs, so the slot wraps from 7 to 0. */
#define OW_ANIM_SKIP_ENTRY 0xFF
#define OW_ANIM_LAST_SLOT  7

/* Turn the object to face the player and switch to the matching animation.
 * The sprite is only reloaded if the animation differs from the current one. */
void ow_face_player_set_anim(OverworldNPCObject *actor) {
    /* Direction from this object to the player, reduced to an octant. */
    const OverworldMapObject *position = (const OverworldMapObject *)actor;
    call_ReadOWPlayerObjectCoords_result_ow_facePlayerSetAnim player =
        call_ReadOWPlayerObjectCoords_ow_facePlayerSetAnim();
    u32 dx = player.x - position->X;
    u32 dy = player.y - position->Y;
    u32 octant = call_battle_calcAngleOctant_800118A_ow_facePlayerSetAnim(dx, dy);

    /* Octant 0 keeps the object's current direction; otherwise it maps to octant - 1. */
    u32 dir_index;
    if (octant == 0) {
        dir_index = actor->MovementDistance;
    } else {
        dir_index = octant - 1;
    }
    u32 slot = dir_index << 1;

    const u8 *table = call_ow_getMapDirAnimTableEntry(actor);

    /* Read (animation, facing) pairs from the slot until a usable entry is found. */
    u32 anim;
    u32 facing;
    do {
        anim = table[slot];
        slot++;
        facing = table[slot];
        if (slot == OW_ANIM_LAST_SLOT) {
            slot = 0;
        } else {
            slot++;
        }
    } while (anim == OW_ANIM_SKIP_ENTRY);

    actor->NextX = facing;

    /* Only reload the sprite when the animation actually changes. */
    if (anim == actor->MovementDistance) {
        return;
    }
    call_sprite_setAnimation_ow_facePlayerSetAnim(anim, (ObjectHeader *)actor);
    call_sprite_loadAnimationData_ow_facePlayerSetAnim((ObjectHeader *)actor);
    call_sprite_noShadow_ow_facePlayerSetAnim((ObjectHeader *)actor);
    actor->MovementDistance = anim;
}

/* ow_facePlayerSetAnim: turn the given overworld object toward the player. */
Next ow_facePlayerSetAnim(void) {
    ow_face_player_set_anim(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_setAnimFromDirTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *map_dir_anim_table_entry(OverworldNPCObject *overworld_object);
/* generated wrapper: ow_getMapDirAnimTableEntry calls its typed function map_dir_anim_table_entry directly (C values, no guest registers) */
static inline u8 *call_ow_getMapDirAnimTableEntry_ow_setAnimFromDirTable(OverworldNPCObject *overworld_object_addr) {
    return map_dir_anim_table_entry(overworld_object_addr);
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
} call_ReadOWPlayerObjectCoords_result_ow_setAnimFromDirTable;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_ow_setAnimFromDirTable
call_ReadOWPlayerObjectCoords_ow_setAnimFromDirTable(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_ow_setAnimFromDirTable){result.x, result.y};
}

u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A_ow_setAnimFromDirTable(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_setAnimFromDirTable(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_ow_setAnimFromDirTable(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_setAnimFromDirTable(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

enum {
    DIR_ANIM_NONE = 0xFF,                       /* empty entry of the direction table */
    DIRECTION_COUNT_ow_setAnimFromDirTable = 4, /* entries in the direction table */
    LAST_DIRECTION_ENTRY = DIRECTION_COUNT_ow_setAnimFromDirTable - 1
};

/* One entry of the map's direction table, layout as this function uses it */
typedef struct {
    u8 animation;
    u8 param;
} DirAnimEntry;

/* Choose the object's next animation from the map's direction table, indexed by
 * its current animation. An empty entry means "pick by where the player is". */
void set_anim_from_dir_table(OverworldNPCObject *object) {
    u32 current = object->MovementDistance;
    /* the table address is returned as a number */
    const DirAnimEntry *table = (DirAnimEntry *)call_ow_getMapDirAnimTableEntry_ow_setAnimFromDirTable(object);
    u32 animation = table[current].animation;
    u32 param = table[current].param;

    if (animation == DIR_ANIM_NONE) {
        call_ReadOWPlayerObjectCoords_result_ow_setAnimFromDirTable player =
            call_ReadOWPlayerObjectCoords_ow_setAnimFromDirTable();
        const OverworldMapObject *map_object = (const OverworldMapObject *)object;
        u32 dx = player.x - map_object->X;
        u32 dy = player.y - map_object->Y;
        u32 octant = call_battle_calcAngleOctant_800118A_ow_setAnimFromDirTable(dx, dy);
        u32 entry;

        if (octant == 0) {
            entry = current;
        } else if ((s32)octant < DIRECTION_COUNT_ow_setAnimFromDirTable) {
            entry = octant;
        } else {
            entry = 0;
        }

        /* search from that entry, wrapping around, for one that has an animation */
        do {
            animation = table[entry].animation;
            param = table[entry].param;
            if (entry == LAST_DIRECTION_ENTRY) {
                entry = 0;
            } else {
                entry++;
            }
        } while (animation == DIR_ANIM_NONE);
    }

    object->NextX = param;

    /* restart the sprite only if the animation changes */
    if (animation != object->MovementDistance) {
        call_sprite_setAnimation_ow_setAnimFromDirTable(animation, (ObjectHeader *)object);
        call_sprite_loadAnimationData_ow_setAnimFromDirTable((ObjectHeader *)object);
        call_sprite_noShadow_ow_setAnimFromDirTable((ObjectHeader *)object);
        object->MovementDistance = animation;
    }
}

/* ow_setAnimFromDirTable(r5 = overworld object) */
Next ow_setAnimFromDirTable(void) {
    set_anim_from_dir_table(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_loadMapGroupExtents_80A7514 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_copy_map_group_extents_entry *map_group_table_entry(OverworldMapObject *object);
/* generated wrapper: get_mapGroupTableEntry calls its typed function map_group_table_entry directly (C values, no guest registers) */
static inline Rec_copy_map_group_extents_entry *call_get_mapGroupTableEntry(OverworldMapObject *object) {
    return map_group_table_entry(object);
}

/* Copies the two halfwords of this object's map group table entry into its
 * target X and Y, each shifted up to the top 16 bits of a word. */
void copy_map_group_extents(OverworldMapObject *obj) {
    Rec_copy_map_group_extents_entry *entry = call_get_mapGroupTableEntry(obj);

    u32 target_x = entry->unk_00 << 16;
    u32 target_y = entry->unk_02 << 16;

    /* Not finished: this cast remains because other files call this function
     * with the object as a u32. Removing it needs the parameter and those
     * callers changed to OverworldMapObject * together. */
    OverworldMapObject *object = obj;
    object->TargetX = target_x;
    object->TargetY = target_y;
}

/* battleObject_loadMapGroupExtents_80A7514(object) -> nothing */
Next battleObject_loadMapGroupExtents_80A7514(void) {
    copy_map_group_extents(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_getMapDirAnimTableEntry ── */
enum { DEFAULT_DIR_ANIM_TABLE_INDEX = 3 };

/* Beast Out maps select their direction-animation table by map number.
 * All other maps share the default table. */
u8 *map_dir_anim_table_entry(OverworldNPCObject *overworld_object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;
    u32 anim_set;

    if (map_group == MAP_GROUP_BEAST_OUT) {
        anim_set = game_state->MapNumber;
    } else {
        anim_set = DEFAULT_DIR_ANIM_TABLE_INDEX;
    }

    u8 *table_entry = off_80A754C[anim_set];
    u32 object_offset = overworld_object->NextX;
    return table_entry + (object_offset << 3);
}

/* ow_getMapDirAnimTableEntry(r5 = object) -> r0 */
Next ow_getMapDirAnimTableEntry(void) {
    R0 = (u32)(uintptr_t)map_dir_anim_table_entry(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── get_mapGroupTableEntry ── */
/* Map-group table lookup. In map group 0x81 the table is chosen by the current
 * map number; every other group uses the same fixed table. The object's word at
 * +0x30 is the index of the entry in that table. */
enum { OTHER_MAP_GROUPS_TABLE_INDEX = 3 };

Rec_copy_map_group_extents_entry *map_group_table_entry(OverworldMapObject *object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 table_index;
    Rec_copy_map_group_extents_entry *table;

    if (map_group == MAP_GROUP_BEAST_OUT) {
        table_index = game_state->MapNumber;
    } else {
        table_index = OTHER_MAP_GROUPS_TABLE_INDEX;
    }

    table = off_80A7580[table_index];
    return &table[object->ExtraWord30];
}

/* get_mapGroupTableEntry(r5 = object, r10 = toolkit) -> r0 */
Next get_mapGroupTableEntry(void) {
    R0 = (u32)(uintptr_t)map_group_table_entry(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_ai_selectAIPtrFromTable_80A7590 ── */
/* AI fields of the object, layout as this function uses it (both are full words). */
typedef struct {
    u8 pad_00[0x28];
    u32 AiRoutine;
    u32 AiIndex;
} AiSelectRecord;

/* Look up the AI routine pointer for the object's AI index in the table at
 * byte_8140C60, store it in the object's AI routine slot, and return it. */
u32 select_ai_ptr_from_table(AIData *battle_obj) {
    AiSelectRecord *ai = (AiSelectRecord *)battle_obj;
    const u32 *ai_table = byte_8140C60;
    u32 ai_routine = ai_table[ai->AiIndex];
    ai->AiRoutine = ai_routine;
    return ai_routine;
}

/* battle_ai_selectAIPtrFromTable_80A7590(r5 = battle object) -> r0 = AI pointer */
Next battle_ai_selectAIPtrFromTable_80A7590(void) {
    R0 = select_ai_ptr_from_table(G(AIData, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_lookupBeastOutRow_80A75A4 ── */
enum { BEAST_OUT_DEFAULT_SLOT = 3, BEAST_OUT_ROW_SIZE = 8 };

/* Select the map's Beast Out table and return the object's row address. */
u32 lookup_map_table_entry(BattleObject *entity) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 slot;

    if (game_state->MapGroup == MAP_GROUP_BEAST_OUT) {
        slot = game_state->MapNumber;
    } else {
        slot = BEAST_OUT_DEFAULT_SLOT;
    }

    const u32 *table = off_80A75CC;
    u32 base = table[slot];
    u32 row_offset = entity->Param1 * BEAST_OUT_ROW_SIZE;

    return base + row_offset;
}

/* battleObject_lookupBeastOutRow_80A75A4(r5 = entity) -> r0 */
Next battleObject_lookupBeastOutRow_80A75A4(void) {
    R0 = lookup_map_table_entry(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_event5F1Trigger_80A75DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_event5F1Trigger_80A75DC(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} call_ReadOWPlayerObjectCoords_result_owMapObject_event5F1Trigger_80A75DC;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_owMapObject_event5F1Trigger_80A75DC
call_ReadOWPlayerObjectCoords_owMapObject_event5F1Trigger_80A75DC(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_owMapObject_event5F1Trigger_80A75DC){result.x, result.y, result.z};
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline u32 call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_event5F1Trigger_80A75DC(u32 x, u32 y,
                                                                                                         u32 box_x,
                                                                                                         u32 box_y,
                                                                                                         u32 size) {
    return overworld_box_check(x, y, box_x, box_y, size).inside;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_owMapObject_event5F1Trigger_80A75DC(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

#define EVENT_5F1_HI                                         5
#define EVENT_5F1_LO                                         0xF1
#define TRIGGER_BOX_SIZE_owMapObject_event5F1Trigger_80A75DC 0x120000

/* Sets event 5F1 and marks the map object as triggered. */
static void fire_event_5F1(OverworldMapObject *obj) {
    call_SetEventFlagFromImmediate_owMapObject_event5F1Trigger_80A75DC(EVENT_5F1_HI, EVENT_5F1_LO);
    obj->Timer = 1;
}

/* Fires event 5F1 once, when the player is inside the trigger box around the map object,
 * or the object is inside the box stored in the state block. */
void event_5F1_trigger(OverworldMapObject *obj, Rec_event_5F1_trigger_state *state) {
    if (!call_TestEventFlagFromImmediate_owMapObject_event5F1Trigger_80A75DC(EVENT_5F1_HI, EVENT_5F1_LO)) {
        return; /* already set */
    }

    call_ReadOWPlayerObjectCoords_result_owMapObject_event5F1Trigger_80A75DC player =
        call_ReadOWPlayerObjectCoords_owMapObject_event5F1Trigger_80A75DC();

    if (player.z == 0) {
        /* Player coordinates valid: is the player within the box around the object? */
        u32 hit = call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_event5F1Trigger_80A75DC(
            obj->X, obj->Y, player.x, player.y, TRIGGER_BOX_SIZE_owMapObject_event5F1Trigger_80A75DC);
        if (hit == 1 && state->unk_84 == 0) {
            fire_event_5F1(obj);
            return;
        }
    }

    /* Otherwise check the object against the area stored in the state block. */
    u32 x = obj->X;
    u32 y = obj->Y;
    if (state->unk_84 != 0) {
        return;
    }
    u32 areaX = state->unk_7C;
    u32 areaY = state->unk_80;
    if (call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_event5F1Trigger_80A75DC(
            x, y, areaX, areaY, TRIGGER_BOX_SIZE_owMapObject_event5F1Trigger_80A75DC) == 1) {
        fire_event_5F1(obj);
    }
}

/* owMapObject_event5F1Trigger_80A75DC(r5 = map object, r6 = state block)
 * r4 is preserved (the original pushes and pops it). */
Next owMapObject_event5F1Trigger_80A75DC(void) {
    u32 saved_r4 = R4;
    event_5F1_trigger(G(OverworldMapObject, R5), G(Rec_event_5F1_trigger_state, R6));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── req_stepBoardCutsceneAnim ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void tick_delayed_sfx(OverworldMapObject *object, u32 sound_param);
BbsClearResult bbs_clear_request_flag(void);
void free_overworld_map_object_sub_80A7398(OverworldMapObject *map_object);

enum {
    STEP_START_POSE = 0,          /* object step: start the cutscene pose */
    STEP_WAIT_POSE = 1,           /* object step: wait for the pose's frame flag */
    STEP_SHOW_AT_TARGET = 2,      /* object step: move to the target and change animation */
    STEP_RESET = 0,               /* object step written when the cutscene is over */
    POSE_ANIM_BASE = 10,          /* added to the object's Param2 to pick the pose animation */
    TARGET_ANIM = 9,              /* animation shown at the target position */
    TARGET_SOUND = 0xE1,          /* sound effect played with that animation */
    FRAME_DONE_FLAG = 0x80,       /* frame attribute bit the cutscene waits for */
    CONTEXT_FINAL_STEP_VALUE = 3, /* written to the context during the final step */
    CONTEXT_FINISHED_VALUE = 3,   /* written to the context once the final frame is reached */
    CONTEXT_HANDOFF_VALUE = 2     /* written to the context when control is handed back */
};

/* One step per call of the request board cutscene animation.
 * The object's step counter is its CurAction. sfx_arg is handed on to the delayed
 * sound effect in the final step. */
void step_board_cutscene_anim(OverworldMapObject *obj, BoardCutsceneContext *context, u32 sfx_arg) {
    u32 step = obj->CurAction;

    if (step == STEP_START_POSE) {
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, obj->Param2 + POSE_ANIM_BASE);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
        set_sprite_no_shadow((ObjectHeader *)obj);
        obj->CurAction = step + 1;
        return;
    }

    if (step == STEP_WAIT_POSE) {
        u32 frame = read_sprite_frame_params((ObjectHeader *)obj).attr_flags;
        if ((frame & FRAME_DONE_FLAG) == 0) {
            return;
        }
        step = STEP_SHOW_AT_TARGET;
        obj->CurAction = step;
        /* Continues with the next step in the same call. */
    }

    if (step == STEP_SHOW_AT_TARGET) {
        /* All three coordinates are read before any is written. */
        s32 x = context->TargetX;
        s32 y = context->TargetY;
        s32 z = context->TargetZ;
        obj->X = x;
        obj->Y = y;
        obj->Z = z;

        set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, TARGET_ANIM);
        AnimLoadResult load = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
        set_sprite_no_shadow((ObjectHeader *)obj);
        play_sound_effect(TARGET_SOUND, load.sum);
        obj->CurAction = step + 1;
        return;
    }

    /* Final step: run the delayed sound, wait for the frame flag, then hand off. */
    context->unk_07 = CONTEXT_FINAL_STEP_VALUE;
    tick_delayed_sfx(obj, sfx_arg);

    u32 frame = read_sprite_frame_params((ObjectHeader *)obj).attr_flags;
    if ((frame & FRAME_DONE_FLAG) == 0) {
        return;
    }

    ((LogoScreenState *)context)->AltFadeFlag = CONTEXT_FINISHED_VALUE;
    bbs_clear_request_flag();
    obj->CurAction = STEP_RESET;
    obj->Timer = 0;
    context->unk_09 = CONTEXT_HANDOFF_VALUE;
    free_overworld_map_object_sub_80A7398(obj);
}

/* req_stepBoardCutsceneAnim: r5 = object, r6 = context, r2 = argument for the delayed sfx. */
Next req_stepBoardCutsceneAnim(void) {
    step_board_cutscene_anim(G(OverworldMapObject, R5), G(BoardCutsceneContext, R6), R2);
    RETURN_TO_CALLER();
}

/* ── object_playDelayedSfx ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SFX_DELAYED_PLAY = 0xE2 /* sound effect played when the delay runs out */
};

/* Counts down an object's delayed-sound timer and plays the sound when the timer is at 1.
 * A timer of 0 is idle. On the frame the sound plays, the timer is not set to 0:
 * it is left at the sound ID minus 1, because the original decrements the value
 * that still holds the ID after the call. */
void tick_delayed_sfx(OverworldMapObject *object, u32 sound_param) {
    u32 countdown = object->ExtraWord34;

    if (countdown == 0) {
        return;
    }

    if (countdown == 1) {
        play_sound_effect(SFX_DELAYED_PLAY, sound_param);
        object->ExtraWord34 = SFX_DELAYED_PLAY - 1;
    } else {
        object->ExtraWord34 = countdown - 1;
    }
}

/* object_playDelayedSfx(r2 = sound param, r5 = object); r5, r6 and r10 are left as they were */
Next object_playDelayedSfx(void) {
    tick_delayed_sfx(G(OverworldMapObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_loadFieldsFrom2000EC0_80A76E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_map_group_extents(OverworldMapObject *obj);
/* generated wrapper: battleObject_loadMapGroupExtents_80A7514 calls its typed function copy_map_group_extents directly (C values, no guest registers) */
static inline void call_battleObject_loadMapGroupExtents_80A7514_sub_80A76E8(OverworldMapObject *obj) {
    copy_map_group_extents(obj);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A76E8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline OverworldMapObject *call_sprite_loadAnimationData_sub_80A76E8(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return ((OverworldMapObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A76E8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_sub_80A76E8(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

#define EVENT_5E5_BANK 5
#define EVENT_5E5_FLAG 0xE5

enum {
    OBJECT_TYPE_COUNT = 3, /* entries in each per-type column */
    PLACEMENT_COUNT = 6    /* entries in each placement column */
};

enum {
    SPECIAL_MAP_GROUP = 0x81,         /* the one map group with its own clearing type */
    CLEARING_TYPE_IN_SPECIAL_MAP = 1, /* object type that clears the event there */
    CLEARING_TYPE_ELSEWHERE = 2       /* object type that clears the event in other map groups */
};

/* Object settings at byte_2000EC0, layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u8 PlacementBase; /* added to the type to pick a placement */
    u8 pad_07[0x13];
    u8 ExtraWord2c[OBJECT_TYPE_COUNT]; /* by type */
    u8 Param2[OBJECT_TYPE_COUNT];      /* by type: animation index */
    u8 Param3[OBJECT_TYPE_COUNT];      /* by type */
    u8 ExtraWord30[OBJECT_TYPE_COUNT]; /* by type */
    u8 Timer[PLACEMENT_COUNT];         /* by placement */
    u32 X[PLACEMENT_COUNT];            /* by placement */
    u32 Y[PLACEMENT_COUNT];            /* by placement */
} FieldObjectSettings;

/* Fills a map object's fields from the settings at byte_2000EC0, loads its
 * map-group extents and animation with no shadow, and clears event flag 0x5E5
 * when the object's type is the one for the current map group. */
u32 refresh_battle_object_sprite(OverworldMapObject *obj) {
    FieldObjectSettings *settings = (FieldObjectSettings *)&byte_2000EC0;

    /* Per-type settings. */
    u32 type = obj->Param1;
    obj->ExtraWord2c = settings->ExtraWord2c[type];
    obj->Param2 = settings->Param2[type];
    obj->Param3 = settings->Param3[type];
    obj->ExtraWord30 = settings->ExtraWord30[type];

    /* Placement settings, offset by the stored base. */
    u32 placement = settings->PlacementBase + type;
    obj->Timer = settings->Timer[placement];
    obj->X = settings->X[placement];
    obj->Y = settings->Y[placement];

    call_battleObject_loadMapGroupExtents_80A7514_sub_80A76E8(obj);
    call_sprite_setAnimation_sub_80A76E8(obj->Param2, (ObjectHeader *)obj);
    /* Loading the animation data hands the object pointer back. */
    obj = call_sprite_loadAnimationData_sub_80A76E8((ObjectHeader *)obj);
    call_sprite_noShadow_sub_80A76E8((ObjectHeader *)obj);

    /* The type that clears the event depends on the map group. */
    u32 clearing_type = CLEARING_TYPE_ELSEWHERE;
    u32 map_group = eToolkit.GameStatePtr->MapGroup;
    if (map_group == SPECIAL_MAP_GROUP) {
        clearing_type = CLEARING_TYPE_IN_SPECIAL_MAP;
    }

    if (obj->Param1 == clearing_type) {
        call_ClearEventFlagFromImmediate_sub_80A76E8(EVENT_5E5_BANK, EVENT_5E5_FLAG);
    }

    return (uintptr_t)obj;
}

/* battleObject_loadFieldsFrom2000EC0_80A76E8(r5 = battle object) -> r5 (r6 is untouched) */
Next battleObject_loadFieldsFrom2000EC0_80A76E8(void) {
    R5 = refresh_battle_object_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastsp_setAITemplateStats_80A775C ── */
/* Sizes of the per-fighter arrays in the AI template buffer. */
enum {
    TEMPLATE_SLOTS = 3,  /* entries indexed by slot */
    TEMPLATE_ENTRIES = 6 /* entries indexed by turn counter + slot */
};

/* Per-fighter AI template buffer at byte_2000EC0, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1A];
    u8 TimeStopMirrorHeld[TEMPLATE_SLOTS];
    u8 APwrAtk[TEMPLATE_SLOTS];
    u8 BButton[TEMPLATE_SLOTS];
    u8 JoypadFrozen[TEMPLATE_SLOTS];
    u8 JoypadPressed[TEMPLATE_ENTRIES];
    u32 AiDifficultyTier[TEMPLATE_ENTRIES];
    u32 CounterHealDamage[TEMPLATE_ENTRIES];
} AITemplateBuffer;

/* The words of an AI data record that are copied whole, layout as this function reads them. */
typedef struct {
    u8 pad_00[0x0C];
    u32 AiDifficultyTier;
    u32 CounterHealDamage;
    u8 pad_14[0x10];
    u32 JoypadPressed;
    u8 pad_28[0x04];
    u32 TimeStopMirrorHeld;
    u32 JoypadFrozen;
} AITemplateSourceWords;

/* Copy one AI template's stats into the per-fighter template buffer.
 * src: AI data record of the battle object; tmpl: AI template. */
void store_ai_template_stats(AIData *src, AIData *tmpl) {
    AITemplateBuffer *buffer = (AITemplateBuffer *)&byte_2000EC0;
    const AITemplateSourceWords *words = (const AITemplateSourceWords *)src;
    u32 slot = src->NaviBonusIndex;
    u32 index = tmpl->SelfDestructTurnCounter + slot;

    buffer->TimeStopMirrorHeld[slot] = words->TimeStopMirrorHeld;
    buffer->APwrAtk[slot] = src->APwrAtk;
    buffer->BButton[slot] = src->BButton;
    buffer->JoypadFrozen[slot] = words->JoypadFrozen;
    buffer->JoypadPressed[index] = words->JoypadPressed;

    buffer->AiDifficultyTier[index] = words->AiDifficultyTier;
    buffer->CounterHealDamage[index] = words->CounterHealDamage;
}

/* 080A775C: inputs r5 (battle object record), r6 (AI template); no outputs. */
Next battle_beastsp_setAITemplateStats_80A775C(void) {
    store_ai_template_stats(G(AIData, R5), G(AIData, R6));
    RETURN_TO_CALLER();
}

/* ── ow_dispatchObjectHandler_80A77A8 ── */
/* the handlers of off_80A77BC (typed functions, called directly) */
void setup_object_sprite_sprite_setupObjectSprite(OverworldMapObject *obj);
SpriteUpdateResult tick_animation_with_end_event(OverworldMapObject *obj);
u32 free_overworld_map_object_ow_freeMapObject(OverworldMapObject *map_object);
/* Selectors of off_80A77BC (a byte offset; the ROM words, in order: 0x080a77c9, 0x080a77fd, 0x080a7813). */
enum {
    RUN_SPRITE_SETUP_OBJECT_SPRITE = 0,
    RUN_SPRITE_TICK_ANIMATION_WITH_END_EVENT_80A77FC = 4,
    RUN_OW_FREE_MAP_OBJECT = 8,
};

/* Dispatch the per-type routine for the object in r5. The routine's results
 * are whatever it leaves in r2-r5 and r8-r12; since the call goes through
 * the real register file, those pass straight through to the caller. */
static void sub_80A77A8_dispatch(OverworldMapObject *object) {
    u32 selection = object->CurState;
    switch (selection) {
    case RUN_SPRITE_SETUP_OBJECT_SPRITE:
        setup_object_sprite_sprite_setupObjectSprite(object);
        break;
    case RUN_SPRITE_TICK_ANIMATION_WITH_END_EVENT_80A77FC:
        tick_animation_with_end_event(object);
        break;
    case RUN_OW_FREE_MAP_OBJECT:
        free_overworld_map_object_ow_freeMapObject(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2003b500) */
        break;
    }
}

/* ow_dispatchObjectHandler_80A77A8(r5 = object) -> r3, r4, r5, r8, r9, r10, r11, r12 from the callee */
Next ow_dispatchObjectHandler_80A77A8(void) {
    sub_80A77A8_dispatch(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setupObjectSprite ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    MAP_OBJECT_SPRITE_LOAD_FLAGS_sprite_setupObjectSprite = 0x80, /* first argument of sprite_load for map objects */
    MAP_OBJECT_SPRITE_CATEGORY = 0x1C                             /* sprite category of map objects */
};

/* Initialise an overworld map object: flag it, load its sprite, apply its
 * animation, palette and priority without a shadow, then advance it to the
 * update state and refresh the sprite. */
void setup_object_sprite_sprite_setupObjectSprite(OverworldMapObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    /* Param4 is the sprite index within the category. */
    load_object_sprite_sprite_load(MAP_OBJECT_SPRITE_LOAD_FLAGS_sprite_setupObjectSprite, MAP_OBJECT_SPRITE_CATEGORY,
                                   obj->Param4, header);

    set_sprite_animation_sprite_setAnimation(header, obj->Param1);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_no_shadow(header);

    set_sprite_palette(obj->Param2, header);
    set_sprite_priority_sprite_setPriority_8002E14(obj->Param3, header);

    obj->CurState = CUR_STATE_UPDATE;
    sprite_update_frame(header);
}

/* sprite_setupObjectSprite: no results of its own. */
Next sprite_setupObjectSprite(void) {
    setup_object_sprite_sprite_setupObjectSprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_tickAnimationWithEndEvent_80A77FC ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum { FRAME_FLAG_ANIMATION_END = 0x80, SPRITE_EVENT_ANIMATION_END = 8 };

/* Signal the end of the animation cycle before updating the sprite. */
SpriteUpdateResult tick_animation_with_end_event(OverworldMapObject *obj) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);

    if (frame.attr_flags & FRAME_FLAG_ANIMATION_END) {
        obj->CurState = SPRITE_EVENT_ANIMATION_END;
    }

    return sprite_update_frame((ObjectHeader *)obj);
}

Next sprite_tickAnimationWithEndEvent_80A77FC(void) {
    SpriteUpdateResult update = tick_animation_with_end_event(G(OverworldMapObject, R5));
    R2 = update.palette_record;
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObject ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Frees an overworld map object through FreeOverworldMapObject and hands back
 * the pass-through value that the release leaves for the caller. */
u32 free_overworld_map_object_ow_freeMapObject(OverworldMapObject *map_object) {
    UnscalableResult released = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
    return released.flag_word;
}

/* ow_freeMapObject(r5 = map object) -> r2 as left by FreeOverworldMapObject, r5 unchanged */
Next ow_freeMapObject(void) {
    R2 = free_overworld_map_object_ow_freeMapObject(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchOnSubtype_80A781C ── */
/* Per-state setup of a Beast Out sprite object. The object's state byte is a byte
 * offset into the three-entry handler table. */

enum {
    STATE_SETUP_FALZAR = 0,       /* set up the Falzar Beast Out sprite */
    STATE_SETUP_BEAST_SPRITE = 4, /* set up the Beast Out effect sprite */
    STATE_FREE_MAP_OBJECT = 8     /* free the overworld map object */
};

u32 setup_beast_out_falzar(OverworldMapObject *sprite);
BeastOutSpriteSetup setup_beast_out_sprite(OverworldMapObject *sprite);
UnscalableResult free_map_object_handler(OverworldMapObject *map_object);

/* Runs the setup routine for this object's state. Returns the sprite flags the
 * routine leaves, or the value passed in when it leaves none. */
static u32 dispatch_on_subtype(BattleObject *object, u32 flags) {
    OverworldMapObject *map_object = (OverworldMapObject *)object;

    switch (object->CurState) {
    case STATE_SETUP_FALZAR:
        flags = setup_beast_out_falzar(map_object);
        break;
    case STATE_SETUP_BEAST_SPRITE:
        flags = setup_beast_out_sprite(map_object).flags;
        break;
    case STATE_FREE_MAP_OBJECT:
        free_map_object_handler(map_object);
        break;
    default:
        break; /* past the handler table: never happens */
    }
    return flags;
}

/* battleObject_dispatchOnSubtype_80A781C: 080A781C-080A783C THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r4 r5 r6 r10 r11
 *   clobbers (unused by callers): nz c v r0 r1 r3 r7 r8 r9 r12 lr r2
 *   preserved: - */
Next battleObject_dispatchOnSubtype_80A781C(void) {
    R4 = dispatch_on_subtype(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── sprite_setupBeastOutFalzar ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
BeastOutSpriteSetup setup_beast_out_sprite(OverworldMapObject *sprite);

enum {
    FALZAR_SPRITE_LOAD_FLAGS = 0x80,
    FALZAR_SPRITE_CATEGORY = 0x1C,
    FALZAR_SPRITE_INDEX = 0x47,
    FALZAR_SPRITE_PALETTE = 0,
    FALZAR_STATE_SPRITE_READY = 4 /* object state once its sprite is loaded and configured */
};

/* Set up an object as the Falzar Beast Out sprite: load the graphics, start its
 * animation without a shadow and with the default palette, then run the shared
 * Beast Out sprite setup. Returns the object flags chosen by that setup. */
u32 setup_beast_out_falzar(OverworldMapObject *sprite) {
    sprite->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    u32 load_value = load_object_sprite_sprite_load(FALZAR_SPRITE_LOAD_FLAGS, FALZAR_SPRITE_CATEGORY,
                                                    FALZAR_SPRITE_INDEX, (ObjectHeader *)sprite);

    /* The animation number is read before the sprite load's value is stored beside it. */
    u8 animation = sprite->Param1;
    sprite->Param2 = load_value;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, animation);

    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
    set_sprite_no_shadow((ObjectHeader *)sprite);
    set_sprite_palette(FALZAR_SPRITE_PALETTE, (ObjectHeader *)sprite);
    sprite->CurState = FALZAR_STATE_SPRITE_READY;

    return setup_beast_out_sprite(sprite).flags;
}

/* sprite_setupBeastOutFalzar: r5 = sprite object -> r4 (r5 and r6 unchanged) */
Next sprite_setupBeastOutFalzar(void) {
    R4 = setup_beast_out_falzar(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setupBeastOutSprite_80A786C ── */
SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
BeastSpDmg load_beast_sp_dmg(void);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    BEAST_FLAGS_HIDDEN = 1,
    BEAST_FLAGS_SHOWN = 3,
    BEAST_SPRITE_PRIORITY = 2,
    BEAST_COUNT_MAX = 16, /* the loader caps the count at this value */
};

/* Set up the Beast Out sprite object from the current battle data:
 * position, animation, visibility, alpha and priority, then update it once. */
BeastOutSpriteSetup setup_beast_out_sprite(OverworldMapObject *sprite) {
    BeastSpDmg beast = load_beast_sp_dmg();

    sprite->X = beast.value_00;
    sprite->Y = beast.value_04;
    sprite->Z = beast.value_08;
    sprite->Param1 = beast.value_0C; /* animation to show */

    /* a count of 0 stays hidden; 0 and the maximum are drawn without alpha blending */
    u32 count = beast.count;
    u32 flags = (count == 0) ? BEAST_FLAGS_HIDDEN : BEAST_FLAGS_SHOWN;
    if (count == 0 || count == BEAST_COUNT_MAX) {
        disable_sprite_alpha((ObjectHeader *)sprite, (uintptr_t)sprite);
    }
    sprite->Flags = flags;

    set_sprite_priority_sprite_setPriority_8002E14(BEAST_SPRITE_PRIORITY, (ObjectHeader *)sprite);

    /* restart the animation only if it changed */
    u32 anim = sprite->Param1;
    if (anim != sprite->Param2) {
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, anim);
        /* the value recorded below is the palette offset the loader returns */
        anim = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite).palette_offset;
    }
    sprite->Param2 = anim;

    SpriteUpdateResult update = sprite_update_frame((ObjectHeader *)sprite);

    return (BeastOutSpriteSetup){flags, update};
}

/* sprite_setupBeastOutSprite_80A786C(r5 = sprite object)
 * r4 is left holding the object flags, r2 as the sprite update leaves it. */
Next sprite_setupBeastOutSprite_80A786C(void) {
    BeastOutSpriteSetup setup = setup_beast_out_sprite(G(OverworldMapObject, R5));
    R2 = setup.update.palette_record;
    R4 = setup.flags;
    RETURN_TO_CALLER();
}

/* ── battleObject_freeMapObjectHandler_80A78AE ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free the overworld map object tied to a battle object. */
UnscalableResult free_map_object_handler(OverworldMapObject *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
}

/* battleObject_freeMapObjectHandler_80A78AE: 080A78AE-080A78B8 THUMB inputs: r5 lr */
Next battleObject_freeMapObjectHandler_80A78AE(void) {
    UnscalableResult res = free_map_object_handler(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battle_aiDispatchByAIDataBLeftAbility_80A78B8 ── */
BattleObject *ai_data_record_ptr(u32 slot);
void beast_sp_init(BattleObject *object, BattleObject *owner);
void beastsp_stepper(Rec_step_camera_pan_ent *object, BeastSpScriptState *state);
u32 ow_brighten_to_white_step(OverworldMapObject *object);
UnscalableResult free_overworld_map_object_ow_freeObjectWrapper(ObjectHeader *object);

/* Byte offsets into the handler table, as held in the object's CurState. */
enum {
    STEP_BEAST_SP_INIT = 0,
    STEP_BEAST_SP_UPDATE = 4,
    STEP_BRIGHTEN_TO_WHITE = 8,
    STEP_FREE_OBJECT_battle_aiDispatchByAIDataBLeftAbility_80A78B8 = 0xC
};

/* Looks up this object's AI data record and runs the handler selected by its current state. */
static void dispatch_ai_data_left_ability(OverworldMapObject *object) {
    BattleObject *ai_data = ai_data_record_ptr(object->Param1);

    switch (object->CurState) {
    case STEP_BEAST_SP_INIT:
        beast_sp_init((BattleObject *)object, ai_data);
        break;
    case STEP_BEAST_SP_UPDATE:
        beastsp_stepper((Rec_step_camera_pan_ent *)object, (BeastSpScriptState *)ai_data);
        break;
    case STEP_BRIGHTEN_TO_WHITE:
        ow_brighten_to_white_step(object);
        break;
    case STEP_FREE_OBJECT_battle_aiDispatchByAIDataBLeftAbility_80A78B8:
        free_overworld_map_object_ow_freeObjectWrapper((ObjectHeader *)object);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* battle_aiDispatchByAIDataBLeftAbility_80A78B8: 080A78B8-080A78E0 THUMB
 * Inputs: r5 (object), r10, lr. Outputs: r4-r7 restored to entry values, as the original's pop does. */
Next battle_aiDispatchByAIDataBLeftAbility_80A78B8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    dispatch_ai_data_left_ability(G(OverworldMapObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpInit ── */
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void beastsp_stepper(Rec_step_camera_pan_ent *object, BeastSpScriptState *state);

enum {
    BEAST_SP_SPRITE_PRIORITY = 2,      /* OAM priority given to the beast sprite */
    BEAST_SP_STATE_RUNNING = 4,        /* initial CurState of the beast object */
    BEAST_SP_SPRITE_LOAD_FLAGS = 0x80, /* sprite load flags for the beast sprite */
    BEAST_SP_SPRITE_CATEGORY = 0x1C,   /* sprite category of the beast sprite */
    BEAST_SP_SPRITE_INDEX = 0x49       /* index of the beast sprite in its category */
};

/* Set up a Beast SP sprite object: load its sprite and the animation matching the
 * owner's type, set it to draw without a shadow, then run the first Beast SP step. */
void beast_sp_init(BattleObject *object, BattleObject *owner) {
    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);

    load_object_sprite_sprite_load(BEAST_SP_SPRITE_LOAD_FLAGS, BEAST_SP_SPRITE_CATEGORY, BEAST_SP_SPRITE_INDEX,
                                   (ObjectHeader *)object);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, owner->Type);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    set_sprite_priority_sprite_setPriority_8002E14(BEAST_SP_SPRITE_PRIORITY, (ObjectHeader *)object);

    /* Both HP halves are cleared together. */
    object->HP = 0;
    object->MaxHP = 0;
    object->CurState = BEAST_SP_STATE_RUNNING;

    beastsp_stepper((Rec_step_camera_pan_ent *)object, (BeastSpScriptState *)owner);
}

/* battle_beastSpInit(r5 = object, r6 = owner); r2, r10 and r11 are left by the stepper */
Next battle_beastSpInit(void) {
    u32 object = R5, saved_r4 = R4, saved_r7 = R7;
    beast_sp_init(G(BattleObject, object), G(BattleObject, R6));
    R5 = object;
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpStepper_80A7912 ── */
u32 start_facing_step(OverworldMapObject *sprite, Rec_start_facing_step_object *object,
                      Rec_start_facing_step_step *step);
u32 step_camera_pan(Rec_step_camera_pan_ent *ent, CameraPanRecord *pan);
u32 beastsp_delay_countdown(BeastspCountdownState *countdown, Rec_beastsp_delay_countdown_params *params);
u32 beast_sp_step_clear_byte_and_finish(u8 *state_byte_address);
u32 store_enemy_ai_operand_offset(BattleObject *object, Rec_store_enemy_ai_operand_offset_script *script,
                                  u8 *offset_slot_addr);
u32 battle_checkEnemyInRange(const Rec_step_camera_pan_ent *enemy, u8 *trigger_counter,
                             const Rec_beastsp_delay_countdown_params *attack);
u32 battle_ai_data_for_enemy_index(u32 enemy_index);
void check_beast_sp_trigger(Rec_step_camera_pan_ent *trigger);
void setup_enemy_sprite(OverworldMapObject *sprite, EnemySpriteScriptState *state, EnemySpriteRecord *record);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Selectors of off_80A7950 (a byte offset; the ROM words, in order: 0x080a79dd, 0x080a7a41, 0x080a7aa5, 0x080a7ad5, 0x080a7ae1, 0x080a7afb, 0x080a7b33). */
enum {
    RUN_OBJECT_START_FACING_STEP = 0,
    RUN_CAMERA_SINE_EASE_PAN_STEP = 4,
    RUN_BATTLE_BEASTSP_DELAY_COUNTDOWN = 8,
    RUN_BATTLE_BEAST_SP_STEP_CLEAR_BYTE_AND_FINISH = 12,
    RUN_BATTLE_AI_SCRIPT_STORE_OPERAND_OFFSET = 16,
    RUN_BATTLE_ENEMY_SPRITE_SETUP_FROM_RECORD = 20,
    RUN_BATTLE_CHECK_ENEMY_IN_ATTACK_RANGE_AND_TRIGGER = 24,
};

/* Run the steps of a beast transformation's script until one has to wait. Each step's number is a byte offset into the
 * handler table. The position is kept in STATE between two calls. */
void beastsp_stepper(Rec_step_camera_pan_ent *object, BeastSpScriptState *state) {
    bool goes_on;
    object->unk_0C = state->X;
    object->unk_10 = state->Y;
    object->unk_14 = state->Z;
    do {
        u8 *script = (u8 *)(uintptr_t)battle_ai_data_for_enemy_index(object->unk_04);
        u8 *step = script + state->ScriptOffset;
        goes_on = false;
        switch (*step) {
        case RUN_OBJECT_START_FACING_STEP:
            goes_on = start_facing_step((OverworldMapObject *)object, (Rec_start_facing_step_object *)state,
                                        (Rec_start_facing_step_step *)step) != 0;
            break;
        case RUN_CAMERA_SINE_EASE_PAN_STEP:
            goes_on = step_camera_pan(object, (CameraPanRecord *)state) != 0;
            break;
        case RUN_BATTLE_BEASTSP_DELAY_COUNTDOWN:
            goes_on = beastsp_delay_countdown((BeastspCountdownState *)state,
                                              (Rec_beastsp_delay_countdown_params *)step) != 0;
            break;
        case RUN_BATTLE_BEAST_SP_STEP_CLEAR_BYTE_AND_FINISH:
            goes_on = beast_sp_step_clear_byte_and_finish((u8 *)state) != 0;
            break;
        case RUN_BATTLE_AI_SCRIPT_STORE_OPERAND_OFFSET:
            goes_on = store_enemy_ai_operand_offset((BattleObject *)object,
                                                    (Rec_store_enemy_ai_operand_offset_script *)step, (u8 *)state) != 0;
            break;
        case RUN_BATTLE_ENEMY_SPRITE_SETUP_FROM_RECORD:
            setup_enemy_sprite((OverworldMapObject *)object, (EnemySpriteScriptState *)state,
                               (EnemySpriteRecord *)step);
            goes_on = true;
            break;
        case RUN_BATTLE_CHECK_ENEMY_IN_ATTACK_RANGE_AND_TRIGGER:
            goes_on = battle_checkEnemyInRange(object, (u8 *)state, (Rec_beastsp_delay_countdown_params *)step) != 0;
            break;
        default: /* past the handler table */
            break;
        }
    } while (goes_on);
    check_beast_sp_trigger(object);
    state->X = object->unk_0C;
    state->Y = object->unk_10;
    state->Z = object->unk_14;
    sprite_update_frame((ObjectHeader *)object);
}

/* battle_beastSpStepper_80A7912(r5 = the object, r6 = the script state) */
Next battle_beastSpStepper_80A7912(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    beastsp_stepper(G(Rec_step_camera_pan_ent, R5), G(BeastSpScriptState, R6));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_objectBrightenToWhiteUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_ow_objectBrightenToWhiteUpdate(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

typedef struct {
    u32 object;
} call_FreeOverworldMapObject_result_ow_objectBrightenToWhiteUpdate;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_ow_objectBrightenToWhiteUpdate
call_FreeOverworldMapObject_ow_objectBrightenToWhiteUpdate(OverworldMapObject *r5) {
    free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_ow_objectBrightenToWhiteUpdate){((u32)(uintptr_t)r5)};
}

typedef struct {
    u32 value0, value1, value2, value3;
    bool z, n, c, v;
} call_sprite_update_result_ow_objectBrightenToWhiteUpdate;
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline call_sprite_update_result_ow_objectBrightenToWhiteUpdate
call_sprite_update_ow_objectBrightenToWhiteUpdate(OverworldMapObject *r5) {
    SpriteUpdateResult result = sprite_update_frame(((ObjectHeader *)r5));
    return (call_sprite_update_result_ow_objectBrightenToWhiteUpdate){
        result.sub_frame_offset,
        result.palette_row,
        result.palette_record,
        result.last_sub_frame,
        (result.palette_row == 0),
        ((s32)result.palette_row < 0),
        ((u32)result.carry_overflow + (u32)result.carry_overflow < (u32)result.carry_overflow),
        (((~((u32)result.carry_overflow ^ (u32)result.carry_overflow) &
           ((u32)result.carry_overflow ^ ((u32)result.carry_overflow + (u32)result.carry_overflow))) >>
          31) != 0)};
}

enum {
    FADE_TABLE_END_ow_objectBrightenToWhiteUpdate = 0xFF /* fade step that marks the end of the fade */
};

/* Overworld map-object color fade toward white (called once per frame).
 * The frame counter (advanced by 1 each call) indexes two tables at half rate:
 * the fade step table, whose end marker means the fade is finished and the object is freed,
 * and the level table, which gives the shader brightness. While fading, the step is
 * added to the object's height (high half of Z), and the shader is set to
 * the level in all three color channels. Returns the third value of the sprite update. */
u32 ow_brighten_to_white_step(OverworldMapObject *object) {
    u32 frame_index = object->Timer >> 1;
    u8 fade_step = byte_80A79B0[frame_index];

    if (fade_step != FADE_TABLE_END_ow_objectBrightenToWhiteUpdate) {
        object->Z += fade_step << 16;

        u32 level = byte_80A79C4[frame_index];
        u32 color = level | (level << 5) | (level << 10);
        call_sprite_setColorShader_ow_objectBrightenToWhiteUpdate(color, (ObjectHeader *)object);
    } else {
        /* The timer and sprite updates below still apply to the freed object. */
        call_FreeOverworldMapObject_ow_objectBrightenToWhiteUpdate(object);
    }

    object->Timer++;
    return call_sprite_update_ow_objectBrightenToWhiteUpdate(object).value2;
}

/* ow_objectBrightenToWhiteUpdate(r5 = object) -> r2 */
Next ow_objectBrightenToWhiteUpdate(void) {
    R2 = ow_brighten_to_white_step(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_freeObjectWrapper ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Frees an overworld map object. Returns what FreeOverworldMapObject leaves
 * behind, unchanged. */
UnscalableResult free_overworld_map_object_ow_freeObjectWrapper(ObjectHeader *object) {
    return free_overworld_map_object_FreeOverworldMapObject(object);
}

/* ow_freeObjectWrapper: 080A79D4-080A79DC, bn6f asm29.s:5350 Forwards to FreeOverworldMapObject. */
Next ow_freeObjectWrapper(void) {
    UnscalableResult res = free_overworld_map_object_ow_freeObjectWrapper(G(ObjectHeader, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── object_startFacingStep ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 add_to_byte(u8 *counter, u32 addend);

/* object_startFacingStep: 0x080A79DC
 * Begin a facing step for a battle object: pick the animation for the new
 * facing direction, compute the scaled step offset from the direction table,
 * seed the object's timer with a BIOS Div, and snapshot the start position. */

enum {
    DIV_FIXED_POINT = 0x4000, /* dividend of the step timer division */
    STEP_STATE_ADVANCE = 4    /* added to the object's first byte once the step is set up */
};

/* Sets up the step described by the descriptor, starting at the sprite's position. Returns 1. */
u32 start_facing_step(OverworldMapObject *sprite, Rec_start_facing_step_object *object,
                      Rec_start_facing_step_step *step) {
    /* Face the direction given by the descriptor and load its animation */
    u8 animation = step->unk_01;
    object->unk_02 = animation;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);

    /* Step offset for this direction, taken from the signed byte pair table,
     * shifted into the high half and scaled by the descriptor's step length,
     * then offset by the sprite's position */
    u32 direction = object->unk_02;
    const Rec_byte_80A7A38 *entry = &byte_80A7A38[direction];
    u32 length = step->unk_03;
    u32 step_dx = entry->unk_00 << 16;
    u32 step_dy = entry->unk_01 << 16;
    object->unk_1C = step_dx * length + sprite->X;
    object->unk_20 = step_dy * length + sprite->Y;

    /* The quotient seeds the object's timer; the dividend minus the remainder
     * is kept in a halfword */
    u32 divisor = step->unk_02;
    BiosDivision timing = bios_divide(DIV_FIXED_POINT, divisor);
    object->unk_24 = timing.quotient;
    object->unk_06 = DIV_FIXED_POINT - timing.remainder;

    /* Remember where the step starts */
    object->unk_14 = sprite->X;
    object->unk_18 = sprite->Y;

    /* Advance the object's first byte to the next step state */
    add_to_byte((u8 *)object, STEP_STATE_ADVANCE);

    return 1;
}

/* object_startFacingStep(r5 = sprite, r6 = object, r7 = step) -> r0 = 1, NZ set */
Next object_startFacingStep(void) {
    R0 = start_facing_step(G(OverworldMapObject, R5), G(Rec_start_facing_step_object, R6),
                           G(Rec_start_facing_step_step, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── camera_sineEasePanStep ── */
u32 battle_input_blocked(void);
u32 add_to_byte(u8 *counter, u32 addend);

enum {
    SINE_QUARTER_TURN = 0x40 /* sine table index of 90 degrees */
};

/* camera_sineEasePanStep: one tick of a sinusoidal ease-out pan from the start position
 * to the target position. Does nothing while input is blocked or the battle is busy.
 * Returns 1 on the tick where the pan finishes and the position snaps to the target,
 * else 0. */
u32 step_camera_pan(Rec_step_camera_pan_ent *ent, CameraPanRecord *pan) {
    if (battle_input_blocked()) {
        return 0;
    }

    s32 remaining = pan->TimeLeft - pan->TimeStep;

    if (remaining <= 0) {
        /* Easing finished: snap to the target and advance the state. */
        ent->unk_0C = pan->TargetX;
        ent->unk_10 = pan->TargetY;
        add_to_byte(&pan->State, 1);
        return 1;
    }

    pan->TimeLeft = remaining;

    /* The ease factor rises along a quarter sine as the time left (8.8 fixed point) runs out. */
    s16 ease = math_sinTable[SINE_QUARTER_TURN - (remaining >> 8)];

    /* Offset from the start = (distance / 256) * ease factor. */
    s32 offset_x = ((pan->TargetX - pan->StartX) >> 8) * ease;
    s32 offset_y = ((pan->TargetY - pan->StartY) >> 8) * ease;

    ent->unk_0C = offset_x + pan->StartX;
    ent->unk_10 = offset_y + pan->StartY;

    return 0;
}

/* camera_sineEasePanStep(r5 = moved object, r6 = pan record) -> nz */
Next camera_sineEasePanStep(void) {
    u32 finished = step_camera_pan(G(Rec_step_camera_pan_ent, R5), G(CameraPanRecord, R6));
    SET_FLAGS_NZ(finished);
    RETURN_TO_CALLER();
}

/* ── battle_beastspDelayCountdown ── */
u32 add_to_byte(u8 *counter, u32 addend);
/* generated wrapper: addToByteAtR6_80A7BA2 calls its typed function add_to_byte directly (C values, no guest registers) */
static inline void call_addToByteAtR6_80A7BA2(u32 addend, u8 *counter) {
    add_to_byte(counter, addend);
}

u32 battle_input_blocked(void);

/* Beast-SP delay countdown (battle_beastspDelayCountdown, 0x080A7AA4). */
enum {
    COUNTDOWN_IDLE = 0,
    COUNTDOWN_RUNNING = 1,
    EXPIRED_STEP_ADVANCE = 2 /* added to the step byte when the countdown expires */
};

/* Ticks the countdown unless input is blocked.
 * Returns 1 only on the call where the countdown runs out, else 0. */
u32 beastsp_delay_countdown(BeastspCountdownState *countdown, Rec_beastsp_delay_countdown_params *params) {
    if (battle_input_blocked() != 0) { /* input blocked: do nothing */
        return 0;
    }

    /* Idle: start a new countdown using the delay from the parameter block. */
    if (countdown->Phase == COUNTDOWN_IDLE) {
        countdown->Timer = params->unk_01;
        countdown->Phase = COUNTDOWN_RUNNING;
    }

    /* Tick the timer. It expires when it was already 0 before this tick. */
    s32 timer = countdown->Timer - 1;
    countdown->Timer = timer;
    if (timer >= 0) {
        return 0;
    }

    /* Countdown finished: go idle and advance the step. */
    countdown->Phase = COUNTDOWN_IDLE;
    call_addToByteAtR6_80A7BA2(EXPIRED_STEP_ADVANCE, &countdown->Step);
    return 1;
}

/* Thin adapter: the flags come from the expired result (Z set when 0, clear
 * when 1), as the original's MOVS does. */
Next battle_beastspDelayCountdown(void) {
    u32 expired = beastsp_delay_countdown(G(BeastspCountdownState, R6), G(Rec_beastsp_delay_countdown_params, R7));
    SET_FLAGS_NZ(expired);
    RETURN_TO_CALLER();
}

/* ── battle_beastSpStep_clearByteAndFinish_80A7AD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_byte_at(u8 *address, u32 value);
/* generated wrapper: storeByteAt_r6_80A7B9E calls its typed function store_byte_at directly (C values, no guest registers) */
static inline void call_storeByteAt_r6_80A7B9E_battle_beastSpStep_clearByteAndFinish_80A7AD4(u32 value, u8 *address) {
    store_byte_at(address, value);
}

/* Clear the step's state byte, then return 1 to report the sp-step as finished. */
u32 beast_sp_step_clear_byte_and_finish(u8 *state_byte_address) {
    call_storeByteAt_r6_80A7B9E_battle_beastSpStep_clearByteAndFinish_80A7AD4(0, state_byte_address);
    return 1;
}

/* battle_beastSpStep_clearByteAndFinish_80A7AD4: 080A7AD4-080A7AE0 THUMB, bn6f asm29.s:5504
 * inputs: r6 lr; outputs: nz r0 r4 r5 r6 r7 lr; preserved: r4 r5 r6 r7 */
Next battle_beastSpStep_clearByteAndFinish_80A7AD4(void) {
    R0 = beast_sp_step_clear_byte_and_finish(G(u8, R6));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_aiScript_storeOperandOffset_80A7AE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_u32_unaligned(u8 *addr);
/* generated wrapper: readU32Unaligned calls its typed function read_u32_unaligned directly (C values, no guest registers) */
static inline u32 call_readU32Unaligned(u8 *addr) {
    return read_u32_unaligned(addr);
}

u32 battle_ai_data_for_enemy_index(u32 enemy_index);

void store_byte_at(u8 *address, u32 value);
/* generated wrapper: storeByteAt_r6_80A7B9E calls its typed function store_byte_at directly (C values, no guest registers) */
static inline void call_storeByteAt_r6_80A7B9E(u32 value, u8 *address) {
    store_byte_at(address, value);
}

/* Script command: read the 32-bit operand that follows the command byte, take
 * its offset from the AI data base of the enemy, and store that offset as a
 * byte at the given AI offset slot. Always returns 1. */
u32 store_enemy_ai_operand_offset(BattleObject *object, Rec_store_enemy_ai_operand_offset_script *script,
                                  u8 *offset_slot_addr) {
    u32 operand = call_readU32Unaligned(&script->unk_01);
    u32 ai_base = battle_ai_data_for_enemy_index(object->Param1);

    call_storeByteAt_r6_80A7B9E(operand - ai_base, offset_slot_addr);
    return 1;
}

/* battle_aiScript_storeOperandOffset_80A7AE0(r5 = object, r6 = AI offset slot, r7 = script pointer); r4, r6 and r7 are preserved */
Next battle_aiScript_storeOperandOffset_80A7AE0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R0 = store_enemy_ai_operand_offset(G(BattleObject, R5), G(Rec_store_enemy_ai_operand_offset_script, R7), G(u8, R6));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_enemySprite_setupFromRecord_80A7AFA ── */
u32 read_signed_halfword(u8 *addr);
u32 get_shifted_enemy_table_byte(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 add_to_byte(u8 *counter, u32 addend);

enum {
    ENEMY_SPRITE_RECORD_SIZE = 7,
};

/* Places the enemy sprite from the record (the height comes from the enemy table),
 * remembers and loads the record's animation, then moves the script past the record. */
void setup_enemy_sprite(OverworldMapObject *sprite, EnemySpriteScriptState *state, EnemySpriteRecord *record) {
    u32 animation;

    sprite->X = read_signed_halfword(record->X) << 16;
    sprite->Y = read_signed_halfword(record->Y) << 16;
    sprite->Z = get_shifted_enemy_table_byte();

    animation = read_signed_halfword(record->Animation);
    state->Animation = animation;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
    add_to_byte(&state->ScriptOffset, ENEMY_SPRITE_RECORD_SIZE);
}

/* battle_enemySprite_setupFromRecord_80A7AFA(r5 = sprite, r6 = script state, r7 = source record) -> r5 r6, nz set from r0 = 1 */
Next battle_enemySprite_setupFromRecord_80A7AFA(void) {
    u32 sprite = R5;
    u32 state = R6;
    setup_enemy_sprite(G(OverworldMapObject, sprite), G(EnemySpriteScriptState, state), G(EnemySpriteRecord, R7));
    R5 = sprite;
    R6 = state;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── battle_checkEnemyInAttackRangeAndTrigger_80A7B32 ── */
u32 battle_input_blocked(void);
u32 add_to_byte(u8 *counter, u32 addend);

enum {
    RANGE_SQUARED_SCALE = 2,  /* the reach is distance^2 < 2 * range^2 */
    TRIGGER_COUNTER_STEP = 2, /* added to the trigger counter when in range */
};

/* If the enemy is within the attack's range of the overworld player, advance the
 * trigger counter and return 1. Returns 0 when out of range, or when input is not
 * allowed or the battle is busy. The squared distance must be below
 * 2 * range^2, where range is the attack's byte at +1. */
u32 battle_checkEnemyInRange(const Rec_step_camera_pan_ent *enemy, u8 *trigger_counter,
                             const Rec_beastsp_delay_countdown_params *attack) {
    if (battle_input_blocked() != 0) {
        return 0;
    }

    OWPlayerObject *player = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;

    /* Per-axis offsets in 16.16 fixed point, taken as whole pixels. */
    u32 dx = (s32)(enemy->unk_0C - player->X) >> 16;
    u32 dy = (s32)(enemy->unk_10 - player->Y) >> 16;
    u32 dist_sq = dx * dx + dy * dy;

    s32 range = attack->unk_01;
    s32 threshold = RANGE_SQUARED_SCALE * range * range;

    if ((s32)dist_sq >= threshold) {
        return 0;
    }

    add_to_byte(trigger_counter, TRIGGER_COUNTER_STEP);
    return 1;
}

/* battle_checkEnemyInAttackRangeAndTrigger_80A7B32(r5 r6 r7 r10) -> r0, r5, r6 (r5/r6 unchanged), nz */
Next battle_checkEnemyInAttackRangeAndTrigger_80A7B32(void) {
    R0 = battle_checkEnemyInRange(G(Rec_step_camera_pan_ent, R5), G(u8, R6), G(Rec_beastsp_delay_countdown_params, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── readU32Unaligned ── */
/* Number of bytes in the unaligned u32 and the bit width of one byte. */
enum {
    UNALIGNED_U32_BYTES = 4,
    BITS_PER_BYTE = 8,
};

/* Read a little-endian u32 from a byte address that may be unaligned.
 * Bytes are loaded in order from the lowest address upward, and byte i
 * goes into bits 8*i..8*i+7 of the result. */
u32 read_u32_unaligned(u8 *addr) {
    u32 value = 0;
    for (u32 i = 0; i < UNALIGNED_U32_BYTES; i++) {
        value |= addr[i] << (i * BITS_PER_BYTE);
    }
    return value;
}

/* readU32Unaligned(r0 = address) -> r1 */
Next readU32Unaligned(void) {
    R1 = read_u32_unaligned(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── getSignedHalfword ── */
/* Read a little-endian signed 16-bit value at addr, sign-extended to 32 bits.
 * addr holds the low byte and the byte after it holds the high byte. */
u32 read_signed_halfword(u8 *addr) {
    u16 low_byte = addr[0];
    u16 high_byte = addr[1];
    u16 halfword = low_byte | (high_byte << 8);
    return (s16)halfword;
}

/* getSignedHalfword(address) -> sign-extended halfword in the result register;
 * the address register is left unchanged. */
Next getSignedHalfword(void) {
    R1 = read_signed_halfword(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── storeByteAt_r6_80A7B9E ── */
/* Store one byte into memory at [r6]: a simple setter for an object field. */
void store_byte_at(u8 *address, u32 value) {
    *address = value;
}

/* storeByteAt_r6_80A7B9E(r0 = value, r6 = destination address) -> returns to caller */
Next storeByteAt_r6_80A7B9E(void) {
    store_byte_at(G(u8, R6), R0);
    RETURN_TO_CALLER();
}

/* ── addToByteAtR6_80A7BA2 ── */
/* Returns the full sum, which the original leaves in the result register. */
u32 add_to_byte(u8 *counter, u32 addend) {
    u32 sum = *counter + addend;
    *counter = sum;
    return sum;
}

Next addToByteAtR6_80A7BA2(void) {
    u32 sum = add_to_byte(G(u8, R6), R0);
    RETURN_TO_CALLER();
}

/* ── setBitsInByteAtR6Plus1_80A7BAA ── */
/* Record holding a flag byte; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Flags;
} SetBitsInR6Byte1Record;

/* Set the given bits in the record's flag byte. */
static void set_record_flag_bits(SetBitsInR6Byte1Record *record, u32 bits) {
    record->Flags |= bits;
}

/* setBitsInByteAtR6Plus1_80A7BAA(r0 = bits, r6 = record) -> nothing */
Next setBitsInByteAtR6Plus1_80A7BAA(void) {
    set_record_flag_bits(G(SetBitsInR6Byte1Record, R6), R0);
    RETURN_TO_CALLER();
}

/* ── clearBitsInByte1OfR6_80A7BB2 ── */
/* Clear the bits set in mask from the byte at object+1 (the original leaves r0 and r6 unchanged). */
static void clear_byte1_bits(Rec_clear_byte1_bits_object *object, u32 mask) {
    u8 flags = object->unk_01;
    object->unk_01 = flags & ~mask;
}

/* clearBitsInByte1OfR6_80A7BB2(r0 = bit mask, r6 = object) -> nothing */
Next clearBitsInByte1OfR6_80A7BB2(void) {
    clear_byte1_bits(G(Rec_clear_byte1_bits_object, R6), R0);
    RETURN_TO_CALLER();
}

/* ── testByteAtR6Plus1_80A7BBA ── */
/* Reads the byte at [base + 1]. The caller's r0 mask is tested against it, but
 * callers do not use the resulting flags, so only the byte itself is returned. */
static u32 read_status_byte(Rec_read_status_byte_base *base) {
    return base->unk_01;
}

/* testByteAtR6Plus1_80A7BBA(r0 = mask, r6 = base) -> r1 = byte at [r6 + 1]; flags clobbered */
Next testByteAtR6Plus1_80A7BBA(void) {
    R1 = read_status_byte(G(Rec_read_status_byte_base, R6));
    RETURN_TO_CALLER();
}

/* ── battle_checkBeastSpTrigger_80A7BC0 ── */
u32 battle_input_blocked(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FlagSumResult sum_flag_counts_and_store(u32 last_flag_address);

u32 map_group_id_base(u32 local_index);
/* generated wrapper: beast_getMapGroupIdBase calls its typed function map_group_id_base directly (C values, no guest registers) */
static inline u32 call_beast_getMapGroupIdBase(u32 local_index) {
    return map_group_id_base(local_index);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_battle_checkBeastSpTrigger_80A7BC0(u32 flag) {
    story_flag_set(flag);
}

AIDataVersionFields read_ai_data_version_fields(void);
/* generated wrapper: battle_getAIDataVersionFields_81418E4 calls its typed function read_ai_data_version_fields directly (C values, no guest registers) */
static inline u32 call_battle_getAIDataVersionFields_81418E4(void) {
    return read_ai_data_version_fields().field14;
}

u32 find_enemy_index_for_map_group(void);
/* generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 calls its typed function find_enemy_index_for_map_group directly (C values, no guest registers) */
static inline u32 call_battle_getEnemyIndexFromMapGroup_8142080(void) {
    return find_enemy_index_for_map_group();
}

u32 count_set_event_flags(u32 table_index);
/* generated wrapper: getSetFlagCount calls its typed function count_set_event_flags directly (C values, no guest registers) */
static inline u32 call_getSetFlagCount(u32 table_index) {
    return count_set_event_flags(table_index);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

enum { TRIGGER_STATE_FIRED = 8 };

/* Beast-area special trigger check.
 *
 * Does nothing unless input is allowed and the battle is idle, the player is at
 * the trigger's height and the player is inside the trigger's bounding box.
 * Then it sets the trigger's event flag for this map group, marks the trigger
 * as fired and plays a sound. If the number of set flags matches the AI-data
 * version field, it also sets the cutscene event flag and starts the Beast
 * cutscene. */
void check_beast_sp_trigger(Rec_step_camera_pan_ent *trigger) {
    if (battle_input_blocked() != 0) {
        return;
    }

    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    /* the player must be at the trigger's height */
    if (trigger->unk_14 != player->Z) {
        return;
    }

    /* Player position relative to the trigger, shifted by the box origin,
     * must lie within the box size. */
    s32 rel_x = (player->X + dword_80A7C44) - trigger->unk_0C;
    s32 rel_y = (s32)(player->Y + dword_80A7C48) - (s32)trigger->unk_10;
    if (rel_x < 0) {
        return;
    }
    if (rel_y < 0) {
        return;
    }
    if (rel_x > (s32)dword_80A7C4C) {
        return;
    }
    if (rel_y > (s32)dword_80A7C50) {
        return;
    }

    /* set the event flag of this trigger in the current map group */
    u32 event_flag = call_beast_getMapGroupIdBase(trigger->unk_04);
    call_SetEventFlag_battle_checkBeastSpTrigger_80A7BC0(event_flag);

    trigger->unk_08 = TRIGGER_STATE_FIRED;

    /* activation sound; the sound parameter is the X offset inside the box */
    play_sound_effect(SOUND_UNK_73, rel_x);

    /* the number of set flags must match the AI-data version field */
    sum_flag_counts_and_store(rel_y);
    u32 required_flag_count = call_battle_getAIDataVersionFields_81418E4();
    u32 enemy_index = call_battle_getEnemyIndexFromMapGroup_8142080();
    if (call_getSetFlagCount(enemy_index) != required_flag_count) {
        return;
    }

    call_SetEventFlagFromImmediate(EVENT_1731 >> 8, EVENT_1731 & 0xFF);

    /* launch the Beast-area cutscene, with the enemy index as its parameter */
    u32 cutscene_param = call_battle_getEnemyIndexFromMapGroup_8142080();
    call_StartCutscene(A_beastSpTriggerCutscene_8089DD8, cutscene_param);
}

/* battle_checkBeastSpTrigger_80A7BC0(r5 = trigger, r10 = toolkit, lr)
 * → r5 r6 r10 preserved */
Next battle_checkBeastSpTrigger_80A7BC0(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    check_beast_sp_trigger(G(Rec_step_camera_pan_ent, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_isInputAllowedOrBattleBusy_80A7C58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_isInputAllowedOrBattleBusy_80A7C58(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462_battle_isInputAllowedOrBattleBusy_80A7C58(void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_isInputAllowedOrBattleBusy_80A7C58(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u8 read_elevator_hover_flag(void);
/* generated wrapper: owMapObject_isHoveringElevator_0809E3A2 calls its typed function read_elevator_hover_flag directly (C values, no guest registers) */
static inline bool call_owMapObject_isHoveringElevator_0809E3A2(void) {
    u8 result = read_elevator_hover_flag();
    return ((u32)result) == 0;
}

enum {
    CHATBOX_INPUT_LOCK_FLAG = 0x80 /* chatbox event flag that locks out input */
};

/* Is battle input blocked?
 * Returns 1 as soon as any check says the game is busy, else 0. */
u32 battle_input_blocked(void) {
    /* The chatbox input lock flag is up. */
    if (!call_chatbox_mask_eFlags2009F38_battle_isInputAllowedOrBattleBusy_80A7C58(CHATBOX_INPUT_LOCK_FLAG)) {
        return 1;
    }
    /* A cutscene script is running. */
    if (!call_IsCutsceneScriptNonNull()) {
        return 1;
    }
    /* The player is busy or a cutscene is active. */
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462_battle_isInputAllowedOrBattleBusy_80A7C58()) {
        return 1;
    }
    /* The screen fade check reports equality. */
    if (call_IsScreenFadeActive_battle_isInputAllowedOrBattleBusy_80A7C58()) {
        return 1;
    }
    /* Blocked when the elevator check reports zero, i.e. not hovering according to its summary. */
    if (call_owMapObject_isHoveringElevator_0809E3A2()) {
        return 1;
    }
    return 0;
}

/* battle_isInputAllowedOrBattleBusy_80A7C58: no register inputs beyond lr.
 * Outputs N/Z from the result, as the original's final tst does. */
Next battle_isInputAllowedOrBattleBusy_80A7C58(void) {
    u32 busy = battle_input_blocked();
    SET_FLAGS_NZ(busy);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurAction_80A7C84 ── */
u32 spawn_beast_sp_encounter_object(ObjectHeader *obj);
SpriteUpdateResult update_beast_sp_encounter(OverworldMapObject *object);
UnscalableResult release_map_object_ow_releaseMapObjectCallback(OverworldMapObject *object);

/* CurState is the byte offset of the handler in the table of three. */
enum { ACTION_SPAWN_ENCOUNTER = 0, ACTION_UPDATE_ENCOUNTER = 4, ACTION_RELEASE_OBJECT = 8 };

/* Run the Beast SP encounter object's current action (spawn, update or release)
 * and return the value that handler hands on to the caller. */
static u32 dispatch_cur_action(OverworldMapObject *object) {
    switch (object->CurState) {
    case ACTION_SPAWN_ENCOUNTER:
        return spawn_beast_sp_encounter_object((ObjectHeader *)object);
    case ACTION_UPDATE_ENCOUNTER:
        /* the address of the palette record */
        return update_beast_sp_encounter(object).palette_record;
    case ACTION_RELEASE_OBJECT:
        return release_map_object_ow_releaseMapObjectCallback(object).flag_word;
    default:
        break; /* past the end of the handler table: out of domain */
    }
    return 0;
}

/* battleObject_dispatchCurAction_80A7C84: 080A7C84-080A7CA4 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r2 r4 r5 r6 r10 r11
 *   clobbers (unused by callers): nz c v r0 r1 r3 r8 r9 r12 lr
 *   preserved: r4 r5 r6 r7 */
Next battleObject_dispatchCurAction_80A7C84(void) {
    u32 return_address = LR;
    R2 = dispatch_cur_action(G(OverworldMapObject, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── spawnBeastSpEncounterObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_spawnBeastSpEncounterObject(u32 flags2, u32 category, u32 index,
                                                                ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_spawnBeastSpEncounterObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_spawnBeastSpEncounterObject(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_spawnBeastSpEncounterObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct {
    u32 r1, r2;
} call_sprite_setPriority_8002E14_result_spawnBeastSpEncounterObject;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_spawnBeastSpEncounterObject
call_sprite_setPriority_8002E14_spawnBeastSpEncounterObject(u32 r0, ObjectHeader *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, r5);
    return (call_sprite_setPriority_8002E14_result_spawnBeastSpEncounterObject){result.attributes, result.priorityMask};
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_spawnBeastSpEncounterObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
/* generated wrapper: SpawnOverworldMapObject calls its typed function spawn_overworld_map_object directly (C values, no guest registers) */
static inline void call_SpawnOverworldMapObject(u32 index, u32 x, u32 y, u32 z, u32 objectId) {
    spawn_overworld_map_object(index, x, y, z, objectId, false);
}

typedef struct {
    u32 r2;
} call_owMapObject_updateBeastSpEncounter_80A7CEA_result;
SpriteUpdateResult update_beast_sp_encounter(OverworldMapObject *object);
/* generated wrapper: owMapObject_updateBeastSpEncounter_80A7CEA calls its typed function update_beast_sp_encounter directly (C values, no guest registers) */
static inline call_owMapObject_updateBeastSpEncounter_80A7CEA_result call_owMapObject_updateBeastSpEncounter_80A7CEA(
    ObjectHeader *r5) {
    SpriteUpdateResult result = update_beast_sp_encounter(((OverworldMapObject *)r5));
    return (call_owMapObject_updateBeastSpEncounter_80A7CEA_result){result.palette_record};
}

/* spawnBeastSpEncounterObject: 080A7CA4-080A7CEA
 * Sets up the Beast SP encounter map object at obj: tags it, loads and configures
 * its sprite, places it on the overworld, then runs its encounter update.
 * Returns the r2 value from that update. */
u32 spawn_beast_sp_encounter_object(ObjectHeader *obj) {
    ST8((u32)(uintptr_t)obj, 3); /* object type 3 */

    call_sprite_load_spawnBeastSpEncounterObject(0x80, 0x1C, 0x4B, obj); /* load sprite graphics */
    call_sprite_setAnimation_spawnBeastSpEncounterObject(0, obj);
    call_sprite_loadAnimationData_spawnBeastSpEncounterObject(obj);
    call_sprite_noShadow_spawnBeastSpEncounterObject(obj);
    call_sprite_setPriority_8002E14_spawnBeastSpEncounterObject(2, obj);
    call_sprite_setPalette_spawnBeastSpEncounterObject(1, obj);

    /* Place the object at the position stored in its record (+0xC, +0x10, +0x14). */
    call_SpawnOverworldMapObject(0, LD32((u32)(uintptr_t)obj + 0xC), LD32((u32)(uintptr_t)obj + 0x10),
                                 LD32((u32)(uintptr_t)obj + 0x14), 0x7A);
    /* register form: the placement call's 5th argument (0x7A) stays in r4 after the
     * wrapper returns; the original pops the saved value back, so restore it here. */

    ST8((u32)(uintptr_t)obj + 8, 4); /* encounter state 4 */
    return call_owMapObject_updateBeastSpEncounter_80A7CEA(obj).r2;
}

/* spawnBeastSpEncounterObject(r5 = object, r4 = preserved) -> r2 */
Next spawnBeastSpEncounterObject(void) {
    R2 = spawn_beast_sp_encounter_object(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_updateBeastSpEncounter_80A7CEA ── */
OverworldMapObject *check_bounds_and_start_beast_sp_encounter(OverworldMapObject *mapObject);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Beast SP encounter tick for an overworld map object.
 * First checks the trigger box and starts the encounter if the conditions hold,
 * then runs the standard sprite update on the object that check hands back. */
SpriteUpdateResult update_beast_sp_encounter(OverworldMapObject *object) {
    OverworldMapObject *checked_object = check_bounds_and_start_beast_sp_encounter(object);
    return sprite_update_frame((ObjectHeader *)checked_object);
}

/* owMapObject_updateBeastSpEncounter_80A7CEA: object in; the palette record address of the sprite update comes out */
Next owMapObject_updateBeastSpEncounter_80A7CEA(void) {
    R2 = update_beast_sp_encounter(G(OverworldMapObject, R5)).palette_record;
    RETURN_TO_CALLER();
}

/* ── ow_releaseMapObjectCallback ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release an overworld map object and pass on what the release reports. */
UnscalableResult release_map_object_ow_releaseMapObjectCallback(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

/* ow_releaseMapObjectCallback(r5 = map object). */
Next ow_releaseMapObjectCallback(void) {
    UnscalableResult res = release_map_object_ow_releaseMapObjectCallback(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE ── */
enum {
    CHATBOX_ENCOUNTER_BLOCK_MASK = 0x80,
    /* the two bytes of event flag 0x1731 */
    BEAST_SP_ENCOUNTER_EVENT_HIGH = 0x17,
    BEAST_SP_ENCOUNTER_EVENT_LOW = 0x31
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(
    u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(
    void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(u32 high,
                                                                                                          u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

u32 get_shifted_enemy_table_byte(void);
/* generated wrapper: battle_getShiftedEnemyTableByte_81420B0 calls its typed function get_shifted_enemy_table_byte directly (C values, no guest registers) */
static inline u32 call_battle_getShiftedEnemyTableByte_81420B0_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(
    void) {
    return get_shifted_enemy_table_byte();
}

OverworldMapObject *check_bounds_and_start_beast_sp_encounter(OverworldMapObject *mapObject) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;

    /* Check the inclusive encounter area centered on the map object. */
    u32 halfWidth = dword_80A7D78;
    u32 halfHeight = dword_80A7D7C;
    u32 playerX = player->X + halfWidth;
    u32 playerY = player->Y + halfHeight;
    u32 objectX = mapObject->X;
    u32 objectY = mapObject->Y;

    if ((s32)playerX < (s32)objectX || (s32)playerY < (s32)objectY) {
        return mapObject;
    }

    u32 width = dword_80A7D80;
    u32 height = dword_80A7D84;
    if ((s32)(playerX - objectX) > (s32)width || (s32)(playerY - objectY) > (s32)height) {
        return mapObject;
    }

    /* Wait until the player is free to start the encounter. */
    if (!call_chatbox_mask_eFlags2009F38_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(
            CHATBOX_ENCOUNTER_BLOCK_MASK) ||
        !call_IsCutsceneScriptNonNull_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE() ||
        !call_owPlayer_isBusyOrCutsceneActive_809E462_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE() ||
        call_IsScreenFadeActive()) {
        return mapObject;
    }

    call_SetEventFlagFromImmediate_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(
        BEAST_SP_ENCOUNTER_EVENT_HIGH, BEAST_SP_ENCOUNTER_EVENT_LOW);

    /* Select the encounter cutscene based on the player's elevation. */
    u32 playerZ = player->Z;
    if (mapObject->Z == playerZ) {
        call_StartCutscene_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(A_owBeastSpEncounterCutscene_8089E44,
                                                                                   (uintptr_t)mapObject);
    } else if (call_battle_getShiftedEnemyTableByte_81420B0_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE() ==
               playerZ) {
        call_StartCutscene_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(
            A_owBeastSpEncounterCutsceneTwo_8089FD8, (uintptr_t)mapObject);
    }

    return mapObject;
}

Next owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(void) {
    R5 = (u32)(uintptr_t)check_bounds_and_start_beast_sp_encounter(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runAIDispatchWithCurState_80A7D90 ── */
u8 *battleObject_slotAddress(u32 index);
void init_beast_sp(OverworldMapObject *object, Rec_apply_form_palette_work *battler);
void update_beast_sp_battler(OverworldMapObject *battler, Rec_apply_form_palette_work *state);
UnscalableResult free_overworld_map_object(ObjectHeader *object);

/* States of the Beast SP battler object; each is a byte offset into the handler table. */
enum { BEAST_SP_STATE_INIT = 0, BEAST_SP_STATE_UPDATE = 4, BEAST_SP_STATE_FREE = 8 };

/* Look up the battler slot this object refers to, then run the handler for the object's current state. */
static void battleObject_runAIDispatch(OverworldMapObject *object) {
    Rec_apply_form_palette_work *battler = (Rec_apply_form_palette_work *)battleObject_slotAddress(object->Param1);

    switch (object->CurState) {
    case BEAST_SP_STATE_INIT:
        init_beast_sp(object, battler);
        break;
    case BEAST_SP_STATE_UPDATE:
        update_beast_sp_battler(object, battler);
        break;
    case BEAST_SP_STATE_FREE:
        free_overworld_map_object((ObjectHeader *)object);
        break;
    default: /* past the end of the handler table: does not occur */
        break;
    }
}

/* Preserve the caller's saved registers across the AI handler. */
Next battleObject_runAIDispatchWithCurState_80A7D90(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    battleObject_runAIDispatch(G(OverworldMapObject, R5));
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSP_init_80A7DB8 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
OverworldMapObject *apply_form_palette(OverworldMapObject *sprite, Rec_apply_form_palette_work *work);
CursorCameraPos soul_weapon_cursor_camera_pos(u32 packed_tiles);
s32 check_z_coord_modifiers(SourceCoords *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void update_beast_sp_battler(OverworldMapObject *battler, Rec_apply_form_palette_work *state);

enum {
    BEAST_SP_SPRITE_LOAD_FLAGS_battleObject_beastSP_init_80A7DB8 = 0x80,
    BEAST_SP_SPRITE_CATEGORY_battleObject_beastSP_init_80A7DB8 = 0x1C,
    BEAST_SP_SPRITE_INDEX_battleObject_beastSP_init_80A7DB8 = 0x4E,
    BEAST_SP_SPAWN_HEIGHT = 250,
};

void init_beast_sp(OverworldMapObject *object, Rec_apply_form_palette_work *battler) {
    /* Load the beast sprite with the battler's animation and form palette. */
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(BEAST_SP_SPRITE_LOAD_FLAGS_battleObject_beastSP_init_80A7DB8,
                                   BEAST_SP_SPRITE_CATEGORY_battleObject_beastSP_init_80A7DB8,
                                   BEAST_SP_SPRITE_INDEX_battleObject_beastSP_init_80A7DB8, (ObjectHeader *)object);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, battler->unk_03);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    apply_form_palette(object, battler);

    /* Place the sprite at the cursor and adjust its height and draw priority. */
    CursorCameraPos cursor = soul_weapon_cursor_camera_pos(battler->unk_04);
    object->X = cursor.x;
    object->Y = cursor.y;
    object->Z = BEAST_SP_SPAWN_HEIGHT << 16;

    u32 height = check_z_coord_modifiers((SourceCoords *)&object->Coords);
    object->Z = height << 16;

    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&object->Coords);
    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)object);

    /* Enter the active state and run the first update immediately. */
    object->CurState = CUR_STATE_UPDATE;
    update_beast_sp_battler(object, battler);
}

Next battleObject_beastSP_init_80A7DB8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_beast_sp(G(OverworldMapObject, R5), G(Rec_apply_form_palette_work, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_freeOverworldMapObject_80A7E0C ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free an overworld map object, handing back what the release leaves behind. */
UnscalableResult free_overworld_map_object(ObjectHeader *object) {
    return free_overworld_map_object_FreeOverworldMapObject(object);
}

Next battleObject_freeOverworldMapObject_80A7E0C(void) {
    UnscalableResult res = free_overworld_map_object(G(ObjectHeader, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSP_battlerUpdate_80A7E14 ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void battleObject_clearActionPhaseUnk09(OverworldMapObject *objAddr);
void ai_dispatch_by_kind(OverworldMapObject *object, AIState *state);
void update_beast_out_stage(OverworldMapObject *object, ObjectHeader *anim_owner,
                            Rec_finish_object_event_and_free_slot *slot);
void dispatch_beast_sp_sub_state(OverworldMapObject *obj, Rec_beginBeastSpTargetAnim_src *target_src,
                                 Rec_count_animation_repeats_state *repeat_state);
void return_preserving_registers(void);
u32 restart_animation(ObjectHeader *sprite, Rec_restart_animation_anim *anim);

/* Byte offsets of the Beast-SP battler's phase handlers. */
enum {
    PHASE_CLEAR_ACTION = 0x0,
    PHASE_AI_ACTION = 0x4,
    PHASE_BEAST_OUT_STAGE = 0x8,
    PHASE_BEAST_SP_SUB_STATE = 0xC,
    PHASE_IDLE = 0x10,
    PHASE_RESTART_ANIMATION = 0x14
};

/* Run the handler of the Beast-SP battler's current phase, then advance its sprite. */
void update_beast_sp_battler(OverworldMapObject *battler, Rec_apply_form_palette_work *state) {
    switch (state->unk_06) {
    case PHASE_CLEAR_ACTION:
        battleObject_clearActionPhaseUnk09(battler);
        break;
    case PHASE_AI_ACTION:
        ai_dispatch_by_kind(battler, (AIState *)state);
        break;
    case PHASE_BEAST_OUT_STAGE:
        update_beast_out_stage(battler, (ObjectHeader *)state, (Rec_finish_object_event_and_free_slot *)state);
        break;
    case PHASE_BEAST_SP_SUB_STATE:
        dispatch_beast_sp_sub_state(battler, (Rec_beginBeastSpTargetAnim_src *)state,
                                    (Rec_count_animation_repeats_state *)state);
        break;
    case PHASE_IDLE:
        return_preserving_registers();
        break;
    case PHASE_RESTART_ANIMATION:
        restart_animation((ObjectHeader *)battler, (Rec_restart_animation_anim *)state);
        break;
    default:
        /* the game only stores the phases listed above */
        break;
    }
    sprite_update_frame((ObjectHeader *)battler);
}

Next battleObject_beastSP_battlerUpdate_80A7E14(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_beast_sp_battler(G(OverworldMapObject, R5), G(Rec_apply_form_palette_work, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearActionPhaseUnk09_80A7E44 ── */

/* Clears the unk09 byte of the battle object at objAddr. */
void battleObject_clearActionPhaseUnk09(OverworldMapObject *objAddr) {
    objAddr->CurAction = 0;
}

/* battleObject_clearActionPhaseUnk09_80A7E44(r5 = battle object) -> r5 unchanged */
Next battleObject_clearActionPhaseUnk09_80A7E44(void) {
    battleObject_clearActionPhaseUnk09(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchAIActionByAction_80A7E4C ── */
void ow_animWaitStep_run(OverworldMapObject *sprite, Rec_apply_form_palette_work *state);
void wait_then_set_anim(OverworldMapObject *obj, Rec_wait_then_set_anim_anim_source *anim_source);
void update_entry_state(BattleObject *owner, AIState *entry);

/* Selectors of off_80A7E60 (a byte offset; the ROM words, in order: 0x080a7e6d, 0x080a7ea5, 0x080a7ebf). */
enum {
    RUN_OW_ANIM_WAIT_STEP = 0,
    RUN_OBJECT_WAIT_THEN_SET_ANIM = 4,
    RUN_BATTLE_AI_ENTRY_UPDATE_STATE_FROM_LEVEL = 8,
};

/* Run the handler of the current object action. The selector is a byte offset into the handler table. */
void ai_dispatch_by_kind(OverworldMapObject *object, AIState *state) {
    switch (object->CurAction) {
    case RUN_OW_ANIM_WAIT_STEP:
        ow_animWaitStep_run(object, (Rec_apply_form_palette_work *)state);
        break;
    case RUN_OBJECT_WAIT_THEN_SET_ANIM:
        wait_then_set_anim(object, (Rec_wait_then_set_anim_anim_source *)state);
        break;
    case RUN_BATTLE_AI_ENTRY_UPDATE_STATE_FROM_LEVEL:
        update_entry_state((BattleObject *)object, state);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_dispatchAIActionByAction_80A7E4C(r5 = the object) */
Next battle_dispatchAIActionByAction_80A7E4C(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ai_dispatch_by_kind(G(OverworldMapObject, R5), G(AIState, R7));
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_animWaitStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 get_ow_player_facing_direction(void);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction();
}

u32 ow_anim_variant_to_anim_id(u32 variant);

OverworldMapObject *apply_form_palette(OverworldMapObject *sprite, Rec_apply_form_palette_work *work);

enum {
    WAIT_ANIM_OFFSET = 4,  /* added to the stored facing to get its wait animation */
    WAIT_TIMER_FRAMES = 30 /* about half a second */
};

/* ow_animWaitStep: 080A7E6C-080A7EA4 THUMB, bn6f asm29.s:5932
 *
 * Plays the wait animation for the current facing, counts the wait
 * counter down by one step (or clears it when the facing matches),
 * and re-applies the form palette while frames remain.
 */
void ow_animWaitStep_run(OverworldMapObject *sprite, Rec_apply_form_palette_work *state) {
    /* Start the wait animation for the stored facing. */
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, state->unk_03 + WAIT_ANIM_OFFSET);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);

    /* Hold the sprite's wait timer. */
    sprite->Timer = WAIT_TIMER_FRAMES;

    /* Look up the animation for the player's facing. */
    u32 facing_anim = ow_anim_variant_to_anim_id(call_GetOWPlayerFacingDirection());

    /* If it matches the stored facing, use the whole counter as the
     * step, so the counter drops to zero. */
    s32 step = 1;
    if (facing_anim == state->unk_03) {
        step = state->unk_02;
    }

    /* Count the wait counter down; only the low byte is stored. */
    s32 wait_left = state->unk_02 - step;
    state->unk_02 = wait_left;

    /* While frames remain, re-apply the form palette. */
    if (wait_left > 0) {
        sprite = apply_form_palette(sprite, state);
    }

    sprite->CurAction = CUR_ACTION_WAIT_ANIM;
}

/* ow_animWaitStep (080A7E6C): no register outputs, no flags.
 * The caller's r6 is preserved across the call. */
Next ow_animWaitStep(void) {
    u32 caller_r6 = R6;
    ow_animWaitStep_run(G(OverworldMapObject, R5), G(Rec_apply_form_palette_work, R7));
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── object_waitThenSetAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_waitThenSetAnim(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_loadAnimationData_object_waitThenSetAnim(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return object;
}

enum {
    ACTION_AFTER_ANIM_SWITCH = 8 /* action the object takes once the new animation is loaded */
};

/* Count the wait timer down one frame. While it stays positive, do nothing.
 * When it runs out, start the animation named in anim_source and set the
 * object's action. */
void wait_then_set_anim(OverworldMapObject *obj, Rec_wait_then_set_anim_anim_source *anim_source) {
    u32 old_timer = obj->Timer;
    obj->Timer = old_timer - 1u;

    /* Still waiting while the decremented timer is above zero, compared as
     * signed without wraparound: the old value was greater than 1. */
    if ((s32)old_timer > 1) {
        return;
    }

    u8 anim_id = anim_source->unk_03;
    call_sprite_setAnimation_object_waitThenSetAnim(anim_id, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_object_waitThenSetAnim((ObjectHeader *)obj);
    obj->CurAction = ACTION_AFTER_ANIM_SWITCH;
}

/* object_waitThenSetAnim: inputs r5 (object), r7 (animation source); no outputs. */
Next object_waitThenSetAnim(void) {
    wait_then_set_anim(G(OverworldMapObject, R5), G(Rec_wait_then_set_anim_anim_source, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiEntry_updateStateFromLevel_80A7EBE ── */
enum { STATE_LEVEL_POSITIVE = 0, STATE_LEVEL_ZERO = 8 };

/* Select the next controller state from the level byte, then reset the
 * owner's current action so the new state starts at its first action. */
void update_entry_state(BattleObject *owner, AIState *entry) {
    u8 level = entry->SubState;

    if (level != 0) {
        entry->StepCounter = STATE_LEVEL_POSITIVE;
    } else {
        entry->StepCounter = STATE_LEVEL_ZERO;
    }
    owner->CurAction = 0;
}

Next battle_aiEntry_updateStateFromLevel_80A7EBE(void) {
    update_entry_state(G(BattleObject, R5), G(AIState, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_aiBeastOutStage_80A7EDA ── */
/* the handlers of off_80A7EEC (typed functions, called directly) */
void object_play_anim_and_state(BattleObject *object, ObjectHeader *anim_owner);
void mark_sprite_palette_flag(OverworldMapObject *sprite);
void finish_object_event_and_free(OverworldMapObject *object, Rec_finish_object_event_and_free_slot *slot);
/* Selectors of off_80A7EEC (a byte offset; the ROM words, in order: 0x080a7ef9, 0x080a7f15, 0x080a7f27). */
enum {
    RUN_OBJECT_PLAY_ANIM_AND_STATE = 0,
    RUN_SPRITE_SET_PALETTE8_IF_FRAME_FLAG_SET_80A7F14 = 4,
    RUN_OW_OBJECT_FINISH_EVENT_AND_FREE = 8,
};

void update_beast_out_stage(OverworldMapObject *object, ObjectHeader *anim_owner,
                            Rec_finish_object_event_and_free_slot *slot) {
    /* The stage is a byte offset into the animation handler table. */
    u32 stage = object->CurAction;
    switch (stage) {
    case RUN_OBJECT_PLAY_ANIM_AND_STATE:
        object_play_anim_and_state((BattleObject *)object, anim_owner);
        break;
    case RUN_SPRITE_SET_PALETTE8_IF_FRAME_FLAG_SET_80A7F14:
        mark_sprite_palette_flag(object);
        break;
    case RUN_OW_OBJECT_FINISH_EVENT_AND_FREE:
        finish_object_event_and_free(object, slot);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x78f8b5f0) */
        break;
    }
}

Next battleObject_aiBeastOutStage_80A7EDA(void) {
    update_beast_out_stage(G(OverworldMapObject, R5), G(ObjectHeader, R7),
                           G(Rec_finish_object_event_and_free_slot, R7));
    RETURN_TO_CALLER();
}

/* ── object_playAnimAndState ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SFX_OBJECT_ANIM = 0x17D,     /* sound effect played when an object starts this animation */
    OBJECT_ANIM_ID_BASE = 0xC,   /* animation id = owner's list index + this base */
    OBJECT_ACTION_ANIM_START = 4 /* action: object animation start */
};

/* Start the object's animation, load its frames, play its sound effect, and set its action
 * to the animation start. The animation id is the owner's list index plus OBJECT_ANIM_ID_BASE. */
void object_play_anim_and_state(BattleObject *object, ObjectHeader *anim_owner) {
    u32 anim_index = anim_owner->ListIndex + OBJECT_ANIM_ID_BASE;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, anim_index);
    AnimLoadResult loaded = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);

    /* the sound parameter is the palette table pointer that the animation load leaves behind */
    play_sound_effect(SFX_OBJECT_ANIM, loaded.sum);

    object->CurAction = OBJECT_ACTION_ANIM_START;
}

/* object_playAnimAndState: r5 = object, r7 = animation owner; r10 is left unchanged */
Next object_playAnimAndState(void) {
    object_play_anim_and_state(G(BattleObject, R5), G(ObjectHeader, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_setPalette8IfFrameFlagSet_80A7F14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_sub_80A7F14(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

enum {
    FRAME_FLAG_USE_PALETTE_8 = 0x80,
    /* CurAction holds a palette value here, not a delay or movement flag. */
    SPRITE_PALETTE_8 = 8
};

/* Apply palette 8 when requested by the current animation frame. */
void mark_sprite_palette_flag(OverworldMapObject *sprite) {
    u32 frame_flags = call_sprite_getFrameParameters_sub_80A7F14((ObjectHeader *)sprite);

    if (frame_flags & FRAME_FLAG_USE_PALETTE_8) {
        sprite->CurAction = SPRITE_PALETTE_8;
    }
}

/* sprite_setPalette8IfFrameFlagSet_80A7F14(r5 = sprite object) -> nothing */
Next sprite_setPalette8IfFrameFlagSet_80A7F14(void) {
    mark_sprite_palette_flag(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_objectFinishEventAndFree ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 soulWeapons_formDataOffset(u32 base);
/* generated wrapper: soulWeapons_getFormDataOffset calls its typed function soulWeapons_formDataOffset directly (C values, no guest registers) */
static inline u32 call_soulWeapons_getFormDataOffset(u32 base) {
    return soulWeapons_formDataOffset(base);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_ow_objectFinishEventAndFree(u32 flag) {
    story_flag_set(flag);
}

void decrement_scenario_effect_counter(void);

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_FreeOverworldMapObject_result_ow_objectFinishEventAndFree;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_ow_objectFinishEventAndFree
call_FreeOverworldMapObject_ow_objectFinishEventAndFree(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_ow_objectFinishEventAndFree){
        result.value,
        result.mask_or_addr,
        result.flag_word,
        result.offset_or_mask,
        ((u32)result.flags_a + (u32)result.flags_b == 0),
        ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0),
        ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a),
        (((~((u32)result.flags_a ^ (u32)result.flags_b) &
           ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >>
          31) != 0)};
}

/* Event flag base for per-object "finished" flags: flag = base + object type. */
#define OBJECT_EVENT_FLAG_BASE 0x1650

/* Clears the slot's state, sets the event flags for this object's type, counts
 * down the scenario effect counter, and frees the overworld map object. */
void finish_object_event_and_free(OverworldMapObject *object, Rec_finish_object_event_and_free_slot *slot) {
    slot->unk_04 = 0;
    slot->unk_06 = 0;

    u32 form_flag = call_soulWeapons_getFormDataOffset(object->Param1);
    call_SetEventFlag_ow_objectFinishEventAndFree(form_flag);

    decrement_scenario_effect_counter();
    call_SetEventFlag_ow_objectFinishEventAndFree(OBJECT_EVENT_FLAG_BASE + object->Param1);
    call_FreeOverworldMapObject_ow_objectFinishEventAndFree(object);
}

/* ow_objectFinishEventAndFree(r5 = object, r7 = slot) */
Next ow_objectFinishEventAndFree(void) {
    finish_object_event_and_free(G(OverworldMapObject, R5), G(Rec_finish_object_event_and_free_slot, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpDispatchSubState_80A7F58 ── */
void beginBeastSpTargetAnim(OverworldMapObject *obj_addr, Rec_beginBeastSpTargetAnim_src *src);
CountdownResult_battleObject_beastSpCountdownThenAdvance_80A7FAC countdown_then_advance(OverworldMapObject *obj_addr);
RepeatResult count_animation_repeats(OverworldMapObject *object_addr, Rec_count_animation_repeats_state *state);

/* Beast-SP sub-states, as byte offsets into the original's handler table. */
enum { STEP_BEGIN_TARGET_ANIM = 0, STEP_COUNTDOWN_THEN_ADVANCE = 4, STEP_COUNT_ANIMATION_REPEATS = 8 };

/* Runs the Beast-SP handler for the object's current sub-state. */
void dispatch_beast_sp_sub_state(OverworldMapObject *obj, Rec_beginBeastSpTargetAnim_src *target_src,
                                 Rec_count_animation_repeats_state *repeat_state) {
    switch (obj->CurAction) {
    case STEP_BEGIN_TARGET_ANIM:
        beginBeastSpTargetAnim(obj, target_src);
        break;
    case STEP_COUNTDOWN_THEN_ADVANCE:
        countdown_then_advance(obj);
        break;
    case STEP_COUNT_ANIMATION_REPEATS:
        count_animation_repeats(obj, repeat_state);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* battleObject_beastSpDispatchSubState_80A7F58(r5 = Beast-SP object, r7 = data its handlers use) */
Next battleObject_beastSpDispatchSubState_80A7F58(void) {
    dispatch_beast_sp_sub_state(G(OverworldMapObject, R5), G(Rec_beginBeastSpTargetAnim_src, R7),
                                G(Rec_count_animation_repeats_state, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpBeginTargetAnim_80A7F78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void append_scenario_effect_entry(u32 index);
/* generated wrapper: scenarioEffect_appendByteTableValue_8142204 calls its typed function append_scenario_effect_entry directly (C values, no guest registers) */
static inline void call_sub_8142204(u32 index) {
    append_scenario_effect_entry(index);
}

u32 get_player_coords_and_process(void);
/* generated wrapper: ow_getPlayerTileMapIndex_8142990 calls its typed function get_player_coords_and_process directly (C values, no guest registers) */
static inline u32 call_ow_getPlayerTileMapIndex_8142990(void) {
    return get_player_coords_and_process();
}

u32 cursor_map_tile_index(u32 cursorXFixed, u32 cursorYFixed);
/* generated wrapper: ow_getCursorMapTileIndex calls its typed function cursor_map_tile_index directly (C values, no guest registers) */
static inline u32 call_ow_getCursorMapTileIndex(u32 cursorXFixed, u32 cursorYFixed) {
    return cursor_map_tile_index(cursorXFixed, cursorYFixed);
}

u32 soul_weapon_cursor_dir8(u32 cursor_entry, u32 target_entry);
/* generated wrapper: getSoulWeaponCursorDir8 calls its typed function soul_weapon_cursor_dir8 directly (C values, no guest registers) */
static inline u32 call_getSoulWeaponCursorDir8(u32 cursor_entry, u32 target_entry) {
    return soul_weapon_cursor_dir8(cursor_entry, target_entry);
}

u32 ow_anim_variant_to_anim_id(u32 variant);
/* generated wrapper: ow_animVariantToAnimId calls its typed function ow_anim_variant_to_anim_id directly (C values, no guest registers) */
static inline u32 call_ow_animVariantToAnimId_battleObject_beastSpBeginTargetAnim_80A7F78(u32 variant) {
    return ow_anim_variant_to_anim_id(variant);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastSpBeginTargetAnim_80A7F78(u32 animationIndex,
                                                                                        ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_beastSpBeginTargetAnim_80A7F78(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

/* Begin the Beast-SP target animation: face the object according to the direction of its cursor
 * relative to the player's tile, then start a half-second wait. */
void beginBeastSpTargetAnim(OverworldMapObject *obj, Rec_beginBeastSpTargetAnim_src *src) {
    /* Append the source object's table value to the scenario effect list. */
    call_sub_8142204(src->unk_02);

    /* Locate the player and the object's cursor on the overworld map tile grid. */
    u32 playerTile = call_ow_getPlayerTileMapIndex_8142990();
    u32 cursorTile = call_ow_getCursorMapTileIndex(obj->X, obj->Y);

    /* Direction from the cursor toward the player, then the matching animation. */
    u32 dir = call_getSoulWeaponCursorDir8(cursorTile, playerTile);
    u32 animId = call_ow_animVariantToAnimId_battleObject_beastSpBeginTargetAnim_80A7F78(dir);

    /* Store the animation id, play it, and load its frame data. */
    obj->Param4 = animId;
    call_sprite_setAnimation_battleObject_beastSpBeginTargetAnim_80A7F78(animId, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battleObject_beastSpBeginTargetAnim_80A7F78((ObjectHeader *)obj);

    /* Wait while the animation plays before the object advances. */
    obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
}

/* battleObject_beastSpBeginTargetAnim_80A7F78: r5 = battle object, r7 = source object. */
Next battleObject_beastSpBeginTargetAnim_80A7F78(void) {
    beginBeastSpTargetAnim(G(OverworldMapObject, R5), G(Rec_beginBeastSpTargetAnim_src, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpCountdownThenAdvance_80A7FAC ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* battleObject_beastSpCountdownThenAdvance_80A7FAC: 080A7FAC-080A7FD4 THUMB.
 * Counts down the object's timer. While the count stays positive, do nothing.
 * When it runs out, play the beast's special-attack animation and sound,
 * reset the timer and advance the object's action. */

enum {
    BEAST_SPECIAL_ANIM_OFFSET = 8, /* added to the base animation index */
    BEAST_COUNTDOWN_RESET = 4,     /* frames until the next step */
    BEAST_NEXT_ACTION = 8,
    SFX_BEAST_SPECIAL = 0x12A
};

/* Operand pairs whose comparison yields a given carry/overflow combination. */
#define CMP_LHS_CARRY_AND_OVERFLOW 0x80000000u /* compared with 1 */
#define CMP_LHS_CARRY_ONLY         8u          /* compared with 0 */
#define CMP_RHS_NEITHER            0x80000001u /* compared against 0 */

static void pick_flag_pair(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry) {
        if (overflow) {
            *lhs = CMP_LHS_CARRY_AND_OVERFLOW;
            *rhs = 1;
        } else {
            *lhs = CMP_LHS_CARRY_ONLY;
            *rhs = 0;
        }
    } else {
        *lhs = 0;
        *rhs = CMP_RHS_NEITHER;
    }
}

CountdownResult_battleObject_beastSpCountdownThenAdvance_80A7FAC countdown_then_advance(OverworldMapObject *obj_addr) {
    CountdownResult_battleObject_beastSpCountdownThenAdvance_80A7FAC res;
    u32 before = obj_addr->Timer;
    obj_addr->Timer = before - 1;

    /* Signed test of the count before the decrement, so the most negative value counts as expired. */
    if ((s32)before > 1) {
        res.flagLhs = before;
        res.flagRhs = 1;
        return res;
    }

    /* Countdown finished: play the special animation and sound, then advance. */
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj_addr, obj_addr->Param4 + BEAST_SPECIAL_ANIM_OFFSET);
    u32 sound_param = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj_addr).sum;
    SoundQueueFlags sound = play_sound_effect(SFX_BEAST_SPECIAL, sound_param);

    obj_addr->Timer = BEAST_COUNTDOWN_RESET;
    obj_addr->CurAction = BEAST_NEXT_ACTION;

    /* Carry and overflow of the addition that queuing the sound ends with. */
    u32 sum = sound.lhs + sound.rhs;
    bool carry = sum < sound.lhs;
    bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
    pick_flag_pair(carry, overflow, &res.flagLhs, &res.flagRhs);
    return res;
}

/* Adapter. The object pointer must be the entry value on exit. */
Next battleObject_beastSpCountdownThenAdvance_80A7FAC(void) {
    OverworldMapObject *obj = G(OverworldMapObject, R5);
    CountdownResult_battleObject_beastSpCountdownThenAdvance_80A7FAC res = countdown_then_advance(obj);
    R5 = (u32)(uintptr_t)obj;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpCountdownSfxThenSetAnim_80A7FD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 attr_flags;
    u32 anim_index;
    bool c;
    bool v;
} call_sprite_getFrameParameters_result_sub_80A7FD4;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_sub_80A7FD4 call_sprite_getFrameParameters_sub_80A7FD4(
    ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result_sub_80A7FD4){result.attr_flags, result.anim_index, true, false};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80A7FD4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A7FD4(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
typedef struct {
    u32 palette_row;
    bool c;
    bool v;
} call_sprite_loadAnimationData_result_sub_80A7FD4;
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline call_sprite_loadAnimationData_result_sub_80A7FD4 call_sprite_loadAnimationData_sub_80A7FD4(
    ObjectHeader *object) {
    AnimLoadResult result = load_sprite_animation_data_sprite_loadAnimationData(object);
    return (call_sprite_loadAnimationData_result_sub_80A7FD4){
        result.palette_row, (u32)result.flag_a + (u32)result.flag_b < (u32)result.flag_a,
        ((~((u32)result.flag_a ^ (u32)result.flag_b) &
          ((u32)result.flag_a ^ ((u32)result.flag_a + (u32)result.flag_b))) >>
         31) != 0};
}

#define FRAME_END_FLAG  0x80          /* bit in the frame parameters: animation frame is the last one */
#define SFX_REPEAT      (0x2B + 0xFF) /* sound played each time the animation ends */
#define STATE_STEP_DONE 0x10          /* next step of the caller's state */

/* addends used to reproduce the flags of an addition */
#define SIGN_BIT_ONLY 0x80000000u /* most negative word: added to itself gives zero with overflow */
#define ALL_BITS_SET  0xFFFFFFFFu /* minus one as a word */

/* Operands whose addition gives Z set, N clear and the given carry/overflow.
 * (Z with V but no carry cannot come from an addition; the callees' address
 * arithmetic does not overflow.) */
static RepeatResult zero_result(u32 value, u32 detail, bool carry, bool overflow) {
    RepeatResult result = {value, detail, 0, 0};
    if (carry) {
        result.flag_a = overflow ? SIGN_BIT_ONLY : 1;
        result.flag_b = overflow ? SIGN_BIT_ONLY : ALL_BITS_SET;
    }
    return result;
}

/* Each time the object's animation ends, play a sound and use up one repeat.
 * Once the repeats run out, restart the animation and advance the state. */
RepeatResult count_animation_repeats(OverworldMapObject *object_addr, Rec_count_animation_repeats_state *state) {
    OverworldMapObject *object = object_addr;
    call_sprite_getFrameParameters_result_sub_80A7FD4 frame =
        call_sprite_getFrameParameters_sub_80A7FD4((ObjectHeader *)object_addr);
    if ((frame.attr_flags & FRAME_END_FLAG) == 0) {
        return zero_result(frame.attr_flags, FRAME_END_FLAG, frame.c, frame.v);
    }

    call_PlaySoundEffect_sub_80A7FD4(SFX_REPEAT, frame.anim_index);

    u32 repeats = object->Timer;
    object->Timer = repeats - 1;
    if ((s32)repeats >= 1) {
        /* Adding -1 sets the same flags as subtracting 1. */
        RepeatResult waiting = {repeats - 1, FRAME_END_FLAG, repeats, ALL_BITS_SET};
        return waiting;
    }

    call_sprite_setAnimation_sub_80A7FD4(object->Param4, ((ObjectHeader *)object_addr));
    call_sprite_loadAnimationData_result_sub_80A7FD4 loaded =
        call_sprite_loadAnimationData_sub_80A7FD4((ObjectHeader *)object_addr);
    state->unk_06 = STATE_STEP_DONE;
    object->CurAction = 0;
    return zero_result(0, loaded.palette_row, loaded.c, loaded.v);
}

Next battleObject_beastSpCountdownSfxThenSetAnim_80A7FD4(void) {
    RepeatResult result = count_animation_repeats(G(OverworldMapObject, R5), G(Rec_count_animation_repeats_state, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_noop_80A8006 ── */
/* battleObject_noop_80A8006: a bare register save/restore that returns straight to the caller.
 * The original pushes r4-r7 and lr, then pops r4-r7 and pc. The saved values are
 * restored unchanged, so the net effect is a plain return: nothing is computed
 * and r4-r7 come back exactly as they went in. */
void return_preserving_registers(void) {
    /* Nothing to do: the callee-saved registers already hold their caller's values. */
}

/* battleObject_noop_80A8006(lr = return address) -> r4-r7 preserved, return to lr */
Next battleObject_noop_80A8006(void) {
    return_preserving_registers();
    RETURN_TO_CALLER();
}

/* ── sprite_restartAnimation ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_restartAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
typedef struct {
    u32 object;
    bool c;
    bool v;
} call_sprite_loadAnimationData_result_sprite_restartAnimation;
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline call_sprite_loadAnimationData_result_sprite_restartAnimation
call_sprite_loadAnimationData_sprite_restartAnimation(ObjectHeader *object) {
    AnimLoadResult result = load_sprite_animation_data_sprite_loadAnimationData(object);
    return (call_sprite_loadAnimationData_result_sprite_restartAnimation){
        (u32)(uintptr_t)object, (u32)result.flag_a + (u32)result.flag_b < (u32)result.flag_a,
        ((~((u32)result.flag_a ^ (u32)result.flag_b) &
          ((u32)result.flag_a ^ ((u32)result.flag_a + (u32)result.flag_b))) >>
         31) != 0};
}

/* sprite_restartAnimation: restart a sprite's animation. Starts the animation whose id is stored at
 * anim+3, reloads the sprite's animation data, then clears anim+6 and the object's current action
 * byte. Returns the object. */
u32 restart_animation(ObjectHeader *sprite, Rec_restart_animation_anim *anim) {
    call_sprite_setAnimation_sprite_restartAnimation(anim->unk_03, sprite);
    call_sprite_loadAnimationData_result_sprite_restartAnimation load =
        call_sprite_loadAnimationData_sprite_restartAnimation(sprite);

    anim->unk_06 = 0;
    ((OverworldMapObject *)sprite)->CurAction = 0;

    return load.object;
}

Next sprite_restartAnimation(void) {
    u32 res = restart_animation(G(ObjectHeader, R5), G(Rec_restart_animation_anim, R7));
    R5 = res;
    RETURN_TO_CALLER();
}

/* ── sprite_applyFormPalette_80A8020 ── */
u32 set_sprite_palette(u32 palette, ObjectHeader *header);

/* Apply the sprite palette that matches a work struct's current form.
 * The form index picks a palette number from a ROM byte table, and that palette is set on
 * the object's sprite.  Returns the object, unchanged. */
OverworldMapObject *apply_form_palette(OverworldMapObject *sprite, Rec_apply_form_palette_work *work) {
    u32 formIndex = work->unk_02;
    u32 palette = off_80A8034[formIndex];
    set_sprite_palette(palette, (ObjectHeader *)sprite);
    return sprite;
}

/* sprite_applyFormPalette_80A8020(r5 = sprite, r7 = work struct) -> r5 r7 unchanged */
Next sprite_applyFormPalette_80A8020(void) {
    R5 = (u32)(uintptr_t)apply_form_palette(G(OverworldMapObject, R5), G(Rec_apply_form_palette_work, R7));
    RETURN_TO_CALLER();
}

/* ── ow_animVariantToAnimId ── */
/* Map an overworld animation variant index to its animation ID
 * using the byte table at byte_80A8044. */
u32 ow_anim_variant_to_anim_id(u32 variant) {
    return byte_80A8044[variant];
}

/* ow_animVariantToAnimId(r0 = variant index) -> r0 = animation ID */
Next ow_animVariantToAnimId(void) {
    R0 = ow_anim_variant_to_anim_id(R0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchCustomJumptableByIndex_80A8208 ── */
/* Custom jumptable dispatch for a battle object (0x080A8208).
 *
 * The object's current state selects one of three handlers: set up the beast
 * sprite, update the sprite, or delete the object. Only the update handler
 * changes the caller's saved value and object value; they are passed back. */

u32 setup_beast_sprite(OverworldMapObject *object);
battleObject_update_result battleObject_updateSpriteAndMaybeReloadAnim(u32 caller_saved, BattleObject *obj);
UnscalableResult free_overworld_map_object_deleteOverworldMapObject(OverworldMapObject *object);

/* The state is a byte offset into the original's handler table. */
enum { STATE_SETUP = 0, STATE_UPDATE_battle_dispatchCustomJumptableByIndex_80A8208 = 4, STATE_DELETE = 8 };

typedef struct {
    u32 saved;
    u32 object_value;
} DispatchResult;

static DispatchResult dispatch_object_handler(u32 caller_saved, BattleObject *obj, u32 object_value) {
    DispatchResult result = {caller_saved, object_value};

    switch (obj->CurState) {
    case STATE_SETUP:
        setup_beast_sprite((OverworldMapObject *)obj);
        break;
    case STATE_UPDATE_battle_dispatchCustomJumptableByIndex_80A8208: {
        battleObject_update_result update = battleObject_updateSpriteAndMaybeReloadAnim(caller_saved, obj);
        result.saved = update.saved;
        result.object_value = update.sprite_data;
        break;
    }
    case STATE_DELETE:
        free_overworld_map_object_deleteOverworldMapObject((OverworldMapObject *)obj);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
    return result;
}

Next battle_dispatchCustomJumptableByIndex_80A8208(void) {
    R6 = A_unk_2000B40; /* work area, also left for the caller */
    DispatchResult result = dispatch_object_handler(R4, G(BattleObject, R5), R5);
    R4 = result.saved;
    R5 = result.object_value;
    RETURN_TO_CALLER();
}

/* ── battleObject_setupBeastSprite ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

u32 swap_map_event_flags(BattleObject *objPtr);

u32 check_set_priority_by_event_flag(BattleObject *battle_object);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

u32 map_area_data_entry(BattleObject *battle_object);
/* generated wrapper: getMapAreaDataTableEntry_80A82A4 calls its typed function map_area_data_entry directly (C values, no guest registers) */
static inline Rec_setup_beast_sprite_attr *call_sub_80A82A4(BattleObject *battle_object) {
    return G(Rec_setup_beast_sprite_attr, map_area_data_entry(battle_object));
}

battleObject_update_result battleObject_updateSpriteAndMaybeReloadAnim(u32 caller_saved, BattleObject *obj);

enum {
    BEAST_SPRITE_LOAD_FLAGS_battleObject_setupBeastSprite = 0x80, /* sprite_load: load flags */
    BEAST_SPRITE_CATEGORY_battleObject_setupBeastSprite = 0x1C,   /* sprite_load: sprite category */
    BEAST_SPRITE_INDEX_battleObject_setupBeastSprite = 0x56,      /* sprite_load: sprite within the category */
    BEAST_SPRITE_PRIORITY_battleObject_setupBeastSprite = 2       /* OAM priority of the sprite */
};

/*
 * Set up the sprite of a Beast map object: load its graphics, pick the
 * animation from the map's event flags, place it at the position listed for
 * the current map area and run the first sprite update.
 * Returns the first value the sprite update leaves for the caller.
 */
u32 setup_beast_sprite(OverworldMapObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    BattleObject *shared_object = (BattleObject *)object;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(BEAST_SPRITE_LOAD_FLAGS_battleObject_setupBeastSprite,
                                   BEAST_SPRITE_CATEGORY_battleObject_setupBeastSprite,
                                   BEAST_SPRITE_INDEX_battleObject_setupBeastSprite, header);
    swap_map_event_flags(shared_object);

    /* The event flag result is both stored and used as the animation index. */
    u32 animation = check_set_priority_by_event_flag(shared_object);
    object->Param2 = animation;
    set_sprite_animation_sprite_setAnimation(header, animation);

    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_priority_sprite_setPriority_8002E14(BEAST_SPRITE_PRIORITY_battleObject_setupBeastSprite, header);

    /* The map area's record holds the position; each half-word becomes the
     * integer part of a 16.16 coordinate. */
    Rec_setup_beast_sprite_attr *position = call_sub_80A82A4(shared_object);
    object->X = position->unk_00 << 16;
    object->Y = position->unk_02 << 16;
    object->Z = position->unk_04 << 16;

    object->CurState = CUR_STATE_UPDATE;

    return battleObject_updateSpriteAndMaybeReloadAnim((uintptr_t)position, shared_object).update_a;
}

/* battleObject_setupBeastSprite(r5 = object, r10 = game state) -> r2 */
Next battleObject_setupBeastSprite(void) {
    R2 = setup_beast_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteAndMaybeReloadAnim_80A827C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_set_priority_by_event_flag(BattleObject *battle_object);
/* generated wrapper: battleObject_checkSetPriorityByEventFlag_80A82DC calls its typed function check_set_priority_by_event_flag directly (C values, no guest registers) */
static inline u32
call_battleObject_checkSetPriorityByEventFlag_80A82DC_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(
    BattleObject *battle_object) {
    return check_set_priority_by_event_flag(battle_object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(u32 animationIndex,
                                                                                                ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct {
    u32 out_a, out_b, out_c, out_d;
    bool zero, negative, carry, overflow;
} call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C;
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C
call_sprite_update_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(BattleObject *r5) {
    SpriteUpdateResult result = sprite_update_frame(((ObjectHeader *)r5));
    return (call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C){
        result.sub_frame_offset,
        result.palette_row,
        result.palette_record,
        result.last_sub_frame,
        (result.palette_row == 0),
        ((s32)result.palette_row < 0),
        ((u32)result.carry_overflow + (u32)result.carry_overflow < (u32)result.carry_overflow),
        (((~((u32)result.carry_overflow ^ (u32)result.carry_overflow) &
           ((u32)result.carry_overflow ^ ((u32)result.carry_overflow + (u32)result.carry_overflow))) >>
          31) != 0)};
}

/* Update a battle object's sprite. If the event-flag-driven priority differs
 * from the animation ID stored on the object (Param2), switch to that animation,
 * reload the animation data and clear the shadow before ticking the sprite.
 *
 * Returns two of sprite_update's outputs, the caller's saved value and the
 * address of the object whose sprite was ticked (both passed through). */
battleObject_update_result battleObject_updateSpriteAndMaybeReloadAnim(u32 caller_saved, BattleObject *obj) {
    /* Animation dictated by the current event flags. */
    u32 priority =
        call_battleObject_checkSetPriorityByEventFlag_80A82DC_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(obj);

    if (priority != obj->Param2) {
        /* Priority changed: set new animation, reload its data, clear shadow. */
        call_sprite_setAnimation_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(priority, (ObjectHeader *)obj);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
        call_sprite_noShadow_battleObject_updateSpriteAndMaybeReloadAnim_80A827C((ObjectHeader *)obj);
    }

    /* Always advance the sprite (position, frame, collision, etc.). */
    call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C updated =
        call_sprite_update_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(obj);

    battleObject_update_result result = {updated.out_c, updated.out_d, caller_saved, (uintptr_t)obj};
    return result;
}

/* battleObject_updateSpriteAndMaybeReloadAnim_80A827C(r5 = battle object,
 *   r4 = saved value, r10 = toolkit ptr) -> r2 r3 r4 r5 */
Next battleObject_updateSpriteAndMaybeReloadAnim_80A827C(void) {
    battleObject_update_result res = battleObject_updateSpriteAndMaybeReloadAnim(R4, G(BattleObject, R5));
    R2 = res.update_a;
    R3 = res.update_b;
    R4 = res.saved;
    R5 = res.sprite_data;
    RETURN_TO_CALLER();
}

/* ── deleteOverworldMapObject ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Remove an object from the overworld map by releasing its slot.
 * What the release leaves behind is handed back to the caller unchanged. */
UnscalableResult free_overworld_map_object_deleteOverworldMapObject(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

Next deleteOverworldMapObject(void) {
    UnscalableResult res = free_overworld_map_object_deleteOverworldMapObject(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── getMapAreaDataTableEntry_80A82A4 ── */
enum { OVERWORLD_AREA_INDEX = 3, MAP_AREA_RECORD_SIZE = 8 };

/* Return the object's data record for the current map area. */
u32 map_area_data_entry(BattleObject *battle_object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 area_index;

    /* The overworld uses a fixed table entry regardless of map number. */
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD) {
        area_index = OVERWORLD_AREA_INDEX;
    } else {
        area_index = game_state->MapNumber;
    }

    u32 table_base = (uintptr_t)off_80A82CC[area_index];
    u32 record_index = battle_object->Param1;
    return table_base + record_index * MAP_AREA_RECORD_SIZE;
}

/* getMapAreaDataTableEntry_80A82A4(r5 = battle object pointer) -> r0 */
Next getMapAreaDataTableEntry_80A82A4(void) {
    R0 = map_area_data_entry(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_checkSetPriorityByEventFlag_80A82DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_battleObject_checkSetPriorityByEventFlag_80A82DC(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

typedef struct {
    u32 r2;
} call_sprite_setPriority_8002E14_result_battleObject_checkSetPriorityByEventFlag_80A82DC;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_battleObject_checkSetPriorityByEventFlag_80A82DC
call_sprite_setPriority_8002E14_battleObject_checkSetPriorityByEventFlag_80A82DC(u32 r0, BattleObject *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, (ObjectHeader *)r5);
    return (call_sprite_setPriority_8002E14_result_battleObject_checkSetPriorityByEventFlag_80A82DC){
        result.priorityMask};
}

enum {
    SHARED_FLAG_LIST = 3,      /* event flag list used by every map of the special map group */
    RAISED_SPRITE_PRIORITY = 3 /* OAM priority given to the object when its flag is set */
};

/* battleObject_checkSetPriorityByEventFlag_80A82DC: 080A82DC-080A8324 THUMB
 *
 * Picks the event flag for this object from a per-map table. If that flag is
 * set, the object's sprite priority is raised to 3.
 * Returns 1 if the flag was set, else 0.
 *
 * Map group 0x85 always uses table row 3; other groups use the map number as the row.
 */
u32 check_set_priority_by_event_flag(BattleObject *battle_object) {
    GameState *game_state = eToolkit.GameStatePtr;

    u32 list_index;
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD) {
        list_index = SHARED_FLAG_LIST;
    } else {
        list_index = game_state->MapNumber;
    }

    /* Each row is a list of u16 event flags; Param1 selects the entry. */

    const u16 *event_flags = off_80A8314[list_index];
    u32 event_flag = event_flags[battle_object->Param1];

    u32 priority_raised = 0;
    if (!call_TestEventFlag_battleObject_checkSetPriorityByEventFlag_80A82DC(event_flag)) {
        priority_raised = 1;
        call_sprite_setPriority_8002E14_battleObject_checkSetPriorityByEventFlag_80A82DC(RAISED_SPRITE_PRIORITY,
                                                                                         battle_object);
    }
    return priority_raised;
}

/* battleObject_checkSetPriorityByEventFlag_80A82DC
 * inputs: r5 (battle object), r10 (toolkit); outputs: r0 (1 if raised, else 0) */
Next battleObject_checkSetPriorityByEventFlag_80A82DC(void) {
    R0 = check_set_priority_by_event_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_swapMapEventFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_ow_swapMapEventFlags(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_ow_swapMapEventFlags(u32 flag) {
    story_flag_set(flag);
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag(u32 flag) {
    story_flag_clear(flag);
}

enum {
    OVERWORLD_GROUP_FLAG_TABLE_INDEX = 3 /* flag-pair list shared by every map of that group */
};

/*
 * Swap one map event flag for its counterpart.
 *
 * The object's first parameter selects a flag pair in the map's lists. The
 * lists are picked by map: MAP_GROUP_OVERWORLD always uses the same entry,
 * anything else uses the map number. If the "current" flag of the pair is set
 * the "target" one is cleared, otherwise the target one is set. When the gate
 * flag EVENT_9D6 is clear, nothing is touched.
 *
 * Returns the object's address unchanged.
 */
u32 swap_map_event_flags(BattleObject *objPtr) {
    /* Gate: do nothing unless EVENT_9D6 is set. */
    if (call_TestEventFlagFromImmediate_ow_swapMapEventFlags(EVENT_9D6 >> 8, EVENT_9D6 & 0xFF)) {
        return (uintptr_t)objPtr;
    }

    GameState *gameState = eToolkit.GameStatePtr;
    u32 tableIndex;
    if (gameState->MapGroup == MAP_GROUP_OVERWORLD) {
        tableIndex = OVERWORLD_GROUP_FLAG_TABLE_INDEX;
    } else {
        tableIndex = gameState->MapNumber;
    }

    u32 pairIndex = objPtr->Param1;

    u32 currentFlag = off_80A8374[tableIndex][pairIndex];
    u32 targetFlag = off_80A8384[tableIndex][pairIndex];

    /* Toggle: current flag set -> clear the target, clear -> set it. */
    if (call_TestEventFlag(currentFlag)) {
        call_SetEventFlag_ow_swapMapEventFlags(targetFlag);
    } else {
        call_ClearEventFlag(targetFlag);
    }

    return (uintptr_t)objPtr;
}

/* ow_swapMapEventFlags(r5 = work object, r10 = toolkit) -> r5 (unchanged) */
Next ow_swapMapEventFlags(void) {
    R5 = swap_map_event_flags(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
