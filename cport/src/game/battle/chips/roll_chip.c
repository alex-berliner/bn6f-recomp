/*
 * battle/chips/roll_chip.c
 * The Roll chip navi, and an object next to her.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x2c_80C07BC ── */
/* Jump-table trampoline for a battle object's per-state update. */

u32 battle_object_init(BattleObject *object, u32 caller_value);
u32 battle_object_update_sub_80C0840(BattleObject *object, u32 entry_r2, u32 entry_r3, u32 entry_r4);
u32 clear_extra_byte_and_free(BattleObject *object);

/* Run the handler for the battle object's current state: spawn setup, per-action
 * update, or freeing.  Returns what the handler leaves as the object value. */
static u32 dispatch_battle_object_state(BattleObject *object, u32 object_address, u32 update_first_arg,
                                        u32 update_second_arg, u32 caller_value) {
    u32 result = object_address;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        result = battle_object_init(object, caller_value);
        break;
    case CUR_STATE_UPDATE:
        result = battle_object_update_sub_80C0840(object, update_first_arg, update_second_arg, caller_value);
        break;
    case CUR_STATE_DESTROY:
        result = clear_extra_byte_and_free(object);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
    return result;
}

/* t1_0x2c_80C07BC(r5 = battle object) -> r5, r8, r9, r10, r11, r12 */
Next t1_0x2c_80C07BC(void) {
    R5 = dispatch_battle_object_state(G(BattleObject, R5), R5, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battleObject_init_80C07DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_sub_80C07DC(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80C07DC(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80C07DC(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80C07DC(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline u32 call_sprite_setFlip_sub_80C07DC(u32 flipMode, u32 object) {
    return set_sprite_flip_sprite_setFlip(flipMode, object).flip;
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80C07DC(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_setColorShader(u32 color_shader, ObjectHeader *header) {
    u32 result = set_color_shader(color_shader, header);
    return (u32)(uintptr_t)header + result;
}

u32 sprite_decompress_temp(u32 category, u32 index);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 battle_object_update_sub_80C0840(BattleObject *object, u32 entry_r2, u32 entry_r3, u32 entry_r4);

enum {
    INIT_SPRITE_ARCHIVE = 0x0C,   /* archive holding the object's sprite */
    INIT_SPRITE_SLOT = 0x50,      /* sprite slot within that archive */
    INIT_SPRITE_TILE_BANK = 0x80, /* VRAM tile bank the graphics load into */
    INIT_PARAM1_ALT_PALETTE = 4,  /* Param1 value that selects the alternate palette */
    INIT_PALETTE_DEFAULT = 0,
    INIT_PALETTE_ALTERNATE = 1,
    INIT_COLOR_SHADER_NONE = 0x7FFF, /* full-bright, no tint */
    INIT_ANIM_FRAME_FIRST = 0
};

/* Set up a battle object's sprite (decompress, load, animate, palette, shader),
 * switch it to its update phase and run its first update tick.
 * The three kept values are handed to the decompressor, which gives them back;
 * the two caller values are handed on to the update.
 * Returns the object as left by the update. */
u32 battle_object_init(BattleObject *object, u32 caller_value) {
    /* Decompress the sprite's tile data. */
    sprite_decompress_temp(INIT_SPRITE_ARCHIVE, INIT_SPRITE_SLOT);

    /* Mark the object as visible. */
    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Load the decompressed graphics into VRAM. */
    call_sprite_load_sub_80C07DC(INIT_SPRITE_TILE_BANK, INIT_SPRITE_ARCHIVE, INIT_SPRITE_SLOT, (ObjectHeader *)object);

    /* Fetch animation script for the sprite. */
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);

    /* Turn on the shadow for the sprite. */
    call_sprite_hasShadow((ObjectHeader *)object);

    /* Reset the current animation index (live and copy). */
    object->CurAnim = INIT_ANIM_FRAME_FIRST;
    object->CurAnimCopy = INIT_ANIM_FRAME_FIRST;

    /* Apply the first animation. */
    call_sprite_setAnimation_sub_80C07DC(INIT_ANIM_FRAME_FIRST, (ObjectHeader *)object);

    /* Reload animation data after the reset. */
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);

    /* Position the object from its home-panel coordinates. */
    call_object_setCoordinatesFromPanels_sub_80C07DC(object);

    /* Drop depth to ground level (the original clears 32 bits starting at Z). */
    *(u32 *)&object->Z = 0;

    /* Mirror sprite to match the object's facing direction. */
    u32 facing = call_object_getFlip_sub_80C07DC(object);
    u32 sprite_state = call_sprite_setFlip_sub_80C07DC(facing, (uintptr_t)object);

    /* Alternate palette when Param1 selects it. */
    u32 palette = (object->Param1 == INIT_PARAM1_ALT_PALETTE) ? INIT_PALETTE_ALTERNATE : INIT_PALETTE_DEFAULT;
    call_sprite_setPalette_sub_80C07DC(palette, (ObjectHeader *)object);

    /* Full-bright colour shader. */
    u32 sprite_block = call_sprite_setColorShader(INIT_COLOR_SHADER_NONE, (ObjectHeader *)object);

    /* Transition the state machine to the update phase. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* Run the state-specific post-init routine. */
    return battle_object_update_sub_80C0840(object, sprite_state, sprite_block, caller_value);
}

/* battleObject_init_80C07DC(r4, r5, r7, r10) -> r5, r8, r9, r10, r11, r12 */
Next battleObject_init_80C07DC(void) {
    R5 = battle_object_init(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchActionUpdate_80C0840 ── */
void run_battle_object_phase(BattleObject *object);
u32 run_current_phase_battleObject_runCurPhase_80C0912(u32 sound_param, BattleObject *object_addr,
                                                       BattleObject *object);
void run_object_phase_battleObject_dispatchPhaseHandler_80C0A4C(u32 arg2, u32 arg3, BattleObject *object);
u32 run_phase_handler_sub_80C0B76(BattleObject *obj, u32 callerArg);
u32 run_battle_object_phase_sub_80C0C04(BattleObject *battle_object, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                        u32 object_address);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void set_wobble_color_shader(BattleObject *object);

/* CurAction values (byte offsets into the handler table) */
enum {
    WOBBLER_FIRST_ACTION = 0,
    WOBBLER_JUMP_AND_BOUNCE = 4,
    WOBBLER_SHOOT = 8,
    WOBBLER_RISE = 0xC,
    WOBBLER_SPAWN_AND_LEAVE = 0x10,
};

/* Per-frame update: run the current action, advance the sprite and shade it by its wobble. Some actions spawn
 * an object and hand on the spawn values, which are leftovers of the caller. Returns the object. */
u32 battle_object_update_sub_80C0840(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 spawn_params) {
    switch (object->CurAction) {
    case WOBBLER_FIRST_ACTION:
        run_battle_object_phase(object);
        break;
    case WOBBLER_JUMP_AND_BOUNCE:
        run_current_phase_battleObject_runCurPhase_80C0912(0, object, object);
        break;
    case WOBBLER_SHOOT:
        run_object_phase_battleObject_dispatchPhaseHandler_80C0A4C(spawn_y, spawn_z, object);
        break;
    case WOBBLER_RISE:
        run_phase_handler_sub_80C0B76(object, 0);
        break;
    case WOBBLER_SPAWN_AND_LEAVE:
        run_battle_object_phase_sub_80C0C04(object, spawn_y, spawn_z, spawn_params, 0);
        break;
    default: /* past the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
    set_wobble_color_shader(object);
    return (uintptr_t)object;
}

/* battleObject_dispatchActionUpdate_80C0840(r5 = battle object) -> r5 = the same object */
Next battleObject_dispatchActionUpdate_80C0840(void) {
    R5 = battle_object_update_sub_80C0840(G(BattleObject, R5), R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseHandler_80C0870 ── */
/* the handlers of off_80C0884 (typed functions, called directly) */
void advance_battle_object_phase(BattleObject *object);
void battleObject_runFirstTurnPhase(BattleObject *obj);
/* Battle object phase dispatcher (0x080C0870). Reads the battle object's current phase byte and uses
 * it directly as a byte offset into the handler table at off_80C0884: phase 0 ->
 * battleObject_runIntroFlashPhase_80C088C phase 4 -> battleObject_runFirstTurnPhase_80C08EE The
 * handler is called so that it returns straight back to this function, which then returns to its
 * caller. Whatever the handler leaves behind is passed on to that caller. Typing off_80C0884 as a
 * table of handler addresses in those headers would allow an array access here. */

/* Selectors of off_80C0884 (a byte offset; the ROM words, in order: 0x080c088d, 0x080c08ef). */
enum {
    RUN_BATTLE_OBJECT_RUN_INTRO_FLASH_PHASE_80C088C = 0,
    RUN_BATTLE_OBJECT_RUN_FIRST_TURN_PHASE_80C08EE = 4,
};

/* Look up the handler for the object's current phase and run it. */
void run_battle_object_phase(BattleObject *object) {
    u32 phase = object->CurPhase;
    /* Table of phase handler addresses, the phase is a byte offset into it */
    switch (phase) {
    case RUN_BATTLE_OBJECT_RUN_INTRO_FLASH_PHASE_80C088C:
        advance_battle_object_phase(object);
        break;
    case RUN_BATTLE_OBJECT_RUN_FIRST_TURN_PHASE_80C08EE:
        battleObject_runFirstTurnPhase(object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battleObject_dispatchPhaseHandler_80C0870(r5 = battle object) */
Next battleObject_dispatchPhaseHandler_80C0870(void) {
    run_battle_object_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runIntroFlashPhase_80C088C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 sound_param;
} call_spawn_t1_0x0_EffectObject_result;
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    SpawnedBattleObject result = spawn_type4(0, r1, r2, r3, r4);
    return (call_spawn_t1_0x0_EffectObject_result){result.neighbor_or_slot_mask};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80C088C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    INTRO_EFFECT_Z_BIAS = 0x140000, /* added to the object's Z for the spawned effect */
    INTRO_EFFECT_PARAMS = 0x26,     /* parameter word of the spawned effect */
    INTRO_FLASH_SOUND = 0x94,       /* sound effect played as the flashing starts */
    INTRO_FLASH_DURATION = 0x1F,    /* initial value of the flash countdown */
    INTRO_FLASH_COUNTDOWN_STEP = 2, /* taken off the countdown on every tick */
};

/* battleObject_runIntroFlashPhase_80C088C: drive one phase of a battle object's flashing intro effect.
 *   - First visit (PhaseInitialized == 0): spawn the effect at the object's coordinates
 *     (with a Z bias), play the phase sound, set up the flash countdown, reset the tick
 *     timer and mark the phase initialized.
 *   - Later visits: flash the object by setting the visible flag and clearing it again
 *     on odd ticks, and count the countdown down. Once it runs out, leave the object
 *     visible, clear the countdown and finish the phase.
 */
void advance_battle_object_phase(BattleObject *object) {
    if (!object->PhaseInitialized) {
        u32 effect_x = object->XCoord;
        u32 effect_y = object->YCoord;
        u32 effect_z = object->ZCoord + INTRO_EFFECT_Z_BIAS;

        call_spawn_t1_0x0_EffectObject_result spawned =
            call_spawn_t1_0x0_EffectObject(effect_x, effect_y, effect_z, INTRO_EFFECT_PARAMS);

        object->WobbleOrEffectTimer = INTRO_FLASH_DURATION;
        call_PlaySoundEffect_sub_80C088C(INTRO_FLASH_SOUND, spawned.sound_param);
        object->Timer = 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED; /* PhaseInitialized once the effect is spawned */
        return;
    }

    /* Phase already running: flashing animation. */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    if (++object->Timer & 1) {
        /* odd tick: hide the object again */
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    s32 ticks_left = object->WobbleOrEffectTimer - INTRO_FLASH_COUNTDOWN_STEP;
    object->WobbleOrEffectTimer = ticks_left;
    if (ticks_left > 0) {
        return;
    }

    /* Animation over: keep the object visible and complete the phase. */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->WobbleOrEffectTimer = 0;
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

/* battleObject_runIntroFlashPhase_80C088C(r5 = battle object) -> r5, r10 unchanged */
Next battleObject_runIntroFlashPhase_80C088C(void) {
    advance_battle_object_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runFirstTurnPhase_80C08EE ── */
/* battleObject_runFirstTurnPhase_80C08EE: advance the first-turn phase of a battle object.
 * On the first call, set the phase timer to 15 and mark the phase as initialized.
 * On later calls, count the timer down. When it reaches zero, switch the object's
 * action to wait-for-animation and clear its current phase. */
void battleObject_runFirstTurnPhase(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_FIFTEEN_FRAME_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Timer is a zero-extended halfword; the original's signed "greater than" test is on the decremented value. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return;
    }

    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Entry point: reads the object pointer from the input register, makes one call, returns no results or flags. */
Next battleObject_runFirstTurnPhase_80C08EE(void) {
    battleObject_runFirstTurnPhase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurPhase_80C0912 ── */
void try_target_and_set_phase(BattleObject *object);
void battle_object_phase_step_battleObject_runIntroDelayStep_80C0956(BattleObject *obj, u32 sound_param);
u32 battleObject_jumpUpPhase(BattleObject *obj);
u32 update_bounce(BattleObject *obj);
u32 update_battle_object_battleObject_runSpawnEffectDelay_80C0A0E(BattleObject *obj);

/* CurPhase values: byte offsets into the phase handler table. */
enum {
    PHASE_ACQUIRE_TARGET = 0,
    PHASE_INTRO_DELAY = 4,
    PHASE_JUMP_UP = 8,
    PHASE_BOUNCE = 12,
    PHASE_SPAWN_EFFECT_DELAY = 16
};

/* Run the handler for the object's current phase.
 * Returns the object the handler leaves as the current one. */
u32 run_current_phase_battleObject_runCurPhase_80C0912(u32 sound_param, BattleObject *object_addr,
                                                       BattleObject *object) {
    switch (object->CurPhase) {
    case PHASE_ACQUIRE_TARGET:
        try_target_and_set_phase(object);
        break;
    case PHASE_INTRO_DELAY:
        battle_object_phase_step_battleObject_runIntroDelayStep_80C0956(object, sound_param);
        break;
    case PHASE_JUMP_UP:
        return battleObject_jumpUpPhase(object);
    case PHASE_BOUNCE:
        return update_bounce(object);
    case PHASE_SPAWN_EFFECT_DELAY:
        return update_battle_object_battleObject_runSpawnEffectDelay_80C0A0E(object_addr);
    default: /* past the end of the handler table: out of domain */
        break;
    }
    return (uintptr_t)object_addr;
}

/* r2 = sound parameter, r5 = battle object -> r5 */
Next battleObject_runCurPhase_80C0912(void) {
    R5 = run_current_phase_battleObject_runCurPhase_80C0912(R2, G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_panelObject_tryTargetAndSetPhase_80C0938 ── */
enum { PHASE_RESET = 0, PHASE_EXECUTE_PANEL_EFFECT = 4, ACTION_NO_TARGET = 0x0C };

FrontTargetPanel find_nearest_front_panel_target(BattleObject *obj);

/* Look for a front-panel target for this battle object. If one is found, record its
 * panel coordinates and enter the panel effect phase. Otherwise switch to the
 * no-target action and reset the phase. */
void try_target_and_set_phase(BattleObject *object) { /* same object as `object`; kept for the callers' interface */

    FrontTargetPanel target = find_nearest_front_panel_target(object);

    if (target.x != 0) {
        object->Param3 = target.x;
        object->Param4 = target.y;
        object->CurPhaseAndPhaseInitialized = PHASE_EXECUTE_PANEL_EFFECT;
    } else {
        object->CurAction = ACTION_NO_TARGET;
        object->CurPhaseAndPhaseInitialized = PHASE_RESET;
    }
}

Next battle_panelObject_tryTargetAndSetPhase_80C0938(void) {
    u32 saved_r7 = R7;
    try_target_and_set_phase(G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runIntroDelayStep_80C0956 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80C0956(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Object phase step for battleObject_runIntroDelayStep_80C0956 (080C0956-080C0988).
 * First tick (PhaseInitialized == 0): start the animation, play the sound,
 * arm a 5-tick timer and mark the phase as initialized.
 * Later ticks: count the timer down. When it reaches zero, clear the
 * object's visible flag and advance to phase 8. */
#define SOUND_EFFECT_PHASE_START 0xBE

enum {
    INTRO_DELAY_ANIM_battleObject_runIntroDelayStep_80C0956 = 2, /* animation shown during the intro delay */
};

void battle_object_phase_step_battleObject_runIntroDelayStep_80C0956(BattleObject *obj, u32 sound_param) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnimAndCurAnimCopy = INTRO_DELAY_ANIM_battleObject_runIntroDelayStep_80C0956;
        /* The caller's sound parameter is passed through to PlaySoundEffect unchanged. */
        call_PlaySoundEffect_sub_80C0956(SOUND_EFFECT_PHASE_START, sound_param);
        obj->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return;
    }

    u8 flags = obj->Flags;
    obj->Flags = flags & ~OBJECT_FLAG_VISIBLE; /* header flag bit cleared when the delay ends */
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
}

/* battleObject_runIntroDelayStep_80C0956: takes the object and the sound parameter; the object is left in place. */
Next battleObject_runIntroDelayStep_80C0956(void) {
    battle_object_phase_step_battleObject_runIntroDelayStep_80C0956(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_jumpUpPhase_80C0988 ── */
void spawn_effect_near_object(BattleObject *object);

enum {
    JUMP_UP_LAUNCH_TIMER_FRAMES = 4,  /* countdown started on the launch frame */
    JUMP_UP_EFFECT_PERIOD_FRAMES = 5, /* frames between spawned effects */
    JUMP_UP_NEXT_PHASE = 0xC,         /* phase entered at the top of the jump */
    JUMP_UP_Z_VELOCITY = 15 << 16,    /* 16.16 fixed point */
    JUMP_UP_TOP_HEIGHT = 0xA0         /* whole units of Z */
};

/* battleObject_jumpUpPhase_80C0988 (080C0988-080C09C6).
 * Jump-up phase: on the first frame, set the timer, start the upward
 * velocity and mark the phase initialized. Otherwise, apply gravity-free
 * velocity to Z and switch to the next phase once the object reaches the top
 * height. Then count the timer down and, when it expires, restart it and
 * spawn a jittered effect near the object. Returns the object. */
u32 battleObject_jumpUpPhase(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = JUMP_UP_LAUNCH_TIMER_FRAMES;
        obj->ZVelocity = JUMP_UP_Z_VELOCITY;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    } else {
        u32 z = obj->ZCoord + obj->ZVelocity;
        obj->ZCoord = z;
        if (((s32)z >> 16) >= JUMP_UP_TOP_HEIGHT) {
            obj->CurPhaseAndPhaseInitialized = JUMP_UP_NEXT_PHASE;
            return (uintptr_t)obj;
        }
    }

    /* Count the timer down; keep running while it stays positive. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return (uintptr_t)obj;
    }

    obj->Timer = JUMP_UP_EFFECT_PERIOD_FRAMES;
    spawn_effect_near_object(obj);
    return (uintptr_t)obj;
}

Next battleObject_jumpUpPhase_80C0988(void) {
    R5 = battleObject_jumpUpPhase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runBounceStep_80C09C6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80C09C6(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

void spawn_effect_near_object(BattleObject *object);

enum { BOUNCE_PHASE_LANDED = 0x10, BOUNCE_EFFECT_INTERVAL_FRAMES = 3 };

/* Update a bouncing battle object each frame.
 * Manages initialization, vertical movement, ground snap, and the effect timer.
 * Returns the object. */
u32 update_bounce(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        /* First-time bounce setup: timer=1, flip velocity, load panel coords */
        obj->Timer = 1;
        obj->ZVelocity = 0 - obj->ZVelocity;
        /* the panel X and Y are read together as one halfword starting at Param3 */
        obj->PanelXY = *(u16 *)&obj->Param3;
        call_object_setCoordinatesFromPanels_sub_80C09C6(obj);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    } else {
        /* Advance height: Z += ZVelocity */
        u32 z = obj->ZCoord;
        u32 z_velocity = obj->ZVelocity;
        u32 new_z = z + z_velocity;
        obj->ZCoord = new_z;

        /* the integer height is the signed upper halfword */
        s32 height = (s32)new_z >> 16;
        /* the "above ground" test also depends on signed overflow of the addition */
        bool overflow = ((s32)z >= 0 && (s32)z_velocity >= 0 && (s32)new_z < 0) ||
                        ((s32)z < 0 && (s32)z_velocity < 0 && (s32)new_z >= 0);
        bool still_above = height != 0 && (height < 0) == overflow;

        if (!still_above) {
            /* Landed (or below ground): snap Z, change phase, skip the timer */
            obj->ZCoord = 0;
            obj->CurPhaseAndPhaseInitialized = BOUNCE_PHASE_LANDED;
            return (uintptr_t)obj;
        }
    }

    /* Tick the effect timer down */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return (uintptr_t)obj;
    }

    /* Timer expired: restart it and spawn an effect near the object */
    obj->Timer = BOUNCE_EFFECT_INTERVAL_FRAMES;
    spawn_effect_near_object(obj);
    return (uintptr_t)obj;
}

/* battleObject_runBounceStep_80C09C6(r5 = object pointer) -> r5 */
Next battleObject_runBounceStep_80C09C6(void) {
    R5 = update_bounce(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runSpawnEffectDelay_80C0A0E ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_EFFECT_HEIGHT_OFFSET = 0x14 << 16, /* the effect appears this far above the object */
    DELAY_EFFECT_PARAMS = 0x26               /* parameter word of the effect spawned here */
};

/* Battle object phase update. On the first pass (phase not yet initialized),
 * arm a 5-tick timer, spawn the effect at the object's position (raised in Z),
 * make the object visible and mark the phase as initialized. On later passes,
 * count the timer down and, when it reaches zero, switch the current action to 8
 * and clear the phase.
 * Returns the object's address. */
u32 update_battle_object_battleObject_runSpawnEffectDelay_80C0A0E(BattleObject *obj) {
    BattleObject *object = obj;

    if (object->PhaseInitialized == 0) {
        object->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
        spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord + SPAWN_EFFECT_HEIGHT_OFFSET,
                              DELAY_EFFECT_PARAMS);
        object->Flags |= OBJECT_FLAG_VISIBLE;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return (uintptr_t)obj;
    }

    /* Count the timer down; keep going while it is still above zero. */
    s32 remaining = object->Timer - 1;
    object->Timer = remaining;
    if (remaining > 0) {
        return (uintptr_t)obj;
    }

    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;
    return (uintptr_t)obj;
}

/* battleObject_runSpawnEffectDelay_80C0A0E(r5 = battle object) -> r5 */
Next battleObject_runSpawnEffectDelay_80C0A0E(void) {
    R5 = update_battle_object_battleObject_runSpawnEffectDelay_80C0A0E(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseHandler_80C0A4C ── */
void advance_phase3_to_phase4(BattleObject *obj);
void battle_object_tick_battleObject_shootAtFrontPanel_80C0A90(u32 arg1, u32 arg2, u32 arg3, BattleObject *obj);
void update_battle_object_phase(BattleObject *obj);

/* CurPhase is a byte offset into the phase handler table. */
enum {
    PHASE_ADVANCE_TO_SHOOT = 0,
    PHASE_SHOOT_AT_FRONT_PANEL = 4,
    PHASE_TICK_TIMER_battleObject_dispatchPhaseHandler_80C0A4C = 8
};

/* Run the handler for the battle object's current phase. */
void run_object_phase_battleObject_dispatchPhaseHandler_80C0A4C(u32 arg2, u32 arg3, BattleObject *object) {
    u32 phase = object->CurPhase;
    u32 handler = off_80C0A60[phase / sizeof(*off_80C0A60)]; /* Phase handler table */

    switch (phase) {
    case PHASE_ADVANCE_TO_SHOOT:
        advance_phase3_to_phase4(object);
        break;
    case PHASE_SHOOT_AT_FRONT_PANEL:
        /* The shooting handler also receives its own table entry and the caller's extra arguments. */
        battle_object_tick_battleObject_shootAtFrontPanel_80C0A90(handler, arg2, arg3, object);
        break;
    case PHASE_TICK_TIMER_battleObject_dispatchPhaseHandler_80C0A4C:
        update_battle_object_phase(object);
        break;
    default: /* past the end of the table: never happens */
        break;
    }
}

/* battleObject_dispatchPhaseHandler_80C0A4C(r5 = battle object; r2, r3 passed on to the phase handler) */
Next battleObject_dispatchPhaseHandler_80C0A4C(void) {
    run_object_phase_battleObject_dispatchPhaseHandler_80C0A4C(R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── advancePhase3ToPhase4_80C0A6C ── */
/* Frames a battle object spends in phase 3 (the wait animation) before it moves on. */
enum { PHASE3_WAIT_FRAMES = 9 };

/* Phase 3 -> 4 transition for a battle object.
 * First call: set the animation to the wait animation, load the timer with the wait
 * frame count, and mark the phase as initialized (4). Later calls: count the timer
 * down, and once it has run out, move the object to phase 4. */
void advance_phase3_to_phase4(BattleObject *obj) {
    s32 timer;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        obj->Timer = PHASE3_WAIT_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return;
    }

    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

/* advancePhase3ToPhase4_80C0A6C: the battle object comes in as an argument, returns nothing. */
Next advancePhase3ToPhase4_80C0A6C(void) {
    advance_phase3_to_phase4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_shootAtFrontPanel_80C0A90 ── */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
FrontDirection front_direction_of(BattleObject *obj);
void spawn_dimming_collision_region(u32 regionParamA, u32 regionParamB, BattleObject *battleObjectAddr,
                                    BattleObject *battleObject);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Attack object shooter. On its first frame (PhaseInitialized == 0) it spawns
 * the attack object, arms the shot timers and fires at the panel in front.
 * On later frames it animates, plays the shot sound on animation frame 1, and
 * counts the timers down, firing again each time the shot timer runs out. */

/* Spawn parameter packed into three bytes. The original's Param1 == 4 branch
 * sets the high byte to 1 and then back to 0, so the value is always 0x010512. */
#define SHOT_SPAWN_PARAM 0x010512u
#define SHOT_SOUND       0xBFu

enum {
    SINGLE_SHOT = 1,      /* shots for every other shooter variant */
    VOLLEY_SHOTS = 3,     /* shots for the BATTLE_OBJECT_PARAM1_SHOT variant */
    ANIM_COUNTER_MASK = 7 /* the animation counter wraps every 8 frames */
};

/* Aim one panel ahead of the object's front direction and fire there. */
static void fire_at_front_panel(BattleObject *obj) {
    u32 front = front_direction_of(obj).facing_multiplier;
    u32 target_x = front + obj->PanelX;
    u32 target_y = obj->PanelY;
    spawn_dimming_collision_region(target_x, target_y, obj, obj);
}

/* First frame: spawn the attack object, arm the timers, fire the first shot. */
static void shot_start(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *obj) {
    u32 variant = obj->Param1;
    BattleObject *attack =
        spawn_temp_attack(spawn_x, spawn_y, spawn_z, SHOT_SPAWN_PARAM, obj, &obj->ExtraWord6c, variant).object;

    /* The attack object keeps updating during time stop. */
    attack->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    obj->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;
    obj->Timer2 = BATTLE_OBJ_TIMER2_SHOT_WAIT;

    /* Param1 is read again here, as the original does after the spawn. */
    u32 shots_left = SINGLE_SHOT;
    if (obj->Param1 == BATTLE_OBJECT_PARAM1_SHOT) {
        shots_left = VOLLEY_SHOTS;
    }
    obj->ExtraWord60 = shots_left;

    fire_at_front_panel(obj);
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Later frames: animate, play the sound on frame 1, count the timers down. */
static void shot_countdown(u32 sound_param, BattleObject *obj) {
    u32 anim = (obj->ExtraWord68 + 1) & ANIM_COUNTER_MASK;
    obj->ExtraWord68 = anim;
    if (anim == 1) {
        play_sound_effect(SHOT_SOUND, sound_param);
    }

    /* Frame timer: 32-bit signed result, as the original's bgt sees it. */
    s32 frame_timer = obj->Timer - 1;
    obj->Timer = frame_timer;
    if (frame_timer > 0) {
        return;
    }

    obj->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;

    /* Shot timer: when it is still positive, fire again. */
    s32 shot_timer = obj->Timer2 - 1;
    obj->Timer2 = shot_timer;
    if (shot_timer > 0) {
        fire_at_front_panel(obj);
        return;
    }

    /* Shot timer ran out: spend one of the remaining shots. */
    if (--obj->ExtraWord60 != 0) {
        obj->Timer2 = BATTLE_OBJ_TIMER2_SHOT_WAIT;
        fire_at_front_panel(obj);
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
        return;
    }

    /* No shots left: move on to phase 8. */
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
}

void battle_object_tick_battleObject_shootAtFrontPanel_80C0A90(u32 arg1, u32 arg2, u32 arg3, BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        shot_start(arg1, arg2, arg3, obj);
    } else {
        shot_countdown(arg2, obj);
    }
}

Next battleObject_shootAtFrontPanel_80C0A90(void) {
    battle_object_tick_battleObject_shootAtFrontPanel_80C0A90(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseTimer_80C0B4A ── */
/* Per-frame phase update for a battle object.
 * First frame of a phase: reset the animation and extra var, arm a 10-frame timer,
 * and mark the phase as initialized. Later frames: count the timer down, and when it
 * runs out, switch the action to 0x0C and clear the phase. */
#define PHASE_INIT_TIMER_FRAMES 10
#define PHASE_EXPIRED_ACTION    0x0C /* action entered when the phase timer runs out */
#define PHASE_EXTRA_VAR_INDEX   0x0C /* byte position in ExtraVars of the word reset on phase start */

void update_battle_object_phase(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        /* First frame of this phase: reset state and arm the timer */
        obj->CurAnim = 0;
        *(u32 *)&obj->ExtraVars[PHASE_EXTRA_VAR_INDEX] = 0;
        obj->Timer = PHASE_INIT_TIMER_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Count the timer down; the expiry test uses the value before it is narrowed by the store */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    /* Timer expired: advance to the expired action and clear the phase */
    obj->CurAction = PHASE_EXPIRED_ACTION;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_tickPhaseTimer_80C0B4A: the object pointer arrives in R5 */
Next battleObject_tickPhaseTimer_80C0B4A(void) {
    update_battle_object_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseTick_80C0B76 ── */
/* the handlers of off_80C0B88 (typed functions, called directly) */
void tickHitReact(BattleObject *obj, u32 soundArg);
u32 battleObject_riseAndSpawnTrail(BattleObject *object);
/* battleObject_dispatchPhaseTick_80C0B76: per-phase tick dispatcher for a battle object. Reads the
 * object's CurPhase, looks the phase up in the two-entry handler table at off_80C0B88 and runs that
 * handler. The handler is given the phase, its own address and the dispatcher caller's third argument,
 * and returns straight to the dispatcher's caller, which sees whatever the handler leaves behind. */

/* Selectors of off_80C0B88 (a byte offset; the ROM words, in order: 0x080c0b91, 0x080c0bc3). */
enum {
    RUN_BATTLE_OBJECT_TICK_HIT_REACT_80C0B90 = 0,
    RUN_BATTLE_OBJECT_RISE_AND_SPAWN_TRAIL_80C0BC2 = 4,
};

/* Run the battle object's handler for its current phase. The handler's results
 * are left where it put them, so nothing is returned. */
u32 run_phase_handler_sub_80C0B76(BattleObject *obj, u32 callerArg) {
    u32 phase = obj->CurPhase;
    /* ROM table of phase handler addresses; CurPhase is a byte offset into it */
    switch (phase) {
    case RUN_BATTLE_OBJECT_TICK_HIT_REACT_80C0B90:
        tickHitReact(obj, callerArg);
        return (uintptr_t)obj;
    case RUN_BATTLE_OBJECT_RISE_AND_SPAWN_TRAIL_80C0BC2:
        return battleObject_riseAndSpawnTrail(obj);
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        return (uintptr_t)obj;
    }
}

Next battleObject_dispatchPhaseTick_80C0B76(void) {
    R5 = run_phase_handler_sub_80C0B76(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickHitReact_80C0B90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_tickHitReact_80C0B90(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Named IDs and masks used by the hit-react tick. If bn6f_constants.h already names
 * animation 2 or sound 0xBE, use that name instead of these. */
enum {
    HIT_REACT_ANIM = 2,            /* animation: hit react */
    HIT_REACT_SOUND_EFFECT = 0xBE, /* sound effect: hit react */
};

/* Hit-react tick for one battle object.
 * Phase 0 (not yet initialized): start the hit animation, play the hit-react sound, and arm a 5-tick timer.
 * Otherwise: count the timer down; when it runs out, clear the "hit reacting" flag and move on. */
void tickHitReact(BattleObject *obj, u32 soundArg) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnimAndCurAnimCopy = HIT_REACT_ANIM;

        /* The sound call is assumed to leave the object pointer in place, so obj stays valid. */
        call_PlaySoundEffect_battleObject_tickHitReact_80C0B90(HIT_REACT_SOUND_EFFECT, soundArg);

        obj->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Count the timer down. The branch is taken only while the new value is still positive. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return;
    }

    /* Timer expired: clear the hit-reacting bit and advance the phase. */
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

/* battleObject_tickHitReact_80C0B90(r2, r5 = object) -> r5 unchanged, r10 unchanged */
Next battleObject_tickHitReact_80C0B90(void) {
    tickHitReact(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_riseAndSpawnTrail_80C0BC2 ── */
void spawn_effect_near_object(BattleObject *object);

enum {
    RISE_Z_VELOCITY = 0xF << 16, /* 15 units per frame upward (16.16 fixed point) */
    RISE_TOP_HEIGHT = 0xA0       /* integer height at which the climb ends */
};

/* Rising phase of a battle object. On the first frame it starts the climb: timer 4 and
 * an upward Z velocity of 15. Each later frame it adds the velocity to Z. Once the height
 * (integer part of Z) reaches the top it switches action and stops. Until then a countdown
 * fires a jittered trail effect every 5 frames. Returns the object's address. */
u32 battleObject_riseAndSpawnTrail(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        /* First frame: start the rise. */
        object->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
        object->ZVelocity = RISE_Z_VELOCITY;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    } else {
        /* Climb by one step of Z velocity. */
        u32 newZ = object->ZCoord + object->ZVelocity;
        object->ZCoord = newZ;

        s32 height = (s32)newZ >> 16;
        if (height >= RISE_TOP_HEIGHT) {
            /* Reached the top: hand over to the next action and reset the phase. */
            object->CurAction = CUR_ACTION_PLAY_ANIM_WAIT;
            object->CurPhaseAndPhaseInitialized = 0;
            return (uintptr_t)object;
        }
    }

    /* Countdown: when it expires, restart it and fire the trail effect. */
    s32 remaining = object->Timer - 1;
    object->Timer = remaining;
    if (remaining > 0) {
        return (uintptr_t)object;
    }

    object->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
    spawn_effect_near_object(object);
    return (uintptr_t)object;
}

/* battleObject_riseAndSpawnTrail_80C0BC2: r5 -> r5 */
Next battleObject_riseAndSpawnTrail_80C0BC2(void) {
    R5 = battleObject_riseAndSpawnTrail(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseStep_80C0C04 ── */
u32 tick_phase3(BattleObject *obj, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4);
u32 battle_object_phase_step_sub_80C0C48(BattleObject *object, u32 ctx2, u32 ctx3, u32 ctx4);

/* The phase byte is a byte offset into the handler table. */
enum {
    PHASE_TICK = 0,
    PHASE_SPAWN_SUB_OBJECT_THEN_DESTROY = 4,
};

/* Run the handler for the battle object's current phase.
 * Returns the object address as the handler leaves it: the tick phase keeps the one passed in. */
u32 run_battle_object_phase_sub_80C0C04(BattleObject *battle_object, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                        u32 object_address) {
    switch (battle_object->CurPhase) {
    case PHASE_TICK:
        tick_phase3(battle_object, spawn_arg2, spawn_arg3, spawn_arg4);
        break;
    case PHASE_SPAWN_SUB_OBJECT_THEN_DESTROY:
        object_address = battle_object_phase_step_sub_80C0C48(battle_object, spawn_arg2, spawn_arg3, spawn_arg4);
        break;
    default:
        break; /* no handler: the phase is past the end of the table */
    }
    return object_address;
}

/* battleObject_dispatchPhaseStep_80C0C04(r5 = battle object) -> r5 r8 r9 r10 r11 r12 as the handler leaves them.
 * The original's push {lr} / pop {pc} is replaced by RETURN_TO_CALLER(). */
Next battleObject_dispatchPhaseStep_80C0C04(void) {
    R5 = run_battle_object_phase_sub_80C0C04(G(BattleObject, R5), R2, R3, R4, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhase3_80C0C20 ── */
void spawn_linked_object_type2d(BattleObject *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

/* battleObject_tickPhase3_80C0C20 (080C0C20-080C0C48): phase 3 of a battle object.
 * On first entry, set a 10-frame timer and mark the phase as initialized.
 * Afterwards, count the timer down. When it reaches zero, spawn a linked object
 * for the related object and advance the current phase to 4.
 * Returns the fourth spawn argument unchanged. */

enum { PHASE3_START_TIMER = 10, PHASE_NEXT = 4 };

u32 tick_phase3(BattleObject *obj, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4) {
    if (obj->PhaseInitialized == 0) {
        /* First frame of the phase: arm the timer and mark it initialized. */
        obj->Timer = PHASE3_START_TIMER;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return spawnArg4;
    }

    /* Count down. Keep signed arithmetic so that a timer already at 0 goes negative. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return spawnArg4;
    }

    /* Timer expired: spawn from the related object, then advance the phase. */
    spawn_linked_object_type2d(obj->RelatedObject1Ptr, 0, spawnArg2, spawnArg3, spawnArg4);
    obj->CurPhaseAndPhaseInitialized = PHASE_NEXT;
    return spawnArg4;
}

Next battleObject_tickPhase3_80C0C20(void) {
    R4 = tick_phase3(G(BattleObject, R5), R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnSubObjectThenTimedDestroy_80C0C48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_offset_from_slot(u32 raw_slot);
/* generated wrapper: battle_baitSlotToByteOffset_80E199A calls its typed function record_offset_from_slot directly (C values, no guest registers) */
static inline u32 call_sub_80E199A(u32 raw_slot) {
    return record_offset_from_slot(raw_slot);
}

void spawn_child_object_4e(u32 panel_x, u32 panel_y, u32 spawn_r2, u32 spawn_r3, u32 spawn_r4, BattleObject *parent,
                           u32 damage);
/* generated wrapper: battle_spawnPanelChildObject_80CE224 calls its typed function spawn_child_object_4e directly (C values, no guest registers) */
static inline void call_sub_80CE224(u32 panel_x, u32 panel_y, u32 spawn_r2, u32 spawn_r3, u32 spawn_r4,
                                    BattleObject *parent, u32 damage) {
    spawn_child_object_4e(panel_x, panel_y, spawn_r2, spawn_r3, spawn_r4, parent, damage);
}

/* Phase step for a battle object (battleObject_spawnSubObjectThenTimedDestroy_80C0C48).
 * Phase not yet initialized: compute the damage result, call the related
 * object's setup routine (battle_spawnPanelChildObject_80CE224) with the object's direction angle and
 * move sub-state, then arm a 90-frame timer and mark the phase as initialized (4).
 * Phase initialized: count the timer down, and when it runs out, switch the
 * object to CUR_STATE_DESTROY.
 * ctx2..ctx4 are the caller's r2..r4, passed through unchanged to battle_spawnPanelChildObject_80CE224.
 * Returns the object pointer unchanged (the original leaves r5 as it was). */
u32 battle_object_phase_step_sub_80C0C48(BattleObject *object, u32 ctx2, u32 ctx3, u32 ctx4) {
    if (object->PhaseInitialized == 0) {
        u32 damage_result = call_sub_80E199A(object->Damage);
        u32 direction_angle = object->DirectionAngle;
        u32 move_sub_state = object->MoveSubState;
        BattleObject *related_object = object->RelatedObject1Ptr;

        call_sub_80CE224(direction_angle, move_sub_state, ctx2, ctx3, ctx4, related_object, damage_result);

        object->Timer = BATTLE_OBJECT_TIMER_TIMED_DESTROY_DELAY; /* 90 frames */
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    } else {
        s32 timer = object->Timer - 1;
        object->Timer = timer;
        if (timer <= 0) {
            object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        }
    }
    return (uintptr_t)object;
}

/* battleObject_spawnSubObjectThenTimedDestroy_80C0C48: r2 r3 r4 r5 (in) -> r5 (out). r6 is preserved. */
Next battleObject_spawnSubObjectThenTimedDestroy_80C0C48(void) {
    u32 entry_r6 = R6;
    R5 = battle_object_phase_step_sub_80C0C48(G(BattleObject, R5), R2, R3, R4);
    /* The battle_spawnPanelChildObject_80CE224 wrapper leaves r6 holding the damage result, so restore
     * the entry value, as the original's pop {r6,pc} does. */
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_freeAndClear_80C0C8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline u32 call_object_freeMemory(BattleObject *obj) {
    release_battle_object_memory(obj);
    return (u32)(uintptr_t)obj;
}

/* Clear the byte that the object's extra-vars pointer refers to, then free the object's memory.
 * Returns the object pointer as object_freeMemory leaves it in r5. */
u32 clear_extra_byte_and_free(BattleObject *object) {
    u8 *extra_ptr = object->ExtraBytes64;
    *extra_ptr = 0;
    return call_object_freeMemory(object);
}

/* battleObject_freeAndClear_80C0C8C(r5 = object) -> r5 */
Next battleObject_freeAndClear_80C0C8C(void) {
    R5 = clear_extra_byte_and_free(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_findNearestFrontPanelTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
typedef struct {
    u32 result;
    u32 value;
} call_object_getPanelsExceptCurrentFiltered_result_object_findNearestFrontPanelTarget;
/* generated wrapper: object_getPanelsExceptCurrentFiltered calls its typed function get_other_panels_filtered directly (C values, no guest registers) */
static inline call_object_getPanelsExceptCurrentFiltered_result_object_findNearestFrontPanelTarget
call_object_getPanelsExceptCurrentFiltered_object_findNearestFrontPanelTarget(u32 required, u32 forbidden,
                                                                              BattleObject *object, u8 *panel_list) {
    u32 result = get_other_panels_filtered(required, forbidden, object, panel_list);
    return (call_object_getPanelsExceptCurrentFiltered_result_object_findNearestFrontPanelTarget){result, 0};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_findNearestFrontPanelTarget(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_findNearestFrontPanelTarget(u32 object, u32 aux,
                                                                                      u32 wanted_set,
                                                                                      u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

/* Panel list entries are packed as (y << 4) | x. */
#define PANEL_ENTRY_X(entry) ((entry) & 7)
#define PANEL_ENTRY_Y(entry) ((entry) >> 4)

#define FRONT_TARGET_CANDIDATES 8
/* A panel to stand on (one step back from a target) must have none of these flags. */
#define STAND_PANEL_FORBIDDEN_FLAGS 0x0F800000
/* Starting X and Y distance, before any candidate has been picked. */
#define NO_CANDIDATE_DISTANCE 0xFF

enum { FRAME_SIZE_object_findNearestFrontPanelTarget = 0x44 }; /* bytes the original keeps on the stack for it */

/* Find the nearest panel in front of the object that is a target for its side.
 * Nearest means the smallest X distance, with ties broken by the Y checks below.
 * `frame` is a guest stack buffer: the panel list is built at its start, followed
 * by the list of candidates.
 * Returns panel (0, 0) if no candidate is in front. If the initial panel list is
 * empty, returns x = 0 and y = the second value of the list call. */
FrontTargetPanel find_nearest_front_panel_target(BattleObject *obj) {
    _Alignas(u32) u8 frame[FRAME_SIZE_object_findNearestFrontPanelTarget];
    u8 *panels = frame;
    u8 *candidates = &frame[FRONT_TARGET_CANDIDATES];

    /* Collect the panels matching this alliance's target flags. */
    u32 targetFlags = off_80C0D90[obj->Alliance];
    call_object_getPanelsExceptCurrentFiltered_result_object_findNearestFrontPanelTarget list =
        call_object_getPanelsExceptCurrentFiltered_object_findNearestFrontPanelTarget(targetFlags, 0, obj, panels);

    FrontTargetPanel best = {0, 0};
    s32 panelCount = list.result;
    if (panelCount == 0) {
        best.x = list.result;
        best.y = list.value;
        return best;
    }

    /* Keep the panels in front of the object whose preceding panel is usable. */
    u32 candidateCount = 0;
    s32 i = 0;
    do {
        u32 entry = panels[i];
        u32 x = PANEL_ENTRY_X(entry);
        u32 y = PANEL_ENTRY_Y(entry);

        u32 objX = obj->PanelX;
        u32 facing = obj->Alliance ^ obj->DirectionFlip;
        bool inFront = facing == 0 ? (s32)x > (s32)objX : (s32)objX > (s32)x;

        if (inFront) {
            /* Step one panel back from the target, towards the object. */
            u32 standX = x - call_object_getFrontDirection_object_findNearestFrontPanelTarget(obj);

            BattleObject *related = obj->RelatedObject1Ptr;
            u32 relatedX = related->PanelX;
            u32 relatedY = related->PanelY;

            /* The related object's own panel is always accepted. */
            bool usable = (standX == relatedX && y == relatedY) ||
                          call_object_checkPanelParameters_object_findNearestFrontPanelTarget(
                              standX, y, 0, STAND_PANEL_FORBIDDEN_FLAGS) != 0;

            if (usable) {
                candidates[candidateCount] = standX | (y << 4);
                candidateCount++;
            }
        }
        i++;
    } while (i < panelCount);

    /* Pick the nearest candidate. */
    s32 bestDx = NO_CANDIDATE_DISTANCE;
    s32 bestDy = NO_CANDIDATE_DISTANCE;
    for (s32 n = 0; n < (s32)candidateCount; n++) {
        u32 entry = candidates[n];
        s32 x = PANEL_ENTRY_X(entry);
        s32 y = PANEL_ENTRY_Y(entry);

        s32 dx = x - obj->PanelX;
        if (dx < 0) {
            dx = -dx;
        }
        s32 dy = y - obj->PanelY;
        if (dy < 0) {
            dy = -dy;
        }

        /* The tie-break compares the panel's Y (not dy) with the best dy, as
         * the original does. */
        bool closer = dx < bestDx || (dx == bestDx && (y < bestDy || (y == bestDy && y < (s32)best.y)));
        if (closer) {
            best.x = x;
            best.y = y;
            bestDx = dx;
            bestDy = dy;
        }
    }
    return best;
}

/* object_findNearestFrontPanelTarget(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next object_findNearestFrontPanelTarget(void) {
    /* register form: the panel lists live on the guest stack and their address is
     * passed to object_getPanelsExceptCurrentFiltered in r7, which the original
     * restores before returning */
    u32 savedR7 = R7;
    FrontTargetPanel target = find_nearest_front_panel_target(G(BattleObject, R5));
    R7 = savedR7;
    R0 = target.x;
    R1 = target.y;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnDimmingCollisionRegion_80C0D98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline void call_object_spawnDimmingCollisionRegion(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2,
                                                           u32 spawn_arg3, u32 spawn_arg4, BattleObject *spawn_arg5,
                                                           u32 spawn_arg6, u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
}

/* Collision region type for a dimming region. */
enum { COLLISION_REGION_TYPE_DIMMING = 3 };
/* Region parameters passed unchanged to the spawn routine (meaning not yet known). */
static const u32 DIMMING_REGION_PARAM_HIGH = 0x140000;
static const u32 DIMMING_REGION_PARAM_FLAGS = 0x4050001;

/* Spawns the dimming collision region for a battle object. The region
 * parameters are fixed; the object's damage-counter disabler is read
 * from the object and passed along. The object's address is passed on
 * as the callee leaves it. */
void spawn_dimming_collision_region(u32 regionParamA, u32 regionParamB, BattleObject *battleObjectAddr,
                                    BattleObject *battleObject) {
    u32 counterDisabler = battleObject->DamageAndStaminaDamageCounterDisabler;
    call_object_spawnDimmingCollisionRegion(regionParamA, regionParamB, 0, DIMMING_REGION_PARAM_HIGH,
                                            DIMMING_REGION_PARAM_FLAGS, battleObjectAddr, counterDisabler,
                                            COLLISION_REGION_TYPE_DIMMING);
}

/* battleObject_spawnDimmingCollisionRegion_80C0D98(r0, r1, r5 = battle object); r5 is left as the callee leaves it. */
Next battleObject_spawnDimmingCollisionRegion_80C0D98(void) {
    spawn_dimming_collision_region(R0, R1, G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_applyWobbleColorShader_80C0DB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_sub_80C0DB0(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

enum { WOBBLE_SHADER_SCALE = 1057 };

/* Scale the wobble timer to select the sprite's color shader. */
void set_wobble_color_shader(BattleObject *object) {
    u32 timer = object->WobbleOrEffectTimer;
    u32 shader_index = timer * WOBBLE_SHADER_SCALE;
    call_sprite_setColorShader_sub_80C0DB0(shader_index, (ObjectHeader *)object);
}

Next battleObject_applyWobbleColorShader_80C0DB0(void) {
    set_wobble_color_shader(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnJitteredEffect_80C0DC2 ── */
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    EFFECT_VARIANCE_MASK = 0x10, /* random spread applied to the effect's position */
    NEARBY_EFFECT_PARAMS = 0x26  /* parameters of the effect object spawned by the battle object */
};

/* Spawn an effect object at a randomly jittered point around a battle object.
 * Only X and Z go through the variance routine; Y is used as it is. */
void spawn_effect_near_object(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    /* The routine's two coordinates are the object's X and Z; Y is only carried through. */
    VarianceResult jittered = add_random_variance_to_two_coords(x, z, EFFECT_VARIANCE_MASK, y, 0, 0, 0);

    spawn_effect_object_0(jittered.x, y, jittered.y, NEARBY_EFFECT_PARAMS);
}

/* battleObject_spawnJitteredEffect_80C0DC2(r5 = battle object) */
Next battleObject_spawnJitteredEffect_80C0DC2(void) {
    u32 object = R5;
    spawn_effect_near_object(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sub_80C0DD8 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_FX_OBJECT_INDEX = 0x2C /* type-1 battle object spawned here */
};

/* Spawn an effect object at a panel and link it to `source`, copying its alliance
 * and facing. `panel_y` is also the spawn's x argument. The object keeps the address
 * of the caller's active flag, which is then set. Nothing is written when the spawn
 * fails. */
void spawn_and_link_object_sub_80C0DD8(u32 panel_x, u32 panel_y, u32 y, u32 z, u32 params, BattleObject *source,
                                       u32 damage, u8 *active_flag) {
    BattleObject *obj = spawn_type1(LINKED_FX_OBJECT_INDEX, panel_y, y, z, params).object;
    if (obj == NULL) {
        return;
    }

    obj->PanelX = panel_x;
    obj->DirectionAngle = panel_x;
    obj->PanelY = panel_y;
    obj->MoveSubState = panel_y;
    obj->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
    obj->DamageAndStaminaDamageCounterDisabler = damage;
    obj->RelatedObject1Ptr = source;
    obj->ExtraWord64 = (uintptr_t)active_flag;
    *active_flag = 1;
}

Next sub_80C0DD8(void) {
    u32 entry_r3 = R3;
    u32 source = R5;
    spawn_and_link_object_sub_80C0DD8(R0, R1, R2, entry_r3, R4, G(BattleObject, source), R6, G(u8, R7));
    /* the spawn changes R3 and R5; the original pops its saved values back */
    R3 = entry_r3;
    R5 = source;
    RETURN_TO_CALLER();
}

/* ── t1_0x2d_80C0E04 ── */
/* the handlers of off_80C0E18 (typed functions, called directly) */
void spawn_from_related(BattleObject *object);
void update_related_object_teardown(BattleObject *self);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* t1_0x2d_80C0E04 — battle object state dispatcher.
 *
 * r5 holds a battle object. The object's current-state byte selects a
 * handler from the table at off_80C0E18:
 *   state 0 -> battleObject_spawnOrUpdateFromRelated_80C0E24
 *   state 1 -> battleObject_timedTeardownState_80C0EE2
 *   state 2 -> object_freeMemory
 * The handler is entered with the state byte in r0 and the table entry
 * (the handler's own address) in r1, exactly as the original's
 * "ldr r1, [r1,r0]; mov lr, pc; bx r1" sequence leaves them. The caller's
 * r5-r12 stay live throughout, so whatever the handler leaves in
 * r5/r8-r12 is this function's result; those registers are never touched
 * by any C code here and simply pass through the guest register file.
 */

/* Selectors of off_80C0E18 (a byte offset; the ROM words, in order: 0x080c0e25, 0x080c0ee3, 0x08003459). */
static void update_t1_0x2d_80C0E04(BattleObject *object) {
    u32 state = object->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        spawn_from_related(object);
        break;
    case CUR_STATE_UPDATE:
        update_related_object_teardown(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x6cecb510) */
        break;
    }
}

Next t1_0x2d_80C0E04(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    update_t1_0x2d_80C0E04(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnOrUpdateFromRelated_80C0E24 ── */
u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
NaviPaletteLookup look_up_navi_palette(BattleObject *battle_obj, u32 last_operand);
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
void update_related_object_teardown(BattleObject *self);
u32 dispatch_mode_or_spawn_helper(u32 selector, u32 mode_value, u32 helper_arg, u32 spawn_z, BattleObject *object);

enum {
    NAVI_STAT_SPRITE_CLASS_OF_PARENT = 0x29, /* stats that choose a navi's sprite */
    NAVI_STAT_SPRITE_CODE_OF_PARENT = 0x2C,
    PARENT_SPRITE_LOAD_FLAGS = 0x80,
    RELATED_FIRST_ANIMATION = 3
};

/* Sprite of a navi, chosen by two of its stats: returns its index and sets its category. */
u32 navi_sprite(BattleObject *navi, u32 *category) {
    u32 code = read_alliance_navi_stat(navi, NAVI_STAT_SPRITE_CODE_OF_PARENT).value;
    u32 class = read_alliance_navi_stat(navi, NAVI_STAT_SPRITE_CLASS_OF_PARENT).value;
    return chip_class_lookup(class, code, category);
}

/* Give an object a sprite with a shadow, show it and put it where its parent is. */
void show_sprite_at_parent(BattleObject *object, u32 sprite_category, u32 sprite_index) {
    ObjectHeader *header = (ObjectHeader *)object;
    load_object_sprite_sprite_load(PARENT_SPRITE_LOAD_FLAGS, sprite_category, sprite_index, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    object->Flags |= OBJECT_FLAG_VISIBLE;
    const BattleObject *parent = object->RelatedObject1Ptr;
    object->XCoord = parent->XCoord;
    object->YCoord = parent->YCoord;
    object->ZCoord = parent->ZCoord;
}

/* Set up a new object that mirrors its parent (RelatedObject1), then go to the update state and run the first update.
 * Only a navi parent gets a sprite. */
void spawn_from_related(BattleObject *object) {
    BattleObject *parent = object->RelatedObject1Ptr;
    u32 actor_type = unpack_ver_actor_type_and_ai_index(parent->NameID).actor_type;
    object->ExtraWord60 = actor_type;
    if (actor_type == ACTOR_TYPE_PLAYER) {
        u32 sprite_category;
        u32 sprite_index = navi_sprite(parent, &sprite_category);
        show_sprite_at_parent(object, sprite_category, sprite_index);
        u32 sprite_address =
            set_sprite_palette(look_up_navi_palette(parent, 0).choice.palette, (ObjectHeader *)object) +
            (uintptr_t)object;

        u32 code = read_alliance_navi_stat(parent, NAVI_STAT_SPRITE_CODE_OF_PARENT).value;
        u32 class = read_alliance_navi_stat(parent, NAVI_STAT_SPRITE_CLASS_OF_PARENT).value;
        /* the original leaves the sprite's address where the helper's height goes */
        dispatch_mode_or_spawn_helper(class, code, 1, sprite_address, object);
        BattleObject *companion = object->RelatedObject2Ptr;
        if (read_alliance_navi_stat(parent, NAVI_STAT_SPRITE_CODE_OF_PARENT).value != 0 && companion != NULL) {
            companion->Param3 = 1;
            companion->Flags |= OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        }
        set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
        object->CurAnim = RELATED_FIRST_ANIMATION + object->Param4;
        object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    }
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_related_object_teardown(object);
}

/* battleObject_spawnOrUpdateFromRelated_80C0E24(r5 = battle object) */
Next battleObject_spawnOrUpdateFromRelated_80C0E24(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_from_related(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_timedTeardownState_80C0EE2 ── */
CleanupResult cleanup_battle_object(BattleObject *object_addr, u32 skipMask, BattleObject *callerR5);
call_dispatch_801DACC_result_sub_80E146C detach_battle_object(BattleObject *battleObject);
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
void teardown_run(u32 kind, u32 slot, u32 entry_r5);
KillResult kill_object_with_dependents(BattleObject *obj);
void flag_self_and_related_for_removal(BattleObject *object);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* ExtraVars value that selects the "clean up / kill with dependents" handling
 * of the related object */
#define RELATED_KIND_WITH_DEPENDENTS 2

/* Frames to wait before the related object is torn down */
#define TEARDOWN_DELAY_FRAMES 4

/* Object header flag dropped from this object when the wait is over */

/* Battle object update: wait a few frames, tear down the related object,
 * then switch this object to its destroy state. */
void update_related_object_teardown(BattleObject *self) {
    if (self->PhaseInitialized == 0) {
        /* First frame: with Param4 set, the related object is removed right away */
        if (self->Param4 != 0) {
            BattleObject *related = self->RelatedObject1Ptr;
            if (self->ExtraWord60 == RELATED_KIND_WITH_DEPENDENTS) {
                cleanup_battle_object(related, 0, self);
            } else {
                detach_battle_object(related);
            }
        }
        self->Timer = TEARDOWN_DELAY_FRAMES;
        self->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 timer = self->Timer - 1;
    self->Timer = timer;

    if (timer <= 0) {
        self->Flags &= ~OBJECT_FLAG_VISIBLE; /* Object header flag dropped from this object when the wait is over */

        /* Run the name-specific teardown for the related object */
        BattleObject *related = self->RelatedObject1Ptr;
        VerActorTyAndAIIdx name = unpack_ver_actor_type_and_ai_index(related->NameID);
        teardown_run(name.actor_type, name.ai_index, (uintptr_t)self);

        /* Without Param4, the related object has not been removed yet */
        if (self->Param4 == 0) {
            if (self->ExtraWord60 == RELATED_KIND_WITH_DEPENDENTS) {
                kill_object_with_dependents(related);
            } else {
                flag_self_and_related_for_removal(related);
            }
        }

        self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)self, (ObjectHeader *)self, self);
}

/* battleObject_timedTeardownState_80C0EE2(r5 = battle object) */
Next battleObject_timedTeardownState_80C0EE2(void) {
    u32 saved = R4;
    u32 object = R5;
    update_related_object_teardown(G(BattleObject, R5));
    R4 = saved;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObjType2d ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_INDEX_LINKED_OBJECT = 0x2D, /* type-1 object index of the linked object */
};

/* Spawns a type-0x2D battle object. If the spawn succeeded, links the new object to its parent and
 * copies the parent's alliance/direction flags. */
LinkedSpawnResult_battle_spawnLinkedObjType2d spawn_linked_obj_type2d(BattleObject *parent, u32 param, u32 y, u32 z,
                                                                      u32 params, u32 callerObject) {
    SpawnedBattleObject spawned = spawn_type1(SPAWN_INDEX_LINKED_OBJECT, param, y, z, params);

    if (spawned.object == NULL) {
        return (LinkedSpawnResult_battle_spawnLinkedObjType2d){param, callerObject}; /* spawn failed: nothing to link */
    }

    BattleObject *obj = spawned.object;

    obj->RelatedObject1Ptr = parent;
    obj->Param4 = param;
    u16 allianceAndFlip = parent->AllianceAndDirectionFlip;
    obj->AllianceAndDirectionFlip = allianceAndFlip;
    return (LinkedSpawnResult_battle_spawnLinkedObjType2d){allianceAndFlip, callerObject};
}

Next battle_spawnLinkedObjType2d(void) {
    LinkedSpawnResult_battle_spawnLinkedObjType2d out =
        spawn_linked_obj_type2d(G(BattleObject, R0), R1, R2, R3, R4, R5);
    R5 = out.r5;
    RETURN_TO_CALLER();
}
