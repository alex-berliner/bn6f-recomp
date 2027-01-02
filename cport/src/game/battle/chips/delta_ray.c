/*
 * battle/chips/delta_ray.c
 * The DeltaRay chip.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x3d_80C2A78 ── */
void init_ambusher(BattleObject *object, Rec_init_panel_object_spawnData *work);
void update_battle_object_sub_80C2AF8(BattleObject *object, Rec_pick_target_panel_sub_80C2C14_work *work, u32 spawn_y,
                                      u32 spawn_z);
void release_flag_and_free_object_sub_80C2F76(BattleObject *object);

/* Per-frame update of object type 1, index 0x3D, which appears beside its targets and strikes them. Its work
 * area is the extra variables. */
static void update_object_by_state_t1_0x3d_80C2A78(BattleObject *object, u32 spawn_y, u32 spawn_z) {
    u32 *work = &object->ExtraWord60;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_ambusher(object, (Rec_init_panel_object_spawnData *)work);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_sub_80C2AF8(object, (Rec_pick_target_panel_sub_80C2C14_work *)work, spawn_y, spawn_z);
        break;
    case CUR_STATE_DESTROY:
        release_flag_and_free_object_sub_80C2F76(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* t1_0x3d_80C2A78(r5 = battle object); leaves the address of its work area in r7 */
Next t1_0x3d_80C2A78(void) {
    u32 saved_r4 = R4;
    update_object_by_state_t1_0x3d_80C2A78(G(BattleObject, R5), R2, R3);
    R4 = saved_r4;
    R7 = R5 + oBattleObject_ExtraVars;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndPlaceOnPanel_80C2A9C ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
void set_coordinates_from_panels(BattleObject *battleObject);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ObjectFlip read_object_flip(BattleObject *obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
MulTableResult mul_table_lookup(u32 index, BattleObject *object);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
void update_battle_object_sub_80C2AF8(BattleObject *object, Rec_pick_target_panel_sub_80C2C14_work *work, u32 spawn_y,
                                      u32 spawn_z);

enum {
    AMBUSHER_SPRITE_LOAD_FLAGS = 0x80,
    AMBUSHER_SPRITE_CATEGORY = 8,
    AMBUSHER_SPRITE_INDEX = 0xB,
    AMBUSHER_PALETTE_FACTOR = 0xB, /* index into the factors by which the palette goes up */
    AMBUSHER_WHITE = 0x7FFF,       /* BGR555: its shader at the start */
};

/* Sets up an object that appears beside its targets: sprite, ground position on its panel, palette and a white
 * shade. It keeps its panel in the work area and runs its first update. */
void init_ambusher(BattleObject *object, Rec_init_panel_object_spawnData *work) {
    ObjectHeader *header = (ObjectHeader *)object;

    load_object_sprite_sprite_load(AMBUSHER_SPRITE_LOAD_FLAGS, AMBUSHER_SPRITE_CATEGORY, AMBUSHER_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_coordinates_from_panels(object);
    object->ZCoord = 0;
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
    work->unk_10 = object->PanelXY;
    set_sprite_palette(mul_table_lookup(AMBUSHER_PALETTE_FACTOR, object).product, header);
    set_color_shader(AMBUSHER_WHITE, header);
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_battle_object_sub_80C2AF8(object, (Rec_pick_target_panel_sub_80C2C14_work *)work, 0,
                                     0); /* the first action spawns nothing with them */
}

/* battleObject_initSpriteAndPlaceOnPanel_80C2A9C(r5 = battle object, r7 = its work area) */
Next battleObject_initSpriteAndPlaceOnPanel_80C2A9C(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    init_ambusher(G(BattleObject, R5), G(Rec_init_panel_object_spawnData, R7));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurActionAndTickSprite_80C2AF8 ── */
void dispatch_phase_action(const BattleObject *object, BattleObject *object_2, u32 sound_param,
                           Rec_spawn_effect_wait_panel_check_work *work);
void run_current_phase_sub_80C2BE6(BattleObject *object, Rec_pick_target_panel_sub_80C2C14_work *work, u32 spawn_y,
                                   u32 spawn_z);
void self_destruct_step(BattleObject *object);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);
TimerShade apply_timer_grey_shader(BattleObject *obj, ObjectHeader *obj_addr);

/* CurAction values (byte offsets into the handler table) */
enum { AMBUSHER_WARN = 0, AMBUSHER_ATTACK = 4, AMBUSHER_LEAVE = 8 };

/* Per-frame update of an object that appears beside its targets: run the current action on its work area,
 * advance the sprite (not during time stop) and shade it grey by its timer. */
void update_battle_object_sub_80C2AF8(BattleObject *object, Rec_pick_target_panel_sub_80C2C14_work *work, u32 spawn_y,
                                      u32 spawn_z) {
    switch (object->CurAction) {
    case AMBUSHER_WARN:
        dispatch_phase_action(object, object, 0, (Rec_spawn_effect_wait_panel_check_work *)work);
        break;
    case AMBUSHER_ATTACK:
        run_current_phase_sub_80C2BE6(object, work, spawn_y, spawn_z);
        break;
    case AMBUSHER_LEAVE:
        self_destruct_step(object);
        break;
    default: /* past the handler table */
        break;
    }
    ObjectHeader *header = (ObjectHeader *)object;
    advance_sprite_timestop(header, header, object, 0, 0, false, false);
    apply_timer_grey_shader(object, header);
}

/* battleObject_runCurActionAndTickSprite_80C2AF8(r5 = battle object, r7 = its work area) */
Next battleObject_runCurActionAndTickSprite_80C2AF8(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    update_battle_object_sub_80C2AF8(G(BattleObject, R5), G(Rec_pick_target_panel_sub_80C2C14_work, R7), R2, R3);
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_dispatchPhaseAction ── */
/* the handlers of off_80C2B34 (typed functions, called directly) */
void wobble_telegraph(BattleObject *object, u32 sound_param);
SpawnWaitResult_battle_spawnEffectWaitPanelCheck spawn_effect_wait_panel_check(
    BattleObject *obj, Rec_spawn_effect_wait_panel_check_work *work);
/* Selectors of off_80C2B34 (a byte offset; the ROM words, in order: 0x080c2b3d, 0x080c2b8d). */
enum {
    RUN_OBJECT_WOBBLE_TELEGRAPH = 0,
    RUN_BATTLE_SPAWN_EFFECT_WAIT_PANEL_CHECK = 4,
};

/* Run the action for the battle object's current phase:
 * object_wobbleTelegraph or battle_spawnEffectWaitPanelCheck.
 * CurPhase is already a byte offset into the pointer table. */
void dispatch_phase_action(const BattleObject *object, BattleObject *object_2, u32 sound_param,
                           Rec_spawn_effect_wait_panel_check_work *work) {
    u32 phase = object->CurPhase;

    switch (phase) {
    case RUN_OBJECT_WOBBLE_TELEGRAPH:
        wobble_telegraph(object_2, sound_param);
        break;
    case RUN_BATTLE_SPAWN_EFFECT_WAIT_PANEL_CHECK:
        spawn_effect_wait_panel_check(object_2, work);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* object_dispatchPhaseAction(r5 = battle object) */
Next object_dispatchPhaseAction(void) {
    dispatch_phase_action(G(BattleObject, R5), G(BattleObject, R5), R2, G(Rec_spawn_effect_wait_panel_check_work, R7));
    RETURN_TO_CALLER();
}

/* ── object_wobbleTelegraph ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    WOBBLE_SOUND_ID = 0x94, /* sound effect played when the wobble starts */
    WOBBLE_COUNTDOWN_START = 0x1F,
    WOBBLE_COUNTDOWN_STEP = 2, /* taken off the countdown each frame */
    WOBBLE_NEXT_PHASE = 4      /* phase entered when the wobble ends */
};

/* Telegraph an attack by flickering the object every other frame for a short time,
 * then show it solid and advance to the next phase. */
void wobble_telegraph(BattleObject *object, u32 sound_param) {
    if (object->PhaseInitialized == 0) {
        /* First frame: start the countdown and play the warning sound. */
        object->WobbleOrEffectTimer = WOBBLE_COUNTDOWN_START;
        play_sound_effect(WOBBLE_SOUND_ID, sound_param);
        object->Timer = 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Flicker: visible on even frames, hidden on odd ones. */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    if (++object->Timer & 1) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    s32 remaining = object->WobbleOrEffectTimer - WOBBLE_COUNTDOWN_STEP;
    object->WobbleOrEffectTimer = remaining;

    if (remaining <= 0) {
        /* Done: leave the object visible and move on. */
        object->Flags |= OBJECT_FLAG_VISIBLE;
        object->WobbleOrEffectTimer = 0;
        object->CurPhaseAndPhaseInitialized = WOBBLE_NEXT_PHASE;
    }
}

/* object_wobbleTelegraph(r5 = battle object, r2 = passed to the sound call) */
Next object_wobbleTelegraph(void) {
    wobble_telegraph(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectWaitPanelCheck ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 sound_param;
} call_spawn_t1_0x0_EffectObject_result_battle_spawnEffectWaitPanelCheck;
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline call_spawn_t1_0x0_EffectObject_result_battle_spawnEffectWaitPanelCheck
call_spawn_t1_0x0_EffectObject_battle_spawnEffectWaitPanelCheck(u32 r1, u32 r2, u32 r3, u32 r4) {
    SpawnedBattleObject result = spawn_type4(0, r1, r2, r3, r4);
    return (call_spawn_t1_0x0_EffectObject_result_battle_spawnEffectWaitPanelCheck){result.neighbor_or_slot_mask};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_spawnEffectWaitPanelCheck;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_spawnEffectWaitPanelCheck
call_PlaySoundEffect_battle_spawnEffectWaitPanelCheck(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_spawnEffectWaitPanelCheck){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_battle_spawnEffectWaitPanelCheck(u32 object, u32 aux, u32 wanted_set,
                                                                                    u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum {
    /* Frames to wait before the spawn effect's panel is checked */
    SPAWN_WAIT_FRAMES = 0x3C,
    /* The effect appears this far above the object (16.16 fixed point) */
    SPAWN_EFFECT_HEIGHT = 0x14 << 16,
    /* Parameter word of the log-in effect */
    LOG_IN_EFFECT_PARAMS = 3,
    /* Panel flags the object's panel must have */
    REQUIRED_PANEL_FLAGS = 0x10
};

/* Extreme words, used to build operands with a given carry and signed overflow */
#define SIGNED_WORD_MIN   0x80000000u
#define SIGNED_WORD_MAX   0x7FFFFFFFu
#define UNSIGNED_WORD_MAX 0xFFFFFFFFu

/* Pick operands whose comparison reproduces the given carry and overflow flags. */
static void compare_operands_for_cv(bool carry, bool overflow, u32 *a, u32 *b) {
    if (overflow) {
        *a = carry ? SIGNED_WORD_MIN : SIGNED_WORD_MAX;
        *b = carry ? 1u : UNSIGNED_WORD_MAX;
    } else {
        *a = 0;
        *b = carry ? 0u : 1u;
    }
}

/* Spawn a log-in effect over the object, wait, then check the object's panel:
 * destroy the object if the check fails, otherwise move on to action 4. */
SpawnWaitResult_battle_spawnEffectWaitPanelCheck spawn_effect_wait_panel_check(
    BattleObject *obj, Rec_spawn_effect_wait_panel_check_work *work) {
    SpawnWaitResult_battle_spawnEffectWaitPanelCheck result;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = SPAWN_WAIT_FRAMES;

        u32 x = obj->XCoord;
        u32 y = obj->YCoord;
        u32 z = obj->ZCoord + SPAWN_EFFECT_HEIGHT;
        call_spawn_t1_0x0_EffectObject_result_battle_spawnEffectWaitPanelCheck effect =
            call_spawn_t1_0x0_EffectObject_battle_spawnEffectWaitPanelCheck(x, y, z, LOG_IN_EFFECT_PARAMS);
        call_PlaySoundEffect_result_battle_spawnEffectWaitPanelCheck sound =
            call_PlaySoundEffect_battle_spawnEffectWaitPanelCheck(SOUND_LOG_IN_77, effect.sound_param);

        /* Phase marker: the effect is spawned and the timer is running */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;

        compare_operands_for_cv(sound.c, sound.v, &result.cmp_a, &result.cmp_b);
        return result;
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;
    if ((s32)remaining > 0) {
        result.cmp_a = timer;
        result.cmp_b = 1;
        return result;
    }

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 panel =
        call_object_checkPanelParameters_battle_spawnEffectWaitPanelCheck(panel_x, panel_y, REQUIRED_PANEL_FLAGS, 0);

    /* both outcomes keep C/V from comparing the check's result with 0 */
    result.cmp_a = panel;
    result.cmp_b = 0;

    if (panel == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    } else {
        u32 alliance = obj->Alliance;
        u32 flip = obj->DirectionFlip;
        work->unk_0C = alliance ^ flip;
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return result;
}

/* battle_spawnEffectWaitPanelCheck(r5 = battle object, r7 = work area) */
Next battle_spawnEffectWaitPanelCheck(void) {
    SpawnWaitResult_battle_spawnEffectWaitPanelCheck result =
        spawn_effect_wait_panel_check(G(BattleObject, R5), G(Rec_spawn_effect_wait_panel_check_work, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseHandler_80C2BE6 ── */
void pick_target_panel_sub_80C2C14(BattleObject *object, Rec_pick_target_panel_sub_80C2C14_work *work);
void future_panel_effect_phase(BattleObject *object, Rec_future_panel_effect_phase_state *work);
void future_panel_step_phase(BattleObject *object, Rec_future_panel_step_phase_state *work);
void step_appear_on_panel(BattleObject *obj, Rec_step_appear_on_panel_params *params);
void update_attack_sub_80C2D8C(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *obj,
                               Rec_update_attack_sub_80C2D8C_vars *vars);
void appear_wait_state(BattleObject *obj, Rec_appear_wait_state_source *source);
void phase_delay_then_next_action(Rec_phase_delay_then_next_action_obj *obj);

/* CurPhase values (byte offsets into the handler table) */
enum {
    AMBUSH_PICK_PANEL = 0,
    AMBUSH_SHOW_PANEL = 4,
    AMBUSH_NEXT_PANEL = 8,
    AMBUSH_APPEAR = 0xC,
    AMBUSH_STRIKE = 0x10,
    AMBUSH_RETURN = 0x14,
    AMBUSH_LEAVE = 0x18,
};

/* Runs the current phase of an object that appears beside its targets and strikes them. `work` is the work
 * area of the object, of which every phase has its own view. The strike spawns an object at leftovers of the caller. */
void run_current_phase_sub_80C2BE6(BattleObject *object, Rec_pick_target_panel_sub_80C2C14_work *work, u32 spawn_y,
                                   u32 spawn_z) {
    switch (object->CurPhase) {
    case AMBUSH_PICK_PANEL:
        pick_target_panel_sub_80C2C14(object, work);
        break;
    case AMBUSH_SHOW_PANEL:
        future_panel_effect_phase(object, (Rec_future_panel_effect_phase_state *)work);
        break;
    case AMBUSH_NEXT_PANEL:
        future_panel_step_phase(object, (Rec_future_panel_step_phase_state *)work);
        break;
    case AMBUSH_APPEAR:
        step_appear_on_panel(object, (Rec_step_appear_on_panel_params *)work);
        break;
    case AMBUSH_STRIKE:
        update_attack_sub_80C2D8C(off_80C2BF8[AMBUSH_STRIKE / sizeof(*off_80C2BF8)], spawn_y, spawn_z, object,
                                  (Rec_update_attack_sub_80C2D8C_vars *)work);
        break;
    case AMBUSH_RETURN:
        appear_wait_state(object, (Rec_appear_wait_state_source *)work);
        break;
    case AMBUSH_LEAVE:
        phase_delay_then_next_action((Rec_phase_delay_then_next_action_obj *)object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_dispatchCurPhaseHandler_80C2BE6(r5 = battle object, r7 = its work area) */
Next battleObject_dispatchCurPhaseHandler_80C2BE6(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    run_current_phase_sub_80C2BE6(G(BattleObject, R5), G(Rec_pick_target_panel_sub_80C2C14_work, R7), R2, R3);
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickFuturePanelInFront_80C2C14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80C2C14(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 valid;
    bool z;
} call_object_isValidPanel_result_sub_80C2C14;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_sub_80C2C14 call_object_isValidPanel_sub_80C2C14(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_sub_80C2C14){result.valid, result.valid == 0};
}

enum {
    LAST_ROW = 3,
    NEXT_PHASE_sub_80C2C14 = 4, /* CurPhase of the next attack phase, not yet initialized */
    TARGET_FOUND_TIMER = 0x1E,
    NO_TARGET_TIMER = 0xF,
    BEHIND_PANEL_REQUIRED_FLAGS = 0x10,
    /* flags the panel behind a target must not have, by the attacker's alliance */
    BEHIND_PANEL_FORBIDDEN_FLAGS_ALLIANCE_0 = 0x07880080,
    BEHIND_PANEL_FORBIDDEN_FLAGS_OTHER = 0x0B880080
};

static void start_next_phase(BattleObject *object, u32 timer) {
    object->Timer = timer;
    object->CurPhaseAndPhaseInitialized = NEXT_PHASE_sub_80C2C14;
}

/* Find a target panel in front of the object and make it the future panel.
 * Timer2 is 0 if one was found, else "no target"; the next phase starts either way.
 * The work area holds the panel most recently tested behind a target (unk_14, unk_15),
 * the first such panel of this scan (unk_16, unk_17) and, once that is filled in,
 * its column again (unk_18). */
void pick_target_panel_sub_80C2C14(BattleObject *object, Rec_pick_target_panel_sub_80C2C14_work *work) {
    work->unk_18 = 0;
    work->unk_16 = 0;
    work->unk_17 = 0;

    u32 x = call_object_getFrontDirection_sub_80C2C14(object);
    x += object->PanelX;

    u32 y;
    u32 front;
    do {
        for (y = 1; y <= LAST_ROW; y++) {
            u32 filter = off_80C2F2C[object->Alliance];
            if (check_panel_flags(x, y, filter, 0).result == 0) {
                continue;
            }

            /* the panel one column back and one row up from the match */
            u32 behindX = x - call_object_getFrontDirection_sub_80C2C14(object);
            u32 behindY = y - 1;

            if (work->unk_18 == 0) {
                work->unk_18 = behindX;
                work->unk_16 = behindX;
                work->unk_17 = behindY;
            }

            if (call_object_isValidPanel_sub_80C2C14(behindX, behindY).z) {
                continue;
            }

            u32 forbidden =
                object->Alliance == 0 ? BEHIND_PANEL_FORBIDDEN_FLAGS_ALLIANCE_0 : BEHIND_PANEL_FORBIDDEN_FLAGS_OTHER;
            work->unk_14 = behindX;
            work->unk_15 = behindY;

            if (check_panel_flags(behindX, behindY, BEHIND_PANEL_REQUIRED_FLAGS, forbidden).result == 0) {
                continue;
            }

            object->FuturePanelX = x;
            object->FuturePanelY = y;
            object->Timer2 = 0;
            start_next_phase(object, TARGET_FOUND_TIMER);

            return;
        }

        /* advance one column, until we run off the field */
        front = call_object_getFrontDirection_sub_80C2C14(object);
        x += front;
    } while (call_object_isValidPanel_sub_80C2C14(x, 1).valid != 0);

    object->Timer2 = BATTLE_OBJ_TIMER2_TARGET_NONE;
    start_next_phase(object, NO_TARGET_TIMER);
}

/* aiAttack_pickFuturePanelInFront_80C2C14(r5 = battle object, r7 = attack work area) */
Next aiAttack_pickFuturePanelInFront_80C2C14(void) {
    pick_target_panel_sub_80C2C14(G(BattleObject, R5), G(Rec_pick_target_panel_sub_80C2C14_work, R7));
    RETURN_TO_CALLER();
}

/* ── battle_phaseHandleFuturePanelEffect ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelStepOutcome_battleObject_stepFuturePanel_80C2EC4 step_future_panel(u32 step, BattleObject *object,
                                                                        Rec_future_panel_step_phase_state *scratch,
                                                                        u32 *y_or_required, u32 *entry_or_forbidden);

enum {
    AMBUSH_PANEL_EFFECT = 0x28, /* effect parameter */
    AMBUSH_PANEL_SOUND = 0xBD,
    AMBUSH_NEXT_ACTION = 8, /* CurAction when it has found no target */
};

/* Counts the phase down; returns whether it goes on. */
static bool ambush_phase_runs(BattleObject *object) {
    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    return frames_left > 0;
}

static void go_to_next_ambush_action(BattleObject *object) {
    object->CurPhaseAndPhaseInitialized = 0;
    object->CurAction = AMBUSH_NEXT_ACTION;
}

/* Shows an effect on the panel where the object will strike, for as long as the phase lasts. Then it vanishes
 * to go there, or goes on to the next action if it has found no target (Timer2). */
void future_panel_effect_phase(BattleObject *object, Rec_future_panel_effect_phase_state *work) {
    if (object->PhaseInitialized == 0) {
        PanelPos_object_getCoordinatesForPanels place =
            panel_to_screen_coords(object->FuturePanelX, object->FuturePanelY);
        BattleObject *effect = spawn_effect_object_0(place.x, place.y, 0, AMBUSH_PANEL_EFFECT);
        effect->Timer = object->Timer;
        play_sound_effect(AMBUSH_PANEL_SOUND, 0);
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }
    if (ambush_phase_runs(object)) {
        return;
    }
    if (object->Timer2 != 0) {
        go_to_next_ambush_action(object);
    } else {
        work->unk_19 = 1;
        object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
    }
}

/* A short pause between two strikes. After the last one the object returns; otherwise it looks for the next panel
 * of its pattern, and goes on to the next action if there is none. */
void future_panel_step_phase(BattleObject *object, Rec_future_panel_step_phase_state *work) {
    if (object->PhaseInitialized == 0) {
        object->RelatedObject1Ptr = NULL;
        object->CurAnim = CUR_ANIM_DESPAWN;
        object->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }
    if (ambush_phase_runs(object)) {
        return;
    }
    if (object->Timer2 == BATTLE_OBJ_TIMER2_SHOT_WAIT) {
        object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_RUN_WAIT;
        return;
    }
    if (work->unk_19 != 0) {
        u32 left_y, left_entry; /* what the step leaves behind; not used */
        if (step_future_panel(object->Timer2, object, work, &left_y, &left_entry).check_result != 0) {
            work->unk_19 = 0;
            object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
            return;
        }
    }
    go_to_next_ambush_action(object);
}

/* battle_phaseHandleFuturePanelEffect(r5 = battle object, r7 = its work area) */
Next battle_phaseHandleFuturePanelEffect(void) {
    future_panel_effect_phase(G(BattleObject, R5), G(Rec_future_panel_effect_phase_state, R7));
    RETURN_TO_CALLER();
}

/* loc_80C2D06(r5 = battle object, r7 = its work area) */
Next loc_80C2D06(void) {
    future_panel_step_phase(G(BattleObject, R5), G(Rec_future_panel_step_phase_state, R7));
    RETURN_TO_CALLER();
}

/* ── battle_stepAppearOnPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_stepAppearOnPanel(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void set_coordinates_from_panels(BattleObject *battleObject);

/* Battle object step: appear on the destination panel, wait 3 frames, then move to phase 0x10.
 * params points to the action's data; its byte at 0xC is the sprite flip. */
void step_appear_on_panel(BattleObject *obj, Rec_step_appear_on_panel_params *params) {
    if (obj->PhaseInitialized == 0) {
        /* First frame: set up the sprite and place the object on its future panel */
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        call_sprite_setFlip_battle_stepAppearOnPanel(params->unk_0C, (uintptr_t)obj);
        obj->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;
        obj->PanelX = obj->FuturePanelX;
        obj->PanelY = obj->FuturePanelY;
        set_coordinates_from_panels(obj);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Later frames: count the timer down (signed, so a timer already at 0 also expires) */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining <= 0) {
        /* Time is up: next phase (also clears PhaseInitialized) */
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_WAIT;
    }
}

Next battle_stepAppearOnPanel(void) {
    step_appear_on_panel(G(BattleObject, R5), G(Rec_step_appear_on_panel_params, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupAndSpawnEffectTick_80C2D8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
/* generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 calls its typed function spawn_temp_attack directly (C values, no guest registers) */
static inline u32 call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80C2D8C(u32 orig_r0, u32 x, u32 y, u32 z, u32 params,
                                                                         BattleObject *related_obj, u32 result_addr) {
    return spawn_temp_attack(x, y, z, params, related_obj, G(u32, result_addr), orig_r0).header_flags_or_slot_mask;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

u32 read_own_player_ai_flags(BattleObject *object);

spawn_extra_regs spawn_extra_vars_object(u32 r1, u32 r2, u32 r3, u32 r4, u32 extra_vars);

u32 flip_direction(u32 a, u32 b);
/* generated wrapper: object_getFlipDirection calls its typed function flip_direction directly (C values, no guest registers) */
static inline u32 call_object_getFlipDirection_sub_80C2D8C(u32 a, u32 b) {
    return flip_direction(a, b);
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80C2D8C;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80C2D8C call_object_getCoordinatesForPanels_sub_80C2D8C(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80C2D8C){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    TEMP_ATTACK_PARAMS_aiAttack_windupAndSpawnEffectTick_80C2D8C =
        0x10B03,                /* parameters of the temporary attack object */
    WINDUP_SOUND = 0xB0,        /* sound effect played as the windup starts */
    MIRROR_TEST_SPAWN_Y = 0x2C, /* left by the mirror test, then used as the spawn Y */
    EXTRA_VARS_OBJECT_PARAMS_aiAttack_windupAndSpawnEffectTick_80C2D8C =
        0x10500,                         /* parameters of the extra-vars object */
    STRIKE_HEIGHT = 0x100000,            /* 16.0 in 16.16 fixed point */
    STRIKE_REGION_COLLISION = 0x705FF04, /* collision setup of the dimming region */
    STRIKE_REGION_HIT_TYPE = 3,          /* last argument of the dimming region */
    STRIKE_EFFECT_ID = 0x27,             /* low byte of the strike effect's parameters */
};

/* First frame: set the animation, spawn the temporary attack object, play the
 * sound and start the windup timer. */
static void start_attack_sub_80C2D8C(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *obj) {
    obj->CurAnim = CUR_ANIM_ATTACK_START;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_ATTACK;

    u32 spawned = call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80C2D8C(
        BATTLE_OBJ_ANIM_ATTACK, spawn_x, spawn_y, spawn_z, TEMP_ATTACK_PARAMS_aiAttack_windupAndSpawnEffectTick_80C2D8C,
        obj, (uintptr_t)&obj->RelatedObject1Ptr);
    play_sound_effect(WINDUP_SOUND, spawned);

    obj->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Spawn the dimming collision region on the panel ahead, plus an effect there. */
static void strike_panel_ahead(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *obj,
                               Rec_update_attack_sub_80C2D8C_vars *vars) {
    spawn_extra_vars_object(spawn_x, spawn_y, spawn_z,
                            EXTRA_VARS_OBJECT_PARAMS_aiAttack_windupAndSpawnEffectTick_80C2D8C, (uintptr_t)vars);

    u32 panel_x = call_object_getFlipDirection_sub_80C2D8C(vars->unk_0C, 0) + obj->PanelX;
    u32 panel_y = obj->PanelY;

    spawn_dimming_region(panel_x, panel_y, 0, STRIKE_HEIGHT, STRIKE_REGION_COLLISION, obj,
                         obj->DamageAndStaminaDamageCounterDisabler, STRIKE_REGION_HIT_TYPE);

    call_object_getCoordinatesForPanels_result_sub_80C2D8C pos =
        call_object_getCoordinatesForPanels_sub_80C2D8C(panel_x, panel_y);
    u32 effect_params = (vars->unk_0C << 8) | STRIKE_EFFECT_ID;
    spawn_effect_object_0(pos.x, pos.y, STRIKE_HEIGHT, effect_params);
}

/* Per-frame update of the attack: check for the time stop mirror while the timer
 * is above 5, strike when it reaches 10, and end the phase when it runs out. */
void update_attack_sub_80C2D8C(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *obj,
                               Rec_update_attack_sub_80C2D8C_vars *vars) {
    if (obj->PhaseInitialized == 0) {
        start_attack_sub_80C2D8C(spawn_x, spawn_y, spawn_z, obj);
        return;
    }

    if (obj->Timer > BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY) {
        u32 mirror_flags = read_own_player_ai_flags(obj);
        spawn_x = mirror_flags;
        spawn_y = MIRROR_TEST_SPAWN_Y;
        if (mirror_flags & 1) {
            vars->unk_19 = 1;
        }
    }

    if (obj->Timer == BATTLE_OBJECT_TIMER_ACTION_WAIT) {
        strike_panel_ahead(spawn_x, spawn_y, spawn_z, obj, vars);
    }

    u16 timer = obj->Timer--;
    if (timer <= 1) {
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
    }
}

/* aiAttack_windupAndSpawnEffectTick_80C2D8C(r5 = battle object, r7 = its extra vars; r1-r3 pass through to callees)
 * The callees may change r4, r5 and r7, so all three are restored. */
Next aiAttack_windupAndSpawnEffectTick_80C2D8C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    update_attack_sub_80C2D8C(R1, R2, R3, G(BattleObject, R5), G(Rec_update_attack_sub_80C2D8C_vars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_appearWaitState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_object_appearWaitState(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void set_coordinates_from_panels(BattleObject *battleObject);

enum {
    APPEAR_ANIM = 3,          /* animation played while the object appears */
    PHASE_AFTER_APPEAR = 0x18 /* phase entered when the wait is over (clears PhaseInitialized) */
};

/* One frame of the "appear" wait state for a battle object.
 * source: record holding the panel position to appear on. */
void appear_wait_state(BattleObject *obj, Rec_appear_wait_state_source *source) {
    if (obj->PhaseInitialized == 0) {
        /* First frame: start the appear animation and place the object on its panel */
        obj->RelatedObject1Ptr = NULL;
        obj->CurAnim = APPEAR_ANIM;

        /* mirrored unless alliance and direction flip differ */
        u32 alliance = obj->Alliance;
        u32 directionFlip = obj->DirectionFlip;
        u32 flip = (alliance ^ directionFlip) ^ 1;
        call_sprite_setFlip_object_appearWaitState(flip, (uintptr_t)obj);

        obj->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;
        obj->PanelXY = source->unk_10;
        set_coordinates_from_panels(obj);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Later frames: count down, then advance to the next phase */
    u16 timer = obj->Timer;
    obj->Timer = timer - 1;
    if (timer <= 1) {
        obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_APPEAR;
    }
}

Next object_appearWaitState(void) {
    appear_wait_state(G(BattleObject, R5), G(Rec_appear_wait_state_source, R7));
    RETURN_TO_CALLER();
}

/* ── object_phaseDelayThenNextAction ── */
void spawn_panel_effect_sub_80C2FBC(u32 panelX, u32 panelY, BattleObject *parent);

/* Phase delay for an object's action. The first tick starts a 60-tick delay and spawns a
 * linked effect on a nearby panel. Each later tick counts the timer down, and when it
 * reaches zero the object moves on to action 8. */
enum {
    DELAY_TICKS = 0x3C,
    ANIM_DELAY_STATE = 0x0F,
    NEXT_ACTION_ID = 8,
    MIRRORED_COLUMN_SHIFT = 2, /* turns "one column right" into "one column left" */
    EFFECT_PANEL_ROW = 2
};

void phase_delay_then_next_action(Rec_phase_delay_then_next_action_obj *obj) {
    if (obj->PhaseInitialized == 0) {
        /* First entry: reset the object's state and start the delay timer. */
        obj->RelatedObject1Ptr = 0;
        obj->CurAnim = ANIM_DELAY_STATE;
        obj->Timer = DELAY_TICKS;

        /* Target panel: one column to the right of the object, or one to the left when
         * its alliance and direction flip differ. */
        u32 target_x = obj->FuturePanelX + 1;
        if ((obj->Alliance ^ obj->DirectionFlip) != 0) {
            target_x -= MIRRORED_COLUMN_SHIFT;
        }

        spawn_panel_effect_sub_80C2FBC(target_x, EFFECT_PANEL_ROW, (BattleObject *)obj);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Later entries: count the timer down. */
    if (--obj->Timer != 0) {
        return;
    }

    /* Timer expired: clear the phase and switch to the next action. */
    obj->CurPhaseAndPhaseInitialized = 0;
    obj->CurAction = NEXT_ACTION_ID;
}

/* object_phaseDelayThenNextAction: 080C2E6E-080C2EB0 THUMB inputs: r5 r7 lr */
Next object_phaseDelayThenNextAction(void) {
    u32 savedR4 = R4;
    phase_delay_then_next_action(G(Rec_phase_delay_then_next_action_obj, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_testOwnPlayerTimeStopMirror_80C2EB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_sub_80C2EB0(u32 alliance) {
    return find_player_actor(alliance).actor;
}

/* Offset in the AI data of the halfword whose bit 0 is tested here. */
#define AIDATA_FLAGS_2C 0x2C

/* Read the time stop mirror held flags from the AI data of the player on the same side as this object. */
u32 read_own_player_ai_flags(BattleObject *object) {
    BattleObject *player = call_battle_findPlayer_sub_80C2EB0(object->Alliance);
    AIData *ai_data = player->AIDataPtr;

    return ai_data->TimeStopMirrorHeld;
}

/* battle_testOwnPlayerTimeStopMirror_80C2EB0(r5 = battle object) -> Z clear if bit 0 of its player's AI flags is set;
 * also leaves the flags halfword in r1 and its offset in r2. */
Next battle_testOwnPlayerTimeStopMirror_80C2EB0(void) {
    R1 = read_own_player_ai_flags(G(BattleObject, R5));
    R2 = AIDATA_FLAGS_2C;
    SET_FLAGS_NZ(R1 & 1);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepFuturePanel_80C2EC4 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* Panel flags passed to object_checkPanelParameters */
#define PANEL_REQUIRED_FLAGS_sub_80C2EC4 0x10
#define PANEL_FORBIDDEN_FLAGS_ALLY       0x07880080 /* alliance 0 */
#define PANEL_FORBIDDEN_FLAGS_ENEMY      0x0B880080 /* any other alliance */

/* What the function leaves for its callers besides the two out-parameters:
 * one left-over value and the operands of the flags of the last panel check. */

/* Advance the object's future panel by step `step` of the movement pattern
 * (byte_80C2F20: signed {dx, dy} pairs, dx relative to the facing direction),
 * then check the new panel. The flags are those of the last panel check.
 * Off the field, the two out-parameters get the new Y and the pattern entry's
 * address. On the field, they get the panel flag masks before the check, and
 * keep whatever the check leaves in them. */
PanelStepOutcome_battleObject_stepFuturePanel_80C2EC4 step_future_panel(u32 step, BattleObject *object,
                                                                        Rec_future_panel_step_phase_state *scratch,
                                                                        u32 *y_or_required, u32 *entry_or_forbidden) {
    /* Odd/even step, mirrored by the object's side and direction flip */
    u32 side = (step & 1) ^ object->Alliance ^ object->DirectionFlip;
    scratch->unk_0C = side;

    u32 front = front_direction_of(object).facing_multiplier;

    const Rec_byte_80C2F20 *offset = &byte_80C2F20[step];
    u32 dx = offset->unk_00 * front;
    object->FuturePanelX = object->FuturePanelX + dx;
    u32 dy = offset->unk_01;
    u32 new_y = object->FuturePanelY + dy;
    object->FuturePanelY = new_y;

    object->Timer2 = step + 1;

    PanelOnGrid on_grid = panel_on_grid(object->FuturePanelX, object->FuturePanelY);
    if (on_grid.valid == 0) {
        /* Off the field */
        *y_or_required = new_y;
        *entry_or_forbidden = (uintptr_t)offset;
        PanelStepOutcome_battleObject_stepFuturePanel_80C2EC4 off_field = {on_grid.row, on_grid.valid, on_grid.compared,
                                                                           on_grid.limit};
        return off_field;
    }

    u32 x = object->FuturePanelX;
    u32 y = object->FuturePanelY;
    u32 forbidden = PANEL_FORBIDDEN_FLAGS_ALLY;
    if (object->Alliance != 0) {
        forbidden = PANEL_FORBIDDEN_FLAGS_ENEMY;
    }

    *y_or_required = PANEL_REQUIRED_FLAGS_sub_80C2EC4;
    *entry_or_forbidden = forbidden;
    PanelCheckResult_object_checkPanelParameters check =
        test_panel_with_checked_index(x, y, PANEL_REQUIRED_FLAGS_sub_80C2EC4, forbidden, entry_or_forbidden).check;
    PanelStepOutcome_battleObject_stepFuturePanel_80C2EC4 checked = {check.panel_aux, check.result, check.cmp_lhs,
                                                                     check.cmp_rhs};
    return checked;
}

/* battleObject_stepFuturePanel_80C2EC4(r0 = step index, r5 = battle object, r7 = scratch area) -> r1-r3, nz c v */
Next battleObject_stepFuturePanel_80C2EC4(void) {
    PanelStepOutcome_battleObject_stepFuturePanel_80C2EC4 outcome =
        step_future_panel(R0, G(BattleObject, R5), G(Rec_future_panel_step_phase_state, R7), &R2, &R3);
    R1 = outcome.row_or_aux;
    SET_FLAGS_CMP(outcome.compare_lhs, outcome.compare_rhs);
    SET_FLAGS_NZ(outcome.check_result);
    RETURN_TO_CALLER();
}

/* ── battleObjectStartSelfDestruct ── */
enum {
    SELF_DESTRUCT_ANIM_battleObjectStartSelfDestruct = 4,
    SELF_DESTRUCT_PHASE_COUNTDOWN = 4,
    SELF_DESTRUCT_DELAY_FRAMES = 5,
};

/* Clear the object's header flag bit 1 and switch it to the destroy state. */
static void destroy_object_battleObjectStartSelfDestruct(BattleObject *object) {
    object->Flags = object->Flags & ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame self-destruct step of a battle object: start the self-destruct
 * animation, wait for its timer, then destroy the object. An object already
 * showing that animation in phase 0 is destroyed at once. */
void self_destruct_step(BattleObject *object) {
    if (object->CurPhase == 0) {
        u32 anim = object->CurAnim;

        if (anim != SELF_DESTRUCT_ANIM_battleObjectStartSelfDestruct) {
            object->CurAnim = SELF_DESTRUCT_ANIM_battleObjectStartSelfDestruct;
            object->RelatedObject1Ptr = NULL;
            object->Timer = SELF_DESTRUCT_DELAY_FRAMES;
            object->CurPhase = SELF_DESTRUCT_PHASE_COUNTDOWN;
            return;
        }
    } else {
        u32 timer = object->Timer;
        s32 remaining = timer - 1;

        object->Timer = remaining;

        if (remaining > 0) {
            return;
        }
    }

    destroy_object_battleObjectStartSelfDestruct(object);
}

Next battleObjectStartSelfDestruct(void) {
    self_destruct_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_despawnAndFree_80C2F76 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80C2F76(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Despawn a battle object: clear the byte its second extra var points to
 * (presumably telling whoever spawned it that it is gone), then free the object. */
void release_flag_and_free_object_sub_80C2F76(BattleObject *object) {
    u8 *spawner_flag = object->ExtraBytes64;

    *spawner_flag = 0;
    call_object_freeMemory_sub_80C2F76(object);
}

/* Despawn entry point for a battle object; the flags are left as object_freeMemory sets them. */
Next battleObject_despawnAndFree_80C2F76(void) {
    release_flag_and_free_object_sub_80C2F76(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_applyTimerGreyShader_80C2F84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_sub_80C2F84(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* One step of each 5-bit channel (red, green, blue) of a BGR555 colour. */
#define BGR555_GREY_STEP 0x421

/* Tint the object's sprite with a grey shade whose brightness is its wobble/effect timer.
 * The flags after the call are the ones sprite_setColorShader leaves. */
TimerShade apply_timer_grey_shader(BattleObject *obj, ObjectHeader *obj_addr) {
    TimerShade shade;

    shade.level = obj->WobbleOrEffectTimer;
    shade.shader_color = shade.level * BGR555_GREY_STEP;
    call_sprite_setColorShader_sub_80C2F84(shade.shader_color, obj_addr);
    return shade;
}

/* battleObject_applyTimerGreyShader_80C2F84(R5 = battle object);
 * the callee's R3 and flags are left as sprite_setColorShader sets them. */
Next battleObject_applyTimerGreyShader_80C2F84(void) {
    TimerShade shade = apply_timer_grey_shader(G(BattleObject, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType1Obj3DOnPanel_80C2F96 ── */
/* Object type 1 index spawned by this routine */
enum { SPAWNED_OBJECT_INDEX_sub_80C2F96 = 0x3D };

SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn a type 1 battle object (index 0x3D) on the given panel as a child of `parent`.
 * The panel row, element, z and params are passed on to the spawner.
 * Returns the new object, or NULL if none could be spawned. */
BattleObject *spawn_child_object_sub_80C2F96(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                             BattleObject *parent, u32 damage, u8 *spawnedFlag) {
    BattleObject *object = spawn_type1(SPAWNED_OBJECT_INDEX_sub_80C2F96, panelY, element, z, params).object;

    if (object == NULL) {
        return object;
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    /* Inherit the parent's side and facing, and link back to it */
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->RelatedObject1Ptr = parent;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ExtraWord64 = (uintptr_t)spawnedFlag;
    /* Mark that the object exists */
    *spawnedFlag = 1;

    return object;
}

/* battleObject_spawnType1Obj3DOnPanel_80C2F96(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 *             r5 = parent object, r6 = damage word, r7 = address of the spawned flag) -> r0 = new object or 0 */
Next battleObject_spawnType1Obj3DOnPanel_80C2F96(void) {
    u32 parent = R5;
    R0 = (uintptr_t)spawn_child_object_sub_80C2F96(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u8, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedEffectAtPanel_80C2FBC ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
LinkedObject31Spawn spawn_and_link_object31(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);

enum {
    LINKED_EFFECT_TYPE = 4,
    LINKED_EFFECT_FRAMES = 0x3C,
    LINKED_EFFECT_SOUND = 0x92,
    EXTRA_VARS_OBJECT_ID = 0x11400,
};

/* Spawn a linked effect object on a panel for the given battle object, play its
 * sound, then spawn the accompanying extra-vars object. */
void spawn_panel_effect_sub_80C2FBC(u32 panelX, u32 panelY, BattleObject *parent) {
    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(panelX, panelY);

    /* the effect faces according to the parent's side and whether it is flipped */
    u32 facing = parent->Alliance ^ parent->DirectionFlip;
    u32 params = LINKED_EFFECT_TYPE | (facing << 8);

    LinkedObject31Spawn effect = spawn_and_link_object31(coords.x, coords.y, 0, params, parent);
    effect.spawned.object->Timer = LINKED_EFFECT_FRAMES;

    play_sound_effect(LINKED_EFFECT_SOUND, effect.spawned.neighbor_or_slot_mask);

    /* The extra-vars object gets the effect's timer length as its X, the other two
     * coordinates are what the linked object spawn left behind, and its extra-vars
     * word is the address of the parent's extra-vars area. */
    spawn_with_extra_vars(LINKED_EFFECT_FRAMES, effect.spawned.neighbor_or_slot_mask, effect.spawned.z_or_pool_end,
                          EXTRA_VARS_OBJECT_ID, (uintptr_t)&parent->ExtraVars);
}

/* battle_spawnLinkedEffectAtPanel_80C2FBC(r0 = panel X, r1 = panel Y, r5 = parent battle object) */
Next battle_spawnLinkedEffectAtPanel_80C2FBC(void) {
    u32 savedR4 = R4;
    spawn_panel_effect_sub_80C2FBC(R0, R1, G(BattleObject, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}
