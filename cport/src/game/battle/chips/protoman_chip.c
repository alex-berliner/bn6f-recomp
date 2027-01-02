/*
 * battle/chips/protoman_chip.c
 * The ProtoMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x3c_80C26F0 ── */
void init_object_sprite_and_update(BattleObject *object);
void update_object_by_action_object_updateByAction(BattleObject *object, ObjectHeader *header, u32 palette_record,
                                                   u32 last_value, bool carry, bool overflow);
void release_flag_and_free_object(BattleObject *object);

/* Run the battle object's handler for its current state: set up its sprite, run its
 * per-frame update, or release the owner's flag and free it.
 * The remaining arguments are only handed on to the handlers that take them. */
static void run_object_state_t1_0x3c_80C26F0(BattleObject *object, ObjectHeader *header, u32 palette_record,
                                             u32 last_value, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_and_update(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_by_action_object_updateByAction(object, header, palette_record, last_value, carry, overflow);
        break;
    case CUR_STATE_DESTROY:
        release_flag_and_free_object(object);
        break;
    default:
        break; /* no handler: outside the state table */
    }
}

/* t1_0x3c_80C26F0(r5 = battle object); results are whatever the state handler leaves */
Next t1_0x3c_80C26F0(void) {
    u32 saved_r4 = R4;
    run_object_state_t1_0x3c_80C26F0(G(BattleObject, R5), G(ObjectHeader, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAtPanel_80C2710 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
void set_coordinates_from_panels(BattleObject *battleObject);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
void update_object_by_action_object_updateByAction(BattleObject *object, ObjectHeader *header, u32 palette_record,
                                                   u32 last_value, bool carry, bool overflow);

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAtPanel_80C2710 = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAtPanel_80C2710 = 8,
    OBJECT_SPRITE_INDEX_battleObject_initSpriteAtPanel_80C2710 = 0xB,
    OBJECT_INITIAL_COLOR_SHADER = 0x7FFF
};

/* Set up this object's battle sprite (animation 0, panel position, facing, palette and
 * colour shader), mark it visible, enter the update state and run its first update. */
void init_object_sprite_and_update(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    u32 object_addr = (uintptr_t)object;

    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAtPanel_80C2710,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAtPanel_80C2710,
                                   OBJECT_SPRITE_INDEX_battleObject_initSpriteAtPanel_80C2710, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* Start on animation 0 */
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* Place it on its panel, at ground height */
    set_coordinates_from_panels(object);
    object->ZCoord = 0;

    u32 facing = read_object_flip(object).flipped;
    SpriteFlipResult sprite_flip = set_sprite_flip_sprite_setFlip(facing, object_addr);

    u32 palette = dword_80C276C[object->Param1];
    set_sprite_palette(palette, header);
    u32 shader_offset = set_color_shader(OBJECT_INITIAL_COLOR_SHADER, header);

    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* The first update takes over the values left by the flip and colour shader setup,
     * including the carry and overflow of locating the shader's sprite data */
    u32 shader_sprite = object_addr + shader_offset;
    bool carry = shader_sprite < shader_offset;
    bool overflow = ((~(shader_offset ^ object_addr) & (shader_offset ^ shader_sprite)) >> 31) != 0;
    update_object_by_action_object_updateByAction(object, header, sprite_flip.flip, shader_sprite, carry, overflow);
}

Next battleObject_initSpriteAtPanel_80C2710(void) {
    u32 saved_r4 = R4;
    init_object_sprite_and_update(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_updateByAction ── */
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);
void apply_object_color_shader(BattleObject *object, ObjectHeader *object_addr);
void run_attack_phase_sub_80C2854(BattleObject *obj);
void run_current_phase_battleObject_runCurPhaseHandler_80C2798(BattleObject *object, u32 sound_param);
void update_timed_effect_sub_80C29FC(BattleObject *object, bool carry, bool overflow);

/* Values of CurAction: byte offsets into the handler table off_80C2788. */
enum {
    ACTION_RUN_CURRENT_PHASE = 0,
    ACTION_ATTACK_PHASE = 4,
    ACTION_TIMED_EFFECT = 8,
};

/* Per-frame update of a battle object: act according to CurAction, then advance its sprite (respecting timestop) and
 * apply its color shader. */
void update_object_by_action_object_updateByAction(BattleObject *object, ObjectHeader *header, u32 palette_record,
                                                   u32 last_value, bool carry, bool overflow) {
    switch (object->CurAction) {
    case ACTION_RUN_CURRENT_PHASE:
        run_current_phase_battleObject_runCurPhaseHandler_80C2798(object, 0);
        break;
    case ACTION_ATTACK_PHASE:
        run_attack_phase_sub_80C2854(object);
        break;
    case ACTION_TIMED_EFFECT:
        update_timed_effect_sub_80C29FC(object, false, false);
        break;
    default: /* out of domain: the handler table has only the three entries above */
        break;
    }
    advance_sprite_timestop(header, header, object, palette_record, last_value, carry, overflow);
    apply_object_color_shader(object, header);
}

/* object_updateByAction(r5 = battle object) */
Next object_updateByAction(void) {
    u32 saved_r4 = R4;
    update_object_by_action_object_updateByAction(G(BattleObject, R5), G(ObjectHeader, R5), R2, R3, CARRY_FLAG(),
                                                  OVERFLOW_FLAG());
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurPhaseHandler_80C2798 ── */
/* the handlers of off_80C27AC (typed functions, called directly) */
void hit_flash_update(BattleObject *object, u32 sound_param);
void wait_then_step_forward(BattleObject *obj);
/* Selectors of off_80C27AC (a byte offset; the ROM words, in order: 0x080c27b5, 0x080c2805). */
enum {
    RUN_BATTLE_HIT_FLASH_PHASE_HANDLER = 0,
    RUN_OBJECT_WAIT_THEN_STEP_FORWARD = 4,
};

/* Run the handler for the battle object's current phase. CurPhase is already a
 * byte offset into the handler table. */
void run_current_phase_battleObject_runCurPhaseHandler_80C2798(BattleObject *object, u32 sound_param) {
    u32 phase = object->CurPhase;
    /* ROM table of phase handler addresses at off_80C27AC. */

    switch (phase) {
    case RUN_BATTLE_HIT_FLASH_PHASE_HANDLER:
        hit_flash_update(object, sound_param);
        break;
    case RUN_OBJECT_WAIT_THEN_STEP_FORWARD:
        wait_then_step_forward(object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battleObject_runCurPhaseHandler_80C2798(r5 = battle object); results are whatever the phase handler leaves */
Next battleObject_runCurPhaseHandler_80C2798(void) {
    run_current_phase_battleObject_runCurPhaseHandler_80C2798(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_hitFlashPhaseHandler ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    HIT_FLASH_SOUND = 0x94,
    HIT_FLASH_DURATION = 0x1F, /* effect timer value at the start of the flash */
    HIT_FLASH_TIMER_STEP = 2,  /* taken off the effect timer each frame */
    HIT_FLASH_NEXT_PHASE = 4
};

/* Hit flash: play the sound, then blink the object every other frame until
 * the effect timer runs out, and move on to the next phase. */
void hit_flash_update(BattleObject *object, u32 sound_param) {
    if (object->PhaseInitialized == 0) {
        object->WobbleOrEffectTimer = HIT_FLASH_DURATION;
        play_sound_effect(HIT_FLASH_SOUND, sound_param);
        object->Timer = 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Visible on even frames, hidden on odd ones */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    if (++object->Timer & 1) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    s32 time_left = object->WobbleOrEffectTimer - HIT_FLASH_TIMER_STEP;
    object->WobbleOrEffectTimer = time_left;
    if (time_left > 0) {
        return;
    }

    /* Flash finished: leave the object visible and advance the phase */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->WobbleOrEffectTimer = 0;
    object->CurPhaseAndPhaseInitialized = HIT_FLASH_NEXT_PHASE;
}

/* battle_hitFlashPhaseHandler(r5 = battle object, r2 = passed to PlaySoundEffect) */
Next battle_hitFlashPhaseHandler(void) {
    hit_flash_update(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_waitThenStepForward ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_waitThenStepForward(u32 object, u32 aux, u32 wanted_set,
                                                                              u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_waitThenStepForward(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_object_waitThenStepForward(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

enum {
    STEP_REQUIRED_PANEL_FLAGS = 0x10 /* flags the current panel must have to step forward */
};

/* Wait 30 frames, then start a one-panel step forward. The object is destroyed
 * instead if the panel check on its current panel fails. */
void wait_then_step_forward(BattleObject *obj) {
    /* first frame: start the wait */
    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* count down */
    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;
    if (timeLeft > 0) {
        return;
    }

    if (!call_object_checkPanelParameters_object_waitThenStepForward(obj->PanelX, obj->PanelY,
                                                                     STEP_REQUIRED_PANEL_FLAGS, 0)) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* target the panel in front and switch to action 4 */
    u32 direction = call_object_getFrontDirection_object_waitThenStepForward(obj);
    obj->FuturePanelX = obj->PanelX + direction;
    obj->FuturePanelY = 1;
    obj->ExtraWord68 = 1;

    obj->ExtraWord6c = call_object_getFlip_object_waitThenStepForward(obj);
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* object_waitThenStepForward(r5 = battle object) */
Next object_waitThenStepForward(void) {
    wait_then_step_forward(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchAttackPhase_80C2854 ── */
ForwardMoveResult find_forward_move_panel(BattleObject *obj, u32 entryCheckedSet, u32 entryCheckedClear);
u32 wait_3_frames_to_phase_8(BattleObject *object);
u32 step_back_one_panel(BattleObject *obj, u32 object_ref);
SpawnPhaseResult phase_spawn_attack_and_effect(BattleObject *obj, u32 attack_x, u32 attack_y, u32 attack_z);

/* Attack phases, as byte offsets into the handler table. */
enum {
    PHASE_FIND_PANEL = 0,
    PHASE_WAIT_battleObject_dispatchAttackPhase_80C2854 = 4,
    PHASE_STEP_BACK = 8,
    PHASE_SPAWN_ATTACK = 12
};

/* Run the current phase of this battle object's attack:
 *   find a panel to move forward to,
 *   wait 3 frames, then go to the step back,
 *   step back one panel,
 *   spawn the attack and its effect.
 * The two entry values are handed on to the panel search and the attack spawn.
 * Returns the object reference, or what the step back phase hands back in its place. */
static u32 dispatch_attack_phase(BattleObject *obj, u32 object_ref, u32 entry_value_a, u32 entry_value_b) {
    switch (obj->CurPhase) {
    case PHASE_FIND_PANEL:
        find_forward_move_panel(obj, entry_value_a, entry_value_b);
        break;
    case PHASE_WAIT_battleObject_dispatchAttackPhase_80C2854:
        wait_3_frames_to_phase_8(obj);
        break;
    case PHASE_STEP_BACK:
        return step_back_one_panel(obj, object_ref);
    case PHASE_SPAWN_ATTACK: {
        /* the spawn's first coordinate is the code address in its own handler table entry */
        u32 spawn_handler = attack_phase_handlers[PHASE_SPAWN_ATTACK / sizeof(u32)];
        phase_spawn_attack_and_effect(obj, spawn_handler, entry_value_a, entry_value_b);
        break;
    }
    default:
        break; /* past the end of the table: out of domain */
    }
    return object_ref;
}

void run_attack_phase_sub_80C2854(BattleObject *obj) {
    dispatch_attack_phase(obj, 0, 0, 0);
}

/* battleObject_dispatchAttackPhase_80C2854(r5 = the battle object, r2, r3 = values handed on to the phase) -> r5 */
Next battleObject_dispatchAttackPhase_80C2854(void) {
    u32 saved_r4 = R4;
    R5 = dispatch_attack_phase(G(BattleObject, R5), R5, R2, R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_findForwardMovePanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
FrontDirection front_direction_of(BattleObject *obj);

enum {
    SEARCH_FIRST_COLUMN = 1,
    SEARCH_LAST_COLUMN = 6,
    SEARCH_FIRST_ROW = 1,
    SEARCH_LAST_ROW = 3,
    TARGET_PANEL_WANTED_CLEAR = 0,        /* the target panel has no forbidden flags */
    BEHIND_PANEL_WANTED_SET = 0x10,       /* flags the panel behind the target must have */
    BEHIND_PANEL_WANTED_CLEAR = 0xF800000 /* flags the panel behind the target must not have */
};

/* No panel to move to: reset the AI phase and switch to the delay/wait action.
 * The search result is the new action, the row reached, the last panel check's values
 * and the operands of the last compare. */
static ForwardMoveResult give_up_forward_move(BattleObject *obj, u32 row, u32 checkedSet, u32 checkedClear, u32 cmpLhs,
                                              u32 cmpRhs) {
    obj->CurPhaseAndPhaseInitialized = 0;
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    return (ForwardMoveResult){CUR_ACTION_DELAY_WAIT, row, checkedSet, checkedClear, cmpLhs, cmpRhs};
}

/* Search for a panel to move forward to, starting at the planned (future) panel.
 * Rows 1..3 of a column are tried before stepping one column forward.
 * A panel qualifies if this side may stand on it and the panel behind it is either
 * the related object's panel or passes a second panel check.
 * On success it becomes the future panel and the AI goes to the teardown phase. */
ForwardMoveResult find_forward_move_panel(BattleObject *obj, u32 entryCheckedSet, u32 entryCheckedClear) {
    u32 checkedSet = entryCheckedSet;
    u32 checkedClear = entryCheckedClear;

    u32 x = obj->FuturePanelX;
    u32 y = obj->FuturePanelY;
    PanelOnGrid start = panel_on_grid(x, y);
    if (start.valid == 0) {
        return give_up_forward_move(obj, start.row, checkedSet, checkedClear, start.compared, start.limit);
    }

    /* With the extra word clear, the starting panel itself is skipped. */
    if (obj->ExtraWord68 != 0) {
        y = SEARCH_FIRST_ROW;
    } else {
        y++;
    }

    for (;;) {
        for (; y <= SEARCH_LAST_ROW; y++) {
            u32 alliance = obj->Alliance;
            u32 requiredFlags = off_80C2904[alliance];
            PanelCheckResult_object_checkPanelParameters target =
                check_panel_flags(x, y, requiredFlags, TARGET_PANEL_WANTED_CLEAR);
            checkedClear = TARGET_PANEL_WANTED_CLEAR;
            if (target.result == 0) {
                continue;
            }

            u32 behindX = x - front_direction_of(obj).facing_multiplier;
            BattleObject *related = obj->RelatedObject1Ptr;
            u32 relatedX = related->PanelX;
            u32 relatedY = related->PanelY;

            u32 cmpLhs;
            u32 cmpRhs;
            if (behindX == relatedX && y == relatedY) {
                checkedSet = relatedX;
                checkedClear = relatedY;
                cmpLhs = y;
                cmpRhs = relatedY;
            } else {
                PanelCheckResult_object_checkPanelParameters behind =
                    check_panel_flags(behindX, y, BEHIND_PANEL_WANTED_SET, BEHIND_PANEL_WANTED_CLEAR);
                checkedSet = BEHIND_PANEL_WANTED_SET;
                checkedClear = BEHIND_PANEL_WANTED_CLEAR;
                if (behind.result == 0) {
                    continue;
                }
                cmpLhs = behind.cmp_lhs;
                cmpRhs = behind.cmp_rhs;
            }

            obj->FuturePanelX = x;
            obj->FuturePanelY = y;
            obj->ExtraWord68 = 0;
            obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
            return (ForwardMoveResult){BATTLE_OBJ_PHASE_TEARDOWN, y, checkedSet, checkedClear, cmpLhs, cmpRhs};
        }

        /* Step one column forward; stop once outside the grid's columns. */
        x += front_direction_of(obj).facing_multiplier;
        if (x - SEARCH_FIRST_COLUMN > SEARCH_LAST_COLUMN - SEARCH_FIRST_COLUMN) {
            break;
        }
        y = SEARCH_FIRST_ROW;
    }

    return give_up_forward_move(obj, y, x - SEARCH_FIRST_COLUMN, checkedClear, x - SEARCH_FIRST_COLUMN,
                                SEARCH_LAST_COLUMN - SEARCH_FIRST_COLUMN);
}

/* ai_findForwardMovePanel(r5 = battle object) */
Next ai_findForwardMovePanel(void) {
    ForwardMoveResult result = find_forward_move_panel(G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── object_phaseHandlerWait3FramesToPhase8 ── */
enum {
    WAIT_ANIM_object_phaseHandlerWait3FramesToPhase8 = 4,
    WAIT_FRAMES_object_phaseHandlerWait3FramesToPhase8 = 3,
    WAIT_PHASE_INITIALIZED_object_phaseHandlerWait3FramesToPhase8 = 4,
    WAIT_NEXT_PHASE = 8
};

/* Battle object phase: on the first frame, set the animation and start a 3-frame timer;
 * then count it down and move on to phase 8 when it runs out.
 * Returns the last value it worked with: the initialized marker, the frames left or the new phase. */
u32 wait_3_frames_to_phase_8(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->CurAnim = WAIT_ANIM_object_phaseHandlerWait3FramesToPhase8;
        object->RelatedObject1Ptr = NULL;
        object->Timer = WAIT_FRAMES_object_phaseHandlerWait3FramesToPhase8;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return WAIT_PHASE_INITIALIZED_object_phaseHandlerWait3FramesToPhase8;
    }

    s32 remaining = object->Timer - 1;
    object->Timer = remaining;
    if (remaining > 0) {
        return remaining;
    }

    /* also clears PhaseInitialized, so the next phase runs its own setup */
    object->CurPhaseAndPhaseInitialized = WAIT_NEXT_PHASE;
    return WAIT_NEXT_PHASE;
}

/* object_phaseHandlerWait3FramesToPhase8(r5 = battle object) */
Next object_phaseHandlerWait3FramesToPhase8(void) {
    wait_3_frames_to_phase_8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepBackOnePanelOnFutureX ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_stepBackOnePanelOnFutureX(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void set_coordinates_from_panels(BattleObject *battleObject);

enum {
    STEP_BACK_ANIM = 4,
    STEP_BACK_FRAMES = 3,
    STEP_BACK_NEXT_PHASE = 0xC /* CurPhase/PhaseInitialized pair when done */
};

/* Start (or keep waiting on) a step to the panel behind the object's future X.
 * Returns object_ref, the caller's reference to the object, unchanged. */
u32 step_back_one_panel(BattleObject *obj, u32 object_ref) {
    if (obj->PhaseInitialized == 0) {
        u32 front_direction;

        obj->CurAnim = STEP_BACK_ANIM;
        obj->Timer = STEP_BACK_FRAMES;

        /* one panel behind the future X, same row */
        front_direction = call_object_getFrontDirection_battle_stepBackOnePanelOnFutureX(obj);
        obj->PanelX = obj->FuturePanelX - front_direction;
        obj->PanelY = obj->FuturePanelY;
        set_coordinates_from_panels(obj);

        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    } else {
        /* signed, so a timer already at zero also counts as expired */
        s32 remaining = obj->Timer - 1;

        obj->Timer = remaining;
        if (remaining <= 0) {
            obj->CurPhaseAndPhaseInitialized = STEP_BACK_NEXT_PHASE;
        }
    }
    return object_ref;
}

Next battle_stepBackOnePanelOnFutureX(void) {
    R5 = step_back_one_panel(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_phaseSpawnAttackAndEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
/* generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 calls its typed function spawn_temp_attack directly (C values, no guest registers) */
static inline u32 call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_phaseSpawnAttackAndEffect(u32 orig_r0, u32 x, u32 y,
                                                                                              u32 z, u32 params,
                                                                                              BattleObject *related_obj,
                                                                                              u32 result_addr) {
    return spawn_temp_attack(x, y, z, params, related_obj, G(u32, result_addr), orig_r0).header_flags_or_slot_mask;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_phaseSpawnAttackAndEffect;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_phaseSpawnAttackAndEffect
call_PlaySoundEffect_battle_phaseSpawnAttackAndEffect(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_phaseSpawnAttackAndEffect){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_phaseSpawnAttackAndEffect(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_phaseSpawnAttackAndEffect;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_phaseSpawnAttackAndEffect
call_object_getCoordinatesForPanels_battle_phaseSpawnAttackAndEffect(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_phaseSpawnAttackAndEffect){result.x, result.y};
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Collision region parameters for the dimming attack. */
#define DIMMING_REGION_HIT_PARAMS 0x705FF04
#define ATTACK_SPAWN_Z            0x100000

/* Operand pairs whose addition gives the carry/overflow combination to report. */
#define CARRY_AND_OVERFLOW_OPERAND 0x80000000
#define CARRY_ONLY_LHS             0xFFFFFFFF
#define OVERFLOW_ONLY_LHS          0x7FFFFFFF

enum {
    DIMMING_REGION_HIT_EFFECT = 3,
    FRONT_PANEL_EFFECT_ID = 0x27,
    ATTACK_SPAWN_SOUND = 0xB0,
    SPAWN_PHASE_INITIALIZED = 4
};

static SpawnPhaseResult spawn_phase_result(u32 value, bool carry, bool overflow) {
    u32 lhs = 0;
    u32 rhs = 0;
    if (carry && overflow) {
        lhs = CARRY_AND_OVERFLOW_OPERAND;
        rhs = CARRY_AND_OVERFLOW_OPERAND;
    } else if (carry) {
        lhs = CARRY_ONLY_LHS;
        rhs = 1;
    } else if (overflow) {
        lhs = OVERFLOW_ONLY_LHS;
        rhs = 1;
    }
    return (SpawnPhaseResult){value, lhs, rhs};
}

/* Spawn the dimming collision region on the panel in front, plus its visual effect. */
static void spawn_front_panel_attack(BattleObject *obj) {
    u32 panel_x = call_object_getFrontDirection_battle_phaseSpawnAttackAndEffect(obj) + obj->PanelX;
    u32 panel_y = obj->PanelY;

    spawn_dimming_region(panel_x, panel_y, 0, ATTACK_SPAWN_Z, DIMMING_REGION_HIT_PARAMS, obj,
                         obj->DamageAndStaminaDamageCounterDisabler, DIMMING_REGION_HIT_EFFECT);

    call_object_getCoordinatesForPanels_result_battle_phaseSpawnAttackAndEffect coords =
        call_object_getCoordinatesForPanels_battle_phaseSpawnAttackAndEffect(panel_x, panel_y);

    u32 effect_params = (obj->ExtraWord6c << 8) | FRONT_PANEL_EFFECT_ID;
    spawn_effect_object_0(coords.x, coords.y, ATTACK_SPAWN_Z, effect_params);
}

/* Battle phase: on the first frame, start the attack animation and spawn the temporary
 * attack object. Then count down the timer, spawning the front-panel attack and effect
 * when it reaches 10, and end the phase when it runs out. */
SpawnPhaseResult phase_spawn_attack_and_effect(BattleObject *obj, u32 attack_x, u32 attack_y, u32 attack_z) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_ATTACK_START;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_ATTACK;

        u32 table_offset = obj->Param1 << 2;
        u32 attack_params = byte_80C29F0[table_offset / sizeof(*byte_80C29F0)];
        u32 attack = call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_phaseSpawnAttackAndEffect(
            table_offset, attack_x, attack_y, attack_z, attack_params, obj, (uintptr_t)&obj->RelatedObject1Ptr);

        call_PlaySoundEffect_result_battle_phaseSpawnAttackAndEffect sound =
            call_PlaySoundEffect_battle_phaseSpawnAttackAndEffect(ATTACK_SPAWN_SOUND, attack);

        obj->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return spawn_phase_result(SPAWN_PHASE_INITIALIZED, sound.c, sound.v);
    }

    if (obj->Timer == BATTLE_OBJECT_TIMER_ACTION_WAIT) {
        spawn_front_panel_attack(obj);
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    bool carry = timer >= 1; /* no borrow from the decrement; it can never overflow */
    if ((s32)remaining > 0) {
        return spawn_phase_result(remaining, carry, false);
    }

    obj->CurPhaseAndPhaseInitialized = 0;
    return spawn_phase_result(0, carry, false);
}

/* battle_phaseSpawnAttackAndEffect(r5 = battle object; r1-r3 forwarded to the attack spawn) */
Next battle_phaseSpawnAttackAndEffect(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    phase_spawn_attack_and_effect(G(BattleObject, R5), R1, R2, R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_countDownTimedEffect_80C29FC ── */

enum { EFFECT_PHASE_SETUP_ANIM = 4, EFFECT_PHASE_COUNTDOWN = 4, EFFECT_DURATION = 5 };

/* Start the effect on its first frame, then count down to destruction. */
void update_timed_effect_sub_80C29FC(BattleObject *object, bool carry, bool overflow) {
    if (object->CurPhase == 0) {
        object->RelatedObject1Ptr = NULL;
        object->CurAnimAndCurAnimCopy = EFFECT_PHASE_SETUP_ANIM;
        object->Timer = EFFECT_DURATION;
        object->CurPhase = EFFECT_PHASE_COUNTDOWN;

        /* Setup preserves carry and overflow. Recreate both with a comparison. */
        return;
    }

    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;

    /* Preserve the comparison operands from the timer decrement. */

    if ((s32)remaining > 0) {
        return;
    }

    object->Flags &= ~OBJECT_FLAG_VISIBLE; /* Object header flag cleared when the effect finishes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next battleObject_countDownTimedEffect_80C29FC(void) {
    update_timed_effect_sub_80C29FC(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseOwnerFlagAndFree_80C2A2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80C2A2C(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Clear the owner's flag byte that the battle object points to (presumably
 * telling the owner this object is gone), then free the object. */
void release_flag_and_free_object(BattleObject *object) {
    u8 *owner_flag = object->ExtraBytes64;

    *owner_flag = 0;
    call_object_freeMemory_sub_80C2A2C(object);
}

/* battleObject_releaseOwnerFlagAndFree_80C2A2C: takes the battle object to free */
Next battleObject_releaseOwnerFlagAndFree_80C2A2C(void) {
    release_flag_and_free_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyObjectColorShader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_battle_applyObjectColorShader(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* One step in each of the red, green and blue channels of a BGR555 colour. */
#define COLOR_SHADER_GRAY_STEP 0x421

/* Tint the object's sprite with a gray shade whose intensity is its effect timer. */
void apply_object_color_shader(BattleObject *object, ObjectHeader *object_addr) {
    u32 intensity = object->WobbleOrEffectTimer;

    /* sprite_setColorShader finds the sprite from the object itself */
    call_sprite_setColorShader_battle_applyObjectColorShader(intensity * COLOR_SHADER_GRAY_STEP, object_addr);
}

/* Applies the gray colour shader to the battle object passed in the object register. */
Next battle_applyObjectColorShader(void) {
    apply_object_color_shader(G(BattleObject, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildOnPanel_80C2A4C ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_INDEX_battleObject_spawnChildOnPanel_80C2A4C =
        0x3C /* type 1 battle object that this function spawns */
};

/* Spawn a type 1 child battle object for `parent`, place it on the given panel, give it the
 * parent's alliance and facing, link it back to the parent, and mark `spawnedFlag` once it exists.
 * y (from panelY), element, z and params are what the spawner is given as x, y, z and params.
 * Returns the new object, or 0 if none could be spawned. */
u32 spawn_child_on_panel(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent, u32 damage,
                         u8 *spawnedFlag) {
    SpawnedBattleObject spawned =
        spawn_type1(CHILD_OBJECT_INDEX_battleObject_spawnChildOnPanel_80C2A4C, panelY, element, z, params);

    if (spawned.object != 0) {

        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->RelatedObject1Ptr = parent;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->ExtraWord64 = (uintptr_t)spawnedFlag;
        *spawnedFlag = 1;
    }
    return (uintptr_t)spawned.object;
}

/* battleObject_spawnChildOnPanel_80C2A4C(r0 = panelX, r1 = panelY, r2 = element, r3 = z, r4 = params, r5 = parent object,
 *             r6 = damage, r7 = spawned-flag pointer) -> r0 = new object or 0 */
Next battleObject_spawnChildOnPanel_80C2A4C(void) {
    u32 parent = R5;
    R0 = spawn_child_on_panel(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u8, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}
