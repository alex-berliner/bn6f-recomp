/*
 * overworld/map_objects_beast.c
 * Map objects of types 7 and 8: the beast change of the player and its effect.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_beastOutDispatch_80A5AD4 ── */
/* battle_beastOutDispatch_80A5AD4: 080A5AD4-080A5AF8 THUMB, bn6f asm29.s:1766
 * Runs the beast-out handler selected by the state byte of the object. */

BeastOutInitRegs beastOutInit(u32 savedWord, OverworldMapObject *beastOut,
                              Rec_load_beast_out_form_params_dest *formParams);
void tick_beast_out_object(OverworldMapObject *obj);
UnscalableResult free_overworld_map_object_sub_80A5C6C(OverworldMapObject *map_object);

static BeastOutInitRegs beast_out_dispatch(u32 savedWord, OverworldMapObject *beastOut) {
    /* the values the handlers may replace; freeing the object leaves them as they are */
    BeastOutInitRegs result = {savedWord, (uintptr_t)beastOut, A_unk_2011A90};

    /* the state byte is at the same place as in a battle object */
    switch ((beastOut)->CurState) {
    case CUR_STATE_INITIALIZE:
        result = beastOutInit(savedWord, beastOut, (Rec_load_beast_out_form_params_dest *)&unk_2011A90);
        break;
    case CUR_STATE_UPDATE:
        tick_beast_out_object(beastOut);
        break;
    case CUR_STATE_DESTROY:
        free_overworld_map_object_sub_80A5C6C(beastOut);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
    return result;
}

/* battle_beastOutDispatch_80A5AD4: inputs r5 (beast-out object), r10, lr */
Next battle_beastOutDispatch_80A5AD4(void) {
    BeastOutInitRegs regs = beast_out_dispatch(R4, G(OverworldMapObject, R5));
    R4 = regs.callerValue;
    R5 = regs.object;
    R6 = regs.formParams;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutInit_80A5AF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BeastOutMapEntry beast_out_get_map_entry(BattleObject *object);

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline u32 call_sprite_load_battle_beastOutInit_80A5AF8(u32 flags2, u32 category, u32 index, ObjectHeader *r5) {
    load_object_sprite_sprite_load(flags2, category, index, (ObjectHeader *)(r5));
    return (u32)(uintptr_t)((ObjectHeader *)(r5));
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_beastOutInit_80A5AF8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_battle_beastOutInit_80A5AF8(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_beastOutInit_80A5AF8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 apply_layer_effect_to_ow_object(LayerPoint *object);

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline void call_sprite_setPriority_8002E14_battle_beastOutInit_80A5AF8(u32 priority, ObjectHeader *object) {
    set_sprite_priority_sprite_setPriority_8002E14(priority, object);
}

u32 beast_out_check_unlock_flag(OverworldMapObject *obj);
/* generated wrapper: battle_beastOutCheckUnlockFlag calls its typed function beast_out_check_unlock_flag directly (C values, no guest registers) */
static inline void call_battle_beastOutCheckUnlockFlag(OverworldMapObject *obj) {
    beast_out_check_unlock_flag(obj);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battle_beastOutInit_80A5AF8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void load_beast_out_form_params(OverworldMapObject *object, Rec_load_beast_out_form_params_dest *dest);
typedef struct {
    u32 object;
    u32 dest;
} call_battle_loadBeastOutFormParams_result;
/* generated wrapper: battle_loadBeastOutFormParams calls its typed function load_beast_out_form_params directly (C values, no guest registers) */
static inline call_battle_loadBeastOutFormParams_result call_battle_loadBeastOutFormParams(
    OverworldMapObject *object, Rec_load_beast_out_form_params_dest *dest) {
    load_beast_out_form_params(object, dest);
    return (call_battle_loadBeastOutFormParams_result){(u32)(uintptr_t)object, (u32)(uintptr_t)dest};
}

void tick_beast_out_object(OverworldMapObject *obj);
static inline void call_battle_beastOutTick_80A5B70(u32 r5, u32 r6) {
    tick_beast_out_object((OverworldMapObject *)(uintptr_t)r5);
}

enum {
    BEAST_OUT_SPRITE_LOAD_FLAGS_battle_beastOutInit_80A5AF8 = 0x80,
    BEAST_OUT_SPRITE_CATEGORY_battle_beastOutInit_80A5AF8 = 0x18,
    BEAST_OUT_SPRITE_INDEX_battle_beastOutInit_80A5AF8 = 0x3C,
    BEAST_OUT_FORM_PARAMS_EVENT_FLAG = 0x5F2,
    BEAST_OUT_STATE_RUNNING = 4 /* state of this map object, not a battle object state */
};

/* Sets up the Beast Out object from the current map's Beast Out entry and runs
 * its first tick. formParams receives the form parameters. The first argument,
 * the object and formParams are all handed back unchanged. */
BeastOutInitRegs beastOutInit(u32 savedWord, OverworldMapObject *beastOut,
                              Rec_load_beast_out_form_params_dest *formParams) {
    BeastOutInitRegs result = {savedWord, (uintptr_t)beastOut, (uintptr_t)formParams};
    Rec_beastOutInit_mapEntry *mapEntry;
    u32 formId;

    beastOut->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    mapEntry = beast_out_get_map_entry((BattleObject *)beastOut).entry;
    if (mapEntry == NULL) {
        return result; /* no map entry for this beast-out: nothing else to set up */
    }

    /* The entry's three 16-bit coordinates become the upper halves of the object's position. */
    beastOut->X = mapEntry->unk_00 << 16;
    beastOut->Y = mapEntry->unk_02 << 16;
    beastOut->Z = mapEntry->unk_04 << 16;

    call_sprite_load_battle_beastOutInit_80A5AF8(
        BEAST_OUT_SPRITE_LOAD_FLAGS_battle_beastOutInit_80A5AF8, BEAST_OUT_SPRITE_CATEGORY_battle_beastOutInit_80A5AF8,
        BEAST_OUT_SPRITE_INDEX_battle_beastOutInit_80A5AF8, (ObjectHeader *)beastOut);

    /* Form id from the map entry drives the animation and the stored field. */
    formId = mapEntry->unk_06;
    beastOut->Param2 = formId;
    beastOut->ExtraWord34 = formId;
    call_sprite_setAnimation_battle_beastOutInit_80A5AF8(formId, (ObjectHeader *)beastOut);

    call_sprite_loadAnimationData_battle_beastOutInit_80A5AF8((ObjectHeader *)beastOut);
    call_sprite_noShadow_battle_beastOutInit_80A5AF8((ObjectHeader *)beastOut);

    /* Draw the sprite on the layer that matches the object's position. */
    {
        u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&beastOut->X);
        call_sprite_setPriority_8002E14_battle_beastOutInit_80A5AF8(priority, (ObjectHeader *)beastOut);
    }

    /* Map entry byte 7 becomes the object's byte 6. */
    beastOut->Param3 = mapEntry->unk_07;
    beastOut->Param4 = 1;
    beastOut->Timer = 0;

    call_battle_beastOutCheckUnlockFlag(beastOut);

    /* Load the form parameters only if the event flag is set (the test is true when it is clear). */
    if (!call_TestEventFlagFromImmediate_battle_beastOutInit_80A5AF8(BEAST_OUT_FORM_PARAMS_EVENT_FLAG >> 8,
                                                                     BEAST_OUT_FORM_PARAMS_EVENT_FLAG & 0xFF)) {
        call_battle_loadBeastOutFormParams(beastOut, formParams);
    }

    beastOut->CurState = BEAST_OUT_STATE_RUNNING;
    call_battle_beastOutTick_80A5B70((uintptr_t)beastOut, (uintptr_t)formParams);
    return result;
}

/* battle_beastOutInit_80A5AF8: r5 = object, r6 = form parameter; r4, r5, r6 restored.
 * The callees overwrite lr, so the caller's return address is saved on entry and
 * put back before returning. */
Next battle_beastOutInit_80A5AF8(void) {
    u32 returnAddr = LR;
    BeastOutInitRegs regs = beastOutInit(R4, G(OverworldMapObject, R5), G(Rec_load_beast_out_form_params_dest, R6));
    R4 = regs.callerValue;
    R5 = regs.object;
    R6 = regs.formParams;
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTick_80A5B70 ── */
u32 battle_ai_checkBeastOutTrigger(OverworldMapObject *obj);
u32 beast_s_page_step(OverworldMapObject *obj);
u32 sync_animation(OverworldMapObject *sprite);
u32 sprite_initFromObject_typed(u32 animContext, OverworldMapObject *sprite, SpriteInitSource *source);
BeastOutRegs beast_out_update_sub_80A5EC8(OverworldMapObject *obj, BeastOutOwner *other);
void load_ai_data_entry(OverworldMapObject *battleObject, Rec_load_ai_data_entry_aiData *aiData);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
void set_event_flag_from_index(OverworldMapObject *entry);
EventFlagByte set_bbs_request_flag_reqBBS_setFlag_e17b0f7_8140A00(void);

enum {
    FORM_REQUEST_HIDE = 1, /* what the form is asked to do next */
    FORM_REQUEST_CHANGE = 2,
    FORM_REQUEST_LOG_OUT = 3,

    PAGE_STEP_CHOSEN = 1, /* what a frame of the dialogue says */
    PAGE_STEP_RUNNING = 2,

    EVENT_GROUP_MESSAGE = 0x17,
    EVENT_PET_DISABLED_LOW = 0x07,
    EVENT_L_MESSAGE_LOW = 0x28,
    EVENT_GROUP_5 = 0x05,
    EVENT_5F2_LOW = 0xF2,
    EVENT_5F3_LOW = 0xF3,
    EVENT_5F4_LOW = 0xF4
};

/* What is kept about the form of the player on the map, at 0x2011A90; layout as this function uses it. */
typedef struct {
    u8 pad_00[5];
    u8 Request;
    u8 Form;
    u8 pad_07;
    u8 LastForm;
    u8 pad_09[4];
    u8 FormPlusOne;
    u8 pad_0E[0x7A];
    u32 X; /* 0x88 */
    u32 Y;
    u32 Z;
} BeastOutForm;

/* Keep the PET and the L message closed during the dialogue, or allow them again. */
static void lock_pet_and_message(bool locked) {
    if (locked) {
        story_flag_set_from_immediate(EVENT_GROUP_MESSAGE, EVENT_PET_DISABLED_LOW);
        story_flag_set_from_immediate(EVENT_GROUP_MESSAGE, EVENT_L_MESSAGE_LOW);
    } else {
        story_flag_clear_from_immediate(EVENT_GROUP_MESSAGE, EVENT_PET_DISABLED_LOW);
        story_flag_clear_from_immediate(EVENT_GROUP_MESSAGE, EVENT_L_MESSAGE_LOW);
    }
}

/* The player took the form of this object. */
static void take_form(OverworldMapObject *obj, BeastOutForm *form) {
    form->LastForm = form->Form;
    form->Form = obj->Param3;
    form->FormPlusOne = obj->Param3 + 1;
    form->X = obj->X;
    form->Y = obj->Y;
    form->Z = obj->Z;

    EventFlagByte flag = story_flag_test_from_immediate(EVENT_GROUP_5, EVENT_5F2_LOW);
    if (flag.value & flag.mask) {
        story_flag_set_from_immediate(EVENT_GROUP_5, EVENT_5F4_LOW);
    } else {
        story_flag_set_from_immediate(EVENT_GROUP_5, EVENT_5F3_LOW);
        set_event_flag_from_index(obj);
        set_bbs_request_flag_reqBBS_setFlag_e17b0f7_8140A00();
    }
}

/* The object waits for the player, then runs the dialogue about its form. */
static void step_form_dialogue(OverworldMapObject *obj, BeastOutForm *form) {
    if (obj->CurAction == 0) {
        if (battle_ai_checkBeastOutTrigger(obj) == 0 || obj->Timer == 0) {
            return;
        }
        lock_pet_and_message(true);
        obj->CurAction = 1;
    }

    switch (beast_s_page_step(obj)) {
    case PAGE_STEP_CHOSEN:
        obj->CurAction = 0;
        take_form(obj, form);
        break;
    case PAGE_STEP_RUNNING:
        break;
    default:
        sync_animation(obj);
        obj->Timer = 0;
        obj->CurAction = 0;
        lock_pet_and_message(false);
        break;
    }
}

/* One frame of a beast on the map that the player can talk to. */
void tick_beast_out_object(OverworldMapObject *obj) {
    BeastOutForm *form = (BeastOutForm *)&unk_2011A90;
    u32 request = form->Request;

    if (request == FORM_REQUEST_LOG_OUT) {
        beast_out_update_sub_80A5EC8(obj, (BeastOutOwner *)form);
    } else if (request != 0 && obj->Timer == 1) {
        lock_pet_and_message(false);
        if (request == FORM_REQUEST_HIDE) {
            obj->Flags = OBJECT_FLAG_ACTIVE;
            obj->Param4 = 0;
            form->Request = 0;
            obj->Timer = 0;
        } else if (request == FORM_REQUEST_CHANGE &&
                   sprite_initFromObject_typed(request, obj, (SpriteInitSource *)form) != 1) {
            obj->Timer = 0;
            form->Request = 0;
        }
    } else if (obj->Param4 != 0) {
        step_form_dialogue(obj, form);
    }

    load_ai_data_entry(obj, (Rec_load_ai_data_entry_aiData *)form);
    sprite_update_frame((ObjectHeader *)obj);
}

/* battle_beastOutTick_80A5B70(r5 = object); its dispatcher always has r6 = unk_2011A90 */
Next battle_beastOutTick_80A5B70(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    tick_beast_out_object(G(OverworldMapObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── overworldMapObject_freeWrapper_80A5C6C ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free an overworld map object and pass on the release result. */
UnscalableResult free_overworld_map_object_sub_80A5C6C(OverworldMapObject *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
}

Next overworldMapObject_freeWrapper_80A5C6C(void) {
    UnscalableResult res = free_overworld_map_object_sub_80A5C6C(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battle_ai_checkBeastOutTrigger_80A5C74 ── */
u32 reqBBS_81409F4_typed(void);
CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords);

/* generated wrapper: reqBBS_81409F4 calls its typed function reqBBS_81409F4_typed directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409F4(void) {
    return reqBBS_81409F4_typed();
}

enum { BEAST_OUT_TRIGGER_THRESHOLD = 0xC0 };

/* Activate Beast Out when the current interaction value matches the coordinate trigger under the AI.
 * Returns 1 if it was activated, else 0. */
u32 battle_ai_checkBeastOutTrigger(OverworldMapObject *obj) {
    u32 interaction = call_reqBBS_81409F4();

    if ((s32)interaction < BEAST_OUT_TRIGGER_THRESHOLD) {
        return 0;
    }

    CoordinateTrigger trigger = find_coordinate_trigger((Rec_check_player_interaction_coords *)&obj->X);
    if (interaction != trigger.id) {
        return 0;
    }

    obj->Timer = 1;
    return 1;
}

Next battle_ai_checkBeastOutTrigger_80A5C74(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    R0 = battle_ai_checkBeastOutTrigger(G(OverworldMapObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_aiBeastSPageStep_80A5C9C ── */
void update_anim_facing_player(OverworldMapObject *aim_arg_b);

u32 lock_player_for_non_npc_dialogue(void);
/* generated wrapper: owPlayer_lockPlayerForNonNPCDialogue_809E0B0 calls its typed function lock_player_for_non_npc_dialogue directly (C values, no guest registers) */
static inline void call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0(void) {
    lock_player_for_non_npc_dialogue();
}

void face_owplayer_toward_object(OverworldMapObject *target_obj);
/* generated wrapper: owPlayer_faceTowardTargetObject_80A5E44 calls its typed function face_owplayer_toward_object directly (C values, no guest registers) */
static inline void call_sub_80A5E44(OverworldMapObject *target_obj) {
    face_owplayer_toward_object(target_obj);
}

void run_whoami_text_script(u32 archive_idx, u32 script_idx);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_aiBeastSPageStep_80A5C9C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

void unlock_player_after_nonnpc_dialogue(void);
/* generated wrapper: owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 calls its typed function unlock_player_after_nonnpc_dialogue directly (C values, no guest registers) */
static inline void call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122(void) {
    unlock_player_after_nonnpc_dialogue();
}

enum {
    STEP_START_DIALOGUE = 0,    /* phase in which the text script has not been started yet */
    STEP_RUNNING = 2,           /* returned while the dialogue is still going */
    CHATBOX_FLAG_ACTIVE = 0x80, /* chatbox flag that is set while we keep waiting */
    WHOAMI_PAGE_ARCHIVE = 0     /* Who Am I script archive used for this page */
};

/* One step of the Beast's "S page" dialogue.
 * Step 0: face the player, lock the player and start the text script.
 * Later steps: wait for the chatbox to finish, then unlock the player and
 * return 1 if the chatbox state is 0, else 0. While waiting, returns 2.
 * The object is handed back unchanged alongside that value. */
u32 beast_s_page_step(OverworldMapObject *obj) {
    u32 step = obj->CurPhase;

    if (step == STEP_START_DIALOGUE) {
        update_anim_facing_player(obj);
        call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0();
        call_sub_80A5E44(obj);
        run_whoami_text_script(WHOAMI_PAGE_ARCHIVE, obj->Param3);
        obj->CurPhase = step + 1;

        return STEP_RUNNING;
    }

    if (!call_chatbox_mask_eFlags2009F38_battle_aiBeastSPageStep_80A5C9C(CHATBOX_FLAG_ACTIVE)) {
        /* chatbox flag still set: keep waiting */
        return STEP_RUNNING;
    }

    {
        u32 state = call_chatbox_GetState_8045F4C();
        bool done = state == 0;
        obj->CurPhase = STEP_START_DIALOGUE;
        call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122();
        return done;
    }
}

/* battle_aiBeastSPageStep_80A5C9C(r5 = AI object) -> r0 result
 * r4 is preserved (the original pushes/pops it), so restore it after the callees. */
Next battle_aiBeastSPageStep_80A5C9C(void) {
    u32 saved_r4 = R4;
    R0 = beast_s_page_step(G(OverworldMapObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sprite_updateAnimFacingPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 target_x;
    u32 target_y;
} call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer
call_ReadOWPlayerObjectCoords_sprite_updateAnimFacingPlayer(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer){result.x, result.y};
}

void update_anim_by_angle_to_target(u32 targetX, u32 targetY, OverworldMapObject *sprite);
/* generated wrapper: sprite_updateAnimByAngleToTarget calls its typed function update_anim_by_angle_to_target directly (C values, no guest registers) */
static inline void call_sprite_updateAnimByAngleToTarget(u32 targetX, u32 targetY, OverworldMapObject *sprite) {
    update_anim_by_angle_to_target(targetX, targetY, sprite);
}

/* Turn the sprite toward the player: fetch the player's object coordinates
 * and aim this sprite's animation by the angle to that target.
 * The two aim arguments are passed straight through to the aiming routine. */
void update_anim_facing_player(OverworldMapObject *aim_arg_b) {
    call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer player =
        call_ReadOWPlayerObjectCoords_sprite_updateAnimFacingPlayer();
    call_sprite_updateAnimByAngleToTarget(player.target_x, player.target_y, aim_arg_b);
}

/* sprite_updateAnimFacingPlayer(aim arguments 4 and 5, player object) -> aim arguments 4 and 5 (unchanged by this routine) */
Next sprite_updateAnimFacingPlayer(void) {
    update_anim_facing_player(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_syncAnimation ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

/* Apply an object's pending animation change.
 * If the requested animation index differs from the last applied one, switch to it,
 * reload its data and disable the shadow, then record it as applied.
 * Returns the object's address, unchanged. */
u32 sync_animation(OverworldMapObject *sprite) {
    OverworldMapObject *object = sprite;

    u8 animation = object->Param2;          /* requested animation index */
    if (animation == object->ExtraWord34) { /* last applied animation index */
        return (uintptr_t)sprite;
    }

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);

    object->ExtraWord34 = animation;
    return (uintptr_t)sprite;
}

/* sprite_syncAnimation(r5 = sprite) -> r5 */
Next sprite_syncAnimation(void) {
    R5 = sync_animation(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastOutGetMapEntry ── */
/* battle_beastOutGetMapEntry: 080A5D0C-080A5D48 THUMB, bn6f asm29.s:2073
 * Looks up the Beast Out data entry for an object on the current map.
 * Entry = table[row] + the object's first parameter * 8. Row = map number on map group 0x81, else 3. */
enum {
    BEAST_OUT_DEFAULT_ROW = 3, /* table row for every other map group */
    BEAST_OUT_ENTRY_SIZE = 8   /* bytes per map entry */
};

BeastOutMapEntry beast_out_get_map_entry(BattleObject *object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 row;

    /* Only map group 0x81 selects a row by map number. */
    if (game_state->MapGroup == MAP_GROUP_BEAST_OUT) {
        row = game_state->MapNumber;
    } else {
        row = BEAST_OUT_DEFAULT_ROW;
    }
    u32 table_offset = row << 2; /* table of 32-bit pointers */

    /* The object's first parameter byte picks a record within the row. */
    u32 record_offset = object->Param1 * BEAST_OUT_ENTRY_SIZE;

    BeastOutMapEntry result;

    result.entry = (Rec_beastOutInit_mapEntry *)(off_80A5D38[row] + record_offset);
    result.table_offset = table_offset;
    return result;
}

Next battle_beastOutGetMapEntry(void) {
    BeastOutMapEntry e = beast_out_get_map_entry(G(BattleObject, R5));
    R0 = (u32)(uintptr_t)e.entry;
    R2 = e.table_offset;
    RETURN_TO_CALLER();
}

/* ── sprite_initFromObject ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_initFromObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_initFromObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 sync_object_angles(u32 animContext, OverworldMapObject *obj, Rec_copy_anim_target_from_object_object *animSource);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

/* Copy the object's sprite fields into a sprite and start its animation, without a shadow.
 * Returns 1 and copies nothing if the step toward the target reports a nonzero result, else 0. */
u32 sprite_initFromObject_typed(u32 animContext, OverworldMapObject *sprite, SpriteInitSource *source) {
    if (sync_object_angles(animContext, sprite, (Rec_copy_anim_target_from_object_object *)source) != 0) {
        return 1;
    }

    /* Read all three coordinates before storing them. */
    s32 x = source->SpriteX;
    s32 y = source->SpriteY;
    s32 z = source->SpriteZ;
    sprite->X = x;
    sprite->Y = y;
    sprite->Z = z;

    sprite->Param3 = source->SpriteParam3;

    /* Keep a word copy of the sprite's animation index and start that animation. */
    u8 animationIndex = sprite->Param2;
    sprite->ExtraWord34 = animationIndex;
    call_sprite_setAnimation_sprite_initFromObject(animationIndex, (ObjectHeader *)sprite);

    /* Load the animation data and turn off the shadow. */
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
    call_sprite_noShadow_sprite_initFromObject((ObjectHeader *)sprite);

    return 0;
}

/* sprite_initFromObject: r4 r5 r6 -> r0 r5 r6 r10 r11 */
Next sprite_initFromObject(void) {
    u32 returnAddress = LR;
    u32 sprite = R5;
    u32 source = R6;
    R0 = sprite_initFromObject_typed(R4, G(OverworldMapObject, sprite), G(SpriteInitSource, source));
    R5 = sprite;
    R6 = source;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── sprite_stepXYTowardTarget_80A5D80 ── */
void copy_anim_target_from_object(Rec_copy_anim_target_from_object_sprite *sprite,
                                  Rec_copy_anim_target_from_object_object *object);
void update_anim_toward_target(OverworldMapObject *object);
s32 check_z_coord_modifiers(SourceCoords *object);

enum {
    COORD_STEP = 0x10000 /* one whole unit of a 16.16 fixed-point coordinate */
};

/* Moves a coordinate one step toward its target when they are at least one step
 * apart. *moved reports whether it changed. */
static u32 step_toward_target(u32 value, u32 target, bool *moved) {
    *moved = false;
    if (value == target) {
        return value;
    }
    if ((s32)value < (s32)target) {
        if ((s32)(target - value) < COORD_STEP) {
            return value;
        }
        *moved = true;
        return value + COORD_STEP;
    }
    if ((s32)(value - target) < COORD_STEP) {
        return value;
    }
    *moved = true;
    return value - COORD_STEP;
}

/* Steps the map object's X and Y toward their targets. If Y moved, the height is
 * re-derived from the Z-coordinate modifiers at the new position.
 * Returns 1 if either coordinate moved, else 0. */
u32 sync_object_angles(u32 animContext, OverworldMapObject *obj, Rec_copy_anim_target_from_object_object *animSource) {
    u32 changed = 0;
    bool moved;

    copy_anim_target_from_object((Rec_copy_anim_target_from_object_sprite *)obj, animSource);
    update_anim_toward_target(obj);

    /* X, with its target in the first extra word */
    u32 x = step_toward_target(obj->X, obj->ExtraWord28, &moved);
    if (moved) {
        obj->X = x;
        changed = 1;
    }

    /* Y, with its target in the second extra word */
    u32 y = step_toward_target(obj->Y, obj->ExtraWord2c, &moved);
    if (!moved) {
        return changed;
    }

    obj->Y = y;
    changed = 1;

    u32 height = check_z_coord_modifiers((SourceCoords *)&obj->Coords) << 16;
    obj->Z = height;
    obj->TargetZ = height;
    return changed;
}

/* sprite_stepXYTowardTarget_80A5D80(r4 = passed to the animation update, r5 = map object, r6 = animation target source) -> r0 = moved flag */
Next sprite_stepXYTowardTarget_80A5D80(void) {
    u32 returnAddress = LR;
    u32 object = R5;
    u32 animSource = R6;
    R0 = sync_object_angles(R4, G(OverworldMapObject, object), G(Rec_copy_anim_target_from_object_object, animSource));
    R5 = object;
    R6 = animSource;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── sprite_setAnimTargetFromObject ── */

/* Copy the animation target (three words) from the object into the sprite. */
void copy_anim_target_from_object(Rec_copy_anim_target_from_object_sprite *sprite,
                                  Rec_copy_anim_target_from_object_object *object) {
    sprite->unk_28 = object->unk_7C;
    sprite->unk_2C = object->unk_80;
    sprite->unk_30 = object->unk_84;
}

/* sprite_setAnimTargetFromObject(r5 = sprite, r6 = object) -> nothing */
Next sprite_setAnimTargetFromObject(void) {
    copy_anim_target_from_object(G(Rec_copy_anim_target_from_object_sprite, R5),
                                 G(Rec_copy_anim_target_from_object_object, R6));
    RETURN_TO_CALLER();
}

/* ── sprite_updateAnimTowardTarget ── */
void update_anim_by_angle_to_target(u32 targetX, u32 targetY, OverworldMapObject *sprite);

/* Turn a map object's animation toward the target stored in its extra words. */
void update_anim_toward_target(OverworldMapObject *object) {
    update_anim_by_angle_to_target(object->ExtraWord28, object->ExtraWord2c, object);
}

/* sprite_updateAnimTowardTarget(r5 = object); r4 and r5 are preserved */
Next sprite_updateAnimTowardTarget(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    update_anim_toward_target(G(OverworldMapObject, R5));
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_updateAnimByAngleToTarget ── */
u32 angle_octant(u32 dx, u32 dy);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

/* sprite_updateAnimByAngleToTarget / loc_80A5E0A: choose the animation for the
 * direction from the sprite to a target point. The table maps each angle octant
 * to an animation id; octant 0 (target on the sprite) means "no change". */
void update_anim_by_angle_to_target(u32 targetX, u32 targetY, OverworldMapObject *sprite) {
    /* Vector from the sprite to the target */
    u32 dx = targetX - sprite->X;
    u32 dy = targetY - sprite->Y;

    u32 octant = angle_octant(dx, dy);
    if (octant == 0) {
        return;
    }

    /* The sprite caches its current direction animation */
    u8 anim = byte_80A5E3C[octant];
    if (anim == sprite->ExtraWord34) {
        return;
    }

    /* Switch animation and refresh the sprite's data and shadow */
    ObjectHeader *header = (ObjectHeader *)sprite;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    sprite->ExtraWord34 = anim;
}

/* Entry at 080A5E08: the push of {r4, lr} is the frame of the typed body's caller,
 * so a normal return is enough. */
Next sprite_updateAnimByAngleToTarget(void) {
    update_anim_by_angle_to_target(R0, R1, G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* Entry at 080A5E0A: the caller already pushed {r4, lr}; pop them on return. */
Next loc_80A5E0A(void) {
    update_anim_by_angle_to_target(R0, R1, G(OverworldMapObject, R5));
    RETURN_POP_FRAME(1u << 4);
}

/* ── owPlayer_faceTowardTargetObject_80A5E44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
} call_ReadOWPlayerObjectCoords_result_sub_80A5E44;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_sub_80A5E44 call_ReadOWPlayerObjectCoords_sub_80A5E44(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_sub_80A5E44){result.x, result.y};
}

u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A_sub_80A5E44(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

u32 set_ow_player_facing_direction(u8 facing);
/* generated wrapper: SetOWPlayerFacingDirection calls its typed function set_ow_player_facing_direction directly (C values, no guest registers) */
static inline void call_SetOWPlayerFacingDirection(u32 facing) {
    set_ow_player_facing_direction((u8)facing);
}

/* Turn the overworld player toward a target object. Computes the angle from
 * the player's position to the target, reduces it to one of 8 octants, and
 * if the target is not exactly on the player (octant 0 means no offset), sets
 * the player's animation and facing for that octant. The original restores r4
 * from the stack on every path, so r4 is left unchanged. */
void face_owplayer_toward_object(OverworldMapObject *target_obj) {
    call_ReadOWPlayerObjectCoords_result_sub_80A5E44 player = call_ReadOWPlayerObjectCoords_sub_80A5E44();

    u32 target_x = target_obj->X;
    u32 target_y = target_obj->Y;
    u32 dx = target_x - player.x;
    u32 dy = target_y - player.y;

    u32 octant = call_battle_calcAngleOctant_800118A_sub_80A5E44(dx, dy);
    if (octant == 0) {
        return;
    }

    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(byte_80A5E7C[octant]);
    call_SetOWPlayerFacingDirection(byte_80A5E84[octant]);
}

/* owPlayer_faceTowardTargetObject_80A5E44: inputs r5 (target object), r10 (player, via wrappers); returns nothing. */
Next owPlayer_faceTowardTargetObject_80A5E44(void) {
    face_owplayer_toward_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_setFlagFromIndexTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_e_setFlagFromIndexTable(u32 flag) {
    story_flag_set(flag);
}

/* Set the event flag whose id is looked up in the table at byte_80A5EB8.
 * The table index is the byte at offset 4 of the entry that r5 points to.
 * The table holds 32-bit flag ids, so the index is scaled by 4. */
void set_event_flag_from_index(OverworldMapObject *entry) {
    u32 table_index = entry->Param1;
    u32 flag_id = byte_80A5EB8[table_index];
    call_SetEventFlag_e_setFlagFromIndexTable(flag_id);
}

/* e_setFlagFromIndexTable: r5 = entry pointer, r4 and r10 are left unchanged. */
Next e_setFlagFromIndexTable(void) {
    set_event_flag_from_index(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── clearFlagFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag_clearFlagFromTable(u32 flag) {
    story_flag_clear(flag);
}

/* Clear the event flag named by the table entry that the record at r5 points to.
 * Each entry is a 32-bit word in byte_80A5EB8; the record's byte at +4 selects the entry. */
void clear_flag_from_table(Rec_clear_flag_from_table_record *record) {
    u32 table_index = record->unk_04;
    u32 flag_bits = byte_80A5EB8[table_index];
    call_ClearEventFlag_clearFlagFromTable(flag_bits);
}

/* clearFlagFromTable(r5 = record) -> no outputs */
Next clearFlagFromTable(void) {
    clear_flag_from_table(G(Rec_clear_flag_from_table_record, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastOutLogoutAnimStep_80A5EC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_80A5EC8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 beast_out_check_unlock_flag(OverworldMapObject *obj);
/* generated wrapper: battle_beastOutCheckUnlockFlag calls its typed function beast_out_check_unlock_flag directly (C values, no guest registers) */
static inline u32 call_battle_beastOutCheckUnlockFlag_sub_80A5EC8(OverworldMapObject *obj) {
    return beast_out_check_unlock_flag(obj);
}

void set_event_flag_from_index(OverworldMapObject *entry);
/* generated wrapper: e_setFlagFromIndexTable calls its typed function set_event_flag_from_index directly (C values, no guest registers) */
static inline void call_e_setFlagFromIndexTable_sub_80A5EC8(OverworldMapObject *entry) {
    set_event_flag_from_index(entry);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_80A5EC8(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

LogoutSpawnResult spawn_logout_object(u32 r4, Rec_spawn_logout_object_r5 *r5);
typedef struct {
    Rec_spawn_logout_object_r5 *value;
    u32 value2;
} call_ow_spawnLogoutObject_result;
/* generated wrapper: ow_spawnLogoutObject calls its typed function spawn_logout_object directly (C values, no guest registers) */
static inline call_ow_spawnLogoutObject_result call_ow_spawnLogoutObject(u32 r4, Rec_spawn_logout_object_r5 *r5) {
    LogoutSpawnResult result = spawn_logout_object(r4, r5);
    return (call_ow_spawnLogoutObject_result){result.r5, result.r6};
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A5EC8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A5EC8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void clear_flag_from_table(Rec_clear_flag_from_table_record *record);
/* generated wrapper: clearFlagFromTable calls its typed function clear_flag_from_table directly (C values, no guest registers) */
static inline void call_clearFlagFromTable(Rec_clear_flag_from_table_record *record) {
    clear_flag_from_table(record);
}

BeastOutMapEntry beast_out_get_map_entry(BattleObject *object);
/* generated wrapper: battle_beastOutGetMapEntry calls its typed function beast_out_get_map_entry directly (C values, no guest registers) */
static inline Rec_beastOutInit_mapEntry *call_battle_beastOutGetMapEntry_sub_80A5EC8(BattleObject *object) {
    return beast_out_get_map_entry(object).entry;
}

enum {
    EVENT_FLAG_GROUP = 5,            /* high byte of the event flags used here */
    EVENT_SEQUENCE_DONE_LOW = 0xF1,  /* flag 0x5F1 */
    EVENT_LOGOUT_PENDING_LOW = 0xE0, /* flag 0x5E0 */
    STATE_INTRO = 0,
    STATE_INTRO_FINISHED = 1,
    LOGOUT_ANIMATION_OFFSET = 0x19 /* added to the object's animation for the log-out */
};

/* Map object bytes that the header struct leaves as padding; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xB];
    u8 SpawnCount;
} BeastOutMapObjectLayout;

/* Owner object, layout as this function uses it. */
typedef struct {
    u8 pad_00[5];
    u8 unk_05;
} BeastOutOwnerLayout;

/* Beast Out log-out animation step for a map object and its owner.
 * Returns the object and owner pointers. */
BeastOutRegs beast_out_update_sub_80A5EC8(OverworldMapObject *obj, BeastOutOwner *other) {
    /* Event 5F1 already set: nothing to do. */
    if (!call_TestEventFlagFromImmediate_sub_80A5EC8(EVENT_FLAG_GROUP, EVENT_SEQUENCE_DONE_LOW)) {
        return (BeastOutRegs){(uintptr_t)obj, (uintptr_t)other};
    }

    /* Not unlocked yet: just set the index-table flag and stop. */
    if (call_battle_beastOutCheckUnlockFlag_sub_80A5EC8(obj) == 0) {
        call_e_setFlagFromIndexTable_sub_80A5EC8(obj);
        return (BeastOutRegs){(uintptr_t)obj, (uintptr_t)other};
    }

    /* The intro/reset sequence runs until it marks itself finished. */
    if (obj->Param4 == STATE_INTRO) {
        u32 spawnCount = ((BeastOutMapObjectLayout *)obj)->SpawnCount;

        /* First time: spawn the log-out object and start this object's log-out animation. */
        if (spawnCount == 0) {
            call_SetEventFlagFromImmediate_sub_80A5EC8(EVENT_FLAG_GROUP, EVENT_LOGOUT_PENDING_LOW);
            call_ow_spawnLogoutObject(spawnCount, (Rec_spawn_logout_object_r5 *)obj);

            obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
            call_sprite_setAnimation_sub_80A5EC8(obj->Param2 + LOGOUT_ANIMATION_OFFSET, (ObjectHeader *)obj);
            load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
            call_sprite_noShadow_sub_80A5EC8((ObjectHeader *)obj);
            ((BeastOutMapObjectLayout *)obj)->SpawnCount = spawnCount + 1;
        }

        /* Wait while event 5E0 is set. */
        if (!call_TestEventFlagFromImmediate_sub_80A5EC8(EVENT_FLAG_GROUP, EVENT_LOGOUT_PENDING_LOW)) {
            return (BeastOutRegs){(uintptr_t)obj, (uintptr_t)other};
        }

        /* Reset: record the animation id, restart it, and clear the counters. */
        u32 animationId = obj->Param2;
        obj->ExtraWord34 = animationId;
        call_sprite_setAnimation_sub_80A5EC8(animationId, (ObjectHeader *)obj);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
        call_sprite_noShadow_sub_80A5EC8((ObjectHeader *)obj);
        ((BeastOutMapObjectLayout *)obj)->SpawnCount = 0;
        (other)->unk_05 = 0;
        obj->Param4 = STATE_INTRO_FINISHED;
        call_clearFlagFromTable((Rec_clear_flag_from_table_record *)obj);
    }

    /* Copy the map entry's byte 7 into the object. */
    Rec_beastOutInit_mapEntry *entry = call_battle_beastOutGetMapEntry_sub_80A5EC8((BattleObject *)obj);
    obj->Param3 = entry->unk_07;
    return (BeastOutRegs){(uintptr_t)obj, (uintptr_t)other};
}

/* battle_beastOutLogoutAnimStep_80A5EC8: thin adapter. The object and owner registers
 * come back as they were on entry; they and r4 are held across the call. */
Next battle_beastOutLogoutAnimStep_80A5EC8(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 owner = R6;
    beast_out_update_sub_80A5EC8(G(OverworldMapObject, object), G(BeastOutOwner, owner));
    R4 = saved_r4;
    R5 = object;
    R6 = owner;
    RETURN_TO_CALLER();
}

/* ── getMapGroupVariant ── */
/* Map groups equal to MAP_GROUP_SPECIAL take their variant index from the game state
 * at offset 5; every other group uses the fixed slot 3, which is the table's final
 * entry. The index selects a byte from the variant table at A_byte_80A5F64. */
#define MAP_GROUP_SPECIAL    0x81
#define VARIANT_SLOT_DEFAULT 3

static u8 get_map_group_variant(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;
    u32 index;

    if (map_group == MAP_GROUP_SPECIAL) {
        index = game_state->MapNumber;
    } else {
        index = VARIANT_SLOT_DEFAULT;
    }

    return byte_80A5F64[index];
}

Next getMapGroupVariant(void) {
    R0 = get_map_group_variant();
    RETURN_TO_CALLER();
}

/* ── ow_spawnLogoutObject ── */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    LOGOUT_MAP_OBJECT_INDEX = 0x14, /* index of the overworld map object shown on log-out */
};

/* Spawns the log-out overworld map object at the X/Y/Z position held in the
 * given object block, then plays the log-out sound.
 * The block pointer and object id are handed back unchanged, and the last
 * member of the result is the toolkit. The third member is left zero: the
 * spawn and the sound do not produce it. */
LogoutSpawnResult spawn_logout_object(u32 object_id, Rec_spawn_logout_object_r5 *position) {
    u32 y = position->unk_10;

    /* The incoming overflow flag has no lasting effect here: the sound call sets the flags anew. */
    spawn_overworld_map_object(LOGOUT_MAP_OBJECT_INDEX, position->unk_0C, y, position->unk_14, object_id, 0);

    /* The sound's parameter is the spawn's Y coordinate, still held from the spawn call. */
    play_sound_effect(SOUND_LOG_OUT_76, y);

    LogoutSpawnResult result = {object_id, position, 0, A_eToolkit};
    return result;
}

/* ow_spawnLogoutObject: r4 r5 -> r4, r5 */
Next ow_spawnLogoutObject(void) {
    LogoutSpawnResult result = spawn_logout_object(R4, G(Rec_spawn_logout_object_r5, R5));
    R4 = result.r4;
    R5 = (u32)(uintptr_t)result.r5;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutCheckUnlockFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_battle_beastOutCheckUnlockFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

void set_event_flag_from_index(OverworldMapObject *entry);
/* generated wrapper: e_setFlagFromIndexTable calls its typed function set_event_flag_from_index directly (C values, no guest registers) */
static inline void call_e_setFlagFromIndexTable(OverworldMapObject *entry) {
    set_event_flag_from_index(entry);
}

enum { BEAST_OUT_FIRST_REMAPPED_SLOT = 0x32, BEAST_OUT_SLOT_REMAP_OFFSET = 0x28 };

/* Apply the Beast Out unlock once its story flag is set.
 * Returns 1 while the flag is clear, 0 after the unlock has been applied. */
u32 beast_out_check_unlock_flag(OverworldMapObject *obj) {
    /* The upper range of form slots shares earlier flag table entries. */
    u32 slot = obj->Param3;
    if (slot >= BEAST_OUT_FIRST_REMAPPED_SLOT) {
        slot -= BEAST_OUT_SLOT_REMAP_OFFSET;
    }

    u16 flag_id = byte_80A5FB4[slot];
    if (call_TestEventFlag_battle_beastOutCheckUnlockFlag(flag_id)) {
        return 1;
    }

    obj->Flags = OBJECT_FLAG_ACTIVE;
    call_e_setFlagFromIndexTable(obj);
    obj->Param4 = 0;
    return 0;
}

Next battle_beastOutCheckUnlockFlag(void) {
    R0 = beast_out_check_unlock_flag(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_loadBeastOutFormParams ── */
void set_event_flag_from_index(OverworldMapObject *entry);

/* The table at byte_2000EC0, layout as this function uses it: one byte per Beast
 * Out form in each column, indexed by the object's Param1. */
enum { BEAST_OUT_FORM_COUNT = 4 };

typedef struct {
    u8 pad_00[0x0A];
    u8 Timer[BEAST_OUT_FORM_COUNT];  /* 0x0A */
    u8 Param4[BEAST_OUT_FORM_COUNT]; /* 0x0E: 0 = activate the object and set the form's flag */
    u8 Param3[BEAST_OUT_FORM_COUNT]; /* 0x12 */
} BeastOutFormTable;

/* Load the Beast Out form parameters into the object and copy three saved words
 * into the destination structure. */
void load_beast_out_form_params(OverworldMapObject *object, Rec_load_beast_out_form_params_dest *dest) {
    BeastOutFormTable *table = (BeastOutFormTable *)&byte_2000EC0;
    u32 form = object->Param1;

    object->Timer = table->Timer[form];

    u8 param4 = table->Param4[form];
    object->Param4 = param4;
    if (param4 == 0) {
        object->Flags = OBJECT_FLAG_ACTIVE;
        set_event_flag_from_index(object);
    }

    object->Param3 = table->Param3[form];

    dest->unk_88 = dword_2000F94;
    dest->unk_8C = dword_2000F98;
    dest->unk_90 = dword_2000F9C;
}

/* battle_loadBeastOutFormParams(r5 = object, r6 = destination) */
Next battle_loadBeastOutFormParams(void) {
    load_beast_out_form_params(G(OverworldMapObject, R5), G(Rec_load_beast_out_form_params_dest, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_loadAIDataEntry_80A6014 ── */
/* Byte offsets of the three per-slot AI bytes, counted from the start of the AI table at byte_2000EC0. */
enum {
    AI_SLOT_TIMER_OFFSET = 0x0A,  /* low byte of the object's Timer (word at +0x24) */
    AI_SLOT_PARAM4_OFFSET = 0x0E, /* object Param4 */
    AI_SLOT_PARAM3_OFFSET = 0x12, /* object Param3 */
};

/* Record a battle object's AI data in the shared AI table at byte_2000EC0.
 * Per object slot (index = object Param1):
 *   +0x0A + slot <- low byte of the object's Timer
 *   +0x0E + slot <- object Param4
 *   +0x12 + slot <- object Param3
 * Then three words from the AI data block (+0x88, +0x8C, +0x90) are copied
 * into the table's global words dword_2000F94/F98/F9C. */
void load_ai_data_entry(OverworldMapObject *battleObject, Rec_load_ai_data_entry_aiData *aiData) {
    u8 *ai_table = &byte_2000EC0;
    u32 slot = battleObject->Param1;

    ai_table[AI_SLOT_TIMER_OFFSET + slot] = battleObject->Timer;
    ai_table[AI_SLOT_PARAM4_OFFSET + slot] = battleObject->Param4;
    ai_table[AI_SLOT_PARAM3_OFFSET + slot] = battleObject->Param3;

    dword_2000F94 = aiData->unk_88;
    dword_2000F98 = aiData->unk_8C;
    dword_2000F9C = aiData->unk_90;
}

/* battleObject_loadAIDataEntry_80A6014(r5 = battle object, r6 = AI data); r5 unchanged */
Next battleObject_loadAIDataEntry_80A6014(void) {
    load_ai_data_entry(G(OverworldMapObject, R5), G(Rec_load_ai_data_entry_aiData, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchRunActionByState_80A6A16 ── */
/* The map object's state byte is the byte offset of its handler in the
 * original's three-entry handler table. */
enum {
    STATE_LOAD_SPRITE = 0,
    STATE_RUN_SUBACTIONS = 4,
    STATE_FREE_OBJECT_battleObject_dispatchRunActionByState_80A6A16 = 8
};

void battleObject_loadSprite(OverworldMapObject *obj);
void battleObject_runActionSubroutineDispatch(u32 entry_r5);
UnscalableResult free_map_object_and_return(ObjectHeader *map_object);

/* Run the handler selected by the map object's state byte. Freeing the object
 * also hands back the third value of the free routine through freed_value;
 * the other handlers leave it alone. */
static void battleObject_runActionByState(BattleObject *obj, u32 *freed_value) {
    switch (obj->CurState) {
    case STATE_LOAD_SPRITE:
        battleObject_loadSprite((OverworldMapObject *)obj);
        break;
    case STATE_RUN_SUBACTIONS:
        battleObject_runActionSubroutineDispatch((uintptr_t)obj);
        break;
    case STATE_FREE_OBJECT_battleObject_dispatchRunActionByState_80A6A16:
        *freed_value = free_map_object_and_return((ObjectHeader *)obj).flag_word;
        break;
    default:
        break; /* past the handler table: never happens */
    }
}

/* battleObject_dispatchRunActionByState_80A6A16 (080A6A16):
 * takes the map object in r5 and returns to the caller. */
Next battleObject_dispatchRunActionByState_80A6A16(void) {
    battleObject_runActionByState(G(BattleObject, R5), &R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_subactionLoadSprite ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
struct AnimPtrResult set_anim_ptr_from_id(BattleObject *object, u32 slot_id);
void battleObject_runActionSubroutineDispatch(u32 entry_r5);

enum {
    MAP_OBJECT_SPRITE_LOAD_FLAGS = 0x80,
    /* second state byte once the sprite is set up (an overworld map object, so not the NPC state name) */
    MAP_OBJECT_STATE_SPRITE_LOADED = 4,
    /* slot id whose animation pointer is set; the action script runner is entered with it too */
    MAP_OBJECT_ANIM_PTR_SLOT = 0x24,
};

/* What the sprite setup leaves for the action script handlers. */
typedef struct {
    u32 spriteFlags;      /* new sprite flags, with the shadow removed */
    u32 *animPtrTable;    /* table the animation pointer was taken from */
    u32 paletteAddress;   /* palette table pointer from the animation load */
    ObjectSprite *sprite; /* the object's sprite block */
} MapObjectSpriteSetup;

/* Marks the object active and visible, loads its sprite and animation data from
 * its parameters, removes the shadow and sets its animation pointer. */
static MapObjectSpriteSetup battleObject_setUpSprite(OverworldMapObject *obj) {
    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(MAP_OBJECT_SPRITE_LOAD_FLAGS, obj->Param2, obj->Param3, (ObjectHeader *)obj);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, obj->Param4);
    AnimLoadResult anim = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    SpriteNoShadowResult noShadow = set_sprite_no_shadow((ObjectHeader *)obj);
    obj->CurState = MAP_OBJECT_STATE_SPRITE_LOADED;

    struct AnimPtrResult animPtr = set_anim_ptr_from_id((BattleObject *)obj, MAP_OBJECT_ANIM_PTR_SLOT);

    return (MapObjectSpriteSetup){noShadow.flags, animPtr.table, anim.sum, noShadow.sprite};
}

/* battleObject_subactionLoadSprite: 080A6A34-080A6A62 THUMB, bn6f asm29.s:2969
 * Sets up the object's sprite, then runs the action-subroutine dispatch. */
void battleObject_loadSprite(OverworldMapObject *obj) {
    battleObject_setUpSprite(obj);
    battleObject_runActionSubroutineDispatch((uintptr_t)obj);
}

/* battleObject_subactionLoadSprite(r5 = battle object) */
Next battleObject_subactionLoadSprite(void) {
    MapObjectSpriteSetup setup = battleObject_setUpSprite(G(OverworldMapObject, R5));
    R0 = setup.spriteFlags; /* the script handlers read what the setup leaves behind */
    R1 = (u32)(uintptr_t)setup.animPtrTable;
    R2 = setup.paletteAddress;
    R3 = (u32)(uintptr_t)setup.sprite;
    R6 = MAP_OBJECT_ANIM_PTR_SLOT;
    battleObject_runActionSubroutineDispatch(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runActionSubroutineDispatch_80A6A62 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_getFromListPair_80A6E78 has no typed C interface yet */
static inline u16 *call_battleObject_getFromListPair_80A6E78_battleObject_runActionSubroutineDispatch_80A6A62(u32 r5,
                                                                                                              u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_getFromListPair_80A6E78);
    return G(u16, R0);
}

typedef struct {
    u32 zCoord, heldZWord, object, scratchA, scratchB, scratchC, scratchD, toolkit, scratchE, scratchF;
} call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62
call_checkZCoordModifiers_8031612_battleObject_runActionSubroutineDispatch_80A6A62(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62){
        R0, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 spritePriority, heldZWord;
    Rec_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62_object *object;
    u32 scratchA, scratchB, scratchC, scratchD, toolkit, scratchE, scratchF;
} call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62
call_applyLayerEffectToOWObject_8035694_battleObject_runActionSubroutineDispatch_80A6A62(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62){
        R0,
        R4,
        G(Rec_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62_object, R5),
        R6,
        R7,
        R8,
        R9,
        R10,
        R11,
        R12};
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_battleObject_runActionSubroutineDispatch_80A6A62(
    u32 r0, Rec_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62_object *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline void call_sprite_update_battleObject_runActionSubroutineDispatch_80A6A62(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
}

/* battleObject_runActionSubroutineDispatch_80A6A62 (080A6A62-080A6B08, THUMB, bn6f asm29.s:2994)
 *
 * Runs the battle object's action handlers from two action lists, then applies the Z-coordinate
 * modifiers and the layer effect to its position word (+0x14) and refreshes its sprite.
 *
 * The jump-table handlers run on the live guest registers and may change r4-r7 (the list state)
 * and r5 (the object). Later list steps and the final stores read those values back, so the code
 * uses the guest registers directly (register form) instead of copying them into locals.
 */

/* Calls the handler at address r0 with r1 = the jump table (mov lr, pc; bx r0).
 * Returns the Z flag the handler leaves, which decides whether the list walk continues. */
static bool call_action_handler_battleObject_runActionSubroutineDispatch_80A6A62(
    u32 r0, u32 r1) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = r0;
    R1 = r1;
    GUEST_CALL_ADDR(r0);
    return ZERO_FLAG();
}

/* Handler address for a list entry: its first halfword is a byte offset into the jump table. */
static u32 action_handler_for(u16 *entry) {
    return JumpTable_80A6ABC[(*entry) / sizeof(*JumpTable_80A6ABC)];
}

/* First list (r4 = 9, r6 = 0x24, r7 = 0x3C): keep running handlers while Z stays clear.
 * register form: the list state (r4, r6, r7) and the object (r5) are guest registers that the
 * handlers change, and each step reads them as the previous handler left them. */
static void run_first_action_list(void) {
    bool z;
    R4 = 9;
    R6 = 0x24;
    R7 = 0x3C;
    do {
        u16 *entry = call_battleObject_getFromListPair_80A6E78_battleObject_runActionSubroutineDispatch_80A6A62(R5, R6);
        z = call_action_handler_battleObject_runActionSubroutineDispatch_80A6A62(action_handler_for(entry),
                                                                                 A_JumpTable_80A6ABC);
    } while (!z);
}

/* Second list (r4 = 0xA, r6 = 0x28, r7 = 0x3E): stop at an empty entry or when Z is set.
 * register form: same guest-register list state as the first list. */
static void run_second_action_list(void) {
    R4 = 0xA;
    R6 = 0x28;
    R7 = 0x3E;
    for (;;) {
        u16 *entry = call_battleObject_getFromListPair_80A6E78_battleObject_runActionSubroutineDispatch_80A6A62(R5, R6);
        if (entry == 0) {
            return;
        }
        if (call_action_handler_battleObject_runActionSubroutineDispatch_80A6A62(action_handler_for(entry),
                                                                                 A_JumpTable_80A6ABC)) {
            return;
        }
    }
}

/* Applies the Z-coordinate modifiers and the layer effect to the object's Z word, then
 * refreshes its sprite. The object is read after the lists, since handlers may change it.
 * register form: no C form exists. The old Z word must be live in r4 while the two callees run
 * (their wrappers cannot pass it) and may be left in r4 for the caller, and the handlers can
 * replace the object in r5. A void(void) function with only C values cannot carry either one. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void battleObject_runActionSubroutineDispatch(u32 entry_r5) {
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    run_first_action_list();
    run_second_action_list();

    R4 = LD32(R5 + 0x14); /* object's Z position word, held across the callees */
    call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62 height =
        call_checkZCoordModifiers_8031612_battleObject_runActionSubroutineDispatch_80A6A62(R5 +
                                                                                           0xC); /* +0xC: position */
    ST32(height.object + 0x14, height.zCoord << 16); /* temporary Z for the layer check */

    call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62 layer =
        call_applyLayerEffectToOWObject_8035694_battleObject_runActionSubroutineDispatch_80A6A62(
            height.object + 0xC);                               /* +0xC: position */
    ST32((u32)(uintptr_t)layer.object + 0x14, layer.heldZWord); /* restore the Z position word */

    call_sprite_setPriority_8002E14_battleObject_runActionSubroutineDispatch_80A6A62(layer.spritePriority,
                                                                                     layer.object);
    call_sprite_update_battleObject_runActionSubroutineDispatch_80A6A62(R5);
}

Next battleObject_runActionSubroutineDispatch_80A6A62(void) {
    battleObject_runActionSubroutineDispatch(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_freeMapObject_80A6B08 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release the battle object's overworld map object. The result is whatever
 * the release leaves behind, which is passed back to the caller. */
UnscalableResult free_map_object_and_return(ObjectHeader *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject(map_object);
}

Next battleObject_freeMapObject_80A6B08(void) {
    UnscalableResult result = free_map_object_and_return(G(ObjectHeader, R5));
    R2 = result.flag_word;
    R3 = result.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battleObject_sineEaseMoveStep ── */
u32 add_to_word(u32 *word, u32 addend);

enum {
    SINE_FULL_TIME = 0x4000, /* the move timer starts at (roughly) this value */
    SINE_TABLE_TOP = 0x40    /* sine table index is SINE_TABLE_TOP - timer / 256 */
};

/* One entry of a list of moves, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    s16 TargetX; /* destination in whole units */
    s16 TargetY;
    s16 TargetZ;
    u16 Speed; /* timer progress is SINE_FULL_TIME / Speed per frame */
} SineMoveEntry;

/* Eased displacement along one axis: the distance to the target (in 1/256 units)
 * scaled by the sine table value. */
static u32 eased_offset(s32 target, u32 start, s32 sine) {
    u32 distance = (s32)(target - start) >> 8;
    return distance * sine;
}

/* First frame of a move: mark it active, record the destination from the
 * current list entry, and set up the timer. */
static void begin_sine_move(u8 *active, OverworldMapObject *obj, const SineMoveEntry *const *cursor, u16 *timer) {
    *active = 1;

    const SineMoveEntry *entry = *cursor;
    obj->TargetX = entry->TargetX << 16;
    obj->TargetY = entry->TargetY << 16;
    obj->TargetZ = entry->TargetZ << 16;

    u16 speed = entry->Speed;
    *timer = speed; /* provisional; replaced below */

    BiosDivision per_frame = bios_divide(SINE_FULL_TIME, speed);
    obj->ExtraWord38 = per_frame.quotient; /* timer progress per frame */
    *timer = SINE_FULL_TIME - per_frame.remainder;

    /* the move starts from wherever the object is now */
    obj->ExtraWord2c = obj->X;
    obj->ExtraWord30 = obj->Y;
    obj->ExtraWord34 = obj->Z;
}

/* One frame of the sine-eased move of `obj`. The active flag and the timer live
 * in the object at caller-chosen places, as does the cursor into the move list.
 * Returns 0 while the move runs, 1 on the frame it ends. */
static u32 sine_ease_move_step(u32 flag_offset, OverworldMapObject *obj, u32 cursor_offset, u32 timer_offset) {
    u8 *active = (u8 *)obj + flag_offset;
    u16 *timer = (u16 *)((u8 *)obj + timer_offset);
    const SineMoveEntry **cursor = (const SineMoveEntry **)((u8 *)obj + cursor_offset);

    if (*active == 0) {
        begin_sine_move(active, obj, cursor, timer);
    }

    u16 time_left = *timer;
    u32 step = obj->ExtraWord38;

    if (time_left > (s32)step) {
        /* still moving: count the timer down and place the object on the curve */
        u32 remaining = time_left - step;
        *timer = remaining;

        s32 sine = (s16)math_sinTable[SINE_TABLE_TOP - (remaining >> 8)];

        u32 start_x = obj->ExtraWord2c;
        u32 start_y = obj->ExtraWord30;
        u32 start_z = obj->ExtraWord34;
        u32 dx = eased_offset(obj->TargetX, start_x, sine);
        u32 dy = eased_offset(obj->TargetY, start_y, sine);
        u32 dz = eased_offset(obj->TargetZ, start_z, sine);
        obj->X = start_x + dx;
        obj->Y = start_y + dy;
        obj->Z = start_z + dz;
        return 0;
    }

    /* finished: snap to the target, clear the active flag and timer, then
     * advance the cursor to the next list entry */
    obj->X = obj->TargetX;
    obj->Y = obj->TargetY;
    obj->Z = obj->TargetZ;
    *active = 0;
    *timer = 0;

    add_to_word((u32 *)cursor, sizeof(SineMoveEntry));
    return 1;
}

/* sine-eased move step: r4 = active-flag offset, r5 = object,
 * r6 = list cursor offset, r7 = timer offset */
Next battleObject_sineEaseMoveStep(void) {
    R0 = sine_ease_move_step(R4, G(OverworldMapObject, R5), R6, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateHopToListEntry_80A6BD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_start_hop_entry *call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(OverworldMapObject *listBase,
                                                                                         u32 pairOffset) {
    return G(Rec_start_hop_entry, battleObject_loadListPairEntry(listBase, pairOffset));
}

enum {
    HOP_TIMER_FULL = 0x4000, /* the countdown runs from here to 0 over one hop */
    HOP_LIST_ENTRY_SIZE = 10 /* bytes per entry of the hop list */
};

/* Load the current list entry (target x/y, z acceleration, duration in frames)
 * and set up the per-frame velocities and countdown for the hop. */
static void start_hop(OverworldMapObject *obj, u32 listOffset, u32 timerOffset) {
    Rec_start_hop_entry *entry;
    u16 *countdown;
    s32 frames, step, remainder;

    entry = call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(obj, listOffset);
    obj->TargetX = entry->unk_02 << 16; /* target x */
    obj->TargetY = entry->unk_04 << 16; /* target y */
    obj->TargetZ = entry->unk_06 << 14; /* z acceleration */

    /* countdown step per frame; the start value is trimmed by the division remainder */
    frames = entry->unk_08;
    countdown = (u16 *)((u8 *)obj + timerOffset); /* the caller chooses where the countdown lives */
    *countdown = frames;
    step = bios_divide(HOP_TIMER_FULL, frames).quotient;
    obj->ExtraWord38 = step;
    remainder = HOP_TIMER_FULL - step * frames;
    *countdown = HOP_TIMER_FULL - remainder;
    obj->ExtraWord34 = 0; /* z velocity */

    /* x velocity */
    entry = call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(obj, listOffset);
    frames = entry->unk_08;
    obj->ExtraWord2c = bios_divide(obj->TargetX - obj->X, frames).quotient;

    /* y velocity */
    entry = call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(obj, listOffset);
    frames = entry->unk_08;
    obj->ExtraWord30 = bios_divide(obj->TargetY - obj->Y, frames).quotient;
}

/* Advance the object's hop by one frame, starting it first if needed.
 * Returns true on the frame it lands (and moves on to the next list entry). */
static bool update_hop(OverworldMapObject *obj, u32 listOffset, u32 stateOffset, u32 timerOffset) {
    u8 *started = (u8 *)obj + stateOffset; /* the caller chooses where the "hop started" byte lives */
    u16 *countdown;
    s32 timer, step;

    if (*started == 0) {
        *started = 1;
        start_hop(obj, listOffset, timerOffset);
    }

    countdown = (u16 *)((u8 *)obj + timerOffset);
    timer = *countdown;
    step = obj->ExtraWord38;

    if (timer > step) {
        /* still in the air (the original also does an unused sine table lookup here) */
        *countdown = timer - step;
        obj->X = obj->X + obj->ExtraWord2c;                 /* x */
        obj->Y = obj->Y + obj->ExtraWord30;                 /* y */
        obj->Z = obj->ExtraWord34 + obj->Z;                 /* z */
        obj->ExtraWord34 = obj->ExtraWord34 + obj->TargetZ; /* z velocity */
        return false;
    }

    /* landing: snap x/y to the target and apply the last z step */
    {
        u32 targetX = obj->TargetX;
        u32 targetY = obj->TargetY;
        obj->X = targetX;
        obj->Y = targetY;
    }
    obj->Z = obj->ExtraWord34 + obj->Z;
    *started = 0;
    *countdown = 0;
    /* step past this list entry */
    add_to_word((u32 *)((u8 *)obj + listOffset), HOP_LIST_ENTRY_SIZE);
    return true;
}

/* battleObject_updateHopToListEntry_80A6BD8(r4 = state byte offset, r5 = object, r6 = list, r7 = timer offset) -> nz */
Next battleObject_updateHopToListEntry_80A6BD8(void) {
    bool landed = update_hop(G(OverworldMapObject, R5), R6, R4, R7);
    SET_FLAGS_NZ((u32)landed);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickListEntryWait_80A6CA4 ── */
enum {
    LIST_ENTRY_SIZE = 4 /* bytes the list position advances per entry */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_tick_list_entry_wait_entry *call_battleObject_getFromListPair_80A6E78_sub_80A6CA4(
    OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_tick_list_entry_wait_entry, battleObject_loadListPairEntry(listBase, pairOffset));
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6CA4(u32 addend, OverworldMapObject *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

/* One frame of a timed wait. `owner` holds a "timer running" byte at startedOffset and a
 * halfword countdown at timerOffset. The duration is the halfword at +2 of the current
 * list entry. Returns 1 once the wait has expired (after resetting the timer and advancing
 * the list position by one entry), else 0. */
static u32 tick_list_entry_wait(u32 startedOffset, OverworldMapObject *owner, u32 listSelector, u32 timerOffset) {
    u8 *ownerBytes = (u8 *)owner;
    u8 *started = &ownerBytes[startedOffset];
    u16 *timer = (u16 *)&ownerBytes[timerOffset];

    /* first frame of the wait: load the duration */
    if (*started == 0) {
        *started = 1;
        Rec_tick_list_entry_wait_entry *entry =
            call_battleObject_getFromListPair_80A6E78_sub_80A6CA4(owner, listSelector);
        *timer = entry->unk_02;
    }

    if ((*timer)-- != 0) {
        return 0;
    }

    /* expired: clear the timer state and move on to the next entry */
    *started = 0;
    *timer = 0;
    call_addToWordAt_80A6E70_sub_80A6CA4(LIST_ENTRY_SIZE, owner, listSelector);
    return 1;
}

/* battleObject_tickListEntryWait_80A6CA4(r4 = started-byte offset, r5 = owner, r6 = list selector,
 * r7 = timer offset) -> Z clear when the wait is over */
Next battleObject_tickListEntryWait_80A6CA4(void) {
    u32 expired = tick_list_entry_wait(R4, G(OverworldMapObject, R5), R6, R7);
    SET_FLAGS_NZ(expired);
    RETURN_TO_CALLER();
}

/* ── battleObject_copyPositionToStruct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_copy_position_to_struct_obj *call_battleObject_getFromListPair_80A6E78(OverworldMapObject *listBase,
                                                                                         u32 pairOffset) {
    return G(Rec_copy_position_to_struct_obj, battleObject_loadListPairEntry(listBase, pairOffset));
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70(u32 addend, OverworldMapObject *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

enum {
    POSITION_ENTRY_SIZE = 8 /* bytes per position entry in the list */
};

/* Copies the three signed 16-bit coordinates of the current list entry into the
 * object's X, Y and Z as 16.16 fixed-point values, then advances the list
 * cursor past that entry. */
static void copy_position_to_struct(OverworldMapObject *dst, u32 pairArg) {
    Rec_copy_position_to_struct_obj *obj = call_battleObject_getFromListPair_80A6E78(dst, pairArg);

    dst->X = obj->unk_02 << 16;
    dst->Y = obj->unk_04 << 16;
    dst->Z = obj->unk_06 << 16;

    call_addToWordAt_80A6E70(POSITION_ENTRY_SIZE, dst, pairArg);
}

/* battleObject_copyPositionToStruct: 080A6CD4-080A6CFC THUMB
 * inputs: r5 (destination struct), r6 (pair argument), lr
 * outputs: nz (set from the constant 1 the original returns in r0) */
Next battleObject_copyPositionToStruct(void) {
    copy_position_to_struct(G(OverworldMapObject, R5), R6);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_spawnCurNaviNpc ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_ow_spawnCurNaviNpc(void) {
    return read_cur_pet_navi().navi;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_ow_spawnCurNaviNpc(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_spawnCurNaviNpc(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_ow_spawnCurNaviNpc(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

ShadowClearResult clear_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_removeShadow calls its typed function clear_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_removeShadow_ow_spawnCurNaviNpc(ObjectHeader *object) {
    clear_shadow_flags(object);
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} call_ReadOWPlayerObjectCoords_result_ow_spawnCurNaviNpc;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_ow_spawnCurNaviNpc call_ReadOWPlayerObjectCoords_ow_spawnCurNaviNpc(
    void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_ow_spawnCurNaviNpc){result.x, result.y, result.z};
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_ow_spawnCurNaviNpc(u32 addend, ObjectHeader *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

enum {
    NAVI_SPRITE_LOAD_FLAGS = 0x80,
    NAVI_SPRITE_CATEGORY = 0x18,
    NAVI_NPC_WORD_ADVANCE = 2, /* added to the object's word at the caller's offset */
};

/* Spawn the NPC of the current PET Navi where the overworld player stands.
 * npc is the object being set up; wordOffset selects the word of that object
 * which is advanced at the end (addToWordAt_80A6E70). Always returns 1. */
static u32 spawn_cur_navi_npc(OverworldMapObject *npc, u32 wordOffset) {
    u32 navi = call_GetCurPETNavi_ow_spawnCurNaviNpc();
    u32 spriteIndex = PETNaviToNPCSpriteTable[navi];
    ObjectHeader *header = (ObjectHeader *)npc;

    /* load the Navi's overworld sprite: first animation set up, no shadow */
    call_sprite_load_ow_spawnCurNaviNpc(NAVI_SPRITE_LOAD_FLAGS, NAVI_SPRITE_CATEGORY, spriteIndex, header);
    call_sprite_setAnimation_ow_spawnCurNaviNpc(1, header);
    call_sprite_loadAnimationData_ow_spawnCurNaviNpc(header);
    call_sprite_removeShadow_ow_spawnCurNaviNpc(header);

    /* place it on the player */
    call_ReadOWPlayerObjectCoords_result_ow_spawnCurNaviNpc player = call_ReadOWPlayerObjectCoords_ow_spawnCurNaviNpc();
    npc->X = player.x;
    npc->Y = player.y;
    npc->Z = player.z;

    call_addToWordAt_80A6E70_ow_spawnCurNaviNpc(NAVI_NPC_WORD_ADVANCE, header, wordOffset);
    return 1;
}

/* ow_spawnCurNaviNpc(r5 = NPC object, r6 = word offset) -> nz */
Next ow_spawnCurNaviNpc(void) {
    R0 = spawn_cur_navi_npc(G(OverworldMapObject, R5), R6);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_actionSetSpriteAnimPtr_80A6D38 ── */
struct AnimPtrResult set_anim_ptr_from_id(BattleObject *object, u32 slot_id);

/* Results of the set-animation sub-action. */
typedef struct {
    u32 status;     /* always 1 */
    u32 flag_probe; /* the lookup's value that determines the carry and overflow flags */
} SetAnimResult;

/* Object sub-action: point the object's sprite at the animation selected by the id, then report 1. */
static SetAnimResult set_anim_and_return_one(BattleObject *object, u32 slot_id) {
    struct AnimPtrResult anim = set_anim_ptr_from_id(object, slot_id);
    SetAnimResult result;

    result.status = 1;
    result.flag_probe = anim.flag_probe;
    return result;
}

Next battleObject_actionSetSpriteAnimPtr_80A6D38(void) {
    SetAnimResult result = set_anim_and_return_one(G(BattleObject, R5), R6);
    R0 = result.status;
    SET_FLAGS_ADD(result.flag_probe, 1); /* C, V */
    SET_FLAGS_NZ(R0);                    /* N, Z */
    RETURN_TO_CALLER();
}

/* ── battleObject_playAnimFromListPair_80A6D42 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_play_anim_from_list_pair_battle_object *
call_battleObject_getFromListPair_80A6E78_battleObject_playAnimFromListPair_80A6D42(ObjectHeader *listBase,
                                                                                    u32 pairOffset) {
    return G(Rec_play_anim_from_list_pair_battle_object,
             battleObject_loadListPairEntry((OverworldMapObject *)listBase, pairOffset));
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_playAnimFromListPair_80A6D42(u32 animationIndex,
                                                                                      ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline u32 call_addToWordAt_80A6E70_battleObject_playAnimFromListPair_80A6D42(u32 addend, u32 r5, u32 r6) {
    return add_to_word(G(u32, r5 + r6), addend);
}

enum {
    COUNTER_STEP = 4 /* amount the object's counter word advances per call */
};

typedef struct {
    u32 success;     /* always 1 */
    u32 counter;     /* the advanced counter word */
    u32 palette_sum; /* palette table pointer left by the animation loader */
    u32 subframe;    /* current sub-frame header pointer from the animation loader */
} play_anim_from_list_pair_result;

/* Look up the battle object entry in the list pair, start the animation it names
 * on the object, load the animation data, then advance the counter word found
 * counter_offset bytes into the object. */
static play_anim_from_list_pair_result play_anim_from_list_pair(ObjectHeader *object, u32 counter_offset) {
    Rec_play_anim_from_list_pair_battle_object *entry =
        call_battleObject_getFromListPair_80A6E78_battleObject_playAnimFromListPair_80A6D42(object, counter_offset);
    u16 anim_id = entry->unk_02;

    call_sprite_setAnimation_battleObject_playAnimFromListPair_80A6D42(anim_id, object);

    AnimLoadResult loaded = load_sprite_animation_data_sprite_loadAnimationData(object);
    u32 counter = call_addToWordAt_80A6E70_battleObject_playAnimFromListPair_80A6D42(COUNTER_STEP, (uintptr_t)object,
                                                                                     counter_offset);

    return (play_anim_from_list_pair_result){1, counter, loaded.sum, loaded.subframe};
}

Next battleObject_playAnimFromListPair_80A6D42(void) {
    play_anim_from_list_pair_result result = play_anim_from_list_pair(G(ObjectHeader, R5), R6);
    R0 = result.success;
    R2 = result.palette_sum;
    R3 = result.subframe;
    SET_FLAGS_ADD(result.counter - COUNTER_STEP, COUNTER_STEP); /* C and V of the callee's add */
    SET_FLAGS_NZ(R0);                                           /* mov r0, #1 */
    RETURN_TO_CALLER();
}

/* ── sprite_setupScalableObjectScale ── */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline BattleObject *call_battleObject_getFromListPair_80A6E78_sprite_setupScalableObjectScale(
    OverworldMapObject *r5, u32 r6) {
    u32 result = battleObject_loadListPairEntry(r5, r6);
    return G(BattleObject, result);
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sprite_setupScalableObjectScale(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

ActorSlotResult sprite_make_scalable(ObjectHeader *object, u32 entry_word);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);

enum {
    SCALABLE_AFFINE_TAG = 0,
    SCALE_ENTRY_SIZE = 6 /* bytes the list-pair word advances once the scale has been applied */
};

/* Make the object's sprite scalable, apply the initial scale stored in its
 * list-pair entry, then step the list-pair word past that entry.
 * Always returns 1, which the callers test through the flags. */
static u32 setup_scalable_object_scale(ObjectHeader *object, OverworldMapObject *object_addr, u32 pair_offset) {
    sprite_make_scalable(object, 0);

    BattleObject *scale_entry =
        call_battleObject_getFromListPair_80A6E78_sprite_setupScalableObjectScale(object_addr, pair_offset);
    u32 scale_y = scale_entry->Param1;
    u32 scale_x = scale_entry->Type;

    apply_scale_parameters(SCALABLE_AFFINE_TAG, scale_x, scale_y, object);

    call_addToWordAt_80A6E70_sprite_setupScalableObjectScale(SCALE_ENTRY_SIZE, (uintptr_t)object_addr, pair_offset);

    return 1;
}

/* sprite_setupScalableObjectScale(r5 = object, r6 = list-pair offset) -> nz, r5 */
Next sprite_setupScalableObjectScale(void) {
    u32 object_addr = R5;
    R0 = setup_scalable_object_scale(G(ObjectHeader, object_addr), G(OverworldMapObject, object_addr), R6);
    R5 = object_addr;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_unscaleSpriteAndAdvance_80A6D7A ── */
/* The sprite is made unscalable, then the chosen counter word moves on by this much. */
enum { UNSCALE_ADVANCE_AMOUNT = 2 };

UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);
u32 add_to_word(u32 *word, u32 addend);

/* Make the object's sprite unscalable, then add UNSCALE_ADVANCE_AMOUNT to the counter word
 * that lies word_offset bytes into the object.
 * Returns 1; callers branch on the flags this value leaves. */
static u32 make_unscalable_and_advance(OverworldMapObject *object, u32 word_offset, u32 pass_through) {
    sprite_makeUnscalable_body((ObjectHeader *)object, pass_through);
    /* the caller chooses which word of the object is the counter */
    add_to_word((u32 *)((u8 *)object + word_offset), UNSCALE_ADVANCE_AMOUNT);
    return 1;
}

/* battleObject_unscaleSpriteAndAdvance_80A6D7A(object, word offset) -> nz */
Next battleObject_unscaleSpriteAndAdvance_80A6D7A(void) {
    u32 result = make_unscalable_and_advance(G(OverworldMapObject, R5), R6, R2);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── battleObject_loadListEntryScript_80A6D8A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_load_list_entry_script_entry *call_battleObject_getFromListPair_80A6E78_sub_80A6D8A(
    OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_load_list_entry_script_entry, battleObject_loadListPairEntry(listBase, pairOffset));
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6D8A(u32 addend, OverworldMapObject *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

enum {
    LIST_ENTRY_BYTES = 4 /* the list position advances by one word per entry */
};

/* Load the script for the current entry of the list pair: store the entry's id
 * and the matching script pointer in the state block, then advance the list
 * position by one word. Always returns 1 (callers branch on it being nonzero). */
static u32 load_list_entry_script(OverworldMapObject *state, u32 lists) {
    Rec_load_list_entry_script_entry *entry = call_battleObject_getFromListPair_80A6E78_sub_80A6D8A(state, lists);
    u32 script_id = entry->unk_02;

    state->Param2 = script_id; /* only the low byte of the id is kept */
    /* the table index uses the full halfword id */
    state->ExtraWord28 = off_80A619C[script_id];

    call_addToWordAt_80A6E70_sub_80A6D8A(LIST_ENTRY_BYTES, state, lists);
    return 1;
}

/* battleObject_loadListEntryScript_80A6D8A(state block, list pair) -> nz */
Next battleObject_loadListEntryScript_80A6D8A(void) {
    u32 loaded = load_list_entry_script(G(OverworldMapObject, R5), R6);
    SET_FLAGS_NZ(loaded);
    RETURN_TO_CALLER();
}

/* ── battleObject_resetActionStateForKind_80A6DAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6DAC(u32 addend, OverworldMapObject *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

/* Addend that the object-kind 0x24 path adds to its word. */
enum { WORD_ADDEND_FOR_KIND_24 = 2 };

/* The one object kind that gets the extra word add. */
enum { KIND_WITH_WORD_ADD = 0x24 };

/* Reset the object's Param2 byte and NameIDAndChip word. For KIND_WITH_WORD_ADD,
 * also add WORD_ADDEND_FOR_KIND_24 to the word at the object's address.
 * Returns true if that was done. */
static bool reset_object_and_add_for_kind_24(BattleObject *object, OverworldMapObject *object_addr, u32 kind) {
    object->Param2 = 0;
    object->NameIDAndChip = 0;

    /* only this object kind gets the extra word add */
    if (kind != KIND_WITH_WORD_ADD) {
        return false;
    }

    call_addToWordAt_80A6E70_sub_80A6DAC(WORD_ADDEND_FOR_KIND_24, object_addr, kind);
    return true;
}

/* battleObject_resetActionStateForKind_80A6DAC(r5 = object, r6 = kind) -> Z clear if the add was done */
Next battleObject_resetActionStateForKind_80A6DAC(void) {
    u32 added = reset_object_and_add_for_kind_24(G(BattleObject, R5), G(OverworldMapObject, R5), R6);
    SET_FLAGS_NZ(added);
    RETURN_TO_CALLER();
}

/* ── battleObject_setAlphaAndAdvanceStep_80A6DC6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_battleObject_setAlphaAndAdvanceStep_battleObject *
call_battleObject_getFromListPair_80A6E78_battleObject_setAlphaAndAdvanceStep_80A6DC6(OverworldMapObject *listBase,
                                                                                      u32 pairOffset) {
    return G(Rec_battleObject_setAlphaAndAdvanceStep_battleObject,
             battleObject_loadListPairEntry(listBase, pairOffset));
}

SpriteAlphaResult_sprite_setAlpha blend_sprite_alpha(u32 alpha_level, ObjectHeader *object);
/* generated wrapper: sprite_setAlpha_8002c7a calls its typed function set_sprite_alpha_blend directly (C values, no guest registers) */
static inline void call_sprite_setAlpha_8002c7a(u32 alpha_level, ObjectHeader *object, u32 *blend_sprite_alpha_value) {
    *blend_sprite_alpha_value = blend_sprite_alpha(alpha_level, object).blendBlock;
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline u32 call_addToWordAt_80A6E70_battleObject_setAlphaAndAdvanceStep_80A6DC6(u32 addend,
                                                                                       OverworldMapObject *r5, u32 r6) {
    return add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

enum {
    STEP_WORD_ADVANCE = 4 /* amount added to the object's step word per call */
};

/* Look up the battle object from the list pair, apply the alpha value stored at
 * its +2 field to the object's sprite, then advance the object's step word.
 * Returns the advanced step word.
 * blend_sprite_alpha_value is set from the last set_sprite_alpha_blend call. */
static u32 battleObject_setAlphaAndAdvanceStep(OverworldMapObject *listPairA, u32 listPairB,
                                               u32 *blend_sprite_alpha_value) {
    Rec_battleObject_setAlphaAndAdvanceStep_battleObject *battleObject =
        call_battleObject_getFromListPair_80A6E78_battleObject_setAlphaAndAdvanceStep_80A6DC6(listPairA, listPairB);
    u16 alpha = battleObject->unk_02;
    call_sprite_setAlpha_8002c7a(alpha, (ObjectHeader *)listPairA, blend_sprite_alpha_value);
    return call_addToWordAt_80A6E70_battleObject_setAlphaAndAdvanceStep_80A6DC6(STEP_WORD_ADVANCE, listPairA,
                                                                                listPairB);
}

/* battleObject_setAlphaAndAdvanceStep_80A6DC6(r5, r6) -> r0 = 1, r1 = new step word,
 * C/V from the step addition */
Next battleObject_setAlphaAndAdvanceStep_80A6DC6(void) {
    R1 = battleObject_setAlphaAndAdvanceStep(G(OverworldMapObject, R5), R6, &R3);
    R0 = 1;
    SET_FLAGS_ADD(R1 - STEP_WORD_ADVANCE, STEP_WORD_ADVANCE);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearAlphaAndAdvanceStep_80A6DDC ── */
SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
u32 add_to_word(u32 *word, u32 addend);

enum {
    STEP_ADVANCE = 2, /* amount added to the step counter to reach the next step */
};

typedef struct {
    u32 step_word; /* the step counter word after advancing */
    u32 sprite;    /* address of the object's sprite block */
} ClearAlphaStepResult;

/* battleObject_clearAlphaAndAdvanceStep_80A6DDC (080A6DDC):
 * Clears the object's alpha blending, then adds 2 to the word holding the
 * object's step counter (at step_offset bytes into the object), which advances
 * it to the next step. */
static ClearAlphaStepResult battleObject_clearAlphaAndAdvanceStep(ObjectHeader *object, u32 object_addr,
                                                                  u32 step_offset) {
    ClearAlphaStepResult result;

    result.sprite = disable_sprite_alpha(object, object_addr).sprite;
    result.step_word = add_to_word((u32 *)((u8 *)object + step_offset), STEP_ADVANCE);
    return result;
}

Next battleObject_clearAlphaAndAdvanceStep_80A6DDC(void) {
    ClearAlphaStepResult res = battleObject_clearAlphaAndAdvanceStep(G(ObjectHeader, R5), R5, R6);
    R1 = res.step_word;
    R3 = res.sprite;
    SET_FLAGS_ADD(R1 - STEP_ADVANCE, STEP_ADVANCE); /* C/V from advancing the step */
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── battleObject_setStateByteAndAdvance_80A6DEC ── */
enum {
    OBJECT_FLAGS_ACTIVE_VISIBLE = 3,                             /* header flags stored into the object */
    STEP_ADVANCE_battleObject_setStateByteAndAdvance_80A6DEC = 2 /* amount added to the object's step word */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline u32 call_addToWordAt_80A6E70_battleObject_setStateByteAndAdvance_80A6DEC(u32 addend,
                                                                                       OverworldMapObject *r5, u32 r6) {
    return add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

/* battleObject_setStateByteAndAdvance_80A6DEC: stores 3 into the object's first header byte,
 * then adds 2 to the word at the given offset within the object and hands the new word back
 * through advanced_word. Returns 1. */
static u32 set_state_byte_and_advance(OverworldMapObject *obj, u32 word_offset, u32 *advanced_word) {
    obj->Flags = OBJECT_FLAGS_ACTIVE_VISIBLE;
    *advanced_word = call_addToWordAt_80A6E70_battleObject_setStateByteAndAdvance_80A6DEC(
        STEP_ADVANCE_battleObject_setStateByteAndAdvance_80A6DEC, obj, word_offset);
    return 1;
}

Next battleObject_setStateByteAndAdvance_80A6DEC(void) {
    u32 advanced_word;
    R0 = set_state_byte_and_advance(G(OverworldMapObject, R5), R6, &advanced_word);
    SET_FLAGS_ADD(advanced_word - STEP_ADVANCE_battleObject_setStateByteAndAdvance_80A6DEC,
                  STEP_ADVANCE_battleObject_setStateByteAndAdvance_80A6DEC);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_actionSetByte0AndAdd2_80A6DFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6DFC(u32 addend, ObjectHeader *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

enum { ACTION_WORD_INCREMENT = 2 };

/* Activate the object and advance the selected action word. */
static u32 set_state_and_add_two(ObjectHeader *obj, u32 wordOffset) {
    obj->Flags = OBJECT_FLAG_ACTIVE;
    call_addToWordAt_80A6E70_sub_80A6DFC(ACTION_WORD_INCREMENT, obj, wordOffset);
    return 1;
}

/* battleObject_actionSetByte0AndAdd2_80A6DFC(r5 = object, r6 = word offset) -> flags NZ (r0 = 1) */
Next battleObject_actionSetByte0AndAdd2_80A6DFC(void) {
    R0 = set_state_and_add_two(G(ObjectHeader, R5), R6);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_playSoundEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_battleObject_play_sound_effect_entry *
call_battleObject_getFromListPair_80A6E78_battleObject_playSoundEffect(OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_battleObject_play_sound_effect_entry, battleObject_loadListPairEntry(listBase, pairOffset));
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_playSoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline u32 call_addToWordAt_80A6E70_battleObject_playSoundEffect(u32 addend, OverworldMapObject *r5, u32 r6) {
    return add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

#define SOUND_LIST_WORD_STEP 4

/* battleObject_playSoundEffect (080A6E0C): play the sound effect stored in a battle object's list entry,
 * then add 4 to the counter word for the same list position.
 * Returns 1 and passes back the updated word; the adapter sets N/Z from the result,
 * and C/V come from the addition in the last callee. */
static u32 battleObject_play_sound_effect(OverworldMapObject *list_index, u32 pair_index, u32 sound_param,
                                          u32 *word_after) {
    Rec_battleObject_play_sound_effect_entry *entry =
        call_battleObject_getFromListPair_80A6E78_battleObject_playSoundEffect(list_index, pair_index);
    u32 sound_id = entry->unk_02; /* sound id stored at entry+2 */
    call_PlaySoundEffect_battleObject_playSoundEffect(sound_id, sound_param);
    *word_after = call_addToWordAt_80A6E70_battleObject_playSoundEffect(SOUND_LIST_WORD_STEP, list_index,
                                                                        pair_index); /* add 4 to the word */
    return 1;
}

Next battleObject_playSoundEffect(void) {
    u32 word_after;
    R0 = battleObject_play_sound_effect(G(OverworldMapObject, R5), R6, R2, &word_after);
    SET_FLAGS_ADD(word_after - SOUND_LIST_WORD_STEP, SOUND_LIST_WORD_STEP); /* C/V of the callee's add */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_actionSetSpriteMosaic_80A6E22 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_apply_object_mosaic_object *call_battleObject_getFromListPair_80A6E78_sub_80A6E22(
    OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_apply_object_mosaic_object, battleObject_loadListPairEntry(listBase, pairOffset));
}

MosaicRegs set_mosaic_size(u32 sizeX, u32 sizeY, ObjectHeader *object);

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline u32 call_addToWordAt_80A6E70_sub_80A6E22(u32 addend, OverworldMapObject *r5, u32 r6) {
    return add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

/* What battleObject_actionSetSpriteMosaic_80A6E22 leaves behind: its return value, the advanced word
 * and what setting the mosaic size returned. */
typedef struct {
    u32 status;
    u32 advanced_word;
    MosaicRegs mosaic;
} apply_object_mosaic_result;

#define MOSAIC_WORD_STEP 4

/* Set the mosaic width and height of the object's sprite to the size byte of the current list entry,
 * then advance the list position word (at list_offset in the object) past that entry.
 * Returns status 1 and the new word. */
static apply_object_mosaic_result apply_object_mosaic(OverworldMapObject *map_object, u32 list_offset) {
    Rec_apply_object_mosaic_object *entry =
        call_battleObject_getFromListPair_80A6E78_sub_80A6E22(map_object, list_offset);
    u32 mosaic_size = entry->unk_02;

    MosaicRegs mosaic = set_mosaic_size(mosaic_size, mosaic_size, (ObjectHeader *)map_object);

    u32 advanced_word = call_addToWordAt_80A6E70_sub_80A6E22(MOSAIC_WORD_STEP, map_object, list_offset);
    return (apply_object_mosaic_result){1, advanced_word, mosaic};
}

Next battleObject_actionSetSpriteMosaic_80A6E22(void) {
    apply_object_mosaic_result result = apply_object_mosaic(G(OverworldMapObject, (u32)R5), (u32)R6);
    R0 = result.status;
    R2 = result.mosaic.size_mask;
    R3 = result.mosaic.render_info_address;
    SET_FLAGS_ADD(result.advanced_word - MOSAIC_WORD_STEP, MOSAIC_WORD_STEP);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_clearMosaicAndAdd2_80A6E3A ── */
enum {
    MOSAIC_CLEAR_WORD_ADDEND = 2 /* added to the object's word once the mosaic is off */
};

ClearMosaicResult clear_sprite_mosaic(ObjectHeader *header, u32 object_address);
u32 add_to_word(u32 *word, u32 addend);

typedef struct {
    u32 sprite_address; /* address of the sprite sub-object */
    u32 word_value;     /* value handed back by the add */
} ClearMosaicAndAddResult;

/* Clear the object's sprite mosaic effect, then add 2 to the given word of the object. */
static ClearMosaicAndAddResult clear_mosaic_and_add_word(ObjectHeader *header, u32 object_address, u32 *word) {
    ClearMosaicResult mosaic = clear_sprite_mosaic(header, object_address);
    u32 word_value = add_to_word(word, MOSAIC_CLEAR_WORD_ADDEND);
    return (ClearMosaicAndAddResult){mosaic.sprite_address, word_value};
}

Next sprite_clearMosaicAndAdd2_80A6E3A(void) {
    ClearMosaicAndAddResult result = clear_mosaic_and_add_word(G(ObjectHeader, R5), R5, G(u32, R5 + R6));
    R0 = 1;
    R3 = result.sprite_address;
    SET_FLAGS_ADD(MOSAIC_CLEAR_WORD_ADDEND, result.word_value);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_emptyReturnZero_80A6E4A ── */
/* Does nothing and returns 0. The original sets r0 = 0 (which also sets Z and clears N)
 * and returns to its caller. */
static u32 empty_return_zero(void) {
    return 0;
}

/* battle_emptyReturnZero_80A6E4A(lr) -> nz (r0 = 0) */
Next battle_emptyReturnZero_80A6E4A(void) {
    R0 = empty_return_zero();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_setAnimPtrFromId ── */
/* sprite_setAnimPtrFromId: 080A6E50-080A6E70 THUMB, bn6f asm29.s:3548
 *
 * Stores the animation pointer for the object into the word slot of the object
 * that the slot id selects (the slot id is a byte offset into the object).
 * For the first slot the index comes from byte Param1 of the object and the
 * table is PtrTable_80A6050. Otherwise the index comes from byte Param2 and the
 * table is off_80A619C.
 *
 * Final flags: C is always 0, since the index scaling shifts a byte and so carries
 * out 0. V is the signed overflow of the compare of the slot id with the first
 * slot. The adapter reproduces both with an add of a probe value and 1: the
 * largest signed value gives V=1, C=0; zero gives V=0, C=0.
 */

enum {
    PARAM1_ANIM_SLOT = 0x24,           /* slot that is indexed by Param1 */
    SIGNED_OVERFLOW_PROBE = 0x7FFFFFFF /* adding 1 to it sets V and leaves C clear */
};

struct AnimPtrResult set_anim_ptr_from_id(BattleObject *object, u32 slot_id) {
    struct AnimPtrResult result;
    u32 anim_index;
    u32 anim_ptr;
    u32 diff;
    u32 overflow;
    u32 *object_words;

    if (slot_id == PARAM1_ANIM_SLOT) {
        anim_index = object->Param1;
        result.table = PtrTable_80A6050;
    } else {
        anim_index = object->Param2;
        result.table = off_80A619C;
    }

    /* Each table entry is a 32-bit pointer. */
    anim_ptr = result.table[anim_index];
    object_words = (u32 *)object;
    object_words[slot_id / sizeof(u32)] = anim_ptr;

    /* Signed overflow of the slot id compare, as it would set V. */
    diff = slot_id - PARAM1_ANIM_SLOT;
    overflow = ((slot_id ^ PARAM1_ANIM_SLOT) & (slot_id ^ diff)) >> 31;
    result.flag_probe = overflow ? SIGNED_OVERFLOW_PROBE : 0;
    return result;
}

/* sprite_setAnimPtrFromId(object, slot id) -> table address, sets C and V */
Next sprite_setAnimPtrFromId(void) {
    struct AnimPtrResult result = set_anim_ptr_from_id(G(BattleObject, R5), R6);
    R1 = (u32)(uintptr_t)result.table;
    SET_FLAGS_ADD(result.flag_probe, 1);
    RETURN_TO_CALLER();
}

/* ── addToWordAt_80A6E70 ── */
/* Add an amount to a word-sized value in place.
 * Returns the value it held before the addition. */
u32 add_to_word(u32 *word, u32 addend) {
    u32 old = *word;
    *word = old + addend;
    return old;
}

Next addToWordAt_80A6E70(void) {
    u32 addend = R0;
    u32 old = add_to_word(G(u32, R5 + R6), addend);
    RETURN_TO_CALLER();
}

/* ── battleObject_getFromListPair_80A6E78 ── */
/* Read the 32-bit entry that lies pairOffset bytes into a battle object list node.
 * Returns the loaded word; no flags are set. */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset) {
    /* the caller picks which entry of the node to read, as a byte offset */
    const u8 *nodeBytes = (const u8 *)listBase;

    return *(const u32 *)&nodeBytes[pairOffset];
}

/* battleObject_getFromListPair_80A6E78(r5 = list base, r6 = pair offset) -> r0 */
Next battleObject_getFromListPair_80A6E78(void) {
    R0 = battleObject_loadListPairEntry(G(OverworldMapObject, R5), R6);
    RETURN_TO_CALLER();
}
