/*
 * battle/chips/twin_leaders.c
 * The TwinLdrs program advance with its two navis.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x20_80BD388 ── */
/* the handlers of off_80BD3A0 (typed functions, called directly) */
void init_object_from_param1_table(BattleObject *self);
void dispatch_cur_action_by_param1(BattleObject *object, u32 spawn_y, u32 spawn_z);
void destroy_battle_object_battleObject_runTeardownAndFree_80BD984(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of a type 1 object: dispatch on its current state
 * (init, battle phase, or the third state handler), then animate its sprite.
 * What the phases spawn takes its coordinates from leftovers of the caller. */
static void update_type1_object_0x20(BattleObject *object, u32 spawn_y, u32 spawn_z) {
    /* CurState is already a byte offset into the pointer table (0, 4, 8). */
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_from_param1_table(object);
        break;
    case CUR_STATE_UPDATE:
        dispatch_cur_action_by_param1(object, spawn_y, spawn_z);
        break;
    case CUR_STATE_DESTROY:
        destroy_battle_object_battleObject_runTeardownAndFree_80BD984(object);
        break;
    default: /* out of domain: the index is past the table or between its entries */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t1_0x20_80BD388(battle object); the object stays in place for the caller. */
Next t1_0x20_80BD388(void) {
    u32 object = R5;
    update_type1_object_0x20(G(BattleObject, object), R2, R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectFromParam1Table ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
FrontDirection front_direction_of(BattleObject *obj);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
SpawnHelperRest run_spawn_helper(u32 group, u32 kind, u32 spawn_arg, BattleObject *owner);
PanelChildSpawn_80BD9A2 spawn_child_on_panel_80BD9A2(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                                     BattleObject *parent, u32 damage, u8 *linkedFlag);
void dispatch_cur_action_by_param1(BattleObject *object, u32 spawn_y, u32 spawn_z);

enum {
    TEAM_SPRITE_COMPRESSED = 0x80, /* bit of the table's sprite category: unpack the sprite first */
    TEAM_SPRITE_FLAGS = 0x80,
    TEAM_PARTNER_PARAMS = 1,
};

/* Load the sprite of the table entry and start its first animation. */
static void load_team_sprite(BattleObject *object, const Rec_byte_80BD464 *entry) {
    ObjectHeader *header = (ObjectHeader *)object;
    u32 category = entry->unk_00 & ~TEAM_SPRITE_COMPRESSED;
    if (entry->unk_00 & TEAM_SPRITE_COMPRESSED) {
        sprite_decompress_temp(category, entry->unk_01);
    }
    load_object_sprite_sprite_load(TEAM_SPRITE_FLAGS, category, entry->unk_01, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* so that animation 0 starts afresh */
}

/* Stand where the related object is, moved by the entry's offsets; the velocity words keep that place. */
static void place_beside_related_object(BattleObject *object, const Rec_byte_80BD464 *entry) {
    s32 front = front_direction_of(object).facing_multiplier;
    BattleObject *related = object->RelatedObject1Ptr;
    u32 x = related->XCoord + ((entry->unk_04 * front) << 16);
    u32 y = related->YCoord + (entry->unk_05 << 16);
    u32 z = related->ZCoord;
    object->XCoord = x;
    object->YCoord = y;
    object->ZCoord = z;
    object->XVelocity = x;
    object->YVelocity = y;
    object->ZVelocity = z;
    u32 row_magnitude;
    update_object_panels_with_row_magnitude(object, &row_magnitude);
    object->ZCoord = 0;
}

/* Initialize one of two objects that attack together from its entry (Param1) of byte_80BD464, then run its first
 * update. The first of the two also spawns the other, and each keeps the other's address in ExtraWord64. */
void init_object_from_param1_table(BattleObject *self) {
    const Rec_byte_80BD464 *entry = &byte_80BD464[self->Param1];
    self->NameID = entry->unk_02;
    load_team_sprite(self, entry);
    place_beside_related_object(self, entry);
    self->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_flip_sprite_setFlip(read_object_flip(self).flipped, (uintptr_t)self);

    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(self->NameID);
    SpawnHelperRest helper = run_spawn_helper(actor.actor_type, actor.ai_index, 1, self);
    if (self->Param1 == 0) {
        /* the partner's height is what the spawn helper left: the original sets none */
        BattleObject *partner =
            spawn_child_on_panel_80BD9A2(self->PanelX, self->PanelY, self->Element, helper.third, TEAM_PARTNER_PARAMS,
                                         self->RelatedObject1Ptr, self->DamageAndStaminaDamageCounterDisabler, NULL)
                .object;
        partner->ExtraWord64 = (uintptr_t)self;
        self->ExtraWord64 = (uintptr_t)partner;
    }

    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    dispatch_cur_action_by_param1(self, 0, 0);
}

/* battle_initObjectFromParam1Table(r5 = object) */
Next battle_initObjectFromParam1Table(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_object_from_param1_table(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchCurPhaseByParam1 ── */
void update_blink_out_phase(BattleObject *object, u32 sound_param);
u32 run_cur_phase(BattleObject *object, u32 object_addr, u32 entry_arg2, u32 entry_arg3);
void run_object_phase(BattleObject *object);
void tick_despawn_phase(BattleObject *obj);
void dispatch_battle_phase_battle_dispatchCurPhase(BattleObject *battleObject, u32 soundArg);
void update_object_phase_and_state(BattleObject *object, u32 spawn_y, u32 spawn_z);

/* CurAction values (byte offsets into the two handler tables) */
enum {
    TEAM_LEAD_BLINK_OUT = 0, /* Param1 is 0 */
    TEAM_LEAD_ATTACK = 4,
    TEAM_LEAD_MOVE = 8,
    TEAM_LEAD_LEAVE = 0xC,
    TEAM_PARTNER_START = 0, /* Param1 is not 0 */
    TEAM_PARTNER_ATTACK = 4,
    TEAM_PARTNER_LEAVE = 8,
};

/* Runs the current action of one of two objects that attack together; Param1 tells which one it is. Some
 * actions spawn an attack and hand on the spawn values, which are leftovers of the caller. */
void dispatch_cur_action_by_param1(BattleObject *object, u32 spawn_y, u32 spawn_z) {
    if (object->Param1 == 0) {
        switch (object->CurAction) {
        case TEAM_LEAD_BLINK_OUT:
            update_blink_out_phase(object, 0);
            break;
        case TEAM_LEAD_ATTACK:
            run_cur_phase(object, 0, spawn_y, spawn_z);
            break;
        case TEAM_LEAD_MOVE:
            run_object_phase(object);
            break;
        case TEAM_LEAD_LEAVE:
            tick_despawn_phase(object);
            break;
        default: /* past the handler table */
            break;
        }
        return;
    }
    switch (object->CurAction) {
    case TEAM_PARTNER_START:
        dispatch_battle_phase_battle_dispatchCurPhase(object, 0);
        break;
    case TEAM_PARTNER_ATTACK:
        update_object_phase_and_state(object, spawn_y, spawn_z);
        break;
    case TEAM_PARTNER_LEAVE:
        tick_despawn_phase(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_dispatchCurPhaseByParam1(r5 = battle object) */
Next battle_dispatchCurPhaseByParam1(void) {
    u32 saved_r4 = R4;
    dispatch_cur_action_by_param1(G(BattleObject, R5), R2, R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseWithColorShader_80BD4BC ── */
/* the handlers of off_80BD4D4 (typed functions, called directly) */
void blink_out(BattleObject *object, u32 sound_param);
void step_forward_or_fall(BattleObject *obj);
void apply_param4_color_shader(BattleObject *obj, ObjectHeader *obj_addr);

/* Selectors of off_80BD4D4 (a byte offset; the ROM words, in order: 0x080bd4dd, 0x080bd539). */
enum {
    RUN_BATTLE_BLINK_OUT_HANDLER = 0,
    RUN_OBJECT_STEP_FORWARD_OR_FALL = 4,
};

/* Run the object's current blink-out phase, then apply its color shader.
 * Phases (CurPhase is a byte offset into the table):
 *   0: battle_blinkOutHandler
 *   4: object_stepForwardOrFall */
void update_blink_out_phase(BattleObject *object, u32 sound_param) {
    switch (object->CurPhase) {
    case RUN_BATTLE_BLINK_OUT_HANDLER:
        blink_out(object, sound_param);
        break;
    case RUN_OBJECT_STEP_FORWARD_OR_FALL:
        step_forward_or_fall(object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
    apply_param4_color_shader(object, (ObjectHeader *)object);
}

/* battleObject_tickPhaseWithColorShader_80BD4BC(r5 = battle object, r2 = sound parameter of the blink-out handler) */
Next battleObject_tickPhaseWithColorShader_80BD4BC(void) {
    update_blink_out_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_blinkOutHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_battle_blinkOutHandler(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    BLINK_WHITE_SHADER = 0x7FFF, /* colour shader applied while blinking out */
    BLINK_SOUND_battle_blinkOutHandler = 0x94,
    BLINK_DURATION = 0x1F,                           /* length of the countdown */
    BLINK_COUNTDOWN_STEP_battle_blinkOutHandler = 2, /* taken off the countdown each frame */
    BLINK_NEXT_PHASE_battle_blinkOutHandler = 4
};

/* Battle object "blink out": flash the sprite white, flicker it every other frame
 * until the countdown runs out, then leave it visible and move to the next phase. */
void blink_out(BattleObject *object, u32 sound_param) {
    if (object->PhaseInitialized == 0) {
        /* first frame: start the effect */
        call_sprite_setColorShader_battle_blinkOutHandler(BLINK_WHITE_SHADER, (ObjectHeader *)object);
        object->Param4 = BLINK_DURATION;
        play_sound_effect(BLINK_SOUND_battle_blinkOutHandler, sound_param);
        object->Timer = 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* show the sprite, then hide it again on odd frames */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    u32 timer = object->Timer + 1;
    object->Timer = timer;
    if (timer & 1) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    s32 remaining = object->Param4 - BLINK_COUNTDOWN_STEP_battle_blinkOutHandler;
    object->Param4 = remaining;

    if (remaining <= 0) {
        /* done: leave the sprite visible and advance the phase */
        object->Flags |= OBJECT_FLAG_VISIBLE;
        object->Param4 = 0;
        object->CurPhaseAndPhaseInitialized = BLINK_NEXT_PHASE_battle_blinkOutHandler;
    }
}

/* battle_blinkOutHandler(r5 = battle object, r2 = passed on to PlaySoundEffect) */
Next battle_blinkOutHandler(void) {
    blink_out(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_stepForwardOrFall ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_current_panel_solid(BattleObject *obj);
/* generated wrapper: object_isCurrentPanelSolid calls its typed function check_current_panel_solid directly (C values, no guest registers) */
static inline u32 call_object_isCurrentPanelSolid_object_stepForwardOrFall(BattleObject *obj) {
    return check_current_panel_solid(obj);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_stepForwardOrFall(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum {
    STEP_DELAY_FRAMES = 0x1E,
    STEP_ACTION_ADVANCE = 4,
    STEP_ACTION_FALL = 0xC,
    STEP_TARGET_ROW = 1,
};

/* ExtraVars layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u32 unk_0C;
} StepForwardExtraVars;

/* Wait 30 frames, then either make the object fall (the panel under it is no
 * longer solid) or send it one panel forward. */
void step_forward_or_fall(BattleObject *object) {
    /* The exported signature takes the object as a number (other code calls it
     * that way), so it has to be turned into a BattleObject pointer here. */

    /* First frame: start the delay. */
    if (object->PhaseInitialized == 0) {
        object->Timer = STEP_DELAY_FRAMES;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Count down and keep waiting while time remains. */
    s32 time_left = object->Timer - 1;
    object->Timer = time_left;
    if (time_left > 0) {
        return;
    }

    if (call_object_isCurrentPanelSolid_object_stepForwardOrFall(object) == 0) {
        object->CurAction = STEP_ACTION_FALL;
        object->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    /* Target the column in front, always in row 1. */
    u32 front_direction = call_object_getFrontDirection_object_stepForwardOrFall(object);
    object->FuturePanelX = front_direction + object->PanelX;
    object->FuturePanelY = STEP_TARGET_ROW;
    ((StepForwardExtraVars *)object->ExtraVars)->unk_0C = 1;
    object->Param3 = 0;
    object->CurAction = STEP_ACTION_ADVANCE;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* object_stepForwardOrFall(r5 = battle object) */
Next object_stepForwardOrFall(void) {
    step_forward_or_fall(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_runCurPhase ── */
FindPanelResult_ai_findPanelInColumn find_panel_in_column(BattleObject *obj);
u32 illusion_appear_phase(BattleObject *obj);
TeleportPhaseResult phase_teleport_behind_target(BattleObject *obj_addr, BattleObject *obj);
u32 front_panel_attack_phase(u32 r1, u32 r2, u32 r3, BattleObject *obj);

/* Byte offsets into the phase handler jump table */
enum {
    PHASE_FIND_PANEL_IN_COLUMN = 0x0,
    PHASE_ILLUSION_APPEAR = 0x4,
    PHASE_TELEPORT_BEHIND_TARGET = 0x8,
    PHASE_FRONT_PANEL_ATTACK = 0xC
};

/* Run the handler for the battle object's current phase (find panel in column,
 * illusion appear, teleport behind target, front panel attack).
 * Returns the battle object's address as the handler leaves it. */
u32 run_cur_phase(BattleObject *object, u32 object_addr, u32 entry_arg2, u32 entry_arg3) {
    u32 phase = object->CurPhase;
    u32 handler = off_80BD598[phase / sizeof(*off_80BD598)]; /* Phase handler jump table */

    switch (phase) {
    case PHASE_FIND_PANEL_IN_COLUMN:
        find_panel_in_column(object);
        break;
    case PHASE_ILLUSION_APPEAR:
        illusion_appear_phase(object);
        break;
    case PHASE_TELEPORT_BEHIND_TARGET:
        return phase_teleport_behind_target(object, object).battle_object;
    case PHASE_FRONT_PANEL_ATTACK:
        /* this handler also receives its own code address */
        front_panel_attack_phase(handler, entry_arg2, entry_arg3, object);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
    return object_addr;
}

/* object_runCurPhase(r5 = battle object) -> r5 */
Next object_runCurPhase(void) {
    u32 saved_r4 = R4;
    R5 = run_cur_phase(G(BattleObject, R5), R5, R2, R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_findPanelInColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 row;
    bool z;
    bool c;
    bool v;
} call_object_isValidPanel_result_ai_findPanelInColumn;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_ai_findPanelInColumn call_object_isValidPanel_ai_findPanelInColumn(
    u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_ai_findPanelInColumn){
        result.row, result.valid == 0, (u32)result.compared >= (u32)result.limit,
        ((((u32)result.compared ^ (u32)result.limit) &
          ((u32)result.compared ^ ((u32)result.compared - (u32)result.limit))) >>
         31) != 0};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_findPanelInColumn(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum {
    SEARCH_FIRST_ROW_ai_findPanelInColumn = 1,
    SEARCH_LAST_ROW_ai_findPanelInColumn = 3,
    SEARCH_COLUMN_COUNT = 6,
    BACK_PANEL_REQUIRED_FLAGS = 0x10,
    BACK_PANEL_FORBIDDEN_FLAGS = 0xF800000
};

/* Can the object move to panel (column, row)? The panel must suit the object's side,
 * and the panel one step back from it must either hold the related object or pass a
 * second panel check. */
static bool is_panel_usable(BattleObject *obj, u32 column, u32 row) {
    u32 alliance = obj->Alliance;
    if (check_panel_flags(column, row, off_80BD63C[alliance], 0).result == 0) {
        return false;
    }

    u32 back_column = column - call_object_getFrontDirection_ai_findPanelInColumn(obj);
    BattleObject *related = obj->RelatedObject1Ptr;
    u32 related_column = related->PanelX;
    u32 related_row = related->PanelY;
    if (back_column == related_column && row == related_row) {
        return true;
    }

    return check_panel_flags(back_column, row, BACK_PANEL_REQUIRED_FLAGS, BACK_PANEL_FORBIDDEN_FLAGS).result != 0;
}

/* Search for a panel to move to, scanning the rows column by column in the facing
 * direction. On success, store it as the future panel and go to the teardown phase;
 * if the future panel is invalid or the field runs out, switch to the delay action.
 * Callers use nothing from the returned value. */
FindPanelResult_ai_findPanelInColumn find_panel_in_column(BattleObject *obj) {
    if (!call_object_isValidPanel_ai_findPanelInColumn(obj->FuturePanelX, obj->FuturePanelY).z) {
        u32 column = obj->FuturePanelX;
        u32 row = obj->FuturePanelY;

        /* If the extra word is zero, start with the row after the current one;
         * otherwise start at the first row of the current column. */
        bool skip_row = obj->ExtraWord6c == 0;
        if (!skip_row) {
            row = SEARCH_FIRST_ROW_ai_findPanelInColumn;
        }

        for (;;) {
            if (!skip_row && is_panel_usable(obj, column, row)) {
                obj->FuturePanelX = column;
                obj->FuturePanelY = row;
                obj->ExtraWord6c = 0;
                obj->Param3++;
                obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
                return (FindPanelResult_ai_findPanelInColumn){0};
            }
            skip_row = false;

            if (++row <= SEARCH_LAST_ROW_ai_findPanelInColumn) {
                continue;
            }

            /* next column; stop once it is off the field */
            column += call_object_getFrontDirection_ai_findPanelInColumn(obj);
            if (column - 1 >= SEARCH_COLUMN_COUNT) {
                break;
            }
            row = SEARCH_FIRST_ROW_ai_findPanelInColumn;
        }
    }

    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
    return (FindPanelResult_ai_findPanelInColumn){0};
}

/* ai_findPanelInColumn(r5 = battle object) */
Next ai_findPanelInColumn(void) {
    find_panel_in_column(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_illusionAppearPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_battle_illusionAppearPhase(u32 battle_object) {
    reset_battle_object_phase(G(BattleObject, battle_object));
}

void spawn_illusions(u32 type, BattleObject *object);

enum {
    APPEAR_TIMER_FRAMES = 3,                  /* how long the appear animation is held */
    APPEAR_INITIALIZED = 4,                   /* PhaseInitialized marker once the appear phase is set up */
    NEXT_PHASE_battle_illusionAppearPhase = 8 /* phase after appearing, not yet initialized */
};

/* Illusion "appear" phase: on the first frame, set the appear animation and a
 * 3-frame timer (spawning the illusion objects if Param3 is 1); afterwards count
 * the timer down and move to the next phase when it runs out. */
u32 illusion_appear_phase(BattleObject *obj) {
    u32 result;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_DESPAWN;
        call_battle_resetObjectPhaseCounter_80B8E58_battle_illusionAppearPhase(obj->ExtraWord68);
        obj->RelatedObject1Ptr = NULL;
        obj->Timer = APPEAR_TIMER_FRAMES;

        if (obj->Param3 == 1) {
            spawn_illusions(0, obj);
        }

        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        result = APPEAR_INITIALIZED;
    } else {
        result = obj->Timer - 1;
        obj->Timer = result;

        if ((s32)result <= 0) {
            /* timer expired: advance to the next phase */
            result = NEXT_PHASE_battle_illusionAppearPhase;
            obj->CurPhaseAndPhaseInitialized = result;
        }
    }
    return result;
}

/* battle_illusionAppearPhase(r5 = battle object) */
Next battle_illusionAppearPhase(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    illusion_appear_phase(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_phaseTeleportBehindTarget ── */
FrontDirection front_direction_of(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);

enum {
    TELEPORT_ANIM = 4,          /* animation shown while teleporting */
    TELEPORT_PHASE_STARTED = 4, /* PhaseInitialized marker once the warp is done */
    PHASE_AFTER_TELEPORT = 0xC  /* next phase, stored with PhaseInitialized = 0 */
};

/* Teleport behind the target: on the first frame, jump to the panel one step
 * back (against the facing direction) from the target panel stored in
 * FuturePanel; then wait out the phase timer and move on to the next phase. */
TeleportPhaseResult phase_teleport_behind_target(BattleObject *obj_addr, BattleObject *obj) {
    TeleportPhaseResult result = {0};
    result.battle_object = (uintptr_t)obj_addr;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = TELEPORT_ANIM;
        obj->Timer = 0;

        u32 front_direction = front_direction_of(obj_addr).facing_multiplier;
        obj->PanelX = obj->FuturePanelX - front_direction;
        obj->PanelY = obj->FuturePanelY;
        set_coordinates_from_panels(obj_addr);

        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        result.value = TELEPORT_PHASE_STARTED;
        return result;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    result.value = timer;

    if (timer <= 0) {
        obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_TELEPORT;
        result.value = PHASE_AFTER_TELEPORT;
    }
    return result;
}

/* object_phaseTeleportBehindTarget(r5 = battle object) */
Next object_phaseTeleportBehindTarget(void) {
    TeleportPhaseResult result = phase_teleport_behind_target(G(BattleObject, R5), G(BattleObject, R5));
    R5 = result.battle_object;
    RETURN_TO_CALLER();
}

/* ── battle_frontPanelAttackPhase ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_frontPanelAttackPhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_frontPanelAttackPhase(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_frontPanelAttackPhase(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_frontPanelAttackPhase;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_frontPanelAttackPhase
call_object_getCoordinatesForPanels_battle_frontPanelAttackPhase(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_frontPanelAttackPhase){result.x, result.y};
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_battle_frontPanelAttackPhase(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
void spawn_illusions(u32 type, BattleObject *object);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
spawn_extra_regs spawn_extra_vars_object(u32 r1, u32 r2, u32 r3, u32 r4, u32 extra_vars);

enum {
    ANIM_FRONT_PANEL_ATTACK = 5,
    ATTACK_DURATION = 10, /* frames the phase lasts */
    ATTACK_HIT_TIMER = 5, /* timer value on which the hit lands */
    SFX_FRONT_PANEL_ATTACK = 0xB0,
    PHASE_STARTED_battle_frontPanelAttackPhase = 4, /* PhaseInitialized value once the attack has begun */
    TEMP_ATTACK_PARAMS_battle_frontPanelAttackPhase = 0x10B11,
    FRONT_PANEL_ILLUSION_TYPE = 5,
    HIT_HEIGHT = 0x100000, /* height of the collision region and hit effect */
    REGION_COLLISION_PARAMS = 0x405FF04,
    REGION_HIT_MODIFIER = 3,
    HIT_EFFECT_PARAMS = 0x27, /* the facing flip goes in the byte above */
    SHAKE_MAGNITUDE_battle_frontPanelAttackPhase = 1,
    SHAKE_DURATION_battle_frontPanelAttackPhase = 10,
    EXTRA_OBJECT_PARAMS = 0x10A00,
};

/* Start of the attack: set the animation, spawn the temporary attack object and
 * the illusion objects, and start the timer. */
static u32 front_panel_attack_start(u32 x, u32 y, u32 z, BattleObject *obj) {
    obj->CurAnim = ANIM_FRONT_PANEL_ATTACK;
    obj->CurAnimCopy = ANIM_FRONT_PANEL_ATTACK + 1;
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 attack = spawn_temp_attack(
        x, y, z, TEMP_ATTACK_PARAMS_battle_frontPanelAttackPhase, obj, &obj->ExtraWord68, ANIM_FRONT_PANEL_ATTACK + 1);
    /* the sound call takes over what the spawn left behind as its parameter */
    call_PlaySoundEffect_battle_frontPanelAttackPhase(SFX_FRONT_PANEL_ATTACK, attack.header_flags_or_slot_mask);
    obj->Timer = ATTACK_DURATION;
    spawn_illusions(FRONT_PANEL_ILLUSION_TYPE, obj);
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;

    return PHASE_STARTED_battle_frontPanelAttackPhase;
}

/* The hit: a collision region on the panel in front, a hit effect there,
 * a camera shake and an extra-vars object. */
static void front_panel_attack_hit(BattleObject *obj) {
    u32 frontX = call_object_getFrontDirection_battle_frontPanelAttackPhase(obj) + obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    spawn_dimming_region(frontX, panelY, obj->Element, HIT_HEIGHT, REGION_COLLISION_PARAMS, obj, damage,
                         REGION_HIT_MODIFIER);

    u32 effect = (call_object_getFlip_battle_frontPanelAttackPhase(obj) << 8) + HIT_EFFECT_PARAMS;
    call_object_getCoordinatesForPanels_result_battle_frontPanelAttackPhase coords =
        call_object_getCoordinatesForPanels_battle_frontPanelAttackPhase(frontX, panelY);
    spawn_effect_object_0(coords.x, coords.y, HIT_HEIGHT, effect);

    u32 shake = call_camera_initShakeEffect_80302a8_battle_frontPanelAttackPhase(
        SHAKE_MAGNITUDE_battle_frontPanelAttackPhase, SHAKE_DURATION_battle_frontPanelAttackPhase);
    /* the extra object takes over the shake duration, the effect height and the region's hit modifier */
    spawn_extra_vars_object(SHAKE_DURATION_battle_frontPanelAttackPhase, shake, HIT_HEIGHT, EXTRA_OBJECT_PARAMS,
                            REGION_HIT_MODIFIER);
}

/* Battle object phase: attack the panel directly in front. */
u32 front_panel_attack_phase(u32 x, u32 y, u32 z, BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        return front_panel_attack_start(x, y, z, obj);
    }

    if (obj->Timer == ATTACK_HIT_TIMER) {
        front_panel_attack_hit(obj);
    }

    /* count down, and leave the phase when the timer runs out */
    u32 timer = obj->Timer;
    u32 result = timer - 1;
    obj->Timer = result;
    if ((s32)result <= 0) {
        result = 0;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return result;
}

/* battle_frontPanelAttackPhase(r5 = battle object); r1-r3 are passed on to the attack object */
Next battle_frontPanelAttackPhase(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    front_panel_attack_phase(R1, R2, R3, G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchMovePhaseStep_80BD742 ── */
void wait_3_frames(BattleObject *obj, u32 *timer_before);
SnapTickResult snap_to_target_phase(BattleObject *object);
LinkedStateCheck advance_action_on_linked_state(BattleObject *obj);

/* Movement phases, as byte offsets into the original handler table. */
enum { PHASE_WAIT = 0, PHASE_SNAP_TO_TARGET = 4, PHASE_ADVANCE_ON_LINKED_STATE = 8 };

/* Run the handler for the battle object's current movement phase. */
void run_object_phase(BattleObject *object) {
    switch (object->CurPhase) {
    case PHASE_WAIT: {
        u32 timer_before;

        wait_3_frames(object, &timer_before);
        break;
    }
    case PHASE_SNAP_TO_TARGET:
        snap_to_target_phase(object);
        break;
    case PHASE_ADVANCE_ON_LINKED_STATE:
        advance_action_on_linked_state(object);
        break;
    default:
        /* no other phase has a handler */
        break;
    }
}

/* battleObject_dispatchMovePhaseStep_80BD742(r5 = battle object) */
Next battleObject_dispatchMovePhaseStep_80BD742(void) {
    run_object_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_phaseWait3Frames ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_object_phaseWait3Frames(u32 battle_object) {
    reset_battle_object_phase(G(BattleObject, battle_object));
}

enum {
    PHASE_AFTER_WAIT = 4 /* phase the object advances to once the wait is over */
};

/* Phase handler: on entry, play animation 4 and start a 3-frame timer. When the timer runs out, switch
 * the object to phase 4 (with its init flag cleared). *timer_before receives the timer value before
 * this frame's countdown. */
void wait_3_frames(BattleObject *obj, u32 *timer_before) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_DESPAWN;
        call_battle_resetObjectPhaseCounter_80B8E58_object_phaseWait3Frames(obj->ExtraWord68);
        obj->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    *timer_before = obj->Timer;
    obj->Timer = *timer_before - 1;

    if ((s32)*timer_before <= 1) {
        obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_WAIT;
    }
}

Next object_phaseWait3Frames(void) {
    u32 timer_before;
    wait_3_frames(G(BattleObject, R5), &timer_before);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseSnapToTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_objectPhaseSnapToTarget(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_objectPhaseSnapToTarget(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_objectPhaseSnapToTarget(BattleObject *obj) {
    set_panels_from_object(obj);
}

#define SNAP_ANIM_DEFAULT      3
#define SNAP_ANIM_ALTERNATE    7 /* used when Param3 is set; drawn mirrored */
#define SNAP_DURATION_FRAMES   3
#define SNAP_PHASE_INITIALIZED 8
#define SNAP_NEXT_PHASE        8 /* phase 8, not yet initialized */

/* First frame of the phase: pick the animation, move the object onto its target
 * on the ground and start the countdown. */
static void snap_to_target_init(BattleObject *object) {
    u32 x, y, z;

    if (object->Param3 != 0) {
        object->CurAnim = SNAP_ANIM_ALTERNATE;
        /* face the opposite way from the object's usual facing */
        call_sprite_setFlip_battle_objectPhaseSnapToTarget(
            call_object_getFlip_battle_objectPhaseSnapToTarget(object) ^ 1, (uintptr_t)object);
    } else {
        object->CurAnim = SNAP_ANIM_DEFAULT;
    }

    x = object->XVelocity;
    y = object->YVelocity;
    z = object->ZVelocity;
    object->XCoord = x;
    object->YCoord = y;
    object->ZCoord = z;
    call_object_setPanelsFromCoordinates_battle_objectPhaseSnapToTarget(object);

    object->ZCoord = 0;
    object->Timer = SNAP_DURATION_FRAMES;
    object->PhaseInitialized = SNAP_PHASE_INITIALIZED;
}

/* Battle object phase: snap to the target position, wait a few frames,
 * then advance to the next phase. */
SnapTickResult snap_to_target_phase(BattleObject *object) {
    SnapTickResult result = {0};

    if (object->PhaseInitialized == 0) {
        snap_to_target_init(object);
    }

    result.timer_before = object->Timer;
    object->Timer = result.timer_before - 1;

    /* this was the last frame of the countdown */
    if (result.timer_before <= 1) {
        object->CurPhaseAndPhaseInitialized = SNAP_NEXT_PHASE;
    }
    return result;
}

/* battle_objectPhaseSnapToTarget(r5 = battle object) */
Next battle_objectPhaseSnapToTarget(void) {
    SnapTickResult result = snap_to_target_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceActionOnLinkedState_80BD7D6 ── */
enum {
    LINKED_STATE_TRIGGER = 8,         /* value of the linked struct's byte 9 that we wait for */
    ACTION_AFTER_LINKED_TRIGGER = 0xC /* action the battle object moves on to */
};

/* Once the struct linked in ExtraVars+4 reaches the trigger state, move this
 * battle object to its next action and restart that action's phase.
 * Returns the linked struct (NULL once the object has advanced) and the state read from it. */
LinkedStateCheck advance_action_on_linked_state(BattleObject *obj) {
    Rec_LinkedStateCheck_r0 *linked = (Rec_LinkedStateCheck_r0 *)obj->ExtraObject64;
    u8 state = linked->unk_09;

    if (state == LINKED_STATE_TRIGGER) {
        obj->CurAction = ACTION_AFTER_LINKED_TRIGGER;
        obj->CurPhaseAndPhaseInitialized = 0;
        linked = NULL;
    }
    return (LinkedStateCheck){linked, state};
}

Next battleObject_advanceActionOnLinkedState_80BD7D6(void) {
    advance_action_on_linked_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickDespawnPhase_80BD7EA ── */
void reset_battle_object_phase(BattleObject *battle_object);

/* Final phase of a battle object: switch to the despawn animation on the first frame, count the timer
 * down, and destroy the object when it runs out. */
void tick_despawn_phase(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_DESPAWN;
        /* the second argument is only handed back in the result, which is not used here */
        reset_battle_object_phase(obj->ExtraObject68);
        obj->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Timer-- == 0) {
        /* time is up: hide the object and move to the destroy state */
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

Next battleObject_tickDespawnPhase_80BD7EA(void) {
    tick_despawn_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchCurPhase ── */
void update_timed_panel_phase(BattleObject *obj, u32 soundArg);
void battle_object_phase_timer_step(BattleObject *object);

/* CurPhase values: byte offsets of the handlers in the phase table. */
enum { PHASE_TIMED_PANEL_HOLD = 0, PHASE_WAIT_THEN_SET_ACTION = 4 };

/* Run the handler for the battle object's current phase.
 * soundArg is handed on to the timed panel hold phase. */
void dispatch_battle_phase_battle_dispatchCurPhase(BattleObject *battleObject, u32 soundArg) {
    switch (battleObject->CurPhase) {
    case PHASE_TIMED_PANEL_HOLD:
        update_timed_panel_phase(battleObject, soundArg);
        break;
    case PHASE_WAIT_THEN_SET_ACTION:
        battle_object_phase_timer_step(battleObject);
        break;
    default:
        break; /* past the end of the two-entry table: out of domain */
    }
}

/* battle_dispatchCurPhase(r5 = battle object, r2 = sound argument for the hold phase) */
Next battle_dispatchCurPhase(void) {
    dispatch_battle_phase_battle_dispatchCurPhase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPanelHoldPhase_80BD834 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_sub_80BD834;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_sub_80BD834 call_PlaySoundEffect_sub_80BD834(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_sub_80BD834){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

u32 check_current_panel_solid(BattleObject *obj);
/* generated wrapper: object_isCurrentPanelSolid calls its typed function check_current_panel_solid directly (C values, no guest registers) */
static inline u32 call_object_isCurrentPanelSolid_sub_80BD834(BattleObject *obj) {
    return check_current_panel_solid(obj);
}

enum {
    PANEL_HOLD_SOUND = 0x94, /* sound effect played when the hold phase starts */
};

/* Play a sound and hold the animation for 4 frames; once the timer runs out, end the
 * action if the object's panel is solid, otherwise go on to the next phase. */
void update_timed_panel_phase(BattleObject *obj, u32 soundArg) {
    if (obj->PhaseInitialized == 0) {
        call_PlaySoundEffect_sub_80BD834(PANEL_HOLD_SOUND, soundArg);

        obj->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    u32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if ((s32)timer > 0) {
        /* still holding */
        return;
    }

    obj->Param3 = 0;
    u32 panel = call_object_isCurrentPanelSolid_sub_80BD834(obj);

    if (panel == 0) {
        /* CurPhase = 4, PhaseInitialized = 0 */
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    } else {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battleObject_tickPanelHoldPhase_80BD834(void) {
    update_timed_panel_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_waitThenSetAction8_80BD878 ── */
/* PhaseInitialized value once the wait timer is armed. */
/* Advance a battle object's phase timer by one frame.
 * First call of a phase: arm the 40-frame timer and mark the phase initialized.
 * Later calls: count the timer down. When it has run out, switch the object to
 * the delay-wait action and clear its phase. */
void battle_object_phase_timer_step(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        /* PhaseInitialized value once the wait timer is armed */
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->Timer = BATTLE_OBJECT_TIMER_FORTY_FRAME_WAIT;
        return;
    }

    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;

    if (frames_left > 0) {
        return;
    }

    /* Timer has run out */
    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;
}

Next battle_waitThenSetAction8_80BD878(void) {
    battle_object_phase_timer_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseAndStateUpdate_80BD89C ── */
PanelAttackLeftovers update_panel_attack_battleObject_panelAttackPhase_80BD8BC(BattleObject *obj, u32 spawn_x,
                                                                               u32 spawn_y, u32 spawn_z,
                                                                               u32 collision_damage, u32 extra_vars);
PhaseWaitResult_battle_waitPhaseTimerThenEndPhase wait_phase_timer_then_end_phase(BattleObject *obj, bool carry,
                                                                                  bool overflow);
void run_param3_state_handler(BattleObject *obj);

/* CurPhase values (byte offsets into the handler table) */
enum { PARTNER_ATTACK_PANEL = 0, PARTNER_WAIT = 4 };

/* Per-frame update while the object attacks a panel: run the current phase, then the state that Param3
 * selects. The attack phase spawns an object and hands on the spawn values, which are leftovers of the
 * caller. */
void update_object_phase_and_state(BattleObject *object, u32 spawn_y, u32 spawn_z) {
    switch (object->CurPhase) {
    case PARTNER_ATTACK_PANEL:
        update_panel_attack_battleObject_panelAttackPhase_80BD8BC(object, 0, spawn_y, spawn_z, 0, 0);
        break;
    case PARTNER_WAIT:
        wait_phase_timer_then_end_phase(object, false, false);
        break;
    default: /* past the handler table */
        break;
    }
    run_param3_state_handler(object);
}

/* battleObject_tickPhaseAndStateUpdate_80BD89C(r5 = battle object) */
Next battleObject_tickPhaseAndStateUpdate_80BD89C(void) {
    u32 saved_r4 = R4;
    update_object_phase_and_state(G(BattleObject, R5), R2, R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_panelAttackPhase_80BD8BC ── */
PanelPos_battle_findMatchingPanelForward find_matching_panel_forward(BattleObject *obj);
typedef struct {
    u32 x;
    u32 y;
} call_battle_findMatchingPanelForward_result;
/* generated wrapper: battle_findMatchingPanelForward calls its typed function find_matching_panel_forward directly (C values, no guest registers) */
static inline call_battle_findMatchingPanelForward_result call_battle_findMatchingPanelForward(BattleObject *obj) {
    PanelPos_battle_findMatchingPanelForward result = find_matching_panel_forward(obj);
    return (call_battle_findMatchingPanelForward_result){result.x, result.y};
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80BD8BC;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80BD8BC call_object_getCoordinatesForPanels_sub_80BD8BC(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80BD8BC){result.x, result.y};
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_sub_80BD8BC(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);

enum {
    ATTACK_START_PARAM = 0xC, /* Param3 value at which the attack is spawned */
    TEMP_ATTACK_PARAMS_battleObject_panelAttackPhase_80BD8BC = 0x11C1F,
    FIRST_REGION_PARAMS = 0x405FF12,
    SECOND_REGION_PARAMS = 0x405FF13,
    REGION_LAST_ARG = 3,
    FIRST_PANEL_EFFECT = 0x36,  /* effect type on the target panel */
    SECOND_PANEL_EFFECT = 0x37, /* effect type on the target panel */
    PANEL_ATTACK_SOUND_battleObject_panelAttackPhase_80BD8BC = 0xC7,
    SHAKE_MAGNITUDE_battleObject_panelAttackPhase_80BD8BC = 3,
    SHAKE_DURATION_FRAMES = 0x23,
    EXTRA_OBJECT_PARAMS_battleObject_panelAttackPhase_80BD8BC = 0x12800
};

/* Attack object update.
 * First frame (once Param3 reaches the start value): spawn the attack, two collision regions
 * and two effects on the matching panel ahead, play a sound and shake the screen.
 * Later frames: count the timer down, then move to the teardown phase.
 * The spawn position is only passed through to the temporary attack object.
 * The two incoming values are returned unchanged unless the attack is spawned. */
PanelAttackLeftovers update_panel_attack_battleObject_panelAttackPhase_80BD8BC(BattleObject *obj, u32 spawn_x,
                                                                               u32 spawn_y, u32 spawn_z,
                                                                               u32 collision_damage, u32 extra_vars) {
    PanelAttackLeftovers leftovers = {collision_damage, extra_vars};

    if (obj->PhaseInitialized != 0) {
        if (obj->Timer-- > 1) {
            return leftovers;
        }

        /* timer ran out: next phase (also clears PhaseInitialized) */
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
        return leftovers;
    }

    if (obj->Param3 != ATTACK_START_PARAM) {
        return leftovers;
    }

    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    obj->CurAnim = CUR_ANIM_ATTACK_START;

    u32 pool_end = spawn_z;
    spawn_linked_temp_attack(spawn_x, spawn_y, spawn_z, TEMP_ATTACK_PARAMS_battleObject_panelAttackPhase_80BD8BC, obj,
                             &obj->ExtraWord68, CUR_ANIM_ATTACK_START, &pool_end);

    call_battle_findMatchingPanelForward_result panel = call_battle_findMatchingPanelForward(obj);

    /* two collision regions on the target panel */
    spawn_dimming_region(panel.x, panel.y, 0, 0, FIRST_REGION_PARAMS, obj, obj->DamageAndStaminaDamageCounterDisabler,
                         REGION_LAST_ARG);
    leftovers.collision_damage = obj->DamageAndStaminaDamageCounterDisabler;
    spawn_dimming_region(panel.x, panel.y, 0, 0, SECOND_REGION_PARAMS, obj, leftovers.collision_damage,
                         REGION_LAST_ARG);
    leftovers.extra_vars = REGION_LAST_ARG;

    /* two visual effects at the panel's coordinates, tagged with our side */
    call_object_getCoordinatesForPanels_result_sub_80BD8BC coords =
        call_object_getCoordinatesForPanels_sub_80BD8BC(panel.x, panel.y);
    spawn_effect_object_0(coords.x, coords.y, 0, (obj->Alliance << 8) | FIRST_PANEL_EFFECT);

    coords = call_object_getCoordinatesForPanels_sub_80BD8BC(panel.x, panel.y);
    spawn_effect_object_0(coords.x, coords.y, 0, (obj->Alliance << 8) | SECOND_PANEL_EFFECT);

    play_sound_effect(PANEL_ATTACK_SOUND_battleObject_panelAttackPhase_80BD8BC, coords.y);
    u32 shake = call_camera_initShakeEffect_80302a8_sub_80BD8BC(SHAKE_MAGNITUDE_battleObject_panelAttackPhase_80BD8BC,
                                                                SHAKE_DURATION_FRAMES);
    spawn_with_extra_vars(SHAKE_DURATION_FRAMES, shake, 0, EXTRA_OBJECT_PARAMS_battleObject_panelAttackPhase_80BD8BC,
                          leftovers.extra_vars);

    obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    return leftovers;
}

/* battleObject_panelAttackPhase_80BD8BC(r1, r2, r3, r5 = battle object); r4 and r5 are preserved */
Next battleObject_panelAttackPhase_80BD8BC(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    PanelAttackLeftovers result =
        update_panel_attack_battleObject_panelAttackPhase_80BD8BC(G(BattleObject, R5), R1, R2, R3, R6, R7);
    R4 = saved_r4;
    R5 = object;
    R6 = result.collision_damage;
    R7 = result.extra_vars;
    RETURN_TO_CALLER();
}

/* ── battle_waitPhaseTimerThenEndPhase ── */
/* Frames the object waits in this phase before ending it. */
#define PHASE_WAIT_FRAMES                                   0x14
#define ACTION_AFTER_WAIT_battle_waitPhaseTimerThenEndPhase 8
/* addends table index bit for the overflow flag (the carry flag is bit 0) */
#define ADDEND_INDEX_OVERFLOW_BIT 2

/* Pick two numbers whose addition produces the given carry and overflow flags. */
static PhaseWaitResult_battle_waitPhaseTimerThenEndPhase phase_wait_result_battle_waitPhaseTimerThenEndPhase(
    u32 value, bool carry, bool overflow) {
    static const u32 addends[4][2] = {
        {0x00000000, 0x00000000}, /* no carry, no overflow */
        {0xFFFFFFFF, 0x00000001}, /* carry */
        {0x7FFFFFFF, 0x00000001}, /* overflow */
        {0x80000000, 0x80000000}, /* carry and overflow */
    };
    u32 index = (carry ? 1 : 0) + (overflow ? ADDEND_INDEX_OVERFLOW_BIT : 0);
    PhaseWaitResult_battle_waitPhaseTimerThenEndPhase result;

    result.value = value;
    result.addend_a = addends[index][0];
    result.addend_b = addends[index][1];
    return result;
}

/* Start a short timer on the first call of the phase, then count it down.
 * When it runs out, move the battle object on to its next action. */
PhaseWaitResult_battle_waitPhaseTimerThenEndPhase wait_phase_timer_then_end_phase(BattleObject *obj, bool carry,
                                                                                  bool overflow) {
    u32 timer;

    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->Timer = PHASE_WAIT_FRAMES;
        /* setting up leaves the carry and overflow flags untouched */
        return phase_wait_result_battle_waitPhaseTimerThenEndPhase(PHASE_WAIT_FRAMES, carry, overflow);
    }

    timer = obj->Timer;
    obj->Timer = timer - 1;

    /* the countdown's subtraction carries unless the timer was 0, and never overflows */
    if (timer > 1) {
        return phase_wait_result_battle_waitPhaseTimerThenEndPhase(timer - 1, true, false);
    }

    obj->CurAction = ACTION_AFTER_WAIT_battle_waitPhaseTimerThenEndPhase;
    obj->CurPhaseAndPhaseInitialized = 0;
    return phase_wait_result_battle_waitPhaseTimerThenEndPhase(0, timer != 0, false);
}

/* battle_waitPhaseTimerThenEndPhase(battle object) -> result, flags */
Next battle_waitPhaseTimerThenEndPhase(void) {
    PhaseWaitResult_battle_waitPhaseTimerThenEndPhase result =
        wait_phase_timer_then_end_phase(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.value;
    SET_FLAGS_ADD(result.addend_a, result.addend_b);
    SET_FLAGS_NZ(result.value);
    RETURN_TO_CALLER();
}

/* ── battleObject_runTeardownAndFree_80BD984 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80BD984;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80BD984
call_unpackVerActorTyAndAIIdx_800F29C_sub_80BD984(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80BD984){result.actor_type, result.ai_index};
}

void teardown_run(u32 kind, u32 slot, u32 entry_r5);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Destroy a battle object: run the teardown matching its NameID (actor type and AI index),
 * clear the first byte of the block its extra vars point to if there is one, then free the object. */
void destroy_battle_object_battleObject_runTeardownAndFree_80BD984(BattleObject *object) {
    call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80BD984 actor =
        call_unpackVerActorTyAndAIIdx_800F29C_sub_80BD984(object->NameID);

    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)object);

    u8 *extra_vars = object->ExtraBytes60;
    if (extra_vars != 0) {
        *extra_vars = 0;
    }

    release_battle_object_memory(object);
}

/* battleObject_runTeardownAndFree_80BD984(r5 = battle object); r4 is preserved, the other registers and flags are
 * left as the callees set them */
Next battleObject_runTeardownAndFree_80BD984(void) {
    u32 saved_r4 = R4;
    destroy_battle_object_battleObject_runTeardownAndFree_80BD984(G(BattleObject, R5));
    R4 = saved_r4; /* the teardown may change r4 */
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildOnPanel_80BD9A2 ── */
enum {
    SPAWNED_CHILD_OBJECT_INDEX = 0x20 /* type 1 object spawned by this function */
};

/* Spawn type 1 object 0x20 on a panel with the given element, as a child of `parent`.
 * The new object takes the parent's alliance and facing. The link pointer is kept in
 * ExtraWord60 and, if it is non-null, the byte it points to is set to 1. */
PanelChildSpawn_80BD9A2 spawn_child_on_panel_80BD9A2(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                                     BattleObject *parent, u32 damage, u8 *linkedFlag) {
    SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

    PanelChildSpawn_80BD9A2 result;
    BattleObject *object = spawn_type1(SPAWNED_CHILD_OBJECT_INDEX, panelY, element, z, params).object;

    result.object = object;
    result.element = element;

    if (object == NULL) {
        result.flagsOrPanelY = panelY;
        return result;
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->RelatedObject1Ptr = parent;
    object->ExtraWord60 = (uintptr_t)linkedFlag;
    if (linkedFlag != NULL) {
        *linkedFlag = 1;
    }

    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    u32 headerFlags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = headerFlags;

    result.flagsOrPanelY = headerFlags;
    return result;
}

/* battleObject_spawnChildOnPanel_80BD9A2(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = params,
 *             r5 = parent, r6 = damage, r7 = link pointer) -> r0 = new object */
Next battleObject_spawnChildOnPanel_80BD9A2(void) {
    u32 parent = R5;
    PanelChildSpawn_80BD9A2 result =
        spawn_child_on_panel_80BD9A2(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(u8, R7));
    R0 = (u32)(uintptr_t)result.object;
    R2 = result.flagsOrPanelY;
    R3 = result.element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_applyParam4ColorShader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_battle_applyParam4ColorShader(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* Tint a battle object's sprite with a grey colour shader whose brightness is the object's Param4: the
 * same level goes into the red, green and blue fields of a BGR555 colour. The shader call's results
 * are left behind for the caller. */
void apply_param4_color_shader(BattleObject *obj, ObjectHeader *obj_addr) {
    u32 level = obj->Param4;
    u32 gray = (level << 10) + (level << 5) + level;

    call_sprite_setColorShader_battle_applyParam4ColorShader(gray, obj_addr);
}

/* battle_applyParam4ColorShader(battle object) -> Param4 */
Next battle_applyParam4ColorShader(void) {
    apply_param4_color_shader(G(BattleObject, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_findMatchingPanelForward ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_findMatchingPanelForward(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline bool call_object_isValidPanel_battle_findMatchingPanelForward(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return result.valid == 0;
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_findMatchingPanelForward(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Walk forward from the object's panel (starting one panel ahead) until a panel
 * has the flag for the object's alliance, and return that panel.
 * If the walk leaves the field first, return a fallback panel in the object's row:
 * a fixed column per alliance, or one panel further forward if the object is
 * already standing in that column. */
PanelPos_battle_findMatchingPanelForward find_matching_panel_forward(BattleObject *obj) {
    u32 direction = call_object_getFrontDirection_battle_findMatchingPanelForward(obj); /* X step, +1 or -1 */
    u32 flag_mask = off_80BDA68[obj->Alliance];
    PanelPos_battle_findMatchingPanelForward pos;

    pos.x = obj->PanelX + direction;
    pos.y = obj->PanelY;

    while (!call_object_isValidPanel_battle_findMatchingPanelForward(pos.x, pos.y)) { /* Z set: off the field */
        if (call_object_getPanelParameters_battle_findMatchingPanelForward(pos.x, pos.y) & flag_mask) {
            return pos;
        }
        pos.x += direction;
    }

    pos.x = dword_80BDA70[obj->Alliance];
    if (pos.x == obj->PanelX) {
        pos.x += direction;
    }
    pos.y = obj->PanelY;
    return pos;
}

/* battle_findMatchingPanelForward(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_findMatchingPanelForward(void) {
    PanelPos_battle_findMatchingPanelForward pos = find_matching_panel_forward(G(BattleObject, R5));
    R0 = pos.x;
    R1 = pos.y;
    RETURN_TO_CALLER();
}

/* ── battle_spawnIllusionObjects ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_spawnIllusionObjects(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpawnPos get_spawn_table_pos(u32 index);
typedef struct {
    u32 x;
    u32 y;
} call_getSpawnTablePos_result;
/* generated wrapper: getSpawnTablePos calls its typed function get_spawn_table_pos directly (C values, no guest registers) */
static inline call_getSpawnTablePos_result call_getSpawnTablePos(u32 index) {
    SpawnPos result = get_spawn_table_pos(index);
    return (call_getSpawnTablePos_result){result.x, result.y};
}

illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);

enum {
    ILLUSION_TYPE_WITH_EXTRA = 5, /* this type also spawns a second object */
    EXTRA_ILLUSION_TYPE = 0xB,    /* type of that second object */
    EXTRA_SPAWN_TABLE_INDEX = 0x11,
    MAIN_SPAWN_X = 8,
    MAIN_SPAWN_Y = 0xB,
    ILLUSION_GRAPHIC = 0x8318,
    EXTRA_BEHAVIOR_WORD = 0x1E,
    MAIN_BEHAVIOR_WORD = 0x101001E
};

/* Spawn one illusion object at the same X/Y/Z position as `object`. */
static void spawn_illusion_at(BattleObject *object, u32 params, u32 behaviorWord) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    spawn_illusion_object(x, y, z, params, object, ILLUSION_GRAPHIC, behaviorWord);
}

/* Spawn the illusion object(s) of the given type for the battle object. */
void spawn_illusions(u32 type, BattleObject *object) {
    if (type == ILLUSION_TYPE_WITH_EXTRA) {
        /* Extra object, placed using a spawn table entry.
         * Params, high byte to low: flip, extra type, table y, table x. */
        u32 flip = call_object_getFlip_battle_spawnIllusionObjects(object);
        call_getSpawnTablePos_result tablePos = call_getSpawnTablePos(EXTRA_SPAWN_TABLE_INDEX);
        u32 params = (flip << 24) + (EXTRA_ILLUSION_TYPE << 16) + (tablePos.y << 8) + tablePos.x;

        spawn_illusion_at(object, params, EXTRA_BEHAVIOR_WORD);
    }

    /* Main object. Params, high byte to low: flip, type, y, x. */
    u32 flip = call_object_getFlip_battle_spawnIllusionObjects(object);
    u32 params = (flip << 24) + (type << 16) + (MAIN_SPAWN_Y << 8) + MAIN_SPAWN_X;

    spawn_illusion_at(object, params, MAIN_BEHAVIOR_WORD);
}

/* battle_spawnIllusionObjects(r0 = illusion type, r5 = battle object) */
Next battle_spawnIllusionObjects(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    spawn_illusions(R0, G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_runParam3StateHandler ── */
void spawn_buster_charge_effect(BattleObject *obj);
void emit_arm_effect_from_timer(BattleObject *object);
void count_timer2_to_15(BattleObject *object);
void do_nothing_nullsub_9(void);

/* Param3 holds the handler state as a byte offset into a table of 4-byte entries. */
enum { STATE_SPAWN_CHARGE_EFFECT = 0x0, STATE_EMIT_ARM_EFFECT = 0x4, STATE_COUNT_TIMER2 = 0x8, STATE_IDLE = 0xC };

/* Run the handler for the battle object's current Param3 state. */
void run_param3_state_handler(BattleObject *obj) {
    switch (obj->Param3) {
    case STATE_SPAWN_CHARGE_EFFECT:
        spawn_buster_charge_effect(obj);
        break;
    case STATE_EMIT_ARM_EFFECT:
        emit_arm_effect_from_timer(obj);
        break;
    case STATE_COUNT_TIMER2:
        count_timer2_to_15(obj);
        break;
    case STATE_IDLE:
        do_nothing_nullsub_9();
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* object_runParam3StateHandler(r5 = battle object) */
Next object_runParam3StateHandler(void) {
    run_param3_state_handler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnBusterChargeEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
typedef struct {
    u32 x;
    u32 y;
} call_getBattleArmPositionMaybe_8018810_result_spawnBusterChargeEffect;
/* generated wrapper: getBattleArmPositionMaybe_8018810 calls its typed function get_battle_arm_position directly (C values, no guest registers) */
static inline call_getBattleArmPositionMaybe_8018810_result_spawnBusterChargeEffect
call_getBattleArmPositionMaybe_8018810_spawnBusterChargeEffect(u32 r0, u32 pose, u32 facing_a, u32 facing_b) {
    ArmPosition_getBattleArmPositionMaybe_8018810 result = get_battle_arm_position((s32)r0, pose, facing_a, facing_b);
    return (call_getBattleArmPositionMaybe_8018810_result_spawnBusterChargeEffect){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_spawnBusterChargeEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    BUSTER_CHARGE_EFFECT_ID = 0x4E,
    BUSTER_CHARGE_EFFECT_TIMER = 0x7FFF,
    BUSTER_CHARGE_PARAM3 = 4,
};

/* Start the buster charge-up: spawn the charge glow on the object's buster arm, keep a pointer to it
 * in the object's extra vars, play the charge sound and reset the charge timer. */
void spawn_buster_charge_effect(BattleObject *obj) {
    call_getBattleArmPositionMaybe_8018810_result_spawnBusterChargeEffect arm =
        call_getBattleArmPositionMaybe_8018810_spawnBusterChargeEffect(obj->NameID, 0, obj->Alliance,
                                                                       obj->DirectionFlip);

    /* The arm offsets are in whole pixels; object coordinates are 16.16 fixed point. */
    u32 x = obj->XCoord + (arm.x << 16);
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord + (arm.y << 16);

    BattleObject *effect = spawn_effect_object_0(x, y, z, BUSTER_CHARGE_EFFECT_ID);
    obj->ExtraWord74 = (uintptr_t)effect;
    effect->Timer = BUSTER_CHARGE_EFFECT_TIMER;

    /* The sound's second argument is the effect's Y position, left over from the spawn. */
    call_PlaySoundEffect_spawnBusterChargeEffect(SOUND_BUSTER_CHARGE, y);

    obj->Timer2 = 0;
    obj->Param3 = BUSTER_CHARGE_PARAM3;
}

/* spawnBusterChargeEffect(r5 = battle object) */
Next spawnBusterChargeEffect(void) {
    u32 saved_r4 = R4; /* the callees' register code may leave these different */
    u32 object = R5;
    spawn_buster_charge_effect(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_emitArmEffectFromTimer ── */
enum {
    ARM_EFFECT_DELAY = 0x28,     /* frames before the effect is emitted */
    ARM_EFFECT_OWNER_ACTION = 8, /* CurAction of the linked object while the effect may come */
    ARM_EFFECT_PARAMS = 0x4F,
    ARM_EFFECT_FRAMES = 0x1E,
    ARM_EFFECT_NEXT_STATE = 8 /* Param3: the state after the effect */
};

/* Count up the second timer; once the linked object is ready and enough frames have passed, end the charge effect,
 * spawn the effect at the object's arm and play its sound. */
void emit_arm_effect_from_timer(BattleObject *object) {
    object->Timer2++;
    if (object->ExtraObject64->CurAction != ARM_EFFECT_OWNER_ACTION || object->Timer2 < ARM_EFFECT_DELAY) {
        return;
    }
    object->ExtraObject74->Timer = 1;
    ArmPosition_getBattleArmPositionMaybe_8018810 arm =
        get_battle_arm_position(object->NameID, 0, object->Alliance, object->DirectionFlip);
    BattleObject *effect = spawn_effect_object_0(object->XCoord + (arm.x << 16), object->YCoord,
                                                 object->ZCoord + (arm.y << 16), ARM_EFFECT_PARAMS);
    effect->Timer = ARM_EFFECT_FRAMES;
    play_sound_effect(SOUND_UNK_72, 0);
    object->Timer2 = 0;
    object->Param3 = ARM_EFFECT_NEXT_STATE;
}

/* battle_emitArmEffectFromTimer(r5 = battle object)
 * FIXED BUG (docs/ORIGINAL_BUGS.md, 12): the original saves {lr} and returns with `pop {r4,pc}`, so it takes its caller's
 * return address off the stack too. */
Next battle_emitArmEffectFromTimer(void) {
    emit_arm_effect_from_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_timer2CountTo15SetParam3C ── */
#define TIMER2_PARAM3_THRESHOLD 15
#define TIMER2_PARAM3_VALUE     0xC

/* Advance Timer2 and set Param3 from the 15th frame onward. */
void count_timer2_to_15(BattleObject *object) {
    u32 frame_count = object->Timer2 + 1;

    /* Compare the full count even when the stored timer wraps. */
    object->Timer2 = frame_count;

    if (frame_count < TIMER2_PARAM3_THRESHOLD) {
    } else {
        object->Param3 = TIMER2_PARAM3_VALUE;
    }
}

Next object_timer2CountTo15SetParam3C(void) {
    count_timer2_to_15(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── nullsub_9 ── */
/* Empty stub in the original game: there is nothing to do. */
void do_nothing_nullsub_9(void) {
}

/* nullsub_9() */
Next nullsub_9(void) {
    do_nothing_nullsub_9();
    RETURN_TO_CALLER();
}
