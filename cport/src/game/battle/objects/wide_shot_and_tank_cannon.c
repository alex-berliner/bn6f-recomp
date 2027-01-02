/*
 * battle/objects/wide_shot_and_tank_cannon.c
 * The WideSht wave, the TankCan blast and the StarFish bubble.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x3b_80CB49C ── */
u32 init_moving_attack(BattleObject *self, u32 caller_r7, u32 r8);
void tick_active_object(BattleObject *self, u32 *stepLookupValue);
void destroy_object_and_related_if_param_low(BattleObject *obj);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Per-frame update of battle object type 3, index 0x3b: run the handler for the
 * object's current state (init, active, destroy), then advance its sprite. */
static void update_type3_object_0x3b(BattleObject *object, u32 navi_stats, u32 collision_data, u32 palette_record,
                                     u32 frame_data, u32 carry_overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_moving_attack(object, navi_stats, collision_data);
        break;
    case CUR_STATE_UPDATE:
        /* the active tick may replace the palette record handed to the sprite update */
        tick_active_object(object, &palette_record);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_and_related_if_param_low(object);
        break;
    default: /* no other state has a handler */
        break;
    }

    update_object_sprite_frame(object, palette_record, frame_data, carry_overflow);
}

/* t3_0x3b_80CB49C(r5 = battle object) */
Next t3_0x3b_80CB49C(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    u32 carry_overflow = ((u32)CARRY_FLAG() << 31) | ((u32)(CARRY_FLAG() != OVERFLOW_FLAG()) << 30);
    update_type3_object_0x3b(G(BattleObject, object), R7, R8, R2, R3, carry_overflow);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_destroyClearRelatedIfParamLow ── */
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Param1 values below this also clear the related object on destruction. */
#define CLEAR_RELATED_PARAM_LIMIT 3

/* Destroy a battle object. If its Param1 is low (below 3), first zero the object
 * header of its first related object, which removes that object too. */
void destroy_object_and_related_if_param_low(BattleObject *obj) {
    if (obj->Param1 < CLEAR_RELATED_PARAM_LIMIT) {
        BattleObject *related = obj->RelatedObject1Ptr;
        /* the whole 4-byte object header is cleared in one store */
        *(u32 *)&related->ObjectHeader = 0;
    }

    release_battle_object_object_genericDestroy(obj);
}

/* object_destroyClearRelatedIfParamLow(r5 = battle object) */
Next object_destroyClearRelatedIfParamLow(void) {
    u32 object = R5;
    destroy_object_and_related_if_param_low(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initMovingAttack_80CB4D4 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
FrontDirection front_direction_of(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
PackedParamResult set_collision_packed_param(BattleObject *object, u32 low, u32 high);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void tick_active_object(BattleObject *self, u32 *stepLookupValue);

/* Per-variant (Param1) horizontal speed table: one 32-bit speed per variant. */
#define SPEED_TABLE byte_80CB58C

enum {
    ATTACK_SPRITE_LOAD_FLAGS_battleObject_initMovingAttack_80CB4D4 = 0x80,
    ATTACK_SPRITE_CATEGORY_battleObject_initMovingAttack_80CB4D4 = 0x10,
    ATTACK_SPRITE_INDEX_battleObject_initMovingAttack_80CB4D4 = 0x37,
    SELF_COLLISION_TYPE_battleObject_initMovingAttack_80CB4D4 = 4,
    SELF_COLLISION_TYPE_SPRITE_ALT = 0x25,
    TARGET_COLLISION_TYPE_battleObject_initMovingAttack_80CB4D4 = 5,
    DEFAULT_HIT_MODIFIER_battleObject_initMovingAttack_80CB4D4 = 3,
    ATTACK_HIT_EFFECT_battleObject_initMovingAttack_80CB4D4 = 0xFF,
    ALT_BUG_PARAM_LOW = 0x14,
    ALT_BUG_PARAM_HIGH = 2,
    ALT_SPRITE_PALETTE = 1,
    ATTACK_TIMER_START = 0xA,
    ATTACK_SOUND_battleObject_initMovingAttack_80CB4D4 = 0xA7
};

/* Init state of a horizontally moving attack object: set up its sprite, velocity
 * and hitbox, then run its first update tick and play its sound.
 * Frees the object if no collision data could be allocated.
 * Returns navi_stats unchanged. */
u32 init_moving_attack(BattleObject *self, u32 navi_stats, u32 collision_data) {
    ObjectHeader *header = (ObjectHeader *)self;

    load_object_sprite_sprite_load(ATTACK_SPRITE_LOAD_FLAGS_battleObject_initMovingAttack_80CB4D4,
                                   ATTACK_SPRITE_CATEGORY_battleObject_initMovingAttack_80CB4D4,
                                   ATTACK_SPRITE_INDEX_battleObject_initMovingAttack_80CB4D4, header);
    set_sprite_no_shadow(header);
    self->Flags |= OBJECT_FLAG_VISIBLE;

    self->CurAnim = 0;
    self->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    u32 flip = read_object_flip(self).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)self);

    /* Move forwards at the variant's speed, starting one panel behind. */
    u32 direction = front_direction_of(self).facing_multiplier;
    u32 speed = SPEED_TABLE[self->Param1];
    self->XVelocity = direction * speed;
    u32 step = front_direction_of(self).facing_multiplier;
    self->PanelX -= step;
    set_coordinates_from_panels(self);

    CollisionData *collision = create_collision_data(self).data;
    if (collision == NULL) {
        release_battle_object_memory(self);
        return navi_stats;
    }

    /* Variants 6 and up take the hit modifier from Param2. */
    u32 self_type = SELF_COLLISION_TYPE_battleObject_initMovingAttack_80CB4D4;
    u32 hit_modifier = DEFAULT_HIT_MODIFIER_battleObject_initMovingAttack_80CB4D4;
    u32 variant = self->Param1;
    if (variant >= BATTLE_OBJECT_PARAM1_CHIP_POPUP) {
        hit_modifier = self->Param2;
        if (variant == BATTLE_OBJECT_PARAM1_TYPE_SPRITE_ALT) {
            self_type = SELF_COLLISION_TYPE_SPRITE_ALT;
        }
    }
    u32 step_value = TARGET_COLLISION_TYPE_battleObject_initMovingAttack_80CB4D4;
    setup_collision_data_reporting_frozen_flags(collision, self, self, self_type,
                                                TARGET_COLLISION_TYPE_battleObject_initMovingAttack_80CB4D4,
                                                hit_modifier, &step_value);
    collision->Region = 0;
    set_collision_hit_effect(self, ATTACK_HIT_EFFECT_battleObject_initMovingAttack_80CB4D4);
    present_collision_data(self);

    /* The first three variants mark the related object active and visible,
     * clearing the rest of its header word. */
    if (self->Param1 < BATTLE_OBJECT_PARAM1_TRAP) {
        BattleObject *related = self->RelatedObject1Ptr;
        *(u32 *)&related->ObjectHeader = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    }

    if (self->Param1 == BATTLE_OBJECT_PARAM1_TYPE_SPRITE_ALT) {
        set_collision_packed_param(self, ALT_BUG_PARAM_LOW, ALT_BUG_PARAM_HIGH);
        set_sprite_palette(ALT_SPRITE_PALETTE, header);
    }

    self->ExtraWord64 = ATTACK_TIMER_START;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    tick_active_object(self, &step_value);
    play_sound_effect(ATTACK_SOUND_battleObject_initMovingAttack_80CB4D4, step_value);
    return navi_stats;
}

/* battleObject_initMovingAttack_80CB4D4(r5 = battle object); r7 and lr are preserved */
Next battleObject_initMovingAttack_80CB4D4(void) {
    u32 return_address = LR, saved_r4 = R4, saved_r6 = R6;
    R7 = init_moving_attack(G(BattleObject, R5), R7, R8);
    R4 = saved_r4, R6 = saved_r6, LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_objStateActiveTick ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void spawn_flipped_illusion_on_timer(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 present_collision_data(BattleObject *battle_object);
WalkStepResult walk_step_advance(BattleObject *obj, u32 *lookupValue);

enum {
    ACTION_OFFSET_WALK_STEP = 0,  /* byte offset of the only handler in the action table */
    HIT_SURVIVING_PARAM1_MIN = 6, /* lowest Param1 whose object is not destroyed by a collision */
    RESTORED_COLLISION_REGION = 4 /* collision region given back after leaving the hit panel */
};

/* Remove the object's collision and move it to the destroy state. */
static void destroy_object_battle_objStateActiveTick(BattleObject *self) {
    clear_collision_region_object_clearCollisionRegion(self);
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* One frame of a battle object in its active state.
 * stepLookupValue is handed on to the walk step handler, which may update it. */
void tick_active_object(BattleObject *self, u32 *stepLookupValue) {
    remove_collision_data_object_removeCollisionData(self);
    spawn_collision_effect(self);

    if (check_battle_over().result != 0) {
        destroy_object_battle_objStateActiveTick(self);
        return;
    }

    CollisionData *collision = self->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        /* Something hit the object: with a low Param1 that destroys it. */
        if (self->Param1 < HIT_SURVIVING_PARAM1_MIN) {
            destroy_object_battle_objStateActiveTick(self);
            return;
        }

        /* Otherwise drop its collision region and remember the panel it was hit on. */
        clear_collision_region_object_clearCollisionRegion(self);
        self->ExtraWord60 = self->PanelXY;
    }

    /* Run the handler of the object's current action. */
    switch (self->CurAction) {
    case ACTION_OFFSET_WALK_STEP:
        walk_step_advance(self, stepLookupValue);
        break;
    default: /* past the end of the action table: out of domain */
        break;
    }
    spawn_flipped_illusion_on_timer(self);

    /* Restore the collision region once the object has left the remembered panel. */
    if (self->PhaseInitialized != 0) {
        CollisionData *data = self->CollisionDataPtr;
        if (data->Region == 0 && self->PanelXY != self->ExtraWord60) {
            set_collision_region_object_setCollisionRegion(self, RESTORED_COLLISION_REGION);
        }
    }

    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(self);
    if (panel.resultX == 0) {
        destroy_object_battle_objStateActiveTick(self);
        return;
    }

    present_collision_data(self);
}

Next battle_objStateActiveTick(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    u32 return_address = LR;
    tick_active_object(G(BattleObject, R5), &R2);
    LR = return_address;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_walkStepPhaseUpdate ── */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_walkStepPhaseUpdate(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_walkStepPhaseUpdate(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_walkStepPhaseUpdate(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    WALK_PHASE_PAUSE = 1,       /* wait on the new panel before sliding */
    WALK_PHASE_SLIDE = 2,       /* move by the X velocity every frame */
    WALK_FRAME_END_FLAG = 0x80, /* frame attribute: last frame of the animation */
    WALK_PAUSE_FRAMES = 0xF,
    WALK_COLLISION_REGION = 4 /* collision region set once the object has stepped */
};

/* Refresh the object's collision panels; this is the last step of every active frame. */
static WalkStepResult walk_step_finish(BattleObject *obj, u32 *lookupValue) {
    CollisionPanelsResult panels = update_collision_panels_object_updateCollisionPanels(obj);
    WalkStepResult result = {panels.direction, 0, 0};
    *lookupValue = panels.old_x;
    return result;
}

/* Phase 0: once the current frame is flagged as the end, step one panel forward.
 * lookupValue receives the animation index of the frame as soon as it is read. */
static WalkStepResult walk_step_leave_panel(BattleObject *obj, u32 *lookupValue) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);
    *lookupValue = frame.anim_index;
    if (!(frame.attr_flags & WALK_FRAME_END_FLAG)) {
        WalkStepResult waiting = {frame.attr_flags, WALK_FRAME_END_FLAG, 0};
        return waiting;
    }

    obj->CurAnim = 1;
    u32 direction = call_object_getFrontDirection_battle_walkStepPhaseUpdate(obj);
    obj->PanelX = obj->PanelX + direction;
    call_object_setCoordinatesFromPanels_battle_walkStepPhaseUpdate(obj);
    call_object_setCollisionRegion_battle_walkStepPhaseUpdate(WALK_COLLISION_REGION, obj);

    /* Param1 of 3 or more skips the pause and slides right away. */
    u32 nextPhase = WALK_PHASE_SLIDE;
    if (obj->Param1 < BATTLE_OBJECT_PARAM1_TRAP) {
        obj->Timer = WALK_PAUSE_FRAMES;
        nextPhase = WALK_PHASE_PAUSE;
    }
    obj->PhaseInitialized = nextPhase;

    return walk_step_finish(obj, lookupValue);
}

/* Advance one frame of a walk step. lookupValue is replaced by what the frame or panel
 * lookup produced, and is left alone by this function on a frame that only pauses. */
WalkStepResult walk_step_advance(BattleObject *obj, u32 *lookupValue) {
    u32 phase = obj->PhaseInitialized;

    if (phase != WALK_PHASE_SLIDE && phase != WALK_PHASE_PAUSE) {
        return walk_step_leave_panel(obj, lookupValue);
    }

    bool slide = true;
    if (phase == WALK_PHASE_PAUSE) {
        u32 timer = obj->Timer - 1;
        obj->Timer = timer;
        /* When the pause runs out, start sliding on this same frame. */
        slide = timer == 0;
        if (slide) {
            obj->PhaseInitialized = WALK_PHASE_SLIDE;
        }
    }

    if (slide) {
        u32 x = obj->XVelocity + obj->XCoord;
        obj->XCoord = x;
        *lookupValue = set_panels_from_object(obj);
    }

    return walk_step_finish(obj, lookupValue);
}

Next battle_walkStepPhaseUpdate(void) {
    u32 held_r4 = R4, held_r6 = R6, return_address = LR;
    walk_step_advance(G(BattleObject, R5), &R2);
    R4 = held_r4;
    R6 = held_r6;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnPanelAttackObject_80CB686 ── */
enum {
    PANEL_ATTACK_OBJECT_INDEX_aiAttack_spawnPanelAttackObject_80CB686 =
        0x3B,                      /* type-3 object index of the panel attack */
    TRACKED_ATTACK_HIT_ELEMENT = 2 /* stored in the attack vars when the object is linked to them */
};

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn the panel attack object at (panelX, panelY) with the given element and
 * damage, on the spawner's side and facing. spawnZ and spawnParams are passed on
 * to the object spawner.
 * Returns the copied alliance/facing halfword, or the element unchanged if no
 * object could be spawned. */
u32 spawn_attack_object_3B(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *spawner,
                           u32 damage, AIAttackVars *attackVars) {
    BattleObject *attack = spawn_type3(PANEL_ATTACK_OBJECT_INDEX_aiAttack_spawnPanelAttackObject_80CB686, panelY,
                                       element, spawnZ, spawnParams)
                               .object;
    u16 allianceAndFlip;

    if (attack == NULL) {
        return element;
    }

    attack->PanelX = panelX;
    attack->PanelY = panelY;
    attack->Element = element;
    attack->DamageAndStaminaDamageCounterDisabler = damage;

    /* Variants 0-2 are tracked by the attack that spawned them */
    if (attack->Param1 < BATTLE_OBJECT_PARAM1_TRAP) {
        /* the link holds the attack vars, not another battle object */
        attack->RelatedObject1Ptr = (BattleObject *)attackVars;
        /* word-wide store starting at AttackStep */
        *(u32 *)&attackVars->AttackStep = TRACKED_ATTACK_HIT_ELEMENT;
    }

    allianceAndFlip = spawner->AllianceAndDirectionFlip;
    attack->AllianceAndDirectionFlip = allianceAndFlip;
    return allianceAndFlip;
}

Next aiAttack_spawnPanelAttackObject_80CB686(void) {
    u32 panelX = R0, panelY = R1, spawner = R5;
    R3 = spawn_attack_object_3B(panelX, panelY, R2, R3, R4, G(BattleObject, spawner), R6, G(AIAttackVars, R7));
    R1 = panelX;
    R5 = spawner;
    RETURN_TO_CALLER();
}

/* ── ai_spawnFlippedIllusionOnTimer ── */
illusion_spawn_result spawn_flipped_illusion_spawn_flippedIllusion(BattleObject *object);

enum {
    ILLUSION_SPAWNER_PARAM = 9, /* Param1 value of objects that spawn flipped illusions */
    ILLUSION_SPAWN_INTERVAL = 5 /* frames between illusions */
};

/* For the illusion-spawning variant of an object, count down its timer and
 * spawn a flipped illusion each time it runs out. */
void spawn_flipped_illusion_on_timer(BattleObject *object) {
    u32 timer;

    if (object->Param1 != ILLUSION_SPAWNER_PARAM) {
        return;
    }

    timer = object->ExtraWord64--;
    if ((s32)timer > 1) { /* still counting down (signed test) */
        return;
    }

    object->ExtraWord64 = ILLUSION_SPAWN_INTERVAL;
    spawn_flipped_illusion_spawn_flippedIllusion(object);
}

/* ai_spawnFlippedIllusionOnTimer(r5 = battle object) */
Next ai_spawnFlippedIllusionOnTimer(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_flipped_illusion_on_timer(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── spawn_flippedIllusion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_spawn_flippedIllusion(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);

enum {
    ILLUSION_SPAWN_PARAMS = 0x10010,      /* base spawn parameter word */
    SPAWN_PARAMS_FLIP_SHIFT = 24,         /* the facing goes in the top byte */
    FLIPPED_ILLUSION_EXTRA_VAR0 = 0xC3FF, /* first extra var stored in the illusion */
    FLIPPED_ILLUSION_EXTRA_VAR1 = 0x14    /* second extra var stored in the illusion */
};

/* spawn_flippedIllusion: 080CB6CA-080CB6F8 THUMB.
 * Spawns an Illusion copy of the object at the object's coordinates, folding
 * its facing into the spawn parameter word. */
illusion_spawn_result spawn_flipped_illusion_spawn_flippedIllusion(BattleObject *object) {
    u32 flip = call_object_getFlip_spawn_flippedIllusion(object);
    u32 spawn_params = ILLUSION_SPAWN_PARAMS + (flip << SPAWN_PARAMS_FLIP_SHIFT);

    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    return spawn_illusion_object(x, y, z, spawn_params, object, FLIPPED_ILLUSION_EXTRA_VAR0,
                                 FLIPPED_ILLUSION_EXTRA_VAR1);
}

Next spawn_flippedIllusion(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    illusion_spawn_result res = spawn_flipped_illusion_spawn_flippedIllusion(G(BattleObject, R5));
    R2 = res.pause_flag_or_slot_mask;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0x3c_80CB6F8 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_spawn_on_panel(BattleObject *obj, u32 handler_value, u32 caller_state);
u32 update_destroy_on_collision(BattleObject *object, u32 r4, u32 r7, u32 r8, u32 entry_r4, u32 entry_r6);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of a battle object: run the handler of its current state
 * (spawn on panel, update / destroy on collision, or destroy), then advance its
 * sprite. The other values are what the collision update handler was given
 * by this function's caller. */
static void update_object_t3_0x3c_80CB6F8(BattleObject *obj, u32 step_value, u32 hit_value, u32 collision_addr,
                                          u32 spare_value) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_spawn_on_panel(obj, step_value, spare_value);
        break;
    case CUR_STATE_UPDATE:
        update_destroy_on_collision(obj, step_value, hit_value, collision_addr, step_value, spare_value);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        break; /* past the end of the state table: out of domain */
    }

    update_object_sprite_object_updateSprite(obj);
}

/* t3_0x3c_80CB6F8(r5 = battle object) */
Next t3_0x3c_80CB6F8(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    update_object_t3_0x3c_80CB6F8(G(BattleObject, R5), R4, R7, R8, R6);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_initSpawnOnPanel ── */
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
u32 update_destroy_on_collision(BattleObject *object, u32 r4, u32 r7, u32 r8, u32 entry_r4, u32 entry_r6);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_initSpawnOnPanel(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SPAWN_HIT_EFFECT_object_initSpawnOnPanel = 0xFF,   /* hit-effect type given to a newly spawned object */
    SPAWN_SOUND_EFFECT_object_initSpawnOnPanel = 0xAE, /* sound cue played once the object has spawned */
    SPAWN_TIMER2_START = 1
};

/* Give a newly spawned object its position and collision on its panel, then start its update state.
 * If no collision data can be allocated, the object is freed instead.
 * The last two arguments are the caller's values that the update handler takes. */
void init_spawn_on_panel(BattleObject *obj, u32 handler_value, u32 caller_state) {
    set_coordinates_from_panels(obj);

    CollisionAlloc collision = create_collision_data(obj);
    if (collision.data == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    /* Param1 selects a 3-byte collision setup entry */
    const Rec_byte_80CB6F0 *entry = &byte_80CB6F0[obj->Param1];
    u32 frozen_self_flags = entry->unk_01;
    setup_collision_data_reporting_frozen_flags(collision.data, obj, obj, entry->unk_00, entry->unk_01, entry->unk_02,
                                                &frozen_self_flags);

    set_collision_hit_effect(obj, SPAWN_HIT_EFFECT_object_initSpawnOnPanel);
    present_collision_data(obj);

    obj->Timer2 = SPAWN_TIMER2_START;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* from here on the update handler works with the new collision data */
    u32 sound_param = update_destroy_on_collision(obj, handler_value, (uintptr_t)collision.data,
                                                  (uintptr_t)collision.data, handler_value, caller_state);
    call_PlaySoundEffect_object_initSpawnOnPanel(SPAWN_SOUND_EFFECT_object_initSpawnOnPanel, sound_param);
}

/* object_initSpawnOnPanel(r5 = battle object, r4, r6) */
Next object_initSpawnOnPanel(void) {
    u32 saved_r4 = R4; /* callees may change r4 and r7, and this function preserves them */
    u32 saved_r7 = R7;
    init_spawn_on_panel(G(BattleObject, R5), R4, R6);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateDestroyOnCollision ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 advance_across_field(BattleObject *obj, u32 carriedValue);
void tick_panel_effect_list(BattleObject *object, u32 *passed_value);

enum {
    SOUND_COLLISION_HIT = 0xC3,
    HIT_EFFECT_ID = 0x22,

    /* CurAction values: byte offsets into the handler table */
    ACTION_ADVANCE_COLUMNS = 0x0,
    ACTION_PANEL_EFFECT_LIST = 0x4,
};

typedef struct {
    BattleObject *object;
    u32 collisionRegion;
} DestroyOnCollisionResult;

/* Remove the object's collision data and mark the object for destruction. */
static void destroy_object_battle_objectUpdateDestroyOnCollision(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Update a battle object that is destroyed as soon as it collides with something
 * (or when the battle ends). */
static DestroyOnCollisionResult run_destroy_on_collision(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    CollisionData *collision = object->CollisionDataPtr;
    u32 region = collision->Region;
    DestroyOnCollisionResult result = {object, region};

    if (region != 0) {
        if (collision->FlagsFromCollision != 0) {
            /* Hit something: play the sound and spawn an effect at the object's position. */
            play_sound_effect(SOUND_COLLISION_HIT, region);

            u32 x = object->XCoord;
            u32 y = object->YCoord;
            u32 z = object->ZCoord;
            spawn_effect_object_0(x, y, z, HIT_EFFECT_ID);

            destroy_object_battle_objectUpdateDestroyOnCollision(object);
            return result;
        }

        if (check_battle_over().result != 0) {
            destroy_object_battle_objectUpdateDestroyOnCollision(object);
            return result;
        }
    }

    /* Still active: run the current action, then present the collision data. */
    u32 action = object->CurAction;
    /* The handler's address is the value it starts with; what it leaves goes on to the collision step. */
    u32 collision_flags = off_80CB7B4[action / sizeof(*off_80CB7B4)];

    switch (action) {
    case ACTION_ADVANCE_COLUMNS:
        collision_flags = advance_across_field(object, collision_flags);
        break;
    case ACTION_PANEL_EFFECT_LIST:
        tick_panel_effect_list(object, &collision_flags);
        break;
    default:
        break; /* the table has only these two actions */
    }

    present_collision_data(object);
    return result;
}

u32 update_destroy_on_collision(BattleObject *object, u32 effect_kind, u32 collision_record, u32 collision_data,
                                u32 effect_variant, u32 game_state) {
    return run_destroy_on_collision(object).collisionRegion;
}

/* battle_objectUpdateDestroyOnCollision(r5 = battle object) */
Next battle_objectUpdateDestroyOnCollision(void) {
    u32 saved_r4 = R4;
    DestroyOnCollisionResult result = run_destroy_on_collision(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)result.object;
    RETURN_TO_CALLER();
}

/* ── sub_80CB7BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80CB7BC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80CB7BC(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_80CB7BC(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 valid;
    u32 row;
} call_object_isValidPanel_result_sub_80CB7BC;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_sub_80CB7BC call_object_isValidPanel_sub_80CB7BC(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_sub_80CB7BC){result.valid, result.row};
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_80CB7BC(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_sub_80CB7BC(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80CB7BC(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80CB7BC;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80CB7BC call_object_getCoordinatesForPanels_sub_80CB7BC(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80CB7BC){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: spawn_t1_0x0_EffectObject calls its typed function spawn_effect_object_0 directly (C values, no guest registers) */
static inline void call_spawn_t1_0x0_EffectObject_sub_80CB7BC(u32 x, u32 y, u32 z, u32 params) {
    spawn_effect_object_0(x, y, z, params);
}

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
/* generated wrapper: object_crackPanel calls its typed function crack_panel_object_crackPanel directly (C values, no guest registers) */
static inline void call_object_crackPanel_sub_80CB7BC(u32 x, u32 y) {
    crack_panel_object_crackPanel(x, y);
}

ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);

enum {
    SHIFT_LIMIT = 32, /* a right shift this far or further leaves nothing */
    SHAKE_MAGNITUDE = 3,
    SHAKE_FRAMES_sub_80CB7BC = 0x28,
    LEAVE_FIELD_SOUND = 0xC3,
    LAST_PANEL_EFFECT = 0x60,  /* effect parameters before adding the facing side */
    REGION_FLAGS = 0x0A05FF04, /* collision region parameters for the last panel */
    REGION_HIT_PARAM = 3,
    PACKED_ROW_STEP = 0x10, /* one row in a panel packed as column | row << 4 */
    PANEL_LIST_LENGTH = 3,
    PANEL_LIST_SWAPS = 3
};

/* Logical right shift where large shift amounts give 0. */
static u32 shift_right(u32 value, u32 amount) {
    return amount < SHIFT_LIMIT ? value >> amount : 0;
}

/* The object has moved off the field: spawn an effect and a hit region on the last
 * panel it crossed (optionally cracking that column), then set up the next action
 * with a shuffled list of three panels.
 * Returns the modulus reported by the shuffle. */
static u32 leave_field(BattleObject *obj) {
    u32 front = call_object_getFrontDirection_sub_80CB7BC(obj);
    u32 lastX = obj->PanelX - front;
    u32 lastY = obj->PanelY;
    u32 side = obj->Alliance ^ obj->DirectionFlip;
    u32 effectParams = (side << 8) + LAST_PANEL_EFFECT;

    call_object_getCoordinatesForPanels_result_sub_80CB7BC coords =
        call_object_getCoordinatesForPanels_sub_80CB7BC(lastX, lastY);
    call_spawn_t1_0x0_EffectObject_sub_80CB7BC(coords.x, coords.y, 0, effectParams);

    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;
    damage = shift_right(damage, obj->Param3);
    spawn_collision_region_impl(lastX, lastY, 0, 0, REGION_FLAGS, obj, damage, REGION_HIT_PARAM);

    /* Param2 set: crack the panel and the ones above and below it. */
    if (obj->Param2 != 0) {
        call_object_crackPanel_sub_80CB7BC(lastX, lastY);
        call_object_crackPanel_sub_80CB7BC(lastX, lastY - 1);
        call_object_crackPanel_sub_80CB7BC(lastX, lastY + 1);
    }

    /* Pack the panel as x | y << 4, along with the rows on either side of it. */
    u32 panel = lastX | (lastY << 4);
    obj->Param2 = panel;
    obj->Param3 = panel - PACKED_ROW_STEP;
    obj->Param4 = panel + PACKED_ROW_STEP;

    /* Randomize the order of the three packed panels (Param2..Param4). */
    u32 shuffleModulus =
        shuffle_byte_list_ShuffleByteList_PrimaryRNG(&obj->Param2, PANEL_LIST_LENGTH, PANEL_LIST_SWAPS).modulus;

    obj->Timer2 = BATTLE_OBJ_TIMER2_SHOT_WAIT;
    obj->Timer = BATTLE_OBJECT_TIMER_FOURTEEN_FRAME_WAIT;
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
    return shuffleModulus;
}

/* Every Timer2 frames, advance the object one panel forward. Once it leaves the
 * field, switch to the follow-up action.
 * The incoming value is returned unchanged unless the object actually steps. */
u32 advance_across_field(BattleObject *obj, u32 carriedValue) {
    if (obj->CurPhaseAndPhaseInitialized == 0) {
        obj->CurPhase = 1;
        obj->Timer = obj->Timer2;
        return carriedValue;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return carriedValue;
    }

    /* Step one panel forward. */
    obj->CurPhase = 0;
    u32 front = call_object_getFrontDirection_sub_80CB7BC(obj);
    obj->PanelX = front + obj->PanelX;
    call_object_setCoordinatesFromPanels_sub_80CB7BC(obj);
    call_object_updateCollisionPanels_sub_80CB7BC(obj);

    call_object_isValidPanel_result_sub_80CB7BC onField =
        call_object_isValidPanel_sub_80CB7BC(obj->PanelX, obj->PanelY);
    if (onField.valid != 0) {
        return onField.row;
    }

    call_object_clearCollisionRegion_sub_80CB7BC(obj);
    u32 soundParam = call_camera_initShakeEffect_80302a8_sub_80CB7BC(SHAKE_MAGNITUDE, SHAKE_FRAMES_sub_80CB7BC);
    call_PlaySoundEffect_sub_80CB7BC(LEAVE_FIELD_SOUND, soundParam);

    return leave_field(obj);
}

/* sub_80CB7BC(r5 = battle object) -> r1; r4 to r7 are preserved */
Next sub_80CB7BC(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    R1 = advance_across_field(G(BattleObject, R5), R1);
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_updatePanelEffectList ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_EFFECT_WAIT_FRAMES = 4,                       /* calls skipped between two list entries */
    PANEL_COLUMN_MASK_battle_updatePanelEffectList = 7, /* list entry: column in the low bits */
    PANEL_ROW_SHIFT_battle_updatePanelEffectList = 4,   /* list entry: row in the high nibble */
    LAST_PANEL_ROW_battle_updatePanelEffectList = 3,
    PANEL_EFFECT_HEIGHT = 6 << 16 /* 16.16 height of the spawned effect */
};

/* Ticks one panel-effect object. While its wait timer runs, it only counts down.
 * When the timer expires, it reloads the wait and reads the next panel entry from
 * its list. A row of 1..3 selects a panel and spawns an effect there. Then it
 * advances the list index, and when the list is exhausted it requests destruction.
 * passed_value is left alone while the object is waiting. Otherwise it is set to the
 * entry's row, or to the effect's screen x just before spawning, after which the
 * spawn routine may replace it. */
void tick_panel_effect_list(BattleObject *object, u32 *passed_value) {
    u16 timer = object->Timer;

    if (timer != 0) {
        object->Timer = timer - 1;
        return;
    }

    object->Timer = PANEL_EFFECT_WAIT_FRAMES;

    /* The panel list is stored in the object's parameter bytes, indexed by Timer2. */
    const u8 *panel_list = (const u8 *)&object->Params;
    u8 entry = panel_list[object->Timer2];
    u32 panel_row = entry >> PANEL_ROW_SHIFT_battle_updatePanelEffectList; /* 0 = no effect */
    u32 panel_column = entry & PANEL_COLUMN_MASK_battle_updatePanelEffectList;
    *passed_value = panel_row;

    if (panel_row != 0 && panel_row <= LAST_PANEL_ROW_battle_updatePanelEffectList) {
        PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(panel_column, panel_row);
        *passed_value = spawn_effect_object_0_report(pos.x, pos.y, PANEL_EFFECT_HEIGHT, 0).list_head_or_slot_map;
    }

    /* Advance the list index. When it runs past zero, request destruction. */
    s32 remaining = object->Timer2 - 1;
    object->Timer2 = remaining;
    if (remaining < 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_updatePanelEffectList: the passed-along value is updated in place. The
 * effect spawn may overwrite the object register and two others, so they are
 * held here and put back on return. */
Next battle_updatePanelEffectList(void) {
    u32 saved_r4 = R4;
    u32 saved_object = R5;
    u32 saved_r6 = R6;
    tick_panel_effect_list(G(BattleObject, R5), &R1);
    R4 = saved_r4;
    R5 = saved_object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject3COnPanel ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Type 3 object index spawned by this function. */
#define SPAWNED_TYPE3_INDEX 0x3C

/* Spawn type 3 object 0x3C on panel (panelX, panelY) with the given element and
 * damage, on the same side and facing the same way as the parent object.
 * Nothing is written if the spawn fails. */
SpawnOnPanelResult spawn_object3C_on_panel(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                           BattleObject *parent, u32 damage) {
    /* Callers get the element back, or the parent's side and facing once the object is set up. */
    u32 elementOrSide = element;

    /* The spawner receives the panel Y, element and its other arguments exactly as they came in. */
    SpawnedBattleObject spawned = spawn_type3(SPAWNED_TYPE3_INDEX, panelY, element, spawnZ, spawnParams);
    if (spawned.object != NULL) {
        BattleObject *object = spawned.object;
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->DamageAndStaminaDamageCounterDisabler = damage;

        elementOrSide = parent->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = elementOrSide;
    }
    return (SpawnOnPanelResult){panelX, elementOrSide, (uintptr_t)parent};
}

/* battle_spawnObject3COnPanel(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawner arguments,
 *                             r5 = parent object, r6 = damage) -> r1, r3, r5 */
Next battle_spawnObject3COnPanel(void) {
    SpawnOnPanelResult result = spawn_object3C_on_panel(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = result.panel_x;
    R3 = result.element_or_side;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── t3_0x3d_80CB900 ── */
/* t3_0x3d_80CB900 — battle-object state handler, template 3 state 0x3D
 * (the Beast SP-out effect).
 *
 * The object's CurState selects one of three handlers. Afterwards the
 * paused-sprite update runs on the same object.
 */

void beast_spout_init(BattleObject *obj);
void battleObject_handleCollisionFrame(BattleObject *battle_object);
void play_sound_then_destroy(u32 sound_param, BattleObject *obj);
/* Paused-sprite update of a battle object (typed in another file). */
void update_paused_object_sprite(BattleObject *obj_addr);

/* Run the state-specific handler, then the shared paused-sprite update.
 * The sound parameter is only used by the last state's handler. */
static void run_state_handler_and_update_sprite(u32 sound_param, BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        beast_spout_init(obj);
        break;
    case CUR_STATE_UPDATE:
        battleObject_handleCollisionFrame(obj);
        break;
    case CUR_STATE_DESTROY:
        play_sound_then_destroy(sound_param, obj);
        break;
    default:
        break; /* no handler past the table: out of domain */
    }
    update_paused_object_sprite(obj);
}

Next t3_0x3d_80CB900(void) {
    u32 object = R5, saved_r4 = R4;
    run_state_handler_and_update_sprite(R2, G(BattleObject, R5));
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_effectPlaySoundThenDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_effectPlaySoundThenDestroy(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battle_effectPlaySoundThenDestroy(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

void release_param2_slot(BattleObject *arg0, BattleObject *object);
/* generated wrapper: battle_releaseParam2SlotForObject_80E5BA2 calls its typed function release_param2_slot directly (C values, no guest registers) */
static inline void call_sub_80E5BA2(u32 arg0, BattleObject *object) {
    release_param2_slot(G(BattleObject, arg0), object);
}

u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_battle_effectPlaySoundThenDestroy(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* battle_effectPlaySoundThenDestroy (080CB924): a battle effect object plays its
 * sound once, then waits for an animation frame flag, then destroys itself.
 * Any CurAction other than the waiting and destroy-now ones starts the effect. */
enum { ACTION_WAIT_FOR_FRAME = 1, SOUND_ID_BATTLE_EFFECT = 0x124, FRAME_FLAG_READY = 0x80 };

/* Count the effect off the counter it points to, clear the flag word it points to,
 * release its Param2 list slot, then remove the object. */
static void destroy_after_effect(BattleObject *obj) {
    --*obj->ExtraWords68;
    *obj->ExtraWords6c = 0;

    call_sub_80E5BA2(obj->ExtraWord70, obj);
    call_object_genericDestroy_battle_effectPlaySoundThenDestroy(obj);
}

void play_sound_then_destroy(u32 sound_param, BattleObject *obj) {
    u8 action = obj->CurAction;

    if (action == ACTION_WAIT_FOR_FRAME) {
        /* Wait until the current frame reports the ready flag, then destroy. */
        if ((call_sprite_getFrameParameters_battle_effectPlaySoundThenDestroy((ObjectHeader *)obj) &
             FRAME_FLAG_READY) == 0) {
            return;
        }
        destroy_after_effect(obj);
    } else if (action == CUR_ACTION_ENTER) {
        destroy_after_effect(obj);
    } else {
        /* First tick: enter the wait state and play the sound. */
        obj->CurAction = ACTION_WAIT_FOR_FRAME;
        obj->CurAnim = 1; /* animation: the effect's own */
        call_PlaySoundEffect_battle_effectPlaySoundThenDestroy(SOUND_ID_BATTLE_EFFECT, sound_param);
    }
}

/* sub at 080CB924: r2 = sound parameter, r5 = battle object */
Next battle_effectPlaySoundThenDestroy(void) {
    play_sound_then_destroy(R2, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpOut_init_80CB964 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_beastSpOut_init_80CB964(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
FrontDirection front_direction_of(BattleObject *obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void store_first_free_slot_of_3(BattleObject *entry, BattleObject *object);

enum {
    BEAST_SPOUT_INIT_SPRITE_ARG = 0x1021025, /* packed sprite/animation selection */
    BEAST_SPOUT_INIT_COLLISION = 0xC0D0000,  /* packed collision setup */
    BEAST_SPOUT_PUFF_Z_OFFSET = 0x100000,    /* height of the failure puff above the object */
    BEAST_SPOUT_PUFF_EFFECT = 0x14,          /* effect parameters of the failure puff */
    BEAST_SPOUT_HIT_EFFECT = 2,
    BEAST_SPOUT_STATUS_EFFECT = 0x60,
    BEAST_SPOUT_TIMER_DIVIDEND = 0x280000, /* divided by the speed to get the flight time */
    BEAST_SPOUT_SOUND = 0x123,
    BEAST_SPOUT_SOUND_PARAM = 0
};

/* Initialise a beast "special out" object. If sprite/collision setup fails,
 * spawn a small effect at the object's position and free the object.
 * Otherwise set up HP, palette, collision, velocity and timer, register the
 * object in its owner's slots and switch to the update state. */
void beast_spout_init(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_battleObject_beastSpOut_init_80CB964(obj);

    if (battle_object_init_body(BEAST_SPOUT_INIT_SPRITE_ARG, BEAST_SPOUT_INIT_COLLISION, obj) == 0) {
        /* Setup failed: show a puff effect at the object's coordinates, then free it */
        u32 x = obj->XCoord;
        u32 y = obj->YCoord;
        u32 z = obj->ZCoord + BEAST_SPOUT_PUFF_Z_OFFSET;
        spawn_effect_object_0(x, y, z, BEAST_SPOUT_PUFF_EFFECT);
        release_battle_object_memory(obj);
        return;
    }

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    set_collision_hit_effect(obj, BEAST_SPOUT_HIT_EFFECT);

    u32 hp = obj->Param1;
    obj->HP = hp;
    obj->MaxHP = hp;

    set_sprite_palette(0, (ObjectHeader *)obj);
    set_collision_status_effect(BEAST_SPOUT_STATUS_EFFECT, obj);
    present_collision_data(obj);

    /* launch toward the opposing side */
    u32 facing = front_direction_of(obj).facing_multiplier;
    u32 speed = obj->ExtraWord60;
    obj->XVelocity = facing * speed;

    obj->Timer2 = bios_divide(BEAST_SPOUT_TIMER_DIVIDEND, speed).quotient;

    play_sound_effect(BEAST_SPOUT_SOUND, BEAST_SPOUT_SOUND_PARAM);

    store_first_free_slot_of_3(obj->ExtraObject70, obj);

    u32 *spawnCounter = obj->ExtraWords68;
    (*spawnCounter)++;

    u32 *ownerSlot = obj->ExtraWords6c;
    *ownerSlot = (uintptr_t)obj;

    obj->CurState = CUR_STATE_UPDATE;
}

/* battleObject_beastSpOut_init_80CB964(r5 = object); r4 to r7 are preserved */
Next battleObject_beastSpOut_init_80CB964(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 saved_r6 = R6;
    beast_spout_init(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_handleCollisionFrame_80CB9E2 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
sub_80CBA34_result update_anim_on_frame_flag(BattleObject *battleObjectAddr, BattleObject *battleObject);
u32 snake_arm_phase(BattleObject *object);

/* Collision flags that destroy the object when set in its CollisionData. */
#define COLLISION_FLAGS_DESTROY_MASK 0x0F800000u

enum {
    /* Action handlers, by the object's action byte (a byte offset into the handler table). */
    ACTION_CHECK_FRAME_FLAG = 0,
    ACTION_SNAKE_ARM = 4,
};

/* Remove the object's collision region and mark it for destruction. */
static void battleObject_destroy(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    battle_object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Run the handler for the object's current action.
 * Returns the value the handler leaves for presenting the collision data. */
static u32 runActionHandler(u8 cur_action, BattleObject *battle_object) {
    u32 present_flags = 0;

    switch (cur_action) {
    case ACTION_CHECK_FRAME_FLAG:
        present_flags = update_anim_on_frame_flag(battle_object, battle_object).resultValue;
        break;
    case ACTION_SNAKE_ARM:
        present_flags = snake_arm_phase(battle_object);
        break;
    default: /* past the end of the handler table: does not occur */
        break;
    }
    return present_flags;
}

/* Per-frame collision handling for one battle object. Removes the old collision data,
 * runs the damage check, and either destroys the object or runs its current action
 * handler and presents the collision data. */
void battleObject_handleCollisionFrame(BattleObject *battle_object) {
    remove_collision_data_object_removeCollisionData(battle_object);
    spawn_collision_effect(battle_object);

    /* A nonzero battle-over check destroys the object. */
    if (check_battle_over().result != 0) {
        battleObject_destroy(battle_object);
        return;
    }

    /* Apply damage (hit kind 0). A result of -1 means the object is destroyed. */
    DamageOutcome damage = basic_handle_battle_object_damage(0, 0, battle_object);
    if (damage.result + 1 == 0) {
        battleObject_destroy(battle_object);
        return;
    }

    /* Destroy the object if its collision data has a destroy-flag set. */
    if ((battle_object->CollisionDataPtr->FlagsFromCollision & COLLISION_FLAGS_DESTROY_MASK) != 0) {
        battleObject_destroy(battle_object);
        return;
    }

    /* Run the current action's handler unless time is stopped. */
    if (battle_time_stop_flag() == 0) {
        runActionHandler(battle_object->CurAction, battle_object);
    }
    present_collision_data(battle_object);
}

Next battleObject_handleCollisionFrame_80CB9E2(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    battleObject_handleCollisionFrame(G(BattleObject, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_checkFrameFlagEnterAction_80CBA34 ── */
/* Sprite frame flag: when set, the object is handed over to action 4. */
#define FRAME_FLAG_ENTER_ACTION 0x80

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_sub_80CBA34(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

u32 decide_enemy_y_target_direction(BattleObject *battleObj_addr);
typedef struct {
    u32 targetDirection;
    u32 battleObjectAddr;
} call_battleObject_decideEnemyYTargetDirection_80CBAFA_result_sub_80CBA34;
/* generated wrapper: battleObject_decideEnemyYTargetDirection_80CBAFA calls its typed function decide_enemy_y_target_direction directly (C values, no guest registers) */
static inline call_battleObject_decideEnemyYTargetDirection_80CBAFA_result_sub_80CBA34
call_battleObject_decideEnemyYTargetDirection_80CBAFA_sub_80CBA34(BattleObject *battleObj_addr) {
    u32 result = decide_enemy_y_target_direction(battleObj_addr);
    return (call_battleObject_decideEnemyYTargetDirection_80CBAFA_result_sub_80CBA34){result,
                                                                                      (u32)(uintptr_t)battleObj_addr};
}

/* Results of the converted function: the value returned to the caller and the object's address. */

/* If the sprite's current frame parameters have the enter-action flag set, turn the
 * battle object's animation over to the action state: clear the animation, set the
 * action to wait-for-animation, and clear the phase. The result value is the flag
 * bit when nothing was done. */
sub_80CBA34_result update_anim_on_frame_flag(BattleObject *battleObjectAddr, BattleObject *battleObject) {
    sub_80CBA34_result result;
    u32 frameFlags = call_sprite_getFrameParameters_sub_80CBA34((ObjectHeader *)battleObjectAddr);

    result.resultValue = FRAME_FLAG_ENTER_ACTION;
    result.battleObjectAddr = (uintptr_t)battleObjectAddr;
    if ((frameFlags & FRAME_FLAG_ENTER_ACTION) == 0) {
        return result;
    }

    call_battleObject_decideEnemyYTargetDirection_80CBAFA_result_sub_80CBA34 target =
        call_battleObject_decideEnemyYTargetDirection_80CBAFA_sub_80CBA34(battleObjectAddr);
    result.resultValue = target.targetDirection;
    result.battleObjectAddr = target.battleObjectAddr;

    battleObject->CurAnim = 0;
    battleObject->CurAction = CUR_ACTION_WAIT_ANIM;
    battleObject->CurPhaseAndPhaseInitialized = 0;
    return result;
}

/* battleObject_checkFrameFlagEnterAction_80CBA34(r5 = battle object) -> r1, r5 */
Next battleObject_checkFrameFlagEnterAction_80CBA34(void) {
    sub_80CBA34_result result = update_anim_on_frame_flag(G(BattleObject, R5), G(BattleObject, R5));
    R1 = result.resultValue;
    R5 = result.battleObjectAddr;
    RETURN_TO_CALLER();
}

/* ── battleObject_processSnakeArmPhase_80CBA52 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_processSnakeArmPhase_80CBA52(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 decide_enemy_y_target_direction(BattleObject *battleObj);

/* Snake-arm phase: move the arm along its panels. A move starts on phase 0
 * (either snap to the panel and copy the timer, or set a velocity). Every
 * frame the position advances by the velocity, the panels are re-synced,
 * and the timer counts down until the phase ends.
 * Returns the enemy Y target direction, or 0 if the arm destroyed itself. */
u32 snake_arm_phase(BattleObject *object) {
    /* Panel under the arm is gone: clear its collision and self-destruct. */
    if (check_current_panel(object).resultX == 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        object->CurAction = CUR_ACTION_ENTER;
        return 0;
    }

    /* First frame of a new phase. */
    if (object->CurPhase == 0) {
        object->CurPhase = 1;

        if (object->ExtraWord64 == 0) {
            /* No velocity: snap to the panel and take the timer from Timer2. */
            object->Timer = object->Timer2;
            call_object_setCoordinatesFromPanels_battleObject_processSnakeArmPhase_80CBA52(object);
        } else {
            /* Velocity from the two extra words; X drift stops. */
            u32 speed = object->ExtraWord64;
            u32 scale = object->ExtraWord60;
            object->YVelocity = speed * scale;
            object->XVelocity = 0;
        }
    }

    /* Advance by the velocity and re-sync the panels. */
    object->XCoord = object->XCoord + object->XVelocity;
    object->YCoord = object->YCoord + object->YVelocity;

    update_object_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
    u32 y_target_direction = decide_enemy_y_target_direction(object);

    /* Count the timer down; end the phase when it runs out. */
    s32 timer = object->Timer - 1;
    object->Timer = timer;
    if (timer <= 0) {
        object->CurPhase = 0;
    }

    return y_target_direction;
}

/* battleObject_processSnakeArmPhase_80CBA52(r5 = object) -> r1 */
Next battleObject_processSnakeArmPhase_80CBA52(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R1 = snake_arm_phase(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── spawn_battleObjectAttached ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    ATTACHED_OBJECT_TYPE_INDEX = 0x3D, /* index of the type-3 object to spawn */
    ATTACHED_OBJECT_ELEMENT = 2,
    PANEL_COLUMN_MASK = 7, /* packed panel position: column in the low bits */
    PANEL_ROW_SHIFT = 4    /* packed panel position: row in the upper bits */
};

/* spawn_battleObjectAttached: 080CBAB8-080CBAF2 THUMB, bn6f asm31.s:44930
 *
 * Spawns a type-0x3D battle object and links it to the parent object.
 * If the spawn fails, nothing else is written.
 *
 * Results, in order:
 *   on success: the new flags byte, the element, the parent
 *   on failure: the packed panel position, the second extra value, the parent
 */
SpawnAttachedResult spawn_attached_object_spawn_battleObjectAttached(u32 panel_packed, u32 extra_a, u32 extra_b,
                                                                     u32 extra_c, u32 spawn_params,
                                                                     BattleObject *parent, u32 counter_disabler,
                                                                     u32 extra_word) {
    SpawnedBattleObject spawned = spawn_type3(ATTACHED_OBJECT_TYPE_INDEX, extra_a, extra_b, 0, spawn_params);

    if (spawned.object == NULL) {
        return (SpawnAttachedResult){panel_packed, extra_b, (uintptr_t)parent};
    }

    BattleObject *obj = spawned.object;

    /* Store the extra variables. */
    obj->ExtraWord60 = extra_b;
    obj->ExtraWord70 = extra_a;
    obj->ExtraWord6c = extra_c;

    obj->PanelX = panel_packed & PANEL_COLUMN_MASK;
    obj->PanelY = panel_packed >> PANEL_ROW_SHIFT;
    obj->Element = ATTACHED_OBJECT_ELEMENT;

    obj->DamageAndStaminaDamageCounterDisabler = counter_disabler;

    /* Copy alliance and direction flip from the parent. */
    obj->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    obj->ExtraWord68 = extra_word;
    obj->RelatedObject1Ptr = parent;

    /* Keep this object updating during time stop. */
    u8 flags = (obj)->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    (obj)->Flags = flags;

    return (SpawnAttachedResult){flags, ATTACHED_OBJECT_ELEMENT, (uintptr_t)parent};
}

Next spawn_battleObjectAttached(void) {
    SpawnAttachedResult res =
        spawn_attached_object_spawn_battleObjectAttached(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R1 = res.r1;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_clearObjectTimer24_80CBAF2 ── */
/* Zero the 16-bit timer at offset 0x24 of a battle object. bn6f names that
 * field oBattleObject_HP, but this routine uses it as the object's timer, so
 * the write goes to the same field under its bn6f name. Returns the incoming
 * value unchanged, since this routine does not modify it. */
BattleObject *clear_object_counter_24(BattleObject *battle_object, BattleObject *preserved_value) {
    battle_object->HP = 0;
    return preserved_value;
}

/* battle_clearObjectTimer24_80CBAF2(object address) -> preserved value (unchanged incoming value) */
Next battle_clearObjectTimer24_80CBAF2(void) {
    R5 = (u32)(uintptr_t)clear_object_counter_24(G(BattleObject, R0), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_decideEnemyYTargetDirection_80CBAFA ── */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);

enum {
    FAR_COLUMN_SPACING = 5, /* columns between the two sides' target columns (1 and 6) */
    FAR_COLUMN_BASE = 1,    /* target column when the enemy side is alliance 0 */
    TOP_PANEL_ROW_battleObject_decideEnemyYTargetDirection_80CBAFA = 1,

    DIRECTION_DOWN = 1, /* enemy's row number is greater than ours */
    DIRECTION_NONE = 0, /* same row */
    DIRECTION_UP = -1   /* enemy's row number is smaller than ours */
};

/* Once the object has reached the far column on the opposing side, stores its vertical
 * direction toward the closest enemy in ExtraWord64 (ExtraVars+4):
 *   1  = enemy's row is below ours (always chosen when we are on row 1),
 *   0  = same row,
 *  -1  = enemy's row is above ours.
 * Returns the object's panel column if the update was skipped, else its panel row. */
u32 decide_enemy_y_target_direction(BattleObject *battleObj) {
    u32 enemyAlliance = battleObj->Alliance ^ 1;
    u32 targetPanelX = enemyAlliance * FAR_COLUMN_SPACING + FAR_COLUMN_BASE;
    u32 panelX = battleObj->PanelX;

    if (targetPanelX != panelX) {
        return panelX;
    }

    BattleObject *enemy = find_closest_enemy(enemyAlliance, battleObj).object;

    u32 panelY = battleObj->PanelY;
    s32 direction = DIRECTION_DOWN;

    if (panelY != TOP_PANEL_ROW_battleObject_decideEnemyYTargetDirection_80CBAFA) {
        u32 enemyRow = enemy->PanelY;
        if (enemyRow > panelY) {
            direction = DIRECTION_DOWN;
        } else if (enemyRow == panelY) {
            direction = DIRECTION_NONE;
        } else {
            direction = DIRECTION_UP;
        }
    }

    battleObj->ExtraWord64 = direction;
    return panelY;
}

/* battleObject_decideEnemyYTargetDirection_80CBAFA: r5 = battle object -> r1 */
Next battleObject_decideEnemyYTargetDirection_80CBAFA(void) {
    R1 = decide_enemy_y_target_direction(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
