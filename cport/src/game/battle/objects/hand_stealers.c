/*
 * battle/objects/hand_stealers.c
 * UNSURE: The three objects of power attack 0x71, which deal cards from one hand to the other side.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x4b_80C3218 ── */
void setup_battle_object_on_player_panel(BattleObject *battleObject);
void run_collision_action_step(BattleObject *object);
void destroy_battle_object_battle_destroyObject(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Run the handler for the object's current state, then tick its sprite.
 */
static void run_state_then_update(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        setup_battle_object_on_player_panel(object);
        break;
    case CUR_STATE_UPDATE:
        run_collision_action_step(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_battle_object_battle_destroyObject(object);
        break;
    default:
        /* past the end of the handler table: not a valid state */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t1_0x4b_80C3218 (080C3218): r5 = object. */
Next t1_0x4b_80C3218(void) {
    u32 object = R5;
    run_state_then_update(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_setupOnPlayerPanel_80C323C ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 placeOnPlayerPanel(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void run_collision_action_step(BattleObject *object);

enum {
    PANEL_OBJECT_SPRITE_CATEGORY_battleObject_setupOnPlayerPanel_80C323C = 0x0C,
    PANEL_OBJECT_SPRITE_INDEX_battleObject_setupOnPlayerPanel_80C323C = 0x48,
    PANEL_OBJECT_SPRITE_LOAD_FLAGS_battleObject_setupOnPlayerPanel_80C323C = 0x80,
    PANEL_OBJECT_FIRST_ANIMATION = 0,
    PANEL_OBJECT_SPAWN_SOUND = 0x112,
    PANEL_OBJECT_SELF_COLLISION_TYPE = 0x17,
    PANEL_OBJECT_TARGET_COLLISION_TYPE = 5,
    PANEL_OBJECT_HIT_MODIFIER = 0,
    PANEL_OBJECT_COLLISION_STATUS_BASE = 0x12
};

/* Sets up a battle object on the player's panel: loads its sprite and animation,
 * sets its flip, moves it onto the panel, plays the spawn sound, then creates its
 * collision data. If no collision data is created, the object's memory is freed. */
void setup_battle_object_on_player_panel(BattleObject *battleObject) {
    ObjectHeader *header = (ObjectHeader *)battleObject;

    /* Load the sprite into the object */
    sprite_decompress_temp(PANEL_OBJECT_SPRITE_CATEGORY_battleObject_setupOnPlayerPanel_80C323C,
                           PANEL_OBJECT_SPRITE_INDEX_battleObject_setupOnPlayerPanel_80C323C);
    load_object_sprite_sprite_load(PANEL_OBJECT_SPRITE_LOAD_FLAGS_battleObject_setupOnPlayerPanel_80C323C,
                                   PANEL_OBJECT_SPRITE_CATEGORY_battleObject_setupOnPlayerPanel_80C323C,
                                   PANEL_OBJECT_SPRITE_INDEX_battleObject_setupOnPlayerPanel_80C323C, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Start on the first animation */
    battleObject->CurAnim = PANEL_OBJECT_FIRST_ANIMATION;
    battleObject->CurAnimCopy = PANEL_OBJECT_FIRST_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, PANEL_OBJECT_FIRST_ANIMATION);

    /* Apply the object's facing to its sprite */
    load_sprite_animation_data_sprite_loadAnimationData(header);
    ObjectFlip flip = read_object_flip(battleObject);
    set_sprite_flip_sprite_setFlip(flip.flipped, (uintptr_t)battleObject);

    battleObject->Flags |= OBJECT_FLAG_VISIBLE;

    /* Place the object on the player's panel; the placement result is the sound's parameter */
    u32 sound_param = placeOnPlayerPanel(battleObject);
    play_sound_effect(PANEL_OBJECT_SPAWN_SOUND, sound_param);

    battleObject->Element = 0;
    battleObject->DamageAndStaminaDamageCounterDisabler = 0;

    /* No collision data means the object cannot be set up: free it and stop */
    CollisionAlloc collision = create_collision_data(battleObject);
    if (collision.data == NULL) {
        release_battle_object_memory(battleObject);
        return;
    }

    u32 frozen_self_flags = PANEL_OBJECT_TARGET_COLLISION_TYPE;
    setup_collision_data_reporting_frozen_flags(collision.data, battleObject, battleObject,
                                                PANEL_OBJECT_SELF_COLLISION_TYPE, PANEL_OBJECT_TARGET_COLLISION_TYPE,
                                                PANEL_OBJECT_HIT_MODIFIER, &frozen_self_flags);
    set_collision_status_effect(PANEL_OBJECT_COLLISION_STATUS_BASE, battleObject);
    clear_collision_region_object_clearCollisionRegion(battleObject);

    battleObject->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* The first collision step runs with the same hit modifier as the setup */
    run_collision_action_step(battleObject);
}

/* battleObject_setupOnPlayerPanel_80C323C(r5 = battle object) */
Next battleObject_setupOnPlayerPanel_80C323C(void) {
    u32 object = R5;
    setup_battle_object_on_player_panel(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_collisionActionStep ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
u32 dispatch_object_phase_battle_objectDispatchPhaseHandler(BattleObject *object);
CardDrawAnimResult dispatch_cur_phase_handler(BattleObject *object, u32 object_addr, u32 *handler_data);
u32 present_collision_data(BattleObject *battle_object);

/* CurAction values (byte offsets into the handler table) */
enum { CARD_OBJECT_APPEAR = 0, CARD_OBJECT_ACT = 4 };

/* Per-frame update: take the object's collision off the panels, run its current action and put the
 * collision back. */
void run_collision_action_step(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);

    u32 collision_flags = 0;
    switch (object->CurAction) {
    case CARD_OBJECT_APPEAR:
        collision_flags = dispatch_object_phase_battle_objectDispatchPhaseHandler(object);
        break;
    case CARD_OBJECT_ACT:
        collision_flags = dispatch_cur_phase_handler(object, (uintptr_t)object, &collision_flags).detail;
        break;
    default: /* past the handler table */
        break;
    }
    present_collision_data(object);
}

/* object_collisionActionStep(r5 = battle object) */
Next object_collisionActionStep(void) {
    run_collision_action_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchPhaseHandler ── */
u32 battle_start_next_phase_on_flag(BattleObject *object);
u32 battle_objectTickWaitTimer_step(BattleObject *obj);

/* CurPhase is a byte offset into the handler table, not a word index. */
enum { PHASE_CHECK_FRAME_FLAG = 0, PHASE_WAIT_TIMER_battle_objectDispatchPhaseHandler = 4 };

/* Runs the handler for the object's current phase. Returns the value the frame-flag
 * handler produces, or the table entry of the handler for the other phases. */
u32 dispatch_object_phase_battle_objectDispatchPhaseHandler(BattleObject *object) {
    u8 phase = object->CurPhase;
    u32 result = off_80C32EC[phase / sizeof(*off_80C32EC)];

    switch (phase) {
    case PHASE_CHECK_FRAME_FLAG:
        result = battle_start_next_phase_on_flag(object);
        break;
    case PHASE_WAIT_TIMER_battle_objectDispatchPhaseHandler:
        battle_objectTickWaitTimer_step(object);
        break;
    default: /* past the end of the table: not a valid phase */
        break;
    }
    return result;
}

/* battle_objectDispatchPhaseHandler: 080C32D8-080C32F4 THUMB
 * Dispatches the battle object on its current phase. */
Next battle_objectDispatchPhaseHandler(void) {
    R1 = dispatch_object_phase_battle_objectDispatchPhaseHandler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_onFrameFlagStartNextPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battle_onFrameFlagStartNextPhase(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

/* battle_onFrameFlagStartNextPhase: if the sprite's frame parameters have bit 0x80 set, switch the
 * object to animation 1, set its phase timer to 60 and advance it to phase 4. r1 is left as the 0x80
 * mask. */

#define FRAME_FLAG_START_PHASE 0x80u /* frame flag that starts the next phase */
#define PHASE_ANIM_INDEX       1u    /* animation set when the phase starts */
#define PHASE_START_TIMER      0x3Cu /* 60 frames */
#define PHASE_NEXT_VALUE       4u    /* value written to CurPhaseAndPhaseInitialized */

u32 battle_start_next_phase_on_flag(BattleObject *object) {
    u32 params = call_sprite_getFrameParameters_battle_onFrameFlagStartNextPhase((ObjectHeader *)object);
    u32 result;
    u32 masked_flags = params & FRAME_FLAG_START_PHASE;

    result = FRAME_FLAG_START_PHASE;

    if (masked_flags == 0) {
        return result; /* flag not set: nothing else to do */
    }

    object->CurAnim = PHASE_ANIM_INDEX;
    object->Timer = PHASE_START_TIMER;
    object->CurPhaseAndPhaseInitialized = PHASE_NEXT_VALUE;

    return result;
}

Next battle_onFrameFlagStartNextPhase(void) {
    u32 result = battle_start_next_phase_on_flag(G(BattleObject, R5));
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── battle_objectTickWaitTimer ── */
/* Count down a battle object's wait timer by one frame. When it reaches zero,
 * switch the object to the wait-animation action and reset its phase to 0.
 * Returns the timer value from before the decrement. */
u32 battle_objectTickWaitTimer_step(BattleObject *obj) {
    u32 timer_before = obj->Timer;
    u16 timer_after = timer_before - 1;

    obj->Timer = timer_after;
    if (timer_after == 0) {
        /* Timer expired: advance the action and clear the phase. */
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return timer_before;
}

/* battle_objectTickWaitTimer: 080C330E. inputs: r5 (battle object), lr. */
Next battle_objectTickWaitTimer(void) {
    u32 timer_before = battle_objectTickWaitTimer_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseHandler_80C3322 ── */
u32 spawn_effect_advance_to_phase4(BattleObject *object);
void snap_to_enemy_panel(BattleObject *object, u32 *last_value);
u32 battle_timer_tick_battle_timerCountdownStateUpdate(Rec_battle_timer_tick_battle_object *battle_object, u32 r1_in);
CardDrawAnimResult card_draw_anim_update(BattleObject *obj);
u32 update_timed_object_sub_80C3408(BattleObject *object);

/* Byte offsets into the phase handler table, as stored in the object's phase byte. */
enum {
    PHASE_SPAWN_EFFECT = 0,
    PHASE_SNAP_TO_ENEMY = 4,
    PHASE_TIMER_COUNTDOWN = 8,
    PHASE_CARD_DRAW = 0xC,
    PHASE_COUNTDOWN_AND_DESTROY = 0x10
};

/* Run the handler for the object's current phase. The phase byte is used directly as a
 * byte offset into the handler table (it is not scaled).
 * handler_data starts as the handler's address, and the handler may replace it.
 * The result carries the handler data and the object address as the handler leaves them;
 * only the card draw phase supplies the other members. */
CardDrawAnimResult dispatch_cur_phase_handler(BattleObject *object, u32 object_addr, u32 *handler_data) {
    u32 phase = object->CurPhase;

    *handler_data = off_80C3334[phase / sizeof(*off_80C3334)];

    switch (phase) {
    case PHASE_SPAWN_EFFECT:
        *handler_data = spawn_effect_advance_to_phase4(object);
        break;
    case PHASE_SNAP_TO_ENEMY:
        snap_to_enemy_panel(object, handler_data);
        break;
    case PHASE_TIMER_COUNTDOWN:
        *handler_data = battle_timer_tick_battle_timerCountdownStateUpdate(
            (Rec_battle_timer_tick_battle_object *)object, *handler_data);
        break;
    case PHASE_CARD_DRAW:
        return card_draw_anim_update(object);
    case PHASE_COUNTDOWN_AND_DESTROY:
        *handler_data = update_timed_object_sub_80C3408(object);
        break;
    default: /* past the five-entry table: out of domain */
        break;
    }
    return (CardDrawAnimResult){0, *handler_data, 0, object_addr};
}

/* battleObject_dispatchCurPhaseHandler_80C3322 (080C3322-080C3348 THUMB)
 * inputs: r5 = battle object; outputs: r1 and r5 as the phase handler leaves them */
Next battleObject_dispatchCurPhaseHandler_80C3322(void) {
    CardDrawAnimResult result = dispatch_cur_phase_handler(G(BattleObject, R5), R5, &R1);
    R1 = result.detail;
    R5 = result.object_address;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectAdvanceToPhase4 ── */
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_EFFECT_PARAMS = 0x14 /* parameter word of the effect this step spawns */
};

/* battle_spawnEffectAdvanceToPhase4 (080C3348): hide the object, spawn an
 * effect at its position, then move the object to phase 4 with a short wait. */
u32 spawn_effect_advance_to_phase4(BattleObject *object) {
    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    SpawnedBattleObject spawn =
        spawn_effect_object_0_report(object->XCoord, object->YCoord, object->ZCoord, SPAWNED_EFFECT_PARAMS);

    object->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    return spawn.list_head_or_slot_map;
}

Next battle_spawnEffectAdvanceToPhase4(void) {
    u32 object = R5;
    R1 = spawn_effect_advance_to_phase4(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_snapToEnemyPlayerPanel ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
PlayerSearch search_player_actor(u32 alliance, u32 version);

enum { SNAPPED_TIMER_FRAMES = 3, SNAPPED_PHASE = 8 };

/* Count the timer down; when it runs out, move the object onto the opposing player's panel, or destroy it if there is
 * no such player. LAST_VALUE gets what the last call leaves. */
void snap_to_enemy_panel(BattleObject *object, u32 *last_value) {
    if (--object->Timer != 0) {
        return;
    }
    PlayerSearch search = search_player_actor(object->Alliance ^ 1, 0);
    const BattleObject *player = search.found.actor;
    *last_value = search.side_bytes_or_ai_index;
    if (player == NULL) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    object->PanelX = player->PanelX;
    object->PanelY = player->PanelY;
    object->CollisionDataPtr->PanelX = player->PanelX;
    object->CollisionDataPtr->PanelY = player->PanelY;
    set_coordinates_from_panels(object);
    *last_value = object->YCoord;
    object->Y16++;
    object->Z16++;
    object->Timer = SNAPPED_TIMER_FRAMES;
    object->CurPhaseAndPhaseInitialized = SNAPPED_PHASE;
}

/* object_snapToEnemyPlayerPanel(r5 = battle object) -> r1 */
Next object_snapToEnemyPlayerPanel(void) {
    snap_to_enemy_panel(G(BattleObject, R5), &R1);
    RETURN_TO_CALLER();
}

/* ── battle_timerCountdownStateUpdate ── */
/* Battle-object timer tick. Decrements the object's 16-bit countdown timer. When it reaches zero, sets
 * flag bit 1 in the object header, switches the animation to 2 and the phase to 0xC. The flags are
 * reproduced with a compare of two values. */

#define OBJ_FLAG_TIMER_EXPIRED 0x02
#define ANIM_TIMER_EXPIRED     2
#define PHASE_TIMER_EXPIRED    0xC

u32 battle_timer_tick_battle_timerCountdownStateUpdate(Rec_battle_timer_tick_battle_object *battle_object, u32 r1_in) {
    u32 res;
    u32 timer = battle_object->Timer;
    u32 remaining = timer - 1;

    battle_object->Timer = remaining;

    if (remaining != 0) {
        /* Still counting down: the flags are those of timer - 1. */
        res = r1_in;
        return res;
    }

    /* Timer just expired: mark the object and start its expiry animation/phase. */
    {
        u32 flags = battle_object->Flags;
        battle_object->Flags = flags | OBJ_FLAG_TIMER_EXPIRED;
    }
    battle_object->CurAnim = ANIM_TIMER_EXPIRED;
    battle_object->CurPhaseAndPhaseInitialized = PHASE_TIMER_EXPIRED;

    /* C=1 and V=0 remain from the timer = 1 subtraction. */
    res = ANIM_TIMER_EXPIRED;
    return res;
}

Next battle_timerCountdownStateUpdate(void) {
    u32 res = battle_timer_tick_battle_timerCountdownStateUpdate(G(Rec_battle_timer_tick_battle_object, R5), R1);
    R1 = res;
    RETURN_TO_CALLER();
}

/* ── battle_cardDrawAnimUpdate ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_battle_cardDrawAnimUpdate(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
PlayerSearch search_player_actor(u32 alliance, u32 version);
CardDrawResult draw_card_to_hand(BattleObject *object, u32 empty_marker);

enum {
    FRAME_PARAM_DRAW_TRIGGER = 0x80, /* frame-parameter bit that marks the card-draw trigger frame */
    CARD_DRAW_SKIP_PARAM3 = 0x17E,   /* Param3 halfword that means "no card draw": animation only */
    CARD_DRAW_ANIM = 3,
    CARD_DRAW_TIMER = 0x3C,
    CARD_DRAW_PHASE = 0x10,
    COLLISION_REGION_DRAW = 1
};

/* Most negative signed word: subtracting 1 from it overflows. */
#define SIGNED_WORD_MIN_battle_cardDrawAnimUpdate 0x80000000u

typedef struct {
    u32 value;                 /* frame parameters, or the new phase once started */
    u32 detail;                /* the trigger bit, or what setting the collision region returned */
    u32 frame_index_or_marker; /* animation index, player version or empty-slot marker */
    u32 record_address;        /* sprite data, or the battle hand after a draw */
    BattleObject *object;      /* the updated object, NULL if no player was found */
    u32 flag_value;            /* the result that decides N and Z */
    u32 compare_left;          /* a comparison that gives the final N, Z, C and V */
    u32 compare_right;
} CardDrawAnimState;

/* Start the card-draw animation on the object when its sprite frame has the trigger bit.
 * If the object draws a card, it asks the opposing player's hand to draw first.
 *
 * Known difference: when no player is found, the original keeps the pushed object
 * pointer on the stack and never pops it, so its final pop returns to the object
 * address. This port does not reproduce that stray push. Real states do not reach
 * that path. The object writes still go to address 0 (BIOS, ignored), as in the original. */
static CardDrawAnimState run_card_draw_anim(BattleObject *obj) {
    CardDrawAnimState out;
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);

    out.frame_index_or_marker = frame.anim_index;
    out.record_address = (uintptr_t)frame.sprite;

    /* No trigger frame: nothing to start, return the frame parameters as they are. */
    if ((frame.attr_flags & FRAME_PARAM_DRAW_TRIGGER) == 0) {
        out.value = frame.attr_flags;
        out.detail = FRAME_PARAM_DRAW_TRIGGER;
        out.flag_value = frame.attr_flags & FRAME_PARAM_DRAW_TRIGGER;
        out.object = obj;
        /* Equal operands: zero result, no borrow, no overflow. */
        out.compare_left = 0;
        out.compare_right = 0;
        return out;
    }

    BattleObject *target = obj;
    bool carry = true;
    bool overflow = false;
    /* Param3 and the byte after it are read as one halfword. */
    if (*(const u16 *)&obj->Param3 != CARD_DRAW_SKIP_PARAM3) {
        /* Look up the opposing side's player (alliance is inverted). */
        PlayerSearch search = search_player_actor(obj->Alliance ^ 1, frame.anim_index);
        u32 left;
        u32 right;

        if (search.found.actor == NULL) {
            target = search.found.actor;
            out.frame_index_or_marker = search.version;
            left = search.found.flags_lhs;
            right = search.found.flags_rhs;
        } else {
            CardDrawResult draw = draw_card_to_hand(search.found.actor, search.version);
            out.frame_index_or_marker = draw.empty_marker;
            out.record_address = (uintptr_t)draw.hand;
            left = draw.compare_left;
            right = draw.compare_right;
        }
        carry = left >= right;
        overflow = (((left ^ right) & (left ^ (left - right))) >> 31) != 0;
    }

    target->CurAnim = CARD_DRAW_ANIM;
    target->Timer = CARD_DRAW_TIMER;
    out.detail = call_object_setCollisionRegion_battle_cardDrawAnimUpdate(COLLISION_REGION_DRAW, target);
    target->CurPhaseAndPhaseInitialized = CARD_DRAW_PHASE;

    out.value = CARD_DRAW_PHASE;
    out.flag_value = CARD_DRAW_PHASE;
    out.object = target;

    /* The phase value leaves N and Z clear; carry and overflow stay from the last comparison. */
    if (overflow) {
        out.compare_left = SIGNED_WORD_MIN_battle_cardDrawAnimUpdate;
        out.compare_right = 1;
    } else if (carry) {
        out.compare_left = CARD_DRAW_PHASE;
        out.compare_right = 0;
    } else {
        /* 0 - (-1): positive result with a borrow. */
        out.compare_left = 0;
        out.compare_right = -1;
    }
    return out;
}

CardDrawAnimResult card_draw_anim_update(BattleObject *obj) {
    CardDrawAnimState state = run_card_draw_anim(obj);
    return (CardDrawAnimResult){state.value, state.detail, state.flag_value, (uintptr_t)state.object};
}

/* battle_cardDrawAnimUpdate: r5 = object -> r0, r1, r2, r3, r5, flags */
Next battle_cardDrawAnimUpdate(void) {
    CardDrawAnimState res = run_card_draw_anim(G(BattleObject, R5));
    R0 = res.value;
    R1 = res.detail;
    R2 = res.frame_index_or_marker;
    R3 = res.record_address;
    R5 = (u32)(uintptr_t)res.object;
    SET_FLAGS_CMP(res.compare_left, res.compare_right);
    RETURN_TO_CALLER();
}

/* ── battleObject_countdownEffectAndDestroy_80C3408 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

enum {
    FRAME_PARAM_PLAY_SOUND = 0x40, /* animation frame flag that triggers the sound */
    FRAME_SOUND_ID = 0x23 + 0xFF,
    EXPIRY_EFFECT_X_DISTANCE = 8 << 16,
    EXPIRY_EFFECT_Z = 0x20 << 16,
    EXPIRY_EFFECT_PARAMS = 0x14,
};

/* Per-frame update of a timed battle object: play its frame-triggered sound and, when the
 * timer runs out, spawn an effect next to it and switch the object to its destroy state.
 * Returns what the effect spawn leaves (SpawnedBattleObject.list_head_or_slot_map), 0 while the timer runs. */
u32 update_timed_object_sub_80C3408(BattleObject *object) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
    if (frame.attr_flags & FRAME_PARAM_PLAY_SOUND) {
        play_sound_effect(FRAME_SOUND_ID, frame.anim_index);
    }

    clear_collision_region_object_clearCollisionRegion(object);

    if (--object->Timer != 0) {
        return 0;
    }

    /* The effect appears 8 pixels behind the object, relative to the enemy's side. */
    u32 direction = get_alliance_direction_object_getEnemyDirection(object).direction;
    u32 effect_x = object->XCoord - EXPIRY_EFFECT_X_DISTANCE * direction;
    u32 effect_y = object->YCoord;
    SpawnedBattleObject spawn = spawn_effect_object_0_report(effect_x, effect_y, EXPIRY_EFFECT_Z, EXPIRY_EFFECT_PARAMS);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return spawn.list_head_or_slot_map;
}

Next battleObject_countdownEffectAndDestroy_80C3408(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    R1 = update_timed_object_sub_80C3408(G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_destroyObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void free_collision_data(CollisionData *collisionData);
/* generated wrapper: object_freeCollisionData calls its typed function free_collision_data directly (C values, no guest registers) */
static inline void call_object_freeCollisionData_battle_destroyObject(u32 collisionData) {
    free_collision_data(G(CollisionData, collisionData));
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_battle_destroyObject(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* battle_destroyObject: frees a battle object's collision data and, if it has a
 * related object 1, clears that object's header flags, then frees the object's memory.
 * Flags, r0..r3 and r5 are left as object_freeMemory leaves them. */
void destroy_battle_object_battle_destroyObject(BattleObject *object) {
    call_object_freeCollisionData_battle_destroyObject((uintptr_t)object->CollisionDataPtr);

    BattleObject *related = object->RelatedObject1Ptr;
    if (related != 0) {
        related->Flags = 0;
    }

    call_object_freeMemory_battle_destroyObject(object);
}

/* battle_destroyObject: 080C3448-080C3460 THUMB, bn6f asm31.s:26977
 * inputs: r5 lr; outputs: nz c v r0 r1 r2 r3 r5 lr; preserved: r5 */
Next battle_destroyObject(void) {
    destroy_battle_object_battle_destroyObject(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_moveToPlayerPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_object_moveToPlayerPanel(u32 alliance) {
    return find_player_actor(alliance).actor;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_moveToPlayerPanel(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

#define PANEL_PARAM_TABLE   byte_80C34A8 /* two words per alliance, 8 bytes per alliance */
#define PANEL_GRID_ORIGIN_Y 0xFFEC0000   /* -20 pixels in 16.16: Y origin of the panel grid */

enum {
    FALLBACK_PANEL_COLUMN_STEP = 5, /* fallback column = alliance * 5 + 1 */
    FALLBACK_PANEL_COLUMN_OFFSET = 1,
    FALLBACK_PANEL_ROW = 2
};

/* Tries the player's own panel. Returns true and stores its coordinates
 * if the panel is valid for this alliance. */
static bool tryPlayerPanel(const BattleObject *player, u32 alliance, u32 *panelX, u32 *panelY) {
    u32 x = player->PanelX;
    u32 y = player->PanelY;
    u32 tableIndex = alliance << 3;
    u32 wantedSet = PANEL_PARAM_TABLE[tableIndex / sizeof(*PANEL_PARAM_TABLE)];
    u32 wantedClear = PANEL_PARAM_TABLE[tableIndex / sizeof(*PANEL_PARAM_TABLE) + 1];

    if (check_panel_flags(x, y, wantedSet, wantedClear).result == 0) {
        return false;
    }

    *panelX = x;
    *panelY = y;
    return true;
}

/* Puts the object on its player's panel when that panel is valid, otherwise on
 * the alliance's fallback panel, then recomputes its screen position and grounds it.
 * Returns the panel grid's Y origin, which the original hands on to its caller
 * after the position calculation. */
u32 placeOnPlayerPanel(BattleObject *object) {
    u32 alliance = object->Alliance;
    BattleObject *player = call_battle_findPlayer_object_moveToPlayerPanel(alliance);
    u32 panelX;
    u32 panelY;

    if (player == NULL || !tryPlayerPanel(player, alliance, &panelX, &panelY)) {
        panelX = object->Alliance * FALLBACK_PANEL_COLUMN_STEP + FALLBACK_PANEL_COLUMN_OFFSET;
        panelY = FALLBACK_PANEL_ROW;
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    call_object_setCoordinatesFromPanels_object_moveToPlayerPanel(object);
    object->ZCoord = 0;
    return PANEL_GRID_ORIGIN_Y;
}

Next object_moveToPlayerPanel(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R2 = placeOnPlayerPanel(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType1Obj4BWithR7Byte_80C34B8 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWN_OBJECT_INDEX_sub_80C34B8  0x4B
#define SPAWNED_OBJECT_FLAG_sub_80C34B8 0x10

/* Spawn type-1 object 0x4B and, if there is a free slot, link it: it takes the parent's alliance,
 * remembers `active_byte` as its related pointer, and that byte is set to 1.
 * Returns the new object's header flags, or 0 if nothing was spawned. */
static u32 spawn_and_link_object_sub_80C34B8(u32 x, u32 y, u32 z, u32 params,
                                             const Rec_spawn_linked_object_parent *parent, u8 *active_byte,
                                             SpawnedBattleObject *spawned, u32 *z_or_pool_end) {
    BattleObject *object;
    u32 header_flags;

    SpawnedBattleObject battle_object = spawn_type1(SPAWN_OBJECT_INDEX_sub_80C34B8, x, y, z, params);
    *z_or_pool_end = battle_object.z_or_pool_end;
    *spawned = battle_object;
    object = spawned->object;
    if (object == NULL) {
        return 0;
    }

    object->Alliance = parent->Alliance;
    object->RelatedObject1Ptr = (BattleObject *)active_byte;
    *active_byte = 1;

    header_flags = (object)->Flags | SPAWNED_OBJECT_FLAG_sub_80C34B8;
    (object)->Flags = header_flags;
    return header_flags;
}

/* Spawn the object for C callers. ACTIVE_BYTE is the parent's byte that stays set while the object lives.
 * z_or_pool_end is set from the last spawn_type1 call. */
SpawnLinkedResult_sub_80C34B8 spawn_linked_object_sub_80C34B8_with_z_or_pool_end(u32 x, u32 y, u32 z, u32 params,
                                                                                 Rec_spawn_linked_object_parent *parent,
                                                                                 u8 *active_byte, u32 *z_or_pool_end) {
    SpawnLinkedResult_sub_80C34B8 result;
    SpawnedBattleObject spawned;
    u32 header_flags = spawn_and_link_object_sub_80C34B8(x, y, z, params, parent, active_byte, &spawned, z_or_pool_end);

    result.object = (uintptr_t)spawned.object;
    result.list_head_or_object_flag = spawned.list_head_or_slot_map;
    result.slot_mask_or_header_flags = spawned.neighbor_or_slot_mask;
    result.flags = 0;
    if (spawned.object == NULL) {
        return result;
    }

    result.list_head_or_object_flag = SPAWNED_OBJECT_FLAG_sub_80C34B8;
    result.slot_mask_or_header_flags = header_flags;
    result.flags = header_flags;
    return result;
}

/* The same for callers that do not need z_or_pool_end. */
SpawnLinkedResult_sub_80C34B8 spawn_linked_object_sub_80C34B8(u32 x, u32 y, u32 z, u32 params,
                                                              Rec_spawn_linked_object_parent *parent, u8 *active_byte) {
    u32 z_or_pool_end = 0;
    return spawn_linked_object_sub_80C34B8_with_z_or_pool_end(x, y, z, params, parent, active_byte, &z_or_pool_end);
}

/* battle_spawnType1Obj4BWithR7Byte_80C34B8(r1 = x, r2 = y, r3 = z, r4 = params, r5 = parent object, r7 = active byte)
 * -> r0 = spawned object; r5 is preserved */
Next battle_spawnType1Obj4BWithR7Byte_80C34B8(void) {
    u32 parent = R5;
    SpawnLinkedResult_sub_80C34B8 result = spawn_linked_object_sub_80C34B8_with_z_or_pool_end(
        R1, R2, R3, R4, G(Rec_spawn_linked_object_parent, parent), G(u8, R7), &R3);
    R0 = result.object;
    R1 = result.list_head_or_object_flag;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t1_0x4c_80C34E0 ── */
void battle_object_init_sprite_and_launch(BattleObject *battle_object, u32 r11);
void run_current_battle_object_phase(u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                     u32 r12);
void battleObject_clearRelatedFlagsAndFree(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Values of the object's state byte: byte offsets of the handlers in the
 * original's table. */
/* Run the handler selected by the object's current state, then tick its
 * sprite. The carried values are not used here; they are handed on to the
 * handlers. */
static void update_object_for_state(BattleObject *object, u32 carried_address, u32 carried_offset, u32 carried_number,
                                    u32 carried_game_state, u32 carried_object_field, u32 carried_collision_data,
                                    u32 carried_ram_address, u32 carried_launch_value, u32 carried_bits) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        battle_object_init_sprite_and_launch(object, carried_launch_value);
        break;
    case CUR_STATE_UPDATE:
        run_current_battle_object_phase(carried_address, carried_offset, carried_number, object, carried_game_state,
                                        carried_object_field, carried_collision_data, carried_ram_address,
                                        carried_launch_value, carried_bits);
        break;
    case CUR_STATE_DESTROY:
        battleObject_clearRelatedFlagsAndFree(object);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }

    update_object_sprite_object_updateSprite(object);
}

/* Per-state object update: run the state's handler, then update the sprite.
 * The object stays the same for the caller. */
Next t1_0x4c_80C34E0(void) {
    u32 object = R5;
    update_object_for_state(G(BattleObject, R5), R2, R3, R4, R6, R7, R8, R9, R11, R12);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndLaunch_80C3504 ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 place_facing_enemy(BattleObject *obj);
void run_current_battle_object_phase(u32 sound_arg, u32 unused_offset, u32 unused_number, BattleObject *object,
                                     u32 unused_game_state, u32 unused_related_object, u32 unused_collision_data,
                                     u32 unused_address, u32 unused_zero, u32 unused_value);

enum { LAUNCHED_SPRITE_LOAD_FLAGS = 0x80, LAUNCHED_SPRITE_CATEGORY = 0xC, LAUNCHED_SPRITE_INDEX = 0x4B };

/* battleObject_initSpriteAndLaunch_80C3504: 080C3504-080C3550 THUMB, bn6f asm31.s:27088
 * Loads the object's sprite and animation, turns on its shadow, starts animation 0,
 * applies the facing, makes it visible, places and launches it, then runs the
 * object's current phase in the update state.
 * carried_value is handed on unchanged to the phase call. */
void battle_object_init_sprite_and_launch(BattleObject *battle_object, u32 carried_value) {
    ObjectHeader *header = (ObjectHeader *)battle_object;

    /* Decompress the temporary sprite graphics. The last three arguments only come back
     * in results that are not used here. */
    sprite_decompress_temp(LAUNCHED_SPRITE_CATEGORY, LAUNCHED_SPRITE_INDEX);

    /* Load the sprite and its animation data, and give it a shadow. */
    load_object_sprite_sprite_load(LAUNCHED_SPRITE_LOAD_FLAGS, LAUNCHED_SPRITE_CATEGORY, LAUNCHED_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* Start on animation 0 with the object's animation state cleared. */
    battle_object->CurAnim = 0;
    battle_object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* Apply the object's facing to the sprite. */
    ObjectFlip facing = read_object_flip(battle_object);
    SpriteFlipResult sprite_flip = set_sprite_flip_sprite_setFlip(facing.flipped, (uintptr_t)battle_object);

    battle_object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Place and launch the object, then start its state machine. */
    u32 launch_sound_arg = place_facing_enemy(battle_object);

    battle_object->ExtraWord60 = 1;
    battle_object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    run_current_battle_object_phase(launch_sound_arg, sprite_flip.sprite, 0, battle_object, 0, 0, 0, 0, carried_value,
                                    0);
}

/* Thin adapter: r5 = battle object, r11 = value handed on to the phase call. */
Next battleObject_initSpriteAndLaunch_80C3504(void) {
    u32 object = R5;
    battle_object_init_sprite_and_launch(G(BattleObject, R5), R11);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurrentPhase ── */
void run_battle_object_phase_battleObject_runPhase(BattleObject *object,
                                                   Rec_step_move_by_velocity_then_destroy_obj *moving_object,
                                                   BattleObject *object_address, u32 sound_arg);

/* battleObject_runCurrentPhase: runs the battle object's current phase handler.
 * Only the object and the sound argument are used; the other values are part of
 * the interface that callers in other files use. */
void run_current_battle_object_phase(u32 sound_arg, u32 unused_offset, u32 unused_number, BattleObject *object,
                                     u32 unused_game_state, u32 unused_related_object, u32 unused_collision_data,
                                     u32 unused_address, u32 unused_zero, u32 unused_value) {
    /* The callers' interface passes the object's address as a number, so this
     * conversion stays until that parameter is typed as BattleObject *. */

    run_battle_object_phase_battleObject_runPhase(object, (Rec_step_move_by_velocity_then_destroy_obj *)object, object,
                                                  sound_arg);
}

/* battleObject_runCurrentPhase: 080C3550, bn6f asm31.s:27123 (THUMB) */
Next battleObject_runCurrentPhase(void) {
    u32 object = R5;
    run_current_battle_object_phase(R2, R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R11, R12);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_runPhase ── */
void start_battle_object_phase(BattleObject *battle_object, u32 sound_arg);
void bounce_object_step(BattleObject *obj);
void update_object_slide(BattleObject *object);
void phase_switch_on_frame_flag(BattleObject *object);
void tickJumpTimer(BattleObject *object);
VelocityStepResult step_move_by_velocity_then_destroy(Rec_step_move_by_velocity_then_destroy_obj *obj);

/* CurPhase values: byte offsets into the phase handler table. */
enum {
    PHASE_START_TIMER_battleObject_runPhase = 0x0,
    PHASE_BOUNCE_battleObject_runPhase = 0x4,
    PHASE_SLIDE = 0x8,
    PHASE_WAIT_FRAME_FLAG = 0xC,
    PHASE_JUMP_AFTER_DELAY = 0x10,
    PHASE_MOVE_THEN_DESTROY = 0x14
};

/* Run the handler for the battle object's current phase.
 * The same object is given as a struct, as the movement step's record and as its address,
 * since the handlers take different forms. */
void run_battle_object_phase_battleObject_runPhase(BattleObject *object,
                                                   Rec_step_move_by_velocity_then_destroy_obj *moving_object,
                                                   BattleObject *object_address, u32 sound_arg) {
    switch (object->CurPhase) {
    case PHASE_START_TIMER_battleObject_runPhase:
        start_battle_object_phase(object, sound_arg);
        break;
    case PHASE_BOUNCE_battleObject_runPhase:
        bounce_object_step(object);
        break;
    case PHASE_SLIDE:
        update_object_slide(object_address);
        break;
    case PHASE_WAIT_FRAME_FLAG:
        phase_switch_on_frame_flag(object);
        break;
    case PHASE_JUMP_AFTER_DELAY:
        tickJumpTimer(object);
        break;
    case PHASE_MOVE_THEN_DESTROY:
        step_move_by_velocity_then_destroy(moving_object);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* battleObject_runPhase(r5 = battle object, r2 = passed on to the first phase's handler) */
Next battleObject_runPhase(void) {
    u32 object = R5;
    run_battle_object_phase_battleObject_runPhase(
        G(BattleObject, R5), G(Rec_step_move_by_velocity_then_destroy_obj, R5), G(BattleObject, R5), R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_startTimer20PlaySoundSetPhase4_80C3584 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80C3584(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Sound effect 0x120 (0x21 + 0xFF in the original), played when a battle object starts this phase. */
#define SOUND_EFFECT_BATTLE_OBJECT_START 0x120

enum {
    /* Frames on the timer as the object enters teardown. Not the shared attack delay:
     * no attack or spawned effect is started here. */
    TEARDOWN_TIMER_FRAMES = 20
};

/* Send the battle object into its teardown phase: set its timer, play the sound,
 * then switch the phase (not yet initialized). */
void start_battle_object_phase(BattleObject *battle_object, u32 sound_arg) {
    battle_object->Timer = TEARDOWN_TIMER_FRAMES;
    call_PlaySoundEffect_sub_80C3584(SOUND_EFFECT_BATTLE_OBJECT_START, sound_arg);
    battle_object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

/* battleObject_startTimer20PlaySoundSetPhase4_80C3584(r2 = sound arg, r5 = battle object) */
Next battleObject_startTimer20PlaySoundSetPhase4_80C3584(void) {
    start_battle_object_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleBounceObject ── */
/* battleBounceObject (080C3598): move the object by its velocity, then count
 * down its timer. When the timer runs out, flip the Z velocity, switch to
 * animation 1, reload the timer and advance the phase. */

enum {
    BOUNCE_TIMER_FRAMES = 6, /* frames before the next bounce */
    BOUNCE_ANIM_LANDING = 1,
    BOUNCE_PHASE_NEXT = 8
};

void bounce_object_step(BattleObject *obj) {
    /* Add the per-frame velocity to the position. */
    obj->XCoord += obj->XVelocity;
    obj->YCoord += obj->YVelocity;
    obj->ZCoord += obj->ZVelocity;

    /* Still bouncing until the timer expires. */
    if (--obj->Timer != 0) {
        return;
    }

    /* Timer expired: reverse the vertical motion. */
    obj->CurAnim = BOUNCE_ANIM_LANDING;
    obj->Timer = BOUNCE_TIMER_FRAMES;
    obj->ZVelocity = -obj->ZVelocity;
    obj->CurPhaseAndPhaseInitialized = BOUNCE_PHASE_NEXT;
}

/* battleBounceObject(r5 = object) */
Next battleBounceObject(void) {
    bounce_object_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_moveThenDrawCardForOpponent_80C35CE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_sub_80C35CE(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

PlayerSearch search_player_actor(u32 alliance, u32 version);
CardDrawResult draw_card_to_hand(BattleObject *object, u32 empty_marker);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80C35CE(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define KNOCKBACK_DECEL        0x40000 /* X velocity lost per frame (16.16 fixed point) */
#define KNOCKBACK_END_SFX      (0x27 + 0xFF)
#define KNOCKBACK_END_ANIM     2
#define NEXT_PHASE_sub_80C35CE 0x0C /* also clears the "phase initialized" byte */

/* Slide a battle object by its velocity, slowing it along X. When the timer runs out,
 * switch its animation, have the opposing player draw a card to hand, play a sound
 * and advance to the next phase. */
void update_object_slide(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;
    u32 x_velocity = object->XVelocity;
    u32 y_velocity = object->YVelocity;
    u32 z_velocity = object->ZVelocity;

    z += z_velocity;
    object->XCoord = x + x_velocity;
    object->YCoord = y + y_velocity;
    object->ZCoord = z;

    u32 direction = call_object_getEnemyDirection_sub_80C35CE(object);
    object->XVelocity -= KNOCKBACK_DECEL * direction;

    if (--object->Timer != 0) {
        return;
    }

    object->CurAnim = KNOCKBACK_END_ANIM;

    u32 opposing_alliance = object->Alliance ^ 1;
    /* the new Z goes in as the search's version value, which is handed on to the calls below */
    PlayerSearch search = search_player_actor(opposing_alliance, z);
    u32 sound_param = search.version;
    if (search.found.actor != NULL) {
        sound_param = draw_card_to_hand(search.found.actor, search.version).empty_marker;
    }

    call_PlaySoundEffect_sub_80C35CE(KNOCKBACK_END_SFX, sound_param);
    object->CurPhaseAndPhaseInitialized = NEXT_PHASE_sub_80C35CE;
}

/* battleObject_moveThenDrawCardForOpponent_80C35CE(r5 = battle object) */
Next battleObject_moveThenDrawCardForOpponent_80C35CE(void) {
    u32 object = R5;
    update_object_slide(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseSwitchOnFrameFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battle_objectPhaseSwitchOnFrameFlag(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

/* battle_objectPhaseSwitchOnFrameFlag: if sprite_getFrameParameters() has bit 0x80 set,
 * start the object's phase-switch animation (timer 0x4B, anim 3, phase 0x10). */

#define FRAME_SWITCH_REQUEST_BIT 0x80 /* bit in the frame parameters that requests a phase switch */
#define PHASE_SWITCH_TIMER       0x4B
#define PHASE_SWITCH_ANIM        3
#define PHASE_SWITCH_PHASE       0x10 /* phase 0, phase initialized */

void phase_switch_on_frame_flag(BattleObject *object) {
    u32 frame = call_sprite_getFrameParameters_battle_objectPhaseSwitchOnFrameFlag((ObjectHeader *)object);
    u32 requestBits = frame & FRAME_SWITCH_REQUEST_BIT;

    if (requestBits == 0) {
        return;
    }

    /* Request set: start the phase switch on the object. */
    object->Timer = PHASE_SWITCH_TIMER;
    object->CurAnim = PHASE_SWITCH_ANIM;
    object->CurPhaseAndPhaseInitialized = PHASE_SWITCH_PHASE;
}

Next battle_objectPhaseSwitchOnFrameFlag(void) {
    phase_switch_on_frame_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_launchJumpAfterDelay_80C364A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
typedef struct {
    u32 direction;
    bool c;
    bool v;
} call_object_getEnemyDirection_result_battleObject_launchJumpAfterDelay_80C364A;
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline call_object_getEnemyDirection_result_battleObject_launchJumpAfterDelay_80C364A
call_object_getEnemyDirection_battleObject_launchJumpAfterDelay_80C364A(BattleObject *object) {
    DirectionResult result = get_alliance_direction_object_getEnemyDirection(object);
    return (call_object_getEnemyDirection_result_battleObject_launchJumpAfterDelay_80C364A){
        result.direction, (u32)((u32)0) >= (u32)result.operand,
        ((((u32)((u32)0) ^ (u32)result.operand) & ((u32)((u32)0) ^ ((u32)((u32)0) - (u32)result.operand))) >> 31) != 0};
}

/* Jump timer for a battle object, as the disassembly labels it
 * battleObject_launchJumpAfterDelay_80C364A. While the timer counts down, nothing else happens. When
 * it reaches zero, the object reloads the timer, switches to animation 4, and launches a jump toward
 * the enemy: horizontal velocity along the enemy direction, upward Z velocity, and the airborne phase
 * (0x14). The pair cannot express C=0 with V=1 while N=0 and Z=0, so that combination is approximated
 * (see below). */

#define JUMP_TIMER_RELOAD    0x28
#define JUMP_ANIM_ID         4
#define JUMP_X_SPEED_PER_DIR 0xC0000 /* horizontal speed, multiplied by enemy direction */
#define JUMP_Z_VELOCITY      0x40000
#define JUMP_PHASE_AIRBORNE  0x14

void tickJumpTimer(BattleObject *object) {
    u16 timer = object->Timer;
    u32 remaining = timer - 1u; /* flags come from this 32-bit result */

    object->Timer = remaining;

    if (remaining != 0) {
        return;
    }

    /* Timer expired: restart it, set the jump animation, and launch. */
    object->Timer = JUMP_TIMER_RELOAD;
    object->CurAnim = JUMP_ANIM_ID;

    call_object_getEnemyDirection_result_battleObject_launchJumpAfterDelay_80C364A dir =
        call_object_getEnemyDirection_battleObject_launchJumpAfterDelay_80C364A(object);

    object->XVelocity = dir.direction * JUMP_X_SPEED_PER_DIR;
    object->ZVelocity = JUMP_Z_VELOCITY;
    object->CurPhaseAndPhaseInitialized = JUMP_PHASE_AIRBORNE;

    /* V is wrong there if the direction call ever returns that combination. */
}

Next battleObject_launchJumpAfterDelay_80C364A(void) {
    tickJumpTimer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_moveByVelocityThenDestroy ── */
/* Result of one velocity step: the values the original leaves behind for its caller,
 * plus the two operands of the comparison that reproduces its N/Z/C/V flags. */

/* Move the object by its velocity, count down its timer, and switch it to the
 * DESTROY state when the timer runs out. */
VelocityStepResult step_move_by_velocity_then_destroy(Rec_step_move_by_velocity_then_destroy_obj *obj) {
    /* Current position and velocity (x, y, z). */
    u32 pos_x = obj->unk_34;
    u32 pos_y = obj->unk_38;
    u32 pos_z = obj->unk_3C;
    u32 vel_x = obj->unk_40;
    u32 vel_y = obj->unk_44;
    u32 vel_z = obj->unk_48;

    /* Apply the velocity and write the new position back. */
    u32 new_x = pos_x + vel_x;
    u32 new_y = pos_y + vel_y;
    u32 new_z = pos_z + vel_z;
    obj->unk_34 = new_x;
    obj->unk_38 = new_y;
    obj->unk_3C = new_z;

    /* Count down the 16-bit lifetime timer. */
    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    VelocityStepResult s = {
        .pos_y = new_y,
        .pos_z = new_z,
        .vel_x = vel_x,
        .vel_y = vel_y,
        .vel_z = vel_z,
        .end_ptr = (uintptr_t)&obj->unk_40,
    };

    if (remaining != 0) {
        /* Still alive: flags come from comparing the old timer with 1. */
        s.ret = remaining;
        s.flag_a = timer;
        s.flag_b = 1;
    } else {
        /* Timer expired: set the state to DESTROY. The original takes N/Z from
         * the new state value, while C and V still come from the timer countdown.
         * Comparing the state with 0 gives the same N, Z, C, V. */
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        s.ret = CUR_STATE_DESTROY;
        s.flag_a = CUR_STATE_DESTROY;
        s.flag_b = 0;
    }
    return s;
}

Next object_moveByVelocityThenDestroy(void) {
    VelocityStepResult s = step_move_by_velocity_then_destroy(G(Rec_step_move_by_velocity_then_destroy_obj, R5));
    /* One statement for the register writes, then the flags and return. */
    R0 = s.ret, R1 = s.pos_y, R2 = s.pos_z, R3 = s.vel_x, R4 = s.vel_y, R6 = s.vel_z, R7 = s.end_ptr;
    SET_FLAGS_CMP(s.flag_a, s.flag_b);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedFlagsAndFree_80C36A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_battleObject_clearRelatedFlagsAndFree_80C36A0(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Clear the related-object-1 flags byte, then free this battle object's memory.
 * The flags byte is zeroed before object_freeMemory runs; r0-r3, r5 and the
 * condition flags are whatever object_freeMemory leaves behind. */
void battleObject_clearRelatedFlagsAndFree(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    related->Flags = 0;
    call_object_freeMemory_battleObject_clearRelatedFlagsAndFree_80C36A0(
        object); /* result ignored: the callee's registers and flags are kept */
}

/* battleObject_clearRelatedFlagsAndFree_80C36A0: r5 = battle object -> (callee's outputs) */
Next battleObject_clearRelatedFlagsAndFree_80C36A0(void) {
    battleObject_clearRelatedFlagsAndFree(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initPosAndVelocityFromOpponent_80C36AE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_object_getAllianceDirection(u32 alliance) {
    u32 result = alliance_direction_offset(alliance);
    return 0u - result;
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_sub_80C36AE(u32 alliance) {
    return find_player_actor(alliance).actor;
}

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_sub_80C36AE(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

/* Places a battle object at the opposing side's player, shifted in X by that
 * side's facing direction and raised in Z, then launches it toward the enemy.
 * Returns the new Z coordinate. */
#define SIDE_SPACING_X    0xF0 /* X shift per direction step, placed in the high half-word */
#define SPAWN_RAISE_Z     0x70 /* added to Z, placed in the high half-word */
#define LAUNCH_SPEED_X    0xC0000
#define LAUNCH_VELOCITY_Z 0xFFFC0000u

u32 place_facing_enemy(BattleObject *obj) {
    u32 opposing = obj->Alliance ^ 1;

    u32 side_direction = call_object_getAllianceDirection(opposing);
    BattleObject *player = call_battle_findPlayer_sub_80C36AE(opposing);

    u32 x = player->XCoord + ((SIDE_SPACING_X * side_direction) << 16);
    u32 y = player->YCoord;
    u32 z = player->ZCoord + (SPAWN_RAISE_Z << 16);

    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;

    /* Last call: its C/V flags are what the caller sees. */
    u32 facing = call_object_getEnemyDirection_sub_80C36AE(obj);
    obj->XVelocity = facing * LAUNCH_SPEED_X;
    obj->ZVelocity = LAUNCH_VELOCITY_Z;
    obj->YVelocity = 0;

    return z;
}

/* battleObject_initPosAndVelocityFromOpponent_80C36AE(r5 = battle object) -> r2 (new Z); c/v from object_getEnemyDirection */
Next battleObject_initPosAndVelocityFromOpponent_80C36AE(void) {
    R2 = place_facing_enemy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── tickDownWord60Reload32_80C3700 ── */
/*
 * tickDownWord60Reload32_80C3700: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C3700-080C3710
 * THUMB, bn6f asm31.s:27395). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C3700_typed) */
static Next L_tickDownWord60Reload32_80C3700(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080C3700: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C3702: ldr r0, [r5,#0x60] */
    r0 = LD32(r5 + 0x60);
    /* 080C3704: sub r0, #1 */
    r0 = r0 - 1;
    nz = r0;
    /* 080C3706: str r0, [r5,#0x60] */
    ST32(r5 + 0x60, r0);
    /* 080C3708: bne locret_80C370E */
    if (COND_NE) {
        goto L_080C370E;
    }
    /* 080C370A: mov r0, #0x20 */
    r0 = 0x20;
    /* 080C370C: str r0, [r5,#0x60] */
    ST32(r5 + 0x60, r0);
L_080C370E:;
    /* 080C370E: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80C3700_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_tickDownWord60Reload32_80C3700);
    LR = return_address;
}

/*
 * tickDownWord60Reload32_80C3700(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next tickDownWord60Reload32_80C3700(void) {
    sub_80C3700_typed(R5);
    return DONE;
}

/* ── battle_spawnLinkedObject4C ── */
/* Spawn the type 1 object INDEX as a child of PARENT: it takes the parent's alliance, keeps the address of the
 * parent's state byte, which is marked as active, and is updated during time stop. */
StateByteChildSpawn spawn_linked_object(u32 index, u32 x, u32 y, u32 z, u32 params, const BattleObject *parent,
                                        u8 *state_byte, u32 *last_spawn_value) {
    SpawnedBattleObject spawned = spawn_type1(index, x, y, z, params);
    BattleObject *object = spawned.object;
    *last_spawn_value = spawned.z_or_pool_end;
    if (object == NULL) {
        return (StateByteChildSpawn){NULL, spawned.list_head_or_slot_map};
    }
    object->Alliance = parent->Alliance;
    object->RelatedObject1Ptr = (BattleObject *)state_byte; /* this kind of object keeps the byte's address there */
    *state_byte = 1;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    return (StateByteChildSpawn){object, OBJECT_FLAG_UPDATE_DURING_TIMESTOP};
}

/* battle_spawnLinkedObject4C(r1 to r4 = spawn arguments, r5 = parent, r7 = address of its state byte) -> r0, r1, r3 */
Next battle_spawnLinkedObject4C(void) {
    StateByteChildSpawn spawned =
        spawn_linked_object(LINKED_OBJECT_4C, R1, R2, R3, R4, G(BattleObject, R5), G(u8, R7), &R3);
    R0 = (uintptr_t)spawned.object;
    R1 = spawned.slot_map_or_flag;
    RETURN_TO_CALLER();
}

/* ── t1_0x4d_80C3734 ── */
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
void init_on_ally_panel(BattleObject *object);
void run_current_phase_handler(BattleObject *object);
void free_related_object1(BattleObject *battleObject);

/* Runs the handler for the object's current state, then refreshes its sprite. */
static void update_object_state_t1_0x4d_80C3734(BattleObject *object, u32 palette_record, u32 frame_data,
                                                u32 carry_overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_on_ally_panel(object);
        break;
    case CUR_STATE_UPDATE:
        run_current_phase_handler(object);
        break;
    case CUR_STATE_DESTROY:
        free_related_object1(object);
        break;
    default:
        break; /* no handler: outside the table */
    }

    update_object_sprite_frame(object, palette_record, frame_data, carry_overflow);
}

/* t1_0x4d_80C3734: 080C3734-080C3758 THUMB
 * inputs:  r5 = object, r11 for the init handler, r2/r3/c/v for the sprite update
 * outputs: r5 = object */
Next t1_0x4d_80C3734(void) {
    u32 object = R5, saved_r6 = R6;
    update_object_state_t1_0x4d_80C3734(G(BattleObject, object), R2, R3,
                                        ((u32)CARRY_FLAG() << 31) | ((u32)(CARRY_FLAG() != OVERFLOW_FLAG()) << 30));
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initOnAllyPanel_80C3758 ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void teleport_to_ally_panel(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_current_phase_handler(BattleObject *object);

/* Spawn state of a battle object that appears on an ally panel: load its sprite
 * with no shadow and animation 0, face it the right way, show it, move it to an
 * ally panel, play the spawn sound, then switch to the update state and run it.
 * The three carried values are only handed on to the temporary sprite unpacker. */
void init_on_ally_panel(BattleObject *obj) {
    enum {
        SPAWN_SPRITE_LOAD_FLAGS = 0x80,
        SPAWN_SPRITE_CATEGORY = 0xC,
        SPAWN_SPRITE_INDEX = 0x4C,
        SPAWN_TIMER_FRAMES = 0x28,
        SPAWN_SOUND = 0x17 + 0xFF
    };
    ObjectHeader *header = (ObjectHeader *)obj;

    sprite_decompress_temp(SPAWN_SPRITE_CATEGORY, SPAWN_SPRITE_INDEX);
    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS, SPAWN_SPRITE_CATEGORY, SPAWN_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    ObjectFlip facing = read_object_flip(obj);
    SpriteFlipResult sprite_flip = set_sprite_flip_sprite_setFlip(facing.flipped, (uintptr_t)obj);
    header->Flags |= OBJECT_FLAG_VISIBLE;

    teleport_to_ally_panel(obj);
    obj->Timer = SPAWN_TIMER_FRAMES;
    /* The sound parameter is what flipping the sprite left behind. */
    play_sound_effect(SPAWN_SOUND, sprite_flip.flip);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    run_current_phase_handler(obj);
}

Next battleObject_initOnAllyPanel_80C3758(void) {
    u32 object = R5;
    init_on_ally_panel(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objectRunCurPhaseHandler ── */
u32 phase_spawn_effect_wait(BattleObject *object, u32 *spawn_list_head, u32 *spawn_z);
DescendResult descend_and_land(BattleObject *obj, u32 sound_param);
u32 tick_timer_then_set_anim2_phase(BattleObject *obj);
AttackFrameResult fire_on_trigger_frame(BattleObject *self, u32 direction_or_x_step, u32 owner_flag_address);
u32 tick_phase_timer_sub_80C38A0(BattleObject *object, bool carry, bool overflow);
FrameEndCheckResult check_frame_end_flag(BattleObject *object);
u32 drift_z_or_spawn_effect(Rec_drift_z_or_spawn_effect_obj *obj, u32 *raised_z_or_list_head, u32 *spawn_z,
                            u32 *spawn_params);

/* CurPhase values (byte offsets into the handler table) */
enum {
    HELPER_APPEAR = 0,
    HELPER_DESCEND = 4,
    HELPER_LANDED = 8,
    HELPER_ATTACK = 0xC,
    HELPER_COUNTDOWN = 0x10,
    HELPER_ANIMATION_END = 0x14,
    HELPER_RISE = 0x18,
};

/* Runs the current phase of an object that comes down on a panel, attacks and goes up again. */
void run_current_phase_handler(BattleObject *object) {
    /* what some phases leave behind; not used */
    u32 left_first, left_second, left_third;

    switch (object->CurPhase) {
    case HELPER_APPEAR:
        phase_spawn_effect_wait(object, &left_first, &left_second);
        break;
    case HELPER_DESCEND:
        descend_and_land(object, 0);
        break;
    case HELPER_LANDED:
        tick_timer_then_set_anim2_phase(object);
        break;
    case HELPER_ATTACK:
        fire_on_trigger_frame(object, 0, 0);
        break;
    case HELPER_COUNTDOWN:
        tick_phase_timer_sub_80C38A0(object, false, false);
        break;
    case HELPER_ANIMATION_END:
        check_frame_end_flag(object);
        break;
    case HELPER_RISE:
        drift_z_or_spawn_effect((Rec_drift_z_or_spawn_effect_obj *)object, &left_first, &left_second, &left_third);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_objectRunCurPhaseHandler(r5 = battle object) */
Next battle_objectRunCurPhaseHandler(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    run_current_phase_handler(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_phaseSpawnEffectWait_80C37EC ── */
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_EFFECT_PARAMS = 0x15, /* parameter word of the effect object this phase spawns */
};

/* Result of one tick of the spawn-effect-wait phase: the value the phase leaves
 * behind and the two operands whose comparison gives its final condition flags. */

/* Spawns the effect once (when the phase is not initialized yet), then counts the
 * object's timer down. When the timer runs out, the object moves to its teardown phase. */
u32 phase_spawn_effect_wait(BattleObject *object, u32 *spawn_list_head, u32 *spawn_z) {
    u32 out;

    if (object->PhaseInitialized == 0) {
        /* The effect appears at the object's own position. */
        SpawnedBattleObject spawn =
            spawn_effect_object_0_report(object->XCoord, object->YCoord, object->ZCoord, SPAWN_EFFECT_PARAMS);
        *spawn_list_head = spawn.list_head_or_slot_map;
        *spawn_z = spawn.z_or_pool_end;

        object->Timer = BATTLE_OBJECT_TIMER_SIXTEEN_FRAME_WAIT;
        /* marks the wait as set up: the effect is spawned and the timer runs */
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count down: timer - 1 is always stored. */
    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;

    if (timer != 0) {
        /* Still counting. The flags are those of timer - 1. */
        out = remaining;
    } else {
        /* Timer ran out: go to the teardown phase. */
        object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
        out = BATTLE_OBJ_PHASE_TEARDOWN;
    }
    return out;
}

/* battleObject_phaseSpawnEffectWait_80C37EC(r5 = battle object) -> r0 */
Next battleObject_phaseSpawnEffectWait_80C37EC(void) {
    /* The spawn call can disturb registers this function keeps, so hold them across it. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_lr = LR;
    u32 res = phase_spawn_effect_wait(G(BattleObject, R5), &R1, &R3);
    R0 = res;
    R4 = entry_r4;
    R5 = entry_r5;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── battle_objectDescendAndLand ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    DESCENT_SPEED = 0x40000, /* 16.16 fixed point: 4 pixels per frame */
    LANDING_HEIGHT = 0x10,   /* pixels */
    LANDING_ANIM = 1,
    LANDING_TIME = 0x1E, /* frames */
    LANDING_SOUND = 0xD4,
    LANDED_PHASE = 8
};

/* Drop a battle object toward the floor; when it gets low enough, land it:
 * snap to the ground, start the landing animation and timer, play the sound
 * and advance to the landed phase. sound_param is handed on to the sound effect. */
DescendResult descend_and_land(BattleObject *obj, u32 sound_param) {
    /* the Z position is a whole 16.16 word, wider than the header's member */
    u32 *zFixed = (u32 *)&obj->Z;
    u32 z = *zFixed - DESCENT_SPEED;
    *zFixed = z;

    u32 height = z >> 16;
    if (height > LANDING_HEIGHT) {
        /* flags of comparing the height with the landing height: no borrow,
         * and no overflow for a 16-bit height */
        return (DescendResult){height, DESCENT_SPEED, true, false};
    }

    obj->CurAnimAndCurAnimCopy = LANDING_ANIM;
    *zFixed = 0;
    obj->Timer = LANDING_TIME;

    SoundQueueFlags sound = play_sound_effect(LANDING_SOUND, sound_param);
    u32 sum = sound.lhs + sound.rhs;
    bool carry = sum < sound.lhs;
    bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;

    obj->CurPhaseAndPhaseInitialized = LANDED_PHASE;
    return (DescendResult){LANDED_PHASE, DESCENT_SPEED, carry, overflow};
}

/* battle_objectDescendAndLand(r2, r5 = battle object) -> r0, r1, nz, c, v */
Next battle_objectDescendAndLand(void) {
    DescendResult r = descend_and_land(G(BattleObject, R5), R2);
    R0 = r.value;
    R1 = r.descentSpeed;
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_timerWaitThenSetAnim2PhaseC ── */
/* battle_timerWaitThenSetAnim2PhaseC: 080C383E-080C3852 THUMB, bn6f asm31.s:27585 */

/* Result of one timer tick. timer expired: N=0, Z=0, C=1, V=0. */

/* Count down the object's timer. When it reaches zero, switch the object to
 * animation 2 and move it to the action phase. */
u32 tick_timer_then_set_anim2_phase(BattleObject *obj) {
    u32 out;
    u32 timer = obj->Timer;
    u32 remaining = timer - 1;

    obj->Timer = remaining;

    if (remaining != 0) {
        out = remaining;
        return out;
    }

    obj->CurAnim = CUR_ANIM_SETTLE;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;

    out = BATTLE_OBJ_PHASE_ACTION;
    return out;
}

/* battle_timerWaitThenSetAnim2PhaseC(r5 = object) -> r0 */
Next battle_timerWaitThenSetAnim2PhaseC(void) {
    u32 res = tick_timer_then_set_anim2_phase(G(BattleObject, R5));
    R0 = res;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnOnFrameFlagThenSetPhase10_80C3852 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
PlayerSearch search_player_actor(u32 alliance, u32 version);
SpawnType3C7Outcome spawn_type3_c7_linked_child(u32 x, u32 y, u32 z, u32 params, BattleObject *source, u8 *owner_flag);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_sub_80C3852(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

enum {
    FRAME_FLAG_TRIGGER_sub_80C3852 = 0x80, /* animation frame flag that fires the attack */
    ATTACK_TIMER = 0xA,
    ATTACK_SOUND_sub_80C3852 = 0xB2,
    ATTACK_NEXT_PHASE = 0x10,
    EFFECT_X_OFFSET = 0x100000,         /* 16 pixels, 16.16 fixed point */
    EFFECT_HEIGHT_sub_80C3852 = 0xA0000 /* 10 pixels, 16.16 fixed point */
};

/* When the sprite reaches its trigger frame: spawn an effect aimed using the
 * player's panel (if there is a player), play the sound and advance the phase. */
AttackFrameResult fire_on_trigger_frame(BattleObject *self, u32 direction_or_x_step, u32 owner_flag_address) {
    AttackFrameResult result;
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)self);

    if ((frame.attr_flags & FRAME_FLAG_TRIGGER_sub_80C3852) == 0) {
        result.frame_flags_or_phase = frame.attr_flags;
        result.trigger_mask_or_spawn_info = FRAME_FLAG_TRIGGER_sub_80C3852;
        result.sprite_or_effect_z = (uintptr_t)frame.sprite;
        result.direction_or_x_step = direction_or_x_step;
        result.owner_flag_address = owner_flag_address;
        return result;
    }

    u32 direction = call_object_getEnemyDirection_sub_80C3852(self);
    PlayerSearch search = search_player_actor(self->Alliance, frame.anim_index);
    u32 spawn_info = search.side_bytes_or_ai_index;
    u32 sound_param = search.version;
    u32 sprite_or_effect_z = (uintptr_t)frame.sprite;
    u32 x_step = direction;

    if (search.found.actor != NULL) {
        u32 player_panel = search.found.actor->PanelXY;
        x_step = 0 - direction * EFFECT_X_OFFSET;
        u32 x = self->XCoord + x_step;
        u32 y = self->YCoord;

        SpawnType3C7Outcome effect = spawn_type3_c7_linked_child(x, y, EFFECT_HEIGHT_sub_80C3852, player_panel << 16,
                                                                 self, &self->DirectionAngle);
        spawn_info = effect.x_or_flag_bit;
        sound_param = effect.y_or_flags;
        sprite_or_effect_z = effect.z;
        owner_flag_address = (uintptr_t)&self->DirectionAngle;
    }

    self->Timer = ATTACK_TIMER;
    play_sound_effect(ATTACK_SOUND_sub_80C3852, sound_param);
    self->CurPhaseAndPhaseInitialized = ATTACK_NEXT_PHASE;

    result.frame_flags_or_phase = ATTACK_NEXT_PHASE;
    result.trigger_mask_or_spawn_info = spawn_info;
    result.sprite_or_effect_z = sprite_or_effect_z;
    result.direction_or_x_step = x_step;
    result.owner_flag_address = owner_flag_address;
    return result;
}

/* battleObject_spawnOnFrameFlagThenSetPhase10_80C3852(r5 = battle object) */
Next battleObject_spawnOnFrameFlagThenSetPhase10_80C3852(void) {
    AttackFrameResult r = fire_on_trigger_frame(G(BattleObject, R5), R6, R7);
    R0 = r.frame_flags_or_phase;
    R1 = r.trigger_mask_or_spawn_info;
    R3 = r.sprite_or_effect_z;
    R6 = r.direction_or_x_step;
    R7 = r.owner_flag_address;
    RETURN_TO_CALLER();
}

/* ── battle_objectCountdownToPhase14_80C38A0 ── */
/* Phase the object enters once its countdown has run out. */
enum { PHASE_AFTER_COUNTDOWN = 0x14 };

/* While the object's direction angle is 0, tick its timer down; when it runs out, switch to the
 * animation-wait animation and the follow-up phase. */
u32 tick_phase_timer_sub_80C38A0(BattleObject *object, bool carry, bool overflow) {
    u32 result;
    u32 value = object->DirectionAngle;

    if (value == 0) {
        u32 timer = object->Timer;

        value = timer - 1;
        object->Timer = value;
        carry = timer >= 1; /* no borrow from the decrement */
        overflow = false;

        if (value == 0) {
            object->CurAnim = CUR_ANIM_ANIM_WAIT;
            value = PHASE_AFTER_COUNTDOWN;
            object->CurPhaseAndPhaseInitialized = value;
        }
    }

    result = value;
    return result;
}

/* battle_objectCountdownToPhase14_80C38A0(r5 = battle object) -> r0 */
Next battle_objectCountdownToPhase14_80C38A0(void) {
    u32 result = tick_phase_timer_sub_80C38A0(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result;
    RETURN_TO_CALLER();
}

/* ── battle_checkFrameEndFlag ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum { FRAME_END_FLAG = 0x80, FRAME_END_HEIGHT = 16 << 16, PHASE_AFTER_FRAME_END = 0x18 };

/* When the animation ends, reset it and start the next phase at height 16.0. */
FrameEndCheckResult check_frame_end_flag(BattleObject *object) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
    FrameEndCheckResult result = {.attributesOrPhase = frame.attr_flags,
                                  .sprite = frame.sprite,
                                  .flagValue = frame.attr_flags & FRAME_END_FLAG,
                                  .carry = true};

    if (result.flagValue != 0) {
        object->CurAnim = 0;
        object->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;
        /* The fixed-point height spans both halves of the position word. */
        *(u32 *)&object->Z = FRAME_END_HEIGHT;
        object->CurPhaseAndPhaseInitialized = PHASE_AFTER_FRAME_END;

        result.attributesOrPhase = PHASE_AFTER_FRAME_END;
        result.flagValue = PHASE_AFTER_FRAME_END;
        result.carry = false;
    }
    return result;
}

Next battle_checkFrameEndFlag(void) {
    FrameEndCheckResult result = check_frame_end_flag(G(BattleObject, R5));
    R0 = result.attributesOrPhase;
    R1 = FRAME_END_FLAG;
    R3 = (u32)(uintptr_t)result.sprite;
    cpu.c = result.carry;
    RETURN_TO_CALLER();
}

/* ── battleObject_driftZTimerThenSpawnEffect_80C38DA ── */
/* battleObject_driftZTimerThenSpawnEffect_80C38DA: each frame, drift the object up in Z
 * until its timer runs out. When it does, spawn its effect at the object's position
 * and mark the object destroyed. */

SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

enum {
    DRIFT_Z_STEP_battleObject_driftZTimerThenSpawnEffect_80C38DA = 0x40000, /* upward movement per frame */
    DRIFT_EFFECT_PARAMS = 0x14 /* parameter word of the effect spawned on expiry */
};

/* The new Z is written only while drifting; the spawn Z and parameter word only on expiry. */
u32 drift_z_or_spawn_effect(Rec_drift_z_or_spawn_effect_obj *obj, u32 *raised_z_or_list_head, u32 *spawn_z,
                            u32 *spawn_params) {
    u32 step;

    if (--obj->Timer != 0) {
        /* Still running: raise Z by one step. The add sets the flags. */
        u32 z_before = obj->Z;
        u32 z_after = z_before + DRIFT_Z_STEP_battleObject_driftZTimerThenSpawnEffect_80C38DA;
        obj->Z = z_after;

        *raised_z_or_list_head = z_after;
        step = DRIFT_Z_STEP_battleObject_driftZTimerThenSpawnEffect_80C38DA;
        return step;
    }

    /* Timer expired: spawn the effect, then mark the object destroyed. */
    u32 x = obj->unk_34;
    u32 y = obj->unk_38;
    u32 z = obj->Z;
    *raised_z_or_list_head = spawn_effect_object_0_report(x, y, z, DRIFT_EFFECT_PARAMS).list_head_or_slot_map;
    ((BattleObject *)obj)->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    *spawn_z = z;
    *spawn_params = DRIFT_EFFECT_PARAMS;

    step = CUR_STATE_DESTROY;
    return step;
}

/* Thin adapter. The object register is held across the spawn call. */
Next battleObject_driftZTimerThenSpawnEffect_80C38DA(void) {
    u32 object = R5;
    u32 step = drift_z_or_spawn_effect(G(Rec_drift_z_or_spawn_effect_obj, R5), &R1, &R3, &R4);
    R0 = step;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_freeRelatedObject1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_battle_freeRelatedObject1(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Clears the header flags of the battle object's first related object, then frees the
 * battle object's memory (the original frees r5, the battle object, not the related one). */
void free_related_object1(BattleObject *battleObject) {
    BattleObject *relatedObject = battleObject->RelatedObject1Ptr;
    relatedObject->Flags = 0;
    call_object_freeMemory_battle_freeRelatedObject1(battleObject);
}

/* battle_freeRelatedObject1(r5 = battle object) */
Next battle_freeRelatedObject1(void) {
    free_related_object1(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_teleportToAllyPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_object_teleportToAllyPanel(u32 alliance) {
    return find_player_actor(alliance).actor;
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_teleportToAllyPanel(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_object_teleportToAllyPanel(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

/* Object-to-panel constants: X moves by one step per unit of enemy direction,
 * and Z is reset to a fixed height. */
#define TELEPORT_X_STEP_PER_DIRECTION 0x210000u
#define TELEPORT_Z_HEIGHT             0x3C0000u

/* Snap the battle object onto the panel of its first ally player. Copy that
 * panel's position, recompute the object's world coordinates from it, then
 * nudge X toward the enemy by the enemy direction, reset Z, and bump Y16. */
void teleport_to_ally_panel(BattleObject *object) {
    u8 alliance = object->Alliance;
    BattleObject *ally = call_battle_findPlayer_object_teleportToAllyPanel(alliance);

    u16 ally_panel = ally->PanelXY;
    object->PanelXY = ally_panel;

    call_object_setCoordinatesFromPanels_object_teleportToAllyPanel(object);

    u32 enemy_direction = call_object_getEnemyDirection_object_teleportToAllyPanel(object);
    u32 x = object->XCoord;
    object->XCoord = x + enemy_direction * TELEPORT_X_STEP_PER_DIRECTION;

    object->ZCoord = TELEPORT_Z_HEIGHT;

    u16 y16 = object->Y16;
    object->Y16 = y16 + 1;
}

/* object_teleportToAllyPanel: r5 = battle object. No results. */
Next object_teleportToAllyPanel(void) {
    teleport_to_ally_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType1Index4D_80C3946 ── */
StateByteChildSpawn spawn_linked_object(u32 index, u32 x, u32 y, u32 z, u32 params, const BattleObject *parent,
                                        u8 *state_byte, u32 *last_spawn_value);
/* battleObject_spawnType1Index4D_80C3946(r1 to r4 = spawn arguments, r5 = parent, r7 = address of its state byte)
 * -> r0, r1, r3 */
Next battleObject_spawnType1Index4D_80C3946(void) {
    StateByteChildSpawn spawned =
        spawn_linked_object(LINKED_OBJECT_4D, R1, R2, R3, R4, G(BattleObject, R5), G(u8, R7), &R3);
    R0 = (uintptr_t)spawned.object;
    R1 = spawned.slot_map_or_flag;
    RETURN_TO_CALLER();
}
