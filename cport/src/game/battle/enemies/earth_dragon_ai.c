/*
 * battle/enemies/earth_dragon_ai.c
 * The AI of the virus ErthDrgn.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_checkCollisionAndRunDiveStep_810F5D0 ── */
void spawn_effect_on_object(BattleObject *object, u32 caller_params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
PanelQuery query_panel(u32 panelX, u32 panelY);
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);
u32 dive_land_after_delay_tick(u32 sfx_param, BattleObject *obj, AIAttackVars *attack_vars);
u32 rush_attack_step(AIData *ai, BattleObject *obj, AIAttackVars *vars);
DiveDurationRegs dive_to_back_row_update(AIData *ai_data, BattleObject *object, AIAttackVars *attack);
PanelListRegs swoop_advance(AIData *ai_data, BattleObject *obj, AIAttackVars *atk);
u32 swoop_attack_update(BattleObject *obj, AIData *ai_data, AIAttackVars *attack_vars, u32 *panel_update);
ObjectFlagsResult return_to_home_panel(BattleObject *obj, AIAttackVars *attack_vars);
void exit_attack_state_after_delay(AIAttackVars *attack, bool keep_animation, BattleObject *object);

enum {
    DIVE_IMPACT_COLLISION_FLAGS = 0xC000000, /* collision bits that trigger the impact effect */
    EXTRA_VAR_IMPACT_EFFECT_KIND = 30,       /* object's extra variable that picks the effect */
    PANEL_FLAG_DIVE_RETYPE = 0x400,          /* panels with this flag get their type changed */
    DIVE_IMPACT_PANEL_TYPE = 2,

    /* byte offsets into the attack step handler table */
    STEP_DIVE_LAND = 0x0,
    STEP_RUSH = 0x4,
    STEP_DIVE_TO_BACK_ROW = 0x8,
    STEP_SWOOP_PATH = 0xC,
    STEP_SWOOP_ATTACK = 0x10,
    STEP_RETURN_HOME = 0x14,
    STEP_EXIT_AFTER_DELAY_aiAttack_checkCollisionAndRunDiveStep_810F5D0 = 0x18
};

/* Run the handler of the current attack step. step_value receives the value the
 * handler hands back; the exit-after-delay step leaves it alone. */
static void run_attack_step(AIData *ai, BattleObject *obj, AIAttackVars *attack, u32 sound_param, u32 *step_value) {
    switch (attack->AttackStep) {
    case STEP_DIVE_LAND:
        *step_value = dive_land_after_delay_tick(sound_param, obj, attack);
        break;
    case STEP_RUSH:
        *step_value = rush_attack_step(ai, obj, attack);
        break;
    case STEP_DIVE_TO_BACK_ROW:
        *step_value = dive_to_back_row_update(ai, obj, attack).row_or_offset;
        break;
    case STEP_SWOOP_PATH:
        *step_value = swoop_advance(ai, obj, attack).panel_row;
        break;
    case STEP_SWOOP_ATTACK: {
        u32 panel_update = 0;
        *step_value = swoop_attack_update(obj, ai, attack, &panel_update);
        break;
    }
    case STEP_RETURN_HOME:
        *step_value = return_to_home_panel(obj, attack).collision_data;
        break;
    case STEP_EXIT_AFTER_DELAY_aiAttack_checkCollisionAndRunDiveStep_810F5D0:
        exit_attack_state_after_delay(attack, true, obj);
        break;
    default:
        break; /* past the end of the handler table: not a valid step */
    }
}

/* Per-frame collision check of a diving attacker, then one step of its attack.
 * On an impact collision, spawn an effect on the attacker's panel and clear its
 * collision region; with AI version 0, a flagged panel under it also changes type. */
static void update_attack_collision(AIData *ai, BattleObject *obj, AIAttackVars *attack, u32 sound_param,
                                    u32 *step_value) {
    u32 flags = obj->CollisionDataPtr->FlagsFromCollision;

    if (flags & DIVE_IMPACT_COLLISION_FLAGS) {
        u32 effect_kind = obj->ExtraVars[EXTRA_VAR_IMPACT_EFFECT_KIND];
        spawn_effect_on_object(obj, byte_810F640[effect_kind]);
        clear_collision_region_object_clearCollisionRegion(obj);

        if (ai->Version_16 == 0) {
            PanelQuery panel = query_panel(obj->PanelX, obj->PanelY);
            /* the panel lookup changes the value the landing step is given */
            sound_param = A__object_getPanelDataOffset + 1;

            if (panel.lookup.flags & PANEL_FLAG_DIVE_RETYPE) {
                set_panel_type_object_setPanelType(obj->PanelX, obj->PanelY, DIVE_IMPACT_PANEL_TYPE);
            }
        }
    }

    run_attack_step(ai, obj, attack, sound_param, step_value);
}

/* aiAttack_checkCollisionAndRunDiveStep_810F5D0: r4 = AI data, r5 = battle object, r7 = attack vars.
 * The original pops r4-r7 on exit, so the adapter restores all four to their entry values. */
Next aiAttack_checkCollisionAndRunDiveStep_810F5D0(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    update_attack_collision(G(AIData, entry_r4), G(BattleObject, entry_r5), G(AIAttackVars, entry_r7), R2, &R1);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_diveLandAfterDelayTick_810F660 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 spawn_effect_at_panel_flipped(u32 column, u32 row, u32 height, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 object_read_flags(BattleObject *object_addr);

/* aiAttack_diveLandAfterDelayTick_810F660: landing phase of the dive attack.
 * Plays the landing sound once. Each tick advances the object's delay counter.
 * When the counter reaches DIVE_LAND_DELAY_TICKS, it spawns the landing effect
 * on the object's panel, makes the object unable to slide, and ends the attack. */

#define SFX_DIVE_LAND         0x1C9 /* 0xCA + 0xFF */
#define DIVE_LAND_TICK_ADDR   0x6E  /* left as the second result while still waiting */
#define DIVE_LAND_DELAY_TICKS 0x28
#define LANDING_EFFECT_HEIGHT 0x200000
#define LANDING_FLAG_MASK     0xA000
#define LANDING_FLAG_VAR      0x1F /* extra var: set if the object has a landing flag bit */

u32 dive_land_after_delay_tick(u32 sfx_param, BattleObject *obj, AIAttackVars *attack_vars) {
    u32 result = DIVE_LAND_TICK_ADDR;

    /* First tick of the attack: play the landing sound and switch animation. */
    if (attack_vars->StepInitialized == 0) {
        play_sound_effect(SFX_DIVE_LAND, sfx_param);
        obj->CurAnim = 1;
        attack_vars->StepInitialized = 1;
    }

    /* Advance the delay counter. The comparison uses the unwrapped sum,
     * as the original does. */
    u32 ticks = obj->ExtraByte6e + 1;
    obj->ExtraByte6e = ticks;
    if (ticks != DIVE_LAND_DELAY_TICKS) {
        return result;
    }

    /* Delay finished: reset the counter and spawn the landing effect. */
    obj->ExtraByte6e = 0;
    spawn_effect_at_panel_flipped(obj->PanelX, obj->PanelY, LANDING_EFFECT_HEIGHT, obj);

    obj->ExtraWord70 = 1;
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* Record whether the object has the landing flag bits set. */
    obj->ExtraVars[LANDING_FLAG_VAR] = 0;
    u32 flags = object_read_flags(obj);
    result = LANDING_FLAG_MASK;
    if (flags & LANDING_FLAG_MASK) {
        obj->ExtraVars[LANDING_FLAG_VAR] = 1;
        result = 1;
    }

    /* End of the attack: set the attack step and clear the step-initialized flag. */
    attack_vars->AttackStep = AI_ATTACK_STEP_START;
    attack_vars->StepInitialized = 0;

    return result;
}

Next aiAttack_diveLandAfterDelayTick_810F660(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 result = dive_land_after_delay_tick(R2, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result;
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_rushAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_ai_rushAttackStep(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode(void) {
    return get_battle_mode();
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline void call_object_setCounterTime_ai_rushAttackStep(u32 value, BattleObject *obj) {
    set_counter_time(value, obj, 0);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RushApproachColumn choose_approach_column(BattleObject *object, AIAttackVars *attack_vars, u32 *pick_scratch);
u32 spawn_attack_effect(u32 enabled, BattleObject *attacker, u32 unspawned_z);
SpawnChildRegs_ai_spawnFourChildObjectsByVersion_810FAA0 ai_spawnFourChildObjectsByVersion(AIData *aiData,
                                                                                           BattleObject *parent);
RushCollisionData rush_init_collision_data(AIData *ai, BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void blind_visual_handled_here(BattleObject *obj);

enum {
    RUSH_APPEAR_Z_SHIFT = 0x24,      /* taken off the attacker's height when it appears */
    BATTLE_MODE_WITHOUT_COUNTER = 6, /* this battle mode gets no counter window */
    RUSH_COUNTER_TIME_FRAMES = 0x10,
    RUSH_APPEAR_SOUND = 0xF7,
    RUSH_COLLISION_REGION = 1,
};

/* One frame of the Rush attack: stay hidden with no hitbox while the step timer runs,
 * then appear on the approach column and move on to the next step.
 * The returned value is what the original leaves behind on each way out. */
u32 rush_attack_step(AIData *ai, BattleObject *obj, AIAttackVars *vars) {
    /* First frame of the attack: reset the panel position and set up collision. */
    if (vars->StepInitialized == 0) {
        vars->TargetPanelX = 0;
        obj->PanelX = 0;
        vars->TargetPanelY = 0;
        obj->PanelY = 0;
        call_object_setCoordinatesFromPanels(obj);
        update_collision_panels_object_updateCollisionPanels(obj);
        vars->StepInitialized = 1;
    }

    /* Every frame: leave the collision region and stay invisible. */
    call_object_clearCollisionRegion_ai_rushAttackStep(obj);
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;

    /* Still waiting: the visibility mask is what remains as the result. */
    if (--vars->StepTimer != 0) {
        return OBJECT_FLAG_VISIBLE;
    }

    /* Timer expired: find the column to approach. */
    u32 column_pick = 0;
    RushApproachColumn approach = choose_approach_column(obj, vars, &column_pick);

    if (approach.panel_x == 0) {
        /* No column: end the attack with the short hit window. */
        vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        vars->StepInitialized = 0;
        return approach.panel_y_or_direction_flip;
    }

    /* Move to the target panel and shift the height. */
    vars->TargetPanelX = approach.panel_x;
    obj->PanelX = approach.panel_x;
    vars->TargetPanelY = approach.panel_y_or_direction_flip;
    obj->PanelY = approach.panel_y_or_direction_flip;
    call_object_setCoordinatesFromPanels(obj);
    obj->Z16 -= RUSH_APPEAR_Z_SHIFT;
    update_collision_panels_object_updateCollisionPanels(obj);

    /* Spawn the attack effect and remember the panel the attacker appeared on. */
    spawn_attack_effect(1, obj, 0);
    {
        u8 panel_x = obj->PanelX;
        u8 panel_y = obj->PanelY;
        obj->ExtraByte6c = panel_x;
        obj->ExtraByte6d = panel_y;
    }

    if (call_GetBattleMode() != BATTLE_MODE_WITHOUT_COUNTER) {
        call_object_setCounterTime_ai_rushAttackStep(RUSH_COUNTER_TIME_FRAMES, obj);
    }

    ai_spawnFourChildObjectsByVersion(ai, obj);

    /* Set up the hitbox; the appear sound takes the collision value it produces. */
    RushCollisionData collision = rush_init_collision_data(ai, obj);
    play_sound_effect(RUSH_APPEAR_SOUND, collision.collision_value);

    call_object_setCollisionRegion(RUSH_COLLISION_REGION, obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start the attack animation and go to the next step. */
    blind_visual_handled_here(obj);
    obj->CurAnim = CUR_ANIM_SETTLE;
    vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    vars->StepInitialized = 0;
    return 0;
}

Next ai_rushAttackStep(void) {
    u32 ai_address = R4;
    R1 = rush_attack_step(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = ai_address;
    RETURN_TO_CALLER();
}

/* ── ai_diveToBackRowUpdate ── */
/* ai_diveToBackRowUpdate: 0810F770-0810F7EC THUMB, bn6f asm32.s:3711 */

ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);
void swoop_move_check_panel(u32 useXVelocity, BattleObject *obj, AIAttackVars *spawnArg);
PanelSyncResult sync_panel_highlight(BattleObject *obj, AIData *ai_data);
DiveDurationRegs compute_dive_duration(BattleObject *battleObject);

enum {
    DIVE_HIGHLIGHT_PANEL_LIST = 1, /* panel-offset list highlighted under the diver */
    DIVE_TARGET_ROW_SCALE = 3,     /* turns the flipped target flag into a panel row */
    FIRST_PANEL_COLUMN_ai_diveToBackRowUpdate = 1,
    BACK_COLUMN_DISTANCE = 5 /* columns between the two back columns of the grid */
};

/* Dive step for an object over the back row: move it, keep its panels and
 * highlight up to date, then pick the next attack step once it reaches the
 * target row. The returned pair is the last compared value (or what the
 * duration computation left) and the panel sync value (or what the duration
 * computation left). */
DiveDurationRegs dive_to_back_row_update(AIData *ai_data, BattleObject *object, AIAttackVars *attack) {
    /* Fall by the vertical velocity, then refresh the panels the object sits on. */
    object->YCoord += object->YVelocity;
    update_object_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);

    /* Highlight the panel under the object; the Alliance and facing bits are combined. */
    u32 panel_column = object->PanelX;
    u32 panel_row = object->PanelY;
    u32 side = object->Alliance ^ object->DirectionFlip;
    highlight_panels_in_list(panel_column, panel_row, DIVE_HIGHLIGHT_PANEL_LIST, side);

    swoop_move_check_panel(0, object, attack);

    PanelSyncResult sync = sync_panel_highlight(object, ai_data);

    /* The row implied by the object's target flag (flipped and scaled)
     * must match its current panel row to continue the check. */
    u32 target_row = (object->ExtraByte74 ^ 1u) * DIVE_TARGET_ROW_SCALE;
    if (target_row != object->PanelY) {
        return (DiveDurationRegs){object->PanelY, sync.row_or_panel_update};
    }

    /* When the column check flag is set, a column test can end the dive early. */
    if (object->ExtraByte67 != 0) {
        u32 target_column = (object->Alliance ^ 1u) * BACK_COLUMN_DISTANCE + FIRST_PANEL_COLUMN_ai_diveToBackRowUpdate;
        if (target_column != object->PanelX) {
            object->ExtraByte77 = 0;
            object->ExtraWord78 = object->YCoord;
            attack->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
            attack->StepInitialized = 0;
            return (DiveDurationRegs){0, sync.row_or_panel_update};
        }
    }

    /* Otherwise the object is landing: compute the dive duration and set the attack. */
    DiveDurationRegs duration = compute_dive_duration(object);
    attack->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    attack->StepInitialized = 0;
    return duration;
}

Next ai_diveToBackRowUpdate(void) {
    u32 caller_ai_data = R4, caller_r6 = R6, return_addr = LR;
    DiveDurationRegs result =
        dive_to_back_row_update(G(AIData, caller_ai_data), G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.row_or_offset;
    R4 = caller_ai_data;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiSwoop_stepTickAndReversePath_810F7EC ── */
u32 get_fifth_of_max(s32 value, s32 max);
void float_object_y_sine(BattleObject *obj);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
void swoop_move_check_panel(u32 useXVelocity, BattleObject *obj, AIAttackVars *spawnArg);
PanelSyncResult sync_panel_highlight(BattleObject *obj, AIData *ai_data);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

/* Swoop AI, one tick. Advances the swoop tick counter. While the swoop is still
 * on its path, it sets the animation, moves the object by its X velocity, and
 * re-seats it on the panels. At the turnaround point it counts down the remaining
 * legs, flips direction, reverses the Y velocity, snaps to the reversal panel and
 * plays the turn sound. Both paths then refresh the collision panels and highlight
 * the panel under the object.
 *
 * Object bytes as this function uses them (the meanings are descriptive guesses):
 * ExtraByte6e = swoop tick counter, ExtraByte75 = tick at which the swoop turns,
 * ExtraByte67 = swoop legs remaining, ExtraByte74 = 0 outbound, 1 returning. */

enum {
    SWOOP_TURN_SOUND = 0xF7,        /* sound effect played at each turnaround */
    SWOOP_HIGHLIGHT_PANEL_LIST = 1, /* panel-offset list highlighted under the object */
};

/* Animation index: the step scaled by the direction's multiplier table entry,
 * plus the direction's base index from the byte table. */
static u32 swoop_anim_index(u32 step, u32 direction) {
    u32 multiplier = byte_810F890[direction];
    u32 base = dword_810F888[direction];
    return step * multiplier + base;
}

PanelListRegs swoop_advance(AIData *ai_data, BattleObject *obj, AIAttackVars *atk) {
    /* The tick is not clamped: a stored 0xFF becomes 0x100 before the compare. */
    u32 tick = obj->ExtraByte6e + 1;
    obj->ExtraByte6e = tick;
    u32 limit = obj->ExtraByte75;

    if (tick != limit) {
        /* Still on the path: step along it. */
        u32 step = get_fifth_of_max(tick, limit);
        u32 direction = obj->ExtraByte74;
        obj->CurAnim = swoop_anim_index(step, direction);
        obj->XCoord = obj->XCoord + obj->XVelocity;

        float_object_y_sine(obj);
        update_object_panels(obj);
        swoop_move_check_panel(1, obj, atk); /* 1: move along X */
        sync_panel_highlight(obj, ai_data);
    } else {
        /* Turnaround: count down the legs, flip direction, reverse vertical motion. */
        obj->ExtraByte67 = obj->ExtraByte67 - 1;
        obj->ExtraByte74 = obj->ExtraByte74 ^ 1;
        obj->YVelocity = 0 - obj->YVelocity;

        /* Snap to the panel the swoop reversed on. */
        PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(obj->PanelX, obj->PanelY);
        obj->XCoord = pos.x;
        obj->ExtraByte6e = 0;

        /* The sound parameter is the panel Y origin used by the conversion above. */
        play_sound_effect(SWOOP_TURN_SOUND, pos.y - pos.yOffset);

        /* Attack step and attack element are reset on turnaround. */
        atk->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        atk->StepInitialized = 0;
    }

    /* Shared tail: refresh collision panels, then highlight the panel under the object. */
    update_collision_panels_object_updateCollisionPanels(obj);
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 flipped = obj->Alliance ^ obj->DirectionFlip;
    return highlight_panels_in_list(panelX, panelY, SWOOP_HIGHLIGHT_PANEL_LIST, flipped);
}

/* Thin adapter: r4 = AI data, r5 = object, r7 = attack vars. */
Next aiSwoop_stepTickAndReversePath_810F7EC(void) {
    u32 ai_data_address = R4;
    u32 caller_r6 = R6;
    PanelListRegs regs = swoop_advance(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = regs.panel_row;
    R4 = ai_data_address;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── ai_swoopAttackUpdate ── */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);
void swoop_move_check_panel(u32 useXVelocity, BattleObject *obj, AIAttackVars *spawnArg);
PanelSyncResult sync_panel_highlight(BattleObject *obj, AIData *ai_data);
u32 spawn_attack_effect(u32 enabled, BattleObject *attacker, u32 unspawned_z);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void reset_attack_collision(BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
void blind_visual_handled_here(BattleObject *obj);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
void spawn_panel_highlight(u32 column, u32 row, u32 z, BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

enum {
    SWOOP_END_REQUEST_VAR = 0x1C,      /* index in ExtraVars: nonzero when the swoop should land */
    SWOOP_CLEARED_OBJECT_FLAGS = 0x40, /* collision object flag dropped when the swoop lands */
    LANDING_EFFECT_Z = 0x200000        /* height of the effect spawned on the landing panel */
};

/* One frame of the swoop's rise/fall: count the motion timer down, advance Y by the
 * vertical velocity, refresh the panel under the object, and update the panel highlight. */
static PanelSyncResult swoop_move_frame(BattleObject *obj, AIData *ai_data, AIAttackVars *attack_vars) {
    obj->ExtraByte6e--;

    obj->YCoord += obj->YVelocity;

    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    {
        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        u32 side = obj->Alliance ^ obj->DirectionFlip;
        highlight_panels_in_list(panel_x, panel_y, 1, side);
    }

    swoop_move_check_panel(0, obj, attack_vars);
    return sync_panel_highlight(obj, ai_data);
}

/* Swoop is over: spawn the hit effect once, release the collision and reserved panels,
 * land the object on its target panel, and reset the attack state.
 * effect_z is replaced by what the effect spawn returns, when an effect is spawned. */
static u32 swoop_finish_attack(BattleObject *obj, AIAttackVars *attack_vars, u32 *effect_z) {
    ObjectFlagsResult cleared;

    if (attack_vars->StepInitialized == 0) {
        u32 effect_enabled;
        u32 spawned_z;

        attack_vars->StepInitialized = 1;
        effect_enabled = obj->ExtraByte74;
        spawned_z = spawn_attack_effect(effect_enabled, obj, 0);
        if (effect_enabled != 0) {
            *effect_z = spawned_z;
        }
    }

    clear_collision_region_object_clearCollisionRegion(obj);
    obj->Flags &= ~OBJECT_FLAG_VISIBLE; /* bit of the object header flags, set while the collision region is live */

    /* The landing request is only acted on once. */
    if (obj->ExtraVars[SWOOP_END_REQUEST_VAR] == 0) {
        return 0;
    }
    obj->ExtraVars[SWOOP_END_REQUEST_VAR] = 0;

    reset_attack_collision(obj);
    obj->ExtraWord60 = 0;
    obj->ExtraWord70 = 0;

    /* Move the object onto the target panel and record it in the attack state. */
    {
        u32 panel_x = obj->ExtraByte64;
        attack_vars->TargetPanelX = panel_x;
        obj->PanelX = panel_x;
    }
    {
        u32 panel_y = obj->ExtraByte65;
        attack_vars->TargetPanelY = panel_y;
        obj->PanelY = panel_y;
    }
    set_coordinates_from_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    obj->ZCoord = 0;
    set_collision_region_object_setCollisionRegion(obj, 1);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    blind_visual_handled_here(obj);
    clear_object_flags(SWOOP_CLEARED_OBJECT_FLAGS, obj);

    /* Panel reservation is updated for the landing panel. */
    spawn_panel_highlight(obj->ExtraByte64, obj->ExtraByte65, LANDING_EFFECT_Z, obj);
    remove_panel_reserve(obj->ExtraByte64, obj->ExtraByte65, (uintptr_t)obj);

    obj->CurAnim = 0;
    attack_vars->StepTimer = attack_vars->AttackDuration;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
    attack_vars->StepInitialized = 0;
    cleared = clear_object_flags(SWOOP_CLEARED_OBJECT_FLAGS, obj);
    return cleared.collision_data;
}

/* Per-frame update of the swoop attack: keep moving while the motion timer runs,
 * otherwise finish the attack. Returns the collision data or panel row left by the last step. */
u32 swoop_attack_update(BattleObject *obj, AIData *ai_data, AIAttackVars *attack_vars, u32 *panel_update) {
    if (obj->ExtraByte6e != 0) {
        PanelSyncResult sync = swoop_move_frame(obj, ai_data, attack_vars);
        *panel_update = sync.row_or_panel_update;
        return sync.row_or_collision_data;
    }
    return swoop_finish_attack(obj, attack_vars, panel_update);
}

Next ai_swoopAttackUpdate(void) {
    u32 return_addr = LR, ai_data = R4, object = R5, caller_r6 = R6, attack_vars = R7;
    R1 = swoop_attack_update(G(BattleObject, R5), G(AIData, R4), G(AIAttackVars, R7), &R3);
    R4 = ai_data;
    R5 = object;
    R6 = caller_r6;
    R7 = attack_vars;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_returnToHomePanel ── */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_returnToHomePanel(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_ai_returnToHomePanel(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void reset_attack_collision(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
void spawn_panel_highlight(u32 column, u32 row, u32 z, BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

enum {
    DEFAULT_ATTACK_STEP = 1,           /* stands in for "no element" while the attack is torn down */
    EXTRA_VAR_UNK_1C = 0x1C,           /* per-AI byte cleared when the attack ends */
    HOME_COLLISION_REGION = 1,         /* collision region restored on the home panel */
    RETURN_CLEARED_OBJECT_FLAG = 0x40, /* collision-data object flag dropped on return */
    HOME_HIGHLIGHT_Z = 0x200000,       /* height of the effect spawned over the home panel */
    AFTER_RETURN_STEP = 0x18           /* step the attack continues with once home */
};

/* What the last two calls leave for the caller's registers and flags. */

/* Sends the AI's attack back to its home panel: resets the attack state and
 * collision, moves the object onto the home panel, and releases its reservation there. */
ObjectFlagsResult return_to_home_panel(BattleObject *obj, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = DEFAULT_ATTACK_STEP;
    }

    clear_collision_region_object_clearCollisionRegion(obj);

    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    obj->ExtraVars[EXTRA_VAR_UNK_1C] = 0;

    reset_attack_collision(obj);

    obj->ExtraWord60 = 0;
    obj->ExtraWord70 = 0;

    /* ExtraByte64 and ExtraByte65 hold the home panel coordinates. */
    u8 panel_x = obj->ExtraByte64;
    attack_vars->TargetPanelX = panel_x;
    obj->PanelX = panel_x;

    u8 panel_y = obj->ExtraByte65;
    attack_vars->TargetPanelY = panel_y;
    obj->PanelY = panel_y;

    call_object_setCoordinatesFromPanels_ai_returnToHomePanel(obj);
    obj->ZCoord = 0;
    call_object_updateCollisionPanels_ai_returnToHomePanel(obj);

    set_collision_region_object_setCollisionRegion(obj, HOME_COLLISION_REGION);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    clear_object_flags(RETURN_CLEARED_OBJECT_FLAG, obj);

    spawn_panel_highlight(obj->ExtraByte64, obj->ExtraByte65, HOME_HIGHLIGHT_Z, obj);

    ObjectFlagsResult result;
    remove_panel_reserve(obj->ExtraByte64, obj->ExtraByte65, (uintptr_t)obj);

    obj->CurAnim = 0;
    attack_vars->StepTimer = attack_vars->AttackDuration;
    attack_vars->StepAndInitFlag = AFTER_RETURN_STEP;
    attack_vars->StepInitialized = 0;

    result = clear_object_flags(RETURN_CLEARED_OBJECT_FLAG, obj);
    return result;
}

Next ai_returnToHomePanel(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    ObjectFlagsResult result = return_to_home_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.collision_data;
    SET_FLAGS_NZ(R2 = result.flags);
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_rushGetApproachColumn ── */
FrontDirection front_direction_of(BattleObject *obj);
typedef struct {
    u32 facing_multiplier;
    u32 direction_flip;
} call_object_getFrontDirection_result_ai_rushGetApproachColumn;
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline call_object_getFrontDirection_result_ai_rushGetApproachColumn
call_object_getFrontDirection_ai_rushGetApproachColumn(BattleObject *obj) {
    FrontDirection result = front_direction_of(obj);
    return (call_object_getFrontDirection_result_ai_rushGetApproachColumn){result.facing_multiplier,
                                                                           result.direction_flip};
}

PanelPickResult_ai_rushPickRandomTargetPanel pick_random_target_panel_ai_rushPickRandomTargetPanel(
    BattleObject *object);

enum {
    EXTRA_VAR_PICK_RANDOM_PANEL = 31, /* object's extra variable: nonzero to rush at a random panel */
};

/* ai_rushGetApproachColumn: 0810F9F6-0810FA2C THUMB.
 * Returns the approach column and 0 when a column is chosen.
 * Otherwise the column is 0; the second value is 0 if the target has no HP, else it keeps
 * what the last callee left. pick_scratch changes only when a random panel is picked. */
RushApproachColumn choose_approach_column(BattleObject *object, AIAttackVars *attack_vars, u32 *pick_scratch) {
    /* Random-panel rush: take the column from a random target panel. */
    if (object->ExtraVars[EXTRA_VAR_PICK_RANDOM_PANEL] != 0) {
        PanelPickResult_ai_rushPickRandomTargetPanel pick =
            pick_random_target_panel_ai_rushPickRandomTargetPanel(object);
        *pick_scratch = pick.quotient_or_forbidden;
        if (pick.panel_x != 0) {
            return (RushApproachColumn){pick.panel_x, 0};
        }
        return (RushApproachColumn){0, pick.panel_y};
    }

    /* Otherwise measure the column relative to the object's front direction. */
    call_object_getFrontDirection_result_ai_rushGetApproachColumn front =
        call_object_getFrontDirection_ai_rushGetApproachColumn(object);
    BattleObject *target = attack_vars->TargetObjectPtr;

    /* No target: nothing to approach. */
    if (target == NULL) {
        return (RushApproachColumn){0, front.direction_flip};
    }

    /* The target has no HP. */
    if (target->HP == 0) {
        return (RushApproachColumn){0, 0};
    }

    /* The column next to the target on the attacker's side. */
    return (RushApproachColumn){target->PanelX - front.facing_multiplier, 0};
}

Next ai_rushGetApproachColumn(void) {
    u32 pick_scratch = R3;
    RushApproachColumn result = choose_approach_column(G(BattleObject, R5), G(AIAttackVars, R7), &pick_scratch);
    R0 = result.panel_x;
    R1 = result.panel_y_or_direction_flip;
    RETURN_TO_CALLER();
}

/* ── ai_rushPickRandomTargetPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_ai_rushPickRandomTargetPanel;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_rushPickRandomTargetPanel
call_GetAllianceDependentPanelParamArgs_ai_rushPickRandomTargetPanel(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_rushPickRandomTargetPanel){result.param, result.args};
}

PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* Result of ai_rushPickRandomTargetPanel: the picked panel and the value the random picker leaves with it. */

/* Pick a random target panel for the Rush attack to charge at. The attacker's
 * alliance selects an entry of the panel parameter table; that entry gives the
 * panel filter for a random pick among panels other than the current one. */
PanelPickResult_ai_rushPickRandomTargetPanel pick_random_target_panel_ai_rushPickRandomTargetPanel(
    BattleObject *object) {
    call_GetAllianceDependentPanelParamArgs_result_ai_rushPickRandomTargetPanel filter =
        call_GetAllianceDependentPanelParamArgs_ai_rushPickRandomTargetPanel(A_byte_810FA3C, object);

    PanelPick_sub_8015C94 pick = pick_random_other_panel_sub_8015C94(filter.param, filter.args, object);

    PanelPickResult_ai_rushPickRandomTargetPanel result = {pick.panel_x, pick.panel_y, pick.quotient_or_forbidden};
    return result;
}

/* ai_rushPickRandomTargetPanel: 0810FA2C-0810FA4C THUMB inputs: r5; r2 and the flags are clobbered;
 * r4-r7 preserved. */
Next ai_rushPickRandomTargetPanel(void) {
    PanelPickResult_ai_rushPickRandomTargetPanel result =
        pick_random_target_panel_ai_rushPickRandomTargetPanel(G(BattleObject, R5));
    R0 = result.panel_x;
    R1 = result.panel_y;
    RETURN_TO_CALLER();
}

/* ── sub_810FA4C ── */
enum { GAUGE_STEPS = 5 };

/* Which fifth (0-4) of `max` the `value` falls in. A quotient of exactly 5
 * (e.g. value == max) counts as the top fifth. */
u32 get_fifth_of_max(s32 value, s32 max) {
    s32 step_size = bios_divide(max, GAUGE_STEPS).quotient;
    s32 step = bios_divide(value, step_size).quotient;

    if (step == GAUGE_STEPS) {
        step = GAUGE_STEPS - 1;
    }
    return step;
}

/* sub_810FA4C(r0 = value, r1 = max) -> r0 = fifth index */
Next sub_810FA4C(void) {
    R0 = get_fifth_of_max((s32)R0, (s32)R1);
    RETURN_TO_CALLER();
}

/* ── battle_floatObjectYSine ── */
enum { FLOAT_BOB_AMPLITUDE = 12 };

void float_object_y_sine(BattleObject *obj) {
    u32 step = obj->ExtraByte76;
    u32 phase = obj->ExtraByte77 + step;

    /* Only the stored phase wraps. The sine lookup uses the full sum. */
    obj->ExtraByte77 = phase;

    u32 sine = math_sinTable[phase];
    u32 scale_offset = obj->ExtraByte74 << 2;
    u32 scale = byte_810FA98[scale_offset / sizeof(*byte_810FA98)];
    u32 offset = ((sine * FLOAT_BOB_AMPLITUDE) << 8) * scale;
    u32 base_y = obj->ExtraWord78;

    obj->YCoord = base_y + offset;
}

Next battle_floatObjectYSine(void) {
    float_object_y_sine(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_spawnFourChildObjectsByVersion_810FAA0 ── */
u32 spawn_child_object_sub_80C1400(BattleObject *parent, u32 x, u32 argA, u32 argB, u32 params);

enum {
    CHILD_OBJECT_COUNT = 4,
};

/* Spawns four child objects of the type table selected by the object's AI version.
 * The table row starts version * 4 bytes into byte_810FD58. The first spawn gets
 * that row offset as its x argument; each later one gets what the previous spawn returned. */
SpawnChildRegs_ai_spawnFourChildObjectsByVersion_810FAA0 ai_spawnFourChildObjectsByVersion(AIData *aiData,
                                                                                           BattleObject *parent) {
    u32 rowOffset = aiData->Version_16 << 2;
    u8 *childTypes = &byte_810FD58[rowOffset];
    u32 childX = rowOffset;

    for (u32 slot = 0; slot < CHILD_OBJECT_COUNT; slot++) {
        u32 childType = childTypes[slot];
        childX = spawn_child_object_sub_80C1400(parent, childX, slot, childType, (uintptr_t)aiData);
    }

    SpawnChildRegs_ai_spawnFourChildObjectsByVersion_810FAA0 out = {aiData, parent};
    return out;
}

/* ai_spawnFourChildObjectsByVersion_810FAA0: r4 = AI data, r5 preserved -> r4 r5 */
Next ai_spawnFourChildObjectsByVersion_810FAA0(void) {
    SpawnChildRegs_ai_spawnFourChildObjectsByVersion_810FAA0 regs =
        ai_spawnFourChildObjectsByVersion(G(AIData, R4), G(BattleObject, R5));
    R4 = (u32)(uintptr_t)regs.r4;
    R5 = (u32)(uintptr_t)regs.r5;
    RETURN_TO_CALLER();
}

/* ── ai_swoopSpawnAttackHitbox ── */
/* ai_swoopSpawnAttackHitbox: 0810FACA-0810FB30 THUMB, bn6f asm32.s:4207
 * Spawns the swoop attack's collision region. The phase index stored in the
 * attacking object (+0x7E) selects a shape entry and a hitbox entry from two
 * tables; the packed damage and element flags come from the attack-vars block. */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    SWOOP_PHASE_VAR = 30 /* index of the swoop phase in the object's ExtraVars */
};

typedef struct {
    u32 collisionShape;
    u32 damage;
    u32 element;
    u32 hitboxData;
} SwoopHitboxSetup;

static SwoopHitboxSetup read_swoop_hitbox_setup(BattleObject *object, AIAttackVars *attackVars) {
    SwoopHitboxSetup setup;

    /* Table entries are 4 bytes apart, indexed by the object's phase. */
    u32 phaseOffset = object->ExtraVars[SWOOP_PHASE_VAR] << 2;

    setup.collisionShape = byte_810FAFC[phaseOffset / sizeof(*byte_810FAFC)];
    setup.hitboxData = byte_810FB18[phaseOffset / sizeof(*byte_810FB18)];

    /* Damage in the low half-word, extra damage in the high half-word. */
    setup.damage = attackVars->Damage | (attackVars->ExtraDamage << 16);
    setup.element = attackVars->HitElementFlags;

    return setup;
}

/* Spawn the swoop's collision region on the given panel. */
void spawn_swoop_hitbox(u32 panelX, u32 panelY, BattleObject *object, AIAttackVars *attackVars) {
    SwoopHitboxSetup setup = read_swoop_hitbox_setup(object, attackVars);

    spawn_collision_region_impl(panelX, panelY, setup.element, 0, setup.collisionShape, object, setup.damage,
                                setup.hitboxData);
}

/* ai_swoopSpawnAttackHitbox(r0 = panel x, r1 = panel y, r5 = object, r7 = attack vars) */
Next ai_swoopSpawnAttackHitbox(void) {
    spawn_swoop_hitbox(R0, R1, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_rushInitCollisionData ── */
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_status_effect(u8 status, BattleObject *object);

/* Set up Rush's collision data and collision status effect.
 * All parameters come from word tables indexed by the AI's version.
 * Returns the values left by the collision data update and the status effect write. */
RushCollisionData rush_init_collision_data(AIData *ai, BattleObject *object) {
    u32 version = ai->Version_16;
    RushCollisionData result;

    /* Per-version arguments of the collision data update. */
    u32 self_table_arg = byte_810FB88[version];
    u32 target_table_arg = byte_810FB6C[version];
    u32 hit_modifier_base = byte_810FBA4[version];
    result.collision_value = update_collision_data(object, hit_modifier_base, self_table_arg, target_table_arg);

    /* The version is read again, since the call above may have written memory. */
    version = ai->Version_16;
    result.status_value = set_collision_status_effect(byte_810FBC0[version], object);

    return result;
}

Next ai_rushInitCollisionData(void) {
    RushCollisionData result = rush_init_collision_data(G(AIData, R4), G(BattleObject, R5));
    R2 = result.collision_value;
    RETURN_TO_CALLER();
}

/* ── ai_resetAttackCollision ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
/* generated wrapper: object_updateCollisionData calls its typed function update_collision_data directly (C values, no guest registers) */
static inline void call_object_updateCollisionData_ai_resetAttackCollision(u32 self_table_arg, u32 target_table_arg,
                                                                           u32 hit_modifier_base, BattleObject *obj) {
    update_collision_data(obj, hit_modifier_base, self_table_arg, target_table_arg);
}

u32 set_collision_status_effect(u8 status, BattleObject *object);
/* generated wrapper: object_setCollisionStatusEffect1 calls its typed function set_collision_status_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionStatusEffect1_ai_resetAttackCollision(u32 status, BattleObject *object) {
    set_collision_status_effect((u8)status, object);
}

enum { RESET_SELF_COLLISION_TABLE_ARG = 0x10, RESET_TARGET_COLLISION_TABLE_ARG = 2, RESET_HIT_MODIFIER_BASE = 3 };

/* Restore normal collision data and clear the status effect when an attack ends. */
void reset_attack_collision(BattleObject *object) {
    call_object_updateCollisionData_ai_resetAttackCollision(
        RESET_SELF_COLLISION_TABLE_ARG, RESET_TARGET_COLLISION_TABLE_ARG, RESET_HIT_MODIFIER_BASE, object);
    call_object_setCollisionStatusEffect1_ai_resetAttackCollision(0, object);
}

/* ai_resetAttackCollision(r5 = object) */
Next ai_resetAttackCollision(void) {
    reset_attack_collision(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_swoopMoveCheckPanel ── */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_ai_swoopMoveCheckPanel(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

void spawn_swoop_hitbox(u32 panelX, u32 panelY, BattleObject *object, AIAttackVars *attackVars);

/* Panel hazard bit tested on the target panel's parameters. */
#define PANEL_PARAM_HAZARD_BIT 0x800000u

/* Swoop move: find the panel one step ahead of the object and spawn the
 * attack hitbox if that panel has its hazard bit set.
 * useXVelocity != 0: step ahead in X; otherwise step ahead in Y.
 * spawnArg is the AI attack vars, forwarded to the hitbox spawner. */
void swoop_move_check_panel(u32 useXVelocity, BattleObject *obj, AIAttackVars *spawnArg) {
    /* The header types X and Y as u16, but the movement uses the whole
     * 32-bit position word starting at each of them. */
    u32 x = *(u32 *)&obj->X;
    u32 y = *(u32 *)&obj->YFraction;
    PanelPosition_convertXYToPanelXY_800E258 panel;
    u32 panelFlags;

    if (useXVelocity != 0) {
        x += obj->XVelocity;
    } else {
        y += obj->YVelocity;
    }

    panel = position_to_panel(x, y);

    panelFlags = call_object_getPanelParameters_ai_swoopMoveCheckPanel(panel.column, panel.row);
    if ((panelFlags & PANEL_PARAM_HAZARD_BIT) == 0) {
        return;
    }

    spawn_swoop_hitbox(panel.column, panel.row, obj, spawnArg);
}

/* ai_swoopMoveCheckPanel(r0 = useXVelocity, r5 = object, r7 = spawn arg) */
Next ai_swoopMoveCheckPanel(void) {
    swoop_move_check_panel(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_spawnAttackEffect ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Effect object parameter word: low byte is the effect id, the next byte is the facing flip. */
#define ATTACK_EFFECT_ID 2

/* Spawn the attack effect at the attacker's X/Y position, on the ground (Z = 0),
 * mirrored according to the attacker's side and direction. Does nothing if `enabled` is 0.
 * Returns the height the effect was spawned at, or `unspawned_z` unchanged if nothing was spawned. */
u32 spawn_attack_effect(u32 enabled, BattleObject *attacker, u32 unspawned_z) {
    if (enabled == 0) {
        return unspawned_z;
    }

    u32 flip = attacker->Alliance ^ attacker->DirectionFlip;
    u32 x = attacker->XCoord;
    u32 y = attacker->YCoord;
    u32 ground_z = 0;

    spawn_effect_object_0(x, y, ground_z, ATTACK_EFFECT_ID | (flip << 8));
    return ground_z;
}

/* ai_spawnAttackEffect(r0 = enable flag, r5 = attacking battle object) */
Next ai_spawnAttackEffect(void) {
    u32 saved_r4 = R4; /* the spawn may leave these changed; callers expect them kept */
    u32 attacker = R5;
    spawn_attack_effect(R0, G(BattleObject, R5), R3);
    R4 = saved_r4;
    R5 = attacker;
    RETURN_TO_CALLER();
}

/* ── ai_syncPanelHighlight ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
PanelUpdate update_panel(u32 x, u32 y, u32 current_result, AIData *ai_data);

/* What the highlight sync leaves for its caller. */

enum { HIGHLIGHT_COLLISION_REGION = 1 };

/* ai_syncPanelHighlight: if the object's current panel differs from the panel it last
 * highlighted, refresh the highlight: update the dive panel type, record the new panel
 * position, and re-register the collision region.
 * ExtraByte6c and ExtraByte6d hold the highlighted panel's X and Y. */
PanelSyncResult sync_panel_highlight(BattleObject *obj, AIData *ai_data) {
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 highlight_x = obj->ExtraByte6c;
    u32 highlight_y = obj->ExtraByte6d;

    /* Still on the highlighted panel: nothing to do. */
    if (panel_x == highlight_x && panel_y == highlight_y) {
        return (PanelSyncResult){panel_y, highlight_y};
    }

    /* Moved: refresh the dive panel type for the highlighted panel. */
    PanelUpdate update = update_panel(highlight_x, highlight_y, highlight_y, ai_data);

    /* Record the new panel position. */
    panel_x = obj->PanelX;
    panel_y = obj->PanelY;
    obj->ExtraByte6c = panel_x;
    obj->ExtraByte6d = panel_y;

    /* Re-register the collision region. */
    u32 collision_data = set_collision_region_object_setCollisionRegion(obj, HIGHLIGHT_COLLISION_REGION);

    return (PanelSyncResult){collision_data, update.result};
}

Next ai_syncPanelHighlight(void) {
    PanelSyncResult res = sync_panel_highlight(G(BattleObject, R5), G(AIData, R4));
    R1 = res.row_or_collision_data;
    RETURN_TO_CALLER();
}

/* ── ai_syncDivePanelTypeFromTable_810FC68 ── */
u32 object_panelSolidBits(u32 object, u32 position);
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);

/* Limits of the panel grid: columns 1..6 and rows 1..3.
 * PANEL_COLUMN_END and PANEL_ROW_END are the first value past the grid. */
#define PANEL_COLUMN_END 7
#define PANEL_ROW_END    4
/* Panel type meaning "leave this panel alone". */
#define PANEL_TYPE_NO_CHANGE 0xFF

/* It changes the panel only if the position is on the grid and the panel is solid, and the AI version's
 * table gives a panel type other than PANEL_TYPE_NO_CHANGE. */

static PanelUpdate panel_cmp(u32 result, u32 cmp_a, u32 cmp_b) {
    PanelUpdate res;
    res.result = result;
    res.cmp_a = cmp_a;
    res.cmp_b = cmp_b;
    return res;
}

PanelUpdate update_panel(u32 x, u32 y, u32 current_result, AIData *ai_data) { /* not needed to change the panel */

    /* Early exits keep the result word as it was on entry. */
    if ((s32)x <= 0) {
        return panel_cmp(current_result, x, 0);
    }
    if ((s32)x >= PANEL_COLUMN_END) {
        return panel_cmp(current_result, x, PANEL_COLUMN_END);
    }
    if ((s32)y <= 0) {
        return panel_cmp(current_result, y, 0);
    }
    if ((s32)y >= PANEL_ROW_END) {
        return panel_cmp(current_result, y, PANEL_ROW_END);
    }

    /* A panel that is not solid is left alone; the compare pair leaves carry and overflow clear. */
    if (object_panelSolidBits(x, y) == 0) {
        return panel_cmp(current_result, 0, 1);
    }

    /* Panel type for this AI version; PANEL_TYPE_NO_CHANGE means no change. */
    u32 version = ai_data->Version_16;
    u32 panel_type = byte_810FC9C[version];
    if (panel_type == PANEL_TYPE_NO_CHANGE) {
        /* The result word takes the table's address on this path, as the original does. */
        return panel_cmp(A_byte_810FC9C, panel_type, PANEL_TYPE_NO_CHANGE);
    }

    set_panel_type_object_setPanelType(x, y, panel_type);
    return panel_cmp(current_result, 0, 1);
}

/* Thin adapter: the entry result word is read only so early exits can return it unchanged.
 * The caller's saved values are put back after the panel change. */
Next ai_syncDivePanelTypeFromTable_810FC68(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    update_panel(R0, R1, R3, G(AIData, R4));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_computeDiveDuration ── */
/* ai_computeDiveDuration: 0810FCA2-0810FD70 THUMB (bn6f asm32.s:4394)
 * Looks up a dive distance in a table indexed by the object's byte at +0x74, divides it by the
 * magnitude of the object's vertical speed (BIOS Div), and stores the low byte of the quotient,
 * the dive duration in frames, at +0x6E.
 * Also hands back the offset of the duration field and the magnitude of the quotient. */

/* BIOS Div (SWI 6): signed r0 / r1, truncated toward zero; the quotient comes back in r0. */
static s32 bios_div_ai_computeDiveDuration(s32 numerator, s32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

DiveDurationRegs compute_dive_duration(BattleObject *battleObject) {
    s32 distance = byte_810FCC4[battleObject->ExtraByte74];

    /* Use the vertical speed's magnitude as the divisor. */
    s32 velocity = battleObject->YVelocity;
    u32 speed = velocity;
    if (velocity < 0) {
        speed = 0u - speed;
    }

    s32 duration = bios_div_ai_computeDiveDuration(distance, speed);

    /* Magnitude of the quotient, as the BIOS also reports it. */
    u32 magnitude = duration;
    if (duration < 0) {
        magnitude = 0u - magnitude;
    }

    battleObject->ExtraByte6e = duration;
    return (DiveDurationRegs){offsetof(BattleObject, ExtraByte6e), magnitude};
}

Next ai_computeDiveDuration(void) {
    DiveDurationRegs regs = compute_dive_duration(G(BattleObject, R5));
    R1 = regs.row_or_offset;
    RETURN_TO_CALLER();
}

/* ── ai_clearCollisionAndRunAi_810FD70 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
AiInitResult battleObject_initAndRunAI(BattleObject *obj, u32 aiData, u32 attackVars, u32 collisionData);

/* Collision flags that make the object drop its collision region. */
#define COLLISION_FLAGS_CLEAR_REGION 0xC000000

enum {
    AI_RUNNER_GATE_FLAG = 0x800 /* object flag the AI runner tests last; its mask is left behind for the caller */
};

/* Per-frame update of a battle object: if it was hit by something carrying one of
 * the flags above, remove its collision region, then run its AI as usual. */
static AiInitResult clear_region_on_hit_and_run_ai(BattleObject *object, u32 aiData, u32 attackVars,
                                                   u32 collisionData) {
    u32 hitFlags = object->CollisionDataPtr->FlagsFromCollision;

    if (hitFlags & COLLISION_FLAGS_CLEAR_REGION) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    return battleObject_initAndRunAI(object, aiData, attackVars, collisionData);
}

/* ai_clearCollisionAndRunAi_810FD70(r5 = battle object; r4, r7, r8 passed on to the AI runner) */
Next ai_clearCollisionAndRunAi_810FD70(void) {
    AiInitResult res = clear_region_on_hit_and_run_ai(G(BattleObject, R5), R4, R7, R8);
    R1 = AI_RUNNER_GATE_FLAG;
    R5 = (u32)(uintptr_t)res.objectAddr;
    RETURN_TO_CALLER();
}

/* ── battle_clearCollisionRegionOnFlagsThenCommit_810FD90 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
PendingCommitResult commit_pending_state(u32 ai_data, BattleObject *object, u32 ai_state, u32 collision_data,
                                         bool overflow);

/* Collision result bits that make the object drop its collision region. */
#define COLLISION_FLAGS_CLEAR_REGION_sub_810FD90 0xC000000

/* Object flag that makes the pending state commit wait. */
#define COMMIT_HOLD_OBJECT_FLAG_sub_810FD90 0x10000

/* If this frame's collision flags include either of the region-clearing bits,
 * remove the object's collision region. Then run the pending battle-object
 * state commit and return its result. The first and the last two arguments are
 * only handed on to that commit. */
static PendingCommitResult clear_region_on_hit_and_commit(u32 aiData, BattleObject *object, u32 commitArg,
                                                          u32 collisionArg, bool overflow) {
    CollisionData *collisionData = object->CollisionDataPtr;
    u32 hitFlags = collisionData->FlagsFromCollision;

    if (hitFlags & COLLISION_FLAGS_CLEAR_REGION_sub_810FD90) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    return commit_pending_state(aiData, object, commitArg, collisionArg, overflow);
}

/* battle_clearCollisionRegionOnFlagsThenCommit_810FD90(r4, r5 = battle object, r7, r8) -> as battle_objectStatePendingCommit */
Next battle_clearCollisionRegionOnFlagsThenCommit_810FD90(void) {
    PendingCommitResult result = clear_region_on_hit_and_commit(R4, G(BattleObject, R5), R7, R8, OVERFLOW_FLAG());
    R1 = COMMIT_HOLD_OBJECT_FLAG_sub_810FD90;
    u32 overflow_operand = (u32)result.overflow << 30;
    RETURN_TO_CALLER();
}

/* ── object_clearRegionIfCollided ── */
/* Collision flags that make the object give up its claimed collision region. */
#define REGION_CLEARING_COLLISION_FLAGS 0x0C000000

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
HoverBobResult hover_bob_update(BattleObject *object, u32 attack_vars, u32 collision_address);

/* If the object collided with something that matches the mask above, clear its
 * collision region. Then run the usual hover-bob update in every case and hand
 * back its result. */
static HoverBobResult clear_region_if_collided(BattleObject *object, u32 attack_vars, u32 collision_address) {
    CollisionData *collision_data = object->CollisionDataPtr;
    u32 hit_flags = collision_data->FlagsFromCollision;

    if (hit_flags & REGION_CLEARING_COLLISION_FLAGS) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    return hover_bob_update(object, attack_vars, collision_address);
}

/* object_clearRegionIfCollided(r5 = battle object, r7, r8 passed to the hover-bob update) */
Next object_clearRegionIfCollided(void) {
    u32 saved_r4 = R4;
    HoverBobResult result = clear_region_if_collided(G(BattleObject, R5), R7, R8);
    R1 = result.collision_flags;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_actorStateDispatch ── */

/* the handlers of off_810FDE4 (typed functions, called directly) */
ScriptCheckResult check_actor_nearby_or_timeout_script(BattleObject *actor, AIData *aiData, AIState *aiState,
                                                       AIAttackVars *attackVars);
DashAttackInitResult init_dash_attack(AIData *aiData, BattleObject *object, AIState *aiState, AIAttackVars *attack,
                                      u32 previousR3);
void begin_target_approach(AIData *aiData, BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars);

/* Selectors of off_810FDE4 (a byte offset; the ROM words, in order: 0x0810fe19, 0x0810fe5d, 0x0810ff1d). */
enum {
    RUN_AI_CHECK_ACTOR_NEARBY_OR_TIMEOUT_SCRIPT = 0,
    RUN_AI_DASH_ATTACK_INIT = 4,
    RUN_AI_ATTACK_BEGIN_TARGET_APPROACH_810FF1C = 8,
};

/* Run the handler for the actor AI's current script state.
 * The script id is already a byte offset into the handler table (0, 4 or 8):
 * nearby-actor/timeout check, dash attack init, or aiAttack_beginTargetApproach_810FF1C. */
static void dispatch_actor_state(AIState *aiState, BattleObject *object, AIData *ai_data, AIAttackVars *attack_vars,
                                 u32 previousR3, u32 *last_value) {
    u32 scriptId = aiState->ScriptId;
    /* Actor state handler table in ROM, indexed by the script id (a byte offset) */

    *last_value =
        off_810FDE4[scriptId / sizeof(*off_810FDE4)]; /* the original enters the handler with this in the register */
    switch (scriptId) {
    case RUN_AI_CHECK_ACTOR_NEARBY_OR_TIMEOUT_SCRIPT: {
        ScriptCheckResult res = check_actor_nearby_or_timeout_script(object, ai_data, aiState, attack_vars);
        *last_value = res.value;
        break;
    }
    case RUN_AI_DASH_ATTACK_INIT: {
        DashAttackInitResult result = init_dash_attack(ai_data, object, aiState, attack_vars, previousR3);
        *last_value = result.last_value;
        break;
    }
    case RUN_AI_ATTACK_BEGIN_TARGET_APPROACH_810FF1C:
        begin_target_approach(ai_data, object, aiState, attack_vars);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7aa8b500) */
        break;
    }
}

/* ai_actorStateDispatch(r6 = AI state) */
Next ai_actorStateDispatch(void) {
    u32 return_addr = LR, saved_r4 = R4, saved_r6 = R6;
    dispatch_actor_state(G(AIState, R6), G(BattleObject, R5), G(AIData, R4), G(AIAttackVars, R7), R3, &R1);
    R4 = saved_r4;
    R6 = saved_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateFlagBit30Handler ── */
void set_aux_field8(BattleObject *battle_object);
/* generated wrapper: battle_objectSetAuxField8 calls its typed function set_aux_field8 directly (C values, no guest registers) */
static inline void call_battle_objectSetAuxField8(BattleObject *battle_object) {
    set_aux_field8(battle_object);
}

u32 object_read_flags(BattleObject *object);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* Object flag bit 30: the object's stored aux object is waiting to be handled. */
#define OBJECT_FLAG_AUX_PENDING 0x40000000u

/* In phase 0 with the pending flag set, pass the stored aux object to
 * battle_objectSetAuxField8 and clear it. */
static void consume_pending_aux_object(BattleObject *object) {
    if (object->CurPhase != 0) {
        return;
    }
    if ((object_read_flags(object) & OBJECT_FLAG_AUX_PENDING) == 0) {
        return;
    }
    call_battle_objectSetAuxField8(object->ExtraObject68);
    object->ExtraWord68 = 0;
}

/* Per-frame update: handle a pending aux object, then run the normal phase dispatch. */
static void update_with_pending_aux(BattleObject *object, u32 dispatch_value, u32 dispatch_context) {
    consume_pending_aux_object(object);
    update_object_dispatch_phase(object, dispatch_value, dispatch_context);
}

Next battle_objectUpdateFlagBit30Handler(void) {
    u32 object = R5;
    update_with_pending_aux(G(BattleObject, R5), R2, R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_checkActorNearbyOrTimeoutScript ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);

/* ai_checkActorNearbyOrTimeoutScript: 0810FE18-0810FE5C (bn6f)
 *
 * Sets the collision region, then searches the battle actors for a nonzero parameter.
 * If any are found, the script is left alone.
 * Otherwise a one-shot flag in the actor's extra variables is checked first. If it is set,
 * it is cleared and the actor moves on to the next script. If not, a timeout counter is
 * incremented. Until it passes the limit the AI is sent to another script. Once it passes,
 * it is reset and the actor also moves on. */

enum {
    SEARCHED_PARAM_OFFSET = oBattleObject_ExtraVars, /* the actor parameter the search tests */
    SEARCH_INITIAL_SUM = 0x5B,                       /* starting value of the search's sum */
    SEARCH_SPARE_ARG = 0x60,                         /* third argument of the search */
    MOVE_ON_FLAG_INDEX = 29,                         /* one-shot flag within the actor's extra variables */
    TIMEOUT_TICKS = 2                                /* counts allowed before timing out */
};

ScriptCheckResult check_actor_nearby_or_timeout_script(BattleObject *actor, AIData *aiData, AIState *aiState,
                                                       AIAttackVars *attackVars) {
    ScriptCheckResult out;
    NonzeroParamSum search;

    set_collision_region_object_setCollisionRegion(actor, 1);
    search = find_nonzero_params(SEARCHED_PARAM_OFFSET, SEARCH_INITIAL_SUM, SEARCH_SPARE_ARG, actor);

    /* Someone has the parameter set: leave the script alone. */
    if (search.count != 0) {
        out.value = search.sum;
        return out;
    }

    if (actor->ExtraVars[MOVE_ON_FLAG_INDEX] != 0) {
        /* One-shot flag is set: clear it (the original clears it twice). */
        actor->ExtraVars[MOVE_ON_FLAG_INDEX] = 0;
        actor->ExtraVars[MOVE_ON_FLAG_INDEX] = 0;
    } else {
        /* Count this frame toward the timeout. */
        u32 ticks = actor->ExtraByte66 + 1;
        actor->ExtraByte66 = ticks;
        if (ticks <= TIMEOUT_TICKS) {
            /* Not timed out yet. */
            aiState->ScriptId = AI_SCRIPT_ATTACK;
            out.value = ticks;
            return out;
        }
        actor->ExtraByte66 = 0;
    }

    /* Mark the actor and move to the next script. */
    actor->ExtraWord60 = 1;
    aiState->ScriptId = AI_SCRIPT_WAIT;
    out.value = 0;
    return out;
}

Next ai_checkActorNearbyOrTimeoutScript(void) {
    u32 ai_data = R4, ai_state = R6, attack_vars = R7, saved_r5 = R5;
    ScriptCheckResult res =
        check_actor_nearby_or_timeout_script(G(BattleObject, R5), G(AIData, R4), G(AIState, R6), G(AIAttackVars, R7));
    R1 = res.value;
    R4 = ai_data;
    R6 = ai_state;
    R7 = attack_vars;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_dashAttackInit ── */
bool object_can_move(BattleObject *object);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
FrontDirection front_direction_of(BattleObject *obj);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    PANEL_WIDTH_FIXED = 0x280000, /* distance of one panel, divided by the dash speed */
    PANEL_PHASE_SPAN = 0x80,      /* phase covered while crossing one panel */
    DASH_ATTACK_ACTION = 0xA      /* action the object enters to perform the dash */
};

DashAttackInitResult init_dash_attack(AIData *aiData, BattleObject *object, AIState *aiState, AIAttackVars *attack,
                                      u32 previousAddress) {
    if (!object_can_move(object)) {
        /* Cancel the dash if the object cannot move. */
        object->ExtraWord60 = 0;
        aiState->ScriptId = 0;
        return (DashAttackInitResult){OBJECT_IMMOBILE_FLAGS, previousAddress};
    }

    /* Save and reserve the starting panel. */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    object->ExtraByte64 = panelX;
    object->ExtraByte65 = panelY;
    reserve_panel_with_lookup(panelX, panelY, (ObjectHeader *)object);

    u32 enemyAlliance = object->Alliance ^ 1;
    BattleObject *target = find_closest_enemy(enemyAlliance, object).object;
    attack->TargetObjectPtr = target;

    /* Load the dash parameters for this enemy version. */
    u32 version = aiData->Version_16;
    attack->AttackDuration = byte_810FD30[version];
    attack->Damage = byte_810FD1A[version];

    u32 speed = byte_810FD38[version];
    object->YVelocity = speed;
    u32 direction = front_direction_of(object).facing_multiplier;
    object->XVelocity = direction * speed;

    /* Compute the travel time for one panel and its phase increment. */
    u32 framesPerPanel = bios_divide(PANEL_WIDTH_FIXED, speed).quotient;
    object->ExtraByte75 = framesPerPanel;
    if (framesPerPanel != 0) {
        u32 phaseStep = bios_divide(PANEL_PHASE_SPAN, framesPerPanel).quotient;
        object->ExtraByte76 = phaseStep;
    }

    u32 dashParam = byte_810FD50[version];
    object->ExtraByte67 = dashParam;
    object->ExtraByte74 = 0;
    attack->ExtraDamage = byte_810FD20[version];
    attack->StepTimer = byte_810FD28[version];

    /* Start the dash with sliding disabled. */
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    set_attack_zero(DASH_ATTACK_ACTION, object);
    attack->StepInitialized = 0;
    object->ExtraByte6e = 0;
    object->ExtraByte6f = 0;
    aiState->ScriptId = 0;

    /* The dispatcher receives the position of the last object field cleared. */
    return (DashAttackInitResult){offsetof(BattleObject, ExtraByte6f), dashParam};
}

Next ai_dashAttackInit(void) {
    DashAttackInitResult result =
        init_dash_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R3);
    R1 = result.last_value;
    R3 = result.last_address;
    RETURN_TO_CALLER();
}

/* ── aiAttack_beginTargetApproach_810FF1C ── */
u32 object_read_flags(BattleObject *object);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
u32 set_attack_zero(u32 attack, BattleObject *object);
MoveToPanelResult genericAI_movementRelated(BattleObject *object, AIAttackVars *vars);

/* aiAttack_beginTargetApproach_810FF1C: 0810FF1C-0810FF68 THUMB, bn6f asm32.s:4719
 * Starts the target-approach attack: remembers the panel-choose callback, locks
 * onto the closest enemy, sets the attack timing and difficulty fields, starts
 * the approach attack, runs its movement logic and clears the AI script id. */
void begin_target_approach(AIData *aiData, BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars) {
    enum {
        FLAG_BOOST_MASK = 0x8000,
        BOOST_FRAMES = 0x3C,
        APPROACH_ATTACK_VARIANT = 2,
        APPROACH_ATTACK_BOOST = 0x14,
        APPROACH_TIMER = 0x15,
        APPROACH_SCRATCH_VALUE = 3,
        APPROACH_ATTACK_PARAM = 3,
        TARGET_APPROACH_ATTACK = 0xB
    };

    /* Callback for the panel-choose step (object_planPanelMove, Thumb bit set). */
    attackVars->PanelChooseCallback = A_object_planPanelMove + 1;

    /* Lock onto the closest enemy; the enemy side is the opposite of our alliance. */
    ClosestEnemy closest = find_closest_enemy(battleObj->Alliance ^ 1, battleObj);
    attackVars->TargetObjectPtr = closest.object;

    /* Base attack duration comes from a ROM table indexed by the AI version. */
    attackVars->AttackDuration = byte_810FD14[aiData->Version_16];

    /* Add extra frames if the object has the boost flag set. */
    if ((object_read_flags(battleObj) & FLAG_BOOST_MASK) != 0) {
        attackVars->AttackDuration += BOOST_FRAMES;
    }

    /* Difficulty, boost, timer and scratch fields. */
    attackVars->AttackVariant = APPROACH_ATTACK_VARIANT;
    attackVars->AttackBoost2 = APPROACH_ATTACK_BOOST;
    attackVars->TimerOrCycles = APPROACH_TIMER;
    attackVars->ScratchVarWord = APPROACH_SCRATCH_VALUE;
    attackVars->AiAttackParamWord = APPROACH_ATTACK_PARAM;

    /* Start the approach attack, then run the movement logic. */
    set_attack_zero(TARGET_APPROACH_ATTACK, battleObj);
    genericAI_movementRelated(battleObj, attackVars);

    /* Clear the script id on the AI state. */
    aiState->ScriptId = 0;
}

/* aiAttack_beginTargetApproach_810FF1C: thin adapter, all state is in registers. */
Next aiAttack_beginTargetApproach_810FF1C(void) {
    u32 saved_lr = LR;
    begin_target_approach(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_planPanelMove ── */
PanelPick_battle_pickRandomPanelFromOffsetList pick_random_panel_for_closest_enemy(BattleObject *object);
PanelPick_battle_pickRandomPanelIgnoringColumn pick_random_panel_ignoring_column(BattleObject *battle_object);
PanelPick_sub_8015C94 pick_panel_by_alliance(const u32 *param_table, BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

/* The destination panel, and the index checked while releasing the reservation. */
typedef struct {
    u32 panel_x, panel_y, checked_index;
} PanelMovePlan;

/* Reserves the object's current panel while the pickers look for a destination: first one for the
 * closest enemy, then a random one, then one by alliance. If all of them fail, the destination is
 * the object's own panel. The reservation is released before returning. */
static PanelMovePlan plan_panel_move(BattleObject *object, const u32 *alliance_panel_params) {
    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);

    PanelPick_battle_pickRandomPanelFromOffsetList near_enemy = pick_random_panel_for_closest_enemy(object);
    u32 chosen_x = near_enemy.x;
    u32 chosen_y = near_enemy.y;

    /* A panel X of 0 means the picker found no panel. */
    if (chosen_x == 0) {
        PanelPick_battle_pickRandomPanelIgnoringColumn random = pick_random_panel_ignoring_column(object);
        chosen_x = random.column;
        chosen_y = random.row;
    }
    if (chosen_x == 0) {
        PanelPick_sub_8015C94 by_alliance = pick_panel_by_alliance(alliance_panel_params, object);
        chosen_x = by_alliance.panel_x;
        chosen_y = by_alliance.panel_y;
    }
    if (chosen_x == 0) {
        chosen_x = object->PanelX;
        chosen_y = object->PanelY;
    }

    RemovePanelReserveOutcome released = release_panel_reservation(object->PanelX, object->PanelY, (uintptr_t)object);

    PanelMovePlan plan = {chosen_x, chosen_y, released.checkedIndex};
    return plan;
}

/* object_planPanelMove: battle object in, chosen panel out; the other registers are preserved */
Next object_planPanelMove(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    PanelMovePlan plan = plan_panel_move(G(BattleObject, R5), G(u32, A_byte_81100A0));
    R0 = plan.panel_x;
    R1 = plan.panel_y;
    R3 = plan.checked_index;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelForClosestEnemy_810FF9C ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PanelPick_battle_pickRandomPanelFromOffsetList pick_random_panel_from_offset_list_by_index(
    u32 originX, u32 originY, u32 requiredFlags, u32 forbiddenFlags, u32 listIndex,
    Rec_pick_random_panel_object *object, u32 alliance);

/* battle_pickRandomPanelForClosestEnemy_810FF9C: 0810FF9C-0810FFC4 THUMB, bn6f asm32.s:4791. Find the
 * nearest enemy of this battle object. If there is one, pick a random panel for it from the alliance-
 * dependent offset list, starting at this object's panel. */

enum {
    ENEMY_PANEL_OFFSET_LIST_INDEX = 0x2C /* panel offset list used for this pick */
};

/* Returns the picked panel. With no enemy, x is 0 and y is the second value the enemy search left,
 * which is passed on to the caller. */
PanelPick_battle_pickRandomPanelFromOffsetList pick_random_panel_for_closest_enemy(BattleObject *object) {
    /* Enemies are on the opposite alliance (alliance ^ 1). */
    ClosestEnemy enemy = find_closest_enemy(object->Alliance ^ 1, object);

    if (enemy.object == NULL) {
        PanelPick_battle_pickRandomPanelFromOffsetList none = {0, enemy.indexOrDistance, 0};
        return none;
    }

    u32 origin_x = object->PanelX;
    u32 origin_y = object->PanelY;
    PanelParamPair panel_flags = get_alliance_dependent_panel_param_args(enemy_panel_filters, object);

    /* The alliance is read after the call above. The pick is made for the enemy, with this object's alliance. */
    return pick_random_panel_from_offset_list_by_index(origin_x, origin_y, panel_flags.param, panel_flags.args,
                                                       ENEMY_PANEL_OFFSET_LIST_INDEX,
                                                       (Rec_pick_random_panel_object *)enemy.object, object->Alliance);
}

/* battle_pickRandomPanelForClosestEnemy_810FF9C(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_pickRandomPanelForClosestEnemy_810FF9C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    PanelPick_battle_pickRandomPanelFromOffsetList pick = pick_random_panel_for_closest_enemy(G(BattleObject, R5));
    R0 = pick.x;
    R1 = pick.y;
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelIgnoringColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
typedef struct {
    BattleObject *object;
    u32 leftover;
} call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_pickRandomPanelIgnoringColumn;
/* generated wrapper: battleObject_findClosestEnemyBattleObject_80103F8 calls its typed function find_closest_enemy directly (C values, no guest registers) */
static inline call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_pickRandomPanelIgnoringColumn
call_battleObject_findClosestEnemyBattleObject_80103F8_battle_pickRandomPanelIgnoringColumn(u32 alliance,
                                                                                            BattleObject *self) {
    ClosestEnemy result = find_closest_enemy(alliance, self);
    return (call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_pickRandomPanelIgnoringColumn){
        result.object, result.indexOrDistance};
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelIgnoringColumn;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelIgnoringColumn
call_GetAllianceDependentPanelParamArgs_battle_pickRandomPanelIgnoringColumn(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelIgnoringColumn){result.param,
                                                                                                 result.args};
}

s32 scan_panels_filtered(u32 ignore_row, u32 param_a, u32 param_b, u8 *panel_list);
typedef struct {
    u32 result;
    u32 value;
} call_object_getPanelsIgnoreColumnFiltered_result;
/* generated wrapper: object_getPanelsIgnoreColumnFiltered calls its typed function scan_panels_filtered directly (C values, no guest registers) */
static inline call_object_getPanelsIgnoreColumnFiltered_result call_object_getPanelsIgnoreColumnFiltered(
    u32 ignore_row, u32 param_a, u32 param_b, u8 *panel_list) {
    s32 result = scan_panels_filtered(ignore_row, param_a, param_b, panel_list);
    return (call_object_getPanelsIgnoreColumnFiltered_result){result, 3 + 1};
}

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_battle_pickRandomPanelIgnoringColumn(void) {
    return step_positive_rng().value;
}

/* A panel list entry is packed as column | row << 4. */
enum { PANEL_COLUMN_MASK = 7, PANEL_ROW_SHIFT = 4 };

/* Pick one panel from the column-filtered panel list searched with the closest enemy's row.
 * Returns the panel's column and row. With no enemy or no panel the column is 0 and the
 * row holds whatever value the last search left behind. */

enum { PANEL_LIST_SIZE_battle_pickRandomPanelIgnoringColumn = 0x2c }; /* bytes the original keeps on the stack for it */

PanelPick_battle_pickRandomPanelIgnoringColumn pick_random_panel_ignoring_column(BattleObject *battle_object) {
    _Alignas(u32) u8 panel_buf[PANEL_LIST_SIZE_battle_pickRandomPanelIgnoringColumn];
    /* Find the closest battle object of the opposing alliance. */
    u32 enemy_alliance = battle_object->Alliance ^ 1;
    call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_pickRandomPanelIgnoringColumn enemy =
        call_battleObject_findClosestEnemyBattleObject_80103F8_battle_pickRandomPanelIgnoringColumn(enemy_alliance,
                                                                                                    battle_object);
    if (enemy.object == NULL) {
        return (PanelPick_battle_pickRandomPanelIgnoringColumn){0, enemy.leftover};
    }

    /* Fetch the panel-list parameters for this object and collect the panels into panel_buf. */
    u32 enemy_row = enemy.object->PanelY;
    call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelIgnoringColumn params =
        call_GetAllianceDependentPanelParamArgs_battle_pickRandomPanelIgnoringColumn(A_byte_81100A0, battle_object);
    call_object_getPanelsIgnoreColumnFiltered_result panels =
        call_object_getPanelsIgnoreColumnFiltered(enemy_row, params.param, params.args, panel_buf);
    u32 panel_count = panels.result;
    if (panel_count == 0) {
        return (PanelPick_battle_pickRandomPanelIgnoringColumn){0, panels.value};
    }

    /* Choose a random index into the list. BIOS Div's remainder has the sign of the
     * dividend, the same as C's % on signed values. */
    u32 rng = call_GetPositiveSignedRNG_battle_pickRandomPanelIgnoringColumn();
    s32 index = (s32)rng % (s32)panel_count;
    u32 entry = panel_buf[index];
    return (PanelPick_battle_pickRandomPanelIgnoringColumn){entry & PANEL_COLUMN_MASK, entry >> PANEL_ROW_SHIFT};
}

/* battle_pickRandomPanelIgnoringColumn: 0810FFC4-08110000 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r0 r1 r5
 *   clobbers (unused by callers): nz c v r2 r3 lr
 *   preserved: r4 r5 r6 r7 */
Next battle_pickRandomPanelIgnoringColumn(void) {
    /* register form: the callee fills a stack buffer whose guest address it is given. The buffer
     * sits where the original puts it: below the 0x14 bytes it pushes and the 0x18 it reserves. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    PanelPick_battle_pickRandomPanelIgnoringColumn pick = pick_random_panel_ignoring_column(G(BattleObject, saved_r5));
    /* Keep r4-r7 as they were on entry, as the original's pop does. */
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R0 = pick.column, R1 = pick.row;
    RETURN_TO_CALLER();
}

/* ── battle_pickPanelByAllianceEffect ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* Pick a battle panel for the object's side: choose the panel filter parameters
 * from the table according to its alliance, then pick a random other panel that
 * matches them. */
PanelPick_sub_8015C94 pick_panel_by_alliance(const u32 *param_table, BattleObject *object) {
    PanelParamPair filter = get_alliance_dependent_panel_param_args(param_table, object);

    return pick_random_other_panel_sub_8015C94(filter.param, filter.args, object);
}

/* battle_pickPanelByAllianceEffect(R5 = battle object) -> R0 = panel x, R1 = panel y */
Next battle_pickPanelByAllianceEffect(void) {
    PanelPick_sub_8015C94 pick = pick_panel_by_alliance(G(u32, A_byte_81100A0), G(BattleObject, R5));
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelFromOffsetListByIndex ── */
PanelPick_battle_pickRandomPanelFromOffsetList pick_random_panel_battle_pickRandomPanelFromOffsetList(
    u32 originX, u32 originY, u32 requiredFlags, u32 forbiddenFlags, u32 offsetList,
    Rec_pick_random_panel_object *object, u32 alliance);

/* Pick a random battle panel using offset list number `listIndex` from
 * PanelOffsetListsPointerTable. The origin, panel flag masks, object and
 * alliance go straight through to the offset list picker, whose chosen panel
 * and candidate count are this function's result. */
PanelPick_battle_pickRandomPanelFromOffsetList pick_random_panel_from_offset_list_by_index(
    u32 originX, u32 originY, u32 requiredFlags, u32 forbiddenFlags, u32 listIndex,
    Rec_pick_random_panel_object *object, u32 alliance) {
    /* The picker takes the list as its address. */
    u32 offsetList = (uintptr_t)PanelOffsetListsPointerTable[listIndex];

    return pick_random_panel_battle_pickRandomPanelFromOffsetList(originX, originY, requiredFlags, forbiddenFlags,
                                                                  offsetList, object, alliance);
}

Next battle_pickRandomPanelFromOffsetListByIndex(void) {
    PanelPick_battle_pickRandomPanelFromOffsetList pick =
        pick_random_panel_from_offset_list_by_index(R0, R1, R2, R3, R4, G(Rec_pick_random_panel_object, R5), R6);
    R0 = pick.x;
    R1 = pick.y;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelFromOffsetList ── */
u32 alliance_direction_offset(u32 alliance);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PositiveRngResult step_positive_rng(void);

enum {
    OFFSET_LIST_CANDIDATES = 28, /* what the original has room for */
    OFFSET_LIST_ROW_SHIFT = 4,
    OFFSET_LIST_COLUMN_MASK = 7,
    OFFSET_LIST_END = 0x7F
};

/* A step from one panel to another; the column counts in the direction that the object faces. */
typedef struct {
    s8 Columns, Rows;
} PanelStep;

/* Take each step of the list from the origin panel, keep the panels that pass the filter and do
 * not lie on the object's own row, and pick one of them at random. The list is given by its
 * address and ends with 0x7F. */
PanelPick_battle_pickRandomPanelFromOffsetList pick_random_panel_battle_pickRandomPanelFromOffsetList(
    u32 originX, u32 originY, u32 requiredFlags, u32 forbiddenFlags, u32 offsetList,
    Rec_pick_random_panel_object *object, u32 alliance) {
    u8 candidates[OFFSET_LIST_CANDIDATES];
    s32 backwards = alliance_direction_offset(alliance);
    PanelPick_battle_pickRandomPanelFromOffsetList pick = {0, originY, 0};
    u32 checked_index;

    for (const PanelStep *step = (const PanelStep *)(uintptr_t)offsetList; step->Columns != OFFSET_LIST_END; step++) {
        u32 x = originX - step->Columns * backwards;
        u32 y = originY + step->Rows;
        PanelTest test = test_panel_with_checked_index(x, y, requiredFlags, forbiddenFlags, &checked_index);
        if (test.check.result == 0) {
            pick.y = test.check.panel_aux;
        } else if (y == object->PanelY) {
            pick.y = y;
        } else {
            candidates[pick.count++] = x | (y << OFFSET_LIST_ROW_SHIFT);
        }
    }
    if (pick.count != 0) {
        u32 panel = candidates[bios_divide(step_positive_rng().value, pick.count).remainder];
        pick.x = panel & OFFSET_LIST_COLUMN_MASK;
        pick.y = panel >> OFFSET_LIST_ROW_SHIFT;
    }
    return pick;
}

/* battle_pickRandomPanelFromOffsetList(r0 = origin X, r1 = origin Y, r2/r3 = panel flags,
 * r4 = offset list, r5 = object, r6 = alliance) -> r0 = X, r1 = Y, r2 = candidate count, flags */
Next battle_pickRandomPanelFromOffsetList(void) {
    PanelPick_battle_pickRandomPanelFromOffsetList pick = pick_random_panel_battle_pickRandomPanelFromOffsetList(
        R0, R1, R2, R3, R4, G(Rec_pick_random_panel_object, R5), R6);
    R0 = pick.x;
    R1 = pick.y;
    R2 = pick.count;
    SET_FLAGS_ADD(pick.count, 0);
    RETURN_TO_CALLER();
}

/* ── battle_initCloneChild ── */
LinkedChild2ESpawn spawn_linked_child_battle_spawnLinkedChild2E(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

enum {
    CLONE_FLAG_VAR = 29,     /* extra var byte cleared on setup */
    CLONE_VERSION_VAR = 30,  /* extra var byte holding the AI data version */
    CHILD_SPAWN_Y_ARG = 0x65 /* second spawn argument of the linked child */
};

/* battle_initCloneChild: sets up a clone object's extra vars and spawn fields
 * from its panel position and AI data, then spawns the linked child and keeps
 * the child's pointer in ExtraWord68.
 * spawnZ and spawnParams are the caller's values, passed through to the spawn call.
 * Returns what the spawn leaves besides the child (Z coordinate, or pool end if full). */
static u32 init_clone_child(BattleObject *obj, u32 spawnZ, u32 spawnParams) {
    u32 panelX, panelY, aiVersion;
    LinkedChild2ESpawn spawn;

    /* Clear the extra vars and the clone's flag byte. */
    obj->ExtraWord60 = 0;
    obj->ExtraWord70 = 0;
    obj->ExtraVars[CLONE_FLAG_VAR] = 0;

    /* Copy the panel position into the clone's own fields. Read both first. */
    panelX = obj->PanelX;
    panelY = obj->PanelY;
    obj->ExtraByte64 = panelX;
    obj->ExtraByte65 = panelY;
    obj->ExtraByte66 = 0;

    /* Keep the AI data version. */
    aiVersion = obj->AIDataPtr->Version_16;
    obj->ExtraVars[CLONE_VERSION_VAR] = aiVersion;

    /* Spawn the linked child and remember it. */
    spawn = spawn_linked_child_battle_spawnLinkedChild2E(aiVersion, CHILD_SPAWN_Y_ARG, spawnZ, spawnParams, obj);
    obj->ExtraWord68 = (uintptr_t)spawn.child;
    return spawn.z_or_pool_end;
}

/* Thin adapter: the object is in r5, the spawn arguments are in r3 and r4. */
Next battle_initCloneChild(void) {
    u32 saved_r5 = R5;
    R3 = init_clone_child(G(BattleObject, R5), R3, R4);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_setFieldHitFlag ── */
/* Field-hit flag: on a battle object whose extra word at 0x60 is zero, look up
 * a halfword of its collision data at the offset the table gives for its hit
 * type. If that halfword is nonzero, set the object's field-hit flag to 1.
 * Returns the collision data address when the flag is not set, 1 when it is
 * set, and the passed-in value when the object has extra vars. */
enum {
    EXTRA_VAR_FIELD_HIT_FLAG = 29, /* set to 1 when a field hit is found */
    EXTRA_VAR_HIT_TYPE = 30,       /* index into the hit-offset table */
};

u32 set_field_hit_flag(BattleObject *obj, u32 unchanged_result) {
    if (obj->ExtraWord60 != 0) {
        return unchanged_result;
    }

    u32 hit_type = obj->ExtraVars[EXTRA_VAR_HIT_TYPE];
    /* Table of byte offsets into the collision data, indexed by hit type. */
    u32 hit_offset = byte_8110108[hit_type];
    CollisionData *collision_data = obj->CollisionDataPtr;
    const u16 *collision_halfwords = (const u16 *)collision_data;

    if (collision_halfwords[hit_offset / sizeof(u16)] == 0) {
        return (uintptr_t)collision_data;
    }

    obj->ExtraVars[EXTRA_VAR_FIELD_HIT_FLAG] = 1;
    return 1;
}

/* battle_setFieldHitFlag(r5 = battle object) -> r1; r5 is preserved. */
Next battle_setFieldHitFlag(void) {
    R1 = set_field_hit_flag(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffect15AtPanel_811013C ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum { PANEL_HIGHLIGHT_EFFECT_PARAM = 0x15 };

/* Spawn the panel effect at the given panel and height, oriented according to
 * the object's alliance and facing. */
void spawn_panel_highlight(u32 column, u32 row, u32 z, BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 directionFlip = object->DirectionFlip;
    u32 facing = (alliance ^ directionFlip) << 8;

    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(column, row);

    spawn_effect_object_0(position.x, position.y, z, PANEL_HIGHLIGHT_EFFECT_PARAM | facing);
}

Next battle_spawnEffect15AtPanel_811013C(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    spawn_panel_highlight(R0, R1, R2, G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectAtPanelFlipped_811016C ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_EFFECT_ID_battle_spawnEffectAtPanelFlipped_811016C = 0x14 /* effect spawned on the panel */
};

/* Spawn the effect at a panel's screen position, flipped when the object's alliance and
 * direction flip differ. Returns the height the effect was spawned at. */
u32 spawn_effect_at_panel_flipped(u32 column, u32 row, u32 height, BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 directionFlip = object->DirectionFlip;
    u32 params = PANEL_EFFECT_ID_battle_spawnEffectAtPanelFlipped_811016C | ((alliance ^ directionFlip) << 8);

    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(column, row);

    spawn_effect_object_0(position.x, position.y, height, params);
    return height;
}

Next battle_spawnEffectAtPanelFlipped_811016C(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    spawn_effect_at_panel_flipped(R0, R1, R2, G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── dead_811019C ── */
/*
 * dead_811019C: Scans up to four entries in a battle object table, skips empty or excluded entries, keeps
 * objects that have flag 0x800 set and a qualifying type, and returns the one with the best position score, or
 * 0 if none qualify.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811019C-0811020E
 * THUMB, bn6f asm32.s:5134). Contract: inputs r0 r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_811019C_typed) */
static Next L_dead_811019C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
    /* 0811019C: push {r4-r7, lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0811019E: sub sp, #8 */
    SP = SP - 8;
    /* 081101A0: ldrb r1, [r5, #0x12] */
    r1 = LD8(r5 + 0x12);
    /* 081101A2: str r1, [sp, #0] */
    ST32(SP, r1);
    /* 081101A4: ldrb r1, [r5, #0x13] */
    r1 = LD8(r5 + 0x13);
    /* 081101A6: str r1, [sp, #4] */
    ST32(SP + 4, r1);
    /* 081101A8: mov r6, r10 */
    r6 = r10;
    /* 081101AA: ldr r6, [r6, #0x18] */
    r6 = LD32(r6 + 0x18);
    /* 081101AC: mov r1, #0x10 */
    r1 = 0x10;
    /* 081101AE: mul r0, r1 */
    r0 = r0 * r1;
    /* 081101B0: add r0, #0xd0 */
    r0 = r0 + 0xD0;
    /* 081101B2: add r6, r6, r0 */
    r6 = r6 + r0;
    /* 081101B4: mov r4, #4 */
    r4 = 4;
    /* 081101B6: mov r7, #0 */
    r7 = 0;
L_081101B8:;
    /* 081101B8: ldr r5, [r6, #0] */
    r5 = LD32(r6);
    /* 081101BA: tst r5, r5 */
    if ((r5 & r5) == 0) {
        goto L_08110202;
    }
    /* 081101BC: beq loc_8110202 */
    /* 081101BE: ldrb r0, [r5, #8] */
    r0 = LD8(r5 + 8);
    /* 081101C0: cmp r0, #8 */
    if (r0 == 8) {
        goto L_08110202;
    }
    /* 081101C2: beq loc_8110202 */
    /* 081101C4: ldrh r0, [r5, #0x28] */
    r0 = LD16(r5 + 0x28);
    /* 081101C6: bl unpackVerActorTyAndAIIdx_800F29C */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7, R10) LR = (u32)0x81101CA | 1u;
        CALL_LEAF(unpackVerActorTyAndAIIdx_800F29C, 0x81101CA);
        SYNC_CHECK(0x81101CA, R3, R4, R5, R6, R7, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x81101CA);
    }
    /* 081101CA: cmp r0, #2 */
    nz = SUBS(r0, 2);
    /* 081101CC: beq loc_81101D6 */
    if (COND_EQ) {
        goto L_081101D6;
    }
    /* 081101CE: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 081101D0: beq loc_81101D6 */
    if (COND_EQ) {
        goto L_081101D6;
    }
    /* 081101D2: cmp r0, #1 */
    nz = SUBS(r0, 1);
    /* 081101D4: bne loc_8110202 */
    if (COND_NE) {
        goto L_08110202;
    }
L_081101D6:;
    /* 081101D6: bl object_getFlag */
    {
        R5 = r5;
        SYNC_SNAP(R3, R4, R6, R7, R10) LR = (u32)0x81101DA | 1u;
        CALL_LEAF(object_getFlag, 0x81101DA);
        SYNC_CHECK(0x81101DA, R3, R4, R6, R7, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x81101DA);
    }
    /* 081101DA: ldr r1, off_811028C // =0x800 */
    r1 = 0x800;
    /* 081101DC: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_08110202;
    }
    /* 081101DE: beq loc_8110202 */
    /* 081101E0: ldrb r0, [r5, #0x12] */
    r0 = LD8(r5 + 0x12);
    /* 081101E2: ldrb r1, [r5, #0x13] */
    r1 = LD8(r5 + 0x13);
    /* 081101E4: add r3, sp, #0 */
    r3 = SP;
    /* 081101E6: bl battle_squaredDistanceToPoint_811020E */
    {
        R0 = r0;
        R1 = r1;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x81101EA | 1u;
        CALL_LEAF(battle_squaredDistanceToPoint_811020E, 0x81101EA);
        SYNC_CHECK(0x81101EA, R4, R5, R6, R7, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x81101EA);
    }
    /* 081101EA: cmp r7, #0 */
    if (r7 == 0) {
        goto L_08110200;
    }
    /* 081101EC: beq loc_8110200 */
    /* 081101EE: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 081101F0: ldrb r0, [r7, #0x12] */
    r0 = LD8(r7 + 0x12);
    /* 081101F2: ldrb r1, [r7, #0x13] */
    r1 = LD8(r7 + 0x13);
    /* 081101F4: add r3, sp, #4 */
    r3 = SP + 4;
    /* 081101F6: bl battle_squaredDistanceToPoint_811020E */
    {
        R0 = r0;
        R1 = r1;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x81101FA | 1u;
        CALL_LEAF(battle_squaredDistanceToPoint_811020E, 0x81101FA);
        SYNC_CHECK(0x81101FA, R4, R5, R6, R7, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x81101FA);
    }
    /* 081101FA: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 081101FC: cmp r0, r1 */
    if ((s32)r0 <= (s32)r1) {
        goto L_08110202;
    }
    /* 081101FE: ble loc_8110202 */
L_08110200:;
    /* 08110200: add r7, r5, #0 */
    r7 = r5;
L_08110202:;
    /* 08110202: add r6, #4 */
    r6 = r6 + 4;
    /* 08110204: sub r4, #1 */
    {
        u32 a = r4, b = 1;
        r4 = a - b;
        if (a != b) {
            goto L_081101B8;
        }
    }
    /* 08110206: bne loc_81101B8 */
    /* 08110208: add r0, r7, #0 */
    r0 = r7;
    /* 0811020A: add sp, #8 */
    SP = SP + 8;
    /* 0811020C: pop {r4-r7, pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void dead_811019C_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_dead_811019C);
    LR = return_address;
}

/*
 * dead_811019C(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_811019C(void) {
    dead_811019C_typed(R0, R5);
    return DONE;
}

/* ── battle_squaredDistanceToPoint_811020E ── */
/*
 * battle_squaredDistanceToPoint_811020E: Proposed name: battle_squaredDistanceToPoint_811020E. Returns the squared distance between a
 * point and a stored target position
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811020E-08110222
 * THUMB, bn6f asm32.s:5197). Contract: inputs r0 r1 r3 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811020E_typed) */
static Next L_battle_squaredDistanceToPoint_811020E(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 0811020E: ldr r2, [r3, #0] */
    r2 = LD32(r3);
    /* 08110210: sub r0, r2, r0 */
    r0 = r2 - r0;
    /* 08110212: add r2, r0, #0 */
    r2 = r0;
    /* 08110214: mul r0, r2 */
    r0 = r0 * r2;
    /* 08110216: ldr r2, [r3, #4] */
    r2 = LD32(r3 + 4);
    /* 08110218: sub r1, r2, r1 */
    r1 = r2 - r1;
    /* 0811021A: add r2, r1, #0 */
    r2 = r1;
    /* 0811021C: mul r1, r2 */
    r1 = r1 * r2;
    /* 0811021E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08110220: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r3, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_811020E_typed(u32 a0, u32 a1, u32 a3) {
    R0 = a0;
    R1 = a1;
    R3 = a3;
    u32 return_address = LR;
    run(L_battle_squaredDistanceToPoint_811020E);
    LR = return_address;
    return R0;
}

/*
 * battle_squaredDistanceToPoint_811020E(r0 = a0, r1 = a1, r3 = a3) -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_squaredDistanceToPoint_811020E(void) {
    R0 = sub_811020E_typed(R0, R1, R3);
    return DONE;
}

/* ── battle_spawnEffectOnOwnPanel_8110222 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    EFFECT_SPAWN_HEIGHT = 0,
};

/* Spawn the hit/effect object for a battle object: centered on its panel,
 * with the alliance and direction-flip bits and the caller's low bits
 * packed into the spawn parameters. */
void spawn_effect_on_object(BattleObject *object, u32 caller_params) {
    u32 alliance = object->Alliance;
    u32 direction_flip = object->DirectionFlip;
    u32 side_bits = (alliance ^ direction_flip) << 8;

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;

    /* Pixel center of the panel. */
    PanelPos_object_getCoordinatesForPanels center = panel_to_screen_coords(panel_x, panel_y);

    spawn_effect_object_0(center.x, center.y, EFFECT_SPAWN_HEIGHT, side_bits | caller_params);
}

/* battle_spawnEffectOnOwnPanel_8110222(r0 = caller's parameter bits, r5 = battle object) */
Next battle_spawnEffectOnOwnPanel_8110222(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_effect_on_object(G(BattleObject, R5), R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_setStaminaDamageCounterDisabler ── */
static void set_stamina_damage_counter_disabler(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u8 version = ai_data->Version_16;
    u8 disabler = byte_810FD20[version];
    battle_object->StaminaDamageCounterDisabler = disabler;
}

/* r4-r7 and lr are preserved; no flags are set. */
Next battle_setStaminaDamageCounterDisabler(void) {
    set_stamina_damage_counter_disabler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
