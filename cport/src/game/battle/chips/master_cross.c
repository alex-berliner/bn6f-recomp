/*
 * battle/chips/master_cross.c
 * The MstrCros program advance, which shows the crosses in turn.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x23_80BE798 ── */
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
void init_navi_object_and_run_action(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 extra_vars);
void handle_by_cur_action(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 extra_vars);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Per-frame update of this type 1 object (index 0x23): run the routine for its
 * current state (init, act by current action, or free), then update its sprite. */
static void update_object_0x23(BattleObject *object, u32 palette_record, u32 frame_data, u32 object_link, bool carry,
                               bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_navi_object_and_run_action(object, palette_record, frame_data, object_link);
        break;
    case CUR_STATE_UPDATE:
        handle_by_cur_action(object, palette_record, frame_data, object_link);
        break;
    case CUR_STATE_DESTROY: {
        /* The sprite update takes over the sprite offset (or flag mask) and the flags that freeing produced. */
        UnscalableResult released = release_battle_object_memory(object);
        u32 sum = released.flags_a + released.flags_b;

        frame_data = released.offset_or_mask;
        carry = sum < released.flags_a;
        overflow = ((~(released.flags_a ^ released.flags_b) & (released.flags_a ^ sum)) >> 31) != 0;
        break;
    }
    default:
        /* Past the end of the state table: not a valid state. */
        break;
    }

    update_object_sprite_frame(object, palette_record, frame_data, (carry << 31) | ((carry != overflow) << 30));
}

/* t1_0x23_80BE798(r5 = object) */
Next t1_0x23_80BE798(void) {
    u32 object = R5;
    update_object_0x23(G(BattleObject, R5), R2, R3, R7, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_type23ObjectInit_80BE7BC ── */
u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);
void handle_by_cur_action(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 extra_vars);

enum {
    NAVI_SPRITE_LOAD_FLAGS_battle_type23ObjectInit_80BE7BC = 0x80,
    NAVI_SPRITE_CHIP_CLASS = 0,
    FIRST_LINK_NAVI_NAME_ID = 0x1AC, /* name ID of navi number 1 */
    NAVI_SPAWN_HELPER_ARG_battle_type23ObjectInit_80BE7BC = 1,
    NAVI_SECOND_PARAM_ATTACKS_AT_ONCE = 4, /* Param2 of a navi that skips its entry */
};

/* Load the sprite of a navi object (Param1 = navi number) and place it on its panel. */
static void setup_scripted_navi(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    u32 category;
    u32 sprite_index = chip_class_lookup(NAVI_SPRITE_CHIP_CLASS, object->Param1, &category);

    load_object_sprite_sprite_load(NAVI_SPRITE_LOAD_FLAGS_battle_type23ObjectInit_80BE7BC, category, sprite_index,
                                   header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* force the animation to load */
    set_coordinates_from_panels(object);
    object->ZCoord = 0;
    object->NameID = FIRST_LINK_NAVI_NAME_ID + object->Param1 - 1;
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
    set_sprite_palette(naviPaletteIndexTable_80203EA[object->Param1], header);

    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(object->NameID);
    dispatch_spawn_helper(actor.actor_type, actor.ai_index, NAVI_SPAWN_HELPER_ARG_battle_type23ObjectInit_80BE7BC,
                          object);
}

/* Set up the object (Param1 = navi number, 0 = the spawner of the navis, which has no sprite), switch it
 * to the update state, then run its current action. */
void init_navi_object_and_run_action(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 extra_vars) {
    if (object->Param1 != 0) {
        setup_scripted_navi(object);
    }
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    if (object->Param1 != 0 && object->Param2 == NAVI_SECOND_PARAM_ATTACKS_AT_ONCE) {
        object->CurAction = CUR_ACTION_DELAY_WAIT;
    }
    handle_by_cur_action(object, spawn_y, spawn_z, extra_vars);
}

/* battle_type23ObjectInit_80BE7BC(r5 = battle object) */
Next battle_type23ObjectInit_80BE7BC(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    init_navi_object_and_run_action(G(BattleObject, R5), R2, R3, R7);
    R4 = entry_r4, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* Shared tail entry: the jumping function has already pushed {r4,r6,r7,lr}. */
Next loc_80BE824(void) {
    handle_by_cur_action(G(BattleObject, R5), R2, R3, R7);
    RETURN_POP_FRAME(1u << 4 | 1u << 6 | 1u << 7);
}

/* ── battle_actionHandlerByCurAction ── */
void dispatch_navi_spawner_phase(BattleObject *object);
void run_battle_object_phase_sub_80BEA50(BattleObject *object, u32 object_address, u32 sound_param,
                                         const u32 *handlers);
void run_current_phase_sub_80BEC68(BattleObject *object);
u32 dispatch_panel_offset_phase(BattleObject *object, u32 panelInitArg);
void dispatch_dimming_region_attack_phase(BattleObject *object, u32 sound_param, u32 attack_z);
void phase_spawn_front_panel_element(BattleObject *obj, u32 extraVarsValue);
void run_current_phase_sub_80BEE62(BattleObject *object, u32 beginArg2, u32 beginArg3);
AttackUpdateResult_sub_80BEF48 run_battle_object_phase_sub_80BEF2C(BattleObject *obj, u32 handler, u32 passed_second,
                                                                   u32 passed_third);
void update_quake_panel_by_phase(BattleObject *object);
bool battle_state_timed_expire(BattleObject *object, u32 object_address, u32 *phase_reset_value);

/* CurAction values of a scripted navi: byte offsets into the handler table off_80BE854. */
enum {
    NAVI_ACTION_ENTER = 0,
    NAVI_ACTION_SECOND = 4,
    NAVI_ACTION_PANEL_OFFSET = 8,
    NAVI_ACTION_DIMMING_REGION = 0xC,
    NAVI_ACTION_FRONT_PANEL_ELEMENT = 0x10,
    NAVI_ACTION_BEGIN_ATTACK = 0x14,
    NAVI_ACTION_DIMMING_ATTACK = 0x18,
    NAVI_ACTION_QUAKE = 0x1C,
    NAVI_ACTION_EXPIRE = 0x20
};

/* Run one update of a battle object of this type. Param1 = 0 is the object that spawns the navis of
 * the script; the others are those navis, and run the handler of their current action.
 * The position and extra variables are what the original leaves to the attacks it spawns here. */
void handle_by_cur_action(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 extra_vars) {
    if (object->Param1 == 0) {
        dispatch_navi_spawner_phase(object);
        return;
    }

    switch (object->CurAction) {
    case NAVI_ACTION_ENTER:
        run_battle_object_phase_sub_80BEA50(object, (uintptr_t)object, 0, navi_enter_phase_handlers);
        break;
    case NAVI_ACTION_SECOND:
        run_current_phase_sub_80BEC68(object);
        break;
    case NAVI_ACTION_PANEL_OFFSET:
        dispatch_panel_offset_phase(object, 0);
        break;
    case NAVI_ACTION_DIMMING_REGION:
        dispatch_dimming_region_attack_phase(object, spawn_y, spawn_z);
        break;
    case NAVI_ACTION_FRONT_PANEL_ELEMENT:
        phase_spawn_front_panel_element(object, extra_vars);
        break;
    case NAVI_ACTION_BEGIN_ATTACK:
        run_current_phase_sub_80BEE62(object, spawn_y, spawn_z);
        break;
    case NAVI_ACTION_DIMMING_ATTACK:
        /* the attack takes the address of its own handler as its X */
        run_battle_object_phase_sub_80BEF2C(object, off_80BEF40[object->CurPhase / sizeof(*off_80BEF40)], spawn_y,
                                            spawn_z);
        break;
    case NAVI_ACTION_QUAKE:
        update_quake_panel_by_phase(object);
        break;
    case NAVI_ACTION_EXPIRE: {
        u32 phase_reset_value = 0;
        battle_state_timed_expire(object, (uintptr_t)object, &phase_reset_value);
        break;
    }
    default:
        break; /* past the end of the table: not a valid action */
    }
}

/* battle_actionHandlerByCurAction(r5 = battle object; r2, r3 and r7 reach the attacks it spawns) */
Next battle_actionHandlerByCurAction(void) {
    handle_by_cur_action(G(BattleObject, R5), R2, R3, R7);
    RETURN_TO_CALLER();
}

/* ── battle_phaseDispatchHandler ── */
void set_phase4_reset_timers(BattleObject *object);
void follow_scripted_panel_path(BattleObject *obj);
void wait_then_advance_phase(BattleObject *object);
void step_object_spawn_script(BattleObject *object);
ExtrasClearResult wait_for_extras_then_destroy(BattleObject *obj, bool carry, bool overflow);

/* CurPhase values: byte offsets into the handler table off_80BE88C. */
enum {
    SPAWNER_PHASE_START = 0,
    SPAWNER_PHASE_PANEL_PATH = 4,
    SPAWNER_PHASE_WAIT = 8,
    SPAWNER_PHASE_SPAWN_SCRIPT = 0xC,
    SPAWNER_PHASE_FINISH = 0x10
};

/* Run the current phase of the object that spawns the scripted navis. */
void dispatch_navi_spawner_phase(BattleObject *object) {
    switch (object->CurPhase) {
    case SPAWNER_PHASE_START:
        set_phase4_reset_timers(object);
        break;
    case SPAWNER_PHASE_PANEL_PATH:
        follow_scripted_panel_path(object);
        break;
    case SPAWNER_PHASE_WAIT:
        wait_then_advance_phase(object);
        break;
    case SPAWNER_PHASE_SPAWN_SCRIPT:
        step_object_spawn_script(object);
        break;
    case SPAWNER_PHASE_FINISH:
        wait_for_extras_then_destroy(object, false, false);
        break;
    default:
        break; /* past the end of the table: not a valid phase */
    }
}

/* battle_phaseDispatchHandler(r5 = battle object) */
Next battle_phaseDispatchHandler(void) {
    dispatch_navi_spawner_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setPhase4ResetTimers ── */
/* Restart a battle object's phase sequence: clear both timers and switch to phase 4, not yet
 * initialized. */
void set_phase4_reset_timers(BattleObject *object) {
    const u32 phase4 = 4; /* low byte: phase, high byte: initialized flag (0) */

    object->Timer = 0;
    object->Timer2 = 0;
    object->CurPhaseAndPhaseInitialized = phase4;
}

Next battle_setPhase4ResetTimers(void) {
    set_phase4_reset_timers(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseFollowScriptedPanelPath ── */
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
SpawnType23Result spawn_type23_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                      u32 damage, u8 *extraVars);
PickedPanel_battle_pickRandomPanelInHalf pick_random_panel_in_half(u32 flip, BattleObject *object);
void handle_by_cur_action(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 extra_vars);

enum {
    NAVI_STAT_GAME_VERSION = 0x20,
    PHASE_AFTER_PATH = 8,
    SCRIPT_STEP_SHIFT = 24, /* the spawn parameters, from the low byte: navi, second, third, step number */
    SCRIPT_THIRD_SHIFT = 16,
    SCRIPT_SECOND_SHIFT = 8
};

/* The entry of SCRIPT, one of two by the game version of the object's side, that the object has come to (Timer2). */
const NaviScriptEntry *current_navi_script_entry(BattleObject *object, const NaviScriptEntry *script,
                                                 const NaviScriptEntry *other_version_script) {
    bool other_version = read_alliance_navi_stat(object, NAVI_STAT_GAME_VERSION).value != 0;

    return (other_version ? other_version_script : script) + object->Timer2;
}

/* Spawn the navi object of a script entry on the object's panel. The navi clears its own byte after ExtraWord6c when it is done. */
BattleObject *spawn_scripted_navi(BattleObject *object, const NaviScriptEntry *entry) {
    u32 step = object->Timer2;
    u32 params = (step << SCRIPT_STEP_SHIFT) | (entry->ThirdParam << SCRIPT_THIRD_SHIFT) |
                 (entry->SecondParam << SCRIPT_SECOND_SHIFT) | entry->Navi;

    return spawn_type23_object(object->PanelX, object->PanelY, entry->Element, 0, params, object,
                               object->DamageAndStaminaDamageCounterDisabler, (u8 *)&object->ExtraWord6c + step)
        .object;
}

/* Spawn the next navi of the scripted panel path (one per step held in
 * Timer2), aim it at a random panel of the scripted half and advance the step.
 * When the script ends, switch the object to its next phase. */
void follow_scripted_panel_path(BattleObject *obj) {
    const NaviScriptEntry *entry = current_navi_script_entry(obj, navi_path_script, navi_path_script_other_version);

    if (entry->Navi == NAVI_SCRIPT_END) {
        obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_PATH;
        return;
    }

    BattleObject *navi = spawn_scripted_navi(obj, entry);
    PickedPanel_battle_pickRandomPanelInHalf target = pick_random_panel_in_half(entry->Half, obj);
    navi->FuturePanelX = target.column;
    navi->FuturePanelY = target.row;
    navi->DirectionAngle = entry->Half ^ 1;
    obj->Timer2++;
    handle_by_cur_action(obj, 0, 0, 0);
}

/* battle_phaseFollowScriptedPanelPath(r5 = battle object) */
Next battle_phaseFollowScriptedPanelPath(void) {
    follow_scripted_panel_path(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_waitThenAdvancePhase_80BE950 ── */
enum {
    PENDING_CLEAR_WAIT_FRAMES = 10,
    PHASE_AFTER_PENDING_CLEAR = 0xC /* not yet initialized */
};

/* Once both linked objects are gone (ExtraObject6c, ExtraObject70), wait 10 frames, then start the next phase. */
void wait_then_advance_phase(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        if (object->ExtraObject6c != NULL || object->ExtraObject70 != NULL) {
            return;
        }
        object->Timer = PENDING_CLEAR_WAIT_FRAMES;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 remaining = object->Timer - 1;
    object->Timer = remaining;
    if (remaining <= 0) {
        object->Timer2 = 0;
        object->CurPhaseAndPhaseInitialized = PHASE_AFTER_PENDING_CLEAR;
    }
}

/* battleObject_waitThenAdvancePhase_80BE950(r5 = battle object) */
Next battleObject_waitThenAdvancePhase_80BE950(void) {
    wait_then_advance_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepObjectSpawnScript ── */
const NaviScriptEntry *current_navi_script_entry(BattleObject *object, const NaviScriptEntry *script,
                                                 const NaviScriptEntry *other_version_script);
BattleObject *spawn_scripted_navi(BattleObject *object, const NaviScriptEntry *entry);
void handle_by_cur_action(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 extra_vars);

enum { PHASE_AFTER_SPAWN_SCRIPT = 0x10 };

/* One step of the object's spawn script (Timer2 = position in it): spawn the entry's navi on the object's
 * panel, move on to the next entry and run the current action. At the end of the script, go to the next phase. */
void step_object_spawn_script(BattleObject *object) {
    const NaviScriptEntry *entry =
        current_navi_script_entry(object, navi_spawn_script, navi_spawn_script_other_version);

    if (entry->Navi == NAVI_SCRIPT_END) {
        object->CurPhaseAndPhaseInitialized = PHASE_AFTER_SPAWN_SCRIPT;
        return;
    }

    BattleObject *navi = spawn_scripted_navi(object, entry);
    navi->FuturePanelXY = object->PanelXY;
    object->Timer2++;
    handle_by_cur_action(object, 0, 0, 0);
}

/* battle_stepObjectSpawnScript(r5 = battle object) */
Next battle_stepObjectSpawnScript(void) {
    step_object_spawn_script(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_waitForExtrasClearThenClearPtrAndDestroy ── */
enum {
    EXTRAS_CLEAR_DESTROY_DELAY_FRAMES = 30,
};

/* The object's ExtraVars, layout as this function uses it. */
typedef struct {
    u8 *OwnerByte; /* byte cleared when the object is destroyed; may be NULL */
    u8 pad_04[8];
    u32 unk_0C; /* the countdown waits until this is zero */
    u32 unk_10; /* the countdown waits until this is zero */
} ExtrasClearVars;

/* Once both of the object's extra words are clear, wait 30 frames, then clear the byte
 * the object points to (if any) and switch the object to its destroy state.
 * secondValue, carry and overflow are the caller's values, returned unchanged where nothing sets them. */
ExtrasClearResult wait_for_extras_then_destroy(BattleObject *obj, bool carry, bool overflow) {
    ExtrasClearResult result = {0, carry, overflow};
    ExtrasClearVars *vars = (ExtrasClearVars *)obj->ExtraVars;

    if (obj->PhaseInitialized == 0) {
        u32 firstExtra = vars->unk_0C;
        u32 secondExtra = vars->unk_10;

        result.value = firstExtra | secondExtra;
        if (result.value != 0) {
            return result;
        }

        /* Extras are done: start the countdown (first tick happens right away). */
        obj->Timer = EXTRAS_CLEAR_DESTROY_DELAY_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED; /* extras clear phase counting down */
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    result.value = remaining;
    result.carry = timer >= 1;
    result.overflow = (((timer ^ 1) & (timer ^ remaining)) >> 31) != 0;
    if ((s32)remaining > 0) {
        return result;
    }

    /* Countdown over: clear the owner's byte, if the object has a pointer to one. */
    u8 *ownerByte = vars->OwnerByte;
    if (ownerByte != NULL) {
        *ownerByte = 0;
    }

    result.value = CUR_STATE_DESTROY;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return result;
}

Next object_waitForExtrasClearThenClearPtrAndDestroy(void) {
    ExtrasClearResult r = wait_for_extras_then_destroy(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseHandler_80BEA50 ── */
ColorShaderFadeStep fade_color_shader(BattleObject *obj, u32 object_address, u32 detail, u32 sound_param);
OffsetPoint move_into_field_phase(BattleObject *object, u32 soundArg);
WaitResult_object_wait30ThenGoToPhaseC wait_30_then_go_to_phase_c(BattleObject *object);
DespawnCountdownResult countdown_then_spawn_enemy(BattleObject *obj, u32 *leftoverMask);
PhaseWaitResult_battle_objectPhaseWaitThenNextAction wait_then_next_action_battle_objectPhaseWaitThenNextAction(
    BattleObject *obj, u32 incomingScratch);

/* CurPhase values: byte offsets into the phase handler table. */
enum {
    PHASE_COLOR_SHADER_FADE = 0,
    PHASE_MOVE_INTO_FIELD = 4,
    PHASE_WAIT_THEN_PHASE_C = 8,
    PHASE_COUNTDOWN_THEN_SPAWN = 0xC,
    PHASE_WAIT_THEN_NEXT_ACTION = 0x10
};

/* Run the handler for the battle object's current phase. */
void run_battle_object_phase_sub_80BEA50(BattleObject *object, u32 object_address, u32 sound_param,
                                         const u32 *handlers) {
    u32 phase = object->CurPhase;
    /* The handler's own address is the incoming scratch value of some handlers. */
    u32 handler = handlers[phase / sizeof(*handlers)];

    switch (phase) {
    case PHASE_COLOR_SHADER_FADE:
        fade_color_shader(object, object_address, handler, sound_param);
        break;
    case PHASE_MOVE_INTO_FIELD:
        move_into_field_phase(object, sound_param);
        break;
    case PHASE_WAIT_THEN_PHASE_C:
        wait_30_then_go_to_phase_c(object);
        break;
    case PHASE_COUNTDOWN_THEN_SPAWN: {
        u32 leftover_mask = handler;

        countdown_then_spawn_enemy(object, &leftover_mask);
        break;
    }
    case PHASE_WAIT_THEN_NEXT_ACTION:
        wait_then_next_action_battle_objectPhaseWaitThenNextAction(object, handler);
        break;
    default:
        break; /* past the end of the table: not a valid phase */
    }
}

Next battleObject_dispatchCurPhaseHandler_80BEA50(void) {
    run_battle_object_phase_sub_80BEA50(G(BattleObject, R5), R5, R2, G(u32, A_off_80BEA64));
    RETURN_TO_CALLER();
}

/* ── battle_colorShaderFadePhase ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);

enum {
    SOUND_COLOR_FADE = 0x94, /* played when the fade starts */
    FIRST_SILENT_PARAM4 = 3, /* Param4 values from here up fade without sound */
    COLOR_CHANNEL_BITS = 5   /* width of one BGR555 channel */
};

/* Fade the object's sprite color shader from white-level 31 down to 0 over a 30-frame phase.
 * detail is returned unchanged if neither the sound path nor the shader update touches it. */
ColorShaderFadeStep fade_color_shader(BattleObject *obj, u32 object_address, u32 detail, u32 sound_param) {
    ColorShaderFadeStep step;
    step.object_address = object_address;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;

        if (obj->Param4 < FIRST_SILENT_PARAM4) {
            play_sound_effect(SOUND_COLOR_FADE, sound_param);
            obj->Flags |= OBJECT_FLAG_VISIBLE;
            detail = OBJECT_FLAG_VISIBLE;
        }

        obj->Timer2 = BATTLE_OBJ_TIMER2_COLOR_FADE_START; /* shader intensity */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;

    if (time_left <= 0) {
        /* Phase over: remove the shader and move on to the teardown phase. */
        ShaderSlot slot = zero_color_shader_slot((ObjectHeader *)obj, object_address);
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
        step.value = BATTLE_OBJ_PHASE_TEARDOWN;
        step.detail = detail;
        step.sprite_block = slot.sum;
        step.nz_value = BATTLE_OBJ_PHASE_TEARDOWN;
        step.sprite_offset = slot.lhs;
        return step;
    }

    /* Dim the shader by one step, stopping at 0. */
    s32 level = obj->Timer2 - 1;
    obj->Timer2 = level;
    if (level < 0) {
        obj->Timer2 = 0;
    }

    /* Same intensity in all three 5-bit channels (a grey BGR555 color). */
    u32 intensity = obj->Timer2;
    u32 color = (((intensity << COLOR_CHANNEL_BITS) + intensity) << COLOR_CHANNEL_BITS) + intensity;
    u32 sprite_offset = set_color_shader(color, (ObjectHeader *)obj);

    step.value = color;
    step.detail = intensity;
    step.sprite_block = object_address + sprite_offset;
    step.nz_value = step.sprite_block;
    step.sprite_offset = sprite_offset;
    return step;
}

Next battle_colorShaderFadePhase(void) {
    ColorShaderFadeStep step = fade_color_shader(G(BattleObject, R5), R5, R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectMoveIntoFieldPhase ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
OffsetPoint offset_point_by_angle(u32 distance, u32 angle, u32 x, u32 y, u32 xDirection);

enum {
    SOUND_MOVE_INTO_FIELD = 0x110,
    MOVE_INTO_FIELD_FRAMES = 0x14,
    NEXT_PHASE_AFTER_MOVE = 8, /* new CurPhase; also clears PhaseInitialized */
};

/* Battle object phase: move into the field along its front direction.
 * soundArg is passed through to PlaySoundEffect.
 * Returns the result of the final position calculation. */
OffsetPoint move_into_field_phase(BattleObject *object, u32 soundArg) {
    if (object->PhaseInitialized == 0) {
        object->Timer = 0;
        play_sound_effect(SOUND_MOVE_INTO_FIELD, soundArg);
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 elapsed = object->Timer + 1;
    object->Timer = elapsed;
    if (elapsed > MOVE_INTO_FIELD_FRAMES) {
        object->CurPhaseAndPhaseInitialized = NEXT_PHASE_AFTER_MOVE;
    }

    /* The offset from the panel is taken at a distance equal to the timer and at an
     * angle that advances with the timer from a per-variant start (Param4). */
    u32 distance = object->Timer;
    u32 startAngle = byte_80BEB20[object->Param4];
    u32 angle = startAngle + distance;

    u32 facing = front_direction_of(object).facing_multiplier;
    PanelPos_object_getCoordinatesForPanels panel = panel_to_screen_coords(object->PanelX, object->PanelY);

    OffsetPoint position = offset_point_by_angle(distance, angle, panel.x, panel.y, facing);
    object->XCoord = position.x;
    object->YCoord = position.y;
    return position;
}

/* battle_objectMoveIntoFieldPhase(r5 = battle object, r2 = sound argument) */
Next battle_objectMoveIntoFieldPhase(void) {
    OffsetPoint position = move_into_field_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_wait30ThenGoToPhaseC ── */
enum {
    WAIT_FRAMES_object_wait30ThenGoToPhaseC = 30,
    NEXT_PHASE_object_wait30ThenGoToPhaseC = 0xC /* CurPhase = 0xC, PhaseInitialized = 0 */
};

/* Wait 30 frames in the current phase, then switch the object to phase 0xC. */
WaitResult_object_wait30ThenGoToPhaseC wait_30_then_go_to_phase_c(BattleObject *object) {
    WaitResult_object_wait30ThenGoToPhaseC result;

    /* First frame in this phase: start the countdown. */
    if (object->PhaseInitialized == 0) {
        object->Timer = WAIT_FRAMES_object_wait30ThenGoToPhaseC;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.timerBefore = object->Timer;
    result.framesLeftOrNextPhase = result.timerBefore - 1;
    object->Timer = result.framesLeftOrNextPhase;

    /* Signed test: a timer that was already 0 also ends the wait. */
    if ((s32)result.framesLeftOrNextPhase <= 0) {
        result.framesLeftOrNextPhase = NEXT_PHASE_object_wait30ThenGoToPhaseC;
        object->CurPhaseAndPhaseInitialized = result.framesLeftOrNextPhase;
    }
    return result;
}

Next object_wait30ThenGoToPhaseC(void) {
    WaitResult_object_wait30ThenGoToPhaseC result = wait_30_then_go_to_phase_c(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_countdownThenSpawnEnemy ── */
u32 unused_prototype_guard_battle_countdownThenSpawnEnemy;

VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
void teardown_run(u32 kind, u32 slot, u32 entry_r5);

/* Wait out a short timer, then hide this object and, unless FuturePanelX is set,
 * run the teardown for its NameID and move it to the destroy state.
 * leftoverMask receives the visibility mask once the timer has run out (the teardown
 * may then replace it). */
DespawnCountdownResult countdown_then_spawn_enemy(BattleObject *obj, u32 *leftoverMask) {
    DespawnCountdownResult result;
    s32 timer;
    u8 *doneFlag;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_DESPAWN;
        obj->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    timer = obj->Timer - 1;
    obj->Timer = timer;

    result.value = timer;
    result.carry = timer >= 0;
    result.toreDown = false;
    if (timer > 0) {
        return result;
    }

    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    *leftoverMask = OBJECT_FLAG_VISIBLE;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_WAIT;

    result.value = obj->FuturePanelX;
    if (result.value != 0) {
        return result;
    }

    /* clear the byte that ExtraVars points to, if there is one */
    doneFlag = obj->ExtraBytes60;
    if (doneFlag != NULL) {
        *doneFlag = 0;
    }

    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(obj->NameID);
    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    result.value = CUR_STATE_DESTROY;
    result.carry = false;
    result.toreDown = true;
    return result;
}

/* battle_countdownThenSpawnEnemy(r5 = battle object) */
Next battle_countdownThenSpawnEnemy(void) {
    DespawnCountdownResult result = countdown_then_spawn_enemy(G(BattleObject, R5), &R1);
    cpu.c = result.carry | (result.toreDown & CARRY_FLAG());
    cpu.v = result.toreDown & OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseWaitThenNextAction ── */
#define WAIT_TICKS_PER_PARAM                                   0x14
#define ACTION_AFTER_WAIT_battle_objectPhaseWaitThenNextAction 4

/* Wait Param4 * 20 frames in the current phase, then switch the object to its next action. */
PhaseWaitResult_battle_objectPhaseWaitThenNextAction wait_then_next_action_battle_objectPhaseWaitThenNextAction(
    BattleObject *obj, u32 incomingScratch) {
    PhaseWaitResult_battle_objectPhaseWaitThenNextAction result;
    u32 timer;

    result.scratchValue = incomingScratch;

    /* First frame of the phase: start the countdown. */
    if (obj->PhaseInitialized == 0) {
        result.scratchValue = WAIT_TICKS_PER_PARAM;
        obj->Timer = obj->Param4 * WAIT_TICKS_PER_PARAM;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    timer = obj->Timer;
    result.oldTimer = timer;
    result.remainingTicks = timer - 1;
    obj->Timer = result.remainingTicks;

    /* Countdown over: move on, resetting the phase and its init flag. */
    if ((s32)result.remainingTicks <= 0) {
        obj->CurAction = ACTION_AFTER_WAIT_battle_objectPhaseWaitThenNextAction;
        obj->CurPhaseAndPhaseInitialized = 0;
        result.remainingTicks = 0;
    }

    return result;
}

Next battle_objectPhaseWaitThenNextAction(void) {
    PhaseWaitResult_battle_objectPhaseWaitThenNextAction result =
        wait_then_next_action_battle_objectPhaseWaitThenNextAction(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchPhase ── */
PanelOffsetResult_battle_phaseInitPanelOffset run_panel_offset_phase(BattleObject *obj, u32 r2);
u32 wait_timer_then_set_action_1c(BattleObject *object);

/* CurPhase is a byte offset into the phase handler table. */
enum { PHASE_INIT_PANEL_OFFSET = 0, PHASE_WAIT_TIMER = 4 };

/* The handler's result, and the two operands of the compare that leaves its flags. */

/* Run the battle object's current phase: panel offset setup, or the wait timer. */
u32 dispatch_panel_offset_phase(BattleObject *object, u32 panelInitArg) {
    u32 result = object->CurPhase;

    switch (object->CurPhase) {
    case PHASE_INIT_PANEL_OFFSET: {
        PanelOffsetResult_battle_phaseInitPanelOffset init = run_panel_offset_phase(object, panelInitArg);

        result = init.value;
        break;
    }
    case PHASE_WAIT_TIMER:
        result = wait_timer_then_set_action_1c(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return result;
}

/* battle_objectDispatchPhase(r5 = battle object) */
Next battle_objectDispatchPhase(void) {
    BattleObject *object = G(BattleObject, R5);
    u32 result = dispatch_panel_offset_phase(object, R2);
    RETURN_TO_CALLER();
}

/* ── battle_phaseInitPanelOffset ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
OffsetPoint offset_point_by_angle(u32 distance, u32 angle, u32 x, u32 y, u32 xDirection);

enum {
    PANEL_OFFSET_SFX = 0x94,
    PANEL_OFFSET_ANIM = 3,
    PANEL_OFFSET_FRAMES = 3,
    PANEL_OFFSET_DISTANCE = 0x14,              /* how far from the panel position the object is placed */
    PANEL_OFFSET_ANGLE_BASE = 0x14,            /* added to the per-variant angle from the table */
    SILENT_VARIANT_FIRST = 3,                  /* Param4 values from here on play no sound */
    NEXT_PHASE_battle_phaseInitPanelOffset = 4 /* new phase; also clears PhaseInitialized */
};

/* The phase result, plus the values left over from placing the object
 * (the incoming ones on frames that do not place it). */

/* First frame of the phase: place the object at an offset from its panel,
 * in the direction it faces, and start the timer. */
static OffsetPoint init_panel_offset(BattleObject *obj, u32 sound_param) {
    obj->CurAnim = PANEL_OFFSET_ANIM;

    if (obj->Param4 < SILENT_VARIANT_FIRST) {
        play_sound_effect(PANEL_OFFSET_SFX, sound_param);
        obj->Flags |= OBJECT_FLAG_VISIBLE;
    }

    u32 variant = obj->Param4;
    u32 angle = byte_80BEC38[variant] + PANEL_OFFSET_ANGLE_BASE;
    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    PanelPos_object_getCoordinatesForPanels panel = panel_to_screen_coords(panelX, panelY);

    OffsetPoint position = offset_point_by_angle(PANEL_OFFSET_DISTANCE, angle, panel.x, panel.y, direction);
    obj->XCoord = position.x;
    obj->YCoord = position.y;

    obj->Timer = PANEL_OFFSET_FRAMES;
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    return position;
}

/* One frame of the phase: set up on the first one, then count the timer down. */
static PanelOffsetResult_battle_phaseInitPanelOffset step_panel_offset_phase(BattleObject *obj, u32 sound_param) {
    PanelOffsetResult_battle_phaseInitPanelOffset outcome;

    if (obj->PhaseInitialized == 0) {
        init_panel_offset(obj, sound_param);
    }

    outcome.timerBefore = obj->Timer;
    outcome.value = outcome.timerBefore - 1;
    obj->Timer = outcome.value;

    if ((s32)outcome.value <= 0) {
        outcome.value = NEXT_PHASE_battle_phaseInitPanelOffset;
        obj->CurPhaseAndPhaseInitialized = outcome.value;
    }
    return outcome;
}

/* Battle object phase: hold at the panel offset for a few frames, then advance. */
PanelOffsetResult_battle_phaseInitPanelOffset run_panel_offset_phase(BattleObject *obj, u32 sound_param) {
    return step_panel_offset_phase(obj, sound_param);
}

/* battle_phaseInitPanelOffset(r5 = battle object, r2 = passed on to PlaySoundEffect) */
Next battle_phaseInitPanelOffset(void) {
    PanelOffsetResult_battle_phaseInitPanelOffset outcome = step_panel_offset_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitTimerThenSetAction1C ── */
/* Start this phase's timer if needed, tick it, then move the object to action 0x1C. The original only
 * switches when the incremented timer is > 0. The timer is read as an unsigned halfword, so that is
 * always true and the switch happens on the same call. */
u32 wait_timer_then_set_action_1c(BattleObject *object) {
    enum { NEXT_ACTION_battle_objectWaitTimerThenSetAction1C = 0x1C };

    if (object->PhaseInitialized == 0) {
        object->Timer = 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    object->Timer++;

    /* change action and reset the phase for the new one */
    object->CurAction = NEXT_ACTION_battle_objectWaitTimerThenSetAction1C;
    object->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

Next battle_objectWaitTimerThenSetAction1C(void) {
    wait_timer_then_set_action_1c(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80BEC68 ── */
/* the handlers of off_80BEC7C (typed functions, called directly) */
TurnAroundTickResult update_turnaround_phase(BattleObject *obj, u32 flagBits, u32 flipBits, u32 sprite);
WaitResult_sub_80BECC6 wait_then_start_followup_action(BattleObject *obj);
/* Selectors of off_80BEC7C (a byte offset; the ROM words, in order: 0x080bec85, 0x080becc7). */
enum {
    RUN_BATTLE_OBJECT_TURN_AROUND_PHASE_TICK_80BEC84 = 0,
    RUN_BATTLE_OBJECT_WAIT_THEN_START_FOLLOWUP_ACTION_80BECC6 = 4,
};

/* Run the handler for the battle object's current phase (battleObject_turnAroundPhaseTick_80BEC84 or
 * battleObject_waitThenStartFollowupAction_80BECC6). CurPhase is stored as a byte offset into the pointer table.
 * Registers and flags are left as the handler leaves them. */
void run_current_phase_sub_80BEC68(BattleObject *object) {
    u8 phase = object->CurPhase;
    /* ROM table of phase handler code addresses. */

    switch (phase) {
    case RUN_BATTLE_OBJECT_TURN_AROUND_PHASE_TICK_80BEC84:
        update_turnaround_phase(object, 0, 0, 0);
        break;
    case RUN_BATTLE_OBJECT_WAIT_THEN_START_FOLLOWUP_ACTION_80BECC6:
        wait_then_start_followup_action(object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* sub_80BEC68(r5 = battle object) -> whatever the phase handler returns */
Next sub_80BEC68(void) {
    run_current_phase_sub_80BEC68(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_turnAroundPhaseTick_80BEC84 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    PHASE_AFTER_TURNAROUND = 4 /* phase entered when the timer runs out */
};

/* Values left behind by one update of this phase. */

/* First frame of the phase: move onto the future panel, turn around and
 * start animation 3 with a 3-frame timer. */
static SpriteFlipResult begin_turnaround_phase(BattleObject *obj) {
    obj->PanelXY = obj->FuturePanelXY;
    set_coordinates_from_panels(obj);

    u32 flip = obj->DirectionFlip;
    u32 angle = obj->DirectionAngle;
    obj->DirectionFlip = flip ^ angle;
    SpriteFlipResult flipped = set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    return flipped;
}

/* Set up on the first frame, then count the timer down; when it runs out,
 * switch to the next phase (which also clears PhaseInitialized). */
TurnAroundTickResult update_turnaround_phase(BattleObject *obj, u32 flagBits, u32 flipBits, u32 sprite) {
    TurnAroundTickResult result;
    result.flagBits = flagBits;
    result.flipBits = flipBits;
    result.sprite = sprite;

    if (obj->PhaseInitialized == 0) {
        SpriteFlipResult flipped = begin_turnaround_phase(obj);
        result.flagBits = OBJECT_FLAG_VISIBLE;
        result.flipBits = flipped.flip;
        result.sprite = flipped.sprite;
    }

    result.timerBefore = obj->Timer;
    result.lastValue = result.timerBefore - 1;
    obj->Timer = result.lastValue;

    if ((s32)result.lastValue <= 0) {
        result.lastValue = PHASE_AFTER_TURNAROUND;
        obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_TURNAROUND;
    }
    return result;
}

Next battleObject_turnAroundPhaseTick_80BEC84(void) {
    TurnAroundTickResult result = update_turnaround_phase(G(BattleObject, R5), R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_waitThenStartFollowupAction_80BECC6 ── */
/* Length of this wait, and the nonzero mark that says it has been set up. */
#define WAIT_FRAMES_sub_80BECC6 5
/* Adding -1 is the countdown's subtract of one frame. */
#define COUNTDOWN_STEP (-1)
/* Follow-up action IDs start at 0x0C and are spaced 4 apart (Param2 << 2). */
#define FOLLOWUP_ACTION_BASE 0xC

/* The timer value before the step, and the step itself. */

/* Battle object phase: idle in animation 0 for a few frames, then switch to the
 * follow-up action chosen by Param2. */
WaitResult_sub_80BECC6 wait_then_start_followup_action(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = 0;
        obj->Timer = WAIT_FRAMES_sub_80BECC6;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    if ((s32)remaining > 0) {
        /* Still waiting: adding -1 gives the same flags as the countdown's subtract. */
        WaitResult_sub_80BECC6 waiting = {timer, COUNTDOWN_STEP};
        return waiting;
    }

    /* Switch to the follow-up action chosen by Param2. */
    obj->CurAction = (obj->Param2 << 2) + FOLLOWUP_ACTION_BASE;
    /* Restart the phase state for the new action. */
    obj->CurPhaseAndPhaseInitialized = 0;

    WaitResult_sub_80BECC6 done = {0, 0};
    return done;
}

/* battleObject_waitThenStartFollowupAction_80BECC6(battle object) -> frames left (0 once finished), nz, c, v */
Next battleObject_waitThenStartFollowupAction_80BECC6(void) {
    WaitResult_sub_80BECC6 result = wait_then_start_followup_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dimmingRegionAttackPhaseDispatch ── */
void dimming_region_attack_update(BattleObject *object, u32 sound_param, u32 attack_z);
PhaseTimerResult_sub_80BEDCC update_phase_timer(BattleObject *obj);

/* The object's current phase is a byte offset into the phase handler table. */
enum { PHASE_ATTACK_UPDATE = 0, PHASE_WAIT_battle_dimmingRegionAttackPhaseDispatch = 4 };

/* Run the current phase of a dimming region attack object: the attack update,
 * then the timed wait step. sound_param and attack_z are handed on to the attack update. */
void dispatch_dimming_region_attack_phase(BattleObject *object, u32 sound_param, u32 attack_z) {
    switch (object->CurPhase) {
    case PHASE_ATTACK_UPDATE:
        dimming_region_attack_update(object, sound_param, attack_z);
        break;
    case PHASE_WAIT_battle_dimmingRegionAttackPhaseDispatch:
        update_phase_timer(object);
        break;
    default: /* past the handler table: never happens */
        break;
    }
}

/* battle_dimmingRegionAttackPhaseDispatch(r5 = battle object, r2, r3) */
Next battle_dimmingRegionAttackPhaseDispatch(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    dispatch_dimming_region_attack_phase(G(BattleObject, R5), R2, R3);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_dimmingRegionAttackUpdate ── */
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);
DimmingRegionSpawn spawn_and_flag_region(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                         BattleObject *template_obj, u32 damage, u32 region_colors);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 incoming_value);
/* Frames into the attack: the damage region and the effects appear on one, the action ends after another. */
enum {
    DIMMING_ATTACK_HIT_FRAME = 9,
    DIMMING_ATTACK_LAST_FRAME = 0x15,
    DIMMING_ATTACK_SOUND = 0xB0,
    DIMMING_ATTACK_PARAMS = 0x10000, /* plus the variant's attack type */
    DIMMING_ATTACK_REGION_COLORS = 3,
    DIMMING_ATTACK_EFFECT = 0, /* type-4 battle object: effect */
    DIMMING_ATTACK_EFFECT_Z = 0x100000,
    DIMMING_ATTACK_EXTRA_PARAMS = 0x10A00,
    DIMMING_ATTACK_COLORED_VARIANT = 2 /* from this variant on, the effect gets a colour number */
};

/* First frame: play the sound, set the animation and spawn the temporary attack object. */
static void start_dimming_attack(BattleObject *object, u32 sound_param, u32 attack_z) {
    object->CurAnim = CUR_ANIM_ATTACK_START;
    play_sound_effect(DIMMING_ATTACK_SOUND, sound_param);
    u32 attack_type = byte_80BEDC6[object->Param3];
    /* the original leaves the table's address where the X goes */
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 attack =
        spawn_temp_attack((uintptr_t)byte_80BEDC6, sound_param, attack_z, DIMMING_ATTACK_PARAMS + attack_type, object,
                          &object->ExtraWord64, attack_type);
    object->ExtraWord64 = (uintptr_t)attack.object;
    object->Timer = 0;
    object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Hit frame: spawn the collision region on the panel in front, and its visual effect. */
static void strike_with_dimming_region(BattleObject *object) {
    u32 column = front_direction_of(object).facing_multiplier + object->PanelX;
    u32 row = object->PanelY;
    u32 variant = object->Param3;
    spawn_and_flag_region(column, row, object->Element, 0, byte_80BEDA8[variant], object,
                          object->DamageAndStaminaDamageCounterDisabler, DIMMING_ATTACK_REGION_COLORS);
    /* the effect's number, then whether it is mirrored, then its colour */
    u32 effect_params = (read_object_flip(object).flipped << 8) + byte_80BEDC0[variant];
    if (variant >= DIMMING_ATTACK_COLORED_VARIANT) {
        effect_params |= (variant - 1) << 16;
    }
    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(column, row);
    SpawnedBattleObject effect =
        spawn_type4(DIMMING_ATTACK_EFFECT, position.x, position.y, DIMMING_ATTACK_EFFECT_Z, effect_params);
    spawn_with_extra_vars(effect.list_head_or_slot_map, effect.neighbor_or_slot_mask, effect.z_or_pool_end,
                          DIMMING_ATTACK_EXTRA_PARAMS, DIMMING_ATTACK_REGION_COLORS);
}

/* Per-frame update of the dimming region attack. SOUND_PARAM and ATTACK_Z are for the first frame. */
void dimming_region_attack_update(BattleObject *object, u32 sound_param, u32 attack_z) {
    if (object->PhaseInitialized == 0) {
        start_dimming_attack(object, sound_param, attack_z);
    }
    if (object->Timer == DIMMING_ATTACK_HIT_FRAME) {
        strike_with_dimming_region(object);
    }
    u32 frame = object->Timer + 1;
    object->Timer = frame;
    if (frame > DIMMING_ATTACK_LAST_FRAME) {
        object->CurAction = CUR_ACTION_DIMMING_REGION;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_dimmingRegionAttackUpdate(r5 = battle object, r2, r3) */
Next battle_dimmingRegionAttackUpdate(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dimming_region_attack_update(G(BattleObject, R5), R2, R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80BEDCC ── */
/* Dimming-region attack wait for a battle object. On the first tick of the phase
 * it arms a half-second (30-frame) timer and marks the phase as initialized.
 * Each tick counts the timer down. When it runs out, the object's action is set
 * to the dimming region action and its phase is reset.
 * Returns the countdown value (0 once expired) and the timer value read before
 * the decrement, which the adapter needs for the flags. */

PhaseTimerResult_sub_80BEDCC update_phase_timer(BattleObject *obj) {
    /* First tick of this phase: arm the timer and mark the phase as started. */
    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count down. The 32-bit result is what the original's flags are based on. */
    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    if ((s32)remaining > 0) {
        return (PhaseTimerResult_sub_80BEDCC){remaining, timer};
    }

    /* Timer expired: start the dimming region action from its first phase. */
    obj->CurAction = CUR_ACTION_DIMMING_REGION;
    obj->CurPhaseAndPhaseInitialized = 0;
    return (PhaseTimerResult_sub_80BEDCC){0, timer};
}

Next sub_80BEDCC(void) {
    PhaseTimerResult_sub_80BEDCC step = update_phase_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_phaseSpawnFrontPanelElement ── */
FrontDirection front_direction_of(BattleObject *obj);
panel_attack_spawn_result spawn_panel_attack(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             u32 damageDisabler, BattleObject *parent);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);
u32 arm_object_if_ready(Rec_arm_object_if_ready_obj *obj);

enum {
    PANEL_ATTACK_ANIM = 0x0F,
    PANEL_ATTACK_DURATION = 0x46,
    PANEL_ATTACK_TRIGGER_TIME = 0x28,
    PANEL_ATTACK_SOUND = 0xBA,
    PANEL_ATTACK_SPAWN_PARAMS = 2,
    PANEL_ATTACK_OBJECT_FLAG = 0x10,
    PANEL_ATTACK_EXTRA_PARAMS = 0x10A00,
    ACTION_AFTER_ATTACK = 0x20
};

/* First frame: create the element attack on the panel in front of the object,
 * play its sound and spawn the accompanying extra-vars object. */
static void start_front_panel_element(BattleObject *obj, u32 extraVarsValue) {
    obj->CurAnim = PANEL_ATTACK_ANIM;

    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 panelX = direction + obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;
    panel_attack_spawn_result spawn =
        spawn_panel_attack(panelX, panelY, element, 0, PANEL_ATTACK_SPAWN_PARAMS, damage, obj);
    ObjectHeader *attack = spawn.spawned;

    u32 attackFlags = attack->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    attack->Flags = attackFlags;
    obj->ExtraWord68 = (uintptr_t)attack;

    play_sound_effect(PANEL_ATTACK_SOUND, PANEL_ATTACK_OBJECT_FLAG);
    obj->Timer = PANEL_ATTACK_DURATION;
    /* the extra-vars object is positioned with what is left over from the attack setup:
     * the attack's flags, the flag bit just set and the element returned by the spawn */
    spawn_with_extra_vars(attackFlags, PANEL_ATTACK_OBJECT_FLAG, spawn.element, PANEL_ATTACK_EXTRA_PARAMS,
                          extraVarsValue);

    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* AI phase: spawn an elemental attack on the front panel, trigger it partway
 * through the timer, and move to the next action when the timer runs out. */
void phase_spawn_front_panel_element(BattleObject *obj, u32 extraVarsValue) {
    if (obj->PhaseInitialized == 0) {
        start_front_panel_element(obj, extraVarsValue);
    }

    if (obj->Timer == PANEL_ATTACK_TRIGGER_TIME) {
        arm_object_if_ready((Rec_arm_object_if_ready_obj *)obj->ExtraObject68);
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining <= 0) {
        obj->CurAction = ACTION_AFTER_ATTACK;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next ai_phaseSpawnFrontPanelElement(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6;
    phase_spawn_front_panel_element(G(BattleObject, R5), R7);
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseHandler_80BEE62 ── */
AttackPhaseResult_battleObject_beginAttackPhaseAndWait_80BEEA2 wait_timer_step_battle_objectWaitTimerStep(
    BattleObject *object, u32 attackArg, u32 beginArg2, u32 beginArg3);
AttackPhaseResult_battleObject_beginAttackPhaseAndWait_80BEEA2 update_attack_phase(BattleObject *self, u32 r1, u32 r2,
                                                                                   u32 r3);
AnimPhaseResult set_anim_and_advance_phase(BattleObject *object, u32 animationCache);

/* Byte offsets into the phase handler table. */
enum { PHASE_WAIT_TIMER_battleObject_dispatchCurPhaseHandler_80BEE62 = 0, PHASE_BEGIN_ATTACK = 4, PHASE_SET_ANIM = 8 };

/* Run the handler for the battle object's current phase.
 * Each handler also receives its own code address from the table as its second
 * value; the two attack phase handlers pass two further values through. */
void run_current_phase_sub_80BEE62(BattleObject *object, u32 beginArg2, u32 beginArg3) {
    u32 phase = object->CurPhase;
    u32 handler = off_80BEE74[phase / sizeof(*off_80BEE74)]; /* Phase handler address table */

    switch (phase) {
    case PHASE_WAIT_TIMER_battleObject_dispatchCurPhaseHandler_80BEE62:
        wait_timer_step_battle_objectWaitTimerStep(object, handler, beginArg2, beginArg3);
        break;
    case PHASE_BEGIN_ATTACK:
        update_attack_phase(object, handler, beginArg2, beginArg3);
        break;
    case PHASE_SET_ANIM:
        set_anim_and_advance_phase(object, handler);
        break;
    default:
        break; /* no handler past the end of the table */
    }
}

/* battleObject_dispatchCurPhaseHandler_80BEE62(r5 = battle object) */
Next battleObject_dispatchCurPhaseHandler_80BEE62(void) {
    run_current_phase_sub_80BEE62(G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitTimerStep ── */
AttackPhaseResult_battleObject_beginAttackPhaseAndWait_80BEEA2 update_attack_phase(BattleObject *self, u32 r1, u32 r2,
                                                                                   u32 r3);

enum {
    WAIT_FRAMES_battle_objectWaitTimerStep = 10,
    NEXT_PHASE_battle_objectWaitTimerStep = 4,
};

/* Addends for encode_carry_overflow: one makes both carry and overflow, the other only overflows */
#define ADDEND_CARRY_AND_OVERFLOW 0x80000000u
#define ADDEND_OVERFLOW_ONLY      0x40000000u
/* Addend of -1: adding it to a value x gives x - 1 with carry set when x != 0 */
#define ADDEND_MINUS_ONE 0xFFFFFFFFu

/* Addend (used twice, or paired with -1) that reproduces a given carry/overflow pair.
 * Not static: other files call it directly. */
void encode_carry_overflow(WaitTimerResult_battle_objectWaitTimerStep *result, bool carry, bool overflow) {
    if (overflow) {
        /* ADDEND_CARRY_AND_OVERFLOW * 2 carries and overflows; ADDEND_OVERFLOW_ONLY * 2 only overflows */
        result->addendA = carry ? ADDEND_CARRY_AND_OVERFLOW : ADDEND_OVERFLOW_ONLY;
        result->addendB = result->addendA;
    } else {
        /* 1 + ADDEND_MINUS_ONE carries; 0 + ADDEND_MINUS_ONE does not */
        result->addendA = carry ? 1 : 0;
        result->addendB = ADDEND_MINUS_ONE;
    }
}

/* Wait 10 frames, then move the object on to its next phase and start its attack phase.
 * The result has the attack phase's layout: the value, the argument handed back, and the timer value
 * that is compared with 1. While waiting these are the frames left, the unchanged argument and the
 * timer before this frame's decrement. */
AttackPhaseResult_battleObject_beginAttackPhaseAndWait_80BEEA2 wait_timer_step_battle_objectWaitTimerStep(
    BattleObject *object, u32 attackArg, u32 beginArg2, u32 beginArg3) {
    if (object->PhaseInitialized == 0) {
        object->Timer = WAIT_FRAMES_battle_objectWaitTimerStep;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;

    if ((s32)remaining > 0) {
        return (AttackPhaseResult_battleObject_beginAttackPhaseAndWait_80BEEA2){remaining, attackArg, timer};
    }

    /* also resets PhaseInitialized, which shares this halfword */
    object->CurPhaseAndPhaseInitialized = NEXT_PHASE_battle_objectWaitTimerStep;
    return update_attack_phase(object, attackArg, beginArg2, beginArg3);
}

/* battle_objectWaitTimerStep: the battle object in R5; R1-R3 are passed on to the attack phase */
Next battle_objectWaitTimerStep(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    AttackPhaseResult_battleObject_beginAttackPhaseAndWait_80BEEA2 result =
        wait_timer_step_battle_objectWaitTimerStep(G(BattleObject, R5), R1, R2, R3);
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_beginAttackPhaseAndWait_80BEEA2 ── */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SpawnedBattleObject spawn_linked_type71(u32 x, u32 element, u32 z, u32 params, BattleObject *related_object,
                                        u32 damage_disabler, u32 *back_reference);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);

enum {
    TEMP_ATTACK_PARAMS_battleObject_beginAttackPhaseAndWait_80BEEA2 = 0x10120,
    TEMP_ATTACK_SPAWNED_VALUE = 0x14, /* what a successful attack spawn hands on to the next spawn */
    LINKED_OBJECT_Z = 0x100000,
    LINKED_OBJECT_PARAMS = 0x11E00,
    ATTACK_PHASE_SOUND = 0xF0,
    EXTRA_VARS_OBJECT_PARAMS_battleObject_beginAttackPhaseAndWait_80BEEA2 = 0x10A00,
    ATTACK_OBJECT_RAISE = 0x10000, /* 1.0 in fixed point, added to Y and Z */
    PHASE_AFTER_ATTACK = 8         /* also clears the phase-initialized flag */
};

/* First frame of the phase: start the animation, spawn the attack's helper objects, play its sound and
 * offset the object. */
static void start_attack_phase_sub_80BEEA2(BattleObject *self, u32 x, u32 y, u32 z) {
    self->CurAnim = CUR_ANIM_DELAY;

    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 attack =
        spawn_linked_temp_attack(x, y, z, TEMP_ATTACK_PARAMS_battleObject_beginAttackPhaseAndWait_80BEEA2, self,
                                 &self->ExtraWord64, CUR_ANIM_DELAY, &z);

    /* the attack spawn leaves this value behind, and the linked object takes it as its X */
    u32 linkedX = attack.object != NULL ? TEMP_ATTACK_SPAWNED_VALUE : CUR_ANIM_DELAY;

    u32 element = self->Element;
    u32 damage = self->DamageAndStaminaDamageCounterDisabler;
    SpawnedBattleObject linked =
        spawn_linked_type71(linkedX, element, LINKED_OBJECT_Z, LINKED_OBJECT_PARAMS, self, damage, &self->ExtraWord68);

    u32 linkedFlags = linked.object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    linked.object->Flags = linkedFlags;

    self->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    /* the sound parameter is the flag bit that was just set */
    play_sound_effect(ATTACK_PHASE_SOUND, OBJECT_FLAG_UPDATE_DURING_TIMESTOP);

    /* the extra-vars object is given the address of the linked object's back reference */
    spawn_with_extra_vars(linkedFlags, OBJECT_FLAG_UPDATE_DURING_TIMESTOP, linked.z_or_pool_end,
                          EXTRA_VARS_OBJECT_PARAMS_battleObject_beginAttackPhaseAndWait_80BEEA2,
                          (uintptr_t)&self->ExtraWord68);

    self->YCoord += ATTACK_OBJECT_RAISE;
    self->ZCoord += ATTACK_OBJECT_RAISE;
    self->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Run one frame of the attack phase: set up once, then count the timer down and
 * switch to phase 8 when it expires. */
AttackPhaseResult_battleObject_beginAttackPhaseAndWait_80BEEA2 update_attack_phase(BattleObject *self, u32 x, u32 y,
                                                                                   u32 z) {
    /* only the timer value from before this frame's countdown is reported */
    AttackPhaseResult_battleObject_beginAttackPhaseAndWait_80BEEA2 result = {0};

    if (self->PhaseInitialized == 0) {
        start_attack_phase_sub_80BEEA2(self, x, y, z);
    }

    result.oldTimer = self->Timer;
    s32 timeLeft = result.oldTimer - 1;
    self->Timer = timeLeft;

    if (timeLeft <= 0) {
        self->CurPhaseAndPhaseInitialized = PHASE_AFTER_ATTACK;
    }
    return result;
}

/* battleObject_beginAttackPhaseAndWait_80BEEA2(r5 = battle object */
Next battleObject_beginAttackPhaseAndWait_80BEEA2(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    update_attack_phase(G(BattleObject, R5), R1, R2, R3);
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_setAnimAndAdvancePhase ── */
u32 battle_set_object_anim(BattleObject *object, u32 anim);

enum { ANIM_PHASE_FRAMES = 10, ANIM_PHASE_NEXT_ACTION = 0x20 };

/* Start animation zero on the first frame and advance when the timer expires. */
AnimPhaseResult set_anim_and_advance_phase(BattleObject *object, u32 animationCache) {
    AnimPhaseResult result;

    if (object->PhaseInitialized == 0) {
        animationCache = battle_set_object_anim(object->ExtraObject64, 0);
        object->Timer = ANIM_PHASE_FRAMES;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.animationCache = animationCache;
    result.oldTimer = object->Timer;
    result.framesLeft = result.oldTimer - 1;
    object->Timer = result.framesLeft;

    if ((s32)result.framesLeft <= 0) {
        object->CurAction = ANIM_PHASE_NEXT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
        result.framesLeft = 0;
    }

    return result;
}

Next battle_setAnimAndAdvancePhase(void) {
    AnimPhaseResult result = set_anim_and_advance_phase(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurPhaseHandler_80BEF2C ── */
AttackUpdateResult_sub_80BEF48 update_dimming_attack(BattleObject *obj, u32 r1, u32 r2, u32 r3);
u32 wait_5_frames_phase(BattleObject *obj, u32 *timer_before);

/* Byte offsets into the table of phase handlers. */
enum { PHASE_DIMMING_ATTACK = 0, PHASE_WAIT_5_FRAMES = 4 };

/* Run the handler for the battle object's current phase.
 * Returns the values the handler leaves behind, plus its countdown timer as it
 * was before the tick (for the flags). The wait phase only produces a new first
 * value; the handler address and the two passed-through values stay as they were. */
AttackUpdateResult_sub_80BEF48 run_battle_object_phase_sub_80BEF2C(BattleObject *obj, u32 handler, u32 passed_second,
                                                                   u32 passed_third) {
    u32 phase = obj->CurPhase;
    u32 value = phase;
    u32 timer_before = 0;

    switch (phase) {
    case PHASE_DIMMING_ATTACK:
        return update_dimming_attack(obj, handler, passed_second, passed_third);
    case PHASE_WAIT_5_FRAMES:
        value = wait_5_frames_phase(obj, &timer_before);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }

    return (AttackUpdateResult_sub_80BEF48){value, handler, passed_second, passed_third, timer_before};
}

/* battleObject_runCurPhaseHandler_80BEF2C(r5 = battle object); results are whatever the phase handler leaves */
Next battleObject_runCurPhaseHandler_80BEF2C(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    /* Code under the handlers still sees the phase offset and handler address in r0 and r1. */
    R0 = G(BattleObject, R5)->CurPhase, R1 = off_80BEF40[R0 / sizeof(*off_80BEF40)];
    AttackUpdateResult_sub_80BEF48 result = run_battle_object_phase_sub_80BEF2C(G(BattleObject, R5), R1, R2, R3);
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    SET_FLAGS_CMP(result.timerBeforeTick, 1);
    SET_FLAGS_NZ(result.r0);
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickDimmingAttackPhase_80BEF48 ── */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80BEF48(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80BEF48;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80BEF48 call_object_getCoordinatesForPanels_sub_80BEF48(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80BEF48){result.x, result.y};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80BEF48(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
DimmingRegionSpawn spawn_and_flag_region(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                         BattleObject *template_obj, u32 damage, u32 region_colors);
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);

#define SOUND_ATTACK_START                                                0x11F
#define TEMP_ATTACK_PARAMS                                                0x1002A
#define EFFECT_PARAMS_BASE                                                0x44
#define EFFECT_HEIGHT_sub_80BEF48                                         0x100000
#define ATTACK_DURATION_sub_80BEF48                                       0x15
#define ATTACK_HIT_FRAME                                                  0xC
#define DIMMING_REGION_PARAMS_sub_80BEF48                                 0x405FF04
#define DIMMING_REGION_HEIGHT                                             0x100000
#define DIMMING_REGION_COLORS_battleObject_tickDimmingAttackPhase_80BEF48 3
#define EXTRA_VARS_PARAMS                                                 0x10A00
#define PHASE_AFTER_ATTACK_battleObject_tickDimmingAttackPhase_80BEF48    4

/* Attack update: set up on the first frame, hit the panel ahead on ATTACK_HIT_FRAME,
 * and move to the next phase once the timer runs out. The incoming position is used
 * for the temporary attack object spawned on the first frame. */
AttackUpdateResult_sub_80BEF48 update_dimming_attack(BattleObject *obj, u32 attack_x, u32 attack_y, u32 attack_z) {
    u32 timer;
    u32 countdown;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_ATTACK_START;
        play_sound_effect(SOUND_ATTACK_START, attack_y);

        /* the spawned object's pointer is stored in the extra word of this object */
        spawn_linked_temp_attack(attack_x, attack_y, attack_z, TEMP_ATTACK_PARAMS, obj, &obj->ExtraWord64,
                                 SOUND_ATTACK_START, &attack_z);

        u32 effectParams = (call_object_getFlip_sub_80BEF48(obj) << 8) + EFFECT_PARAMS_BASE;
        call_object_getCoordinatesForPanels_result_sub_80BEF48 coords =
            call_object_getCoordinatesForPanels_sub_80BEF48(obj->PanelX, obj->PanelY);
        spawn_effect_object_0(coords.x, coords.y, EFFECT_HEIGHT_sub_80BEF48, effectParams);

        obj->Timer = ATTACK_DURATION_sub_80BEF48;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Timer == ATTACK_HIT_FRAME) {
        u32 targetX = call_object_getFrontDirection_sub_80BEF48(obj) + obj->PanelX;
        u32 targetY = obj->PanelY;

        DimmingRegionSpawn region =
            spawn_and_flag_region(targetX, targetY, obj->Element, DIMMING_REGION_HEIGHT,
                                  DIMMING_REGION_PARAMS_sub_80BEF48, obj, obj->DamageAndStaminaDamageCounterDisabler,
                                  DIMMING_REGION_COLORS_battleObject_tickDimmingAttackPhase_80BEF48);

        spawn_with_extra_vars(targetY, region.region_result.aux2, region.element, EXTRA_VARS_PARAMS,
                              DIMMING_REGION_COLORS_battleObject_tickDimmingAttackPhase_80BEF48);
    }

    /* count the timer down; finish the phase when it goes negative */
    timer = obj->Timer;
    countdown = timer - 1;
    obj->Timer = countdown;
    if ((s32)countdown < 0) {
        countdown = PHASE_AFTER_ATTACK_battleObject_tickDimmingAttackPhase_80BEF48;
        obj->CurPhaseAndPhaseInitialized = countdown;
    }

    /* the countdown's last value, the attack position, and the timer before this tick */
    AttackUpdateResult_sub_80BEF48 result = {countdown, attack_x, attack_y, attack_z, timer};
    return result;
}

/* battleObject_tickDimmingAttackPhase_80BEF48(r5 = battle object; r1-r3 = attack position) -> r0-r3, flags; r4-r7 preserved */
Next battleObject_tickDimmingAttackPhase_80BEF48(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7; /* the callees overwrite these */
    AttackUpdateResult_sub_80BEF48 result = update_dimming_attack(G(BattleObject, R5), R1, R2, R3);
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    SET_FLAGS_CMP(result.timerBeforeTick, 1); /* C and V from the countdown's subtract */
    SET_FLAGS_NZ(result.r0);                  /* N and Z from the last value in r0 */
    RETURN_TO_CALLER();
}

/* ── battle_phaseWait5Frames ── */
enum { WAIT_FRAMES_battle_phaseWait5Frames = 5, ACTION_AFTER_WAIT_battle_phaseWait5Frames = 0x20 };

/* Battle object phase: count down a 5-frame wait, then switch to action 0x20
 * with its phase reset.
 * *timer_before gets the timer value the countdown started from this frame.
 * Returns the decremented timer while waiting, or 0 once the wait is over. */
u32 wait_5_frames_phase(BattleObject *obj, u32 *timer_before) {
    u32 timer;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = WAIT_FRAMES_battle_phaseWait5Frames;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    timer = obj->Timer;
    *timer_before = timer;
    obj->Timer = timer - 1;

    /* The timer was already 0, so the countdown went negative: wait is over */
    if (timer == 0) {
        obj->CurAction = ACTION_AFTER_WAIT_battle_phaseWait5Frames;
        obj->CurPhaseAndPhaseInitialized = 0;
        return 0;
    }
    return timer - 1;
}

Next battle_phaseWait5Frames(void) {
    u32 timer_before;

    wait_5_frames_phase(G(BattleObject, R5), &timer_before);
    RETURN_TO_CALLER();
}

/* ── battle_updateQuakePanelByPhase ── */
/* the handlers of off_80BEFF4 (typed functions, called directly) */
ChargeShotStep update_charge_shot(BattleObject *obj, u32 r1);
void update_quake_panel_attack(BattleObject *object);
WaitTick tick_wait_then_change_action(BattleObject *object);
/* Selectors of off_80BEFF4 (a byte offset; the ROM words, in order: 0x080bf001, 0x080bf07b, 0x080bf0f9). */
enum {
    RUN_BATTLE_QUAKE_PANEL_CHARGE_SHOT_TICK_80BF000 = 0,
    RUN_BATTLE_UPDATE_QUAKE_PANEL_ATTACK_OBJECT = 4,
    RUN_BATTLE_QUAKE_PANEL_WAIT_TICK_80BF0F8 = 8,
};

/* Run the quake panel attack object's routine for its current phase.
 * CurPhase is a byte offset into the handler table (0, 4 or 8):
 * battle_quakePanelChargeShotTick_80BF000, battle_updateQuakePanelAttackObject, battle_quakePanelWaitTick_80BF0F8. */
void update_quake_panel_by_phase(BattleObject *object) {
    u32 phase = object->CurPhase;
    /* Table of quake panel phase handler addresses */

    switch (phase) {
    case RUN_BATTLE_QUAKE_PANEL_CHARGE_SHOT_TICK_80BF000:
        update_charge_shot(object, 0);
        break;
    case RUN_BATTLE_UPDATE_QUAKE_PANEL_ATTACK_OBJECT:
        update_quake_panel_attack(object);
        break;
    case RUN_BATTLE_QUAKE_PANEL_WAIT_TICK_80BF0F8:
        tick_wait_then_change_action(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battle_updateQuakePanelByPhase(r5 = battle object) */
Next battle_updateQuakePanelByPhase(void) {
    update_quake_panel_by_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_quakePanelChargeShotTick_80BF000 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
typedef struct {
    u32 x;
    u32 y;
} call_getBattleArmPositionMaybe_8018810_result_sub_80BF000;
/* generated wrapper: getBattleArmPositionMaybe_8018810 calls its typed function get_battle_arm_position directly (C values, no guest registers) */
static inline call_getBattleArmPositionMaybe_8018810_result_sub_80BF000
call_getBattleArmPositionMaybe_8018810_sub_80BF000(u32 r0, u32 pose, u32 facing_a, u32 facing_b) {
    ArmPosition_getBattleArmPositionMaybe_8018810 result = get_battle_arm_position((s32)r0, pose, facing_a, facing_b);
    return (call_getBattleArmPositionMaybe_8018810_result_sub_80BF000){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80BF000(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    CHARGE_START_FRAME = 0x46, /* attack fires once the charge has run this long */
    ATTACK_END_FRAME = 0x5A,
    EFFECT_CHARGING = 0x4E,
    EFFECT_FIRING = 0x4F,
    FIRING_EFFECT_FRAMES = 0x14,
    PHASE_AFTER_SHOT = 4 /* phase entered once the attack is over */
};

/* Spawn an effect at the object's arm (buster) position, set its lifetime and play a sound. */
static void spawn_arm_effect_sub_80BF000(BattleObject *obj, u32 effect_id, u32 lifetime, u32 sound) {
    call_getBattleArmPositionMaybe_8018810_result_sub_80BF000 arm =
        call_getBattleArmPositionMaybe_8018810_sub_80BF000(obj->NameID, 0, obj->Alliance, obj->DirectionFlip);

    /* Arm offsets are whole pixels; object coordinates are 16.16 fixed point. */
    u32 x = obj->XCoord + (arm.x << 16);
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord + (arm.y << 16);

    BattleObject *effect = spawn_effect_object_0(x, y, z, effect_id);
    effect->Timer = lifetime;

    /* The sound's second argument is the effect's Y coordinate, left over from the spawn. */
    call_PlaySoundEffect_sub_80BF000(sound, y);
}

/* Charge-shot attack: show the charging effect, fire at frame 0x46, and move to
 * the next phase after frame 0x5A. Only the advanced frame count is reported. */
ChargeShotStep update_charge_shot(BattleObject *obj, u32 unused) {
    ChargeShotStep step = {0};

    if (obj->PhaseInitialized == 0) {
        obj->Timer = 0;
        spawn_arm_effect_sub_80BF000(obj, EFFECT_CHARGING, CHARGE_START_FRAME, SOUND_BUSTER_CHARGE);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED; /* the charging effect has been started */
    }

    if (obj->Timer == CHARGE_START_FRAME) {
        spawn_arm_effect_sub_80BF000(obj, EFFECT_FIRING, FIRING_EFFECT_FRAMES, SOUND_UNK_72);
    }

    step.timer = obj->Timer + 1;
    obj->Timer = step.timer;

    if (step.timer > ATTACK_END_FRAME) {
        obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_SHOT;
    }
    return step;
}

/* battle_quakePanelChargeShotTick_80BF000(r5 = battle object) */
Next battle_quakePanelChargeShotTick_80BF000(void) {
    update_charge_shot(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_updateQuakePanelAttackObject ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
DimmingRegionSpawn spawn_and_flag_region(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                         BattleObject *template_obj, u32 damage, u32 region_colors);
PatternSpawnOutcome spawn_pattern_object_with_scratch(u32 selector, u32 timer, u32 spawn_y, u32 spawn_z,
                                                      u32 spawn_params, BattleObject *caller, u32 *checked_index);

enum {
    QUAKE_ANIM = 0xC,
    QUAKE_HIT_FRAME = 4, /* frame on which the quake strikes */
    QUAKE_LAST_FRAME = 0x3C,
    QUAKE_NEXT_PHASE = 8, /* also clears the phase-initialized flag */
    QUAKE_REGION_COLORS_battle_updateQuakePanelAttackObject = 3,
    QUAKE_PATTERN_TIMER = 2,
    QUAKE_PATTERN_PARAMS = 1,
    QUAKE_SHAKE_MAGNITUDE_battle_updateQuakePanelAttackObject = 3,
    QUAKE_SHAKE_FRAMES = 0x1E,
    QUAKE_EXTRA_PARAMS = 0x12300,
    SOUND_QUAKE = 0xC3
};

/* The quake strikes: hit the panels, shake the camera and play the sound. */
static void trigger_quake(BattleObject *object) {
    u32 region_params = byte_80BF0F0[object->Alliance];
    DimmingRegionSpawn region = spawn_and_flag_region(
        object->PanelX, object->PanelY, object->Element, object->ZCoord, region_params, object,
        object->DamageAndStaminaDamageCounterDisabler, QUAKE_REGION_COLORS_battle_updateQuakePanelAttackObject);
    u32 extra_z = 0;
    PatternSpawnOutcome pattern = spawn_pattern_object_with_scratch(
        region_params, QUAKE_PATTERN_TIMER, region.region_result.aux2, 0, QUAKE_PATTERN_PARAMS, object, &extra_z);
    extra_z = (extra_z & pattern.scratch_keep) | pattern.scratch_value;
    u32 camera = camera_initShakeEffect(QUAKE_SHAKE_MAGNITUDE_battle_updateQuakePanelAttackObject, QUAKE_SHAKE_FRAMES);
    SpawnExtraOutcome extra = spawn_with_extra_vars(QUAKE_SHAKE_FRAMES, camera, extra_z, QUAKE_EXTRA_PARAMS,
                                                    QUAKE_REGION_COLORS_battle_updateQuakePanelAttackObject);
    play_sound_effect(SOUND_QUAKE, extra.pair.added_flags_or_slot_mask);
}

/* Per-frame update of the quake panel attack: strike on one frame (only if Param4 is 0), then wait for the next
 * phase. */
void update_quake_panel_attack(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->CurAnim = QUAKE_ANIM;
        object->Timer = 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }
    if (object->Timer == QUAKE_HIT_FRAME && object->Param4 == 0) {
        trigger_quake(object);
    }
    u32 frame = object->Timer + 1;
    object->Timer = frame;
    if (frame > QUAKE_LAST_FRAME) {
        object->CurPhaseAndPhaseInitialized = QUAKE_NEXT_PHASE;
    }
}

/* battle_updateQuakePanelAttackObject(r5 = battle object) */
Next battle_updateQuakePanelAttackObject(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_quake_panel_attack(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_quakePanelWaitTick_80BF0F8 ── */
enum {
    WAIT_FRAMES_sub_80BF0F8 = 0x1E,
    NEXT_ACTION_sub_80BF0F8 = 0x20,
};

/* Wait phase of a battle object: arm a 30-frame timer on the first call, count it down,
 * and once it runs past zero move on to the next action with its phase reset. */
WaitTick tick_wait_then_change_action(BattleObject *object) {
    WaitTick tick;

    if (object->PhaseInitialized == 0) {
        object->Timer = WAIT_FRAMES_sub_80BF0F8;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    tick.timer_before = object->Timer;
    tick.timer_after = tick.timer_before - 1;
    object->Timer = tick.timer_after;

    if ((s32)tick.timer_after < 0) {
        object->CurAction = NEXT_ACTION_sub_80BF0F8;
        tick.timer_after = 0;
        object->CurPhaseAndPhaseInitialized = tick.timer_after;
    }
    return tick;
}

Next battle_quakePanelWaitTick_80BF0F8(void) {
    WaitTick tick = tick_wait_then_change_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateTimedExpire ── */
void reset_battle_object_phase(BattleObject *battle_object);
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
void teardown_run(u32 kind, u32 slot, u32 entry_r5);

/* Battle object state: hold animation 4 for 3 frames, then hide the object and destroy it.
 * phase_reset_value receives what the phase counter reset hands back, if there was an object to reset. */
bool battle_state_timed_expire(BattleObject *object, u32 object_address, u32 *phase_reset_value) {
    /* First frame of this phase: set the animation and start the countdown */
    if (object->PhaseInitialized == 0) {
        object->CurAnim = CUR_ANIM_DESPAWN;
        reset_battle_object_phase(object->ExtraObject64);
        /* With no object the reset does nothing */
        if (object->ExtraWord64 != 0) {
            *phase_reset_value = PHASE_NOT_INITIALIZED;
        }
        object->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 time_left = object->Timer - 1;
    object->Timer = time_left;
    if (time_left > 0) {
        return true;
    }

    /* Time is up: hide the object */
    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    /* Clear the byte that ExtraVars points to, if there is one */
    u8 *linked_byte = object->ExtraBytes60;
    if (linked_byte != NULL) {
        *linked_byte = 0;
    }

    /* Run the teardown for this kind of actor, then switch to the destroy state */
    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(object->NameID);
    teardown_run(actor.actor_type, actor.ai_index, object_address);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    return false;
}

Next battle_stateTimedExpire(void) {
    bool result = battle_state_timed_expire(G(BattleObject, R5), R5, &R1);
    /* While waiting: C set and V clear (countdown subtraction). Expired: as the teardown left them. */
    cpu.c = CARRY_FLAG() || result;
    cpu.v = OVERFLOW_FLAG() && !result;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType23ObjectWithProps ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define TYPE23_OBJECT_ID   0x23
#define TYPE23_HEADER_FLAG 0x10

/* Spawn type-1 object #0x23 on a panel, linked to `parent` and facing the same way.
 * panelY, element and z also reach the spawner as its x, y and z arguments.
 * If no object could be spawned, nothing is written. */
SpawnType23Result spawn_type23_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                      u32 damage, u8 *extraVars) {
    BattleObject *object = spawn_type1(TYPE23_OBJECT_ID, panelY, element, z, params).object;

    if (object == NULL) {
        return (SpawnType23Result){object, panelX, panelY, element, (uintptr_t)parent};
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->RelatedObject1Ptr = parent;
    object->ExtraWord60 = (uintptr_t)extraVars;
    /* if ExtraVars is a pointer, mark the byte it points to */
    if (extraVars != NULL) {
        *extraVars = 1;
    }

    /* inherit the parent's alliance and facing */
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    u32 headerFlags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = headerFlags;

    return (SpawnType23Result){object, TYPE23_HEADER_FLAG, headerFlags, element, (uintptr_t)parent};
}

/* battle_spawnType23ObjectWithProps(r0 = panel X, r1 = panel Y, r2 = element, r3 = z,
 * r4 = params, r5 = parent, r6 = damage, r7 = extra vars) -> r0 = object */
Next battle_spawnType23ObjectWithProps(void) {
    SpawnType23Result result = spawn_type23_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u8, R7));
    R0 = (u32)(uintptr_t)result.object;
    R2 = result.r2;
    R3 = result.r3;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelInHalf ── */
u32 flip_direction(u32 a, u32 b);
u32 get_panels_filtered_object_getPanelsFiltered(u32 required, u32 excluded, u8 *list);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PositiveRngResult step_positive_rng(void);

enum {
    PANEL_BUFFER_SIZE = 0x1C,         /* room for the filtered list and the candidate list */
    CANDIDATE_LIST_OFFSET = 8,        /* the candidate list starts inside the buffer, after this many list bytes */
    PANEL_COLUMN_MASK = 7,            /* column bits of a packed panel */
    PANEL_WANTED_FLAGS = 0x10,        /* flags a pickable panel must have */
    PANEL_UNWANTED_FLAGS = 0x0F800000 /* flags a pickable panel must not have */
};

/* Pick a random panel on one half of the field. A panel qualifies if the related
 * object stands on it or if it passes the panel parameter check.
 * Panels are packed one per byte as column | row << 4. */
PickedPanel_battle_pickRandomPanelInHalf pick_random_panel_in_half(u32 flip, BattleObject *object) {
    /* The two lists overlap: a long filtered list is partly overwritten by the candidates. */
    u8 panelList[PANEL_BUFFER_SIZE];
    u8 *candidates = &panelList[CANDIDATE_LIST_OFFSET];
    PickedPanel_battle_pickRandomPanelInHalf result;

    u32 directionFlip = object->DirectionFlip ^ flip;
    u32 columnOffset = flip_direction(object->Alliance, directionFlip);

    /* Each alliance has its own pair of panel filter words */
    const Rec_off_80BF224 *filter = &off_80BF224[object->Alliance];
    u32 required = filter->unk_00;
    u32 forbidden = filter->unk_04;

    u32 panelCount = get_panels_filtered_object_getPanelsFiltered(required, forbidden, panelList);
    result.column = panelCount;
    result.row = 0;
    result.requiredOrSeed = required;
    result.excludedOrIndex = forbidden;
    if (panelCount == 0) {
        return result;
    }

    u32 candidateCount = 0;
    u32 i = 0;
    do {
        u32 packed = panelList[i];
        u32 row = packed >> 4;
        u32 column = (packed & PANEL_COLUMN_MASK) + columnOffset;
        BattleObject *related = object->RelatedObject1Ptr;
        bool usable = related->PanelX == column && related->PanelY == row;

        if (!usable) {
            result.excludedOrIndex = PANEL_UNWANTED_FLAGS;
            PanelTest test = test_panel_with_checked_index(column, row, PANEL_WANTED_FLAGS, PANEL_UNWANTED_FLAGS,
                                                           &result.excludedOrIndex);
            result.requiredOrSeed = A__object_getPanelDataOffset + 1;
            result.row = test.check.panel_aux;
            usable = test.check.result != 0;
        }
        if (usable) {
            candidates[candidateCount] = column | (row << 4);
            candidateCount++;
        }
        i++;
    } while (i < panelCount);

    result.column = candidateCount;
    if (candidateCount == 0) {
        return result;
    }

    PositiveRngResult rng = step_positive_rng();
    BiosDivision division = bios_divide(rng.value, candidateCount);
    u32 picked = candidates[division.remainder];
    result.column = picked & PANEL_COLUMN_MASK;
    result.row = picked >> 4;
    result.requiredOrSeed = rng.seed_shl1;
    result.excludedOrIndex = division.magnitude;
    return result;
}

/* battle_pickRandomPanelInHalf(r0 = flip, r5 = battle object) -> r0 = column, r1 = row */
Next battle_pickRandomPanelInHalf(void) {
    PickedPanel_battle_pickRandomPanelInHalf pick = pick_random_panel_in_half(R0, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R2 = pick.requiredOrSeed;
    R3 = pick.excludedOrIndex;
    RETURN_TO_CALLER();
}
