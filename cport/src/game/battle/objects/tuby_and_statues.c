/*
 * battle/objects/tuby_and_statues.c
 * Objects of the enemy Tuby, a thrown object with HP, a linked hit, and the Guardian statue.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x79_80D4440 ── */
void initActorStateT4(BattleObject *obj);
void handle_destroy_by_invincibility(BattleObject *object);
u32 destroy_battle_object_sub_80D4464(BattleObject *object);
void update_paused_object_sprite(BattleObject *obj);

/* Per-frame update of battle object type 3, index 0x79: run the handler for its state, then advance its
 * sprite. */
static void run_object_state_t3_0x79(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        initActorStateT4(object);
        break;
    case CUR_STATE_UPDATE:
        handle_destroy_by_invincibility(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_battle_object_sub_80D4464(object);
        break;
    default: /* past the handler table */
        break;
    }
    update_paused_object_sprite(object);
}

/* t3_0x79_80D4440(r5 = battle object) */
Next t3_0x79_80D4440(void) {
    u32 saved_r4 = R4;
    run_object_state_t3_0x79(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_destroyObjectClearExtraVars_80D4464 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void destroy_battle_object_object_genericDestroy(BattleObject *battleObject);
/* generated wrapper: object_genericDestroy calls its typed function destroy_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_sub_80D4464(BattleObject *battleObject) {
    destroy_battle_object_object_genericDestroy(battleObject);
}

/* Tear down a battle object: zero the first word of its extra-variable list,
 * then hand the object to the generic destroyer.
 * Returns the object's address unchanged. */
u32 destroy_battle_object_sub_80D4464(BattleObject *object) {
    u32 *extraVars = object->ExtraWords60;
    *extraVars = 0;
    call_object_genericDestroy_sub_80D4464(object);
    return (uintptr_t)object;
}

/* battle_destroyObjectClearExtraVars_80D4464(r5 = object, lr = return address) -> r5 (unchanged) */
Next battle_destroyObjectClearExtraVars_80D4464(void) {
    R5 = destroy_battle_object_sub_80D4464(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initActorStateT4_80D4472 ── */
SpriteCollisionInit init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(u32 packed_anim,
                                                                                          u32 packed_collision,
                                                                                          BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 present_collision_data(BattleObject *battle_object);

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initActorStateT4_80D4472(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

UnscalableResult release_battle_object_memory(BattleObject *obj);

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_battleObject_initActorStateT4_80D4472(
    u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_initActorStateT4_80D4472(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_battleObject_initActorStateT4_80D4472(u32 panel_x, u32 panel_y,
                                                                                  ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

enum {
    ACTOR_PACKED_ANIM = 0x41F,           /* sprite/animation selection of this actor */
    ACTOR_PACKED_COLLISION = 0xC0D0300,  /* collision setup of this actor */
    ACTOR_HIT_EFFECT = 0xA,              /* hit effect shown when the actor is hit */
    SPAWN_FAIL_EFFECT_HEIGHT = 0x100000, /* raises the effect above the actor's position */
    SPAWN_FAIL_EFFECT_PARAMS = 0x14
};

/* Type-4 actor initialization: create sprite/collision, configure HP, palette,
 * collision data, panel reservation, and transition to the update state.
 * On failure an effect is spawned and the object is freed. */
void initActorStateT4(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_battleObject_initActorStateT4_80D4472(obj);

    /* Creation failed: spawn an effect where the actor was, then free the object. */
    SpriteCollisionInit init = init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(
        ACTOR_PACKED_ANIM, ACTOR_PACKED_COLLISION, obj);
    if (init.created == 0) {
        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord + SPAWN_FAIL_EFFECT_HEIGHT,
                              SPAWN_FAIL_EFFECT_PARAMS);
        release_battle_object_memory(obj);
        return;
    }

    /* Successful creation: configure hit effect, HP, animation, palette. */
    call_object_setCollisionHitEffect_battleObject_initActorStateT4_80D4472(ACTOR_HIT_EFFECT, obj);

    obj->HP = 1;
    obj->MaxHP = 1;

    u32 param1 = obj->Param1;
    u32 palette;
    if (param1 == BATTLE_OBJECT_PARAM1_MOVE) {
        obj->CurAnim = CUR_ANIM_DESPAWN;
        palette = 0;
    } else {
        palette = param1;
    }

    call_sprite_setPalette_battleObject_initActorStateT4_80D4472(palette, (ObjectHeader *)obj);

    present_collision_data(obj);

    /* The word that ExtraVars[0] points to receives the object. */
    *obj->ExtraWords60 = (uintptr_t)obj;

    /* Reserve the panel this actor occupies. */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    call_object_reservePanel_battleObject_initActorStateT4_80D4472(panelX, panelY, (ObjectHeader *)obj);

    /* Transition to the update state with a 30-frame timer. */
    obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    obj->CurState = CUR_STATE_UPDATE;
}

/* battleObject_initActorStateT4_80D4472(r5=obj, r6=panelX, r7=panelY, r8, r10) */
Next battleObject_initActorStateT4_80D4472(void) {
    /* r4 comes back as it was: the original pushes and pops it */
    u32 saved_r4 = R4;
    initActorStateT4(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_handleDestroyByInvincibility_80D44D2 ── */
highlight_result update_movement_highlight(BattleObject *obj);
void dispatch_cur_phase_by_table(BattleObject *objectPtr);
u32 destroy_battle_object_sub_80D45EC(BattleObject *obj);
u32 process_thunderbolt_object(BattleObject *object, u32 flag_mask);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);

enum {
    NAVI_OBJECT_DAMAGE_KIND = 2,            /* kind for the damage routine */
    NAVI_OBJECT_STOPPING_HITS = 0x0F800000, /* collision flags that end the object */
    NAVI_OBJECT_BREAK_EFFECT = 0xE,         /* effect parameter when its HP run out */
};

/* CurAction values (byte offsets into the handler table) */
enum { NAVI_OBJECT_MOVE = 0, NAVI_OBJECT_RUN_PHASES = 4, NAVI_OBJECT_LOSE_HP = 8, NAVI_OBJECT_THUNDERBOLT = 0xC };

/* Runs the handler of the current action and returns what it leaves as collision flags. */
static u32 run_navi_object_action(BattleObject *object) {
    switch (object->CurAction) {
    case NAVI_OBJECT_MOVE:
        return update_movement_highlight(object).highlighted;
    case NAVI_OBJECT_RUN_PHASES:
        dispatch_cur_phase_by_table(object);
        return 0;
    case NAVI_OBJECT_LOSE_HP:
        return destroy_battle_object_sub_80D45EC(object);
    case NAVI_OBJECT_THUNDERBOLT:
        return process_thunderbolt_object(object, 0);
    default: /* past the handler table */
        return 0;
    }
}

/* Per-frame update: take the object's collision off the panels, apply the hits it took and run its current
 * action, which stands still during time stop. The end of the battle, a stopping hit and the loss of its
 * last HP (with an effect) switch it to the action that lets it lose its HP. */
void handle_destroy_by_invincibility(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    bool ends = check_battle_over().result != 0;
    if (!ends) {
        if (basic_handle_battle_object_damage(NAVI_OBJECT_DAMAGE_KIND, 0, object).result == -1) {
            spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord, NAVI_OBJECT_BREAK_EFFECT);
            ends = true;
        } else {
            ends = (object->CollisionDataPtr->FlagsFromCollision & NAVI_OBJECT_STOPPING_HITS) != 0;
        }
    }
    if (ends) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurAction = NAVI_OBJECT_LOSE_HP;
        object->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    if (battle_time_stop_flag() == 0) {
        run_navi_object_action(object);
    }
    present_collision_data(object);
}

/* battleObject_handleDestroyByInvincibility_80D44D2(r5 = battle object) */
Next battleObject_handleDestroyByInvincibility_80D44D2(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    handle_destroy_by_invincibility(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateMovementHighlight_80D4544 ── */
/* Movement-highlight timer bits and results. */
enum {
    /* While this timer bit is set, the panel is not highlighted this frame
     * (the highlight blinks as the timer counts down). */
    TIMER_HIGHLIGHT_OFF_BIT = 4,
    /* Result for the caller when the highlight call was skipped. */
    HIGHLIGHT_SKIPPED_RESULT = 4,
    /* Object flag: ready to move. Also the result once the timer expires. */
    OBJECT_FLAG_READY_TO_MOVE = 2,
};

highlight_result highlight_panel(u32 panel, u32 arg1);

/* Count down a battle object's movement-highlight timer.
 *
 * On frames where the timer's "off" bit is clear, highlight the panel the
 * object stands on. The highlight call leaves its own value behind, which the
 * caller reads as this function's result. Once the timer counts down to zero
 * or below, set the "ready to move" flag, switch the current action to wait
 * and clear the phase state; on that path the result is the flag value.
 *
 * The second value of the returned record is what the caller reads:
 * HIGHLIGHT_SKIPPED_RESULT when the highlight call was skipped, otherwise what
 * the highlight call left, or OBJECT_FLAG_READY_TO_MOVE if the timer
 * expired. */
highlight_result update_movement_highlight(BattleObject *obj) {
    highlight_result result = {HIGHLIGHT_SKIPPED_RESULT, 0};
    s32 remaining;

    if (!(obj->Timer & TIMER_HIGHLIGHT_OFF_BIT)) {
        result = highlight_panel(obj->PanelX, obj->PanelY);
    }

    /* The timer is read again after the highlight call. */
    remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return result;
    }

    /* Timer expired: mark the object ready to move. */
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
    return (highlight_result){OBJECT_FLAG_READY_TO_MOVE, 0};
}

/* battleObject_updateMovementHighlight_80D4544(r5 = battle object) -> r1 */
Next battleObject_updateMovementHighlight_80D4544(void) {
    R1 = update_movement_highlight(G(BattleObject, R5)).highlighted;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseByJumpTable_80D4570 ── */
void phase_tick_to_next(BattleObject *self);
u32 white_flash_tick(ObjectHeader *obj_addr, BattleObject *obj);

/* CurPhase values (byte offsets into the handler table) */
enum { FLASH_PHASE_WAIT = 0, FLASH_PHASE_BLINK = 4 };

/* Runs the current phase: wait, then blink white. */
void dispatch_cur_phase_by_table(BattleObject *object) {
    switch (object->CurPhase) {
    case FLASH_PHASE_WAIT:
        phase_tick_to_next(object);
        break;
    case FLASH_PHASE_BLINK:
        white_flash_tick((ObjectHeader *)object, object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_dispatchCurPhaseByJumpTable_80D4570(r5 = battle object) */
Next battleObject_dispatchCurPhaseByJumpTable_80D4570(void) {
    dispatch_cur_phase_by_table(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_phaseTickToNext_80D458C ── */
/* Advance one object's phase timer by a tick.
 *
 * The first time this runs for an object (PhaseInitialized clear) the timer is
 * seeded from the object's Param2. Every call then decrements the timer; while
 * it stays positive nothing else happens. When it hits zero (or below), the
 * timer restarts at 8 and the object moves to phase 4, which also clears the
 * initialized byte again so the next cycle re-seeds from Param2. */
void phase_tick_to_next(BattleObject *self) {
    if (self->PhaseInitialized == 0) {
        self->PhaseInitialized = 1;
        self->Timer = self->Param2;
    }

    s32 timer = self->Timer - 1;
    self->Timer = timer;
    if (timer > 0) {
        return;
    }

    self->Timer = BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP;
    self->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

/* The adapter passes the object at R5; no register outputs (flags are clobbered). */
Next battleObject_phaseTickToNext_80D458C(void) {
    phase_tick_to_next(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tickWhiteFlashBlink_80D45AE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);
/* generated wrapper: sprite_forceWhitePalette calls its typed function force_white_palette_sprite_forceWhitePalette directly (C values, no guest registers) */
static inline u32 call_sprite_forceWhitePalette(ObjectHeader *object) {
    return force_white_palette_sprite_forceWhitePalette(object).palette;
}

/* Blink timing for the white-flash effect. */
enum {
    WHITE_FLASH_BLINK_COUNT = 2,          /* blinks before the final one */
    WHITE_FLASH_REPEAT_DELAY_FRAMES = 60, /* frames until the next blink after the final one is queued */
    WHITE_FLASH_IDLE_RESULT = 2,          /* returned when the palette call did not run */
};

/* Advance one frame of the white-flash effect on a battle object.
 *
 * While the object's timer has bit 1 set, the sprite is forced to the white
 * palette.  The 16-bit timer counts down every frame; when it reaches zero the
 * flash counter (Param3) is bumped:
 *   - counter < WHITE_FLASH_BLINK_COUNT: blink again (next animation frame, phase cleared),
 *   - counter == WHITE_FLASH_BLINK_COUNT: last blink done, Param2 gains the repeat delay
 *     and the next animation frame is queued,
 *   - counter > WHITE_FLASH_BLINK_COUNT: the effect is finished, move on to CUR_ACTION_WAIT_TIMER.
 *
 * Returns the palette call's result when that call ran, otherwise WHITE_FLASH_IDLE_RESULT.
 */
u32 white_flash_tick(ObjectHeader *obj_addr, BattleObject *obj) {
    u32 tick_result = WHITE_FLASH_IDLE_RESULT;

    if (obj->Timer & BATTLE_OBJECT_TIMER_BRIEF_WAIT) {
        tick_result = call_sprite_forceWhitePalette(obj_addr);
    }

    /* Countdown; the timer is reloaded after the palette call. */
    u32 timer = (u32)obj->Timer - 1;
    obj->Timer = timer;
    if ((s32)timer > 0) {
        return tick_result;
    }

    /* Timer expired: advance the flash counter. */
    u32 flashCount = (u32)obj->Param3 + 1;
    obj->Param3 = flashCount;

    if (flashCount > WHITE_FLASH_BLINK_COUNT) {
        /* All flashes done: hand control back to the action state machine. */
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
        return tick_result;
    }

    if (flashCount == WHITE_FLASH_BLINK_COUNT) {
        /* Final blink: schedule the next one after the repeat delay. */
        obj->Param2 += WHITE_FLASH_REPEAT_DELAY_FRAMES;
    }

    /* Blink again: next animation frame, phase reset. */
    obj->CurAnim++;
    obj->CurPhaseAndPhaseInitialized = 0;
    return tick_result;
}

/* battle_tickWhiteFlashBlink_80D45AE(r5 = battle object) -> r1 */
Next battle_tickWhiteFlashBlink_80D45AE(void) {
    R1 = white_flash_tick(G(ObjectHeader, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_killObjectByHpDrain_80D45EC ── */
void setup_alliance(BattleObject *obj);
u32 battle_decrementHp_typed(BattleObject *object);

/* Destroy a battle object by HP drain: if its Param1 is 4, first run the
 * three-pass setup of battle_initObject3Passes_80D4674. Then take one HP from
 * the related object and put this object into the destroy state.
 * Returns what battle_decrementHp returns. */
u32 destroy_battle_object_sub_80D45EC(BattleObject *obj) {
    if (obj->Param1 == BATTLE_OBJECT_PARAM1_MOVE) {
        setup_alliance(obj);
    }

    u32 decrement_result = battle_decrementHp_typed(obj->RelatedObject1Ptr);

    obj->CurState = CUR_STATE_DESTROY;
    return decrement_result;
}

/* battle_killObjectByHpDrain_80D45EC(r5 = object) -> r1 (from battle_decrementHp) */
Next battle_killObjectByHpDrain_80D45EC(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R1 = destroy_battle_object_sub_80D45EC(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_runThunderboltPhase_80D4604 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
thunderbolt_spawn_result spawn_thunderbolt_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg3, u32 spawn_arg4,
                                                  BattleObject *source, BattleObject *source_address, u32 damage);

enum {
    PARAM1_NO_STRIKE = 4,     /* variant that is destroyed without striking */
    STRIKE_DELAY_FRAMES = 10, /* countdown before the bolt is spawned */
    THUNDERBOLT_ELEMENT = 3
};

/* Thunderbolt phase handler.
 * First tick: starts the wait animation and the countdown, or destroys the
 * object at once if it is the non-striking variant. Each tick decrements the
 * timer; on expiry the object clears its collision region, finds the closest
 * enemy, spawns a lightning bolt on that enemy's panel and destroys itself.
 * Returns the flag mask from the bolt spawn, or the value passed in if no bolt
 * was spawned on this tick.
 */
u32 process_thunderbolt_object(BattleObject *object, u32 flag_mask) {
    /* First-run initialization */
    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = 1;

        if (object->Param1 == PARAM1_NO_STRIKE) {
            object->CurState = CUR_STATE_DESTROY;
            return flag_mask;
        }

        object->CurAnim = CUR_ANIM_ANIM_WAIT;
        object->Timer = STRIKE_DELAY_FRAMES;
    }

    /* Count down; while time remains, wait for the next tick */
    s32 remaining = object->Timer - 1;
    object->Timer = remaining;

    if (remaining > 0) {
        return flag_mask;
    }

    /* Timer expired: fire the thunderbolt */
    clear_collision_region_object_clearCollisionRegion(object);

    /* Flip the alliance to search the opposing side */
    ClosestEnemy closest = find_closest_enemy(object->Alliance ^ 1, object);
    BattleObject *enemy = closest.object;

    u32 enemy_panel_y = enemy->PanelY;
    u32 enemy_panel_x = enemy->PanelX;

    /* Damage word (with the counter disabler) carried by this object */
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    thunderbolt_spawn_result bolt =
        spawn_thunderbolt_object(enemy_panel_x, enemy_panel_y, THUNDERBOLT_ELEMENT, 0, 0, object, object, damage);

    /* This object has struck: mark it for removal */
    object->CurState = CUR_STATE_DESTROY;

    return bolt.flag_mask;
}

Next battleObject_runThunderboltPhase_80D4604(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R1 = process_thunderbolt_object(G(BattleObject, R5), R1);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_spawnObj79FromSource ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SOURCE_LINKED_OBJECT_INDEX = 0x79 /* type-3 battle object that is linked to its spawner */
};

/* Spawn a type-0x79 battle object, give it its panel, element and damage data,
 * and link it to the source object, whose alliance and facing it inherits.
 * The spawn position is made of the panel row, the element and `spawnZ`.
 * Does nothing more if no object slot was free. */
void spawnObj79FromSource(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, u32 damage, u32 extraWord,
                          BattleObject *sourceObj) {
    SpawnedBattleObject spawn = spawn_type3(SOURCE_LINKED_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawn.object == NULL) {
        return;
    }

    BattleObject *newObj = spawn.object;

    newObj->PanelX = panelX;
    newObj->PanelY = panelY;
    newObj->Element = element;
    newObj->DamageAndStaminaDamageCounterDisabler = damage;
    newObj->ExtraWord60 = extraWord;
    newObj->RelatedObject1Ptr = sourceObj;
    newObj->AllianceAndDirectionFlip = sourceObj->AllianceAndDirectionFlip;
    newObj->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

Next object_spawnObj79FromSource(void) {
    u32 element = R2;
    u32 source = R5;
    spawnObj79FromSource(R0, R1, element, R3, R4, R6, R7, G(BattleObject, source));
    R5 = source;
    RETURN_TO_CALLER();
}

/* ── battle_initObject3Passes_80D4674 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void spawn_object_7B_and_initialize(u32 caller_arg0, u32 caller_arg1, u32 caller_arg2, u32 caller_arg3, u32 caller_arg4,
                                    BattleObject *caller_arg5, u32 caller_arg6);
/* generated wrapper: battle_spawnObject7BAndInit_80D4B44 calls its typed function spawn_object_7B_and_initialize directly (C values, no guest registers) */
static inline void call_sub_80D4B44(u32 caller_arg0, u32 caller_arg1, u32 caller_arg2, u32 caller_arg3, u32 caller_arg4,
                                    BattleObject *caller_arg5, u32 caller_arg6) {
    spawn_object_7B_and_initialize(caller_arg0, caller_arg1, caller_arg2, caller_arg3, caller_arg4, caller_arg5,
                                   caller_arg6);
}

/* battle_initObject3Passes_80D4674: initialise a battle object in three spawn passes.
 *
 * Clears the object's Alliance, spawns a type 0x7B object three times (pass
 * numbers 3, 2, 1), each with its own halfword parameter from byte_80D46A4,
 * then sets Alliance to 1. */

#define SPAWN_PASS_PARAMS byte_80D46A4 /* halfword parameters, indexed by the pass number */

enum {
    SPAWN_PASS_COUNT = 3,
    SPAWN_Z_battle_initObject3Passes_80D4674 = 0x00100000, /* height of each spawn: 16.0 in 16.16 fixed point */
    SPAWN_EXTRA_PARAM = 0xA                                /* last argument, the same for every pass */
};

/* Run the three spawn passes for one battle object. */
void setup_alliance(BattleObject *obj) {
    obj->Alliance = 0;

    for (u32 pass = SPAWN_PASS_COUNT; pass != 0; pass--) {
        u32 param = SPAWN_PASS_PARAMS[pass];
        call_sub_80D4B44(0, pass, 0, SPAWN_Z_battle_initObject3Passes_80D4674, param, obj, SPAWN_EXTRA_PARAM);
    }

    obj->Alliance = 1;
}

/* battle_initObject3Passes_80D4674: r5 (object); r4 and r6 preserved */
Next battle_initObject3Passes_80D4674(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    setup_alliance(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── t3_0x7a_80D46B8 ── */
/* t3_0x7a_80D46B8: 080D46B8-080D46D8 THUMB, bn6f asm31.s:66906
 *
 * Battle object state dispatcher. Reads the object's current state and runs the
 * matching handler: spawn a 50 HP enemy, tick it, or destroy it.
 */

void spawn_enemy_50hp(BattleObject *obj);
void battle_object_tick_a(BattleObject *object);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Run the handler for the object's state. Destroying the object yields a new
 * object address; the other states return the one passed in. */
static u32 dispatch_object_state_t3_0x7a_80D46B8(BattleObject *battle_object, u32 object_address) {
    switch (battle_object->CurState) {
    case CUR_STATE_INITIALIZE:
        spawn_enemy_50hp(battle_object);
        break;
    case CUR_STATE_UPDATE:
        battle_object_tick_a(battle_object);
        break;
    case CUR_STATE_DESTROY:
        return release_battle_object_object_genericDestroy(battle_object);
    default:
        /* past the handler table: not a state this object takes */
        break;
    }
    return object_address;
}

/* t3_0x7a_80D46B8(r5 = battle object) -> r5 = object address left by the handler */
Next t3_0x7a_80D46B8(void) {
    R5 = dispatch_object_state_t3_0x7a_80D46B8(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEnemy50hp ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
void battle_object_tick_a(BattleObject *object);

enum {
    ENEMY_SPRITE_LOAD_FLAGS_battle_spawnEnemy50hp = 0x80,
    ENEMY_SPRITE_CATEGORY_battle_spawnEnemy50hp = 0xC,
    ENEMY_SPRITE_INDEX_battle_spawnEnemy50hp = 0x34,
    ENEMY_NAME_ID = 0xE2,
    ENEMY_HP = 50,
    ENEMY_SPAWN_TIMER_FRAMES = 0x1E0,
    ENEMY_SELF_COLLISION_TYPE_battle_spawnEnemy50hp = 0xC,
    ENEMY_TARGET_COLLISION_TYPE_battle_spawnEnemy50hp = 0xD,
    ENEMY_HIT_MODIFIER_battle_spawnEnemy50hp = 1
};

/* Spawn a 50 HP enemy on the battle object. Sprite and collision setup happen
 * in order; if collision data can't be created, the object is released again
 * and the spawn is abandoned. */
void spawn_enemy_50hp(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Load the enemy sprite, give it a shadow, and start animation 1. */
    load_object_sprite_sprite_load(ENEMY_SPRITE_LOAD_FLAGS_battle_spawnEnemy50hp,
                                   ENEMY_SPRITE_CATEGORY_battle_spawnEnemy50hp,
                                   ENEMY_SPRITE_INDEX_battle_spawnEnemy50hp, header);
    set_sprite_shadow_flags(header);
    obj->CurAnimAndCurAnimCopy = 1;
    set_sprite_animation_sprite_setAnimation(header, 1);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    /* Keep the sprite facing the same way as the object. */
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);
    update_object_panels(obj);

    obj->NameID = ENEMY_NAME_ID;
    obj->HP = ENEMY_HP;
    obj->MaxHP = ENEMY_HP;
    obj->Element = 0;
    obj->Timer = ENEMY_SPAWN_TIMER_FRAMES;

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    u32 frozenSelfFlags = ENEMY_TARGET_COLLISION_TYPE_battle_spawnEnemy50hp;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, ENEMY_SELF_COLLISION_TYPE_battle_spawnEnemy50hp,
                                                ENEMY_TARGET_COLLISION_TYPE_battle_spawnEnemy50hp,
                                                ENEMY_HIT_MODIFIER_battle_spawnEnemy50hp, &frozenSelfFlags);
    clear_collision_region_object_clearCollisionRegion(obj);
    set_collision_hit_effect(obj, 0);
    present_collision_data(obj);

    obj->CurState = CUR_STATE_UPDATE;
    battle_object_tick_a(obj);
}

/* battle_spawnEnemy50hp (0x080D46D8): thin adapter; the typed function does the work. */
Next battle_spawnEnemy50hp(void) {
    spawn_enemy_50hp(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectTickA ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void finish_hit_reaction(u32 *hit_sound_param, BattleObject *object);
void spawn_collision_effect(BattleObject *object);
void count_down_object_timer(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
u32 tick_battle_object_sprite_anim(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);

/* Per-frame update of a 50 HP enemy object: show it, run its hit reaction, collision effect and timer. Any damage takes
 * all its HP and its collision region, and is kept in ExtraWord64 (ExtraWord60 says that there was some). Then run the
 * handler of its current action, its sprite animation and its collision data. */
void battle_object_tick_a(BattleObject *object) {
    object->Flags |= OBJECT_FLAG_VISIBLE;
    clear_final_palette((ObjectHeader *)object);
    u32 hit_sound_param = 0;
    finish_hit_reaction(&hit_sound_param, object);
    spawn_collision_effect(object);
    count_down_object_timer(object);

    u32 damage = object->CollisionDataPtr->FinalDamage;
    if (damage != 0) {
        object->HP = 0;
        object->ExtraWord60 = true;
        object->ExtraWord64 = damage;
        clear_collision_region_object_clearCollisionRegion(object);
    }

    dispatch_battle_action(A_off_80D479C, hit_sound_param, 0, 0, object, 0, 0, 0);
    tick_battle_object_sprite_anim(object);
    present_collision_data(object);
}

/* battle_objectTickA(r5 = battle object) */
Next battle_objectTickA(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_object_tick_a(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── objectThrownFlyPhase ── */
u32 battle_time_stop_flag(void);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 check_current_panel_solid(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ObjectPanelUpdate update_object_panels(BattleObject *obj);

/* objectThrownFlyPhase: 080D47C0-080D4870 (bn6f asm31.s:67031).
 * Per frame: a thrown object flies by its velocities until its timer runs out,
 * then lands on the panel if it is solid, or ends the throw if it is not. */

enum {
    FLIGHT_FRAMES = 0x3C,      /* duration of the arc */
    COLLISION_FRAMES_LEFT = 5, /* collision is switched on below this many frames */
    LANDING_PANEL_TYPE = 4,    /* type given to the panel landed on */
    LANDING_SOUND_objectThrownFlyPhase = 0x90
};

#define THROW_GRAVITY_objectThrownFlyPhase 0xFFFFE000u /* added to the Z velocity each frame (negative) */

/* First frame of the throw: aim at the target panel and set the launch velocities. */
static void start_throw_objectThrownFlyPhase(BattleObject *object) {
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(object->Param3, object->Param4);
    /* The throw starts at the object's X/Y/Z position. */
    ThrowSpeeds speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&object->XCoord, target.x, target.y, 0,
                                          FLIGHT_FRAMES, THROW_GRAVITY_objectThrownFlyPhase);

    object->XVelocity = speeds.x;
    object->YVelocity = speeds.y;
    object->ZVelocity = speeds.z;
    object->Timer2 = FLIGHT_FRAMES;
    object->ExtraWord6c = 1;
    object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED; /* PhaseInitialized value once the throw is launched */
}

/* One frame of flight: move by the velocities, then apply gravity to the Z velocity. */
static void fly_step(BattleObject *object) {
    object->XCoord += object->XVelocity;
    object->YCoord += object->YVelocity;
    object->ZCoord += object->ZVelocity;
    object->ZVelocity += THROW_GRAVITY_objectThrownFlyPhase;
}

static void object_thrown_fly_phase(BattleObject *object) {
    if (battle_time_stop_flag() != 0) {
        return; /* time stop: leave the object alone */
    }

    if (object->PhaseInitialized == 0) {
        start_throw_objectThrownFlyPhase(object);
    }

    if (object->Timer2 < COLLISION_FRAMES_LEFT) {
        set_collision_region_object_setCollisionRegion(object, 1);
    }

    /* Count the flight timer down; the flight continues while it was above zero. */
    if (object->Timer2-- != 0) {
        /* Still in the air. */
        fly_step(object);
        update_object_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);
        return;
    }

    /* Timer expired: check the panel under the object. */
    if (check_current_panel_solid(object) == 0) {
        /* Not solid: the throw ends here. */
        object->CurAction = CUR_ACTION_ENTER;
        object->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    /* Solid panel: land on it, change its type and play the landing sound. */
    set_coordinates_from_panels(object);
    object->ZCoord = 0;
    update_collision_panels_object_updateCollisionPanels(object);

    set_panel_type_object_setPanelType(object->PanelX, object->PanelY, LANDING_PANEL_TYPE);
    /* The sound call's second argument is the panel type just used. */
    play_sound_effect(LANDING_SOUND_objectThrownFlyPhase, LANDING_PANEL_TYPE);

    object->ExtraWord6c = 0;
    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;
}

Next objectThrownFlyPhase(void) {
    /* The callees may change these; the original leaves them as they were. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    object_thrown_fly_phase(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_initCollisionData ── */
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);

enum {
    PHASE_UNINITIALISED = 0,
    PHASE_INITIALISED = 1,
    INITIAL_HIT_MODIFIER_BASE = 3,
    INITIAL_SELF_TABLE_ARG = 0xE,  /* picks this object's collision type flags */
    INITIAL_TARGET_TABLE_ARG = 0xF /* picks the collision type flags it can hit */
};

/* First-phase setup of a battle object's collision record; does nothing but report
 * the phase once the object has moved past its first phase.
 * The phase and the setup values are stored before the collision update runs,
 * because the update may replace them with what it leaves for the caller. When the
 * setup is skipped, only the phase is stored. */
static void init_collision_data(BattleObject *object, u32 *phase_out, u32 *self_table_arg_out, u32 *collision_value_out,
                                u32 *hit_modifier_out) {
    u32 phase = object->CurPhase;

    *phase_out = phase;
    if (phase != PHASE_UNINITIALISED) {
        return;
    }

    *phase_out = PHASE_INITIALISED;
    object->CurPhase = PHASE_INITIALISED;
    *self_table_arg_out = INITIAL_SELF_TABLE_ARG;
    *collision_value_out = INITIAL_TARGET_TABLE_ARG;
    *hit_modifier_out = INITIAL_HIT_MODIFIER_BASE;
    *collision_value_out =
        update_collision_data(object, INITIAL_HIT_MODIFIER_BASE, INITIAL_SELF_TABLE_ARG, INITIAL_TARGET_TABLE_ARG);
}

/* object_initCollisionData(battle object) -> phase value, collision values, flags */
Next object_initCollisionData(void) {
    /* The step's own flags are the same on both paths: those of a nonzero phase compared with 0. */
    init_collision_data(G(BattleObject, R5), &R0, &R1, &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchDestroyPhase_80D4888 ── */
/* the handlers of JumpTable80D489C (typed functions, called directly) */
u32 set_cur_phase_4(BattleObject *battle_object);
DestroyProcResult destroy_proc_state(BattleObject *obj);
BattleObjectTeardown teardown_battle_object_battle_destroyBattleObject(u32 object_addr, BattleObject *object,
                                                                       u32 untouched_detail, bool carry, bool overflow);
/* battleObject_dispatchDestroyPhase_80D4888: 080D4888-080D48A8 THUMB, bn6f asm31.s:67139
 *   inputs:  nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   clobbers: -
 *   preserved: -
 *
 * Runs the destroy-phase handler for the battle object's current phase.
 * The jump table is indexed by the raw phase byte (ldr r1,[r1,r0]), not scaled.
 */

/* Selectors of JumpTable80D489C (a byte offset; the ROM words, in order: 0x080d48a9, 0x080d48af, 0x080d49a1). */
enum {
    RUN_BATTLE_SET_CUR_PHASE4 = 0,
    RUN_OBJECT_DESTROY_PROC_STATE = 4,
    RUN_BATTLE_DESTROY_BATTLE_OBJECT = 8,
};

/* Look up and run the destroy-phase handler for this object's current phase. */
static void battleObject_runDestroyPhase(BattleObject *battleObject) {
    u32 phase = battleObject->CurPhase;
    switch (phase) {
    case RUN_BATTLE_SET_CUR_PHASE4:
        set_cur_phase_4(battleObject);
        break;
    case RUN_OBJECT_DESTROY_PROC_STATE:
        destroy_proc_state(battleObject);
        break;
    case RUN_BATTLE_DESTROY_BATTLE_OBJECT:
        teardown_battle_object_battle_destroyBattleObject((uintptr_t)battleObject, battleObject, 0, false, false);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x81682004) */
        break;
    }
}

/* Entry point. Saves the return address, runs the handler, then returns to the caller.
 * The original pops the saved lr into pc and leaves lr holding the handler's residual value;
 * RETURN_TO_CALLER() needs LR to hold the return address, so this is the closest match. */
Next battleObject_dispatchDestroyPhase_80D4888(void) {
    u32 return_addr = LR;
    battleObject_runDestroyPhase(G(BattleObject, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_setCurPhase4 ── */
/* Move the battle object into its teardown phase. */
u32 set_cur_phase_4(BattleObject *battle_object) {
    battle_object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    return BATTLE_OBJ_PHASE_TEARDOWN;
}

Next battle_setCurPhase4(void) {
    set_cur_phase_4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_destroyProcState ── */
u32 get_object_flags2(BattleObject *object);
BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
u32 object_read_flags(BattleObject *object);
void spawn_with_object_attrs(u32 attrs, BattleObject *object);
u32 battle_time_stop_flag(void);
BattleOverResult check_battle_over(void);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
BattleObject *spawn_panel_linked_child(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *parent,
                                       u32 damage, u32 chip_id);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

enum {
    /* first object-flag word: go straight to the teardown */
    DESTROY_SKIP_EFFECT_FLAG = 0x4000000,
    /* second object-flag word */
    DESTROY_ATTR_SPAWN_GATE_FLAGS2 = 0x8000,
    DESTROY_ATTR_SPAWN_FLAGS2 = 0x300000,
    DESTROY_SPAWN_ATTRS_object_destroyProcState = 8,
    DELETION_EFFECT_PARAMS = 0x14,
    DELETION_EFFECT_Z_RAISE = 0x10 << 16,
    LINKED_CHILD_EFFECT_Z_RAISE = 0xC << 16,
    LINKED_CHILD_UPDATE_HANDLERS = 0x40,
    LINKED_CHILD_DAMAGE_BASE = 0xB2 << 16,
    LINKED_CHILD_CHIP_ID = 0x75 + 0xFF
};

/* Spawn the deletion effect at the object's position, raised by z_offset. */
static void spawn_destroy_effect_object_destroyProcState(BattleObject *obj, u32 z_offset) {
    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord;

    spawn_effect_object_0(x, y, z + z_offset, DELETION_EFFECT_PARAMS);
}

static void hide_object(ObjectHeader *obj) {
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
}

/* Remove the object from the battle and put it in the destroy state. */
static void finish_destroy_object_destroyProcState(BattleObject *obj) {
    u32 list_count;
    u32 last_list_entry;

    dispatch_destroy_events(obj);
    clear_battle_object_list((uintptr_t)obj, &list_count, &last_list_entry);
    clear_collision_region_object_clearCollisionRegion(obj);
    remove_panel_reserve(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);

    hide_object((ObjectHeader *)obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Instead of being destroyed, the object leaves a panel-linked child object
 * behind and queues an effect request for its side. */
static void leave_linked_child(BattleObject *obj) {
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
    hide_object((ObjectHeader *)obj);
    spawn_destroy_effect_object_destroyProcState(obj, LINKED_CHILD_EFFECT_Z_RAISE);
    run_update_handlers_dispatch_801DACC(LINKED_CHILD_UPDATE_HANDLERS, false);

    u32 child_damage = LINKED_CHILD_DAMAGE_BASE + obj->ExtraWord64;
    BattleObject *child =
        spawn_panel_linked_child(obj->PanelX, obj->PanelY, 0, 0, obj->Params, obj, child_damage, LINKED_CHILD_CHIP_ID);

    queue_effect_with_head(obj->Alliance, 1, (uintptr_t)child, (uintptr_t)obj);
    dispatch_destroy_events(obj);
}

/* Wait for the blink to finish, then pick how the object goes away. */
static void run_destroy_frame(BattleObject *obj) {
    u32 flags2 = get_object_flags2(obj);
    BlinkResult_battle_objectDestroyBlinkStep blink = destroy_blink_step(flags2, obj);

    if (blink.state == 0) {
        return;
    }
    if (blink.state == 1) {
        finish_destroy_object_destroyProcState(obj);
        return;
    }

    if (object_read_flags(obj) & DESTROY_SKIP_EFFECT_FLAG) {
        finish_destroy_object_destroyProcState(obj);
        return;
    }

    flags2 = get_object_flags2(obj);
    if (flags2 & DESTROY_ATTR_SPAWN_GATE_FLAGS2) {
        if (flags2 & DESTROY_ATTR_SPAWN_FLAGS2) {
            spawn_with_object_attrs(DESTROY_SPAWN_ATTRS_object_destroyProcState, obj);
            finish_destroy_object_destroyProcState(obj);
            return;
        }
    } else if (obj->ExtraWord64 != 0) {
        if (battle_time_stop_flag() != 0) {
            /* wait out time stop */
            return;
        }
        if (obj->ExtraWord60 != 0 && check_battle_over().result == 0) {
            if (obj->ExtraWord6c != 0) {
                finish_destroy_object_destroyProcState(obj);
            } else {
                leave_linked_child(obj);
            }
            return;
        }
    }

    /* ordinary deletion effect */
    spawn_destroy_effect_object_destroyProcState(obj, DELETION_EFFECT_Z_RAISE);
    finish_destroy_object_destroyProcState(obj);
}

/* Run one frame of an object's deletion. Callers make no use of the result. */
DestroyProcResult destroy_proc_state(BattleObject *obj) {
    run_destroy_frame(obj);
    return (DestroyProcResult){0};
}

/* The shared exit has no work left beyond returning. */
static void destroy_proc_state_exit(void) {
}

Next object_destroyProcState(void) {
    u32 object = R5;
    destroy_proc_state(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

Next locret_80D499E(void) {
    destroy_proc_state_exit();
    RETURN_POP_FRAME(0);
}

/* ── battle_destroyBattleObject ── */
u32 battle_time_stop_flag(void);
void run_selected_routines(u32 mask);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

enum {
    /* scene setup routines selected when a battle object is torn down */
    DESTROY_DISPATCH_ARG = 0x40,
    /* battle flags bit the time-stop test looks at; handed back when time is stopped */
    TIME_STOP_BATTLE_FLAG = 0x04
};

/* Everything a teardown hands back to its caller. */

/* Hide the object and, unless time is stopped, release everything it holds
 * (battle object list entry, collision region, reserved panel) and switch it
 * to the destroy state. */
BattleObjectTeardown teardown_battle_object_battle_destroyBattleObject(u32 object_addr, BattleObject *object,
                                                                       u32 untouched_detail, bool carry,
                                                                       bool overflow) {
    BattleObjectTeardown result;

    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    u32 time_stop = battle_time_stop_flag();
    if (time_stop != 0) {
        /* time stop: leave the rest of the teardown for later */
        result.return_value = time_stop;
        result.panel = (RemovePanelReserveResult){time_stop, TIME_STOP_BATTLE_FLAG, untouched_detail, 0, 0};
        result.carry = carry;
        result.overflow = overflow;
        return result;
    }

    run_selected_routines(DESTROY_DISPATCH_ARG);

    u32 list_count;
    u32 list_last_entry;
    clear_battle_object_list(object_addr, &list_count, &list_last_entry);
    clear_collision_region_object_clearCollisionRegion(object);

    u32 panel_x = object->FuturePanelX;
    u32 panel_y = object->FuturePanelY;
    RemovePanelReserveResult released = remove_panel_reserve(panel_x, panel_y, object_addr);

    /* also resets the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    u32 compared = released.cmp_a;
    u32 against = released.cmp_b;
    result.return_value = CUR_STATE_DESTROY;
    result.panel = released;
    result.carry = compared >= against;
    result.overflow = (((compared ^ against) & (compared ^ (compared - against))) >> 31) != 0;
    return result;
}

/* battle_destroyBattleObject(battle object) */
Next battle_destroyBattleObject(void) {
    BattleObjectTeardown result =
        teardown_battle_object_battle_destroyBattleObject(R5, G(BattleObject, R5), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType7AWithAlliance ── */
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    ALLIED_SPAWN_OBJECT_INDEX = 0x7A, /* which type-3 spawner object is created here */
    ALLIED_SPAWN_SLOT_TYPE = 1        /* battle object list slot type it is registered under */
};

/* battle_spawnType7AWithAlliance (0x080D49CC): spawn battle object 0x7A and give it
 * the alliance and direction flip of the source object.
 *
 * If the spawn fails, nothing else is touched and the first three incoming values are
 * handed back, shifted up by one place. Otherwise the new object takes the damage
 * counter disabler and the source's alliance word, is flagged to update during
 * timestop, and is entered in the battle object list on the source's side.
 * The source object is handed back on both paths. */
SpawnAllianceResult spawn_type7a_with_alliance(u32 incoming_value, u32 x, u32 y, u32 z, u32 params,
                                               BattleObject *source, u32 damage_counter_disabler) {
    SpawnedBattleObject spawn = spawn_type3(ALLIED_SPAWN_OBJECT_INDEX, x, y, z, params);

    if (spawn.object == NULL) {
        return (SpawnAllianceResult){incoming_value, x, y, (uintptr_t)source};
    }

    BattleObject *spawned = spawn.object;

    spawned->DamageAndStaminaDamageCounterDisabler = damage_counter_disabler;

    u16 alliance_and_flip = source->AllianceAndDirectionFlip;
    spawned->AllianceAndDirectionFlip = alliance_and_flip;

    spawned->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    struct BattleSlotResult slot = place_battle_object(spawn.object, alliance_and_flip & 0xFF, ALLIED_SPAWN_SLOT_TYPE);

    return (SpawnAllianceResult){slot.address, slot.displaced_object, slot.spare_value, (uintptr_t)source};
}

Next battle_spawnType7AWithAlliance(void) {
    SpawnAllianceResult res = spawn_type7a_with_alliance(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R3 = res.z_left;
    R5 = res.object_address;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType7AThreeColumnsAhead_80D49F6 ── */
FrontDirection front_direction_of(BattleObject *obj);
SpawnAllianceResult spawn_type7a_with_alliance(u32 entry_r0, u32 entry_r1, u32 entry_r2, u32 entry_r3, u32 entry_r4,
                                               BattleObject *source, u32 r6);

enum { SPAWN_COLUMNS_AHEAD = 3 };

/* Spawn a type-7A object three columns ahead of the given battle object, in the
 * direction it faces and on its own panel row. The packed position word holds
 * the panel Y in bits 24..31 and the target column in bits 16..23; the column
 * part alone is also passed as the first argument. The other three arguments
 * and the extra one go through to the spawner unchanged. */
SpawnAllianceResult spawn_type7_at_object(BattleObject *object, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3,
                                          u32 spawn_extra) {
    u32 facing = front_direction_of(object).facing_multiplier;
    u32 panel_y = object->PanelY;
    u32 panel_x = object->PanelX;

    u32 column_bits = (facing * SPAWN_COLUMNS_AHEAD + panel_x) << 16;
    u32 position = (panel_y << 24) + column_bits;

    return spawn_type7a_with_alliance(column_bits, spawn_arg1, spawn_arg2, spawn_arg3, position, object, spawn_extra);
}

/* battle_spawnType7AThreeColumnsAhead_80D49F6(r1, r2, r3, r5 = object, r6) -> spawns; r3 as the spawner returns it, r5 kept */
Next battle_spawnType7AThreeColumnsAhead_80D49F6(void) {
    u32 object = R5;
    SpawnAllianceResult res = spawn_type7_at_object(G(BattleObject, object), R1, R2, R3, R6);
    R3 = res.z_left;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── t3_0x7b_80D4A28 ── */
void init_battle_object_battleObject_initializePhase_80D4A48(BattleObject *obj);
void object_destroy_phase(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Runs the handler for the state of battle object type 3, index 0x7B: set up, fly on, or destroy. */
static void run_object_state_t3_0x7b(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_battleObject_initializePhase_80D4A48(object);
        break;
    case CUR_STATE_UPDATE:
        object_destroy_phase(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* t3_0x7b_80D4A28(r5 = battle object) */
Next t3_0x7b_80D4A28(void) {
    u32 saved_r4 = R4;
    run_object_state_t3_0x7b(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initializePhase_80D4A48 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
void object_destroy_phase(BattleObject *object);

#define EXPLOSION_EFFECT_ID    0x14
#define EXPLOSION_Z_OFFSET     0x100000 /* +16.0 in 16.16 fixed point */
#define SPRITE_COLLISION_INFO  0x102102A
#define SPRITE_GFX_INFO        0x6050300
#define INITIAL_X_VELOCITY     0x80000
#define COLLISION_HIT_EFFECT   0xA
#define SPRITE_PALETTE_DEFAULT 0

/* Initialize phase of this battle object: place it on its panel and set up
 * its sprite and collision. If that fails, spawn a small effect slightly
 * above the object and free it. Otherwise make the sprite visible, give it a
 * starting X velocity, register its collision, switch to the update state
 * and run the first frame of its update/destroy phase right away. */
void init_battle_object_battleObject_initializePhase_80D4A48(BattleObject *obj) {
    set_coordinates_from_panels(obj);

    if (battle_object_init_body(SPRITE_COLLISION_INFO, SPRITE_GFX_INFO, obj) == 0) {
        /* Setup failed: puff of smoke at the object's position, then free it. */
        u32 x = obj->XCoord;
        u32 y = obj->YCoord;
        u32 z = obj->ZCoord + EXPLOSION_Z_OFFSET;
        spawn_effect_object_0(x, y, z, EXPLOSION_EFFECT_ID);
        release_battle_object_memory(obj);
        return;
    }

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_palette(SPRITE_PALETTE_DEFAULT, (ObjectHeader *)obj);
    obj->XVelocity = INITIAL_X_VELOCITY;
    set_collision_hit_effect(obj, COLLISION_HIT_EFFECT);

    present_collision_data(obj);

    obj->CurState = CUR_STATE_UPDATE;
    object_destroy_phase(obj);
}

/* battleObject_initializePhase_80D4A48(r5 = battle object) */
Next battleObject_initializePhase_80D4A48(void) {
    u32 saved_r4 = R4; /* the original pushes/pops r4 around its callees */
    u32 saved_r7 = R7;
    init_battle_object_battleObject_initializePhase_80D4A48(G(BattleObject, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_destroyPhase_80D4A98 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void projectile_advance_x_tick(BattleObject *obj);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);

/* Collision region that the object claims again once it has left the panel of its last hit. */
enum { REGION_OWN_PANEL = 1 };

/* Per-frame update of a projectile that flies on: take its collision off the panels, show the effect of a
 * hit, advance it, and put its collision back. After a hit it has no collision region until it has left
 * the panel of that hit (kept in ExtraWord60). */
void object_destroy_phase(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        object->ExtraWord60 = object->PanelXY;
        clear_collision_region_object_clearCollisionRegion(object);
    }

    if (object->CurAction == 0) { /* the handler table has one entry */
        projectile_advance_x_tick(object);
    }

    if (object->CollisionDataPtr->Region == 0 && object->PanelXY != object->ExtraWord60) {
        set_collision_region_object_setCollisionRegion(object, REGION_OWN_PANEL);
    }

    update_object_sprite_object_updateSprite(object);
    present_collision_data(object);
}

/* object_destroyPhase_80D4A98(r5 = battle object) */
Next object_destroyPhase_80D4A98(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    object_destroy_phase(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_projectileAdvanceXTick ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_projectileAdvanceXTick(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SOUND_COLUMN = 2,         /* panel column where the pending sound plays */
    END_COLUMN = 7,           /* panel column where the flight ends */
    COLUMN_SOUND_PENDING = 1, /* Param2 value while the sound is still due */
    PROJECTILE_COLUMN_SOUND = 0xFF
};

/* Projectile per-tick X advance.
 *
 * While Param1 (a pre-movement delay) is non-zero it is simply counted down.
 * Once it hits zero the projectile moves by XVelocity, its occupied panels and
 * collision data are refreshed, and two edge conditions are handled:
 *   - panel column 2 with Param2 still set: clear Param2 and play a sound,
 *   - panel column 7: end of flight - release the collision region and switch
 *     the object to CUR_STATE_DESTROY. */
void projectile_advance_x_tick(BattleObject *obj) {
    /* Still waiting out the movement delay: tick it down and do nothing else. */
    if (obj->Param1 != 0) {
        obj->Param1--;
        return;
    }

    /* Advance one step along X and refresh the panels the projectile covers. */
    obj->XCoord += obj->XVelocity;
    ObjectPanelUpdate panels = update_object_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    /* Reached the sound column with the sound still due: play it once.
     * The sound call's second value is the Z position left over from the panel update. */
    if (obj->PanelX == SOUND_COLUMN && obj->Param2 == COLUMN_SOUND_PENDING) {
        obj->Param2 = 0;
        play_sound_effect(PROJECTILE_COLUMN_SOUND, panels.z);
    }

    /* Reached the last column: free the collision region and mark the object destroyed. */
    if (obj->PanelX == END_COLUMN) {
        call_object_clearCollisionRegion_object_projectileAdvanceXTick(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

Next object_projectileAdvanceXTick(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    projectile_advance_x_tick(G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject7BAndInit_80D4B44 ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object spawn type passed to spawn_type3 by this helper.
 * The game's name for this type is not known yet. */
enum {
    OBJECT_SPAWN_TYPE_7B = 0x7B,
};

/* Battle helper: spawn object type 0x7B and, if a battle object slot was free,
 * run the basic battle-object initializer on the new object.
 *
 * The spawn takes panelY, element, spawnZ and spawnParams as its position and
 * parameters. The initializer takes panelX, panelY and element, plus the
 * related object and the damage counter disabler. */
void spawn_object_7B_and_initialize(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *relatedObject, u32 damageCounterDisabler) {
    SpawnedBattleObject spawned = spawn_type3(OBJECT_SPAWN_TYPE_7B, panelY, element, spawnZ, spawnParams);

    if (spawned.object != 0) {
        BattleObject *object = spawned.object;

        basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
    }
}

/* battle_spawnObject7BAndInit_80D4B44: spawn object 0x7B and initialize it.
 * The related object stays the caller's current one on return. */
Next battle_spawnObject7BAndInit_80D4B44(void) {
    u32 relatedObject = R5;
    spawn_object_7B_and_initialize(R0, R1, R2, R3, R4, G(BattleObject, relatedObject), R6);
    R5 = relatedObject;
    RETURN_TO_CALLER();
}

/* ── t3_0x7c_80D4B68 ── */
void spawn_init_object_collision(BattleObject *obj);
BattleObject *update_projectile_frame(BattleObject *obj, BattleObject *obj_addr);
void destroy_object_with_collision(BattleObject *object);

/* Run the handler for the object's current state: give a new object its
 * collision data, update it as a projectile, or destroy it after a hit.
 * Returns the object's address as the handler leaves it. */
static u32 run_object_state_t3_0x7c_80D4B68(BattleObject *object) {
    BattleObject *object_addr = object;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        spawn_init_object_collision(object);
        break;
    case CUR_STATE_UPDATE:
        object_addr = update_projectile_frame(object, object);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_with_collision(object_addr);
        break;
    default:
        /* the handler table has only these three states */
        break;
    }
    return (uintptr_t)object_addr;
}

/* t3_0x7c_80D4B68(r5 = battle object) */
Next t3_0x7c_80D4B68(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = run_object_state_t3_0x7c_80D4B68(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnInitObjectCollision ── */
void set_panel_ahead_of_related_object(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);

enum {
    COLLISION_SETUP_TYPE = 0x36, /* self collision-type table entry for this object */
    COLLISION_TARGET_TYPE_battle_spawnInitObjectCollision = 0,
    COLLISION_HIT_MODIFIER_battle_spawnInitObjectCollision = 0,
    HIT_EFFECT_DEFAULT = 0xFF
};

/* Finish spawning a battle object: place it on its panel and give it collision data.
 * If no collision data can be allocated, the object is freed instead. */
void spawn_init_object_collision(BattleObject *obj) {
    set_panel_ahead_of_related_object(obj);
    set_coordinates_from_panels(obj);

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    u32 frozen_self_flags = COLLISION_TARGET_TYPE_battle_spawnInitObjectCollision;
    setup_collision_data_reporting_frozen_flags(
        collision, obj, obj, COLLISION_SETUP_TYPE, COLLISION_TARGET_TYPE_battle_spawnInitObjectCollision,
        COLLISION_HIT_MODIFIER_battle_spawnInitObjectCollision, &frozen_self_flags);

    /* copy the object's first spawn parameter into its collision data */
    u8 region = obj->Param1;
    collision->Region = region;

    set_collision_hit_effect(obj, HIT_EFFECT_DEFAULT);
    present_collision_data(obj);

    /* switch to the update state, resetting action, phase and phase-initialized */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_spawnInitObjectCollision(r5 = battle object) */
Next battle_spawnInitObjectCollision(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    spawn_init_object_collision(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_updateProjectileFrame ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 test_flag_mask(BattleObject *object);
void set_panel_ahead_of_related_object(BattleObject *obj_addr);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Drop last frame's collision data and spawn any hit effect. */
static void process_projectile_hit(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);
}

/* Refresh the projectile's position and collision while its watched flags
 * match. Otherwise clear its collision region and mark it for destruction. */
static BattleObject *refresh_projectile_collision(BattleObject *obj, BattleObject *obj_addr) {
    if (check_battle_over().result == 0 && test_flag_mask(obj_addr) == 0) {
        set_panel_ahead_of_related_object(obj_addr);
        set_coordinates_from_panels(obj_addr);

        update_collision_panels_object_updateCollisionPanels(obj_addr);
        present_collision_data(obj_addr);
    } else {
        clear_collision_region_object_clearCollisionRegion(obj_addr);

        /* Set the destroy state and reset the action, phase and init bytes together. */
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return obj_addr;
}

BattleObject *update_projectile_frame(BattleObject *obj, BattleObject *obj_addr) {
    process_projectile_hit(obj_addr);
    return refresh_projectile_collision(obj, obj_addr);
}

/* Restore the collision inputs preserved by the hit-effect routine before
 * the remaining collision handlers run. */
Next object_updateProjectileFrame(void) {
    BattleObject *object = G(BattleObject, R5);
    u32 saved_r4 = R4, saved_r6 = R6;
    process_projectile_hit(object);
    R4 = saved_r4;
    R6 = saved_r6;
    R5 = (u32)(uintptr_t)refresh_projectile_collision(object, object);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_hitEffectAndDestroy_80D4BF6 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Tear down a battle object: drop its collision data, spawn the collision
 * effect, clear its collision region, then destroy the object itself.
 * The callees need only the object; the collision data and collision flags
 * are part of the interface the other callers use. */
void destroy_object_with_collision(BattleObject *object) {
    BattleObject *battle_object = object;

    remove_collision_data_object_removeCollisionData(battle_object);
    spawn_collision_effect(battle_object);
    clear_collision_region_object_clearCollisionRegion(battle_object);
    destroy_and_report_slot_release(battle_object);
}

/* Battle object teardown after a hit. The collision data and saved value are
 * held across the call, since the collision effect code can change them. */
Next battleObject_hitEffectAndDestroy_80D4BF6(void) {
    u32 collision_data = R4;
    u32 saved_value = R6;
    destroy_object_with_collision(G(BattleObject, R5));
    R4 = collision_data;
    R6 = saved_value;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnLinkedHitObject_80D4C0A ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_HIT_OBJECT_INDEX = 0x7C, /* type-3 object used as an attack's hit object */
    LINKED_HIT_OBJECT_FLAG = 0x10   /* header flag set on the linked hit object */
};

/* Spawn a type-3 hit object as a child of `parent`.
 * ExtraVars: attack vars pointer, element mask, and the attack's hit element under that mask. */
SpawnResult_sub_80D4C0A spawn_attack_child(AIAttackVars *attack_vars, u32 element_mask, u32 pos_y, u32 pos_z,
                                           u32 spawn_params, BattleObject *parent) {
    BattleObject *child = spawn_type3(LINKED_HIT_OBJECT_INDEX, element_mask, pos_y, pos_z, spawn_params).object;
    u32 object = (uintptr_t)child;

    if (child == NULL) {
        /* No free object: hand back the attack vars and the element mask. */
        return (SpawnResult_sub_80D4C0A){object, (uintptr_t)attack_vars, element_mask, parent, object, pos_y};
    }

    child->ExtraWord60 = (uintptr_t)attack_vars;
    child->ExtraWord64 = element_mask;
    /* A whole word is read, starting at the hit element byte. */
    child->ExtraWord68 = *(const u32 *)attack_vars & element_mask;

    /* Inherit the parent's side and facing, and remember who spawned it. */
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    child->RelatedObject1Ptr = parent;

    u32 object_flags = child->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    child->Flags = object_flags;

    return (SpawnResult_sub_80D4C0A){object, LINKED_HIT_OBJECT_FLAG, object_flags,
                                     parent, object_flags,           parent->AllianceAndDirectionFlip};
}

/* aiAttack_spawnLinkedHitObject_80D4C0A(r0 = attack vars, r1 = element mask, r2-r4 = spawn arguments,
 * r5 = parent) -> r0 = spawned object or 0 */
Next aiAttack_spawnLinkedHitObject_80D4C0A(void) {
    SpawnResult_sub_80D4C0A result = spawn_attack_child(G(AIAttackVars, R0), R1, R2, R3, R4, G(BattleObject, R5));
    R0 = result.object;
    R1 = result.attack_address_or_hit_flag;
    R2 = result.element_mask_or_object_flags;
    R5 = (u32)(uintptr_t)result.parent;
    RETURN_TO_CALLER();
}

/* ── object_setStateWordTo8_80D4C34 ── */
/* Set the word at +0x08 of the given structure to 8. */
u32 set_field_08_to_8(BattleObject *object) {
    const u32 value = 8;

    object->CurStateActionPhaseAndPhaseInitialized = value;
    return value;
}

Next object_setStateWordTo8_80D4C34(void) {
    set_field_08_to_8(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── object_setPanelAheadOfRelatedObject_80D4C3A ── */
/* -1, 0 or +1 according to the sign of a velocity. */
static s32 velocity_direction(s32 velocity) {
    if (velocity == 0) {
        return 0;
    }
    return velocity > 0 ? 1 : -1;
}

/* Place this object on the panel next to its related object, one panel ahead
 * along each axis the related object is moving on (same panel on a still axis). */
void set_panel_ahead_of_related_object(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;
    s32 step;

    step = velocity_direction(related->XVelocity);
    obj->PanelX = related->PanelX + step;

    step = velocity_direction(related->YVelocity);
    obj->PanelY = related->PanelY + step;
}

/* object_setPanelAheadOfRelatedObject_80D4C3A(r5 = battle object) */
Next object_setPanelAheadOfRelatedObject_80D4C3A(void) {
    set_panel_ahead_of_related_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_testFlagMask ── */
/* Layout of the object's ExtraVars block as this function uses it: a flag word to test,
 * the bits to check in it and the value those bits are compared against. */
typedef struct {
    u32 *FlagWord;
    u32 Mask;
    u32 Expected;
} FlagMaskTest;

/* Test the flag word named by the object's ExtraVars.
 * Returns 0 if the masked flags equal the expected value, 1 if they differ. */
u32 test_flag_mask(BattleObject *object_addr) {
    BattleObject *object = object_addr;
    FlagMaskTest *test = (FlagMaskTest *)&object->ExtraWord60;
    u32 flags = *test->FlagWord;
    u32 mask = test->Mask;
    u32 expected = test->Expected;

    return (flags & mask) != expected;
}

/* object_testFlagMask(r5 = battle object) -> r0 */
Next object_testFlagMask(void) {
    R0 = test_flag_mask(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x7d_80D4C84 ── */
void init_timed_1hp_object(BattleObject *obj);
void update_battle_object_sub_80D4D34(u32 r4, ObjectHeader *object, u32 r8);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of this battle object: run the handler for its current
 * state (initialize, active, or destroy). The hit reaction value and the
 * collision address are handed on to the active-state update. */
static void update_timed_hp_object(BattleObject *obj, u32 hit_reaction_value, u32 collision_address) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_timed_1hp_object(obj);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_sub_80D4D34(hit_reaction_value, (ObjectHeader *)obj, collision_address);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* past the handler table: not a valid state */
        break;
    }
}

/* t3_0x7d_80D4C84(r5 = battle object); the object stays in r5 for the caller */
Next t3_0x7d_80D4C84(void) {
    u32 object = R5;
    update_timed_hp_object(G(BattleObject, R5), R4, R8);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initTimed1HpObject ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    TIMED_OBJECT_SPRITE_LOAD_FLAGS = 0x80,
    TIMED_OBJECT_SPRITE_CATEGORY = 0xc,
    TIMED_OBJECT_SPRITE_INDEX = 0x35,
    APPEAR_EFFECT_PARAMS = 0x15,
    APPEAR_EFFECT_Z_OFFSET = 0x100000,
    TIMED_OBJECT_COLLISION_SELF_TYPE = 0xe,
    TIMED_OBJECT_COLLISION_TARGET_TYPE = 0xf,
    TIMED_OBJECT_COLLISION_HIT_MODIFIER = 3
};

/* Set up a 1 HP battle object with a countdown timer: load its sprite, place it
 * on its panel, spawn an appearance effect (unless Param1 is 1) and give it
 * collision. The object is freed if no collision data is available. */
void init_timed_1hp_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* sprite setup, starting on the default animation */
    load_object_sprite_sprite_load(TIMED_OBJECT_SPRITE_LOAD_FLAGS, TIMED_OBJECT_SPRITE_CATEGORY,
                                   TIMED_OBJECT_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* position, stats and timers */
    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;
    obj->FuturePanelXY = obj->PanelXY;
    obj->NameID = BATTLE_OBJECT_NAME_ID_TIMED_1HP;
    obj->HP = 1;
    obj->MaxHP = 1;
    obj->Timer = BATTLE_OBJECT_TIMER_TIMED_LIFETIME;
    obj->Timer2 = BATTLE_OBJ_TIMER2_SHOT_WAIT;

    if (obj->Param1 != 1) {
        /* appearance effect, slightly above the object */
        u32 x = obj->XCoord;
        u32 y = obj->YCoord;
        u32 z = obj->ZCoord;
        spawn_effect_object_0(x, y, z + APPEAR_EFFECT_Z_OFFSET, APPEAR_EFFECT_PARAMS);
    }

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    setup_collision_data(collision, obj, obj, TIMED_OBJECT_COLLISION_SELF_TYPE, TIMED_OBJECT_COLLISION_TARGET_TYPE,
                         TIMED_OBJECT_COLLISION_HIT_MODIFIER);
    clear_collision_region_object_clearCollisionRegion(obj);
    present_collision_data(obj);

    obj->CurState = CUR_STATE_UPDATE;
}

/* battle_initTimed1HpObject(r5 = battle object) */
Next battle_initTimed1HpObject(void) {
    u32 object = R5;
    u32 return_address = LR;
    init_timed_1hp_object(G(BattleObject, R5));
    R5 = object;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_updateTimedObject_80D4D34 ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void finish_hit_reaction(u32 *hit_sound_param, BattleObject *object);
void count_down_object_timer(BattleObject *object);
void update_object_state_battleObject_tickStateAndDispatchAction_801B4D4(u32 *stateTable, BattleObject *object, u32 r2,
                                                                         u32 r3, u32 r4, u32 r8, u32 r9, u32 r11,
                                                                         u32 r12);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
u32 present_collision_data(BattleObject *battle_object);

/* Per-frame update of a battle object: common hit/timer handling, then the
 * handler for its current action from the given table, then drawing and
 * collision presentation. */
static void update_timed_object(u32 *action_table, u32 hit_sound_param, u32 action_param, ObjectHeader *object,
                                u32 collision_address, u32 handler_ram_address, u32 handler_mode, u32 handler_word) {
    object->Flags |= OBJECT_FLAG_VISIBLE;

    clear_final_palette(object);
    finish_hit_reaction(&hit_sound_param, (BattleObject *)object);
    count_down_object_timer((BattleObject *)object);

    /* run the current action's handler */
    update_object_state_battleObject_tickStateAndDispatchAction_801B4D4(
        action_table, (BattleObject *)object, hit_sound_param, 0, action_param, collision_address, handler_ram_address,
        handler_mode, handler_word);

    update_object_sprite_frame((BattleObject *)object, 0, 0, 0);
    present_collision_data((BattleObject *)object);
}

/* The same update for other objects' handlers. */
void update_battle_object_sub_80D4D34(u32 action_param, ObjectHeader *object, u32 collision_address) {
    update_timed_object(timedObjectHandlers, 0, action_param, object, collision_address, 0, 0, 0);
}

/* battle_updateTimedObject_80D4D34(r5 = battle object); the output registers are those
 * left behind by the callees. */
Next battle_updateTimedObject_80D4D34(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    update_timed_object(timedObjectHandlers, R2, R4, G(ObjectHeader, R5), R8, R9, R11, R12);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_panelCheckActivate ── */
enum {
    PANEL_REQUIRED_BITS = 0x10,      /* panel flags that must all be set */
    PANEL_EXCLUDED_BITS = 0xF880080, /* panel flags that must all be clear */
    PANEL_ACTIVATE_SOUND = 0x94      /* sound effect played when the object activates */
};

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
u32 handle_destroy(BattleObject *obj);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Count down the object's delay. When it runs out, activate the object on its
 * panel, or destroy it if the panel does not qualify. */
static void check_panel_activation(BattleObject *obj) {
    if (--obj->Timer2 != 0) {
        return;
    }

    PanelCheckResult_object_checkPanelParameters panel =
        check_panel_flags(obj->PanelX, obj->PanelY, PANEL_REQUIRED_BITS, PANEL_EXCLUDED_BITS);

    if (panel.result == 0) {
        handle_destroy(obj);
        return;
    }

    set_collision_region_object_setCollisionRegion(obj, 1);
    /* the sound call's second argument is the required panel bits, left over from the panel check */
    play_sound_effect(PANEL_ACTIVATE_SOUND, PANEL_REQUIRED_BITS);

    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_panelCheckActivate(r5 = battle object) */
Next battle_panelCheckActivate(void) {
    u32 object = R5;
    check_panel_activation(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_noopAction_80D4DC8 ── */
/* Empty hook: does nothing and returns to the caller. */
static void sub_80D4DC8_noop(void) {
}

/* battle_noopAction_80D4DC8() */
Next battle_noopAction_80D4DC8(void) {
    sub_80D4DC8_noop();
    RETURN_TO_CALLER();
}

/* ── object_runBattlePhase ── */
/* the handlers of off_80D4DE0 (typed functions, called directly) */
VanishPhaseResult run_vanish_phase(BattleObject *object);
ShakenRegionResult spawn_shaken_dimming_region(BattleObject *object, u32 untouched_duration, u32 untouched_shake,
                                               u32 untouched_spec, bool carry, bool overflow);
FrameEffectResult spawn_anim_frame_effect(Rec_spawn_anim_frame_effect_obj *obj, u32 *mask_or_x, u32 *index_or_y,
                                          u32 *sprite_or_z, u32 *effect_params);
u32 kill_object_object_kill(BattleObject *object);
/* Selectors of off_80D4DE0 (a byte offset; the ROM words, in order: 0x080d4df1, 0x080d4e65, 0x080d4ebd, 0x080d4ee1). */
enum {
    RUN_OBJECT_RUN_VANISH_PHASE = 0,
    RUN_BATTLE_SPAWN_DIMMING_REGION_WITH_SHAKE_80D4E64 = 4,
    RUN_BATTLE_SPAWN_ANIM_FRAME_EFFECT = 8,
    RUN_OBJECT_KILL = 12,
};

/* Run the battle object's current phase: vanish, battle_spawnDimmingRegionWithShake_80D4E64,
 * spawn animation-frame effect, or kill.
 * CurPhase is stored as a byte offset into the handler table. */
static void run_battle_phase(BattleObject *object) {
    u32 phaseOffset = object->CurPhase;
    /* Phase handler jump table in ROM (code addresses) */

    switch (phaseOffset) {
    case RUN_OBJECT_RUN_VANISH_PHASE:
        run_vanish_phase(object);
        break;
    case RUN_BATTLE_SPAWN_DIMMING_REGION_WITH_SHAKE_80D4E64:
        spawn_shaken_dimming_region(object, 0, 0, 0, false, false);
        break;
    case RUN_BATTLE_SPAWN_ANIM_FRAME_EFFECT: {
        u32 left_r1 = 0;
        u32 left_r2 = 0;
        u32 left_r3 = 0;
        u32 left_r4 = 0;
        spawn_anim_frame_effect((Rec_spawn_anim_frame_effect_obj *)object, &left_r1, &left_r2, &left_r3, &left_r4);
        break;
    }
    case RUN_OBJECT_KILL:
        kill_object_object_kill(object);
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf735b5d0) */
        break;
    }
}

/* object_runBattlePhase(r5 = battle object) -> whatever the phase handler leaves */
Next object_runBattlePhase(void) {
    run_battle_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_runVanishPhase ── */
u32 battle_time_stop_flag(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
BattleOverResult check_battle_over(void);
u32 exclusive_side_of_flags(u32 flags);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
u32 spawn_object_53(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                    u32 damage, u32 chip_id);

QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);
/* generated wrapper: battle_queueEffectRequest calls its typed function queue_effect_with_head directly (C values, no guest registers) */
static inline u32 call_battle_queueEffectRequest_object_runVanishPhase(u32 effect_id, u32 kind, u32 payload,
                                                                       u32 unused_r4, u32 aux) {
    return queue_effect_with_head(effect_id, kind, payload, aux).queued;
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    TIME_STOP_BATTLE_FLAG_object_runVanishPhase = 0x04,
    VANISH_NO_NEW_ALLIANCE = 0xFF,
    VANISH_NEXT_PHASE = 4,
    VANISH_SCREEN_UPDATES = 0x40,
    VANISH_CHIP_ID = 0x76 + 0xFF,
    VANISH_EFFECT_REQUEST_KIND = 1,
    VANISH_DESTROY_EFFECT_TYPE = 0x14,
    VANISH_DESTROY_EFFECT_HEIGHT = 0x10 << 16,
    VANISH_VISIBLE_FLAG = 0x02
};

/* The vanish could not take place: show an effect above the object and destroy it. */
static VanishPhaseResult destroy_vanishing_object(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);

    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;
    spawn_effect_object_0(x, y, z + VANISH_DESTROY_EFFECT_HEIGHT, VANISH_DESTROY_EFFECT_TYPE);

    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    return (VanishPhaseResult){CUR_STATE_DESTROY, VANISH_VISIBLE_FLAG};
}

/* Vanish phase of a battle object: unless time is stopped, remove its collision,
 * then either switch its alliance and queue the follow-up effect, or destroy it
 * (battle over, or no alliance to switch to). */
VanishPhaseResult run_vanish_phase(BattleObject *object) {
    u32 time_stop = battle_time_stop_flag();
    if (time_stop != 0) {
        return (VanishPhaseResult){time_stop, TIME_STOP_BATTLE_FLAG_object_runVanishPhase};
    }

    object->PreventAnim = 0;
    clear_collision_region_object_clearCollisionRegion(object);

    if (check_battle_over().result != 0) {
        return destroy_vanishing_object(object);
    }

    u32 alliance = exclusive_side_of_flags(object->ExtraWord60);
    if (alliance == VANISH_NO_NEW_ALLIANCE) {
        return destroy_vanishing_object(object);
    }

    object->Alliance = alliance;
    run_update_handlers_dispatch_801DACC(VANISH_SCREEN_UPDATES, false);

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;
    u32 params = object->Params;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;
    u32 effect = spawn_object_53(panel_x, panel_y, element, 0, params, object, damage, VANISH_CHIP_ID);

    u32 queued = call_battle_queueEffectRequest_object_runVanishPhase(object->Alliance, VANISH_EFFECT_REQUEST_KIND,
                                                                      effect, params, (uintptr_t)object);

    object->CurPhase = VANISH_NEXT_PHASE;
    return (VanishPhaseResult){VANISH_NEXT_PHASE, queued};
}

/* object_runVanishPhase(r5 = battle object) */
Next object_runVanishPhase(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    VanishPhaseResult result = run_vanish_phase(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnDimmingRegionWithShake_80D4E64 ── */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SHAKE_INTENSITY = 1,
    SHAKE_DURATION = 0x3C,
    ATTACK_SOUND = 0x2F + 0xFF,
    PANEL_EFFECT_TYPE = 0x45,
    COLLISION_REGION_ARG = 3,
    PHASE_AFTER_ATTACK = 8
};

/* What the attack trigger hands back. The three leftover values and the carry and
 * overflow flags stay as they came in when nothing is spawned. */

/* If Param3 is set, spawn the object's dimming collision region and panel effects,
 * shake the screen, play the sound and advance the object to its next phase. */
ShakenRegionResult spawn_shaken_dimming_region(BattleObject *object, u32 untouched_duration, u32 untouched_shake,
                                               u32 untouched_spec, bool carry, bool overflow) {
    if (object->Param3 == 0) {
        return (ShakenRegionResult){0, untouched_duration, untouched_shake, untouched_spec, carry, overflow};
    }

    /* per-alliance parameter word for the collision region */
    u32 alliance = object->Alliance;
    u32 region_params = byte_80D4EB4[alliance];

    u32 element = object->Element;
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    spawn_dimming_region(panel_x, panel_y, element, 0, region_params, object, damage, COLLISION_REGION_ARG);

    /* The original pops its saved values one place lower, so panel Y, element and
     * the region word become the first, second and fourth arguments here. */
    PanelEffectsResult effects;
    spawn_panel_effects(panel_y, element, PANEL_EFFECT_TYPE, region_params, object->Alliance, COLLISION_REGION_ARG,
                        &effects);

    u32 shake = camera_initShakeEffect(SHAKE_INTENSITY, SHAKE_DURATION);

    SoundQueueFlags sound = play_sound_effect(ATTACK_SOUND, shake);

    object->CurAnim = 1;
    object->CurPhase = PHASE_AFTER_ATTACK;

    /* carry and overflow are those of the sound queue's last addition */
    u32 sum = sound.lhs + sound.rhs;
    bool sound_carry = sum < sound.lhs;
    bool sound_overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;

    return (ShakenRegionResult){PHASE_AFTER_ATTACK,      SHAKE_DURATION, shake,
                                effects.specOrForbidden, sound_carry,    sound_overflow};
}

Next battle_spawnDimmingRegionWithShake_80D4E64(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    ShakenRegionResult result =
        spawn_shaken_dimming_region(G(BattleObject, R5), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R1 = result.leftover_duration, R2 = result.leftover_shake, R3 = result.leftover_spec;
    cpu.c = result.carry, cpu.v = result.overflow;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAnimFrameEffect ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    FRAME_FLAG_SPAWN_EFFECT = 0x80, /* bit of the frame parameters that triggers the effect */
    FRAME_EFFECT_HEIGHT = 0x100000, /* 16 pixels above the object (16.16 fixed point) */
    FRAME_EFFECT_PARAM = 0x14,      /* fourth argument of the spawned effect */
    PHASE_AFTER_EFFECT = 0xC,
};

/* When the object's current animation frame has the spawn flag set, spawn an
 * effect object above it and advance the object to its next phase.
 * When nothing is spawned, the three position outputs receive the spawn flag
 * mask, the animation index and the sprite address, and *effect_params is not
 * written. When the effect is spawned, they receive the effect's position and
 * *effect_params its fourth argument before the spawn, which may change them. */
FrameEffectResult spawn_anim_frame_effect(Rec_spawn_anim_frame_effect_obj *obj, u32 *mask_or_x, u32 *index_or_y,
                                          u32 *sprite_or_z, u32 *effect_params) {
    FrameEffectResult result;
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);

    result.flag_value = frame.attr_flags & FRAME_FLAG_SPAWN_EFFECT;
    if (result.flag_value == 0) {
        result.result_value = frame.attr_flags;
        *mask_or_x = FRAME_FLAG_SPAWN_EFFECT;
        *index_or_y = frame.anim_index;
        *sprite_or_z = (uintptr_t)frame.sprite;
        /* the frame read ends by comparing the frame duration with 0 */
        result.carry = true;
        result.overflow = false;
        return result;
    }

    u32 x = obj->X;
    u32 y = obj->Y;
    u32 z = obj->Z + FRAME_EFFECT_HEIGHT;
    *mask_or_x = x;
    *index_or_y = y;
    *sprite_or_z = z;
    *effect_params = FRAME_EFFECT_PARAM;
    spawn_effect_object_0(x, y, z, FRAME_EFFECT_PARAM);

    obj->CurPhase = PHASE_AFTER_EFFECT;
    result.result_value = PHASE_AFTER_EFFECT;
    result.flag_value = PHASE_AFTER_EFFECT;
    /* the effect spawn leaves both flags clear */
    result.carry = false;
    result.overflow = false;
    return result;
}

/* battle_spawnAnimFrameEffect(battle object pointer argument) */
Next battle_spawnAnimFrameEffect(void) {
    u32 object = R5;
    FrameEffectResult result = spawn_anim_frame_effect(G(Rec_spawn_anim_frame_effect_obj, R5), &R1, &R2, &R3, &R4);
    R5 = object;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── object_kill ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);

/* Header flag that makes the object drawn on screen. */

/* Kill a battle object: remove its collision region, hide it and, unless time is
 * stopped, move it to the destroy state (during time stop the state is left alone).
 * Returns the nonzero time-stop result, or CUR_STATE_DESTROY if the state was changed. */
u32 kill_object_object_kill(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);

    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    u32 time_stopped = battle_time_stop_flag();
    if (time_stopped != 0) {
        return time_stopped;
    }

    /* A word store: sets the state and resets action, phase and phase-initialized. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return CUR_STATE_DESTROY;
}

Next object_kill(void) {
    kill_object_object_kill(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectHandleDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battle_objectHandleDestroy(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
/* generated wrapper: clearEntryOfBattleStateBattleObjectList_800F656 calls its typed function clear_battle_object_list directly (C values, no guest registers) */
static inline u32 call_clearEntryOfBattleStateBattleObjectList_800F656_battle_objectHandleDestroy(u32 object) {
    u32 count;
    u32 lastEntry;
    clear_battle_object_list(object, &count, &lastEntry);
    return lastEntry;
}

u32 get_object_flags2(BattleObject *object_addr);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_battle_objectHandleDestroy(BattleObject *object_addr) {
    return get_object_flags2(object_addr);
}

void spawn_with_object_attrs(u32 attrs, BattleObject *object);

BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
typedef struct {
    u32 state;
    u32 mask;
} call_battle_objectDestroyBlinkStep_result_battle_objectHandleDestroy;
/* generated wrapper: battle_objectDestroyBlinkStep calls its typed function destroy_blink_step directly (C values, no guest registers) */
static inline call_battle_objectDestroyBlinkStep_result_battle_objectHandleDestroy
call_battle_objectDestroyBlinkStep_battle_objectHandleDestroy(u32 status, BattleObject *object) {
    BlinkResult_battle_objectDestroyBlinkStep result = destroy_blink_step(status, object);
    return (call_battle_objectDestroyBlinkStep_result_battle_objectHandleDestroy){result.state, result.mask};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

u32 exclusive_side_of_flags(u32 flags);
typedef struct {
    u32 result;
    u32 value;
} call_sub_80D4FF6_result;
/* generated wrapper: battleObject_classifyFlagSide_80D4FF6 calls its typed function exclusive_side_of_flags directly (C values, no guest registers) */
static inline call_sub_80D4FF6_result call_sub_80D4FF6(u32 flags) {
    u32 result = exclusive_side_of_flags(flags);
    return (call_sub_80D4FF6_result){result, 0x55000000u};
}

SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: battle_spawnType4Object14_80E1D7A calls its typed function spawn_type4_object directly (C values, no guest registers) */
static inline u32 call_sub_80E1D7A(u32 x, u32 y, u32 z, u32 params) {
    return spawn_type4_object(x, y, z, params).neighbor_or_slot_mask;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_objectHandleDestroy(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

enum {
    FLAG2_ANIMATED_DESTROY = 0x8000,  /* object blinks out (or vanishes) when destroyed */
    FLAG2_INSTANT_DESTROY = 0x300000, /* skips the blink animation */
    NO_HIT_REACTION = 0xFF,
    DESTROY_SOUND = 0x90,
    EXPLOSION_EFFECT = 0x14,
    HIT_REACTION_ACTION = 9,
    INSTANT_DESTROY_SPAWN_ATTRS = 9, /* base spawn word for the instant-destroy spawn */
    BLINK_STILL_RUNNING = 0,
    BLINK_FINISHED_battle_objectHandleDestroy = 1,
    BLINK_EXPLOSION_HEIGHT = 0xC0000, /* added to the object's Z for the effect */
    DEFEAT_EXPLOSION_HEIGHT = 0x100000
};

/* Remove the object from collision, hide it and move it to the destroy state.
 * Returns the flag bit that was cleared. */
static u32 enter_destroy_state(BattleObject *obj) {
    call_object_clearCollisionRegion_battle_objectHandleDestroy(obj);
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return OBJECT_FLAG_VISIBLE;
}

static u32 play_destroy_sound_and_finish(BattleObject *obj, u32 sound_param) {
    play_sound_effect(DESTROY_SOUND, sound_param);
    return enter_destroy_state(obj);
}

/* Spawn an explosion above the object plus a second effect at its position, then destroy it. */
static u32 explode_and_finish(BattleObject *obj) {
    u32 spawn_mask;

    spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord + DEFEAT_EXPLOSION_HEIGHT, EXPLOSION_EFFECT);
    spawn_mask = call_sub_80E1D7A(obj->XCoord, obj->YCoord, obj->ZCoord, 0);
    return play_destroy_sound_and_finish(obj, spawn_mask);
}

/* Per-frame handling of a battle object that is being destroyed.
 * Returns the bit mask that the last step worked with. */
u32 handle_destroy(BattleObject *obj) {
    u32 last_list_entry;
    u32 flags2;

    /* release the reserved panel and drop the object from the battle's lists */
    call_object_removePanelReserve_battle_objectHandleDestroy(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);
    dispatch_destroy_events(obj);
    last_list_entry = call_clearEntryOfBattleStateBattleObjectList_800F656_battle_objectHandleDestroy((uintptr_t)obj);
    flags2 = call_object_getFlag2_battle_objectHandleDestroy(obj);

    if (flags2 & FLAG2_ANIMATED_DESTROY) {
        call_battle_objectDestroyBlinkStep_result_battle_objectHandleDestroy blink;

        if (flags2 & FLAG2_INSTANT_DESTROY) {
            spawn_with_object_attrs(INSTANT_DESTROY_SPAWN_ATTRS, obj);
            return enter_destroy_state(obj);
        }

        blink = call_battle_objectDestroyBlinkStep_battle_objectHandleDestroy(flags2, obj);
        if (blink.state == BLINK_STILL_RUNNING) {
            return blink.mask;
        }
        if (blink.state == BLINK_FINISHED_battle_objectHandleDestroy) {
            return play_destroy_sound_and_finish(obj, last_list_entry);
        }

        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord + BLINK_EXPLOSION_HEIGHT, EXPLOSION_EFFECT);
    } else if (obj->HP == 0 && obj->Param2 == 0) {
        /* defeated by a hit: the collision flags may call for a reaction first */
        CollisionData *collision = obj->CollisionDataPtr;
        u32 hit_flags = collision->FlagsFromCollision;

        obj->ExtraWord60 = hit_flags;
        if (hit_flags != 0) {
            call_sub_80D4FF6_result reaction = call_sub_80D4FF6(hit_flags);

            if (reaction.result != NO_HIT_REACTION) {
                obj->CurAction = HIT_REACTION_ACTION;
                obj->CurPhaseAndPhaseInitialized = 0;
                return reaction.value;
            }
        }
    }

    return explode_and_finish(obj);
}

/* battle_objectHandleDestroy(r5 = battle object) */
Next battle_objectHandleDestroy(void) {
    u32 object = R5;
    handle_destroy(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── spawnGuardianObject ── */
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);
typedef struct {
    u32 address;
    u32 displaced_object;
    u32 spare_value;
    bool z;
    bool n;
    bool c;
    bool v;
} call_setFieldBattleObject_800F614_result_spawnGuardianObject;
/* generated wrapper: setFieldBattleObject_800F614 calls its typed function place_battle_object directly (C values, no guest registers) */
static inline call_setFieldBattleObject_800F614_result_spawnGuardianObject
call_setFieldBattleObject_800F614_spawnGuardianObject(BattleObject *new_object, u32 alliance, u32 type) {
    struct BattleSlotResult result = place_battle_object(new_object, alliance, type);
    return (call_setFieldBattleObject_800F614_result_spawnGuardianObject){
        result.address,
        result.displaced_object,
        result.spare_value,
        true,
        false,
        (u32)result.pre_add + (u32)oBattleState_BattleObjectList < (u32)result.pre_add,
        ((~((u32)result.pre_add ^ (u32)oBattleState_BattleObjectList) &
          ((u32)result.pre_add ^ ((u32)result.pre_add + (u32)oBattleState_BattleObjectList))) >>
         31) != 0};
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

enum {
    GUARDIAN_OBJECT_ID = 0x7D,
    /* object header flags added to a new guardian */
    GUARDIAN_HEADER_FLAGS = 0x10,
    PANEL_SIDED_GUARDIAN_HEADER_FLAGS = 0x14
};

/* The new guardian, followed by the values the spawn leaves for its caller.
 * With no free object slot these are the first three spawn arguments;
 * otherwise they come from registering the object on the field. */

/* Spawn a guardian object on a panel and register it on the battle field.
 * With Param1 == 0 it faces the same way as its parent; otherwise it takes the
 * alliance of the panel it stands on. */
GuardianObjectSpawn spawn_guardian_object(u32 panel_x, u32 panel_y, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_params,
                                          BattleObject *parent, u32 damage) {
    BattleObject *object = spawn_type3(GUARDIAN_OBJECT_ID, panel_y, spawn_arg2, spawn_arg3, spawn_params).object;

    if (object == NULL) {
        return (GuardianObjectSpawn){NULL, panel_x, panel_y, spawn_arg2, false, false};
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    if (object->Param1 == 0) {
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    } else {
        u32 y = object->PanelY;
        u32 x = object->PanelX;
        PanelData *panel = panel_data_lookup(x, y).panelData;
        object->Alliance = panel->Alliance;
        object->DirectionFlip = 0;
    }

    u32 new_flags = GUARDIAN_HEADER_FLAGS;
    if (object->Param1 != 0) {
        new_flags = PANEL_SIDED_GUARDIAN_HEADER_FLAGS;
    }
    (object)->Flags |= new_flags;

    call_setFieldBattleObject_800F614_result_spawnGuardianObject field =
        call_setFieldBattleObject_800F614_spawnGuardianObject(object, object->Alliance, 1);

    return (GuardianObjectSpawn){object, field.address, field.displaced_object, field.spare_value, field.c, field.v};
}

/* spawnGuardianObject(r0 = panel X, r1 = panel Y, r2, r3, r4 = spawn arguments,
 * r5 = parent object, r6 = damage) -> r0 = object or 0, r1-r3, flags; r5 stays the parent */
Next spawnGuardianObject(void) {
    u32 parent = R5;
    GuardianObjectSpawn out = spawn_guardian_object(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R0 = (u32)(uintptr_t)out.object;
    R1 = out.slot_or_panel_x, R2 = out.displaced_or_panel_y, R3 = out.spare_or_spawn_arg;
    R5 = parent;
    SET_FLAGS_NZ(0); /* both paths end with Z set and N clear */
    cpu.c = out.carry, cpu.v = out.overflow;
    RETURN_TO_CALLER();
}

/* ── battleObject_classifyFlagSide_80D4FF6 ── */
/* The top byte of the flag word holds four 2-bit pairs; each mask picks one side of every pair.
 * (Presumably the two sides stand for the two alliances.) */
#define SIDE0_BITS 0x55000000u /* bits 24, 26, 28, 30 */
#define SIDE1_BITS 0xAA000000u /* bits 25, 27, 29, 31 */

/* Returned when neither side, or both sides, have bits set. */
#define NO_EXCLUSIVE_SIDE 0xFF

/* Which side alone has bits set in `flags`: 0 or 1, or NO_EXCLUSIVE_SIDE if both or neither do. */
u32 exclusive_side_of_flags(u32 flags) {
    bool has_side0 = (flags & SIDE0_BITS) != 0;
    bool has_side1 = (flags & SIDE1_BITS) != 0;

    if (has_side0 && !has_side1) {
        return 0;
    }
    if (has_side1 && !has_side0) {
        return 1;
    }
    return NO_EXCLUSIVE_SIDE;
}

Next battleObject_classifyFlagSide_80D4FF6(void) {
    R0 = exclusive_side_of_flags(R0);
    RETURN_TO_CALLER();
}
