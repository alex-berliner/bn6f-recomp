/*
 * battle/chips/darkness.c
 * The Darkness program advance.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x25_80BF6EC ── */
/* the handlers of off_80BF704 (typed functions, called directly) */
void setup_object_sprite_at_related(BattleObject *object);
void dispatch_object_action_battle_objectDispatchAction(BattleObject *object);
void free_enemy_actor(BattleObject *actor);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of battle object type 1, index 0x25: run the handler for the
 * object's current state (set up sprite / run action / free the actor), then
 * update its sprite. CurState is already a byte offset into the handler table. */
static void update_t1_object_0x25(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        setup_object_sprite_at_related(object);
        break;
    case CUR_STATE_UPDATE:
        dispatch_object_action_battle_objectDispatchAction(object);
        break;
    case CUR_STATE_DESTROY:
        free_enemy_actor(object);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t1_0x25_80BF6EC(the battle object); the object address is kept for the caller. */
Next t1_0x25_80BF6EC(void) {
    u32 object_addr = R5;
    update_t1_object_0x25(G(BattleObject, R5));
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── battle_setupObjectSpriteAtRelated ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
FrontDirection front_direction_of(BattleObject *obj);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ObjectFlip read_object_flip(BattleObject *obj);
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
SpawnHelperRest run_spawn_helper(u32 group, u32 kind, u32 spawn_arg, BattleObject *owner);
void run_object_action_battle_objectDispatchAction(BattleObject *object, u32 effectArg, u32 effectParam, u32 extraVars);

enum {
    SUMMON_SPRITE_LOAD_FLAGS = 0x80,
    SUMMON_SPRITE_COMPRESSED = 0x80, /* in the category byte of the entry */
    SUMMON_SPRITE_CATEGORY_MASK = 0x7F,
    SUMMON_SPAWN_ARG = 1,
};

/* Sets up a summoned navi beside its related object, as its table entry (chosen by Param1) says: name, sprite
 * and offset. It remembers where it started, spawns what belongs to it and runs its first action. */
void setup_object_sprite_at_related(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    const Rec_byte_80BF7A8 *entry = &byte_80BF7A8[object->Param1];
    u32 category = entry->unk_00 & SUMMON_SPRITE_CATEGORY_MASK;

    object->NameID = entry->unk_02;
    if ((entry->unk_00 & SUMMON_SPRITE_COMPRESSED) != 0) {
        sprite_decompress_temp(category, entry->unk_01);
    }
    load_object_sprite_sprite_load(SUMMON_SPRITE_LOAD_FLAGS, category, entry->unk_01, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    u32 facing = front_direction_of(object).facing_multiplier;
    BattleObject *related = object->RelatedObject1Ptr;
    object->XCoord = related->XCoord + ((entry->unk_04 * facing) << 16);
    object->YCoord = related->YCoord + (entry->unk_05 << 16);
    object->ZCoord = related->ZCoord;
    object->XVelocity = object->XCoord; /* it does not fly: these keep the start position */
    object->YVelocity = object->YCoord;
    object->ZVelocity = object->ZCoord;
    update_object_panels(object);
    object->ZCoord = 0;
    object->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(object->NameID);
    run_spawn_helper(actor.actor_type, actor.ai_index, SUMMON_SPAWN_ARG, object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    run_object_action_battle_objectDispatchAction(object, 0, 0, 0);
}

/* battle_setupObjectSpriteAtRelated(r5 = battle object) */
Next battle_setupObjectSpriteAtRelated(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    setup_object_sprite_at_related(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchAction ── */
void run_object_phase_sub_80BF800(BattleObject *object, u32 soundArg);
void run_attack_phase_sub_80BF888(BattleObject *obj, u32 spawnArg2, u32 spawnArg3);
void run_object_anim_phase(BattleObject *object);
void run_current_phase_sub_80BF9B0(BattleObject *object);
void run_lunge_phase(BattleObject *object, u32 sound);
void run_attack_phase_sub_80BFAD8(BattleObject *obj, u32 tickArg2, u32 tickArg3, u32 extraVarsParam);
void run_current_phase_sub_80BFC28(BattleObject *object);

/* CurAction is the byte offset of the handler in the behaviour set selected by Param1. */
enum {
    /* Param1 == 0 */
    ACTION_PHASE_FRAME = 0,
    ACTION_ATTACK = 4,
    ACTION_ANIMATION = 8,
    ACTION_WAIT_OR_DESTROY = 12,
    /* Param1 != 0 */
    ACTION_LUNGE = 0,
    ACTION_DIMMING_REGION_ATTACK = 4,
    ACTION_FADE_OUT_AND_DESTROY = 8,
};

/* Run the battle object's current action. effectArg, effectParam and extraVars are
 * handed on to the handlers that take them. */
void run_object_action_battle_objectDispatchAction(BattleObject *object, u32 effectArg, u32 effectParam,
                                                   u32 extraVars) {
    if (object->Param1 == 0) {
        switch (object->CurAction) {
        case ACTION_PHASE_FRAME:
            run_object_phase_sub_80BF800(object, effectArg);
            break;
        case ACTION_ATTACK:
            run_attack_phase_sub_80BF888(object, effectArg, effectParam);
            break;
        case ACTION_ANIMATION:
            run_object_anim_phase(object);
            break;
        case ACTION_WAIT_OR_DESTROY:
            run_current_phase_sub_80BF9B0(object);
            break;
        default:
            break; /* outside the table: out of domain */
        }
    } else {
        switch (object->CurAction) {
        case ACTION_LUNGE:
            run_lunge_phase(object, effectArg);
            break;
        case ACTION_DIMMING_REGION_ATTACK:
            run_attack_phase_sub_80BFAD8(object, effectArg, effectParam, extraVars);
            break;
        case ACTION_FADE_OUT_AND_DESTROY:
            run_current_phase_sub_80BFC28(object);
            break;
        default:
            break; /* outside the table: out of domain */
        }
    }
}

/* Entry for C callers, which supply only the object: the other handler arguments are zero. */
void dispatch_object_action_battle_objectDispatchAction(BattleObject *object) {
    run_object_action_battle_objectDispatchAction(object, 0, 0, 0);
}

/* battle_objectDispatchAction(r5 = battle object) */
Next battle_objectDispatchAction(void) {
    u32 object = R5;
    run_object_action_battle_objectDispatchAction(G(BattleObject, object), R2, R3, R7);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseFrame_80BF800 ── */
/* the handlers of off_80BF814 (typed functions, called directly) */
void update_alpha_fade_phase(BattleObject *obj, ObjectHeader *header, u32 soundArg);
u32 wait_then_start_action_4(BattleObject *obj);
/* Selectors of off_80BF814 (a byte offset; the ROM words, in order: 0x080bf81d, 0x080bf867). */
enum {
    RUN_BATTLE_OBJECT_RUN_ALPHA_FADE_PHASE_80BF81C = 0,
    RUN_BATTLE_OBJECT_WAIT_THIRTY_FRAMES_THEN_ADVANCE_80BF866 = 4,
};

/* Per-frame dispatch for a battle object: CurPhase is a byte offset into the
 * handler table (battleObject_runAlphaFadePhase_80BF81C, battleObject_waitThirtyFramesThenAdvance_80BF866). Whatever the handler leaves in the
 * registers and flags is this function's result. */
void run_object_phase_sub_80BF800(BattleObject *object, u32 soundArg) {
    u32 phase = object->CurPhase;

    switch (phase) {
    case RUN_BATTLE_OBJECT_RUN_ALPHA_FADE_PHASE_80BF81C:
        update_alpha_fade_phase(object, (ObjectHeader *)object, soundArg);
        break;
    case RUN_BATTLE_OBJECT_WAIT_THIRTY_FRAMES_THEN_ADVANCE_80BF866:
        wait_then_start_action_4(object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battleObject_dispatchCurPhaseFrame_80BF800(r5 = battle object) */
Next battleObject_dispatchCurPhaseFrame_80BF800(void) {
    run_object_phase_sub_80BF800(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_runAlphaFadePhase_80BF81C ── */
/* Game constants used by the fade phase */
#define FADE_SOUND_EFFECT_ID 0xFC /* sound effect played on the first frame */
#define FADE_PALETTE_INDEX   0x19 /* palette set on the first frame */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80BF81C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80BF81C(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
/* generated wrapper: sprite_disableAlpha calls its typed function disable_sprite_alpha directly (C values, no guest registers) */
static inline void call_sprite_disableAlpha_sub_80BF81C(ObjectHeader *r5) {
    disable_sprite_alpha(r5, (u32)(uintptr_t)r5);
}

void set_sprite_alpha_blend(u32 alpha_level, ObjectHeader *object);

/* One flash step lasts this many frames, and the effect ends after this many steps. */
#define FLASH_FRAMES_PER_STEP 2
#define FLASH_LAST_STEP       0xF

/* Alpha-fade phase of a battle object. The first frame plays the sound, resets the
 * timers and sets the palette. After that, Timer2 advances every other frame and
 * drives the sprite's alpha level. Once it passes the last step, alpha blending is
 * turned off and the object moves to phase 4. */
void update_alpha_fade_phase(BattleObject *obj, ObjectHeader *header, u32 soundArg) {
    if (obj->PhaseInitialized == 0) {
        call_PlaySoundEffect_sub_80BF81C(FADE_SOUND_EFFECT_ID, soundArg);
        obj->Timer = 0;
        obj->Timer2 = 0;
        call_sprite_setPalette_sub_80BF81C(FADE_PALETTE_INDEX, header);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    } else {
        u32 frames = obj->Timer + 1;
        obj->Timer = frames;

        if (frames >= FLASH_FRAMES_PER_STEP) {
            obj->Timer = 0;

            u32 step = obj->Timer2 + 1;
            obj->Timer2 = step;

            if (step > FLASH_LAST_STEP) {
                call_sprite_disableAlpha_sub_80BF81C(header);
                obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
                return;
            }
        }
    }

    set_sprite_alpha_blend(obj->Timer2, header);
}

/* battleObject_runAlphaFadePhase_80BF81C(r5 = battle object, r2 = passed through to PlaySoundEffect) */
Next battleObject_runAlphaFadePhase_80BF81C(void) {
    u32 object = R5;
    update_alpha_fade_phase(G(BattleObject, R5), G(ObjectHeader, R5), R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_waitThirtyFramesThenAdvance_80BF866 ── */
/* Result of one wait step: the time still left to wait, and the timer before
 * this frame's decrement (the carry and overflow flags come from that subtraction). */

/* Wait 30 frames, then move the battle object on to action 4.
 * timeLeft is the remaining time while still waiting, or 0 once the wait is over. */
u32 wait_then_start_action_4(BattleObject *obj) {
    u32 step;
    u32 timerAfter;

    /* first frame of this phase: start the countdown */
    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    step = obj->Timer;
    timerAfter = step - 1;
    obj->Timer = timerAfter;

    if ((s32)timerAfter > 0) {
    } else {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return step;
}

/* battleObject_waitThirtyFramesThenAdvance_80BF866(battle object) -> time left, flags */
Next battleObject_waitThirtyFramesThenAdvance_80BF866(void) {
    u32 step = wait_then_start_action_4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchAttackPhase_80BF888 ── */
DelayPhaseResult_battle_spawnTempAttackDelayPhase spawn_temp_attack_delay_phase(u32 r1, u32 r2, u32 r3,
                                                                                BattleObject *obj);
u32 update_ground_shake(BattleObject *obj, u32 r2);
PlayAnimDelayResult play_anim_and_delay(BattleObject *object, u32 animResult);

/* Byte offsets into the phase handler table, as stored in CurPhase. */
enum { PHASE_SPAWN_TEMP_ATTACK = 0, PHASE_SHAKE_GROUND = 4, PHASE_PLAY_ANIM_AND_DELAY = 8 };

/* Run the current phase of a battle object's action:
 * spawn the temporary attack and wait, shake the ground, or play the
 * animation and wait out the delay. */
void run_attack_phase_sub_80BF888(BattleObject *obj, u32 spawnArg2, u32 spawnArg3) {
    u32 phase = obj->CurPhase;
    /* ROM table of phase handler addresses; some handlers take the address as an argument */
    u32 handler = off_80BF89C[phase / sizeof(*off_80BF89C)];

    switch (phase) {
    case PHASE_SPAWN_TEMP_ATTACK:
        spawn_temp_attack_delay_phase(handler, spawnArg2, spawnArg3, obj);
        break;
    case PHASE_SHAKE_GROUND:
        update_ground_shake(obj, spawnArg2);
        break;
    case PHASE_PLAY_ANIM_AND_DELAY:
        play_anim_and_delay(obj, handler);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* battleObject_dispatchAttackPhase_80BF888(r5 = battle object) */
Next battleObject_dispatchAttackPhase_80BF888(void) {
    run_attack_phase_sub_80BF888(G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_spawnTempAttackDelayPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
/* generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 calls its typed function spawn_temp_attack directly (C values, no guest registers) */
static inline u32 call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_spawnTempAttackDelayPhase(u32 orig_r0, u32 x, u32 y,
                                                                                              u32 z, u32 params,
                                                                                              BattleObject *related_obj,
                                                                                              u32 result_addr) {
    return spawn_temp_attack(x, y, z, params, related_obj, G(u32, result_addr), orig_r0).header_flags_or_slot_mask;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    TEMP_ATTACK_DELAY_FRAMES = 0x1E,
    TEMP_ATTACK_SPAWN_PARAMS = 0x10032,
    TEMP_ATTACK_SPAWN_SOUND = 0x94,
    ATTACK_PHASE_AFTER_DELAY = 4
};

/* Attack phase: on entry, set the animation, spawn the temporary attack object and
 * play its sound. Then count the delay down and advance the phase when it expires. */
DelayPhaseResult_battle_spawnTempAttackDelayPhase spawn_temp_attack_delay_phase(u32 x, u32 y, u32 z,
                                                                                BattleObject *obj) {
    DelayPhaseResult_battle_spawnTempAttackDelayPhase result = {0};

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_DELAY;
        obj->Timer = TEMP_ATTACK_DELAY_FRAMES;

        /* the spawned attack is linked to this object and stored in its extra variables */
        u32 soundParam = call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_spawnTempAttackDelayPhase(
            TEMP_ATTACK_DELAY_FRAMES, x, y, z, TEMP_ATTACK_SPAWN_PARAMS, obj, (uintptr_t)&obj->ExtraWord60);
        play_sound_effect(TEMP_ATTACK_SPAWN_SOUND, soundParam);

        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.oldTimer = obj->Timer;
    s32 framesLeft = result.oldTimer - 1;
    obj->Timer = framesLeft;

    if (framesLeft <= 0) {
        /* Delay over: go to the next phase, not yet initialized */
        obj->CurPhaseAndPhaseInitialized = ATTACK_PHASE_AFTER_DELAY;
    }
    return result;
}

Next battle_spawnTempAttackDelayPhase(void) {
    u32 savedR4 = R4, savedR7 = R7; /* the spawn call uses r4/r7 as arguments */
    spawn_temp_attack_delay_phase(R1, R2, R3, G(BattleObject, R5));
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_objectGroundShakeUpdate ── */
u32 battle_set_object_anim(BattleObject *object, u32 anim);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void spawn_panel_pattern(u32 pattern, u32 variant, BattleObject *user);

enum {
    GROUND_SHAKE_ANIM = 2,
    SHAKE_CAMERA_MAGNITUDE = 2,
    SHAKE_CAMERA_DURATION = 0x6A,
    SHAKE_NEXT_PHASE = 8,
    SHAKE_SOUND = 0x2C + 0xFF,
    SHAKE_SOUND_PERIOD = 0x10,  /* frames between rumble sounds */
    SHAKE_SPAWN_VARIANT = 0x5A, /* variant of the spawned panel attack patterns */
    SHAKE_LAST_FRAME = 0x5A + 0x10
};

/* One frame of the ground-shake object: shake the camera, replay the rumble
 * every 16 frames, spawn panel attack patterns 0, 1 and 2 on frames 0, 8 and 16,
 * and move to the next phase once the duration has passed. */
u32 update_ground_shake(BattleObject *obj, u32 sound_param) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = 0;
        obj->Timer2 = 0;
        battle_set_object_anim(obj->ExtraObject60, GROUND_SHAKE_ANIM);
        sound_param = camera_initShakeEffect(SHAKE_CAMERA_MAGNITUDE, SHAKE_CAMERA_DURATION);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Rumble sound on a repeating 16-frame cycle */
    if (obj->Timer2 == 0) {
        play_sound_effect(SHAKE_SOUND, sound_param);
    }

    u32 sound_timer = obj->Timer2 + 1;
    obj->Timer2 = sound_timer;
    if (sound_timer >= SHAKE_SOUND_PERIOD) {
        obj->Timer2 = 0;
    }

    u32 frame = obj->Timer;
    if (frame == 0 || frame == BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP ||
        frame == BATTLE_OBJECT_TIMER_SIXTEEN_FRAME_WAIT) {
        u32 pattern = frame / BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP; /* 0, 1 or 2 */
        spawn_panel_pattern(pattern, SHAKE_SPAWN_VARIANT, obj);
    }

    u32 elapsed = obj->Timer + 1;
    obj->Timer = elapsed;

    if (elapsed > SHAKE_LAST_FRAME) {
        obj->CurPhaseAndPhaseInitialized = SHAKE_NEXT_PHASE;
    }
    return elapsed;
}

Next battle_objectGroundShakeUpdate(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    update_ground_shake(G(BattleObject, R5), R2);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_objectPlayAnimAndDelay ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_set_object_anim(BattleObject *object, u32 anim);
/* generated wrapper: battle_setObjectAnim calls its typed function battle_set_object_anim directly (C values, no guest registers) */
static inline u32 call_battle_setObjectAnim_battle_objectPlayAnimAndDelay(BattleObject *object, u32 anim) {
    return battle_set_object_anim(object, anim);
}

enum { PLAY_ANIM_DELAY_FRAMES = 30, PLAY_ANIM_ID = 3, PLAY_ANIM_NEXT_ACTION = 8 };

/* Start the animation once, then count down to the next action. */
PlayAnimDelayResult play_anim_and_delay(BattleObject *object, u32 animResult) {
    PlayAnimDelayResult result;

    if (object->PhaseInitialized == 0) {
        object->Timer = PLAY_ANIM_DELAY_FRAMES;
        animResult = call_battle_setObjectAnim_battle_objectPlayAnimAndDelay(object->ExtraObject60, PLAY_ANIM_ID);
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.timerBefore = object->Timer;
    result.framesRemaining = result.timerBefore - 1;
    object->Timer = result.framesRemaining;

    if ((s32)result.framesRemaining <= 0) {
        object->CurAction = PLAY_ANIM_NEXT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
        result.framesRemaining = 0;
    }

    return result;
}

Next battle_objectPlayAnimAndDelay(void) {
    PlayAnimDelayResult result = play_anim_and_delay(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_objectAnimPhase ── */
void reset_battle_object_phase(BattleObject *battle_object);

enum {
    ANIM_PHASE_ANIM = 4,                          /* animation played during this phase */
    ANIM_PHASE_FRAMES_battle_objectAnimPhase = 3, /* how long the phase lasts */
    ANIM_PHASE_NEXT_ACTION_battle_objectAnimPhase = 0xC,
};

/* Battle object phase: play an animation for a few frames, then move on to the next action. */
void run_object_anim_phase(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->CurAnim = ANIM_PHASE_ANIM;

        /* the second argument is only handed back in the result, which is not used here */
        reset_battle_object_phase(object->ExtraObject60);
        object->Timer = ANIM_PHASE_FRAMES_battle_objectAnimPhase;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;

    if (frames_left <= 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE; /* object header flag dropped when the phase ends */
        object->CurAction = ANIM_PHASE_NEXT_ACTION_battle_objectAnimPhase;
        /* also clears PhaseInitialized */
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battle_objectAnimPhase(void) {
    run_object_anim_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchWaitOrDestroyPhase_80BF9B0 ── */
void wait_for_future_panel_phase(BattleObject *obj);
u32 update_timed_self_destroy(BattleObject *battleObject);

/* CurPhase is a byte offset into the object's phase handler table */
enum { PHASE_WAIT_FOR_FUTURE_PANEL = 0, PHASE_TIMED_SELF_DESTROY = 4 };

/* Run the battle object's current phase: wait for the future panel, or count down to self-destroy. */
void run_current_phase_sub_80BF9B0(BattleObject *object) {
    switch (object->CurPhase) {
    case PHASE_WAIT_FOR_FUTURE_PANEL:
        wait_for_future_panel_phase(object);
        break;
    case PHASE_TIMED_SELF_DESTROY:
        update_timed_self_destroy(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* battleObject_dispatchWaitOrDestroyPhase_80BF9B0(r5 = battle object) */
Next battleObject_dispatchWaitOrDestroyPhase_80BF9B0(void) {
    u32 object = R5;
    run_current_phase_sub_80BF9B0(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_waitForFuturePanelPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
    bool c, v;
} call_battle_spawnChildObjectAtPanel_result;
ChildSpawnResult_battle_spawnChildObjectAtPanel spawn_child_object_at_panel(u32 panelX, u32 panelY, u32 element, u32 z,
                                                                            u32 params, BattleObject *parent,
                                                                            u32 damage, u8 *spawnedFlagPtr_addr);
/* generated wrapper: battle_spawnChildObjectAtPanel calls its typed function spawn_child_object_at_panel directly (C values, no guest registers) */
static inline call_battle_spawnChildObjectAtPanel_result call_battle_spawnChildObjectAtPanel(u32 r0, u32 r1, u32 r2,
                                                                                             u32 r3, u32 r4,
                                                                                             BattleObject *r5, u32 r6,
                                                                                             u8 *r7) {
    ChildSpawnResult_battle_spawnChildObjectAtPanel result =
        spawn_child_object_at_panel(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_battle_spawnChildObjectAtPanel_result){result.r1, result.r2, result.element, (false), (false)};
}

/* Value written to both the phase-initialized byte and the CurPhase/PhaseInitialized pair. */
#define FUTURE_PANEL_PHASE_STEP 4

/* Attack phase: on first entry, spawn a child object at the attacker's panel, then move to the next
 * phase once FuturePanelX has been cleared. */
void wait_for_future_panel_phase(BattleObject *obj) {
    u32 future_panel_x;

    if (obj->PhaseInitialized == 0) {
        call_battle_spawnChildObjectAtPanel(obj->PanelX, obj->PanelY, 0, 0, 1, obj->RelatedObject1Ptr,
                                            obj->DamageAndStaminaDamageCounterDisabler, &obj->FuturePanelX);
        /* Value written to both the phase-initialized byte and the CurPhase/PhaseInitialized pair */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    future_panel_x = obj->FuturePanelX;
    if (future_panel_x != 0) {
        return;
    }

    obj->CurPhaseAndPhaseInitialized = FUTURE_PANEL_PHASE_STEP;
}

Next battle_waitForFuturePanelPhase(void) {
    u32 saved_r4 = R4, obj = R5, saved_r6 = R6, saved_r7 = R7;
    wait_for_future_panel_phase(G(BattleObject, obj));
    R4 = saved_r4;
    R5 = obj;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_updateTimedSelfDestroy ── */
#define SELF_DESTROY_DELAY 30 /* frames before the object removes itself */

/* Count down an object's lifetime, starting the timer on the first call,
 * and switch the object to its destroy state when the time runs out. */
u32 update_timed_self_destroy(BattleObject *battleObject) {
    u32 result;
    s32 framesLeft;

    if (battleObject->PhaseInitialized == 0) {
        battleObject->Timer = SELF_DESTROY_DELAY;
        battleObject->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result = battleObject->Timer;
    framesLeft = result - 1;
    battleObject->Timer = framesLeft;

    if (framesLeft <= 0) {
        /* also resets action, phase and phase-initialized */
        battleObject->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return result;
}

Next object_updateTimedSelfDestroy(void) {
    u32 result = update_timed_self_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_lungePhaseDispatch ── */
void lunge_update(u32 sound_r2, BattleObject *object);
void wait_timer_then_set_action_object_waitTimerThenSetAction(BattleObject *obj, u32 *timerBefore);

/* CurPhase values of a lunge: byte offsets of the phase handlers (steps of 4). */
enum { LUNGE_PHASE_MOVE = 0, LUNGE_PHASE_WAIT = 4 };

/* Run the current phase of a battle object's lunge:
 * either the lunge movement itself, or the wait before the next action.
 * The sound value is handed on to the lunge movement. */
void run_lunge_phase(BattleObject *object, u32 sound) {
    switch (object->CurPhase) {
    case LUNGE_PHASE_MOVE:
        lunge_update(sound, object);
        break;
    case LUNGE_PHASE_WAIT: {
        u32 timerBefore; /* reported by the wait handler, not needed here */

        wait_timer_then_set_action_object_waitTimerThenSetAction(object, &timerBefore);
        break;
    }
    default:
        break; /* no other phase exists */
    }
}

/* battle_lungePhaseDispatch(r5 = battle object, r2 = sound value for the lunge movement) */
Next battle_lungePhaseDispatch(void) {
    u32 kept_r5 = R5;
    run_lunge_phase(G(BattleObject, R5), R2);
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── battle_lungeUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_lungeUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_lungeUpdate(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void spawn_illusion_pair(u32 variant, BattleObject *owner);

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_lungeUpdate(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
typedef struct {
    u32 flags;
    bool c;
    bool v;
} call_sprite_disableAlpha_result;
/* generated wrapper: sprite_disableAlpha calls its typed function disable_sprite_alpha directly (C values, no guest registers) */
static inline call_sprite_disableAlpha_result call_sprite_disableAlpha(ObjectHeader *r5) {
    SpriteAlphaResult result = disable_sprite_alpha(r5, (u32)(uintptr_t)r5);
    return (call_sprite_disableAlpha_result){result.flags,
                                             (u32)result.offset + (u32)(u32)(uintptr_t)r5 < (u32)result.offset,
                                             ((~((u32)result.offset ^ (u32)(u32)(uintptr_t)r5) &
                                               ((u32)result.offset ^ ((u32)result.offset + (u32)(u32)(uintptr_t)r5))) >>
                                              31) != 0};
}

enum {
    LUNGE_SOUND = 0x13B,
    LUNGE_START_OFFSET = 0x640000, /* start this far behind on X, and this high on Z */
    LUNGE_SPEED = 0xA0000,         /* per-frame movement forward and down */
    LUNGE_FRAMES = 10,
    LUNGE_SECOND_ILLUSION_FRAME = 7,
    LUNGE_NEXT_PHASE = 4
};

/* One frame of the lunge: the object swoops in diagonally from behind and above,
 * leaving illusions on the way, then snaps back to its panel. */
void lunge_update(u32 sound_param, BattleObject *object) {
    u32 timer;

    if (object->PhaseInitialized == 0) {
        u32 start_x_offset;

        call_PlaySoundEffect_battle_lungeUpdate(LUNGE_SOUND, sound_param);
        object->Timer = 0;

        /* Start behind the current position and up in the air */
        start_x_offset = (0 - call_object_getFrontDirection_battle_lungeUpdate(object)) * LUNGE_START_OFFSET;
        object->XCoord += start_x_offset;
        object->ZCoord = LUNGE_START_OFFSET;

        object->XVelocity = call_object_getFrontDirection_battle_lungeUpdate(object) * LUNGE_SPEED;
        object->ZVelocity = 0 - LUNGE_SPEED;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Move forward and down */
    object->XCoord += object->XVelocity;
    object->ZCoord += object->ZVelocity;

    /* Spawn illusions on frames 5 and 7 */
    timer = object->Timer;
    if (timer == LUNGE_SECOND_ILLUSION_FRAME || timer == BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY) {
        spawn_illusion_pair(0, object);
    }

    timer = object->Timer + 1;
    object->Timer = timer;

    if (timer >= LUNGE_FRAMES) {
        /* Lunge over: return to the panel, turn off transparency, advance the phase */
        call_object_setCoordinatesFromPanels_battle_lungeUpdate(object);
        call_sprite_disableAlpha((ObjectHeader *)object);
        object->CurPhaseAndPhaseInitialized = LUNGE_NEXT_PHASE;
    }
}

/* battle_lungeUpdate(r2 = passed on to the sound call, r5 = battle object) */
Next battle_lungeUpdate(void) {
    u32 kept_r5 = R5;
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    lunge_update(R2, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── object_waitTimerThenSetAction ── */
enum {
    NEXT_ACTION_object_waitTimerThenSetAction = 4 /* action entered once the wait is over */
};

/* Count the battle object's timer down by one. When it runs out, switch to the next action and reset
 * the phase state. *timerBefore receives the timer value that was decremented (for the flags). */
void wait_timer_then_set_action_object_waitTimerThenSetAction(BattleObject *obj, u32 *timerBefore) {
    u32 timer;

    /* first frame of the phase: clear the timer */
    if (obj->PhaseInitialized == 0) {
        obj->Timer = 0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    timer = obj->Timer;
    *timerBefore = timer;
    obj->Timer = timer - 1;

    if ((s32)(timer - 1) > 0) {
        return;
    }

    obj->CurAction = NEXT_ACTION_object_waitTimerThenSetAction;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* object_waitTimerThenSetAction(battle object) -> result, flags */
Next object_waitTimerThenSetAction(void) {
    u32 timerBefore;
    wait_timer_then_set_action_object_waitTimerThenSetAction(G(BattleObject, R5), &timerBefore);
    RETURN_TO_CALLER();
}

/* ── battleObject_runDimmingRegionAttackPhase_80BFAD8 ── */
ChargeShotResult update_arm_charge(BattleObject *obj);
u32 dimming_region_attack_tick(BattleObject *obj, u32 r1, u32 r2, u32 r3, u32 extraVarsParam);
WaitResult_battle_wait30FramesThenSetAction8 wait_30_frames_then_set_action_8(BattleObject *obj);

/* CurPhase values: byte offsets into the phase handler table */
enum { PHASE_ARM_CHARGE = 0, PHASE_REGION_ATTACK = 4, PHASE_WAIT_THEN_END = 8 };

/* Run the current phase of this battle object's dimming-region attack.
 * The last three arguments are only handed on to the region attack tick. */
void run_attack_phase_sub_80BFAD8(BattleObject *obj, u32 tickArg2, u32 tickArg3, u32 extraVarsParam) {
    u32 phase = obj->CurPhase;
    /* ROM table of phase handler addresses, indexed by the phase byte offset */
    u32 handler = off_80BFAEC[phase / sizeof(*off_80BFAEC)];

    switch (phase) {
    case PHASE_ARM_CHARGE:
        update_arm_charge(obj);
        break;
    case PHASE_REGION_ATTACK:
        /* the tick also receives its own handler address */
        dimming_region_attack_tick(obj, handler, tickArg2, tickArg3, extraVarsParam);
        break;
    case PHASE_WAIT_THEN_END:
        wait_30_frames_then_set_action_8(obj);
        break;
    default:
        break; /* past the table: out of domain */
    }
}

/* battleObject_runDimmingRegionAttackPhase_80BFAD8(r5 = battle object) */
Next battleObject_runDimmingRegionAttackPhase_80BFAD8(void) {
    u32 saved_r4 = R4;
    run_attack_phase_sub_80BFAD8(G(BattleObject, R5), R2, R3, R7);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_runArmChargePhase_80BFAF8 ── */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ARM_CHARGE_EFFECT = 0x4E, /* effect spawned at the arm when charging starts */
    ARM_CHARGE_EFFECT_FRAMES = 0x1E,
    ARM_SECOND_EFFECT = 0x4F, /* effect spawned at the arm partway through */
    ARM_SECOND_EFFECT_FRAMES = 0xA,
    ARM_CHARGE_NEXT_PHASE = 4, /* phase entered when the charge ends */
    COORD_FRACTION_BITS = 16
};

/* Spawn a charge effect at the object's battle arm, give it a lifetime and play its sound. */
static void spawn_arm_effect_sub_80BFAF8(BattleObject *obj, u32 effectId, u32 lifetime, u32 sound) {
    ArmPosition_getBattleArmPositionMaybe_8018810 arm =
        get_battle_arm_position(obj->NameID, 0, obj->Alliance, obj->DirectionFlip);
    u32 armX = arm.x;
    u32 armY = arm.y;

    /* The arm offset is in pixels; object coordinates are 16.16 fixed point. */
    u32 z = obj->ZCoord + (armY << COORD_FRACTION_BITS);
    u32 x = obj->XCoord + (armX << COORD_FRACTION_BITS);
    u32 y = obj->YCoord;

    BattleObject *effect = spawn_effect_object_0(x, y, z, effectId);
    effect->Timer = lifetime;

    /* the sound's second argument is the Y coordinate left over from the spawn */
    play_sound_effect(sound, y);
}

/* Attack phase: charge up at the battle arm, fire a second effect partway through,
 * then advance the object's phase when the timer runs out. */
ChargeShotResult update_arm_charge(BattleObject *obj) {
    ChargeShotResult result = {0};

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = 0;
        spawn_arm_effect_sub_80BFAF8(obj, ARM_CHARGE_EFFECT, ARM_CHARGE_EFFECT_FRAMES, SOUND_BUSTER_CHARGE);
        obj->Timer = BATTLE_OBJECT_TIMER_FORTY_FRAME_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Timer == BATTLE_OBJECT_TIMER_ATTACK_DELAY) {
        spawn_arm_effect_sub_80BFAF8(obj, ARM_SECOND_EFFECT, ARM_SECOND_EFFECT_FRAMES, SOUND_UNK_72);
    }

    result.timerBefore = obj->Timer;
    obj->Timer = result.timerBefore - 1;

    /* the countdown reached zero (or was already there) */
    if (result.timerBefore <= 1) {
        obj->CurPhaseAndPhaseInitialized = ARM_CHARGE_NEXT_PHASE;
    }
    return result;
}

Next battleObject_runArmChargePhase_80BFAF8(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    update_arm_charge(G(BattleObject, R5));
    R4 = savedR4, R5 = savedR5, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_dimmingRegionAttackPhaseTick ── */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
spawn_extra_regs spawn_extra_vars_object(u32 r1, u32 r2, u32 r3, u32 r4, u32 extra_vars);

typedef struct {
    BattleObject *object;
    u32 soundParam;
} call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_dimmingRegionAttackPhaseTick;
/* generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 calls its typed function spawn_temp_attack directly (C values, no guest registers) */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_dimmingRegionAttackPhaseTick
call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_dimmingRegionAttackPhaseTick(u32 x, u32 y, u32 z, u32 params,
                                                                               BattleObject *related_obj,
                                                                               u32 *result_addr) {
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 result =
        spawn_temp_attack(x, y, z, params, related_obj, result_addr, 0);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_dimmingRegionAttackPhaseTick){
        result.object, result.header_flags_or_slot_mask};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_dimmingRegionAttackPhaseTick(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_dimmingRegionAttackPhaseTick;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_dimmingRegionAttackPhaseTick
call_object_getCoordinatesForPanels_battle_dimmingRegionAttackPhaseTick(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_dimmingRegionAttackPhaseTick){result.x, result.y};
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_dimmingRegionAttackPhaseTick(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_battle_dimmingRegionAttackPhaseTick(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

enum {
    ATTACK_ANIM = 5,
    REGION_SPAWN_FRAME = 10,
    PHASE_LAST_FRAME = 0x1E,
    NEXT_PHASE_battle_dimmingRegionAttackPhaseTick = 8, /* written to CurPhase, which also clears PhaseInitialized */
    TEMP_ATTACK_PARAMS_battle_dimmingRegionAttackPhaseTick = 0x10E03,
    ATTACK_START_SOUND_battle_dimmingRegionAttackPhaseTick = 0xCE,
    REGION_PARAMS_battle_dimmingRegionAttackPhaseTick = 0x405FF11,
    REGION_LAST_PARAM = 3,
    EFFECT_HEIGHT_battle_dimmingRegionAttackPhaseTick = 0x100000,
    EFFECT_PARAMS_HIGH = 0x400, /* the attacker's flip is added to this */
    EFFECT_PARAMS_LOW = 0x1B,
    SHAKE_MAGNITUDE = 2,
    SHAKE_FRAMES = 0x28,
    EXTRA_VARS_OBJECT_PARAMS = 0x11E00,
};

/* First frame of the phase: set the attack animation, spawn the temporary
 * attack object at the given position and play its sound.
 * Returns the address of the word that receives the attack object, which is
 * handed on to the extra-vars object if that spawns on the same tick. */
static u32 start_dimming_region_attack(BattleObject *obj, u32 spawnX, u32 spawnY, u32 spawnZ) {
    obj->CurAnim = ATTACK_ANIM;
    obj->Timer = 0;

    call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_dimmingRegionAttackPhaseTick attack =
        call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_dimmingRegionAttackPhaseTick(
            spawnX, spawnY, spawnZ, TEMP_ATTACK_PARAMS_battle_dimmingRegionAttackPhaseTick, obj, &obj->ExtraWord60);
    play_sound_effect(ATTACK_START_SOUND_battle_dimmingRegionAttackPhaseTick, attack.soundParam);

    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    return (uintptr_t)&obj->ExtraWord60;
}

/* Spawn the dimming collision region on the panel in front of the attacker,
 * with its visual effect, a camera shake and an extra-vars object. */
static void spawn_dimming_region_battle_dimmingRegionAttackPhaseTick(BattleObject *obj, u32 extraVarsParam) {
    u32 panelX = call_object_getFrontDirection_battle_dimmingRegionAttackPhaseTick(obj) + obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    spawn_dimming_region(panelX, panelY, element, 0, REGION_PARAMS_battle_dimmingRegionAttackPhaseTick, obj, damage,
                         REGION_LAST_PARAM);

    call_object_getCoordinatesForPanels_result_battle_dimmingRegionAttackPhaseTick coords =
        call_object_getCoordinatesForPanels_battle_dimmingRegionAttackPhaseTick(panelX, panelY);
    /* effect parameters, mirrored according to the attacker's flip */
    u32 effectParams =
        ((EFFECT_PARAMS_HIGH + call_object_getFlip_battle_dimmingRegionAttackPhaseTick(obj)) << 8) + EFFECT_PARAMS_LOW;
    spawn_effect_object_0(coords.x, coords.y, EFFECT_HEIGHT_battle_dimmingRegionAttackPhaseTick, effectParams);

    u32 shakeResult =
        call_camera_initShakeEffect_80302a8_battle_dimmingRegionAttackPhaseTick(SHAKE_MAGNITUDE, SHAKE_FRAMES);
    spawn_extra_vars_object(SHAKE_FRAMES, shakeResult, EFFECT_HEIGHT_battle_dimmingRegionAttackPhaseTick,
                            EXTRA_VARS_OBJECT_PARAMS, extraVarsParam);
}

/* One frame of the dimming-region attack phase: set up on the first frame,
 * spawn the region on frame 10 and move on after frame 30. */
u32 dimming_region_attack_tick(BattleObject *obj, u32 spawnX, u32 spawnY, u32 spawnZ, u32 extraVarsParam) {
    if (obj->PhaseInitialized == 0) {
        extraVarsParam = start_dimming_region_attack(obj, spawnX, spawnY, spawnZ);
    }

    if (obj->Timer == REGION_SPAWN_FRAME) {
        spawn_dimming_region_battle_dimmingRegionAttackPhaseTick(obj, extraVarsParam);
    }

    u32 frame;
    frame = obj->Timer + 1;
    obj->Timer = frame;

    if (frame > PHASE_LAST_FRAME) {
        obj->CurPhaseAndPhaseInitialized = NEXT_PHASE_battle_dimmingRegionAttackPhaseTick;
    }
    return frame;
}

Next battle_dimmingRegionAttackPhaseTick(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    u32 result = dimming_region_attack_tick(G(BattleObject, R5), R1, R2, R3, R7);
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_wait30FramesThenSetAction8 ── */
#define WAIT_FRAMES_battle_wait30FramesThenSetAction8       30
#define ACTION_AFTER_WAIT_battle_wait30FramesThenSetAction8 8

/* Wait 30 frames on this battle object, then move it to action 8. */
WaitResult_battle_wait30FramesThenSetAction8 wait_30_frames_then_set_action_8(BattleObject *obj) {
    WaitResult_battle_wait30FramesThenSetAction8 result;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = WAIT_FRAMES_battle_wait30FramesThenSetAction8;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.framesBefore = obj->Timer;
    result.framesLeft = result.framesBefore - 1;
    obj->Timer = result.framesLeft;

    if ((s32)result.framesLeft <= 0) {
        /* Time is up: switch action and reset the phase state. */
        obj->CurAction = ACTION_AFTER_WAIT_battle_wait30FramesThenSetAction8;
        obj->CurPhaseAndPhaseInitialized = 0;
        result.framesLeft = 0;
    }
    return result;
}

/* battle_wait30FramesThenSetAction8(battle object in R5) */
Next battle_wait30FramesThenSetAction8(void) {
    WaitResult_battle_wait30FramesThenSetAction8 result = wait_30_frames_then_set_action_8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runFadeOutAndDestroyPhase_80BFC28 ── */
/* the handlers of off_80BFC3C (typed functions, called directly) */
FadeOutResult_sub_80BFC44 update_fade_out(BattleObject *obj);
WaitTickResult wait_30_frames_then_destroy(BattleObject *object);
/* Selectors of off_80BFC3C (a byte offset; the ROM words, in order: 0x080bfc45, 0x080bfc95). */
enum {
    RUN_BATTLE_OBJECT_FADE_OUT_SPRITE_PHASE_80BFC44 = 0,
    RUN_OBJECT_WAIT30_FRAMES_THEN_DESTROY = 4,
};

/* Run the battle object's current phase: first battleObject_fadeOutSpritePhase_80BFC44, then wait 30 frames
 * and destroy the object. CurPhase is a byte offset into the handler table. */
void run_current_phase_sub_80BFC28(BattleObject *object) {
    u32 phaseOffset = object->CurPhase;
    /* Table of phase handler addresses. */

    switch (phaseOffset) {
    case RUN_BATTLE_OBJECT_FADE_OUT_SPRITE_PHASE_80BFC44:
        update_fade_out(object);
        break;
    case RUN_OBJECT_WAIT30_FRAMES_THEN_DESTROY:
        wait_30_frames_then_destroy(object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battleObject_runFadeOutAndDestroyPhase_80BFC28(r5 = battle object); registers and flags are left as the handler sets them */
Next battleObject_runFadeOutAndDestroyPhase_80BFC28(void) {
    run_current_phase_sub_80BFC28(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_fadeOutSpritePhase_80BFC44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_sub_80BFC44(u32 battle_object) {
    reset_battle_object_phase(G(BattleObject, battle_object));
}

SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
/* generated wrapper: sprite_disableAlpha calls its typed function disable_sprite_alpha directly (C values, no guest registers) */
static inline void call_sprite_disableAlpha_sub_80BFC44(ObjectHeader *r5) {
    disable_sprite_alpha(r5, (u32)(uintptr_t)r5);
}

void set_sprite_alpha_blend(u32 alpha_level, ObjectHeader *object);

#define FADE_START_LEVEL     0x0F /* alpha level the fade starts from */
#define FADE_FRAMES_PER_STEP 3    /* frames between alpha level drops */
#define FADE_NEXT_PHASE      4    /* CurPhase/PhaseInitialized value after the fade */

/* Apply the current fade level (Timer2) as the sprite's alpha. */
static void apply_fade_alpha(BattleObject *obj) {
    set_sprite_alpha_blend(obj->Timer2, (ObjectHeader *)obj);
}

/* Fade the object's sprite out, then advance to the next phase. */
FadeOutResult_sub_80BFC44 update_fade_out(BattleObject *obj) {
    /* callers ignore the result while the fade is still running */
    const FadeOutResult_sub_80BFC44 still_fading = {0};

    if (obj->PhaseInitialized == 0) {
        /* first frame: set up the fade */
        obj->CurAnim = 0;
        call_battle_resetObjectPhaseCounter_80B8E58_sub_80BFC44(obj->ExtraWord60);
        obj->Timer = 0;
        obj->Timer2 = FADE_START_LEVEL;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        apply_fade_alpha(obj);
        return still_fading;
    }

    u32 frames = obj->Timer + 1;
    obj->Timer = frames;
    if (frames < FADE_FRAMES_PER_STEP) {
        apply_fade_alpha(obj);
        return still_fading;
    }

    /* drop the alpha level by one */
    obj->Timer = 0;
    s32 level = obj->Timer2 - 1;
    obj->Timer2 = level;
    if (level > 0) {
        apply_fade_alpha(obj);
        return still_fading;
    }

    /* faded out completely: stop blending and move on */
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    call_sprite_disableAlpha_sub_80BFC44((ObjectHeader *)obj);
    obj->CurPhaseAndPhaseInitialized = FADE_NEXT_PHASE;

    return (FadeOutResult_sub_80BFC44){FADE_NEXT_PHASE, FADE_NEXT_PHASE};
}

/* battleObject_fadeOutSpritePhase_80BFC44(r5 = battle object) */
Next battleObject_fadeOutSpritePhase_80BFC44(void) {
    update_fade_out(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── objectWait30FramesThenDestroy ── */

/* Keep the object around for 30 frames, then move it to the destroy state. */
WaitTickResult wait_30_frames_then_destroy(BattleObject *object) {
    WaitTickResult result;

    /* First frame: start the countdown. */
    if (object->PhaseInitialized == 0) {
        object->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.timer_before = object->Timer;
    result.remaining_frames = result.timer_before - 1;
    object->Timer = result.remaining_frames;

    if ((s32)result.remaining_frames <= 0) {
        /* Overwrites state, action, phase and the initialized flag at once. */
        result.remaining_frames = CUR_STATE_DESTROY;
        object->CurStateActionPhaseAndPhaseInitialized = result.remaining_frames;
    }
    return result;
}

/* objectWait30FramesThenDestroy(battle object) -> result, flags */
Next objectWait30FramesThenDestroy(void) {
    WaitTickResult tick = wait_30_frames_then_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeEnemyActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_object_freeEnemyActor;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_object_freeEnemyActor
call_unpackVerActorTyAndAIIdx_800F29C_object_freeEnemyActor(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_object_freeEnemyActor){result.actor_type, result.ai_index};
}

void teardown_run(u32 kind, u32 slot, u32 entry_r5);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Free an enemy's battle object: run the teardown for its actor type, clear the
 * byte it registered in its extra vars (if any), then release the object. */
void free_enemy_actor(BattleObject *actor) {
    call_unpackVerActorTyAndAIIdx_800F29C_result_object_freeEnemyActor id =
        call_unpackVerActorTyAndAIIdx_800F29C_object_freeEnemyActor(actor->NameID);

    /* the teardown handlers work on this same object and leave it in place */
    teardown_run(id.actor_type, id.ai_index, (uintptr_t)actor);

    u8 *linked_byte = actor->ExtraBytes64;
    if (linked_byte != NULL) {
        *linked_byte = 0;
    }

    release_battle_object_memory(actor);
}

/* object_freeEnemyActor(r5 = battle object); r0-r3, r5-r12 and flags are as the callees leave them */
Next object_freeEnemyActor(void) {
    u32 saved_r4 = R4; /* the teardown changes r4, which our callers expect kept */
    free_enemy_actor(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnChildObjectAtPanel ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define CHILD_OBJECT_INDEX 0x25

/* Spawn a type 1 battle object (index 0x25) at a panel, as a child of `parent`.
 * The child takes the parent's alliance and facing. If `spawnedFlagPtr` is not
 * null, the byte it points to is set to 1 once the child exists.
 * The result's scratch members that no caller needs are left at zero. */
ChildSpawnResult_battle_spawnChildObjectAtPanel spawn_child_object_at_panel(u32 panelX, u32 panelY, u32 element, u32 z,
                                                                            u32 params, BattleObject *parent,
                                                                            u32 damage, u8 *spawnedFlagPtr) {
    ChildSpawnResult_battle_spawnChildObjectAtPanel result = {0};
    SpawnedBattleObject spawned;
    BattleObject *child;
    u32 headerFlags;

    /* the spawn position is taken from panelY, element and z, in that order */
    spawned = spawn_type1(CHILD_OBJECT_INDEX, panelY, element, z, params);
    child = spawned.object;

    result.object = (uintptr_t)spawned.object;
    result.element = element;
    result.parent = (uintptr_t)parent;

    if (child == NULL) {
        result.flagValue = 0;
        return result;
    }

    child->PanelX = panelX;
    child->PanelY = panelY;
    child->Element = element;
    child->DamageAndStaminaDamageCounterDisabler = damage;
    child->RelatedObject1Ptr = parent;
    child->ExtraWord64 = (uintptr_t)spawnedFlagPtr;
    if (spawnedFlagPtr != NULL) {
        *spawnedFlagPtr = 1;
    }

    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    headerFlags = child->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    child->Flags = headerFlags;

    result.flagValue = headerFlags;
    return result;
}

/* battle_spawnChildObjectAtPanel(r0 = panel X, r1 = panel Y, r2 = element, r3 = z,
 * r4 = spawn params, r5 = parent, r6 = damage, r7 = spawned-flag pointer) -> r0 = child */
Next battle_spawnChildObjectAtPanel(void) {
    ChildSpawnResult_battle_spawnChildObjectAtPanel result =
        spawn_child_object_at_panel(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u8, R7));
    R0 = result.object;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── ai_spawnPanelPatternAttack_80BFD02 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80BFD02(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

ObjectHeader *spawn_child_attack_object_ai_spawnPanelAttackHit_80D07A0(u32 panel_x, u32 panel_y, u32 element,
                                                                       u32 spawn_z, u32 spawn_params,
                                                                       BattleObject *parent, u32 damage);

enum {
    PANEL_LIST_END_sub_80BFD02 = 0x7F, /* column value that ends a pattern's list */
    LAST_PATTERN_sub_80BFD02 = 2,
    TYPES_PER_PATTERN_sub_80BFD02 = 8, /* step of the type byte between patterns */
    HIT_PARAM_BYTE_0_sub_80BFD02 = 5,  /* lowest byte of the spawn parameters */
    HIT_PARAM_BYTE_2_sub_80BFD02 = 8,  /* third byte of the spawn parameters */
    HIT_ELEMENT_sub_80BFD02 = 1,
    HIT_SPAWN_Z_sub_80BFD02 = 0x60000,
};

/* Spawn one panel attack hit on each panel of the chosen pattern, measured from the user's panel
 * and mirrored to face the user's front. Each hit carries the user's damage. */
void spawn_panel_pattern(u32 pattern, u32 variant, BattleObject *user) {
    u32 type_byte = (LAST_PATTERN_sub_80BFD02 - pattern) * TYPES_PER_PATTERN_sub_80BFD02 + variant;
    /* Packed spawn parameters, lowest byte first: fixed, type, fixed, pattern. */
    u32 params = HIT_PARAM_BYTE_0_sub_80BFD02 | ((type_byte & 0xFF) << 8) | (HIT_PARAM_BYTE_2_sub_80BFD02 << 16) |
                 ((pattern & 0xFF) << 24);

    const PanelPatternEntry_sub_80BFD02 *panel = off_80BFD68[pattern];
    u32 front = call_object_getFrontDirection_sub_80BFD02(user);

    for (; panel->columns_ahead != PANEL_LIST_END_sub_80BFD02; panel++) {
        u32 panel_x = panel->columns_ahead * front + user->PanelX;
        u32 panel_y = panel->row_offset + user->PanelY;
        u32 damage = user->DamageAndStaminaDamageCounterDisabler;

        ObjectHeader *hit = spawn_child_attack_object_ai_spawnPanelAttackHit_80D07A0(
            panel_x, panel_y, HIT_ELEMENT_sub_80BFD02, HIT_SPAWN_Z_sub_80BFD02, params, user, damage);

        hit->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
}

Next ai_spawnPanelPatternAttack_80BFD02(void) {
    /* Our caller expects these two kept across the spawns. */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    spawn_panel_pattern(R0, R1, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnIllusionPair ── */
ObjectFlip read_object_flip(BattleObject *obj);
illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);

enum {
    ILLUSION_COORD_DROP = 0x10000, /* amount Y and Z are lowered from the owner's position */
    FIRST_ILLUSION_BASE_PARAMS = 0x141308,
    SECOND_ILLUSION_BASE_PARAMS = 0x1308,
    ILLUSION_SHARED_EXTRA_VAR = 0x8108, /* first extra var, the same for both copies */
    FIRST_ILLUSION_EXTRA_VAR = 0xF,     /* second extra var of each copy */
    SECOND_ILLUSION_EXTRA_VAR = 0x101000F
};

/* Spawn one illusion at the owner's position, with Y and Z each lowered.
 * Returns the spawner's result, whose parent is the owner to use from here on. */
static illusion_spawn_result spawn_illusion_beside(BattleObject *owner, u32 variant, u32 baseParams, u32 spawnFlags) {
    u32 flip = read_object_flip(owner).flipped;
    /* packed parameters: flip in the top byte, the caller's variant added at byte 2 */
    u32 params = (flip << 24) + baseParams + (variant << 16);

    u32 x = owner->XCoord;
    u32 y = owner->YCoord - ILLUSION_COORD_DROP;
    u32 z = owner->ZCoord - ILLUSION_COORD_DROP;

    return spawn_illusion_object(x, y, z, params, owner, ILLUSION_SHARED_EXTRA_VAR, spawnFlags);
}

/* Spawn the pair of illusions for a battle object. */
void spawn_illusion_pair(u32 variant, BattleObject *owner) {
    illusion_spawn_result first =
        spawn_illusion_beside(owner, variant, FIRST_ILLUSION_BASE_PARAMS, FIRST_ILLUSION_EXTRA_VAR);

    spawn_illusion_beside(first.parent, variant, SECOND_ILLUSION_BASE_PARAMS, SECOND_ILLUSION_EXTRA_VAR);
}

/* battle_spawnIllusionPair(r0 = variant, r5 = owner object) */
Next battle_spawnIllusionPair(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    spawn_illusion_pair(R0, G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}
