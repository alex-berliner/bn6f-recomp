/*
 * battle/objects/anubis_and_meteors.c
 * The Anubis statue and the falling Meteors.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x55_80CF0D0 ── */
/* the handlers of off_80CF0E4 (typed functions, called directly) */
u32 init_enemy_object(BattleObject *obj, u32 hit_context, u32 handler_arg_b, u32 handler_arg_c, u32 handler_arg_d);
u32 update_enemy_object_frame(ObjectHeader *object, ObjectHeader *object_addr, u32 hit_context, u32 handler_arg_b,
                              u32 handler_arg_c, u32 handler_arg_d);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Per-frame update of battle object type 3 #0x55: dispatch on its current state
 * (init, update as an enemy object, or destroy). CurState is a byte offset into
 * the handler table. */
static u32 run_object_state_t3_0x55_80CF0D0(BattleObject *obj, u32 hit_context, u32 handler_arg_b, u32 handler_arg_c,
                                            u32 handler_arg_d) {
    u32 state_offset = obj->CurState;
    /* State handler address table in ROM */

    switch (state_offset) {
    case CUR_STATE_INITIALIZE:
        return init_enemy_object(obj, hit_context, handler_arg_b, handler_arg_c, handler_arg_d);
    case CUR_STATE_UPDATE:
        return update_enemy_object_frame((ObjectHeader *)obj, (ObjectHeader *)obj, hit_context, handler_arg_b,
                                         handler_arg_c, handler_arg_d);
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        return (uintptr_t)obj;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b580) */
        return (uintptr_t)obj;
    }
}

/* t3_0x55_80CF0D0(r5 = battle object); registers and flags are left by the state handler */
Next t3_0x55_80CF0D0(void) {
    R5 = run_object_state_t3_0x55_80CF0D0(G(BattleObject, R5), R4, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_initEnemyObjectFromTable_80CF0F0 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
u32 update_enemy_object_frame(ObjectHeader *object, ObjectHeader *object_addr, u32 hit_context, u32 handler_arg_b,
                              u32 handler_arg_c, u32 handler_arg_d);

enum {
    ENEMY_SPRITE_LOAD_FLAGS_battle_initEnemyObjectFromTable_80CF0F0 = 0x80,
    ENEMY_SPAWN_HEIGHT = 0xA00000,
    ENEMY_SPAWN_Z_VELOCITY = 0x80000,
    ENEMY_NAME_ID_BASE = 0xDB, /* name ID of the variant with Param1 == 0 */
    ENEMY_SELF_COLLISION_TYPE_battle_initEnemyObjectFromTable_80CF0F0 = 0x13,
    ENEMY_TARGET_COLLISION_TYPE_battle_initEnemyObjectFromTable_80CF0F0 = 0x14,
    ENEMY_HIT_MODIFIER_battle_initEnemyObjectFromTable_80CF0F0 = 3
};

/* Initialize this battle object from its Param1 variant: load its sprite, place it
 * above its panel, give it HP and collision, then run its first frame update.
 * The object is freed if no collision data can be allocated.
 * The hit context and handler arguments are only handed on to the frame update.
 * Returns the object pointer left by the frame update (or the freed object itself). */
u32 init_enemy_object(BattleObject *obj, u32 hit_context, u32 handler_arg_b, u32 handler_arg_c, u32 handler_arg_d) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    Rec_byte_80CF0C0 *entry = &byte_80CF0C0[obj->Param1];
    obj->ExtraWord60 = (uintptr_t)entry;

    /* sprite setup */
    load_object_sprite_sprite_load(ENEMY_SPRITE_LOAD_FLAGS_battle_initEnemyObjectFromTable_80CF0F0, entry->unk_00,
                                   entry->unk_01, header);
    set_sprite_shadow_flags(header);

    entry = obj->EnemyInitParams;
    u8 animation = entry->unk_03;
    obj->CurAnim = animation;
    obj->CurAnimCopy = animation;
    set_sprite_animation_sprite_setAnimation(header, animation);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* position and stats */
    set_coordinates_from_panels(obj);
    obj->ZCoord = ENEMY_SPAWN_HEIGHT;
    obj->FuturePanelXY = obj->PanelXY;
    obj->NameID = ENEMY_NAME_ID_BASE + obj->Param1;
    obj->ZVelocity = ENEMY_SPAWN_Z_VELOCITY;
    obj->Element = 0;
    obj->Timer = entry->unk_06;

    entry = obj->EnemyInitParams;
    u16 hp = entry->unk_04;
    obj->HP = hp;
    obj->MaxHP = hp;

    obj->ExtraWord64 = 1;
    obj->Timer2 = 1;

    /* collision */
    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return (uintptr_t)obj;
    }
    u32 frozen_self_flags = ENEMY_TARGET_COLLISION_TYPE_battle_initEnemyObjectFromTable_80CF0F0;
    setup_collision_data_reporting_frozen_flags(
        collision, obj, obj, ENEMY_SELF_COLLISION_TYPE_battle_initEnemyObjectFromTable_80CF0F0,
        ENEMY_TARGET_COLLISION_TYPE_battle_initEnemyObjectFromTable_80CF0F0,
        ENEMY_HIT_MODIFIER_battle_initEnemyObjectFromTable_80CF0F0, &frozen_self_flags);
    clear_collision_region_object_clearCollisionRegion(obj);
    present_collision_data(obj);

    /* the frame update gets the new collision data, as presenting it leaves it */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return update_enemy_object_frame(header, header, hit_context, handler_arg_b, handler_arg_c, handler_arg_d);
}

/* battle_initEnemyObjectFromTable_80CF0F0(r5 = battle object) */
Next battle_initEnemyObjectFromTable_80CF0F0(void) {
    R5 = init_enemy_object(G(BattleObject, R5), R4, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_updateEnemyObjectFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void finish_hit_reaction(u32 *hit_sound_param, BattleObject *object);
void count_down_object_timer(BattleObject *object);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
u32 present_collision_data(BattleObject *battle_object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of an enemy battle object: show it, resolve last frame's hit
 * reaction and timers, run the handler for its current action, then present its
 * collision data and sprite. The hit sound parameter may be replaced by the hit
 * reaction before it reaches the action handler; the hit context and the four
 * handler arguments are passed on unchanged. Returns the object's address. */
static u32 run_enemy_object_frame(ObjectHeader *object, ObjectHeader *object_addr, u32 hit_sound_param, u32 hit_context,
                                  u32 handler_arg_b, u32 handler_arg_c, u32 handler_arg_d) {
    object->Flags |= OBJECT_FLAG_VISIBLE;

    clear_final_palette(object_addr);

    BattleObject *battle_object = (BattleObject *)object_addr;
    finish_hit_reaction(&hit_sound_param, battle_object);
    count_down_object_timer(battle_object);

    /* Run this object's current action from the enemy action handler table.
     * The third argument carries nothing from this function. */
    dispatch_battle_action(A_off_80CF1B8, hit_sound_param, 0, hit_context, battle_object, handler_arg_b, handler_arg_c,
                           handler_arg_d);

    present_collision_data(battle_object);
    update_object_sprite_object_updateSprite(battle_object);
    return (uintptr_t)object_addr;
}

/* The same frame update for callers that have no hit sound parameter to hand on. */
u32 update_enemy_object_frame(ObjectHeader *object, ObjectHeader *object_addr, u32 hit_context, u32 handler_arg_b,
                              u32 handler_arg_c, u32 handler_arg_d) {
    return run_enemy_object_frame(object, object_addr, 0, hit_context, handler_arg_b, handler_arg_c, handler_arg_d);
}

/* battle_updateEnemyObjectFrame: the object address comes in on the object's
 * output register; the hit sound parameter, hit context and handler arguments
 * are passed through. */
Next battle_updateEnemyObjectFrame(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    R5 = run_enemy_object_frame(G(ObjectHeader, R5), G(ObjectHeader, R5), R2, R4, R9, R11, R12);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_destroySelfAndRemove ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_object_flags2(BattleObject *object_addr);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_object_destroySelfAndRemove(BattleObject *object_addr) {
    return get_object_flags2(object_addr);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_destroySelfAndRemove(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
/* generated wrapper: battle_dispatchDestroyEvents_802EF5C calls its typed function dispatch_destroy_events directly (C values, no guest registers) */
static inline void call_battle_dispatchDestroyEvents_802EF5C_object_destroySelfAndRemove(u32 dispatch_state) {
    dispatch_destroy_events(G(BattleObject, dispatch_state));
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void spawn_with_object_attrs(u32 attrs, BattleObject *object);
BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);

enum {
    DESTROY_FLAG2_SPECIAL_EFFECT = 0x8000,                        /* object has its own way of dying */
    DESTROY_FLAG2_SPAWN_ATTRS = 0x300000,                         /* effect is built from the object itself */
    DESTROY_SPAWN_ATTRS_object_destroySelfAndRemove = 3,          /* attributes for the effect built from the object */
    DESTROY_BLINK_RUNNING_object_destroySelfAndRemove = 0,        /* death blink still in progress */
    DESTROY_BLINK_EXPIRED_object_destroySelfAndRemove = 1,        /* death blink over, no explosion */
    EXPLOSION_HEIGHT = 0x100000,                                  /* added to the object's Z */
    BLINK_EXPLOSION_HEIGHT_object_destroySelfAndRemove = 0xC0000, /* added to the object's Z */
    EXPLOSION_EFFECT_object_destroySelfAndRemove = 0,             /* effect parameters of the ordinary death */
    BLINK_EXPLOSION_EFFECT = 0x14                                 /* effect parameters after the blink step */
};

/* Spawn a type-1 effect object at the object's position, raised by the given height. */
static void spawn_destroy_effect_object_destroySelfAndRemove(BattleObject *object, u32 height, u32 effect) {
    const Rec_spawn_destroy_effect_object_destroySelfAndRemove_position *position =
        (const Rec_spawn_destroy_effect_object_destroySelfAndRemove_position *)&object->XCoord;
    u32 x = position->unk_00;
    u32 y = position->unk_04;
    u32 z = position->unk_08;

    spawn_effect_object_0(x, y, z + height, effect);
}

/* Free the object's collision and panel reservation, play its death effect, then
 * hide it, drop it from the battle lists and move it to the destroy state.
 * Returns early while the death blink is still running, with the blink step's
 * flag mask; otherwise returns the count reported by the battle list clear. */
static u32 destroy_self_and_remove(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);

    u32 panelX = object->FuturePanelX;
    u32 panelY = object->FuturePanelY;
    RemovePanelReserveResult panel = remove_panel_reserve(panelX, panelY, (uintptr_t)object);

    u32 flags = call_object_getFlag2_object_destroySelfAndRemove(object);
    if (!(flags & DESTROY_FLAG2_SPECIAL_EFFECT)) {
        /* Ordinary death: bomb sound and explosion. */
        call_PlaySoundEffect_object_destroySelfAndRemove(SOUND_HIT_BOMB_1, panel.reserve_flag_or_lookup_address);
        spawn_destroy_effect_object_destroySelfAndRemove(object, EXPLOSION_HEIGHT,
                                                         EXPLOSION_EFFECT_object_destroySelfAndRemove);
    } else if (flags & DESTROY_FLAG2_SPAWN_ATTRS) {
        spawn_with_object_attrs(DESTROY_SPAWN_ATTRS_object_destroySelfAndRemove, object);
    } else {
        BlinkResult_battle_objectDestroyBlinkStep blink = destroy_blink_step(flags, object);
        if (blink.state == DESTROY_BLINK_RUNNING_object_destroySelfAndRemove) {
            return blink.mask;
        }
        if (blink.state != DESTROY_BLINK_EXPIRED_object_destroySelfAndRemove) {
            spawn_destroy_effect_object_destroySelfAndRemove(object, BLINK_EXPLOSION_HEIGHT_object_destroySelfAndRemove,
                                                             BLINK_EXPLOSION_EFFECT);
        }
    }

    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    call_battle_dispatchDestroyEvents_802EF5C_object_destroySelfAndRemove((uintptr_t)object);
    u32 listCount, lastListEntry;
    clear_battle_object_list((uintptr_t)object, &listCount, &lastListEntry);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return listCount;
}

/* object_destroySelfAndRemove(r5 = battle object) -> r1 */
Next object_destroySelfAndRemove(void) {
    u32 object = R5;
    u32 saved_r7 = R7;
    R1 = destroy_self_and_remove(G(BattleObject, object));
    R5 = object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_fallAndLand_80CF250 ── */
u32 check_current_panel_solid(BattleObject *obj);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

#define SOLID_PANEL_REQUIRED  0x10       /* panel flags the landing panel must have */
#define SOLID_PANEL_FORBIDDEN 0x0F880080 /* panel flags the landing panel must not have */

enum {
    LANDING_SHAKE_MAGNITUDE_battleObject_fallAndLand_80CF250 = 2,
    LANDING_SHAKE_FRAMES_battleObject_fallAndLand_80CF250 = 30,
    LANDING_SOUND_battleObject_fallAndLand_80CF250 = 0xC0
};

/* The object failed to land on usable ground: drop its collision, zero its HP
 * and switch it to the destruction action. */
static void destroy_on_landing(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);

    obj->HP = 0;
    obj->CurAction = CUR_ACTION_ENTER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Collect the whole flag word of a panel by testing one flag at a time. */
static u32 read_panel_flags(u32 panel_x, u32 panel_y) {
    u32 flags = 0;

    for (u32 flag = 1; flag != 0; flag <<= 1) {
        if (check_panel_flags(panel_x, panel_y, flag, 0).result != 0) {
            flags |= flag;
        }
    }
    return flags;
}

/* Move a falling object down by its Z velocity. On reaching the ground, shake the
 * screen and start the landed action if the panel can take it; otherwise destroy it.
 * Returns the Z velocity while airborne, 0 if destroyed, else what setting the
 * collision region returned. */
static u32 update_falling_object_sub_80CF250(BattleObject *obj) {
    u32 z = obj->ZCoord;
    u32 velocity = obj->ZVelocity;

    obj->ZCoord = z - velocity;
    if ((s32)z > (s32)velocity) {
        return velocity; /* still in the air */
    }
    obj->ZCoord = 0;

    if (check_current_panel_solid(obj) == 0) {
        destroy_on_landing(obj);
        return 0;
    }

    camera_initShakeEffect(LANDING_SHAKE_MAGNITUDE_battleObject_fallAndLand_80CF250,
                           LANDING_SHAKE_FRAMES_battleObject_fallAndLand_80CF250);

    PanelCheckResult_object_checkPanelParameters panel =
        check_panel_flags(obj->PanelX, obj->PanelY, SOLID_PANEL_REQUIRED, SOLID_PANEL_FORBIDDEN);
    if (panel.result == 0) {
        destroy_on_landing(obj);
        return 0;
    }

    /* the sound call's second value is the landing panel's flag word */
    u32 panel_flags = read_panel_flags(obj->PanelX, obj->PanelY);
    u32 collision_data = set_collision_region_object_setCollisionRegion(obj, 1);
    play_sound_effect(LANDING_SOUND_battleObject_fallAndLand_80CF250, panel_flags);

    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
    return collision_data;
}

Next battleObject_fallAndLand_80CF250(void) {
    R1 = update_falling_object_sub_80CF250(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectTickPanelEffectsAndRegion_80CF2B4 ── */
BattleOverResult check_battle_over(void);
PickedPanel_sub_80CF332 pick_random_other_panel(BattleObject *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    ATTACK_PARAM_REGION_PERIOD = 2, /* byte of the parameter block: ticks between two collision regions */
    EFFECT_PERIOD_TICKS = 0x10,     /* ticks between the effects on a random other panel */
    REGION_ELEMENT_battle_objectTickPanelEffectsAndRegion_80CF2B4 =
        5,                     /* element of the collision region on the object's panel */
    REGION_DAMAGE = 0x00810001 /* damage word of that collision region */
};

/* Per-frame update of an attack object: every 16 ticks it spawns a type 4 object on a randomly
 * picked other panel, and whenever Timer2 runs out it spawns a collision region on its own panel.
 * Moves to the next action once the battle is over.
 * Returns the tick's second result word, taken from the latest of the steps that produces one. */
static u32 update_attack_object_sub_80CF2B4(BattleObject *object) {
    BattleOverResult battle = check_battle_over();
    if (battle.lastByte != 0) {
        object->CurAction = CUR_ACTION_ENTER;
        object->CurPhaseAndPhaseInitialized = 0;
        return battle.lastByte;
    }
    u32 tick_result = battle.lastByte;

    /* countdown to the next targeted effect */
    u32 period = object->ExtraWord64;
    object->ExtraWord64 = period - 1;
    if (period <= 1) {
        object->ExtraWord64 = EFFECT_PERIOD_TICKS;

        PickedPanel_sub_80CF332 panel = pick_random_other_panel(object);
        tick_result = panel.y;
        if (panel.x != 0) {
            PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(panel.x, panel.y);
            tick_result = spawn_type4_object(pos.x, pos.y, 0, 1).list_head_or_slot_map;
        }
    }

    /* Timer2: countdown to the next collision region */
    u32 old_timer = object->Timer2;
    object->Timer2 = old_timer - 1;
    if (old_timer > 1) {
        return tick_result;
    }

    /* reload the timer from byte 2 of the attack's parameter block */
    object->Timer2 = object->ExtraBytes60[ATTACK_PARAM_REGION_PERIOD];

    u32 alliance = object->Alliance;
    u32 region_setting = byte_80CF31C[alliance]; /* one word per side */
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 z = object->ZCoord;

    CollisionRegionResult region =
        spawn_collision_region_impl(panel_x, panel_y, REGION_ELEMENT_battle_objectTickPanelEffectsAndRegion_80CF2B4, z,
                                    region_setting, object, REGION_DAMAGE, 0);
    /* the panel row stays where the spawn does not replace it */
    return (panel_y & ~region.done_mask) | region.panel_x;
}

/* battle_objectTickPanelEffectsAndRegion_80CF2B4(r5 = attack object) */
Next battle_objectTickPanelEffectsAndRegion_80CF2B4(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* callees may change these */
    R1 = update_attack_object_sub_80CF2B4(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_freeWithCollision ── */
/*
 * object_freeWithCollision: Destructor that releases a battle object's collision slot and then frees the object
 * itself.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080CF324-080CF332
 * THUMB, bn6f asm31.s:54531). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_freeWithCollision_typed) */
static Next L_object_freeWithCollision(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
    /* 080CF324: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080CF326: ldr r0, [r5,#0x54] */
    r0 = LD32(r5 + 0x54);
    /* 080CF328: bl object_freeCollisionData */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80CF32C | 1u;
        CALL_LEAF(object_freeCollisionData, 0x80CF32C);
        SYNC_CHECK(0x80CF32C, R5);
        lr = LR;
        RET_ASSERT(0x80CF32C);
    }
    /* 080CF32C: bl object_freeMemory */
    {
        SYNC_SNAP(R5) LR = (u32)0x80CF330 | 1u;
        CALL_LEAF(object_freeMemory, 0x80CF330);
        SYNC_CHECK(0x80CF330, R5);
        lr = LR;
        RET_ASSERT(0x80CF330);
    }
    /* 080CF330: pop {pc} */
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
static void object_freeWithCollision_typed(u32 battle_object_pointer) {
    R5 = battle_object_pointer;
    u32 return_address = LR;
    run(L_object_freeWithCollision);
    LR = return_address;
}

/*
 * object_freeWithCollision(r5 = battle_object_pointer) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next object_freeWithCollision(void) {
    object_freeWithCollision_typed(R5);
    return DONE;
}

/* ── battleObject_pickRandomOtherPanel_80CF332 ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

enum {
    PANEL_LIST_SIZE_battleObject_pickRandomOtherPanel_80CF332 = 0x18, /* room for the candidate panels, one byte each */
    PANEL_COLUMN_MASK_battleObject_pickRandomOtherPanel_80CF332 = 7,  /* packed panel: column in the low bits */
    PANEL_ROW_SHIFT_battleObject_pickRandomOtherPanel_80CF332 = 4     /* packed panel: row in the high nibble */
};

/* Pick a random panel, other than the object's current one, that passes the
 * panel filter for the object's alliance. */
PickedPanel_sub_80CF332 pick_random_other_panel(BattleObject *object) {
    /* One pair of filter words (required, forbidden) per alliance. */
    const Rec_byte_80CF364 *filter = &byte_80CF364[object->Alliance];
    u8 panel_list[PANEL_LIST_SIZE_battleObject_pickRandomOtherPanel_80CF332];
    u32 count = get_other_panels_filtered(filter->unk_00, filter->unk_04, object, panel_list);
    PickedPanel_sub_80CF332 picked;

    if (count == 0) {
        picked.x = 0;
        picked.y = 0;
    } else {
        u32 index = bios_divide(step_positive_rng().value, count).remainder;
        u32 panel = panel_list[index];

        picked.x = panel & PANEL_COLUMN_MASK_battleObject_pickRandomOtherPanel_80CF332;
        picked.y = panel >> PANEL_ROW_SHIFT_battleObject_pickRandomOtherPanel_80CF332;
    }
    return picked;
}

/* battleObject_pickRandomOtherPanel_80CF332(r5 = battle object) -> r0 = panel x (0 if none), r1 = panel y */
Next battleObject_pickRandomOtherPanel_80CF332(void) {
    PickedPanel_sub_80CF332 picked = pick_random_other_panel(G(BattleObject, R5));
    R0 = picked.x;
    R1 = picked.y;
    RETURN_TO_CALLER();
}

/* ── spawnFieldBattleObject55 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);

#define FIELD_OBJECT_55_TYPE        0x55
#define FIELD_OBJECT_55_HEADER_FLAG 0x10

/* Spawn battle object #0x55 (a type-3 object) on panel (panelX, panelY), on the same side and facing
 * as the spawner, and register it as a field battle object. Returns the spawner. */
u32 spawn_field_object_55(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams, BattleObject *spawner,
                          u32 damage) {
    u32 result = (uintptr_t)spawner;

    SpawnedBattleObject spawned = spawn_type3(FIELD_OBJECT_55_TYPE, panelY, spawnY, spawnZ, spawnParams);
    if (spawned.object == NULL) {
        return result;
    }

    BattleObject *object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    u32 allianceAndFlip = spawner->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    (object)->Flags |= FIELD_OBJECT_55_HEADER_FLAG;

    place_battle_object(spawned.object, allianceAndFlip, 1);
    return result;
}

Next spawnFieldBattleObject55(void) {
    u32 result = spawn_field_object_55(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = result;
    RETURN_TO_CALLER();
}

/* ── t3_0x56_80CF3BE ── */
/* the handlers of off_80CF3D0 (typed functions, called directly) */
void init_launched_object_sub_80CF3DC(BattleObject *self);
void run_object_frame_update(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Per-frame update of battle object type 3, index 0x56: run the handler for
 * its current state (init, frame update or destroy). CurState is already a
 * byte offset into the handler table. */
static void update_t3_object_0x56(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_launched_object_sub_80CF3DC(object);
        break;
    case CUR_STATE_UPDATE:
        run_object_frame_update(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b580) */
        break;
    }
}

/* t3_0x56_80CF3BE(r5 = battle object); outputs are whatever the handler leaves */
Next t3_0x56_80CF3BE(void) {
    update_t3_object_0x56(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpawnAndLaunch_80CF3DC ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ObjectFlip read_object_flip(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
void set_hit_effect_from_element(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
CollisionWalkCompare store_hit_and_cover_panels(BattleObject *battle_object, u32 *row_out, u32 *bitmap_out,
                                                u32 *filter_out);
call_object_spawnType4_result_sub_80E43F6 spawn_object_for_parent(BattleObject *parent, u32 spawn_arg1, u32 spawn_arg2,
                                                                  u32 spawn_arg3, u32 spawn_arg4);

enum {
    DIVER_SPRITE_LOAD_FLAGS = 0x80,
    DIVER_SPRITE_CATEGORY = 0xC,
    DIVER_SPEED = 16 << 16,           /* per frame along X and down, 16.16 */
    DIVER_START_DISTANCE = 256 << 16, /* behind its panel, 16.16 */
    DIVER_START_HEIGHT = 256 << 16,   /* above its panel, 16.16 */
    DIVER_HIT_MODIFIER = 3,
    DIVER_MARKER_PARAMS = 0x100, /* parameters of the object that marks its panel */
};

/* Sets up an object that dives onto its panel from behind and above, as its table entry (chosen by Param1)
 * says, and marks that panel with another object. Without free collision data it frees itself. */
void init_launched_object_sub_80CF3DC(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    object->Flags |= OBJECT_FLAG_VISIBLE;
    Rec_byte_80CF3AC *launch = &byte_80CF3AC[object->Param1];
    object->SpawnLaunchParams = launch;

    load_object_sprite_sprite_load(DIVER_SPRITE_LOAD_FLAGS, DIVER_SPRITE_CATEGORY, launch->unk_00, header);
    object->CurAnim = launch->unk_01;
    object->CurAnimCopy = launch->unk_01;
    set_sprite_animation_sprite_setAnimation(header, launch->unk_01);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_no_shadow(header);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    set_coordinates_from_panels(object);
    u32 facing = front_direction_of(object).facing_multiplier;
    object->XVelocity = facing * DIVER_SPEED;
    object->ZVelocity = DIVER_SPEED;
    object->XCoord -= facing * DIVER_START_DISTANCE;
    object->ZCoord = DIVER_START_HEIGHT;
    object->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }
    setup_collision_data(collision, object, object, launch->unk_02, launch->unk_03, DIVER_HIT_MODIFIER);
    set_hit_effect_from_element(object);
    clear_collision_region_object_clearCollisionRegion(object);
    u32 walk_row, walk_bitmap, walk_filter;
    store_hit_and_cover_panels(object, &walk_row, &walk_bitmap, &walk_filter);
    /* the marker takes its Z from what covering the panels leaves; it sits on its panel anyway */
    spawn_object_for_parent(object, object->PanelX, object->PanelY, walk_filter, DIVER_MARKER_PARAMS);
    object->CurState = CUR_STATE_UPDATE;
}

/* battleObject_initSpawnAndLaunch_80CF3DC(r5 = battle object) */
Next battleObject_initSpawnAndLaunch_80CF3DC(void) {
    u32 saved_r7 = R7;
    init_launched_object_sub_80CF3DC(G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_runFrameUpdate ── */
/* Prototypes of the game functions it calls. */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
void tick_timer_then_play_sfx(BattleObject *obj, u32 sfx_arg);
void update_bomb_fall(BattleObject *bomb);
void destroy_object_with_panel_effect(BattleObject *obj);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);

/* CurAction is a byte offset into the table of action handlers. */
enum {
    ACTION_WAIT_TIMER_object_runFrameUpdate = 0,
    ACTION_FALL_AND_LAND_object_runFrameUpdate = 4,
    ACTION_DAMAGE_PANEL_AND_DESTROY = 8,
    /* The wait handler's sound argument: nothing in this function chooses one. */
    UNUSED_SFX_ARG = 0
};

/* Per-frame update of a bomb-like battle object: take its collision data off the
 * field, spawn any hit effect, run its current action, then redraw it and put
 * the collision data back. */
void run_object_frame_update(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    switch (object->CurAction) {
    case ACTION_WAIT_TIMER_object_runFrameUpdate:
        tick_timer_then_play_sfx(object, UNUSED_SFX_ARG);
        break;
    case ACTION_FALL_AND_LAND_object_runFrameUpdate:
        update_bomb_fall(object);
        break;
    case ACTION_DAMAGE_PANEL_AND_DESTROY:
        destroy_object_with_panel_effect(object);
        break;
    default:
        /* No handler: the table has only these three entries. */
        break;
    }

    update_object_sprite_object_updateSprite(object);
    present_collision_data(object);
}

Next object_runFrameUpdate(void) {
    run_object_frame_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tickTimerThenPlaySfxAndSetAction4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool carry;
    bool overflow;
} call_PlaySoundEffect_result_battle_tickTimerThenPlaySfxAndSetAction4;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_tickTimerThenPlaySfxAndSetAction4
call_PlaySoundEffect_battle_tickTimerThenPlaySfxAndSetAction4(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_tickTimerThenPlaySfxAndSetAction4){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

#define SFX_TIMER_EXPIRED                                    0xC4
#define TIMER_RELOAD                                         0x10
#define NEXT_ACTION_battle_tickTimerThenPlaySfxAndSetAction4 4

/* Count the battle object's timer down by one frame. When it runs out, reload it,
 * play a sound effect and move the object on to action 4. */
void tick_timer_then_play_sfx(BattleObject *obj, u32 sfx_arg) {
    u32 timer = obj->Timer;
    u32 remaining = timer - 1;

    obj->Timer = remaining;
    if (remaining != 0) {
        /* flags are those of the decrement */
        return;
    }

    obj->Timer = TIMER_RELOAD;
    call_PlaySoundEffect_battle_tickTimerThenPlaySfxAndSetAction4(SFX_TIMER_EXPIRED, sfx_arg);
    obj->CurAction = NEXT_ACTION_battle_tickTimerThenPlaySfxAndSetAction4;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next battle_tickTimerThenPlaySfxAndSetAction4(void) {
    tick_timer_then_play_sfx(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_updateBombFallLanding ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_updateBombFallLanding(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_updateBombFallLanding;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_updateBombFallLanding
call_PlaySoundEffect_battle_updateBombFallLanding(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_updateBombFallLanding){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_battle_updateBombFallLanding(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_updateBombFallLanding(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* Panel flags on which a landing bomb explodes */
#define BOMB_HIT_PANEL_MASK 0x0F800010
#define BOMB_EFFECT_ID      5
#define BOMB_LANDED_ACTION  8
#define BOMB_SHAKE_TIME     0xF

/* Move a thrown bomb along its arc. When its timer runs out, snap it to its panel,
 * explode if the panel can be hit, and switch to the landed action. */
void update_bomb_fall(BattleObject *bomb) {
    if (--bomb->Timer != 0) {
        /* Still in the air */
        bomb->XCoord += bomb->XVelocity;
        bomb->ZCoord -= bomb->ZVelocity;
        return;
    }

    /* Touch down on the target panel */
    call_object_setCoordinatesFromPanels_battle_updateBombFallLanding(bomb);
    bomb->ZCoord = 0;

    PanelLookup_object_getPanelParameters panel = find_panel_parameters(bomb->PanelX, bomb->PanelY);

    if (panel.flags & BOMB_HIT_PANEL_MASK) {
        /* Explosion effect at the bomb's position, with sound */
        u32 x = bomb->XCoord;
        u32 y = bomb->YCoord;
        u32 z = bomb->ZCoord;
        spawn_effect_object_0(x, y, z, BOMB_EFFECT_ID);

        call_PlaySoundEffect_battle_updateBombFallLanding(SOUND_HIT_BOMB_1, y);
        Rec_falling_object_impact_vars *extra_vars = bomb->FallingImpactParams;
        u32 shake_magnitude = extra_vars->unk_04;
        if (shake_magnitude != 0) {
            call_camera_initShakeEffect_80302a8_battle_updateBombFallLanding(shake_magnitude, BOMB_SHAKE_TIME);
        }

        call_object_setCollisionRegion_battle_updateBombFallLanding(1, bomb);
    }

    bomb->CurAction = BOMB_LANDED_ACTION;
    bomb->CurPhaseAndPhaseInitialized = 0;
    bomb->Flags &= ~OBJECT_FLAG_VISIBLE;
}

Next battle_updateBombFallLanding(void) {
    u32 object = R5;
    update_bomb_fall(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_damagePanelAndDestroy_80CF554 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_sub_80CF554(void) {
    return step_positive_rng().value;
}

CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
PanelChange break_panel_object_breakPanel_dup2(u32 panel_x, u32 panel_y);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* The panel effect in the object's extra vars: what happens to its panel when it is destroyed.
 * Any other value breaks the panel. */
enum {
    PANEL_EFFECT_NONE = 0,
    PANEL_EFFECT_CRACK = 1,
    PANEL_EFFECT_MAYBE_CRACK = 3, /* 50% chance to crack */
};

/* Apply the object's parting effect to its panel, hide it, drop its collision and move it to the
 * destroy state. */
void destroy_object_with_panel_effect(BattleObject *obj) {
    Rec_destroy_object_with_panel_effect_extra_vars *extra_vars = obj->PanelEffectParams;
    u32 effect = extra_vars->unk_05;

    if (effect == PANEL_EFFECT_CRACK) {
        crack_panel_object_crackPanel(obj->PanelX, obj->PanelY);
    } else if (effect == PANEL_EFFECT_MAYBE_CRACK) {
        if ((call_GetPositiveSignedRNG_sub_80CF554() & 1) == 0) {
            crack_panel_object_crackPanel(obj->PanelX, obj->PanelY);
        }
    } else if (effect != PANEL_EFFECT_NONE) {
        break_panel_object_breakPanel_dup2(obj->PanelX, obj->PanelY);
    }

    obj->Flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;
    clear_collision_region_object_clearCollisionRegion(obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_damagePanelAndDestroy_80CF554(r5 = battle object) */
Next battleObject_damagePanelAndDestroy_80CF554(void) {
    destroy_object_with_panel_effect(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType86WithAlliance ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { TYPE3_OBJECT_86 = 0x56 }; /* id passed to object_spawnType3 */

/* Spawn the object at (panelX, panelY) with the given element and damage,
 * on the same side and facing the same way as the parent object.
 * The second result value is the copied alliance and facing, or panelX if the spawn failed. */
SpawnType86Result spawn_type86_with_alliance(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                             BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(TYPE3_OBJECT_86, panelY, element, spawnArg3, spawnArg4);

    BattleObject *object = spawned.object;
    u32 allianceOrPanelX = panelX;

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        allianceOrPanelX = parent->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = allianceOrPanelX;
    }
    return (SpawnType86Result){(ObjectHeader *)object, allianceOrPanelX};
}

/* battle_spawnType86WithAlliance(r0 = panel X, r1 = panel Y, r2 = element, r3, r4,
 * r5 = parent object, r6 = damage) -> r0 = object, r1, r2 = panel Y, r3 = element */
Next battle_spawnType86WithAlliance(void) {
    u32 panelY = R1, element = R2, parent = R5;
    SpawnType86Result result = spawn_type86_with_alliance(R0, panelY, element, R3, R4, G(BattleObject, parent), R6);
    R0 = (u32)(uintptr_t)result.object;
    R1 = result.r1;
    R2 = panelY, R3 = element;
    R5 = parent;
    SET_FLAGS_ADD((u32)(uintptr_t)result.object, 0); /* `mov r0, r5` clears C and V */
    RETURN_TO_CALLER();
}

/* ── battle_spawnType0x56WithFlag10_80CF5B2 ── */
SpawnType86Result spawn_type86_with_alliance(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                             BattleObject *parent, u32 damage);

/* Header flag set on every object spawned through this function. */

/* Spawn a type 0x56 battle object for the parent's alliance and, if a slot was free, set header flag
 * 0x10 on it. */
void spawn_flagged_type86(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                          BattleObject *parentAddress, u32 damage) {
    /* The other callers of this function pass the parent object as a u32. */
    SpawnType86Result spawned =
        spawn_type86_with_alliance(panelX, panelY, element, spawnArg3, spawnArg4, parentAddress, damage);
    ObjectHeader *object = spawned.object;

    if (object != NULL) {
        object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
}

Next battle_spawnType0x56WithFlag10_80CF5B2(void) {
    u32 parent = R5;
    spawn_flagged_type86(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent;
    RETURN_TO_CALLER();
}
