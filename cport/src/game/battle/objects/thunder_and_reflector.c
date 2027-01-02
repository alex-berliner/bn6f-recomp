/*
 * battle/objects/thunder_and_reflector.c
 * The Thunder ball and the Rflectr shield with its beam, and two empty types.
 * The beam that Rflectr sends back.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_BDT_main_80c93cc ── */
/* the handlers of off_80C93E4 (typed functions, called directly) */
void init_bdt_object(BattleObject *obj);
void battle_BDT_update(BattleObject *object);
void battle_BDT_destroy(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
/* generated wrapper: object_updateSprite calls its typed function update_object_sprite_frame directly (C values, no guest registers) */
static inline void call_object_updateSprite(u32 obj) {
    update_object_sprite_frame(G(BattleObject, obj), 0, 0, ((u32) false << 31) | ((u32)(false != false) << 30));
}

/* battle_BDT_main_80c93cc — one step of the "battle BDT" object's state machine.
 *
 * Reads the object's current state, picks a handler (init / update / destroy)
 * from the table right after the function body, calls it, and then calls
 * object_updateSprite on the same object to refresh its sprites. */

/* The state handler leaves the object intact; the object is then handed to
 * object_updateSprite. */
static void battle_BDT_main_step(BattleObject *object) {
    u32 state = object->CurState;
    /* State handler table, indexed by the state byte */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_bdt_object(object);
        break;
    case CUR_STATE_UPDATE:
        battle_BDT_update(object);
        break;
    case CUR_STATE_DESTROY:
        battle_BDT_destroy(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf739b500) */
        break;
    }
    call_object_updateSprite((uintptr_t)object);
}

/* battle_BDT_main_80c93cc(r5 = battle object) -> r5 r8 r9 r10 r11 r12 */
Next battle_BDT_main_80c93cc(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7, saved_r6 = R6;
    battle_BDT_main_step(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_BDT_destroy_80c93f0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

u32 release_battle_object_object_genericDestroy(BattleObject *object);

enum {
    FRAME_ATTR_DESTROY = 0x80 /* frame-parameter bit that asks for the object to be destroyed */
};

/* Destroy the battle object if its current animation frame has the destroy bit set.
 * If so, first clear the related object's header, then run the generic destroy. */
void battle_BDT_destroy(BattleObject *object) {
    u32 frame_attributes = call_sprite_getFrameParameters((ObjectHeader *)object);
    if ((frame_attributes & FRAME_ATTR_DESTROY) == 0) {
        return;
    }

    BattleObject *related = object->RelatedObject1Ptr;
    if (related != NULL) {
        *(u32 *)&related->ObjectHeader = 0; /* the whole 4-byte header at once */
    }

    release_battle_object_object_genericDestroy(object);
}

/* battle_BDT_destroy_80c93f0(r5 = object) -> r5 */
Next battle_BDT_destroy_80c93f0(void) {
    u32 object = R5;
    battle_BDT_destroy(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_BDT_init_80c940c ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_collision_status_effect(u8 status, BattleObject *object);
PackedParamResult set_collision_packed_param(BattleObject *object, u32 low, u32 high);
u32 present_collision_data(BattleObject *battle_object);
u32 thunder_update(BattleObject *obj);
void battle_BDT_update(BattleObject *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_BDT_init_80c940c(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    BDT_SPRITE_LOAD_FLAGS = 0x80,
    BDT_SPRITE_CATEGORY = 0x10,
    BDT_SPRITE_INDEX = 0x16,
    BDT_ALT_VARIANT_PARAM2 = 0xC, /* Param2 of the variant with its own animation and sound */
    BDT_ALT_IDLE_ANIM = 2,
    BDT_COLLISION_SELF_TYPE = 4,
    BDT_COLLISION_TARGET_TYPE = 5,
    BDT_COLLISION_HIT_MODIFIER = 1,
    BDT_HIT_EFFECT = 3,
    BDT_SPAWN_SOUND = 0xBA,
    BDT_ALT_SPAWN_SOUND = 0xC6
};

/* Sets up a freshly spawned BDT object (the body of battle_BDT_init_80c940c):
 * sprite and idle animation, palette and flip, collision box, hit effects,
 * spawn sound, and the hand-off to the update state. If no collision data
 * can be made, the object is freed and nothing else runs. */
void init_bdt_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    u8 anim;
    u32 flip;
    CollisionData *collision;
    u32 frozen_self_flags = BDT_COLLISION_TARGET_TYPE;
    u32 sound_id, sound_param;

    /* Sprite with no shadow, then mark the object visible */
    load_object_sprite_sprite_load(BDT_SPRITE_LOAD_FLAGS, BDT_SPRITE_CATEGORY, BDT_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Alternate idle animation for the panel-break and alternate variants */
    anim = 0;
    if (obj->Param1 == BATTLE_OBJECT_PARAM1_PANEL_BREAK || obj->Param2 == BDT_ALT_VARIANT_PARAM2) {
        anim = BDT_ALT_IDLE_ANIM;
    }
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);

    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
    flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);
    set_coordinates_from_panels(obj);

    /* Collision box. If no memory was available, free the object and stop. */
    collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, BDT_COLLISION_SELF_TYPE, BDT_COLLISION_TARGET_TYPE,
                                                BDT_COLLISION_HIT_MODIFIER, &frozen_self_flags);
    collision->Region = 1;
    set_collision_hit_effect(obj, BDT_HIT_EFFECT);

    /* Optional status effect and bug to inflict, taken from the object's params */
    if (obj->Param3 != 0) {
        set_collision_status_effect(obj->Param3, obj);
    }
    if (obj->Param4 != 0) {
        set_collision_packed_param(obj, obj->Param4, 1);
    }
    present_collision_data(obj);
    sound_param = thunder_update(obj);

    /* Spawn sound of this variant */
    if (obj->Param2 == BDT_ALT_VARIANT_PARAM2) {
        sound_id = BDT_ALT_SPAWN_SOUND;
    } else {
        sound_id = BDT_SPAWN_SOUND;
    }
    call_PlaySoundEffect_battle_BDT_init_80c940c(sound_id, sound_param);

    /* Mark the related object, then move this object into the update state */
    if (obj->RelatedObject1Ptr != NULL) {
        u32 *related_header_word = (u32 *)obj->RelatedObject1Ptr; /* the whole header word is written */
        *related_header_word = 1;
    }
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    battle_BDT_update(obj);
}

Next battle_BDT_init_80c940c(void) {
    u32 saved_r4 = R4, saved_r6 = R6, object = R5, return_address = LR;
    init_bdt_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = object, LR = return_address, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_BDT_update_80c94bc ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 present_collision_data(BattleObject *battle_object);
HighlightRegionLeftovers highlight_collision_region(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_BDT_update2(BattleObject *object, BattleObject *object_addr);

enum {
    /* byte offset of the only entry in the action handler table */
    ACTION_UPDATE_battle_BDT_update_80c94bc = 0,
    /* collision flags (bits 23-31) that make the object go away */
    BLOCKING_COLLISION_FLAGS = 0xFF800000
};

/* True when the object's collision data reports a blocking flag. */
static bool collision_blocked(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    return (collision->FlagsFromCollision & BLOCKING_COLLISION_FLAGS) != 0;
}

/* Runs the handler for the object's current action. */
static void run_current_action_battle_BDT_update_80c94bc(BattleObject *object) {
    switch (object->CurAction) {
    case ACTION_UPDATE_battle_BDT_update_80c94bc:
        battle_BDT_update2(object, object);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
}

/* Per-frame update of the object: refreshes its collision data and hit effect.
 * While the battle is still running and no blocking collision flag is set, runs
 * the current action and, if the object's panel is valid, presents and
 * highlights its collision panels. Otherwise clears its collision region and
 * moves it to the destroy state. */
void battle_BDT_update(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result == 0 && !collision_blocked(object)) {
        run_current_action_battle_BDT_update_80c94bc(object);

        call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(object);
        if (panel.resultX != 0) {
            present_collision_data(object);
            highlight_collision_region(object);
            return;
        }
    }

    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_BDT_update_80c94bc(r5 = object); r4, r5 and r7 are preserved. */
Next battle_BDT_update_80c94bc(void) {
    u32 saved_r6 = R6, object = R5, saved_r4 = R4, saved_r7 = R7, return_address = LR;
    battle_BDT_update(G(BattleObject, object));
    R4 = saved_r4, R5 = object, R7 = saved_r7, LR = return_address, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_BDT_update2_80c950c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_BDT_update2_80c950c(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_BDT_update2_80c950c(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

u32 thunder_update(BattleObject *obj);
/* generated wrapper: battle_BDT_80c956c calls its typed function thunder_update directly (C values, no guest registers) */
static inline void call_battle_BDT_80c956c(BattleObject *obj) {
    thunder_update(obj);
}

/* Advance a battle object by its velocity, refresh its collision panels, then count
 * down its timer. When the timer runs out, count down Param2: while it is still
 * running, run battle_BDT_80c956c; once it reaches zero, step the animation and
 * switch the object to its destroy state. Returns the object address unchanged. */
u32 battle_BDT_update2(BattleObject *object, BattleObject *object_addr) {
    /* Each coordinate is moved as a full 32-bit word starting at its member. The header
     * declares X and Y as 16-bit, so the pointers widen the access to match the game. */
    u32 *x_position = (u32 *)&object->X;
    u32 *y_position = (u32 *)&object->YFraction;
    u32 x_velocity = object->XVelocity;
    u32 y_velocity = object->YVelocity;
    *x_position += x_velocity;
    *y_position += y_velocity;

    call_object_setPanelsFromCoordinates_battle_BDT_update2_80c950c(object_addr);
    update_collision_panels_object_updateCollisionPanels(object_addr);

    /* Tick the frame timer; keep going until it reaches zero. */
    if (--object->Timer != 0) {
        return (uintptr_t)object_addr;
    }

    /* Tick the phase counter; while it is still running, run the per-phase routine. */
    if (--object->Param2 != 0) {
        call_battle_BDT_80c956c(object_addr);
        return (uintptr_t)object_addr;
    }

    /* Phase finished: advance the animation, drop the collision region,
     * and move the object into its destroy state. */
    object->CurAnim++;
    call_object_clearCollisionRegion_battle_BDT_update2_80c950c(object_addr);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return (uintptr_t)object_addr;
}

Next battle_BDT_update2_80c950c(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R5 = battle_BDT_update2(G(BattleObject, R5), G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── spawnThunderObjectMaybe_80c954c ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define THUNDER_OBJECT_TYPE3_ID 0x2A

/* Spawn a thunder attack object (type 3, index 0x2A) on the given panel.
 * It takes its alliance and facing from the parent object. Does nothing more
 * if no object could be spawned.
 * Returns the panel position, the element (or the parent's alliance and facing,
 * once copied) and the parent object. */
ThunderSpawnResult spawn_thunder_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                        BattleObject *parent, u32 damage, BattleObject *relatedObject) {
    u32 elementOrFacing = element;
    SpawnedBattleObject spawn = spawn_type3(THUNDER_OBJECT_TYPE3_ID, panelY, element, spawnArg3, spawnArg4);

    if (spawn.object != NULL) {
        BattleObject *thunder = spawn.object;

        thunder->PanelX = panelX;
        thunder->PanelY = panelY;
        thunder->Element = element;
        thunder->DamageAndStaminaDamageCounterDisabler = damage;
        elementOrFacing = parent->AllianceAndDirectionFlip;
        thunder->AllianceAndDirectionFlip = elementOrFacing;
        thunder->RelatedObject1Ptr = relatedObject;
    }
    return (ThunderSpawnResult){panelX, panelY, elementOrFacing, (uintptr_t)parent};
}

Next spawnThunderObjectMaybe_80c954c(void) {
    ThunderSpawnResult result = spawn_thunder_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(BattleObject, R7));
    R1 = result.panelX;
    R3 = result.element_or_facing;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_BDT_80c956c ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelXYResult find_opponent_panel_xy_for_thunder_object(u32 caller_panel_flags, u32 caller_panel_x, u32 caller_panel_y,
                                                        BattleObject *battle_obj);

/* Constants from the literal pool at 0x080C95DC–0x080C95E8 */
#define THUNDER_X_BASE_NORMAL 0xAAAB
#define THUNDER_X_BASE_POWER  0x10000
#define THUNDER_Y_BASE_NORMAL 0x6666
#define THUNDER_Y_BASE_POWER  0x999A
#define THUNDER_TIMER_NORMAL  0x3C
#define THUNDER_TIMER_POWER   0x28
#define THUNDER_POWER_LEVEL   2

/* Decide velocity direction and axis, write velocities + timer to the
 * thunder BattleObject at `obj`.  Returns its Param1. */
u32 thunder_update(BattleObject *obj) {
    /* The caller panel values are only handed back by the search and are not used here. */
    PanelXYResult opponent = find_opponent_panel_xy_for_thunder_object(0, 0, 0, obj);

    s32 direction;
    bool vertical;

    if (opponent.panel_x == 0) {
        /* No opponent found – fire in the object's facing direction. */
        direction = front_direction_of(obj).facing_multiplier;
        vertical = false;
    } else {
        u32 my_y = obj->PanelY;
        u32 my_x = obj->PanelX;

        if (opponent.panel_y == my_y) {
            /* Same row: horizontal, toward opponent's column. */
            direction = ((s32)opponent.panel_x < (s32)my_x) ? -1 : 1;
            vertical = false;
        } else if (opponent.panel_x == my_x) {
            /* Same column: vertical, toward opponent's row. */
            direction = ((s32)opponent.panel_y < (s32)my_y) ? -1 : 1;
            vertical = true;
        } else {
            /* Neither matches: horizontal toward opponent's column. */
            direction = ((s32)opponent.panel_x < (s32)my_x) ? -1 : 1;
            vertical = false;
        }
    }

    /* Speed bump when Param1 == 2 (charged / enhanced thunder). */
    u32 param1 = obj->Param1;

    if (vertical) {
        u32 base = (param1 == THUNDER_POWER_LEVEL) ? THUNDER_Y_BASE_POWER : THUNDER_Y_BASE_NORMAL;
        obj->YVelocity = direction * base;
        obj->XVelocity = 0;
    } else {
        u32 base = (param1 == THUNDER_POWER_LEVEL) ? THUNDER_X_BASE_POWER : THUNDER_X_BASE_NORMAL;
        obj->XVelocity = direction * (s32)base;
        obj->YVelocity = 0;
    }

    /* Active-frame countdown before the object expires. */
    u32 timer = (param1 == THUNDER_POWER_LEVEL) ? THUNDER_TIMER_POWER : THUNDER_TIMER_NORMAL;
    obj->Timer = timer;

    /* Param1 is read again for the result, after the timer store. */
    return obj->Param1;
}

/* battle_BDT_80c956c(r5 = thunder object, lr) -> r2 = Param1 */
Next battle_BDT_80c956c(void) {
    R2 = thunder_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── FindOpponentPanelXYForThunderObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ThunderSearchResult find_thunder_target_going_right(u32 targetMask, BattleObject *battleObject);
typedef struct {
    u32 panel_flags;
    u32 found_panel_x;
    u32 found_panel_y;
} call_CheckIfThunderObjectFindsOpponentByGoingRight_result;
/* generated wrapper: CheckIfThunderObjectFindsOpponentByGoingRight calls its typed function find_thunder_target_going_right directly (C values, no guest registers) */
static inline call_CheckIfThunderObjectFindsOpponentByGoingRight_result
call_CheckIfThunderObjectFindsOpponentByGoingRight(u32 targetMask, BattleObject *battleObject) {
    ThunderSearchResult result = find_thunder_target_going_right(targetMask, battleObject);
    return (call_CheckIfThunderObjectFindsOpponentByGoingRight_result){result.targetMask, result.panelX, result.row};
}

struct thunder_target_panel find_opponent_leftward(BattleObject *object, u32 target_flags);
typedef struct {
    u32 found_panel_x;
    u32 found_panel_y;
} call_CheckIfThunderObjectFindsOpponentByGoingLeft_result;
/* generated wrapper: CheckIfThunderObjectFindsOpponentByGoingLeft calls its typed function find_opponent_leftward directly (C values, no guest registers) */
static inline call_CheckIfThunderObjectFindsOpponentByGoingLeft_result
call_CheckIfThunderObjectFindsOpponentByGoingLeft(u32 target_flags, BattleObject *object) {
    struct thunder_target_panel result = find_opponent_leftward(object, target_flags);
    return (call_CheckIfThunderObjectFindsOpponentByGoingLeft_result){result.x, result.y};
}

/* Panel flag bases the search uses: 0x04000000 for alliance 0, 0x08000000 otherwise. */
#define PANEL_FLAGS_ALLIANCE_0 0x4000000u
#define PANEL_FLAGS_ALLIANCE_1 0x8000000u

/* The search results are returned in the panel X/Y outputs. The caller's
 * panel flags and panel X/Y values are restored unchanged, as the original's pop does. */

/* Find an opponent panel for a Thunder object. The search order depends on
 * the object's alliance and facing: the first direction is tried first, and
 * the opposite direction is tried if nothing was found. A nonzero panel_x
 * means a panel was found. */
PanelXYResult find_opponent_panel_xy_for_thunder_object(u32 caller_panel_flags, u32 caller_panel_x, u32 caller_panel_y,
                                                        BattleObject *battle_obj) {
    u32 alliance = battle_obj->Alliance;
    u32 direction_flip = battle_obj->DirectionFlip;
    u32 panel_flags = (alliance == 0) ? PANEL_FLAGS_ALLIANCE_0 : PANEL_FLAGS_ALLIANCE_1;
    u32 panel_x;
    u32 panel_y;
    PanelXYResult out;

    /* Search right first when the object faces the same way as its alliance. */
    if ((alliance ^ direction_flip) == 0) {
        call_CheckIfThunderObjectFindsOpponentByGoingRight_result right =
            call_CheckIfThunderObjectFindsOpponentByGoingRight(panel_flags, battle_obj);
        panel_x = right.found_panel_x;
        panel_y = right.found_panel_y;
        if (panel_x == 0) {
            /* Nothing to the right: search left, using the flags the right search returned. */
            call_CheckIfThunderObjectFindsOpponentByGoingLeft_result left =
                call_CheckIfThunderObjectFindsOpponentByGoingLeft(right.panel_flags, battle_obj);
            panel_x = left.found_panel_x;
            panel_y = left.found_panel_y;
        }
    } else {
        /* Otherwise search left first, then right. */
        call_CheckIfThunderObjectFindsOpponentByGoingLeft_result left =
            call_CheckIfThunderObjectFindsOpponentByGoingLeft(panel_flags, battle_obj);
        panel_x = left.found_panel_x;
        panel_y = left.found_panel_y;
        if (panel_x == 0) {
            call_CheckIfThunderObjectFindsOpponentByGoingRight_result right =
                call_CheckIfThunderObjectFindsOpponentByGoingRight(panel_flags, battle_obj);
            panel_x = right.found_panel_x;
            panel_y = right.found_panel_y;
        }
    }

    out.panel_x = panel_x;
    out.panel_y = panel_y;
    out.caller_panel_flags = caller_panel_flags;
    out.caller_panel_x = caller_panel_x;
    out.caller_panel_y = caller_panel_y;
    return out;
}

/* FindOpponentPanelXYForThunderObject: inputs r5 (battle object); outputs r0, r1 (panel X, Y).
 * The adapter also restores r4, r6 and r7, which the search calls overwrite. */
Next FindOpponentPanelXYForThunderObject(void) {
    PanelXYResult out = find_opponent_panel_xy_for_thunder_object(R4, R6, R7, G(BattleObject, R5));
    R0 = out.panel_x;
    R1 = out.panel_y;
    R4 = out.caller_panel_flags;
    R6 = out.caller_panel_x;
    R7 = out.caller_panel_y;
    RETURN_TO_CALLER();
}

/* ── CheckIfThunderObjectFindsOpponentByGoingRight ── */
/* Rows checked in each column, from the top row down to row 1. */
enum {
    THUNDER_SEARCH_TOP_ROW = 3,
    /* First column past the right edge of the field (the last column is 6). */
    THUNDER_SEARCH_END_X = 7,
};

/* Status flags word of the panel at (column, row); 0 when off the field. */
u32 get_panel_parameters(u32 object, u32 extra);

/* Result of the thunder-target search: the mask and the panel where it was found
 * (or column 0 and row 0 when no panel matched). */

/* Scan panels from the object's X position toward the right edge, checking
 * rows 3, 2, 1 at each column. Stops at the first panel whose parameters match
 * targetMask. If none match, returns panelX = 0 and row = 0. */
ThunderSearchResult find_thunder_target_going_right(u32 targetMask, BattleObject *battleObject) {
    ThunderSearchResult result;
    u32 panelX = battleObject->PanelX;

    do {
        u32 row = THUNDER_SEARCH_TOP_ROW;
        do {
            if ((get_panel_parameters(panelX, row) & targetMask) != 0) {
                result.targetMask = targetMask;
                result.panelX = panelX;
                result.row = row;
                return result;
            }
            row--;
        } while (row != 0);
        panelX++;
    } while (panelX != THUNDER_SEARCH_END_X);

    result.targetMask = targetMask;
    result.panelX = 0;
    result.row = 0;
    return result;
}

/* CheckIfThunderObjectFindsOpponentByGoingRight (0x080c9620): takes the target mask
 * and the battle object; returns the mask (unchanged), the panel X and the row. */
Next CheckIfThunderObjectFindsOpponentByGoingRight(void) {
    ThunderSearchResult found = find_thunder_target_going_right(R4, G(BattleObject, R5));
    R4 = found.targetMask;
    R6 = found.panelX;
    R7 = found.row;
    RETURN_TO_CALLER();
}

/* ── CheckIfThunderObjectFindsOpponentByGoingLeft ── */
/* Returns the status flags of the panel at the given coordinates, or 0 if they are off the field. */
u32 get_panel_parameters(u32 object, u32 extra);

enum { PANEL_ROW_COUNT = 3 };

/* Panel where the leftward search stopped; both are 0 if nothing matched. */

/* Starting at the thunder object's column and moving left, check rows 3 to 1 of
 * each column for a panel whose parameters have any of the target flags
 * (i.e. an opponent is there). */
struct thunder_target_panel find_opponent_leftward(BattleObject *object, u32 target_flags) {
    struct thunder_target_panel panel;

    panel.x = object->PanelX;
    do {
        panel.y = PANEL_ROW_COUNT;
        do {
            if (get_panel_parameters(panel.x, panel.y) & target_flags) {
                return panel;
            }
        } while (--panel.y != 0);
    } while (--panel.x != 0);

    return panel;
}

/* CheckIfThunderObjectFindsOpponentByGoingLeft(r4 = target flags, r5 = object)
 * -> r6 = panel X, r7 = panel Y */
Next CheckIfThunderObjectFindsOpponentByGoingLeft(void) {
    struct thunder_target_panel panel = find_opponent_leftward(G(BattleObject, R5), R4);
    R6 = panel.x;
    R7 = panel.y;
    RETURN_TO_CALLER();
}

/* ── t3_0x2b_80C96A0 ── */
void spawn_shuriken(BattleObject *battle_obj);
void update_battle_object_battle_runObjectActionHandler_80C9726(BattleObject *object_addr);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 battle_time_stop_flag(void);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Run the shield's current state, then advance its sprite unless time is stopped. */
static void shield_tick(BattleObject *shield) {
    switch (shield->CurState) {
    case CUR_STATE_INITIALIZE:
        spawn_shuriken(shield);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_battle_runObjectActionHandler_80C9726(shield);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(shield);
        break;
    default:
        /* the state table has only the three entries above */
        break;
    }

    if (battle_time_stop_flag() == 0) {
        /* the last three arguments are only handed back in the result, which the shield ignores */
        update_object_sprite_frame(shield, 0, 0, 0);
    }
}

Next t3_0x2b_80C96A0(void) {
    u32 object = R5;
    shield_tick(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initElement_80C96C8 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void update_battle_object_battle_runObjectActionHandler_80C9726(BattleObject *object_addr);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80C96C8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SHURIKEN_SPRITE_LOAD_FLAGS = 0x80,
    SHURIKEN_SPAWN_SOUND = 0xA0,
};

/* Spinning shuriken spawner: selects a 6-byte template from byte_80C9664
 * indexed by Param2, installs sprite/animation/palette/flip, plays the
 * spawn sound, pins velocity to the spawn position, then enters the
 * per-frame sub-state machine (battle_runObjectActionHandler_80C9726). */
void spawn_shuriken(BattleObject *battle_obj) {
    const Rec_byte_80C9664 *template;
    ObjectHeader *header = (ObjectHeader *)battle_obj;
    ObjectFlip facing;
    SpriteFlipResult sprite_flip;
    u32 x, y, z;

    /* Pick the template entry for this variant and keep its address on the object. */
    template = &byte_80C9664[battle_obj->Param2];
    battle_obj->ExtraWord64 = (uintptr_t)template;

    /* Load the sprite named by the template. */
    load_object_sprite_sprite_load(SHURIKEN_SPRITE_LOAD_FLAGS, template->unk_00, template->unk_01, header);

    /* Install animation frames and remove the shadow. */
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Make the object drawn. */
    battle_obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start the template's animation; invalidate the copy so it is applied. */
    battle_obj->CurAnim = template->unk_02;
    battle_obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    /* Apply the template's palette index. */
    set_sprite_palette(template->unk_05, header);

    /* Derive the panel from the coordinates, then mirror the object's facing onto the sprite. */
    update_object_panels(battle_obj);
    facing = read_object_flip(battle_obj);
    sprite_flip = set_sprite_flip_sprite_setFlip(facing.flipped, (uintptr_t)battle_obj);

    /* Spawn sound; its second argument is the flip bits left by the sprite flip. */
    call_PlaySoundEffect_sub_80C96C8(SHURIKEN_SPAWN_SOUND, sprite_flip.flip);

    /* Copy the spawn position into the velocity fields. */
    x = battle_obj->XCoord;
    y = battle_obj->YCoord;
    z = battle_obj->ZCoord;
    battle_obj->XVelocity = x;
    battle_obj->YVelocity = y;
    battle_obj->ZVelocity = z;

    /* Enter the update phase of the current state action. */
    battle_obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* Hand off to the per-frame sub-state machine. */
    update_battle_object_battle_runObjectActionHandler_80C9726(battle_obj);
}

/* battleObject_initElement_80C96C8(r5 = battle object, r10/lr = standard) -> r5 r8 r9 r10 r11 r12 */
Next battleObject_initElement_80C96C8(void) {
    u32 saved_r7 = R7;
    BattleObject *object = G(BattleObject, R5);
    spawn_shuriken(object);
    R5 = (u32)(uintptr_t)object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runObjectActionHandler_80C9726 ── */
/* the handlers of off_80C976C (typed functions, called directly) */
void do_advance(BattleObject *self);
void battle_object_tick_battleObject_tickTimedLifetime_80C97B4(BattleObject *obj);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BlindLookup look_up_blinded_player(u32 alliance, bool carry, u32 *player_side);
/* generated wrapper: battle_findPlayerByAlliance_800EB6C calls its typed function look_up_blinded_player directly (C values, no guest registers) */
static inline u32 call_battle_findPlayerByAlliance_800EB6C(u32 alliance) {
    u32 left_r2 = 0;
    BlindLookup result = look_up_blinded_player(alliance, false, &left_r2);
    return result.result;
}

struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
/* generated wrapper: GetAIDataUnk0x48Flag calls its typed function read_ai_data_flags_GetAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline u32 call_GetAIDataUnk0x48Flag(u32 battle_object) {
    return read_ai_data_flags_GetAIDataUnk0x48Flag(G(BattleObject, battle_object)).flags;
}

/* battle_runObjectActionHandler_80C9726: 080C9726-080C9774 THUMB, bn6f asm31.s:39971
 * Runs the per-action handler for a battle object, then updates the
 * object's "has target" flag: set it, and clear it again if no player
 * with the object's alliance exists or the related AI data says so.
 * Only memory is written; r5 (the object) is handed back unchanged. */

#define OBJ_FLAG_HAS_TARGET   0x02     /* bit 1 of oObjectHeader_Flags */
#define AI_FLAG_CLEARS_TARGET 0x100000 /* bit 20 of GetAIDataUnk0x48Flag's result */

static void set_object_flag_bits(ObjectHeader *object, u8 bits) {
    object->Flags = object->Flags | bits;
}

static void clear_object_flag_bits(ObjectHeader *object, u8 bits) {
    object->Flags = object->Flags & ~bits;
}

/* Selectors of off_80C976C (a byte offset; the ROM words, in order: 0x080c9775, 0x080c97b5). */
enum {
    RUN_SUB_80C9774 = 0,
    RUN_BATTLE_OBJECT_TICK_TIMED_LIFETIME_80C97B4 = 4,
};

void update_battle_object_battle_runObjectActionHandler_80C9726(BattleObject *object_addr) {
    BattleObject *object = object_addr;
    /* The action table is indexed by the raw CurAction byte (byte offset,
       not scaled by 4), so this is an exact copy of the original lookup. */
    u32 action = object->CurAction;
    switch (action) {
    case RUN_SUB_80C9774:
        do_advance(object_addr);
        break;
    case RUN_BATTLE_OBJECT_TICK_TIMED_LIFETIME_80C97B4:
        battle_object_tick_battleObject_tickTimedLifetime_80C97B4(object_addr);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x6cebb500) */
        break;
    }

    /* Assume a target until proven otherwise. */
    set_object_flag_bits(((ObjectHeader *)object_addr), OBJ_FLAG_HAS_TARGET);

    /* No player with this alliance means no target. */
    u32 alliance = object->Alliance;
    if (call_battle_findPlayerByAlliance_800EB6C(alliance) == 0) {
        clear_object_flag_bits(((ObjectHeader *)object_addr), OBJ_FLAG_HAS_TARGET);
    }

    /* The related object's AI data can also cancel the target. */
    BattleObject *related = object->RelatedObject1Ptr;
    u32 ai_flags = call_GetAIDataUnk0x48Flag((uintptr_t)related);
    if (ai_flags & AI_FLAG_CLEARS_TARGET) {
        clear_object_flag_bits(((ObjectHeader *)object_addr), OBJ_FLAG_HAS_TARGET);
    }
}

/* battle_runObjectActionHandler_80C9726(r5 = object) -> r5 unchanged; memory only */
Next battle_runObjectActionHandler_80C9726(void) {
    u32 saved_r4 = R4;
    BattleObject *object = G(BattleObject, R5);
    update_battle_object_battle_runObjectActionHandler_80C9726(object);
    R5 = (u32)(uintptr_t)object; /* the GetAIDataUnk0x48Flag call left r5 = related; the original pops it back */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sub_80C9774 ── */
/* Place this battle object at its related (parent) object's position offset by its own velocity, copy
 * the related object's visibility flag, and end the current action when the first word that ExtraVars
 * points to is zero. */

void do_advance(BattleObject *self) {
    BattleObject *related = self->RelatedObject1Ptr;

    /* Position = related object's position + own velocity. */
    self->XCoord = related->XCoord + self->XVelocity;
    self->YCoord = related->YCoord + self->YVelocity;
    self->ZCoord = related->ZCoord + self->ZVelocity;

    /* Take the visible flag from the related object, keep the other header flags. */
    u32 other_flags = self->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 visible_flag = related->Flags & OBJECT_FLAG_VISIBLE;
    self->Flags = other_flags | visible_flag;

    /* The action goes on while the watched word is nonzero. */
    u32 watched_word = *self->ExtraWords60;

    if (watched_word == 0) {
        self->CurAction = CUR_ACTION_WAIT_ANIM;
        self->CurPhaseAndPhaseInitialized = 0;
    }
}

/* Adapter: the battle object is the only argument. */
Next sub_80C9774(void) {
    do_advance(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimedLifetime_80C97B4 ── */
/* Init data of a timed battle object, layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 Anim;
    u8 Duration;
} TimedLifetimeInit;

/* The object's extra-vars block, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    TimedLifetimeInit *Init;
} TimedLifetimeExtraVars;

/* Per-frame update for a battle object with a limited lifetime.
 * On the first call, make the object visible and load its animation and
 * timer from its init data. Then count the timer down. When it was already
 * zero, switch the object to the destroy state. */
void battle_object_tick_battleObject_tickTimedLifetime_80C97B4(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->Flags |= OBJECT_FLAG_VISIBLE;

        TimedLifetimeExtraVars *vars = (TimedLifetimeExtraVars *)obj->ExtraVars;
        TimedLifetimeInit *init = vars->Init;
        obj->CurAnim = init->Anim;
        obj->Timer = init->Duration;

        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Timer-- == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battleObject_tickTimedLifetime_80C97B4(r5 = battle object) */
Next battleObject_tickTimedLifetime_80C97B4(void) {
    battle_object_tick_battleObject_tickTimedLifetime_80C97B4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObjectType2B_80C97E0 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_SPAWN_INDEX_battle_spawnLinkedObjectType2B_80C97E0 =
        0x2B /* type 3 object index of the linked object */
};

/* Spawn a type 3 battle object of index 0x2B and cross-link it with the object that requested
 * the spawn. The position and params are passed straight through to the spawn. The owner's link
 * slot receives the new object. Nothing is linked if no object could be spawned.
 * Returns the spawn's result. */
SpawnedBattleObject spawn_linked_battle_object(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 *link_slot) {
    SpawnedBattleObject spawn =
        spawn_type3(LINKED_OBJECT_SPAWN_INDEX_battle_spawnLinkedObjectType2B_80C97E0, x, y, z, params);

    if (spawn.object == 0) {
        return spawn; /* spawn failed: skip all linking */
    }

    BattleObject *spawned = spawn.object;

    /* Two-way link: the new object points back at its owner and remembers the link slot,
     * and the link slot points at the new object. */
    spawned->RelatedObject1Ptr = owner;
    spawned->ExtraWord60 = (uintptr_t)link_slot;
    *link_slot = (uintptr_t)spawn.object;

    /* The new object inherits the owner's alliance/direction-flip setting. */
    spawned->AllianceAndDirectionFlip = owner->AllianceAndDirectionFlip;

    spawned->Flags |= OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return spawn;
}

/* battle_spawnLinkedObjectType2B_80C97E0: spawn the linked object for the requesting object.
 * r1-r3, r4: position and params for the spawn
 * r5: the requesting (owner) object; r7: owner's link slot
 * Outputs r3 (as left by the spawn) and r5 (still the owner). */
Next battle_spawnLinkedObjectType2B_80C97E0(void) {
    u32 owner = R5;
    SpawnedBattleObject spawn = spawn_linked_battle_object(R1, R2, R3, R4, G(BattleObject, R5), G(u32, R7));
    R3 = spawn.z_or_pool_end;
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── nullsub_101 ── */
/*
 * nullsub_101: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C980C-080C980E THUMB, bn6f asm31.s:41438). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_101_typed) */
static Next L_nullsub_101(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_080C980C:;
    /* 080C980C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_101_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_101);
    LR = return_address;
}

/*
 * nullsub_101() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_101(void) {
    nullsub_101_typed();
    return DONE;
}

/* ── nullsub_102 ── */
/*
 * nullsub_102: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C980E-080C9810
 * THUMB, bn6f asm31.s:41445). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_102_typed) */
static Next L_nullsub_102(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 080C980E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_102_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_102);
    LR = return_address;
}

/*
 * nullsub_102() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_102(void) {
    nullsub_102_typed();
    return DONE;
}

/* ── nullsub_93 ── */
/*
 * nullsub_93: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C9810-080C9814
 * THUMB, bn6f asm31.s:41452). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_93_typed) */
static Next L_nullsub_93(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 080C9810: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_93_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_93);
    LR = return_address;
}

/*
 * nullsub_93() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_93(void) {
    nullsub_93_typed();
    return DONE;
}

/* ── nullsub_94 ── */
/*
 * nullsub_94: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C9814-080C9816 THUMB, bn6f asm31.s:41460). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_94_typed) */
static Next L_nullsub_94(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_080C9814:;
    /* 080C9814: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_94_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_94);
    LR = return_address;
}

/*
 * nullsub_94() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_94(void) {
    nullsub_94_typed();
    return DONE;
}

/* ── nullsub_95 ── */
/*
 * nullsub_95: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C9816-080C9824 THUMB, bn6f asm31.s:41467). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_95_typed) */
static Next L_nullsub_95(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 080C9816: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_95_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_95);
    LR = return_address;
}

/*
 * nullsub_95() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_95(void) {
    nullsub_95_typed();
    return DONE;
}

/* ── t3_0x2f_80C9BC4 ── */
void init_brief_collision_object(BattleObject *obj);
void handle_action_collision(BattleObject *object, u32 spawn_params);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Run the handler for the object's current state, then update its sprite.
 * The spawn parameters are only handed on to the collision update. */
static void advance_object_state(BattleObject *object, u32 spawn_params) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_brief_collision_object(object);
        break;
    case CUR_STATE_UPDATE:
        handle_action_collision(object, spawn_params);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        break; /* no other state has a handler */
    }

    /* The sprite update only hands its last three arguments back, and nothing here uses them */
    update_object_sprite_frame(object, 0, 0, 0);
}

/* t3_0x2f_80C9BC4 (r5 = object) -> r5 */
Next t3_0x2f_80C9BC4(void) {
    u32 object = R5;
    advance_object_state(G(BattleObject, R5), R4);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBriefCollisionObject_80C9BE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline u32 call_object_isCurrentPanelValid_battleObject_initBriefCollisionObject_80C9BE8(
    BattleObject *battleObject) {
    return check_current_panel(battleObject).resultX;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_battleObject_initBriefCollisionObject_80C9BE8(u32 flags2, u32 category,
                                                                                           u32 index,
                                                                                           ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initBriefCollisionObject_80C9BE8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initBriefCollisionObject_80C9BE8(u32 animationIndex,
                                                                                          ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_initBriefCollisionObject_80C9BE8(u32 palette,
                                                                                        ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_initBriefCollisionObject_80C9BE8(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battleObject_initBriefCollisionObject_80C9BE8(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initBriefCollisionObject_80C9BE8(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battleObject_initBriefCollisionObject_80C9BE8(
    BattleObject *object) {
    return create_collision_data(object).data;
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline void call_object_setupCollisionData_battleObject_initBriefCollisionObject_80C9BE8(
    CollisionData *r0, u32 table_self, u32 table_target, u32 hit_modifier, BattleObject *r5) {
    setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_battleObject_initBriefCollisionObject_80C9BE8(
    u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);

UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    BRIEF_SPRITE_LOAD_FLAGS = 0x80,
    BRIEF_SPRITE_CATEGORY = 0x14,
    BRIEF_SPRITE_INDEX = 4,
    BRIEF_COLLISION_SELF_TYPE = 4,
    BRIEF_COLLISION_TARGET_TYPE = 5,
    BRIEF_COLLISION_HIT_EFFECT_NONE = 0xFF
};

/* Init handler of the brief collision object: load its shadowless sprite, place it on
 * its panel and give it collision data. Its memory is released if the panel is not
 * valid or no collision data is free. */
void init_brief_collision_object(BattleObject *obj) {
    if (call_object_isCurrentPanelValid_battleObject_initBriefCollisionObject_80C9BE8(obj) != 0) {
        CollisionData *collision;
        u32 flip;

        /* Load the brief sprite and set up its look and animation. */
        call_sprite_load_battleObject_initBriefCollisionObject_80C9BE8(BRIEF_SPRITE_LOAD_FLAGS, BRIEF_SPRITE_CATEGORY,
                                                                       BRIEF_SPRITE_INDEX, (ObjectHeader *)obj);
        call_sprite_noShadow_battleObject_initBriefCollisionObject_80C9BE8((ObjectHeader *)obj);
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->CurAnim = 0;
        obj->CurAnimCopy = 0;
        call_sprite_setAnimation_battleObject_initBriefCollisionObject_80C9BE8(0, (ObjectHeader *)obj);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
        obj->TimerAndTimer2 = BATTLE_OBJECT_TIMER_BRIEF_COLLISION_INIT;
        call_sprite_setPalette_battleObject_initBriefCollisionObject_80C9BE8(0, (ObjectHeader *)obj);
        flip = call_object_getFlip_battleObject_initBriefCollisionObject_80C9BE8(obj);
        call_sprite_setFlip_battleObject_initBriefCollisionObject_80C9BE8(flip, (uintptr_t)obj);
        call_object_setCoordinatesFromPanels_battleObject_initBriefCollisionObject_80C9BE8(obj);

        /* Build the collision data; if that fails, fall through and free memory. */
        collision = call_object_createCollisionData_battleObject_initBriefCollisionObject_80C9BE8(obj);
        if (collision != 0) {

            call_object_setupCollisionData_battleObject_initBriefCollisionObject_80C9BE8(
                collision, BRIEF_COLLISION_SELF_TYPE, BRIEF_COLLISION_TARGET_TYPE, 0, obj);
            call_object_setCollisionRegion(1, obj);
            call_object_setCollisionHitEffect_battleObject_initBriefCollisionObject_80C9BE8(
                BRIEF_COLLISION_HIT_EFFECT_NONE, obj);
            present_collision_data(obj);
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
            return;
        }
    }

    /* Failure path: release the object's memory. */
    release_battle_object_memory(obj);
}

/* battleObject_initBriefCollisionObject_80C9BE8: r5 = object; r8 is left as the callees leave it */
Next battleObject_initBriefCollisionObject_80C9BE8(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_brief_collision_object(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_handleActionCollision_80C9C5C ── */
CollisionRemoval take_collision_off_panels(CollisionData *collision, u32 entry_table_value);
CollisionEffectOutcome try_spawn_collision_effect(BattleObject *object, u32 *mask_or_list_out, u32 *slot_mask_out,
                                                  u32 *data_or_z_out);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 countdown_fire_attack_tick(u32 spawn_value, u32 spawn_extra, u32 spawn_params, BattleObject *obj);
u32 destroy_when_anim_frame_done(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

/* CurAction values (byte offsets into the handler table) */
enum { FLAME_THROWER_COUNT_DOWN = 0, FLAME_THROWER_FINISH_ANIM = 4 };

/* Per-frame update of the object that fires ahead after a delay: take its collision off the panels, run its
 * current action and put the collision back. A hit takes its collision region away; the end of the battle
 * destroys it. The attack takes the spawn parameters from the caller. */
void handle_action_collision(BattleObject *object, u32 spawn_params) {
    /* the attack also takes what these two leave behind; its place comes from the panel anyway */
    u32 left_mask, left_data;
    u32 spawn_extra = take_collision_off_panels(object->CollisionDataPtr, 0).mask;
    try_spawn_collision_effect(object, &left_mask, &spawn_extra, &left_data);

    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    u8 action = object->CurAction;
    /* a handler that gives no collision flags leaves its own table word */
    u32 collision_flags = off_80C9C90[action / sizeof(*off_80C9C90)];
    switch (action) {
    case FLAME_THROWER_COUNT_DOWN:
        collision_flags = countdown_fire_attack_tick(collision_flags, spawn_extra, spawn_params, object);
        break;
    case FLAME_THROWER_FINISH_ANIM:
        collision_flags = destroy_when_anim_frame_done(object);
        break;
    default: /* past the handler table */
        break;
    }
    present_collision_data(object);
}

/* battleObject_handleActionCollision_80C9C5C(r5 = battle object) */
Next battleObject_handleActionCollision_80C9C5C(void) {
    u32 saved_r7 = R7;
    handle_action_collision(G(BattleObject, R5), R4);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectCountdownFireAttackTick_80C9CA2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
SpawnInitResult spawn_and_initialize(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *arg5, u32 damage);

/* Counts down the object's fire-attack timer. When the timer reaches zero, fires the
 * attack at the panel in front of the object and moves the object to its next action.
 * Returns the spawn routine's first result, or spawn_value unchanged if nothing fired. */
u32 countdown_fire_attack_tick(u32 spawn_value, u32 spawn_extra, u32 spawn_params, BattleObject *obj) {
    if (--obj->Timer != 0) {
        return spawn_value;
    }

    /* Target panel: one step in the facing direction from the object's panel. */
    u32 target_x = front_direction_of(obj).facing_multiplier + obj->PanelX;

    SpawnInitResult fire = spawn_and_initialize(target_x, obj->PanelY, spawn_extra, obj->ZCoord, spawn_params, obj,
                                                obj->DamageAndStaminaDamageCounterDisabler);

    fire.result_arg5->CurAction = CUR_ACTION_WAIT_ANIM;

    return fire.result_arg0;
}

/* battle_objectCountdownFireAttackTick_80C9CA2: inputs r2 r4 r5 lr; outputs r1 r5; r6 preserved */
Next battle_objectCountdownFireAttackTick_80C9CA2(void) {
    /* The original holds the object's damage word in r6 while the spawn routine runs,
     * and returns with the caller's r5 and r6. */
    u32 object = R5;
    u32 entry_r6 = R6;
    R6 = G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler;
    R1 = countdown_fire_attack_tick(R1, R2, R4, G(BattleObject, object));
    R5 = object;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectDestroyWhenAnimFrameDone_80C9CC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battle_objectDestroyWhenAnimFrameDone_80C9CC4(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battle_objectDestroyWhenAnimFrameDone_80C9CC4(
    BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

enum {
    ANIM_FRAME_DONE_FLAG = 0x80, /* frame attribute flag that triggers the destruction */
};

/* Destroy the object once its current animation frame has the done flag set.
 * Clears the object's collision region and switches it to CUR_STATE_DESTROY.
 * Returns the done flag mask if nothing was done, otherwise the result of
 * clearing the collision region. */
u32 destroy_when_anim_frame_done(BattleObject *object) {
    u32 result = ANIM_FRAME_DONE_FLAG;
    u32 frame_flags =
        call_sprite_getFrameParameters_battle_objectDestroyWhenAnimFrameDone_80C9CC4((ObjectHeader *)object);

    if ((frame_flags & ANIM_FRAME_DONE_FLAG) != 0) {
        result = call_object_clearCollisionRegion_battle_objectDestroyWhenAnimFrameDone_80C9CC4(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return result;
}

/* battle_objectDestroyWhenAnimFrameDone_80C9CC4(r5 = object) -> r1 */
Next battle_objectDestroyWhenAnimFrameDone_80C9CC4(void) {
    R1 = destroy_when_anim_frame_done(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnAndInitObject2F_80C9CDA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType3 calls its typed function spawn_type3 directly (C values, no guest registers) */
static inline BattleObject *call_object_spawnType3_sub_80C9CDA(u32 index, u32 x, u32 y, u32 z, u32 params) {
    return G(BattleObject, spawn_type3(index, x, y, z, params).object);
}

/* BasicBattleObjectInitialize result: the value the init call leaves behind */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                                   BattleObject *relatedObject, u32 damageCounterDisabler) {
    return basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

/* Battle object spawn helper (battle_spawnAndInitObject2F_80C9CDA).
 *
 * Spawns a battle object of spawn type 0x2F via object_spawnType3, passing the
 * caller's second to fifth values (r1-r4) through as spawn parameters. The
 * caller's sixth value (r5) is passed on to the init call and returned.
 *
 * If the spawn produced an object, the object is finished with
 * BasicBattleObjectInitialize. The first result is the caller's first argument
 * when no object was spawned, otherwise the init result. The second result is
 * the caller's second argument. The third is the caller's third argument when no
 * object was spawned, otherwise 0. The last is the caller's sixth value
 * unchanged.
 */

/* spawn type of the battle object this helper creates (ID with no name yet) */
enum { SPAWN_TYPE_BATTLE_OBJECT_2F = 0x2F };

SpawnInitResult spawn_and_initialize(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *arg5, u32 damage) {
    SpawnInitResult out;

    BattleObject *spawned = call_object_spawnType3_sub_80C9CDA(SPAWN_TYPE_BATTLE_OBJECT_2F, arg1, arg2, arg3, arg4);

    if (spawned == 0) {
        /* No object was spawned: skip initialization and keep the first and third arguments. */
        out.result_arg0 = arg0;
        out.result_arg2 = arg2;
    } else {
        u32 init = call_BasicBattleObjectInitialize(spawned, arg0, arg1, 0, arg5, damage);
        out.result_arg0 = init;
        out.result_arg2 = 0;
    }

    out.result_arg1 = arg1;
    out.result_arg5 = arg5;
    return out;
}

/* battle_spawnAndInitObject2F_80C9CDA: reads the arguments, runs the helper, writes results back */
Next battle_spawnAndInitObject2F_80C9CDA(void) {
    SpawnInitResult res = spawn_and_initialize(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = res.result_arg0;
    R2 = res.result_arg1;
    R3 = res.result_arg2;
    R5 = (u32)(uintptr_t)res.result_arg5;
    RETURN_TO_CALLER();
}
