/*
 * battle/chips/spoutman_chip.c
 * The SpoutMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x9_80B94BC ── */
/* the handlers of off_80B94D4 (typed functions, called directly) */
void init_default_battle_object(BattleObject *object);
void run_current_action_sub_80B951E(BattleObject *object, u32 shared_param, u32 attack_param, u32 fire_saved_first,
                                    u32 fire_saved_second, bool carry, bool overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of this battle object: run the handler for its current
 * state (init, active or free), then advance its sprite unless time is stopped. */
static void update_object_t1_0x9_80B94BC(BattleObject *object, ObjectHeader *header, u32 palette_record,
                                         u32 attack_param, u32 fire_saved_first, u32 fire_saved_second, bool carry,
                                         bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_default_battle_object(object);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_sub_80B951E(object, 0, attack_param, fire_saved_first, fire_saved_second, false, false);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }
    advance_sprite_timestop(header, header, object, palette_record, attack_param, carry, overflow);
}

/* t1_0x9_80B94BC(battle object in R5) */
Next t1_0x9_80B94BC(void) {
    u32 object = R5;
    update_object_t1_0x9_80B94BC(G(BattleObject, R5), G(ObjectHeader, R5), R2, R3, R4, R6, CARRY_FLAG(),
                                 OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectDefault ── */
/* Arguments of sprite_load for the default battle object sprite. */
enum {
    DEFAULT_SPRITE_LOAD_FLAGS_battle_initObjectDefault = 0x80,
    DEFAULT_SPRITE_CATEGORY_battle_initObjectDefault = 8,
    DEFAULT_SPRITE_INDEX_battle_initObjectDefault = 6,
};

void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

/* Default setup for a newly spawned battle object: place it on its panel, load its
 * sprite with animation 0, palette 0 and the object's facing, then move it to the
 * update state. */
void init_default_battle_object(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    set_coordinates_from_panels(object);
    object->Z16 = 0;

    load_object_sprite_sprite_load(DEFAULT_SPRITE_LOAD_FLAGS_battle_initObjectDefault,
                                   DEFAULT_SPRITE_CATEGORY_battle_initObjectDefault,
                                   DEFAULT_SPRITE_INDEX_battle_initObjectDefault, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    u32 facing = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(facing, (uintptr_t)object);

    /* Also resets the action, phase and phase-initialized bytes. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initObjectDefault(input: the battle object) */
Next battle_initObjectDefault(void) {
    u32 object = R5;
    init_default_battle_object(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurActionHandler_80B951E ── */
void update_landing_phase(BattleObject *object, u32 sound_param);
void sub_80B95AC_update(BattleObject *obj, bool carry, bool overflow);
void play_anim_then_next(BattleObject *object);
FireAttackOutcome fire_attack_and_wait(BattleObject *obj, u32 entry_r3, u32 entry_r4, u32 entry_r6);
void update_linked_panel_attack(u32 r3, BattleObject *obj);
ColumnAttackResult run_column_attack_phase(u32 r1, u32 r2, u32 r3, BattleObject *obj);
void update_timed_effect_battleObject_runTimedEffectDestroyStep_80B971E(BattleObject *obj);

/* Byte offsets into the action handler table, as stored in CurAction. */
enum {
    ACTION_LANDING = 0x0,
    ACTION_WAIT_THEN_PICK_COLUMN = 0x4,
    ACTION_PLAY_ANIM = 0x8,
    ACTION_FIRE_ATTACK = 0xC,
    ACTION_LINKED_PANEL_ATTACK = 0x10,
    ACTION_COLUMN_ATTACK = 0x14,
    ACTION_TIMED_EFFECT_DESTROY = 0x18
};

/* Run the handler for the battle object's current action (landing, play animation,
 * column attack, ...). CurAction is a byte offset into the handler pointer table. The
 * remaining parameters are values from our caller that some handlers take over. */
void run_current_action_sub_80B951E(BattleObject *object, u32 shared_param, u32 attack_param, u32 fire_saved_first,
                                    u32 fire_saved_second, bool carry, bool overflow) {
    u32 action = object->CurAction;
    u32 handler_address = off_80B9530[action >> 2];

    switch (action) {
    case ACTION_LANDING:
        update_landing_phase(object, shared_param);
        break;
    case ACTION_WAIT_THEN_PICK_COLUMN:
        sub_80B95AC_update(object, carry, overflow);
        break;
    case ACTION_PLAY_ANIM:
        play_anim_then_next(object);
        break;
    case ACTION_FIRE_ATTACK:
        fire_attack_and_wait(object, attack_param, fire_saved_first, fire_saved_second);
        break;
    case ACTION_LINKED_PANEL_ATTACK:
        update_linked_panel_attack(attack_param, object);
        break;
    case ACTION_COLUMN_ATTACK:
        /* this handler also receives its own code address */
        run_column_attack_phase(handler_address, shared_param, attack_param, object);
        break;
    case ACTION_TIMED_EFFECT_DESTROY:
        update_timed_effect_battleObject_runTimedEffectDestroyStep_80B971E(object);
        break;
    default:
        break; /* past the end of the table: the game never stores such an action */
    }
}

/* battleObject_runCurActionHandler_80B951E(r5 = battle object); outputs are whatever the action handler leaves */
Next battleObject_runCurActionHandler_80B951E(void) {
    u32 object = R5;
    run_current_action_sub_80B951E(G(BattleObject, R5), R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_landingPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_landingPhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_landingPhase(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

enum {
    /* How long the landing pose is held, in frames. */
    LANDING_FRAMES = 6,
    /* Panel parameter bits that must both be set to pick the wait-animation action. */
    LANDING_PANEL_MASK = 0x10010,
    /* Sound effect played when the landing starts. */
    LANDING_SOUND_EFFECT = 0x94,
    /* Spawn helper used by the landing: table group, entry and argument. */
    LANDING_SPAWN_GROUP = 2,
    LANDING_SPAWN_KIND = 6,
    LANDING_SPAWN_ARG = 1
};

/* Landing phase of a battle object: on the first frame, start the landing
 * animation, sound and spawn helper; once the timer runs out, pick the next
 * action from the panel underneath. */
void update_landing_phase(BattleObject *object, u32 sound_param) {
    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
        call_PlaySoundEffect_battle_landingPhase(LANDING_SOUND_EFFECT, sound_param);
        dispatch_spawn_helper(LANDING_SPAWN_GROUP, LANDING_SPAWN_KIND, LANDING_SPAWN_ARG, object);
        object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;
        object->TimerAndTimer2 = LANDING_FRAMES;

        return;
    }

    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;
    if ((s32)remaining > 0) {
        return;
    }

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 panel_bits = call_object_getPanelParameters_battle_landingPhase(panel_x, panel_y) & LANDING_PANEL_MASK;

    if (panel_bits == LANDING_PANEL_MASK) {
        object->CurAction = CUR_ACTION_WAIT_ANIM;
    } else {
        object->CurAction = CUR_ACTION_LANDING;
    }
    object->CurPhaseAndPhaseInitialized = 0;
}

/* battle_landingPhase(r5 = battle object) */
Next battle_landingPhase(void) {
    u32 object = R5;
    update_landing_phase(G(BattleObject, R5), R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_waitThenPickColumnAction_80B95AC ── */
/* Frames waited in the first phase before checking the panel. */
#define SUB_80B95AC_WAIT_FRAMES 30

#define SUB_80B95AC_ALLIANCE0_COLUMN_LIMIT      2
#define SUB_80B95AC_OTHER_ALLIANCE_COLUMN_LIMIT 5

#define SUB_80B95AC_ACTION_PAST_LIMIT 8    /* object is past its alliance's column limit */
#define SUB_80B95AC_ACTION_IN_RANGE   0x10 /* object is within its alliance's column limit */

/* Wait 30 frames, then pick the object's next action from its column:
 * action 8 if it is past its alliance's column limit, otherwise action 0x10.
 * The aux value, carry and overflow are the entry values, kept on the paths
 * that do not change them. */
void sub_80B95AC_update(BattleObject *obj, bool carry, bool overflow) {
    if (obj->CurPhase == 0) {
        /* First frame: start the wait. */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = 0;
        obj->TimerAndTimer2 = SUB_80B95AC_WAIT_FRAMES;

        /* Carry and overflow are untouched: choose compare operands that
         * reproduce them. */
        return;
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    if ((s32)remaining > 0) {
        return;
    }

    u32 panel_x = obj->PanelX;
    u32 alliance = obj->Alliance;
    u32 limit_x;
    bool past_limit;

    if (alliance == 0) {
        limit_x = SUB_80B95AC_ALLIANCE0_COLUMN_LIMIT;
        past_limit = panel_x > limit_x;
    } else {
        limit_x = SUB_80B95AC_OTHER_ALLIANCE_COLUMN_LIMIT;
        past_limit = panel_x < limit_x;
    }

    obj->CurAction = past_limit ? SUB_80B95AC_ACTION_PAST_LIMIT : SUB_80B95AC_ACTION_IN_RANGE;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next battleObject_waitThenPickColumnAction_80B95AC(void) {
    sub_80B95AC_update(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_actionPlayAnimThenNext ── */
enum {
    PLAY_ANIM_PHASE_WAIT = 4,
    PLAY_ANIM_ANIMATION = 0x13,
    PLAY_ANIM_FRAMES = 0x14,
    PLAY_ANIM_NEXT_ACTION_battle_actionPlayAnimThenNext = 0xC
};

/* Battle action: start an animation, hold it for its duration, then move on to the next action. */
void play_anim_then_next(BattleObject *object) {
    s32 frames_left;

    if (object->CurPhase == 0) {
        object->CurPhase = PLAY_ANIM_PHASE_WAIT;
        object->CurAnim = PLAY_ANIM_ANIMATION;
        object->Timer = PLAY_ANIM_FRAMES;
        return;
    }

    /* count down */
    frames_left = object->Timer - 1;
    object->Timer = frames_left;

    if (frames_left <= 0) {
        object->CurAction = PLAY_ANIM_NEXT_ACTION_battle_actionPlayAnimThenNext;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battle_actionPlayAnimThenNext(void) {
    play_anim_then_next(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_fireAttackAndWait_80B961A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *spawn_attack_object_with_source(u32 panelX, u32 panelY, u32 element, u32 spawnParam3, u32 spawnParam4,
                                              u32 damageDisabler, BattleObject *sourceObj);
/* generated wrapper: t3_spawnAttackObjectWithSource calls its typed function spawn_attack_object_with_source directly (C values, no guest registers) */
static inline void call_t3_spawnAttackObjectWithSource(u32 panelX, u32 panelY, u32 element, u32 spawnParam3,
                                                       u32 spawnParam4, u32 sourceObj, u32 damageDisabler) {
    spawn_attack_object_with_source(panelX, panelY, element, spawnParam3, spawnParam4, damageDisabler,
                                    G(BattleObject, sourceObj));
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_fireAttackAndWait_80B961A(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* battleObject_fireAttackAndWait_80B961A (080B961A-080B966C, bn6f asm31.s:2991). Attack state machine
 * for one battle object. On the first frame it enters the wait phase, plays the attack animation,
 * spawns the attack and its effect, plays the fire sound, and starts the wait timer. On later frames
 * it counts the timer down; when it reaches zero it moves the object to its next action. */

enum {
    ATTACK_PHASE_WAIT = 4,
    ATTACK_ANIMATION = 0x14,
    ATTACK_WAIT_FRAMES = 0x3C,
    ATTACK_SPAWN_PARAM_KIND = 4,
    ATTACK_EFFECT_PARAMS = 0x2A, /* effect parameters before the facing is added */
    EFFECT_SPAWN_HEIGHT = 0,
    SFX_ATTACK_FIRE = 0x2E + 0xFF,
    ATTACK_END_ACTION = 0x18
};

#define SIGN_BIT_battleObject_fireAttackAndWait_80B961A         0x80000000u
#define LARGEST_POSITIVE_battleObject_fireAttackAndWait_80B961A 0x7FFFFFFFu

/* A pair of operands whose comparison gives the requested carry and overflow. */
static void cmp_operands_for_carry_overflow(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry) {
        if (overflow) {
            *a = SIGN_BIT_battleObject_fireAttackAndWait_80B961A;
            *b = LARGEST_POSITIVE_battleObject_fireAttackAndWait_80B961A;
        } else {
            *a = 1;
            *b = 0;
        }
    } else {
        if (overflow) {
            *a = 1;
            *b = SIGN_BIT_battleObject_fireAttackAndWait_80B961A;
        } else {
            *a = 0;
            *b = 1;
        }
    }
}

FireAttackOutcome fire_attack_and_wait(BattleObject *obj, u32 attack_param, u32 saved_first, u32 saved_second) {
    FireAttackOutcome out;
    u32 timer;

    out.saved_r4 = saved_first;
    out.saved_r6 = saved_second;

    if (obj->CurPhase == 0) {
        /* First frame: enter the wait phase and fire. */
        u32 panel_x, panel_y, element, damage_word, flip, effect_params, x, y, sum;
        SoundQueueFlags sound;
        bool carry, overflow;

        obj->CurPhase = ATTACK_PHASE_WAIT;
        obj->CurAnim = ATTACK_ANIMATION;

        panel_x = obj->PanelX;
        panel_y = obj->PanelY;
        element = obj->Element;
        damage_word = obj->DamageAndStaminaDamageCounterDisabler;

        /* The new attack takes over the object's damage word. */
        call_t3_spawnAttackObjectWithSource(panel_x, panel_y, element, attack_param, ATTACK_SPAWN_PARAM_KIND,
                                            (uintptr_t)obj, damage_word);

        /* The effect faces the same way as the object. */
        flip = call_object_getFlip_battleObject_fireAttackAndWait_80B961A(obj);
        effect_params = ATTACK_EFFECT_PARAMS | (flip << 8);

        x = obj->XCoord;
        y = obj->YCoord;
        spawn_effect_object_0(x, y, EFFECT_SPAWN_HEIGHT, effect_params);

        sound = play_sound_effect(SFX_ATTACK_FIRE, y);

        obj->Timer = ATTACK_WAIT_FRAMES;

        /* Carry and overflow of the addition that the sound call ends on. */
        sum = sound.lhs + sound.rhs;
        carry = sum < sound.lhs;
        overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
        cmp_operands_for_carry_overflow(carry, overflow, &out.cmp_a, &out.cmp_b);
        return out;
    }

    /* Later frames: count the wait timer down. */
    timer = obj->Timer;
    obj->Timer = timer - 1;

    out.cmp_a = timer;
    out.cmp_b = 1;

    if ((s32)(timer - 1) > 0) {
        /* Still waiting. */
        return out;
    }

    /* Timer expired: end the attack and reset the phase. */
    obj->CurAction = ATTACK_END_ACTION;
    obj->CurPhaseAndPhaseInitialized = 0;
    return out;
}

/* Thin adapter. The object pointer and the two saved values are put back after the call. */
Next battleObject_fireAttackAndWait_80B961A(void) {
    u32 object = R5;
    FireAttackOutcome out = fire_attack_and_wait(G(BattleObject, R5), R3, R4, R6);
    R4 = out.saved_r4;
    R5 = object;
    R6 = out.saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_runLinkedPanelAttackStep_80B966C ── */
PanelChildSpawn spawn_panel_child(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                  BattleObject *linkedObj, u32 *childSlot);

/* Countdown timer values of the attack. */
enum {
    ATTACK_DURATION_sub_80B966C = 0x42, /* timer value when the attack starts */
    ATTACK_ANIM2_FRAME = 0x39,          /* switch to the second animation */
    ATTACK_SIGNAL_FRAME = 0x1B          /* signal the linked object */
};

/* Spawn arguments of the linked panel object. */
enum { LINKED_PANEL_SPAWN_Y = 0x60, LINKED_PANEL_SPAWN_PARAMS = 4 };

/* One frame of an object's attack action. First frame: start the animation, spawn a linked panel
 * object on this object's panel (its pointer is kept in the object's first extra word) and start the
 * timer. Later frames: count down, change animation, signal the linked object, and finally move on
 * to action 0x14. */
void update_linked_panel_attack(u32 spawnZ, BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_WAIT_TIMER;

        spawn_panel_child(obj->PanelX, obj->PanelY, LINKED_PANEL_SPAWN_Y, spawnZ, LINKED_PANEL_SPAWN_PARAMS, obj,
                          &obj->ExtraWord60);

        obj->Timer = ATTACK_DURATION_sub_80B966C;

        return;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == ATTACK_ANIM2_FRAME) {
        obj->CurAnim = CUR_ANIM_COUNTDOWN;
    } else if (timer == ATTACK_SIGNAL_FRAME) {
        BattleObject *linked = obj->ExtraObject60;
        if (linked != NULL) {
            linked->PhaseInitialized = 1;
        }
    } else if (timer <= 0) {
        /* Attack finished: next action, starting from phase 0. */
        obj->CurAction = CUR_ACTION_MOVE_FINISH;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* r4, r5 and r7 are preserved across the spawn call. */
Next battleObject_runLinkedPanelAttackStep_80B966C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    update_linked_panel_attack(R3, G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runColumnAttackPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_runColumnAttackPhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 find_filtered_column_ahead(BattleObject *object);

LinkedPanelSpawnOutcome spawn_linked_object_on_panel(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                     u32 spawn_params, BattleObject *source, u32 counter_disabler);
typedef struct {
    u32 object;
    u32 x_or_link_flag;
    u32 y_or_header_flags;
    u32 element_or_alliance;
    bool z;
    bool n;
    bool c;
    bool v;
} call_battle_spawnLinkedObjectOnPanel_80C6EE0_result;
/* generated wrapper: battle_spawnLinkedObjectOnPanel_80C6EE0 calls its typed function spawn_linked_object_on_panel directly (C values, no guest registers) */
static inline call_battle_spawnLinkedObjectOnPanel_80C6EE0_result call_battle_spawnLinkedObjectOnPanel_80C6EE0(
    u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *source, u32 counter_disabler) {
    LinkedPanelSpawnOutcome result =
        spawn_linked_object_on_panel(panel_x, panel_y, element, spawn_z, spawn_params, source, counter_disabler);
    return (call_battle_spawnLinkedObjectOnPanel_80C6EE0_result){result.object,
                                                                 result.x_or_link_flag,
                                                                 result.y_or_header_flags,
                                                                 result.element_or_alliance,
                                                                 result.flag_value == 0,
                                                                 (s32)result.flag_value < 0,
                                                                 false,
                                                                 false};
}

enum {
    COLUMN_ATTACK_SOUND = 0x189,      /* sound played when the attack starts */
    COLUMN_ATTACK_FRAMES = 0x5A,      /* how long the attacker holds its pose */
    LINKED_OBJECT_SPAWN_Z = 4,        /* spawn height of the attack object */
    LINKED_OBJECT_PARAM_LOW_BYTE = 4, /* low byte of the attack object's parameter word */
    LINKED_OBJECT_ATTACK_OVER = 2     /* phase step that tells the attack object to finish */
};

#define FLAG_SIGN_BIT_battle_runColumnAttackPhase                                                                      \
    0x80000000u                       /* a negative value; added to itself it carries and overflows */
#define FLAG_MAX_POSITIVE 0x7FFFFFFFu /* largest positive value; adding one overflows */
#define FLAG_MINUS_ONE    0xFFFFFFFFu /* adding one carries without overflow */

/* The flags are encoded as the operands of an ADDS (for C and V) and a result
 * value (for N and Z). */
static void encode_flags(ColumnAttackResult *out, bool n, bool z, bool c, bool v) {
    if (c) {
        out->carryA = v ? FLAG_SIGN_BIT_battle_runColumnAttackPhase : FLAG_MINUS_ONE;
        out->carryB = v ? FLAG_SIGN_BIT_battle_runColumnAttackPhase : 1;
    } else {
        out->carryA = v ? FLAG_MAX_POSITIVE : 0;
        out->carryB = v ? 1 : 0;
    }
    out->nzValue = z ? 0 : (n ? FLAG_SIGN_BIT_battle_runColumnAttackPhase : 1);
}

/* First frame: strike the pose, play the sound and spawn the attack object
 * for the column ahead. Later frames: count down, then end the action. */
ColumnAttackResult run_column_attack_phase(u32 handlerAddress, u32 soundParam, u32 attackParam, BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_COLUMN_ATTACK;
        call_PlaySoundEffect_battle_runColumnAttackPhase(COLUMN_ATTACK_SOUND, soundParam);
        obj->Timer = COLUMN_ATTACK_FRAMES;

        u32 column = find_filtered_column_ahead(obj);
        /* spawn parameter: column in bits 16+, duration in bits 8-15, a fixed low byte */
        u32 params = (column << 16) | (obj->Timer << 8) | LINKED_OBJECT_PARAM_LOW_BYTE;
        u32 panelX = obj->PanelX;
        u32 panelY = obj->PanelY;
        u32 element = obj->Element;
        u32 damage = obj->DamageAndStaminaDamageCounterDisabler;
        call_battle_spawnLinkedObjectOnPanel_80C6EE0_result spawn = call_battle_spawnLinkedObjectOnPanel_80C6EE0(
            panelX, panelY, element, LINKED_OBJECT_SPAWN_Z, params, obj, damage);

        /* the result starts with the four values the spawn leaves, in order */
        ColumnAttackResult spawned = {spawn.object, spawn.x_or_link_flag, spawn.y_or_header_flags,
                                      spawn.element_or_alliance};
        encode_flags(&spawned, spawn.n, spawn.z, spawn.c, spawn.v);
        return spawned;
    }

    u32 timer = obj->Timer;
    u32 countdown = timer - 1;
    obj->Timer = countdown;

    u32 linkedSignal = handlerAddress;
    bool finished = timer <= 1;
    if (finished) {
        obj->CurAnim = 0;

        /* tell the linked object, if any, that the attack is over */
        BattleObject *linked = obj->ExtraObject60;
        if (linked != NULL) {
            linkedSignal = LINKED_OBJECT_ATTACK_OVER;
            linked->PhaseInitialized = linkedSignal;
        }

        obj->CurAction = CUR_ACTION_LANDING;
        countdown = 0;
        obj->CurPhaseAndPhaseInitialized = countdown;
    }

    ColumnAttackResult counted = {countdown, linkedSignal, soundParam, attackParam};
    /* carry comes from the timer decrement (clear only if the timer was already 0) */
    encode_flags(&counted, false, finished, timer >= 1, false);
    return counted;
}

/* battle_runColumnAttackPhase(r5 = battle object) */
Next battle_runColumnAttackPhase(void) {
    u32 savedR4 = R4, savedR6 = R6;
    ColumnAttackResult result = run_column_attack_phase(R1, R2, R3, G(BattleObject, R5));
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R4 = savedR4, R6 = savedR6;
    SET_FLAGS_ADD(result.carryA, result.carryB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battleObject_runTimedEffectDestroyStep_80B971E ── */
void teardown_run(u32 kind, u32 slot, u32 entry_r5);

enum {
    TIMED_EFFECT_TEARDOWN_KIND = 2,    /* selects the teardown handler sub-table */
    TIMED_EFFECT_TEARDOWN_NAME_ID = 6, /* selects the handler within that sub-table */
};

/* Timed battle object: on the first tick start animation 4 with an 8-frame timer,
 * then count down; when the timer runs out, tear the object down, turn off its
 * collision and switch it to the destroy state. */
void update_timed_effect_battleObject_runTimedEffectDestroyStep_80B971E(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_DESPAWN;
        obj->TimerAndTimer2 = BATTLE_OBJECT_TIMER_EFFECT_DESTROY;
        return;
    }

    if (obj->Timer-- != 0) {
        return;
    }

    teardown_run(TIMED_EFFECT_TEARDOWN_KIND, TIMED_EFFECT_TEARDOWN_NAME_ID, (uintptr_t)obj);

    obj->CollisionDataPtr->Enabled = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next battleObject_runTimedEffectDestroyStep_80B971E(void) {
    update_timed_effect_battleObject_runTimedEffectDestroyStep_80B971E(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnType9WithProps ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PROPS_OBJECT_INDEX = 9, /* which type-1 object this spawner creates */
};

/* Spawn type-1 object #9 on a panel as a child of `parent`. The child takes the
 * parent's alliance and facing, plus the given damage and collision data, and
 * the collision data is enabled. Returns the new object, or 0 if none could be
 * spawned. */
BattleObject *spawn_type9_with_props(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                     BattleObject *parent, u32 damage, CollisionData *collision) {
    /* the spawn position is taken from panelY, element and spawnZ */
    SpawnedBattleObject spawned = spawn_type1(PROPS_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        return spawned.object;
    }

    /* the spawn result still carries the new object as a u32 */
    BattleObject *object = spawned.object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->CollisionDataPtr = collision;
    collision->Enabled = 1;

    return spawned.object;
}

/* object_spawnType9WithProps(r0 = panel X, r1 = panel Y, r2 = element, r3 = spawn Z,
 * r4 = spawn params, r5 = parent object, r6 = damage, r7 = collision data) -> r0 = object */
Next object_spawnType9WithProps(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_type9_with_props(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_findFilteredColumnAhead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_findFilteredColumnAhead(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 param2, u32 param3);
/* generated wrapper: object_getPanelsInColumnFiltered calls its typed function scan_panel_column directly (C values, no guest registers) */
static inline u32 call_object_getPanelsInColumnFiltered_battle_findFilteredColumnAhead(u32 object, u32 param2,
                                                                                       u32 param3, u8 *panel_id_list) {
    return scan_panel_column(object, panel_id_list, param2, param3).count;
}

enum { FIRST_BATTLE_COLUMN = 1, LAST_BATTLE_COLUMN = 6 };

enum { PANEL_LIST_SIZE_battle_findFilteredColumnAhead = 0x28 }; /* bytes the original keeps on the stack for it */

/* Scan forward until a panel passes the alliance's filter or the scan reaches
 * the edge of the battlefield. Return the last column examined. */
u32 find_filtered_column_ahead(BattleObject *object) {
    _Alignas(u32) u8 panel_list[PANEL_LIST_SIZE_battle_findFilteredColumnAhead];
    u32 direction = call_object_getFrontDirection_battle_findFilteredColumnAhead(object);

    for (u32 step = 1;; step++) {
        u32 column = object->PanelX + step * direction;
        u32 alliance = object->Alliance;
        u32 required_flags = off_80B97B8[alliance];
        u32 panel_count =
            call_object_getPanelsInColumnFiltered_battle_findFilteredColumnAhead(column, required_flags, 0, panel_list);

        if (panel_count != 0) {
            return column;
        }
        if (column <= FIRST_BATTLE_COLUMN || column >= LAST_BATTLE_COLUMN) {
            return column;
        }
    }
}

/* battle_findFilteredColumnAhead(r5 = battle object) -> r0 = column */
/* register form: the panel list is a stack buffer whose guest address is passed to
 * object_getPanelsInColumnFiltered; r4/r6/r7 are overwritten by that call and restored. */
Next battle_findFilteredColumnAhead(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R0 = find_filtered_column_ahead(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
