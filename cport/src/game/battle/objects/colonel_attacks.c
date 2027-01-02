/*
 * battle/objects/colonel_attacks.c
 * Attack objects of Colonel, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x53_80CEB00 ── */
/* the handlers of off_80CEB18 (typed functions, called directly) */
void init_sprite_object_battle_initSpriteObject(BattleObject *object);
void update_attack_object(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of battle object type 3 #0x53: run the handler for the current
 * state (init, main or destroy), then update the object's sprite. */
static void update_t3_0x53(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_sprite_object_battle_initSpriteObject(object);
        break;
    case CUR_STATE_UPDATE:
        /* run the action, or destroy the object when the battle has ended */
        update_attack_object(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x53_80CEB00(r5 = battle object) */
Next t3_0x53_80CEB00(void) {
    u32 object = R5;
    update_t3_0x53(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initSpriteObject(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_battle_initSpriteObject(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_initSpriteObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initSpriteObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battle_initSpriteObject(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initSpriteObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_initSpriteObject(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_initSpriteObject(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

enum {
    SPRITE_LOAD_MODE = 0x80, /* first argument of sprite_load */
    SPRITE_CATEGORY = 8,
    SPRITE_INDEX = 0x12,
    INITIAL_ANIMATION = 0x1E
};

/* Set up a battle object's sprite: place it on its panel at ground height, load the
 * graphics, start its first animation and move it on to the update state. */
void init_sprite_object_battle_initSpriteObject(BattleObject *object) {
    call_object_setCoordinatesFromPanels_battle_initSpriteObject(object);
    object->Z16 = 0;

    call_sprite_load_battle_initSpriteObject(SPRITE_LOAD_MODE, SPRITE_CATEGORY, SPRITE_INDEX, (ObjectHeader *)object);
    call_sprite_noShadow_battle_initSpriteObject((ObjectHeader *)object);
    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;

    object->CurAnim = INITIAL_ANIMATION;
    object->CurAnimCopy = INITIAL_ANIMATION;
    call_sprite_setAnimation_battle_initSpriteObject(INITIAL_ANIMATION, (ObjectHeader *)object);
    call_sprite_loadAnimationData_battle_initSpriteObject((ObjectHeader *)object);
    call_sprite_setPalette_battle_initSpriteObject(0, (ObjectHeader *)object);

    /* face the way the object is oriented */
    u32 flip = call_object_getFlip_battle_initSpriteObject(object);
    call_sprite_setFlip_battle_initSpriteObject(flip, (uintptr_t)object);

    /* writes the state byte and clears action, phase and phase-initialized */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initSpriteObject(r5 = battle object); r5 is left unchanged */
Next battle_initSpriteObject(void) {
    init_sprite_object_battle_initSpriteObject(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickActionOrDestroyOnBattleEnd_80CEB66 ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void wait_then_start_next_action(BattleObject *obj);
void swoop_across_field_update(BattleObject *obj);
void aim_at_random_panel(BattleObject *obj);
void bomb_flight_phase(BattleObject *bomb);

/* CurAction values: byte offsets into the object's action handler table. */
enum {
    ACTION_WAIT_THEN_NEXT = 0x0,
    ACTION_SWOOP_ACROSS_FIELD = 0x4,
    ACTION_AIM_AT_PANEL = 0x8,
    ACTION_BOMB_FLIGHT = 0xC
};

/* Per-frame update of this attack object: destroy it when the battle-over check
 * returns nonzero, otherwise run its current action unless time is stopped. */
void update_attack_object(BattleObject *object) {
    if (check_battle_over().result != 0) {
        /* Setting the whole state word also resets action, phase and phase-initialized. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (battle_time_stop_flag() != 0) {
        return;
    }

    switch (object->CurAction) {
    case ACTION_WAIT_THEN_NEXT:
        wait_then_start_next_action(object);
        break;
    case ACTION_SWOOP_ACROSS_FIELD:
        swoop_across_field_update(object);
        break;
    case ACTION_AIM_AT_PANEL:
        aim_at_random_panel(object);
        break;
    case ACTION_BOMB_FLIGHT:
        bomb_flight_phase(object);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

/* battleObject_tickActionOrDestroyOnBattleEnd_80CEB66(r5 = battle object) */
Next battleObject_tickActionOrDestroyOnBattleEnd_80CEB66(void) {
    update_attack_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_countdownToNextAction_80CEB9C ── */
#define SUB_80CEB9C_PHASE_COUNTING 4
#define SUB_80CEB9C_WAIT_FRAMES    0xB
#define SUB_80CEB9C_NEXT_ACTION    4

/* Timed wait for a battle object: on first entry start an 11-frame timer, then
 * count it down. When it runs out, switch to action 4 and reset the phase. */
void wait_then_start_next_action(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = SUB_80CEB9C_PHASE_COUNTING;
        obj->Timer = SUB_80CEB9C_WAIT_FRAMES;
    }

    /* The timer is read unsigned, so a stored 0 also counts as expired. */
    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;
    if (timeLeft > 0) {
        return;
    }

    obj->CurAction = SUB_80CEB9C_NEXT_ACTION;
    /* halfword store: clears both CurPhase and PhaseInitialized */
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_countdownToNextAction_80CEB9C(r5 = battle object) */
Next battleObject_countdownToNextAction_80CEB9C(void) {
    wait_then_start_next_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_swoopAcrossFieldUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_swoopAcrossFieldUpdate(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_swoopAcrossFieldUpdate(BattleObject *obj) {
    set_panels_from_object(obj);
}

enum {
    SWOOP_ANIM = 0x1F,
    SWOOP_PHASE_MOVING = 4,
    SWOOP_START_X_OFFSET = 0x260000, /* applied toward the object's front */
    SWOOP_START_Z = 0x540000,
    SWOOP_SPEED = 0x60000,
    SWOOP_FRAMES = 20,
    SWOOP_NEXT_ACTION = 8
};

/* Battle object action: fly across the field for a fixed number of frames.
 * The first call places the object and sets its velocity; later calls move it,
 * and switch to the next action when the timer runs out. */
void swoop_across_field_update(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        s32 direction;
        u32 x;

        obj->CurPhase = SWOOP_PHASE_MOVING;
        obj->CurAnim = SWOOP_ANIM;

        /* Offset the starting position horizontally and raise it */
        direction = call_object_getFrontDirection_battle_swoopAcrossFieldUpdate(obj);
        x = obj->XCoord;
        obj->XCoord = x + direction * SWOOP_START_X_OFFSET;
        obj->ZCoord = SWOOP_START_Z;

        direction = call_object_getFrontDirection_battle_swoopAcrossFieldUpdate(obj);
        obj->XVelocity = direction * SWOOP_SPEED;
        obj->ZVelocity = SWOOP_SPEED;
        obj->Timer = SWOOP_FRAMES;
    } else {
        u32 x_velocity, x, z_velocity, z;
        s32 timer;

        x_velocity = obj->XVelocity;
        x = obj->XCoord;
        obj->XCoord = x + x_velocity;
        z_velocity = obj->ZVelocity;
        z = obj->ZCoord;
        obj->ZCoord = z + z_velocity;
        call_object_setPanelsFromCoordinates_battle_swoopAcrossFieldUpdate(obj);

        timer = obj->Timer - 1;
        obj->Timer = timer;
        if (timer <= 0) {
            obj->CurAction = SWOOP_NEXT_ACTION;
            obj->CurPhaseAndPhaseInitialized = 0;
        }
    }
}

/* battle_swoopAcrossFieldUpdate(r5 = battle object) */
Next battle_swoopAcrossFieldUpdate(void) {
    swoop_across_field_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_aimAtTargetPanel_80CEC1A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelTarget_ai_pickRandomPanelTarget pick_random_panel_target_ai_pickRandomPanelTarget(BattleObject *object);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80CEC1A(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80CEC1A(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_sub_80CEC1A(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

enum {
    TARGET_PHASE_INIT = 0,
    TARGET_PHASE_WAIT = 4,
    TARGET_NEXT_ACTION = 0xC,
    TARGET_ANIM = 0x20,
    TARGET_WAIT_FRAMES = 10,
    COLUMNS_BEHIND_TARGET = 2,
    BLINK_HIDDEN_BIT_battleObject_aimAtTargetPanel_80CEC1A = 4, /* set on the frames without the highlight */
};

#define TARGET_START_Z 0xC00000

/* Attack step: pick a random target panel, move high above a spot two columns
 * behind it (relative to the facing direction), then wait there before going on
 * to the next action. The target panel blinks the whole time. */
void aim_at_random_panel(BattleObject *obj) {
    if (obj->CurPhase == TARGET_PHASE_INIT) {
        obj->CurPhase = TARGET_PHASE_WAIT;

        PanelTarget_ai_pickRandomPanelTarget target = pick_random_panel_target_ai_pickRandomPanelTarget(obj);
        obj->ExtraWord64 = target.x; /* target panel X */
        obj->ExtraWord68 = target.y; /* target panel Y */

        u32 direction = call_object_getFrontDirection_sub_80CEC1A(obj);
        obj->PanelX = target.x - COLUMNS_BEHIND_TARGET * direction;
        obj->PanelY = target.y;
        call_object_setCoordinatesFromPanels_sub_80CEC1A(obj);

        obj->ZCoord = TARGET_START_Z;
        obj->CurAnim = TARGET_ANIM;
        obj->Timer = TARGET_WAIT_FRAMES;
        obj->Timer2 = 0;
    } else {
        s32 time_left = obj->Timer - 1;
        obj->Timer = time_left;
        if (time_left <= 0) {
            obj->CurAction = TARGET_NEXT_ACTION;
            obj->CurPhaseAndPhaseInitialized = 0;
        }
    }

    /* Timer2 counts frames: highlight the target for 4 frames out of every 8. */
    u32 blink_timer = obj->Timer2 + 1;
    obj->Timer2 = blink_timer;
    if ((blink_timer & BLINK_HIDDEN_BIT_battleObject_aimAtTargetPanel_80CEC1A) == 0) {
        call_object_highlightPanel_sub_80CEC1A(obj->ExtraWord64, obj->ExtraWord68);
    }
}

/* battleObject_aimAtTargetPanel_80CEC1A(r5 = battle object) */
Next battleObject_aimAtTargetPanel_80CEC1A(void) {
    aim_at_random_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_bombFlightPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_bombFlightPhase(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_bombFlightPhase(BattleObject *obj) {
    set_panels_from_object(obj);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_bombFlightPhase(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
/* generated wrapper: object_crackPanel calls its typed function crack_panel_object_crackPanel directly (C values, no guest registers) */
static inline void call_object_crackPanel_battle_bombFlightPhase(u32 x, u32 y) {
    crack_panel_object_crackPanel(x, y);
}

typedef struct {
    u32 sound_param;
} call_spawn_t1_0x0_EffectObject_result_battle_bombFlightPhase;
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline call_spawn_t1_0x0_EffectObject_result_battle_bombFlightPhase
call_spawn_t1_0x0_EffectObject_battle_bombFlightPhase(u32 r1, u32 r2, u32 r3, u32 r4) {
    SpawnedBattleObject result = spawn_type4(0, r1, r2, r3, r4);
    return (call_spawn_t1_0x0_EffectObject_result_battle_bombFlightPhase){result.neighbor_or_slot_mask};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_bombFlightPhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void spawn_bomb_hit_region(BattleObject *bomb);

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_bombFlightPhase(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

enum {
    BOMB_PHASE_IN_FLIGHT = 4, /* phase value once the flight has been set up */
    BLINK_HIDDEN_BIT = 4      /* blink timer bit: the highlight is off while it is set */
};

/* Start the throw: pick the arc (velocities and flight time) from the bomb's Param1. */
static void bomb_launch(BattleObject *bomb) {
    bomb->CurPhase = BOMB_PHASE_IN_FLIGHT;

    u32 direction = call_object_getFrontDirection_battle_bombFlightPhase(bomb);

    /* Each arc entry is { forward speed, vertical speed }. */
    const Rec_byte_80CED18 *arc = &byte_80CED18[bomb->Param1];
    u32 forwardSpeed = arc->unk_00;
    u32 verticalSpeed = arc->unk_04;
    bomb->XVelocity = forwardSpeed * direction;
    bomb->ZVelocity = 0 - verticalSpeed;

    u32 flightTime = byte_80CED3C[bomb->Param1];
    bomb->Timer = flightTime;
}

/* The bomb has come down: if the panel passes this alliance's check, crack it,
 * show the explosion and spawn the hit region. */
static void bomb_land(BattleObject *bomb) {
    u32 panelFlags = call_object_getPanelParameters_battle_bombFlightPhase(bomb->PanelX, bomb->PanelY);
    u32 hitMask = byte_80CED50[bomb->Alliance];

    if (!(panelFlags & hitMask)) {
        return;
    }

    call_object_crackPanel_battle_bombFlightPhase(bomb->PanelX, bomb->PanelY);

    u32 x = bomb->XCoord;
    u32 y = bomb->YCoord;
    u32 z = bomb->ZCoord;
    call_spawn_t1_0x0_EffectObject_result_battle_bombFlightPhase effect =
        call_spawn_t1_0x0_EffectObject_battle_bombFlightPhase(x, y, z, 0);

    /* The sound's second parameter is what the effect spawn leaves behind. */
    call_PlaySoundEffect_battle_bombFlightPhase(SOUND_HIT_BOMB_1, effect.sound_param);
    spawn_bomb_hit_region(bomb);
}

/* One frame of a thrown bomb: launch it, or move it along its arc until it lands.
 * While airborne, the target panel blinks. */
void bomb_flight_phase(BattleObject *bomb) {
    if (bomb->CurPhase == 0) {
        bomb_launch(bomb);
    } else {
        u32 xVelocity = bomb->XVelocity;
        bomb->XCoord = bomb->XCoord + xVelocity;
        u32 zVelocity = bomb->ZVelocity;
        bomb->ZCoord = bomb->ZCoord + zVelocity;
        call_object_setPanelsFromCoordinates_battle_bombFlightPhase(bomb);

        s32 timeLeft = bomb->Timer - 1;
        bomb->Timer = timeLeft;
        if (timeLeft <= 0) {
            bomb_land(bomb);
            bomb->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return;
        }
    }

    /* Highlight the target panel for 4 frames out of every 8. */
    u32 blinkTimer = bomb->Timer2 + 1;
    bomb->Timer2 = blinkTimer;
    if (!(blinkTimer & BLINK_HIDDEN_BIT)) {
        call_object_highlightPanel_battle_bombFlightPhase(bomb->ExtraWord64, bomb->ExtraWord68);
    }
}

/* battle_bombFlightPhase(r5 = bomb object) */
Next battle_bombFlightPhase(void) {
    bomb_flight_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType53Object ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define BATTLE_OBJECT_TYPE53_ID 0x53

/* Spawn type 3 object 0x53 on a panel, with the parent's alliance and facing.
 * spawnZ and spawnParams are passed straight through to the spawner.
 * The third value of the result is the element, or the parent's alliance and
 * facing once an object was spawned. */
SpawnType53Result spawn_type53_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                      BattleObject *parent, u32 damageWord, u32 extraVars) {
    u32 elementOrFacing = element;
    SpawnedBattleObject spawned = spawn_type3(BATTLE_OBJECT_TYPE53_ID, panelY, element, spawnZ, spawnParams);

    if (spawned.object != NULL) {
        /* spawn_type3 returns the new object as a u32 address: its result type
         * needs a BattleObject pointer before this conversion can be removed */
        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->DamageAndStaminaDamageCounterDisabler = damageWord;
        object->ExtraWord60 = extraVars;

        elementOrFacing = parent->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = elementOrFacing;
    }
    return (SpawnType53Result){panelX, panelY, elementOrFacing, (uintptr_t)parent};
}

Next battle_spawnType53Object(void) {
    SpawnType53Result result = spawn_type53_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R2 = result.panelY;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelTarget ── */
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);
FrontDirection front_direction_of(BattleObject *obj);
PositiveRngResult step_positive_rng(void);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);

enum {
    PICK_FIXED_CANDIDATES = 4,
    PANEL_LIST_SIZE_ai_pickRandomPanelTarget = 0x28, /* room for the candidate panels, one byte each */
    MIRROR_COLUMN_SUM_ai_pickRandomPanelTarget = 7,  /* a column and its mirror image add up to this */
    PANEL_COLUMN_MASK_ai_pickRandomPanelTarget = 7,  /* packed panel: column in the low bits */
    PANEL_ROW_SHIFT_ai_pickRandomPanelTarget = 4,    /* packed panel: row in the high nibble */
    FIRST_COLUMN_ai_pickRandomPanelTarget = 1,
    LAST_COLUMN_ai_pickRandomPanelTarget = 6,
    SCAN_START_COLUMN_LEFT_ai_pickRandomPanelTarget = 3,
    SCAN_START_COLUMN_RIGHT_ai_pickRandomPanelTarget = 4
};

/* Choose the panel an AI object aims at. Candidates are packed as x | (y << 4) into `list`:
 * four fixed panels, then the panels passing the alliance's filter, scanned column by column.
 * With Param2 clear, the panel stored in ExtraVars is kept while the current panel is valid. */
PanelTarget_ai_pickRandomPanelTarget pick_random_panel_target_ai_pickRandomPanelTarget(BattleObject *object) {
    u8 list[PANEL_LIST_SIZE_ai_pickRandomPanelTarget];
    PanelTarget_ai_pickRandomPanelTarget target;

    if (object->Param2 == 0) {
        BattleObject *source = object->ExtraObject60;
        target.x = source->PanelX;
        target.y = source->PanelY;
        if (check_current_panel(object).resultX != 0) {
            return target;
        }
    }

    u32 count = 0;
    for (u32 i = 0; i < PICK_FIXED_CANDIDATES; i++) {
        u32 x = aim_fixed_panels[i].column;
        u32 y = aim_fixed_panels[i].row;
        /* The original loads the alliance here but then tests x, so x is always mirrored. */
        if (x != 0) {
            x = MIRROR_COLUMN_SUM_ai_pickRandomPanelTarget - x;
        }
        list[count] = x | (y << PANEL_ROW_SHIFT_ai_pickRandomPanelTarget);
        count++;
    }

    /* scan from this side's starting column, moving against the object's front direction */
    s32 step = -front_direction_of(object).facing_multiplier;
    const Rec_byte_80CEE28 *filter = &byte_80CEE28[object->Alliance];
    u32 requiredFlags = filter->unk_00;
    u32 forbiddenFlags = filter->unk_04;
    s32 column = object->Alliance != 0 ? SCAN_START_COLUMN_RIGHT_ai_pickRandomPanelTarget
                                       : SCAN_START_COLUMN_LEFT_ai_pickRandomPanelTarget;

    do {
        u32 found = scan_panel_column(column, list + count, requiredFlags, forbiddenFlags).count;
        if (found == 0) {
            break;
        }
        count += found;
        column += step;
    } while (column >= FIRST_COLUMN_ai_pickRandomPanelTarget && column <= LAST_COLUMN_ai_pickRandomPanelTarget);

    u32 index = bios_divide(step_positive_rng().value, count).remainder;
    u32 panel = list[index];
    target.x = panel & PANEL_COLUMN_MASK_ai_pickRandomPanelTarget;
    target.y = panel >> PANEL_ROW_SHIFT_ai_pickRandomPanelTarget;
    return target;
}

/* ai_pickRandomPanelTarget(r5 = battle object) -> r0 = panel x, r1 = panel y */
Next ai_pickRandomPanelTarget(void) {
    PanelTarget_ai_pickRandomPanelTarget target =
        pick_random_panel_target_ai_pickRandomPanelTarget(G(BattleObject, R5));
    R0 = target.x;
    R1 = target.y;
    RETURN_TO_CALLER();
}

/* ── battle_spawnBombHitRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    BattleObject *region;
    u32 panel_y, element, spawn_flags, template_addr;
    bool carry, overflow;
} call_object_spawnCollisionRegion_result_battle_spawnBombHitRegion;

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_spawnBombHitRegion
call_object_spawnCollisionRegion_battle_spawnBombHitRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5,
                                                           u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_spawnBombHitRegion){
        region.object,      region.panel_x, region.panel_y, region.element, (u32)(uintptr_t)region.template_object,
        region.flag_b != 0, false};
}

#define BOMB_HIT_REGION_PARAMS 0x0A050101
#define BOMB_HIT_REGION_COLORS 0x3
#define BOMB_HIT_REGION_TIMER  5

/* Spawn a short-lived hit region on the bomb's panel with its element and damage. */
void spawn_bomb_hit_region(BattleObject *bomb) {
    u32 panel_x = bomb->PanelX;
    u32 panel_y = bomb->PanelY;
    u32 element = bomb->Element;
    u32 damage = bomb->DamageAndStaminaDamageCounterDisabler;

    BattleObject *region =
        call_object_spawnCollisionRegion_battle_spawnBombHitRegion(panel_x, panel_y, element, 0, BOMB_HIT_REGION_PARAMS,
                                                                   bomb, damage, BOMB_HIT_REGION_COLORS)
            .region;

    if (region != NULL) {
        region->Timer = BOMB_HIT_REGION_TIMER;
    }
}

/* battle_spawnBombHitRegion(r5 = bomb object) */
Next battle_spawnBombHitRegion(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_bomb_hit_region(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0x54_80CEE78 ── */
void init_object(BattleObject *obj);
void step_object_after_hit(u32 r4, BattleObject *object, u32 r7, u32 r8);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of this object: run the handler for CurState (set up the
 * sprite and collision, step after a hit, or destroy), then advance its sprite
 * with the paused-aware sprite update. */
static void update_object_t3_0x54_80CEE78(BattleObject *obj, u32 object_addr, u32 hit_step_value, u32 hit_step_addr,
                                          u32 collision_addr) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object(obj);
        break;
    case CUR_STATE_UPDATE:
        step_object_after_hit(hit_step_value, obj, hit_step_addr, collision_addr);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* past the handler table: out of domain */
        break;
    }

    /* The palette, last-value and flag inputs only feed leftovers that are not used here. */
    step_paused_sprite(obj);
}

/* t3_0x54_80CEE78(r5 = battle object) -> r5 */
Next t3_0x54_80CEE78(void) {
    u32 object = R5, saved_r4 = R4;
    update_object_t3_0x54_80CEE78(G(BattleObject, R5), object, R4, R7, R8);
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_80CEE9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80CEE9C(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_sub_80CEE9C(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80CEE9C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80CEE9C(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80CEE9C(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

void update_direction_flip_from_panel(BattleObject *obj_addr);
/* generated wrapper: battleObject_updateDirectionFlipFromPanel_80CF080 calls its typed function update_direction_flip_from_panel directly (C values, no guest registers) */
static inline void call_sub_80CF080(BattleObject *obj_addr) {
    update_direction_flip_from_panel(obj_addr);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80CEE9C(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80CEE9C(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_sub_80CEE9C(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80CEE9C(BattleObject *obj) {
    release_battle_object_memory(obj);
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_sub_80CEE9C(CollisionData *r0, u32 table_self, u32 table_target,
                                                             u32 hit_modifier, BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 present_collision_data(BattleObject *battle_object);

/* Starting HP for each variant (Param1), stored as 2-byte entries. */
#define HP_TABLE byte_80CEE70

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80CEE9C = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80CEE9C = 0x10,
    OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollision_80CEE9C = 0x1D,
    OBJECT_SELF_COLLISION_TYPE = 0x13,
    OBJECT_TARGET_COLLISION_TYPE = 0x14,
    OBJECT_HIT_MODIFIER = 3
};

/* Initialize this battle object: place it on its panel, set up its sprite,
 * give it HP according to its variant, and register its collision data.
 * The object frees itself if no collision data can be allocated. */
void init_object(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_sub_80CEE9C(obj);
    obj->Z16 = 0;

    /* load the sprite, with no shadow */
    call_sprite_load_sub_80CEE9C(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80CEE9C,
                                 OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80CEE9C,
                                 OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollision_80CEE9C,
                                 ((ObjectHeader *)obj));
    call_sprite_noShadow_sub_80CEE9C(((ObjectHeader *)obj));
    (obj)->Flags = (obj)->Flags | OBJECT_FLAG_VISIBLE;

    /* start on animation 0 with palette 0 */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_sub_80CEE9C(0, ((ObjectHeader *)obj));
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    call_sprite_setPalette_sub_80CEE9C(0, ((ObjectHeader *)obj));
    call_sub_80CF080(obj);
    call_sprite_setFlip_sub_80CEE9C(call_object_getFlip_sub_80CEE9C(obj), (uintptr_t)obj);

    u32 hp = HP_TABLE[obj->Param1].unk_00;
    obj->HP = hp;
    obj->MaxHP = hp;

    CollisionData *collision = call_object_createCollisionData_sub_80CEE9C(obj);
    if (collision == 0) {
        call_object_freeMemory_sub_80CEE9C(obj);
        return;
    }

    call_object_setupCollisionData_sub_80CEE9C(collision, OBJECT_SELF_COLLISION_TYPE, OBJECT_TARGET_COLLISION_TYPE,
                                               OBJECT_HIT_MODIFIER, obj);
    present_collision_data(obj);

    /* advance to the update state (also clears action, phase and phase-initialized) */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initSpriteAndCollision_80CEE9C(r5 = battle object) */
Next battleObject_initSpriteAndCollision_80CEE9C(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_object(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_stepAfterHit ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageResult object_apply_damage(u32 r0, u32 r2, BattleObject *r5);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 object_wait_timer_state(BattleObject *object, u32 previous_value);
u32 step_random_column_attack(BattleObject *obj, u32 previous_result);
u32 wait_phase_step(BattleObject *object, u32 carriedValue);
u32 despawn_after_timer_phase(BattleObject *obj, u32 leftover_value);

/* CurAction is a byte offset into the handler table off_80CEF4C */
enum {
    ACTION_WAIT_TIMER_object_stepAfterHit = 0x0,
    ACTION_RANDOM_COLUMN_ATTACK = 0x4,
    ACTION_WAIT_PHASE = 0x8,
    ACTION_DESPAWN_AFTER_TIMER = 0xC,
};

/* Run the handler of the object's current action.
 * Returns the value the handler hands on to the collision presentation. */
static u32 run_current_action(BattleObject *self) {
    u32 action = self->CurAction;
    u32 handler = off_80CEF4C[action / sizeof(*off_80CEF4C)];
    u32 collision_flags = handler;

    switch (action) {
    case ACTION_WAIT_TIMER_object_stepAfterHit:
        collision_flags = object_wait_timer_state(self, handler);
        break;
    case ACTION_RANDOM_COLUMN_ATTACK:
        collision_flags = step_random_column_attack(self, handler);
        break;
    case ACTION_WAIT_PHASE:
        collision_flags = wait_phase_step(self, handler);
        break;
    case ACTION_DESPAWN_AFTER_TIMER:
        collision_flags = despawn_after_timer_phase(self, handler);
        break;
    default: /* outside the handler table */
        break;
    }
    return collision_flags;
}

/* Per-frame step of an object after hit processing: refresh its collision, apply the damage it
 * took, run its current action (unless time is stopped), then show the collision results.
 * If the battle check returns nonzero or the damage result is "less than zero", the object is
 * destroyed. */
static void step_hit_object(BattleObject *self, u32 hit_step_value) {
    remove_collision_data_object_removeCollisionData(self);
    spawn_collision_effect(self);
    bool destroy = check_battle_over().result != 0;

    if (!destroy) {
        DamageResult damage = object_apply_damage(0, 0, self);
        u32 a = damage.flags.a;
        u32 b = damage.flags.b;
        bool overflow = (((a ^ b) & (a ^ (a - b))) >> 31) != 0;
        /* signed "less than", with the overflow left by the damage routine */
        destroy = ((s32)damage.check_result < 0) != overflow;
    }

    if (destroy) {
        clear_collision_region_object_clearCollisionRegion(self);
        self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (battle_time_stop_flag() == 0) {
        /* time is running */
        run_current_action(self);
    }

    present_collision_data(self);
}

void step_object_after_hit(u32 hit_step_value, BattleObject *object, u32 hit_step_address, u32 collision_address) {
    step_hit_object(object, hit_step_value);
}

/* object_stepAfterHit(r4, r5 = battle object, r7, r8) */
Next object_stepAfterHit(void) {
    u32 saved_r4 = R4;
    step_object_after_hit(R4, G(BattleObject, R5), R7, R8);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitTimerState ── */
enum {
    WAIT_PHASE_COUNTING = 4, /* CurPhase once the timer has been started */
    WAIT_NEXT_ACTION = 4,    /* CurAction entered when the wait is over */
    WAIT_BASE_FRAMES = 0x14  /* added to the per-Param1 delay */
};

/* Wait state of a battle object: on the first frame, start a timer whose length
 * depends on Param1; afterwards count it down and move to the next action when
 * it runs out.
 * Returns WAIT_BASE_FRAMES on the setup frame, else previous_value unchanged. */
u32 object_wait_timer_state(BattleObject *object, u32 previous_value) {
    if (object->CurPhase == 0) {
        object->CurPhase = WAIT_PHASE_COUNTING;

        u32 variant = object->Param1;
        u32 delay = dword_80CEF8C[variant];
        object->Timer = delay + WAIT_BASE_FRAMES;
        return WAIT_BASE_FRAMES;
    }

    s32 timeLeft = object->Timer - 1;
    object->Timer = timeLeft;

    if (timeLeft <= 0) {
        object->CurAction = WAIT_NEXT_ACTION;
        /* also clears PhaseInitialized */
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return previous_value;
}

/* battle_objectWaitTimerState(r5 = battle object) -> r1 */
Next battle_objectWaitTimerState(void) {
    R1 = object_wait_timer_state(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_stepRandomColumnAttack ── */
PositiveRngResult step_positive_rng(void);
FrontDirection front_direction_of(BattleObject *obj);
SpawnT3Result spawn_t3_then_init(u32 owner_obj, u32 spawn_a, u32 spawn_b, u32 arg3, u32 arg4, BattleObject *init_arg,
                                 u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ATTACK_COUNT = 3,
    ATTACK_INTERVAL = 10,
    ATTACK_ANIM = 1,
    PHASE_ATTACKING = 4,
    ACTION_FINISHED = 8,
    HEIGHT_INDEX_MASK = 3,
    COLUMN_ATTACK_SPAWN_PARAM = 0xC,
    SFX_ATTACK = 0xB9
};

/* Strike the panel directly in front of the attacker three times,
 * choosing a random height for each strike. */
u32 step_random_column_attack(BattleObject *obj, u32 previous_result) {
    /* Start the animation and strike immediately on the first frame. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = PHASE_ATTACKING;
        obj->CurAnim = ATTACK_ANIM;
        obj->Timer2 = ATTACK_COUNT;
        obj->Timer = 0;
    }

    /* Wait out the interval between strikes. */
    s32 delay = obj->Timer - 1;
    obj->Timer = delay;
    if (delay > 0) {
        return previous_result;
    }

    obj->Timer = ATTACK_INTERVAL;

    /* Pack one of the four possible heights into bits 16–23. */
    u32 height_index = step_positive_rng().value & HEIGHT_INDEX_MASK;
    u32 height = dword_80CEFF8[height_index] << 16;

    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 column = direction + obj->PanelX;
    u32 row = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    SpawnT3Result spawned = spawn_t3_then_init(column, row, element, height, COLUMN_ATTACK_SPAWN_PARAM, obj, damage);
    play_sound_effect(SFX_ATTACK, spawned.out_second);

    s32 strikes_left = obj->Timer2 - 1;
    obj->Timer2 = strikes_left;
    if (strikes_left > 0) {
        return spawned.out_first;
    }

    obj->CurAction = ACTION_FINISHED;
    obj->CurPhaseAndPhaseInitialized = 0;
    return spawned.out_first;
}

Next battle_stepRandomColumnAttack(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R1 = step_random_column_attack(G(BattleObject, R5), R1);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitPhaseStep ── */
/* Wait step of a battle object's action. On entry it starts animation 3 and
 * sets the wait timer from a per-Param1 table. It then counts the timer down
 * and, once it expires, moves the object to action 0xC.
 * Returns the duration table's address on the setup frame, else the carried
 * value unchanged. */
u32 wait_phase_step(BattleObject *object, u32 carriedValue) {
    if (object->CurPhase == 0) {
        /* first frame: start the animation and the timer */
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;

        u8 variant = object->Param1;
        u8 duration = dword_80CF02C[variant];
        object->Timer = duration;
        return A_dword_80CF02C;
    }

    s32 timeLeft = object->Timer - 1;
    object->Timer = timeLeft;
    if (timeLeft <= 0) {
        /* done waiting: switch action and reset the phase */
        object->CurAction = CUR_ACTION_WAIT_TIMER;
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return carriedValue;
}

/* Battle object in, carried value in and out. */
Next battle_objectWaitPhaseStep(void) {
    R1 = wait_phase_step(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── object_despawnAfterTimerPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_object_despawnAfterTimerPhase(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

enum {
    DESPAWN_PHASE_COUNTDOWN = 4, /* CurPhase value while the despawn timer runs */
};

/* Despawn the object after a short delay.
 * First call (phase 0): switch to the despawn animation and start a 15-frame timer.
 * Later calls: count the timer down; when it expires, remove the object's collision
 * region and move it to the destroy state.
 * Returns the new phase on the first call, leftover_value unchanged while the timer
 * is still running, and the collision-clear call's result once it expires. */
u32 despawn_after_timer_phase(BattleObject *obj, u32 leftover_value) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = DESPAWN_PHASE_COUNTDOWN;
        obj->CurAnim = CUR_ANIM_SETTLE;
        obj->Timer = BATTLE_OBJECT_TIMER_FIFTEEN_FRAME_WAIT;
        return DESPAWN_PHASE_COUNTDOWN;
    }

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left > 0) {
        return leftover_value;
    }

    u32 clear_result = call_object_clearCollisionRegion_object_despawnAfterTimerPhase(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return clear_result;
}

/* object_despawnAfterTimerPhase(r5 = battle object) -> r1 */
Next object_despawnAfterTimerPhase(void) {
    R1 = despawn_after_timer_phase(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_initObjectType54 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    TYPE54_OBJECT_INDEX = 0x54 /* type 3 object that this function spawns */
};

/* Spawn a type 3 object (ID 0x54) on the given panel with the given element, on the
 * parent's side and facing the same way, and let it update during time stop.
 * The panel Y, element and the two extra spawn arguments are also handed to the spawn
 * routine.
 * Returns the parent's alliance/direction halfword, or the element if no object could
 * be spawned. */
u32 init_object_type54(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                       u32 damageWord, u32 extraWord) {
    BattleObject *object = spawn_type3(TYPE54_OBJECT_INDEX, panelY, element, spawnArg3, spawnArg4).object;
    u32 allianceAndFlip;

    if (object == NULL) {
        return element;
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damageWord;
    object->ExtraWord60 = extraWord;

    allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return allianceAndFlip;
}

/* battle_initObjectType54(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 * r5 = parent object, r6 = damage, r7 = extra vars) -> r3; r5 stays the parent */
Next battle_initObjectType54(void) {
    u32 parent = R5;
    R3 = init_object_type54(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, R7);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateDirectionFlipFromPanel_80CF080 ── */
/* Panel columns that change how the facing is chosen. */
enum {
    LEFT_EDGE_COLUMN = 1,
    LEFT_OF_REFERENCE_COLUMN = 4,
    RIGHT_EDGE_COLUMN_battleObject_updateDirectionFlipFromPanel_80CF080 = 6
};

/* Choose which way the object faces, based on the panel column it is in:
 * - columns 1 and 6 (the field edges) face according to alliance;
 * - column 4 is flipped only when it is left of the reference column;
 * - any other column is flipped only when it is right of the reference column. */
void update_direction_flip_from_panel(BattleObject *obj) {
    u32 panel_x = obj->PanelX;
    u32 flip;

    if (panel_x == LEFT_EDGE_COLUMN) {
        flip = obj->Alliance;
    } else if (panel_x == RIGHT_EDGE_COLUMN_battleObject_updateDirectionFlipFromPanel_80CF080) {
        flip = obj->Alliance ^ 1;
    } else {

        Rec_update_direction_flip_from_panel_extra_vars *reference =
            (Rec_update_direction_flip_from_panel_extra_vars *)obj->ExtraBytes60;
        u32 ref_x = reference->unk_12;

        if (panel_x == LEFT_OF_REFERENCE_COLUMN) {
            flip = panel_x < ref_x;
        } else {
            flip = panel_x > ref_x;
        }
    }

    obj->DirectionFlip = flip;
}

/* battleObject_updateDirectionFlipFromPanel_80CF080(r5 = battle object) */
Next battleObject_updateDirectionFlipFromPanel_80CF080(void) {
    update_direction_flip_from_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x57_80CF5C8 ── */
void init_battle_object_sub_80CF5EC(BattleObject *object);
void update_attack_object_sub_80CF658(BattleObject *object);
void destroy_object_after_clearing_region(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Type-3 object 0x57: run the handler for its current state, then step its
 * sprite in paused mode. The slide_* values are handed on to the slide-off step. */
static void update_type3_object_57(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_sub_80CF5EC(object);
        break;
    case CUR_STATE_UPDATE:
        update_attack_object_sub_80CF658(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_after_clearing_region(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }

    /* the sprite step's entry values only feed leftovers that nothing here reads */
    step_paused_sprite(object);
}

/* t3_0x57_80CF5C8(r5 = object) -> r5 */
Next t3_0x57_80CF5C8(void) {
    u32 object = R5;
    update_type3_object_57(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_80CF5EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80CF5EC(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_sub_80CF5EC(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80CF5EC(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80CF5EC(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80CF5EC(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80CF5EC(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80CF5EC(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_sub_80CF5EC(BattleObject *object) {
    return create_collision_data(object).data;
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_sub_80CF5EC(CollisionData *r0, u32 table_self, u32 table_target,
                                                             u32 hit_modifier, BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_sub_80CF5EC(u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);

UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    SPAWN_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80CF5EC = 0x80,
    SPAWN_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80CF5EC = 8,
    SPAWN_SPRITE_INDEX_battleObject_initSpriteAndCollision_80CF5EC = 0x12,
    SPAWN_ANIMATION_battleObject_initSpriteAndCollision_80CF5EC = 0x1A,
    SPAWN_SPRITE_PALETTE = 0,
    SPAWN_COLLISION_SELF_TYPE_battleObject_initSpriteAndCollision_80CF5EC = 6,
    SPAWN_COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80CF5EC = 5,
    SPAWN_COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80CF5EC = 1,
    SPAWN_COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollision_80CF5EC = 0xFF
};

/* Set up a newly spawned battle object: place it on its panel, load its sprite and
 * animation, and give it collision data. If no collision slot is free, clear the
 * owner's reference to this object and free it. */
void init_battle_object_sub_80CF5EC(BattleObject *object) {
    call_object_setCoordinatesFromPanels_sub_80CF5EC(object);
    object->Z16 = BATTLE_OBJ_Z16_SPAWN_INIT;

    object = call_sprite_load_sub_80CF5EC(SPAWN_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80CF5EC,
                                          SPAWN_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80CF5EC,
                                          SPAWN_SPRITE_INDEX_battleObject_initSpriteAndCollision_80CF5EC,
                                          ((ObjectHeader *)object));
    call_sprite_noShadow_sub_80CF5EC(((ObjectHeader *)object));
    object->Flags |= OBJECT_FLAG_VISIBLE;

    object->CurAnim = SPAWN_ANIMATION_battleObject_initSpriteAndCollision_80CF5EC;
    object->CurAnimCopy = SPAWN_ANIMATION_battleObject_initSpriteAndCollision_80CF5EC;
    call_sprite_setAnimation_sub_80CF5EC(SPAWN_ANIMATION_battleObject_initSpriteAndCollision_80CF5EC,
                                         ((ObjectHeader *)object));
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    call_sprite_setPalette_sub_80CF5EC(SPAWN_SPRITE_PALETTE, ((ObjectHeader *)object));
    call_sprite_setFlip_sub_80CF5EC(call_object_getFlip_sub_80CF5EC(object), (uintptr_t)object);

    CollisionData *collision = call_object_createCollisionData_sub_80CF5EC(object);
    if (collision != 0) {
        call_object_setupCollisionData_sub_80CF5EC(
            collision, SPAWN_COLLISION_SELF_TYPE_battleObject_initSpriteAndCollision_80CF5EC,
            SPAWN_COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80CF5EC,
            SPAWN_COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80CF5EC, object);
        call_object_setCollisionHitEffect_sub_80CF5EC(
            SPAWN_COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollision_80CF5EC, object);
        present_collision_data(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    } else {
        /* ExtraVars points at the owner's handle to this object */
        u32 *owner_handle = object->ExtraWords60;
        *owner_handle = 0;
        release_battle_object_memory(object);
    }
}

/* battleObject_initSpriteAndCollision_80CF5EC(r5 = battle object) */
Next battleObject_initSpriteAndCollision_80CF5EC(void) {
    u32 saved_r4 = R4;
    init_battle_object_sub_80CF5EC(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_updateSlideOffObject_80CF658 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
bool find_object_for_alliance(BattleObject *self);
u32 battle_time_stop_flag(void);
u32 slide_off_field_update(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

enum { DRILL_OWNER_ACTION = 0xD }; /* the related object's action during which it exists */

/* PhaseInitialized: what the hit on the opponent found */
enum { DRILL_HIT_NOTHING = 1, DRILL_HIT_TARGET = 2 };

static bool drill_owner_attacks(BattleObject *drill) {
    return drill->RelatedObject1Ptr->CurAction == DRILL_OWNER_ACTION;
}

/* Ends the object and clears the word with which its owner waits for it. */
static void end_drill(BattleObject *drill) {
    *drill->ExtraWords60 = 0;
    drill->CurState = CUR_STATE_DESTROY;
}

/* Per-frame update of an object that slides off the field while its related object attacks. A hit on the
 * opponent's side is noted in PhaseInitialized, and the object ends on the next frame. It also ends when
 * the attack or the battle is over, or after another stopping hit. Time stop holds it. */
void update_attack_object_sub_80CF658(BattleObject *drill) {
    remove_collision_data_object_removeCollisionData(drill);
    spawn_collision_effect(drill);

    if (drill_owner_attacks(drill) && drill->PhaseInitialized != 0) {
        end_drill(drill);
        return;
    }
    if (!drill_owner_attacks(drill) || check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(drill);
        end_drill(drill);
        return;
    }

    u32 hit_flags = drill->CollisionDataPtr->FlagsFromCollision;
    bool opponent_hit = (hit_flags & off_80CF6F4[drill->Alliance]) != 0;
    if (!opponent_hit && (hit_flags & dword_80CF6FC) != 0) {
        clear_collision_region_object_clearCollisionRegion(drill);
        end_drill(drill);
        return;
    }
    if (opponent_hit) {
        drill->PhaseInitialized = find_object_for_alliance(drill) ? DRILL_HIT_TARGET : DRILL_HIT_NOTHING;
        clear_collision_region_object_clearCollisionRegion(drill);
        return;
    }
    if (battle_time_stop_flag() == 0 && drill->CurAction == 0) { /* the handler table has one entry */
        slide_off_field_update(drill);
    }
    present_collision_data(drill);
}

/* battle_updateSlideOffObject_80CF658(r5 = battle object) */
Next battle_updateSlideOffObject_80CF658(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    update_attack_object_sub_80CF658(G(BattleObject, R5));
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_slideOffFieldUpdate ── */
FrontDirection front_direction_of(BattleObject *obj);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Distance an object covers while sliding off the field (16.16 fixed point, 40 pixels). */
#define SLIDE_DISTANCE (0x28 << 16)

/* Slide a battle object forward until its timer runs out or it leaves the valid panels,
 * then remove its collision, clear the owner's reference and destroy it.
 * While still sliding, returns the second result of the panel check;
 * on destruction, returns the address of the owner's reference. */
u32 slide_off_field_update(BattleObject *object) {
    if (object->CurPhase == 0) {
        /* First frame: set the velocity toward the front and time the slide. */
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

        u32 direction = front_direction_of(object).facing_multiplier;
        u32 speed = byte_80CF75C[object->Param1];
        object->XVelocity = speed * direction;
        object->Timer = bios_divide(SLIDE_DISTANCE, speed).quotient;
    }

    s32 timer = object->Timer - 1;
    object->Timer = timer;

    if (timer > 0) {
        object->XCoord += object->XVelocity;

        update_object_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);

        call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(object);
        if (panel.resultX != 0) {
            return panel.resultY;
        }
    }

    clear_collision_region_object_clearCollisionRegion(object);

    u32 *owner_reference = object->ExtraWords60;
    *owner_reference = 0;
    object->CurState = CUR_STATE_DESTROY;
    return (uintptr_t)owner_reference;
}

/* battle_slideOffFieldUpdate(r5 = battle object) -> r1 */
Next battle_slideOffFieldUpdate(void) {
    R1 = slide_off_field_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_destroyAfterClearRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_destroyAfterClearRegion(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_object_destroyAfterClearRegion(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Remove a battle object: clear the collision region it occupies, then free
 * the object itself. */
void destroy_object_after_clearing_region(BattleObject *object) {
    call_object_clearCollisionRegion_object_destroyAfterClearRegion(object);
    call_object_genericDestroy_object_destroyAfterClearRegion(object);
}

/* object_destroyAfterClearRegion(r5 = battle object); r5 is left as object_genericDestroy leaves it */
Next object_destroyAfterClearRegion(void) {
    destroy_object_after_clearing_region(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelAttackObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_ATTACK_OBJECT_INDEX = 0x57, /* type 3 object index of the panel attack */
    PANEL_ATTACK_HEADER_FLAG = 0x10   /* object header flag set on every spawned one */
};

/* Spawn a panel attack object at (panelX, panelY) on behalf of `parent`.
 * The new object takes the parent's alliance and facing, and its address is
 * written to `objectSlot`.
 * The spawner itself is given panelY, element, spawnArg3 and spawnArg4.
 * The result holds, in order: panelX (the header flag if an object was spawned),
 * element (the parent's alliance and facing if spawned), and the parent. */
PanelAttackSpawnResult spawn_panel_attack_object_battle_spawnPanelAttackObject(
    u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
    u32 damage, /* damage and stamina damage / counter disabler */
    u32 *objectSlot) /* also stored as the object's ExtraVars */ {
    SpawnedBattleObject spawned = spawn_type3(PANEL_ATTACK_OBJECT_INDEX, panelY, element, spawnArg3, spawnArg4);
    BattleObject *object;
    u32 allianceAndFlip;

    if (spawned.object == 0) { /* no free object */
        return (PanelAttackSpawnResult){panelX, element, (uintptr_t)parent};
    }

    /* the spawner returns the new object's address as a number */
    object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;
    object->RelatedObject1Ptr = parent;
    object->ExtraWord60 = (uintptr_t)objectSlot;
    *objectSlot = (uintptr_t)spawned.object;

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return (PanelAttackSpawnResult){PANEL_ATTACK_HEADER_FLAG, allianceAndFlip, (uintptr_t)parent};
}

Next battle_spawnPanelAttackObject(void) {
    PanelAttackSpawnResult result = spawn_panel_attack_object_battle_spawnPanelAttackObject(
        R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u32, R7));
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_findObjectForAlliance ── */
u32 get_colliding_objects(BattleObject **dest, s32 destSize, BattleObject *object);

enum { ALLIANCE_SEARCH_MAX_OBJECTS = 4 };

/* Look through the objects colliding with `self` for one whose collision flags carry the
 * bit for self's alliance (table off_80CF7E8). The first match is stored as self's
 * RelatedObject2. Returns whether one was found. */
bool find_object_for_alliance(BattleObject *self) {
    BattleObject *colliding[ALLIANCE_SEARCH_MAX_OBJECTS];
    u32 count = get_colliding_objects(colliding, sizeof(colliding), self);

    for (u32 i = 0; i < count; i++) {
        const CollisionData *collision = colliding[i]->CollisionDataPtr;

        if (collision != NULL && (collision->SelfCollisionTypeFlags & off_80CF7E8[self->Alliance])) {
            self->RelatedObject2Ptr = colliding[i];
            return true;
        }
    }
    return false;
}

/* battle_findObjectForAlliance(r5 = battle object) -> r0 = found (0/1) */
Next battle_findObjectForAlliance(void) {
    R0 = find_object_for_alliance(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
