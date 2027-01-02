/*
 * battle/objects/screen_and_arm_effects.c
 * Simple effects: one-shot sprites, screen fade, PanlGrab ball, arm effects.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x0_80E0548 ── */
/* t4_0x0_80E0548: battle-object state dispatcher (ROM jump table at off_80E055C) */

void battle_object_init_action(BattleObject *obj);
void battle_object_timer_update(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Run the handler for the object's current state: set it up, tick it, or free its slot. */
static void dispatch_battle_object_state(BattleObject *battle_obj) {
    switch (battle_obj->CurState) {
    case CUR_STATE_INITIALIZE:
        battle_object_init_action(battle_obj);
        break;
    case CUR_STATE_UPDATE:
        battle_object_timer_update(battle_obj);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(battle_obj);
        break;
    default:
        break; /* no other state has a table entry */
    }
}

Next t4_0x0_80E0548(void) {
    dispatch_battle_object_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectInitAction_80E0568 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void mirror_related_object_flag1(BattleObject *object);

enum { EFFECT_SPRITE_LOAD_FLAGS = 0x80, EFFECT_FRONT_PRIORITY = 0 };

/* First state of an effect object: load the sprite that Param1 selects, with its animation and palette
 * (Param3 is added to the palette), apply the flip (Param2) and the front priority (Param4), show it,
 * and go to the update state. */
void battle_object_init_action(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    const EffectSpriteEntry *sprite = &effect_sprites[obj->Param1];

    load_object_sprite_sprite_load(EFFECT_SPRITE_LOAD_FLAGS, sprite->Category, sprite->Index, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    obj->CurAnim = sprite->Animation;
    obj->CurAnimCopy = sprite->Animation;
    set_sprite_animation_sprite_setAnimation(header, sprite->Animation);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_palette(sprite->Palette + obj->Param3, header);
    set_sprite_flip_sprite_setFlip(obj->Param2, (uintptr_t)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    if (obj->Param4 != 0) {
        set_sprite_priority_sprite_setPriority_8002E14(EFFECT_FRONT_PRIORITY, header);
    }
    mirror_related_object_flag1(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_objectInitAction_80E0568(r5 = battle object) */
Next battle_objectInitAction_80E0568(void) {
    battle_object_init_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectTickTimer_80E05C4 ── */
/* battle_objectTickTimer_80E05C4: Battle-object timer tick – decrement timer, possibly destroy, update sprite. */

void mirror_related_object_flag1(BattleObject *object);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    /* Frame-parameter bit 7: the object is also destroyed when its timer is no longer positive. */
    FRAME_PARAM_END_WHEN_TIMER_DRAINED = 0x80,
};

/* Advance the object's sprite animation. */
static void update_object_sprite(BattleObject *object) {
    sprite_update_frame((ObjectHeader *)object);
}

void call_sprite_update(BattleObject *object) {
    update_object_sprite(object);
}

/* Tick the object's countdown timer.  If it expires, or if the current frame
 * carries the end-when-drained bit while the timer is non-positive, destroy the object.
 * The sprite is updated in every case. */
void battle_object_timer_update(BattleObject *object) {
    bool destroy = (--object->Timer == 0);

    if (!destroy) {
        mirror_related_object_flag1(object);
        u32 frame_params = read_sprite_frame_params((ObjectHeader *)object).attr_flags;
        if (frame_params & FRAME_PARAM_END_WHEN_TIMER_DRAINED) {
            /* the timer counts as drained when it is zero or negative as a signed value */
            if ((s16)object->Timer <= 0) {
                destroy = true;
            }
        }
    }

    if (destroy) {
        /* Bit 1 of the object's flag byte, cleared when the object is destroyed */
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    update_object_sprite(object);
}

Next battle_objectTickTimer_80E05C4(void) {
    battle_object_timer_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawn_t1_0x0_EffectObject ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object type index passed to the spawner: effect object #0. */
#define EFFECT_OBJECT_INDEX 0

/* Spawn effect object #0 at (x, y, z) with the given spawn parameters, and return all that the spawner reports. */
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params) {
    return spawn_type4(EFFECT_OBJECT_INDEX, x, y, z, params);
}

/* The same; returns the new object. */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params) {
    return spawn_effect_object_0_report(x, y, z, params).object;
}

/* spawn_t1_0x0_EffectObject(r1 = x, r2 = y, r3 = z, r4 = params) -> r0 = object, r1 to r3 */
Next spawn_t1_0x0_EffectObject(void) {
    SpawnedBattleObject spawn = spawn_effect_object_0_report(R1, R2, R3, R4);
    R0 = (u32)(uintptr_t)spawn.object;
    R1 = spawn.list_head_or_slot_map;
    R2 = spawn.neighbor_or_slot_mask;
    R3 = spawn.z_or_pool_end;
    SET_FLAGS_ADD(R0, 0); /* mov r0, r5: N/Z from the object, C and V clear */
    RETURN_TO_CALLER();
}

/* ── setHalfword20IfNonNull_80E0602 ── */
/*
 * setHalfword20IfNonNull_80E0602: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E0602-080E060E
 * THUMB, bn6f asm31.s:94409). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E0602_typed) */
static Next L_setHalfword20IfNonNull_80E0602(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 080E0602: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 080E0604: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E060C;
    }
    /* 080E0606: beq locret_80E060C */
    /* 080E0608: mov r1, #1 */
    r1 = 1;
    /* 080E060A: strh r1, [r0,#0x20] */
    ST16(r0 + 0x20, r1);
L_080E060C:;
    /* 080E060C: pop {r4-r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80E0602_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setHalfword20IfNonNull_80E0602);
    LR = return_address;
}

/*
 * setHalfword20IfNonNull_80E0602(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setHalfword20IfNonNull_80E0602(void) {
    sub_80E0602_typed(R0);
    return DONE;
}

/* ── battleObject_setExtraVarAndRelatedObject_80E060E ── */
/* Mark a spawned battle object and link it back to the object that owns it
 * (r5 in the original): sets the first ExtraVars word to 1. */
void link_to_parent_object(BattleObject *object, BattleObject *parent) {
    object->ExtraWord60 = 1;
    object->RelatedObject1Ptr = parent;
}

/* battleObject_setExtraVarAndRelatedObject_80E060E(r0 = battle object, r5 = parent object) */
Next battleObject_setExtraVarAndRelatedObject_80E060E(void) {
    link_to_parent_object(G(BattleObject, R0), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_MirrorRelatedObjectFlag1_80E0616 ── */
enum { MIRRORED_OBJECT_FLAG = 1 << 1 };

/* Copy bit 1 from the first related object when this object has extra vars. */
void mirror_related_object_flag1(BattleObject *object) {
    if (object->ExtraWord60 == 0) {
        return;
    }

    u32 own_flags = object->Flags;
    BattleObject *related_object = object->RelatedObject1Ptr;
    u32 related_flags = related_object->Flags;

    object->Flags = (own_flags & ~MIRRORED_OBJECT_FLAG) | (related_flags & MIRRORED_OBJECT_FLAG);
}

/* battle_MirrorRelatedObjectFlag1_80E0616(r5 = object) */
Next battle_MirrorRelatedObjectFlag1_80E0616(void) {
    mirror_related_object_flag1(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t4_0x2_80E0638 ── */
/* the handlers of off_80E064C (typed functions, called directly) */
void begin_object_update(BattleObject *object);
void dispatch_phase(BattleObject *object);
/* Battle-object state dispatcher (t4_0x2_80E0638).
 *
 * Tail-calls the handler for the battle object's current state through the
 * jump table at off_80E064C.  The table is indexed by the raw CurState byte
 * used as a byte offset, so state 0 selects battleObject_setUpdateStateAndDispatch_80E0654 and state 4 selects
 * battle_object_dispatchPhase_80E0668; any other byte loads whatever word lies at that offset and
 * branches there, exactly as the original does.
 *
 * The selected handler is given the state byte and its own table entry (Thumb
 * address, as loaded), with the battle object still in place, and it returns
 * straight back to this routine's caller.  Whatever object and toolkit
 * registers the handler leaves behind are this routine's result, so nothing on
 * the way may touch them. */

static void dispatch_battle_state_t4_0x2_80E0638(BattleObject *battle_obj) {
    u32 state = battle_obj->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        begin_object_update(battle_obj);
        break;
    case CUR_STATE_UPDATE:
        dispatch_phase(battle_obj);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b500) */
        break;
    }
}

/* t4_0x2_80E0638(battle object): dispatch on CurState; all outputs come
 * from the state handler that runs. */
Next t4_0x2_80E0638(void) {
    dispatch_battle_state_t4_0x2_80E0638(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setUpdateStateAndDispatch_80E0654 ── */
void dispatch_phase(BattleObject *object);

/* Flags the object to stop its sprite update, sets its state to CUR_STATE_UPDATE (which also resets the
 * action, phase and phase-initialized bytes), then runs the handler for its phase. */
void begin_object_update(BattleObject *object) {
    object->Flags |= OBJECT_FLAG_STOP_SPRITE_UPDATE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    dispatch_phase(object);
}

/* battleObject_setUpdateStateAndDispatch_80E0654(r5 = object) */
Next battleObject_setUpdateStateAndDispatch_80E0654(void) {
    begin_object_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_object_dispatchPhase_80E0668 ── */
/* the handlers of off_80E067C (typed functions, called directly) */
void run_phase_init(BattleObject *obj);
void battle_object_teardown_and_free(BattleObject *obj);
/* battle_object_dispatchPhase_80E0668: dispatch to the handler for a battle object's current phase.
 * The two-entry table at off_80E067C maps the object's current phase to its handler:
 * the first phase runs the screen fade transition, the second tears the object
 * down and frees it. */

/* The object's phase is a byte offset into the handler table off_80E067C. */
enum {
    PHASE_SCREEN_FADE = 0,
    PHASE_TEARDOWN = 4,
};

/* Pick the handler for the object's current phase and call it. The toolkit
 * parameter is unused here; callers in other files pass it. */
void dispatch_phase(BattleObject *object) {
    switch (object->CurPhase) {
    case PHASE_SCREEN_FADE:
        run_phase_init(object);
        break;
    case PHASE_TEARDOWN:
        battle_object_teardown_and_free(object);
        break;
    default: /* out of domain: the table has only these two entries */
        break;
    }
}

/* battle_object_dispatchPhase_80E0668 (r5 = battle object) */
Next battle_object_dispatchPhase_80E0668(void) {
    dispatch_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runScreenFadeTransition_80E0684 ── */
enum {
    STATE_FLAG_FADE_TRANSITION_STARTED = 0x10, /* battle state flag set when the fade is kicked off */
    STATE_FLAG_FADE_TRANSITION_DONE = 1,       /* battle state flag set once the fade has finished */
    EFFECT_FADE_BY_EVENT_COUNT = 0x400,        /* battle effect: pick the fade from the event count */
    ALT_FADE_MIN_EVENT_COUNT = 2,
    ALT_FADE_MIN_SETTINGS_VALUE = 2,
    FADE_KIND_DEFAULT = 0,
    FADE_KIND_ALTERNATE = 8,
    TRANSITION_FADE_STEP = 0x10
};

/* Battle settings, layout as this function uses it. */
typedef struct {
    u8 pad_00[5];
    u8 unk_05;
} ScreenFadeBattleSettings;

void or_alliance_permission_flags(u32 bits);
/* generated wrapper: battle_orStateFlags5c_8001382 calls its typed function or_alliance_permission_flags directly (C values, no guest registers) */
static inline void call_battle_or_state_flags_5c(u32 flags) {
    or_alliance_permission_flags(flags);
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_get_battle_effects_sub_80E0684(void) {
    return get_battle_effects_GetBattleEffects();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_set_screen_fade_battleObject_runScreenFadeTransition_80E0684(u32 fade_kind, u32 color) {
    set_screen_fade(fade_kind, color, 0);
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_is_screen_fade_active(void) {
    u32 result = screen_fade_active_flag();
    return result != 0;
}

/* Pick the screen fade from the battle effects and battle state, and start it. */
static void start_transition_fade(void) {
    call_battle_or_state_flags_5c(STATE_FLAG_FADE_TRANSITION_STARTED);
    u32 effects = call_get_battle_effects_sub_80E0684();
    BattleState *battle = eToolkit.BattleStatePtr;

    u32 fade_kind = FADE_KIND_DEFAULT;
    if ((effects & EFFECT_FADE_BY_EVENT_COUNT) != 0) {
        if (battle->State4EventCount >= ALT_FADE_MIN_EVENT_COUNT) {
            fade_kind = FADE_KIND_ALTERNATE;
        }
    } else {
        ScreenFadeBattleSettings *settings = ((ScreenFadeBattleSettings *)battle->BattleSettings);
        if (settings->unk_05 >= ALT_FADE_MIN_SETTINGS_VALUE) {
            fade_kind = FADE_KIND_ALTERNATE;
        }
    }
    call_set_screen_fade_battleObject_runScreenFadeTransition_80E0684(fade_kind, TRANSITION_FADE_STEP);
}

/* Start the battle's screen fade transition once, then wait for the fade to
 * finish and move the battle object on to its teardown phase. */
void run_phase_init(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        start_transition_fade();
        byte_2036740[0] = 1;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (call_is_screen_fade_active()) {
        return;
    }

    call_battle_or_state_flags_5c(STATE_FLAG_FADE_TRANSITION_DONE);
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

Next battleObject_runScreenFadeTransition_80E0684(void) {
    run_phase_init(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_object_teardownAndFree_80E06E0 ── */
/* Object state flag set while a battle object is being torn down. */
enum { STATE_FLAG_OBJECT_TEARDOWN = 2 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 count_alive_next_entries(u32 arg);
/* generated wrapper: battle_countAliveNextEntries_800AA92 calls its typed function count_alive_next_entries directly (C values, no guest registers) */
static inline u32 call_battle_countAliveNextEntries_800AA92(u32 arg) {
    return count_alive_next_entries(arg);
}

void or_alliance_permission_flags(u32 bits);
/* generated wrapper: battle_orStateFlags5c_8001382 calls its typed function or_alliance_permission_flags directly (C values, no guest registers) */
static inline void call_battle_orStateFlags5c_8001382(u32 bits) {
    or_alliance_permission_flags(bits);
}

UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Tear down a battle object once no entries are still alive in its
 * next-entry list; otherwise the object is kept. */
void battle_object_teardown_and_free(BattleObject *obj) {
    if (call_battle_countAliveNextEntries_800AA92(0) != 0) {
        return; /* entries still alive: keep the object */
    }
    call_battle_orStateFlags5c_8001382(STATE_FLAG_OBJECT_TEARDOWN); /* flag the state before freeing */
    release_battle_object_memory(obj);
}

/* battle_object_teardownAndFree_80E06E0(r5 = object, r10 = battle state) */
Next battle_object_teardownAndFree_80E06E0(void) {
    battle_object_teardown_and_free(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4ObjectWithActiveFlag_80E06F8 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    FLAGGED_TYPE4_INDEX = 2, /* which type-4 object is spawned */
};

/* Spawn a type-4 object (list 2) and set its active flag bit.
 * The caller's params, battle state and last value come back unchanged. */
void spawn_type4_with_active_flag(u32 x, u32 y, u32 z, u32 params) {
    SpawnedBattleObject spawned = spawn_type4(FLAGGED_TYPE4_INDEX, x, y, z, params);
    /* pointer field object is still u32: the cast stays until SpawnedBattleObject types it */
    ObjectHeader *object = (ObjectHeader *)spawned.object;

    /* Mark the object as active */
    object->Flags |= OBJECT_FLAG_PAUSE_UPDATE;
}

/* battle_spawnType4ObjectWithActiveFlag_80E06F8: r1 r2 r3 r4 in, r4 r5 r7 out */
Next battle_spawnType4ObjectWithActiveFlag_80E06F8(void) {
    spawn_type4_with_active_flag(R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── t4_0x3_80E0710 ── */
void object_timefreeze_begin(BattleObject *obj);
u32 run_custom_screen_phase(BattleObject *battle_object);
u32 end_time_freeze(BattleObject *obj);

/* Per-frame update of the object that runs a time freeze: begin it, run its phases, end it. */
static void timefreeze_dispatch(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(object);
        break;
    case CUR_STATE_UPDATE:
        run_custom_screen_phase(object);
        break;
    case CUR_STATE_DESTROY:
        end_time_freeze(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* t4_0x3_80E0710(r5 = battle object) */
Next t4_0x3_80E0710(void) {
    u32 saved_r5 = R5;
    timefreeze_dispatch(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_runCustomScreenPhase ── */
/* the handlers of off_80E0744 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
u32 battle_spawnTypeFObjectsAhead_step(BattleObject *obj);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E0744 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e0755, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN = 0,
    RUN_OBJECT_DRAW_CHIP_NAME = 4,
    RUN_BATTLE_SPAWN_TYPE_FOBJECTS_AHEAD = 8,
    RUN_OBJECT_UNDIM_SCREEN = 12,
};

/* Looks up the handler for the object's current action in the custom-screen phase table
 * (indexed by the raw action byte, as the original does) and runs it. */
u32 run_custom_screen_phase(BattleObject *battle_object) {
    u32 action = battle_object->CurAction;
    switch (action) {
    case RUN_OBJECT_DIM_SCREEN:
        update_dim_screen(battle_object);
        return (uintptr_t)battle_object;
    case RUN_OBJECT_DRAW_CHIP_NAME:
        chip_name_dispatch(battle_object);
        return (uintptr_t)battle_object;
    case RUN_BATTLE_SPAWN_TYPE_FOBJECTS_AHEAD:
        return battle_spawnTypeFObjectsAhead_step(battle_object);
    case RUN_OBJECT_UNDIM_SCREEN:
        return undim_battle_object(battle_object);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b5d0) */
        return (uintptr_t)battle_object;
    }
}

/* battle_runCustomScreenPhase(r5 = battle object) */
Next battle_runCustomScreenPhase(void) {
    u32 saved_r6 = R6;
    R5 = run_custom_screen_phase(G(BattleObject, R5));
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnTypeFObjectsAhead ── */
FlipPanel get_edge_panel_matching_row(BattleObject *object, u32 *searchForbiddenFlags);
SpawnTypeFResult spawnTypeFObjectInitState(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                           BattleObject *sourceObj, u32 damageCounterDisabler);
PanelScan scan_panels_in_front_with_checked_index(BattleObject *object, u32 *checked_index);

/* battle_spawnTypeFObjectsAhead (080E0754): per-frame step of a type-F object.
 * The first time it runs in a phase it spawns type-F objects on the panels ahead
 * (one edge panel, or a column of three when Param1 is set), then it counts its
 * timer down. When the timer runs out it switches its action to 0x0C. */

enum { FIRST_PANEL_ROW = 1, LAST_PANEL_ROW_battle_spawnTypeFObjectsAhead = 3 };

/* Spawn one type-F object and let it update during time stop if it was created. */
static SpawnTypeFResult spawn_marked_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 alliance,
                                            BattleObject *source, u32 damage_counter) {
    SpawnTypeFResult spawned =
        spawnTypeFObjectInitState(panel_x, panel_y, element, spawn_z, alliance, source, damage_counter);
    if (spawned.object != NULL) {
        spawned.object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return spawned;
}

/* Param1 == 0: spawn one object on the edge panel of this object's row, if there is one. */
static void spawn_on_edge_panel(BattleObject *obj, u32 search_value) {
    FlipPanel edge = get_edge_panel_matching_row(obj, &search_value);
    if (edge.flagValue == 0) { /* no matching edge panel */
        return;
    }

    u32 alliance = obj->Alliance;
    u32 damage_counter = obj->DamageAndStaminaDamageCounterDisabler + obj->Z16Save;
    u32 element = obj->Element;

    spawn_marked_object(edge.column, edge.row, element, search_value, alliance, obj, damage_counter);
}

/* Param1 != 0: if the scan ahead finds a column, spawn one object on each of its three rows. */
static void spawn_on_front_panels(BattleObject *obj, u32 search_value) {
    PanelScan scan = scan_panels_in_front_with_checked_index(obj, &search_value);
    if (scan.column == 0) { /* nothing to spawn on */
        return;
    }

    u32 alliance = obj->Alliance;
    u32 damage_counter = obj->DamageAndStaminaDamageCounterDisabler + obj->Z16Save;
    u32 element = obj->Element;

    /* Each spawn after the first takes its height argument from what the previous spawn returned. */
    u32 spawn_z = search_value;
    for (u32 row = FIRST_PANEL_ROW; row <= LAST_PANEL_ROW_battle_spawnTypeFObjectsAhead; row++) {
        SpawnTypeFResult spawned =
            spawn_marked_object(scan.column, row, element, spawn_z, alliance, obj, damage_counter);
        spawn_z = spawned.element;
    }
}

/* One step of the object: spawn once per phase, then count the timer down.
 * search_value is the starting value handed to the panel searches. */
static void spawn_then_count_down(BattleObject *obj, u32 search_value) {
    if (obj->PhaseInitialized == 0) {
        if (obj->Param1 == 0) {
            spawn_on_edge_panel(obj, search_value);
        } else {
            spawn_on_front_panels(obj, search_value);
        }

        /* Wait 60 frames before the countdown below takes effect. */
        obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count down. When the timer runs out, switch to action 0x0C and reset the phase. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer < 0) {
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

u32 battle_spawnTypeFObjectsAhead_step(BattleObject *obj) {
    spawn_then_count_down(obj, 0);
    return (uintptr_t)obj;
}

/* battle_spawnTypeFObjectsAhead: r5 = object pointer, returned in r5.
 * The original preserves r4, r6 and r7 (push/pop), so the entry values are put back here. */
Next battle_spawnTypeFObjectsAhead(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    spawn_then_count_down(G(BattleObject, R5), R3);
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildInheritingPanel_80E07E0 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_INDEX = 3 /* which type-4 object is spawned as the child */
};

/* What the spawn leaves for the caller. */

/* Spawn a type-4 battle object and, if one was made, fill in its panel position,
 * element, related-object link, alliance, damage word and chip data.
 * The alliance and direction are inherited from the related (parent) object. */
SpawnResult spawn_battle_object_sub_80E07E0(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                            BattleObject *related, u32 damage, u32 chip_data) {
    SpawnedBattleObject spawned = spawn_type4(CHILD_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);
    SpawnResult result;

    if (spawned.object != NULL) {

        BattleObject *object = spawned.object;

        object->PanelX = panel_x;
        object->PanelY = panel_y;
        object->Element = element;
        object->RelatedObject1Ptr = related;
        object->AllianceAndDirectionFlip = related->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chip_data;
    }

    result.object = (uintptr_t)spawned.object;
    result.element = element;
    return result;
}

/* battleObject_spawnChildInheritingPanel_80E07E0(r0 = panel X, r1 = panel Y, r2 = element, r3, r4,
 * r5 = related object, r6 = damage, r7 = chip data)
 * -> r0 = spawned object (or 0), r3 = element, r5 restored */
Next battleObject_spawnChildInheritingPanel_80E07E0(void) {
    u32 related = R5;
    SpawnResult result = spawn_battle_object_sub_80E07E0(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = result.object;
    R3 = result.element;
    R5 = related;
    RETURN_TO_CALLER();
}

/* ── t4_0x4_80E0844 ── */
/* t4_0x4_80E0844: 080E0844-080E0864 THUMB, bn6f asm31.s:91711
 *
 * Runs the per-state handler for a battle object. The object's CurState byte is
 * the byte offset of the handler in the state handler table (init, main step,
 * free), so the states are multiples of 4.
 */

u32 setup_battle_sprite_battleObject_initSpriteFromParam1Row_80E0864(BattleObject *obj);
u32 destroy_when_anim_ends(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Runs the handler for the object's current state and returns the object value
 * that the handler leaves behind. Freeing the object keeps the value it had. */
static u32 run_state_handler_t4_0x4_80E0844(BattleObject *object, u32 object_address) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        return setup_battle_sprite_battleObject_initSpriteFromParam1Row_80E0864(object);
    case CUR_STATE_UPDATE:
        return destroy_when_anim_ends(object);
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        return object_address;
    default:
        /* past the handler table: not a state of this object */
        return object_address;
    }
}

/* Thin adapter: the object register holds the battle object. */
Next t4_0x4_80E0844(void) {
    u32 object = R5;
    R5 = run_state_handler_t4_0x4_80E0844(G(BattleObject, object), object);
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteFromParam1Row_80E0864 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_sub_80E0864(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sub_80E0864(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80E0864(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80E0864(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80E0864(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline u32 call_sprite_update_sub_80E0864(ObjectHeader *header) {
    sprite_update_frame(header);
    return (u32)(uintptr_t)header;
}

enum {
    BATTLE_SPRITE_LOAD_FLAGS = 0x80, /* first argument of sprite_load for this battle sprite */
};

/* Sets up the battle sprite of object `obj` from its per-type table row
 * (4 bytes per row, indexed by Param1): loads the sprite data, starts the
 * row's default animation, sets its palette, and marks the object for an
 * update. Returns the address of obj. */
u32 setup_battle_sprite_battleObject_initSpriteFromParam1Row_80E0864(BattleObject *obj) {
    const Rec_off_80E0804 *row = &off_80E0804[obj->Param1];
    u32 sprite_category = row->unk_00;
    u32 sprite_index = row->unk_01;

    call_sprite_load_sub_80E0864(BATTLE_SPRITE_LOAD_FLAGS, sprite_category, sprite_index, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_sub_80E0864((ObjectHeader *)obj);
    call_sprite_noShadow_sub_80E0864((ObjectHeader *)obj);

    u32 anim = row->unk_02;
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    call_sprite_setAnimation_sub_80E0864(anim, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_sub_80E0864((ObjectHeader *)obj);

    call_sprite_setPalette_sub_80E0864(row->unk_03, (ObjectHeader *)obj);
    call_sprite_update_sub_80E0864((ObjectHeader *)obj);

    (obj)->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)obj;
}

/* battleObject_initSpriteFromParam1Row_80E0864(r5 = battle object) -> r5 */
Next battleObject_initSpriteFromParam1Row_80E0864(void) {
    R5 = setup_battle_sprite_battleObject_initSpriteFromParam1Row_80E0864(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_updateDestroyWhenAnimEnds_80E08A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_sprite_updateDestroyWhenAnimEnds_80E08A6(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Frame-parameter bit meaning the current animation has finished. */
#define FRAME_FLAG_ANIM_END_sprite_updateDestroyWhenAnimEnds_80E08A6 0x80
/* Bit 1 of the object header flags, cleared when the object is destroyed. */

/* Destroy the object once its animation has ended, then run its per-frame sprite update.
 * Returns the object's address. */
u32 destroy_when_anim_ends(BattleObject *object) {
    if (call_sprite_getFrameParameters_sprite_updateDestroyWhenAnimEnds_80E08A6((ObjectHeader *)object) &
        FRAME_FLAG_ANIM_END_sprite_updateDestroyWhenAnimEnds_80E08A6) {
        /* Bit 1 of the object header flags, cleared when the object is destroyed */
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    sprite_update_frame((ObjectHeader *)object);
    return (uintptr_t)object;
}

/* sprite_updateDestroyWhenAnimEnds_80E08A6(r5 = object) -> r5 */
Next sprite_updateDestroyWhenAnimEnds_80E08A6(void) {
    R5 = destroy_when_anim_ends(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnRelatedChildEffect_80E08C4 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_EFFECT_OBJECT_INDEX = 4 /* type-4 object spawned as the parent's child effect */
};

/* The spawn result, with the value that linking overwrites given its own name,
 * plus the parent the child belongs to. */

/* Spawn a type-4 child effect. If it succeeded, link it to the parent object
 * and copy the parent's alliance. */
ChildEffectLinkRecord_80E08C4 spawn_linked_child_effect_80E08C4(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    ChildEffectLinkRecord_80E08C4 result = {.child = spawn_type4(CHILD_EFFECT_OBJECT_INDEX, x, y, z, params),
                                            .parent = parent};
    BattleObject *object = result.child.object;

    if (object != NULL) {
        /* Link the new effect back to its parent and inherit the alliance. */
        object->RelatedObject1Ptr = parent;
        u8 alliance = parent->Alliance;
        object->Alliance = alliance;
        result.child.list_head_or_slot_map = alliance;
    }
    return result;
}

/* object_spawnRelatedChildEffect_80E08C4: r1-r4 args, r5 = parent object. */
Next object_spawnRelatedChildEffect_80E08C4(void) {
    ChildEffectLinkRecord_80E08C4 res = spawn_linked_child_effect_80E08C4(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)res.child.object;
    R1 = res.child.list_head_or_slot_map;
    R2 = res.child.neighbor_or_slot_mask;
    R3 = res.child.z_or_pool_end;
    R5 = (u32)(uintptr_t)res.parent;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── nullsub_99 ── */
/*
 * nullsub_99: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E08E0-080E08FC THUMB, bn6f asm31.s:94876). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_99_typed) */
static Next L_nullsub_99(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_080E08E0:;
    /* 080E08E0: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_99_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_99);
    LR = return_address;
}

/*
 * nullsub_99() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_99(void) {
    nullsub_99_typed();
    return DONE;
}

/* ── t4_0x6_80E08FC ── */
/* the handlers of off_80E0910 (typed functions, called directly) */
void init_arm_attached_effect_object(BattleObject *object);
void update_arm_attached_effect(BattleObject *obj);
void free_battle_object_object_freeMemoryWrapper_8016C9C(BattleObject *object);
/* Per-frame entry of this battle effect object: run the handler for its current
 * state (init, update arm-attached effect, or free). CurState is a byte offset
 * into the table of handler pointers. */
static void run_arm_effect_object_state(BattleObject *object, BattleObject *object_2) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_arm_attached_effect_object(object);
        break;
    case CUR_STATE_UPDATE:
        update_arm_attached_effect(object);
        break;
    case CUR_STATE_DESTROY:
        free_battle_object_object_freeMemoryWrapper_8016C9C(object_2);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7928b510) */
        break;
    }
}

/* t4_0x6_80E08FC(r5 = battle object) */
Next t4_0x6_80E08FC(void) {
    run_arm_effect_object_state(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initArmAttachedEffectObject_80E091C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_sub_80E091C(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sub_80E091C(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80E091C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80E091C(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80E091C(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void update_arm_attached_effect(BattleObject *obj);
/* generated wrapper: battle_updateArmAttachedEffectObject calls its typed function update_arm_attached_effect directly (C values, no guest registers) */
static inline void call_battle_updateArmAttachedEffectObject(BattleObject *obj) {
    update_arm_attached_effect(obj);
}

/* Each Param1 value selects an 8-byte table entry that starts with the sprite's
 * category and index. */
#define SPRITE_LOAD_MODE_sub_80E091C 0x80

/* First-frame setup of an arm-attached effect object: load its sprite, make it
 * visible and facing the right way, then run its first update. */
void init_arm_attached_effect_object(BattleObject *object) {
    const Rec_byte_80E08E4 *sprite_entry = &byte_80E08E4[object->Param1];
    object->ExtraWord60 = (uintptr_t)sprite_entry;

    u32 sprite_category = sprite_entry->unk_00;
    u32 sprite_index = sprite_entry->unk_01;
    call_sprite_load_sub_80E091C(SPRITE_LOAD_MODE_sub_80E091C, sprite_category, sprite_index, (ObjectHeader *)object);
    call_sprite_loadAnimationData_sub_80E091C((ObjectHeader *)object);
    call_sprite_noShadow_sub_80E091C((ObjectHeader *)object);

    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;

    u32 flip = call_object_getFlip_sub_80E091C(object);
    call_sprite_setFlip_sub_80E091C(flip, (uintptr_t)object);

    /* Advance to the update state, clearing the action, phase and init bytes. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    call_battle_updateArmAttachedEffectObject(object);
}

/* battle_initArmAttachedEffectObject_80E091C(r5 = battle object) */
Next battle_initArmAttachedEffectObject_80E091C(void) {
    init_arm_attached_effect_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateArmAttachedEffectObject ── */
u32 battle_time_stop_flag(void);
BlindLookup look_up_blinded_player(u32 alliance, bool carry, u32 *player_side);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
u32 set_panels_from_object(BattleObject *obj);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 object_read_flags(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Data the effect's creator hands it, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u32 KeepAliveFlags; /* owner object flags, any of which keeps the effect alive */
} ArmEffectOwnerData;

enum {
    ARM_EFFECT_SOUND_PERIOD = 0x3C, /* frames between repeats of the effect's sound */
    ARM_POSITION_KIND = 5           /* which arm anchor point to look up */
};

/* Per-frame update of an effect object that stays attached to a battle object's arm.
 * It follows the owner's arm and frees itself once the handle that points to it is
 * cleared, or the owner loses the object flag that keeps the effect alive. */
void update_arm_attached_effect(BattleObject *obj) {
    if (battle_time_stop_flag() != 0) {
        return;
    }

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Hide the effect if the opposing player is blinded. */
    u32 player_side = 0;
    BlindLookup lookup = look_up_blinded_player(obj->Alliance, false, &player_side);
    if (lookup.result == 0) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    /* With Param1 clear, replay the sound each time the timer runs out. */
    if (obj->Param1 == 0) {
        s32 timer = obj->Timer - 1;
        obj->Timer = timer;
        if (timer <= 0) {
            obj->Timer = ARM_EFFECT_SOUND_PERIOD;
            play_sound_effect(SOUND_UNK_88, player_side);
        }
    }

    /* Move to the owner's arm: offset the owner's X and Z (16.16 fixed point). */
    BattleObject *owner = obj->RelatedObject1Ptr;
    ArmPosition_getBattleArmPositionMaybe_8018810 arm =
        get_battle_arm_position(owner->NameID, ARM_POSITION_KIND, owner->Alliance, owner->DirectionFlip);
    u32 x = owner->XCoord + (arm.x << 16);
    u32 y = owner->YCoord;
    u32 z = owner->ZCoord + (arm.y << 16);
    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;

    set_panels_from_object(obj);
    if (check_current_panel(obj).resultX == 0) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    /* The second extra word points to the handle that refers to this effect. */
    if (*obj->ExtraWords64 != 0) {
        u32 owner_flags = object_read_flags(obj->RelatedObject1Ptr);
        /* The first extra word points to the data naming the owner flags to watch. */
        u32 keep_alive_mask = ((ArmEffectOwnerData *)obj->ExtraBytes60)->KeepAliveFlags;
        if (owner_flags & keep_alive_mask) {
            update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj);
            return;
        }
    }

    *obj->ExtraWords64 = 0;
    release_battle_object_memory(obj);
}

/* battle_updateArmAttachedEffectObject(r5 = effect object) */
Next battle_updateArmAttachedEffectObject(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    update_arm_attached_effect(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnParentLinkedObj6 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PARENT_LINKED_OBJECT_INDEX = 6 /* type 4 object that this function spawns */
};

/* Spawn a type 4 battle object of kind 6 tied to `parent`: it takes the parent's
 * alliance and facing, remembers the parent and the slot that tracks it, and its
 * address is written into that slot. Nothing is written if the spawn fails.
 * x, y, z and params are handed straight to the spawner, whose result is returned. */
SpawnedBattleObject spawn_parent_linked_obj6(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 *slot) {
    SpawnedBattleObject spawned = spawn_type4(PARENT_LINKED_OBJECT_INDEX, x, y, z, params);
    BattleObject *child = spawned.object;

    if (child != NULL) {
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->RelatedObject1Ptr = parent;
        child->ExtraWord64 = (uintptr_t)slot;
        *slot = (uintptr_t)spawned.object;
    }
    return spawned;
}

/* battle_spawnParentLinkedObj6(r1, r2, r3, r4 = spawn arguments, r5 = parent, r7 = slot)
 * r3 is left as the spawner returns it; r5 is the parent again. */
Next battle_spawnParentLinkedObj6(void) {
    u32 parent = R5;
    SpawnedBattleObject spawned = spawn_parent_linked_obj6(R1, R2, R3, R4, G(BattleObject, parent), G(u32, R7));
    R3 = spawned.z_or_pool_end;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── setWord8To8_80E0A0A ── */
/*
 * setWord8To8_80E0A0A: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E0A0A-080E0AD4 THUMB, bn6f asm31.s:95042). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E0A0A_typed) */
static Next L_setWord8To8_80E0A0A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080E0A0A: mov r1, #8 */
    r1 = 8;
    /* 080E0A0C: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
    /* 080E0A0E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_80E0A0A_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setWord8To8_80E0A0A);
    LR = return_address;
}

/*
 * setWord8To8_80E0A0A(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setWord8To8_80E0A0A(void) {
    sub_80E0A0A_typed(R0);
    return DONE;
}
