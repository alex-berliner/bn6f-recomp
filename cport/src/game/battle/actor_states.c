/*
 * battle/actor_states.c
 * The states of enemies and navis outside an attack: appear, join, flinch, be moved, be deleted.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── RunSpawnAnimationMaybe_8016380 ── */
void run_phase_handler_battle_object_runPhaseHandler_8016396(BattleObject *object);
void dispatch_object_anim_phase_with_checked_index(BattleObject *object, u32 *step_result, u32 *checked_index);

/* Thumb address of the flash step handler, the step result the dispatcher starts from. */
#define SPAWN_FLASH_STEP_HANDLER_ADDRESS 0x8016521

/* Spawn animation step for a battle object. An actor that is not "uncounted" runs its normal
 * phase handler; an uncounted one runs the spawn-animation phase dispatcher instead.
 * checked_index is set from the last dispatch_object_anim_phase call; it stays as it is when there is none. */
static void run_spawn_animation(BattleObject *object, u32 *step_result, u32 *checked_index) {
    if (!object->AIDataPtr->IsUncountedActor) {
        run_phase_handler_battle_object_runPhaseHandler_8016396(object);
    } else {
        *step_result = SPAWN_FLASH_STEP_HANDLER_ADDRESS;
        dispatch_object_anim_phase_with_checked_index(object, step_result, checked_index);
    }
}

/* RunSpawnAnimationMaybe_8016380: thin adapter. */
Next RunSpawnAnimationMaybe_8016380(void) {
    u32 return_addr = LR;
    run_spawn_animation(G(BattleObject, R5), &R1, &R3);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_object_runPhaseHandler_8016396 ── */
void join_ally_update(BattleObject *obj, ObjectHeader *objAddr, u32 *flagMaskOut, u32 *blend_sprite_alpha_value);
u32 tick_hit_flash_alpha(BattleObject *obj, u32 object_addr, u32 carried_value, u32 *leftover_address);
IntroSetupResult battle_objectIntroEntryAndActedSetup(BattleObject *battleObj, u32 sideOrRequestBase,
                                                      u32 slotsLeftOrNewKind);

enum { /* CurPhase, a byte offset into off_80163A8 */
       ENTRANCE_JOIN = 0,
       ENTRANCE_APPEAR = 4,
       ENTRANCE_READY = 8
};

/* One frame of an object that enters the battle. */
void run_phase_handler_battle_object_runPhaseHandler_8016396(BattleObject *object) {
    u32 flag_mask, blend_value; /* not needed here */

    switch (object->CurPhase) {
    case ENTRANCE_JOIN:
        join_ally_update(object, (ObjectHeader *)object, &flag_mask, &blend_value);
        break;
    case ENTRANCE_APPEAR:
        tick_hit_flash_alpha(object, (uintptr_t)object, 0, &blend_value);
        break;
    case ENTRANCE_READY:
        battle_objectIntroEntryAndActedSetup(object, 0, 0);
        break;
    }
}

/* battle_object_runPhaseHandler_8016396(r5 = object) */
Next battle_object_runPhaseHandler_8016396(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_phase_handler_battle_object_runPhaseHandler_8016396(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_joinAlly_80163B4 ── */
UniqueAddResult list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(u32 listArg, u32 value);
u32 read_alliance_permission_flags(void);
u32 is_current_turn_battle_object(u32 object_handle, u32 turn_id);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpriteAlphaResult_sprite_setAlpha blend_sprite_alpha(u32 alpha_level, ObjectHeader *object);

enum {
    JOIN_PHASE_FRIENDLY = 8, /* phase of an object already on the player's side */
    JOIN_PHASE_APPEAR = 4,   /* phase entered when the ally joins */
    JOIN_APPEAR_TIMER_FRAMES = 2,
    JOIN_APPEAR_TIMER2_FRAMES = 0x10,
    ALLY_JOIN_SOUND = 0x94
};

/* Phase-update step for a battle object joining the player's side.
 * First entry: an object already on the player's side is made visible and put in the friendly phase;
 * any other object is added to the battle list and hidden.
 * Later entries: when permitted and it is this object's turn, play the join sound, start the timers,
 * reset the sprite alpha and advance the phase; otherwise keep the object hidden.
 * flagMaskOut receives the visibility flag mask on every path except the join, where it is left
 * as the callees leave it.
 * blend_sprite_alpha_value is set from the last blend_sprite_alpha call; it stays as it is when there is none. */
void join_ally_update(BattleObject *obj, ObjectHeader *objAddr, u32 *flagMaskOut, u32 *blend_sprite_alpha_value) {
    if (obj->PhaseInitialized == 0) {
        BattleState *battleState = eToolkit.BattleStatePtr;
        u8 playerSide = battleState->PlayerSide;

        if (obj->Alliance == playerSide) {
            obj->Flags |= OBJECT_FLAG_VISIBLE;
            obj->CurPhaseAndPhaseInitialized = JOIN_PHASE_FRIENDLY;
            *flagMaskOut = OBJECT_FLAG_VISIBLE;
            return;
        }
        list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(0, (uintptr_t)objAddr);
        /* PhaseInitialized once an opposing object is listed */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    } else if ((read_alliance_permission_flags() & 1) != 0) {
        u32 isCurrentTurn = is_current_turn_battle_object(0, (uintptr_t)objAddr);

        if (isCurrentTurn != 0) {
            play_sound_effect(ALLY_JOIN_SOUND, isCurrentTurn);
            obj->Timer = JOIN_APPEAR_TIMER_FRAMES;
            obj->Timer2 = JOIN_APPEAR_TIMER2_FRAMES;
            SpriteAlphaResult_sprite_setAlpha set_alpha = blend_sprite_alpha(0, objAddr);
            *blend_sprite_alpha_value = set_alpha.blendBlock;
            *flagMaskOut = set_alpha.firstTargets;
            obj->CurPhase = JOIN_PHASE_APPEAR;
            return;
        }
    }

    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    *flagMaskOut = OBJECT_FLAG_VISIBLE;
}

Next battleObject_joinAlly_80163B4(void) {
    join_ally_update(G(BattleObject, R5), G(ObjectHeader, R5), &R1, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_object_tickHitFlashAlpha_801641A ── */
MosaicRegs set_mosaic_size(u32 sizeX, u32 sizeY, ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha blend_sprite_alpha(u32 alpha_level, ObjectHeader *object);
SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
ClearMosaicResult clear_sprite_mosaic(ObjectHeader *header, u32 object_address);
CompactResult remove_from_next_list(u32 entry, u32 value);

enum {
    FLASH_ALPHA_BASE = 0x10,  /* sprite alpha level is this minus the flash frames left */
    REMOVE_LIST_ENTRY_ARG = 0 /* first argument of the "Next" list removal when the flash ends */
};

/* Per-tick update for a battle object. Decrements the frame timer; when
 * it elapses, plays the hit-flash (mosaic + alpha) for `Timer2` steps
 * and marks the object visible, then on expiry clears the flash effects,
 * removes the object from the "Next" list and advances to the vanish phase.
 * Returns the leftover value callers find after the tick (unchanged while the
 * timer is still running). The leftover address is only stored once the timer
 * has elapsed. */
u32 tick_hit_flash_alpha(BattleObject *obj, u32 object_addr, u32 carried_value, u32 *leftover_address) {
    if (--obj->Timer != 0) {
        return carried_value;
    }

    /* Frame timer elapsed: reload it and tick the flash duration. */
    obj->Timer = BATTLE_OBJECT_TIMER_BRIEF_WAIT;
    u32 frames_left = obj->Timer2 - 1;
    obj->Timer2 = frames_left;

    ObjectHeader *header = (ObjectHeader *)obj;

    if (frames_left == 0) {
        /* Flash done: clear the visual effects and leave the list. */
        disable_sprite_alpha(header, object_addr);
        clear_sprite_mosaic(header, object_addr);
        CompactResult removal = remove_from_next_list(REMOVE_LIST_ENTRY_ARG, object_addr);
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
        *leftover_address = removal.end_address;
        return removal.write_address;
    }

    /* Mid-flash step: the mosaic shrinks and the alpha level rises as the flash runs out. */
    MosaicRegs mosaic = set_mosaic_size(frames_left, frames_left, header);
    /* Stored before the alpha update, which may replace it. */
    *leftover_address = mosaic.render_info_address;
    *leftover_address = blend_sprite_alpha(FLASH_ALPHA_BASE - frames_left, header).blendBlock;
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    return OBJECT_FLAG_VISIBLE;
}

Next battle_object_tickHitFlashAlpha_801641A(void) {
    R1 = tick_hit_flash_alpha(G(BattleObject, R5), R5, R1, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_objectIntroEntryAndActedSetup_8016460 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_alliance_permission_flags(void);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    return read_alliance_permission_flags();
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_objectIntroEntryAndActedSetup_8016460(void) {
    return get_battle_mode();
}

StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);
typedef struct {
    u32 request_base;
    u32 value;
} call_sub_801DC7C_result;
/* generated wrapper: battle_statusListClaimSlot_801DC7C calls its typed function claim_status_slot directly (C values, no guest registers) */
static inline call_sub_801DC7C_result call_sub_801DC7C(u32 param0, u32 param1, BattleObject *object) {
    StatusSlotClaim result = claim_status_slot(param0, param1, object);
    return (call_sub_801DC7C_result){result.request_base, result.status.slots_left_or_new_kind};
}

/* battle_objectIntroEntryAndActedSetup_8016460 (0x08016460)
 * Gate on the state bit, then (unless the object is on the player's side in a
 * normal battle mode) claim a status list slot for this object, and mark it
 * as acted. */

enum {
    INTRO_NAME_ID_FIRST = 0x49,  /* first name ID that claims with nonzero arguments */
    INTRO_NAME_ID_LAST = 0x4E,   /* last such name ID */
    BATTLE_MODE_SPECIAL = 6,     /* mode in which the player's side claims a slot too */
    INTRO_CLAIM_SHIFT_X = -0x20, /* first claim argument for those name IDs */
    INTRO_CLAIM_SHIFT_Y = 3      /* second claim argument for those name IDs */
};

IntroSetupResult battle_objectIntroEntryAndActedSetup(BattleObject *battleObj, u32 sideOrRequestBase,
                                                      u32 slotsLeftOrNewKind) {
    IntroSetupResult res = {sideOrRequestBase, slotsLeftOrNewKind};

    /* Bit 1 of the state gates the whole setup. */
    u32 state = call_battle_getStateUnk5c_800139A();
    if (((state >> 1) & 1) == 0) {
        return res;
    }

    u32 mode = call_GetBattleMode_battle_objectIntroEntryAndActedSetup_8016460();
    bool claimSlot = true;

    if (mode != BATTLE_MODE_SPECIAL) {
        /* Normal battle: objects on the player's side skip the slot claim. */
        BattleState *battleState = eToolkit.BattleStatePtr;
        u8 playerSide = battleState->PlayerSide;
        u8 alliance = battleObj->Alliance;
        res.sideOrRequestBase = playerSide;
        if (alliance == playerSide) {
            claimSlot = false;
        }
    }

    if (claimSlot) {
        u32 shiftX = 0;
        u32 shiftY = 0;
        u16 nameId = battleObj->NameID;
        if (nameId >= INTRO_NAME_ID_FIRST && nameId <= INTRO_NAME_ID_LAST) {
            shiftX = INTRO_CLAIM_SHIFT_X;
            shiftY = INTRO_CLAIM_SHIFT_Y;
        }
        call_sub_801DC7C_result claim = call_sub_801DC7C(shiftX, shiftY, battleObj);
        res.sideOrRequestBase = claim.request_base;
        res.slotsLeftOrNewKind = claim.value;
    }

    /* Mark the object as acted and reset its phase. */
    battleObj->CurAction = 1;
    battleObj->CurPhaseAndPhaseInitialized = 0;
    return res;
}

/* Entry point: r5 = battle object, r10 = toolkit. r1 and r3 pass through unchanged
 * on paths that do not write them. */
Next battle_objectIntroEntryAndActedSetup_8016460(void) {
    IntroSetupResult out = battle_objectIntroEntryAndActedSetup(G(BattleObject, R5), R1, R3);
    R1 = out.sideOrRequestBase;
    R3 = out.slotsLeftOrNewKind;
    RETURN_TO_CALLER();
}

/* ── object_spawnAnimPhaseDispatch ── */
BurrowResult enter_burrowed_phase(BattleObject *obj);
SpawnAnimStepResult step_object_timers(BattleObject *obj, u32 flag_bits);
u32 reset_object_state_battle_resetObjectToIdle(BattleObject *obj, u32 *checked_index);

/* Spawn-animation phases, as byte offsets into the handler table. */
enum { SPAWN_PHASE_BURROWED = 0, SPAWN_PHASE_FLASH = 4, SPAWN_PHASE_RESET = 8 };

/* Code address (Thumb bit set) of the flash step's handler, object_spawnAnimFlashStep_8016520. */
enum { FLASH_STEP_HANDLER_ADDRESS = 0x08016521 };

/* Runs the spawn-animation step for the object's current phase.
 * The burrowed and reset steps store their result in *step_result; the flash step leaves it alone.
 * checked_index is set by the last of these calls: start_burrowed_phase, reset_object_to_idle; it stays as it is when there is none. */
void dispatch_object_anim_phase_with_checked_index(BattleObject *object, u32 *step_result, u32 *checked_index) {
    switch (object->CurPhase) {
    case SPAWN_PHASE_BURROWED:
        BurrowResult burrow_result = enter_burrowed_phase(object);
        *checked_index = burrow_result.spawn_z;
        *step_result = burrow_result.effect_flags;
        break;
    case SPAWN_PHASE_FLASH:
        SpawnAnimStepResult step_result_again = step_object_timers(object, *step_result);
        *checked_index = step_result_again.sprite_address;
        *step_result = step_result_again.flag_bits;
        break;
    case SPAWN_PHASE_RESET:
        *step_result = reset_object_state_battle_resetObjectToIdle(object, checked_index);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* The same for callers that do not need checked_index. */
void dispatch_object_anim_phase(BattleObject *object, u32 *step_result) {
    u32 checked_index = 0;
    dispatch_object_anim_phase_with_checked_index(object, step_result, &checked_index);
}

/* object_spawnAnimPhaseDispatch: 080164A0-080164C0 THUMB
 * inputs:  r5 = battle object
 * outputs: r1 r3 r5 r8 r9 r10 r11 r12 (left as the handler leaves them) */
Next object_spawnAnimPhaseDispatch(void) {
    u32 saved_r5 = R5;
    R1 = FLASH_STEP_HANDLER_ADDRESS; /* stays here unless the step changes it */
    dispatch_object_anim_phase_with_checked_index(G(BattleObject, R5), &R1, &R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_initBurrowedPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline u32 call_object_reservePanel_battle_initBurrowedPhase(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    return reserve_panel(panel_x, panel_y, object).panel_flags_or_reserver;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_initBurrowedPhase(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_initBurrowedPhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);

void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames);
/* generated wrapper: object_setInvulnerableTime calls its typed function set_invulnerable_time_object_setInvulnerableTime directly (C values, no guest registers) */
static inline void call_object_setInvulnerableTime_battle_initBurrowedPhase(u32 frames, BattleObject *obj) {
    set_invulnerable_time_object_setInvulnerableTime(obj, (u16)frames);
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Object-header flag bit that the burrow start clears on the object. */

#define PHASE_BURROWED     4      /* burrowed phase id (CurPhase and PhaseInitialized) */
#define SFX_BURROW_START   0x94   /* sound effect played when burrowing begins */
#define BURROW_TIMER_A     0x14   /* first phase timer (20) */
#define BURROW_TIMER_B     0x1E   /* second phase timer (30) */
#define SHADER_WHITE_FLASH 0x7FFF /* BGR555 white, sprite color shader */
#define INVULNERABLE_MAX   0xFFFF /* invulnerability duration, maximum */
#define EFFECT_KIND_BURROW 6      /* effect type passed to the spawner */

/* Puts battle object `obj` into the burrowed phase and spawns the burrow effect on it. */
BurrowResult enter_burrowed_phase(BattleObject *obj) {
    u32 panel_x, panel_y, spawn_x, spawn_y;
    u32 reserve;
    BattleObject *effect;
    BurrowResult result;

    /* Clear the burrow bit and make the future panel the current panel. */
    obj->Flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;
    panel_x = obj->PanelX;
    obj->FuturePanelX = panel_x;
    panel_y = obj->PanelY;
    obj->FuturePanelY = panel_y;

    /* Reserve the panel and clear the collision region. */
    reserve = call_object_reservePanel_battle_initBurrowedPhase(panel_x, panel_y, (ObjectHeader *)obj);
    call_object_clearCollisionRegion_battle_initBurrowedPhase(obj);

    obj->PhaseInitialized = PHASE_BURROWED;
    call_PlaySoundEffect_battle_initBurrowedPhase(SFX_BURROW_START, reserve);

    /* Set the phase timers, flash the sprite, and make the object invulnerable. */
    obj->Timer = BURROW_TIMER_A;
    obj->Timer2 = BURROW_TIMER_B;
    set_color_shader(SHADER_WHITE_FLASH, (ObjectHeader *)obj);
    call_object_setInvulnerableTime_battle_initBurrowedPhase(INVULNERABLE_MAX, obj);

    /* Spawn the burrow effect at the object's position and set its pause-update flag. */
    spawn_x = obj->XCoord;
    spawn_y = obj->YCoord;
    result.spawn_z = obj->ZCoord;
    effect = spawn_effect_object_0(spawn_x, spawn_y, result.spawn_z, EFFECT_KIND_BURROW);
    result.effect_flags = effect->Flags | OBJECT_FLAG_PAUSE_UPDATE;
    effect->Flags = result.effect_flags;

    obj->CurPhase = PHASE_BURROWED;
    return result;
}

/* Starts the burrowed phase for battle object `obj`; returns the burrow effect's flags. */
u32 start_burrowed_phase(BattleObject *obj) {
    return enter_burrowed_phase(obj).effect_flags;
}

Next battle_initBurrowedPhase(void) {
    u32 object = R5;
    BurrowResult result = enter_burrowed_phase(G(BattleObject, object));
    R1 = result.effect_flags;
    R3 = result.spawn_z;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_spawnAnimFlashStep_8016520 ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);

/* Battle object timers: a countdown fires a burst effect, then a second countdown
 * drives the color shader, and when that runs out the shader is cleared and the
 * object's phase becomes 8. */
enum {
    BURST_HEIGHT_OFFSET = 0x10 << 16, /* the effect appears this far above the object */
    BURST_EFFECT_PARAMS = 3,
    BURST_SOUND_EFFECT = 0x129,
    BURST_SOUND_PARAM = 4,
    SHADER_GREY_STEP = 0x421, /* one step in each of the three color channels */
    PHASE_AFTER_SHADER = 8
};

/* The object's position words, starting at its X member (layout as this function uses it). */
typedef struct {
    u32 X;
    u32 Y;
    u32 Z;
} SpawnAnimPosition;

/* Spawns the burst effect at the object's position, pauses its updates and plays
 * the burst sound. Returns the effect's new flags byte. */
static u32 spawn_burst_effect(BattleObject *obj) {
    const SpawnAnimPosition *position = (const SpawnAnimPosition *)&obj->X;
    BattleObject *effect =
        spawn_effect_object_0(position->X, position->Y, position->Z + BURST_HEIGHT_OFFSET, BURST_EFFECT_PARAMS);
    u8 effect_flags = effect->Flags | OBJECT_FLAG_PAUSE_UPDATE;
    effect->Flags = effect_flags;

    play_sound_effect(BURST_SOUND_EFFECT, BURST_SOUND_PARAM);
    return effect_flags;
}

/* Sets the color shader from the shader timer and makes the object visible. */
static SpawnAnimStepResult update_color_shader(BattleObject *obj) {
    u32 sprite_offset = set_color_shader(obj->Timer2 * SHADER_GREY_STEP, (ObjectHeader *)obj);

    u8 flags = obj->Flags | OBJECT_FLAG_VISIBLE;
    obj->Flags = flags;

    return (SpawnAnimStepResult){flags, OBJECT_FLAG_VISIBLE, (uintptr_t)obj + sprite_offset};
}

/* Clears the color shader and moves the object to its next phase. */
static SpawnAnimStepResult clear_color_shader(BattleObject *obj, u32 flag_bits) {
    ShaderSlot slot = zero_color_shader_slot((ObjectHeader *)obj, (uintptr_t)obj);
    obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_SHADER;
    return (SpawnAnimStepResult){PHASE_AFTER_SHADER, flag_bits, slot.sum};
}

SpawnAnimStepResult step_object_timers(BattleObject *obj, u32 flag_bits) {
    /* Stage 1: countdown to the burst effect. */
    if (obj->Timer != 0) {
        if (--obj->Timer != 0) {
            return update_color_shader(obj); /* stage 2 is skipped */
        }
        flag_bits = spawn_burst_effect(obj);
    }

    /* Stage 2: countdown of the shader timer. */
    if (--obj->Timer2 != 0) {
        return update_color_shader(obj);
    }
    return clear_color_shader(obj, flag_bits);
}

u32 update_object_timers(BattleObject *obj) {
    return step_object_timers(obj, 0).value;
}

/* object_spawnAnimFlashStep_8016520(r5 = object) -> r0, r1, r3 */
Next object_spawnAnimFlashStep_8016520(void) {
    u32 object = R5;
    SpawnAnimStepResult step = step_object_timers(G(BattleObject, R5), R1);
    R0 = step.value;
    R1 = step.flag_bits;
    R3 = step.sprite_address;
    R5 = object;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_resetObjectToIdle ── */
u32 get_battle_mode(void);
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);
void clear_invulnerable_time(BattleObject *object);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    /* In this battle mode every object being reset gets a status list entry. */
    BATTLE_MODE_LIST_ALL_OBJECTS = 6,
    IDLE_COLLISION_REGION = 1
};

/* Put a battle object back into its neutral standing state.
 * A status list slot is claimed when the battle mode lists all objects, or when the
 * object's alliance differs from the player side.
 * checked_index is set from the last remove_panel_reserve call. */
u32 reset_object_state_battle_resetObjectToIdle(BattleObject *obj, u32 *checked_index) {
    u32 result;
    bool needsSlotClaim = (get_battle_mode() == BATTLE_MODE_LIST_ALL_OBJECTS);

    if (!needsSlotClaim) {
        u8 playerSide = eToolkit.BattleStatePtr->PlayerSide;
        u8 alliance = obj->Alliance;
        needsSlotClaim = (alliance != playerSide);
    }
    if (needsSlotClaim) {
        status_list_add(0, 0, obj);
    }

    clear_invulnerable_time(obj);

    /* Release the reservation on the object's future panel. */
    {
        u8 futurePanelX = obj->FuturePanelX;
        u8 futurePanelY = obj->FuturePanelY;
        *checked_index = release_panel_reservation(futurePanelX, futurePanelY, (uintptr_t)obj).checkedIndex;
    }

    result = set_collision_region_object_setCollisionRegion(obj, IDLE_COLLISION_REGION);

    obj->CurAction = 1; /* action: idle */
    obj->CurPhaseAndPhaseInitialized = 0;
    return result;
}

/* Reset the object to idle and return its collision data pointer. */
u32 reset_object_to_idle(BattleObject *obj) {
    u32 checked_index = 0;
    return reset_object_state_battle_resetObjectToIdle(obj, &checked_index);
}

Next battle_resetObjectToIdle(void) {
    u32 result = reset_object_state_battle_resetObjectToIdle(G(BattleObject, R5), &R3);
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── battle_ResetObjectActionState_80165B8 ── */
/* Reset an object's current action to 8 (idle) and clear its phase and phase-initialized halfword. */
u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object) {
    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

Next battle_ResetObjectActionState_80165B8(void) {
    reset_object_action_state_battle_ResetObjectActionState_80165B8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateDispatchPhase_80165C2 ── */
DespawnFadeStep despawn_fade_step(u32 paletteValue, u32 spawnY, u32 spriteAddress, BattleObject *actor);
u32 object_read_flags(BattleObject *object);
void dispatch_defeat_phase(BattleObject *object, u32 carried_value, u32 *checked_battle_flag, u32 *remaining);
BattlePauseQuery query_battle_paused(void);
u32 teardown_battle_object(BattleObject *obj, u32 object_address, u32 *checked_battle_flag);

#define OBJECT_FLAG1_DEFEATED 0x40000000u

enum { /* CurPhase, a byte offset into off_80165F0 */
       REMOVAL_TEARDOWN = 0,
       REMOVAL_FADE_OUT = 4
};

/* One frame of an object that leaves the battle. The picture that the fade starts with gets its place from leftovers. */
void update_object_dispatch_phase(BattleObject *object, u32 leftover_y, u32 leftover_z) {
    u32 checked_flag; /* not needed here */

    if (object_read_flags(object) & OBJECT_FLAG1_DEFEATED) {
        dispatch_defeat_phase(object, 0, &checked_flag, &leftover_z);
        return;
    }
    if (query_battle_paused().paused) {
        return;
    }
    switch (object->CurPhase) {
    case REMOVAL_TEARDOWN:
        teardown_battle_object(object, (uintptr_t)object, &checked_flag);
        break;
    case REMOVAL_FADE_OUT:
        despawn_fade_step(0, leftover_y, leftover_z, object);
        break;
    }
}

/* battle_objectUpdateDispatchPhase_80165C2(r5 = object; r2, r3 = leftovers) */
Next battle_objectUpdateDispatchPhase_80165C2(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_object_dispatch_phase(G(BattleObject, R5), R2, R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_teardownObject_80165F8 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(BattleObject *battle_object);
void battle_resetCollisionState(BattleObject *battleObject);
SlotReleaseResult release_slot_by_value(u32 value);
void clear_AI_data_and_barrier(BattleObject *battleObject);
EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
u32 increment_collision_region(u32 index);
u32 clear_object_indexed_byte(u32 index);
u32 remove_actor_from_battle(BattleObject *battle_object);
DispatchDestroyResult dispatch_destroy_events_with_checked_battle_flag(BattleObject *dispatch_state,
                                                                       u32 *checked_battle_flag);

enum {
    ACTOR_TYPE_WITH_AI_SLOT = 0, /* only this actor type releases per-AI-index data */
    FIRST_HIGH_ENEMY_VERSION = 4 /* versions from here on clear a byte instead of counting */
};

/* Per-enemy record, layout as this function uses it. */

/* Tear down one battle object: clear its collision region and result, release its slot,
 * blank its chip and related object, clear AI and barrier, do the version-specific
 * AI-index cleanup, leave the battle if Param2 is 0, post the destroy events and move the
 * object to the teardown phase.
 * Returns the value left by the slot release, or by the byte clear when that runs.
 * checked_battle_flag is set by the last of these calls: clear_collision_region_object_clearCollisionRegion, dispatch_destroy_events. */
u32 teardown_battle_object(BattleObject *obj, u32 object_address, u32 *checked_battle_flag) {
    clear_collision_region_object_clearCollisionRegion(obj);
    *checked_battle_flag = 0;
    clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(obj);
    battle_resetCollisionState(obj);
    SlotReleaseResult release = release_slot_by_value(object_address);
    u32 leftover = release.remaining;

    obj->ChipsHeld = 0;
    obj->Chip = -1;
    obj->RelatedObject1Ptr = NULL;

    clear_AI_data_and_barrier(obj);

    u32 record_offset;
    EnemyActorRecord *record_address = get_enemy_info_GetVerActorTyAndAIIdx_80182B4(obj->NameID, &record_offset);
    /* the lookup only gives the record's address as a number; the table has no typed declaration */
    const EnemyActorRecord *record = record_address;

    if (record->actorType == ACTOR_TYPE_WITH_AI_SLOT) {
        if (record->version < FIRST_HIGH_ENEMY_VERSION) {
            increment_collision_region(record->aiIndex);
        } else {
            leftover = clear_object_indexed_byte(record->aiIndex);
        }
    }

    if (obj->Param2 == 0) {
        remove_actor_from_battle(obj);
    }

    dispatch_destroy_events_with_checked_battle_flag(obj, checked_battle_flag);
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    return leftover;
}

Next battle_teardownObject_80165F8(void) {
    u32 saved_r5 = R5;
    R3 = teardown_battle_object(G(BattleObject, R5), R5, &R1);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_fadeOutAndDespawnSelfActor_801664E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);

u32 bump_message_delay_and_reload_timer(void);

SpawnedBattleObject spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *parent, u32 *slot_addr);

void clear_alliance_target_slot_if_self(BattleObject *battle_object);

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

RemoveActorScan remove_alive_actor(u32 actor_id);

void battle_getObjectNameID(BattleObject *battleObject);

FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);

enum {
    TIME_STOP_BATTLE_FLAG_battle_fadeOutAndDespawnSelfActor_801664E =
        4,                              /* the battle flag bit that the time-stop check tests */
    FADE_FLASH_TIMER_BIT = 2,           /* the sprite flashes white while this timer bit is set */
    DESPAWN_CLEARED_OBJECT_FLAG = 0x02, /* object header flag dropped on despawn */
    ALIVE_LIST_SCANNED_SLOTS = 8        /* entries in the alive actor list */
};

/* One frame of the fade-out and despawn of a self-despawning actor. */
DespawnFadeStep despawn_fade_step(u32 paletteValue, u32 spawnY, u32 spriteAddress, BattleObject *actor) {
    DespawnFadeStep step = {paletteValue, spriteAddress};

    if (actor->PhaseInitialized == 0) {
        /* First frame of the fade: wait out time stop, then start the timer. */
        if (battle_time_stop_flag() != 0) {
            step.paletteValue = TIME_STOP_BATTLE_FLAG_battle_fadeOutAndDespawnSelfActor_801664E;
            return step;
        }

        u32 spawnX = bump_message_delay_and_reload_timer();
        AIData *aiData = actor->AIDataPtr;
        SpawnedBattleObject spawned = spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(
            spawnX, spawnY, spriteAddress, 0, actor, (u32 *)&aiData->SpawnedSourceObjectPtr);
        step.paletteValue = spawned.list_head_or_slot_map;
        step.spriteAddress = spawned.z_or_pool_end;

        actor->Timer = BATTLE_OBJECT_TIMER_SPAWN_DELAY; /* fade lasts 32 frames */
        actor->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count the fade timer down. Zero before this step means the fade is over. */
    u32 timerBefore = actor->Timer;
    u32 timer = timerBefore - 1;
    actor->Timer = timer;

    if (timerBefore != 0) {
        /* Still fading: flash white on some frames. */
        if ((timer & FADE_FLASH_TIMER_BIT) != 0) {
            FinalPaletteResult flash = force_white_palette_sprite_forceWhitePalette((ObjectHeader *)actor);
            step.paletteValue = flash.palette;
            step.spriteAddress = (uintptr_t)flash.sprite;
        }
        return step;
    }

    /* Fade is over: leave the battle and mark the actor for destruction. */
    clear_alliance_target_slot_if_self(actor);
    remove_panel_reserve(actor->FuturePanelX, actor->FuturePanelY, (uintptr_t)actor);
    remove_alive_actor((uintptr_t)actor);
    actor->AIDataPtr->SpawnedSourceObjectPtr = NULL;

    battle_getObjectNameID(actor);
    actor->Flags &= ~OBJECT_FLAG_VISIBLE;
    actor->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    step.paletteValue = DESPAWN_CLEARED_OBJECT_FLAG;
    step.spriteAddress = ALIVE_LIST_SCANNED_SLOTS;
    return step;
}

Next battle_fadeOutAndDespawnSelfActor_801664E(void) {
    u32 saved4 = R4;
    u32 saved7 = R7;
    DespawnFadeStep step = despawn_fade_step(R1, R2, R3, G(BattleObject, R5));
    R1 = step.paletteValue;
    R3 = step.spriteAddress;
    R4 = saved4;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_runAiDispatch_80166AE ── */
void dispatch_by_type_and_index(u32 arg_r4, BattleObject *arg_r5, u32 arg_r7, u32 arg_r8);

/* Run the AI routine that matches the battle object's actor type and AI index. */
void dispatch_ai_by_type_and_index(u32 ai_data, BattleObject *battle_object, u32 attack_vars, u32 collision_data) {
    dispatch_by_type_and_index(ai_data, battle_object, attack_vars, collision_data);
}

/* battle_runAiDispatch_80166AE(r4, r5, r7, r8, r10, lr): forwards everything to the AI dispatcher. */
Next battle_runAiDispatch_80166AE(void) {
    dispatch_ai_by_type_and_index(R4, G(BattleObject, R5), R7, R8);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchAIDispatchByType_80166B6 ── */
/* the handlers of off_80166C8 (typed functions, called directly) */
void arrive_at_future_panel(BattleObject *object);
u32 advance_future_panel_move(BattleObject *obj, u32 rowMagnitude);
/* battle_dispatchAIDispatchByType_80166B6: 080166B6-080166D0 THUMB, bn6f asm00_2.s:17955
 *
 * Calls the AI handler for this battle object's AI type. The handler table is
 * indexed by the AI type byte as a byte offset, as in the original's
 * `ldr r1, [r1, r0]`. The handler runs with r0 = AI type and r5 = battle
 * object, and its return ends this function.
 */

/* Selectors of off_80166C8 (a byte offset; the ROM words, in order: 0x080166d1, 0x08016731). */
enum {
    RUN_BATTLE_OBJECT_ARRIVE_AT_FUTURE_PANEL = 0,
    RUN_BATTLE_OBJECT_STEP_MOVE_TO_FUTURE_PANEL_8016730 = 4,
};

/* Looks up the handler for the battle object's AI type and calls it.
 * rowMagnitude is set from the last stepMoveToFuturePanel call; it stays as it is when there is none. */
void dispatch_ai_handler_by_type(BattleObject *battle_object, BattleObject *obj, u32 *rowMagnitude) {
    u32 ai_type = battle_object->AIType;
    switch (ai_type) {
    case RUN_BATTLE_OBJECT_ARRIVE_AT_FUTURE_PANEL:
        arrive_at_future_panel(battle_object);
        break;
    case RUN_BATTLE_OBJECT_STEP_MOVE_TO_FUTURE_PANEL_8016730:
        *rowMagnitude = advance_future_panel_move(obj, *rowMagnitude);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2001b5c0) */
        break;
    }
}

/* battle_dispatchAIDispatchByType_80166B6(r5 = battle object) */
Next battle_dispatchAIDispatchByType_80166B6(void) {
    u32 saved_r5 = R5;
    dispatch_ai_handler_by_type(G(BattleObject, R5), G(BattleObject, R5), &R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_objectArriveAtFuturePanel ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_collision_panels_to_current(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
ContactOffset get_contact_offset(BattleObject *obj);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

/* Flag bit 12 of the object's flag word, set on arrival and cleared when it settles. */
#define OBJECT_ARRIVAL_FLAG (1u << 12)

enum {
    PANEL_SHIFT_STEP_TIMER = 4, /* step timer of the move to the next future panel */
    AI_TYPE_PANEL_SHIFT = 4,    /* AI type while a panel shift carries the object on */
    CONTACT_STATE_IN_CONTACT = 3,
    CONTACT_FREEZE_FRAMES = 5 /* AI collision freeze after settling from contact */
};

/* The object has reached its future panel. If a panel shift is pending, reserve the
 * next panel and start moving there. Otherwise settle on the contact panel, freeze
 * the AI's collision timer if the object was in contact, and clear the arrival flag. */
void arrive_at_future_panel(BattleObject *object) {
    object_set_flag1(OBJECT_ARRIVAL_FLAG, object);
    object->PanelXY = object->FuturePanelXY;

    set_coordinates_from_panels(object);
    set_collision_panels_to_current(object);

    {
        u32 futureX = object->FuturePanelX;
        u32 futureY = object->FuturePanelY;
        remove_panel_reserve(futureX, futureY, (uintptr_t)object);
        ContactOffset contact = get_contact_offset(object);

        object->ContactPanelOffsetX = contact.x;
        object->ContactOffsetY = contact.y;
        object->PanelShiftCounter = contact.extra;

        if (contact.extra != 0) {
            /* Panel shift pending: the next future panel is the contact offset
             * added to the current panel. Values are not truncated before the call. */
            u32 nextX = contact.x + object->PanelX;
            u32 nextY = contact.y + object->PanelY;
            object->FuturePanelX = nextX;
            object->FuturePanelY = nextY;
            reserve_panel(nextX, nextY, (ObjectHeader *)object);

            object->MoveToFuturePanelStepTimer = PANEL_SHIFT_STEP_TIMER;
            object->AIType = AI_TYPE_PANEL_SHIFT;
            return;
        }
    }

    /* Settled on the contact panel. */
    if (object->ContactState == CONTACT_STATE_IN_CONTACT) {
        AIData *aiData = object->AIDataPtr;
        aiData->CollisionFreezeTimer = CONTACT_FREEZE_FRAMES;
    }
    object->ContactState = 0;
    clear_object_flags(OBJECT_ARRIVAL_FLAG, object);
}

/* battle_objectArriveAtFuturePanel: 080166D0 (r5 = object) */
Next battle_objectArriveAtFuturePanel(void) {
    u32 saved_r5 = R5;
    arrive_at_future_panel(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepMoveToFuturePanel_8016730 ── */
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
u32 object_read_flags(BattleObject *object);
u32 battle_dirFromDelta(s32 dx, s32 dy, bool flip);
ContactOffset get_contact_offset(BattleObject *obj);
PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check_panel_by_alliance(u32 panel_x, u32 panel_y,
                                                                                   u32 checked_index_in,
                                                                                   BattleObject *object);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
u32 set_collision_panels_to_current(BattleObject *object);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);

/* Sub-pixel movement per panel step (X = 0xA0000, Y = 0x60000). */
#define SUBPIXEL_X_PER_PANEL 0xA0000u
#define SUBPIXEL_Y_PER_PANEL 0x60000u

#define MOVE_COMPLETE_FLAG (1u << 12)

enum {
    SLIDING_PANEL_TYPE = 7,   /* panel that carries the object one panel further */
    SLIDE_IMMUNE_ELEMENT = 2, /* primary element that does not slide on it */
    ROAD_PANEL_TYPE_FIRST = 9,
    ROAD_PANEL_TYPE_LAST = 0xC,
    ROAD_IMMUNE_FLAGS = 0x24, /* object flags tested on a road panel */
    MOVE_STEP_FRAMES = 4,     /* walk timer for the next panel */
    CONTACT_FREEZE_FRAMES_battleObject_stepMoveToFuturePanel_8016730 = 5,
    CONTACT_STATE_RESOLVED = 3
};

/* Walk one sub-pixel frame and refresh the panel and collision position.
 * Returns the row magnitude from the panel update (passed through if the update leaves it). */
static u32 step_subpixel(BattleObject *obj, u32 rowMagnitude) {
    s32 dx = (s8)obj->ContactPanelOffsetX;
    s32 dy;

    obj->XCoord += SUBPIXEL_X_PER_PANEL * dx;
    dy = (s8)obj->ContactOffsetY;
    obj->YCoord += SUBPIXEL_Y_PER_PANEL * dy;
    update_object_panels_with_row_magnitude(obj, &rowMagnitude);
    set_collision_panels_to_current(obj);
    return rowMagnitude;
}

/* Finalize the move: face the movement direction, reset AI and contact state,
 * clear the move-complete flag. Returns the direction. */
static u32 finish_move(BattleObject *obj) {
    s32 dx = (s8)obj->ContactPanelOffsetX;
    s32 dy = (s8)obj->ContactOffsetY;
    u32 direction = battle_dirFromDelta(dx, dy, obj->Alliance);

    obj->CollisionDataPtr->Direction = direction;
    obj->AIType = 0;
    clear_object_flags(MOVE_COMPLETE_FLAG, obj);
    obj->ContactState = 0;
    set_collision_panels_to_current(obj);
    return direction;
}

/* Spend one shift and chain to the next panel, reserving it.
 * Finalizes the move if no shifts are left or the next panel is not usable.
 * Returns the index of the reservation's panel lookup, or the final direction. */
static u32 shift_to_next_panel(BattleObject *obj, u32 checkedIndex) {
    s32 shiftsLeft = obj->PanelShiftCounter - 1;
    u32 nextX;
    u32 nextY;
    PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check;

    obj->PanelShiftCounter = shiftsLeft;
    if (shiftsLeft <= 0) {
        return finish_move(obj);
    }

    nextX = (s8)obj->ContactPanelOffsetX;
    nextX += obj->FuturePanelX;
    nextY = (s8)obj->ContactOffsetY;
    nextY += obj->FuturePanelY;

    check = check_panel_by_alliance(nextX, nextY, checkedIndex, obj);
    if (check.flag_a + check.flag_b == 0) {
        return finish_move(obj);
    }

    obj->MoveToFuturePanelStepTimer = MOVE_STEP_FRAMES;
    obj->FuturePanelX = nextX;
    obj->FuturePanelY = nextY;
    return reserve_panel_with_lookup(nextX, nextY, (ObjectHeader *)obj).checkedIndex;
}

/* One frame of the staged move to the future panel.
 * Returns the last panel row magnitude, lookup index or direction computed. */
u32 advance_future_panel_move(BattleObject *obj, u32 rowMagnitude) {
    s32 timer = obj->MoveToFuturePanelStepTimer - 1;
    PanelDataLookup lookup;
    u32 panelType;
    u32 direction;
    ContactOffset offset;
    s32 dx;
    s32 dy;

    obj->MoveToFuturePanelStepTimer = timer;

    /* Still walking. */
    if (timer > 0) {
        return step_subpixel(obj, rowMagnitude);
    }

    /* Arrived: drop the old reservation and snap to the panel. */
    release_panel_reservation(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);
    obj->PanelXY = obj->FuturePanelXY;
    set_coordinates_from_panels(obj);

    lookup = panel_data_lookup(obj->FuturePanelX, obj->FuturePanelY);
    panelType = lookup.panelData->Type;

    /* Sliding panel: grant one extra shift. */
    if (panelType == SLIDING_PANEL_TYPE && obj->CollisionDataPtr->PrimaryElement != SLIDE_IMMUNE_ELEMENT) {
        obj->PanelShiftCounter++;
        return shift_to_next_panel(obj, lookup.checkedIndex);
    }

    if (panelType < ROAD_PANEL_TYPE_FIRST || panelType > ROAD_PANEL_TYPE_LAST) {
        return shift_to_next_panel(obj, lookup.checkedIndex);
    }

    if (object_read_flags(obj) & ROAD_IMMUNE_FLAGS) {
        return shift_to_next_panel(obj, lookup.checkedIndex);
    }

    /* Road panel already resolved: freeze collision, then finalize. */
    if (obj->ContactState == CONTACT_STATE_RESOLVED) {
        obj->AIDataPtr->CollisionFreezeTimer = CONTACT_FREEZE_FRAMES_battleObject_stepMoveToFuturePanel_8016730;
        return finish_move(obj);
    }

    /* First time on the road panel: face the movement direction and resolve the road's offset. */
    dx = (s8)obj->ContactPanelOffsetX;
    dy = (s8)obj->ContactOffsetY;
    direction = battle_dirFromDelta(dx, dy, obj->Alliance);
    obj->CollisionDataPtr->Direction = direction;
    obj->ContactState = CONTACT_STATE_RESOLVED;

    offset = get_contact_offset(obj);
    obj->ContactPanelOffsetX = offset.x;
    obj->ContactOffsetY = offset.y;

    if (offset.extra == 0) {
        return finish_move(obj);
    }

    obj->PanelShiftCounter++;
    return shift_to_next_panel(obj, direction);
}

/* One frame of the staged move to the future panel, for callers that only need its effects. */
void stepMoveToFuturePanel(BattleObject *obj) {
    advance_future_panel_move(obj, 0);
}

/* battleObject_stepMoveToFuturePanel_8016730 – thin adapter. */
Next battleObject_stepMoveToFuturePanel_8016730(void) {
    u32 object = R5;
    R3 = advance_future_panel_move(G(BattleObject, object), R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_getDirFromDelta ── */
/* Direction codes returned by battle_dirFromDelta, named by the delta they describe. */
enum {
    DIR_POS_Y = 2, /* dx == 0 and dy > 0 */
    DIR_NEG_Y = 1, /* dx == 0 and dy < 0 */
    DIR_NONE = 5,  /* dx == 0 and dy == 0 */
    DIR_NEG_X = 3, /* dx < 0 */
    DIR_POS_X = 4, /* dx > 0 */
};

/* Direction index from a signed delta pair. dx (r0) is negated first when flip (r2) is nonzero.
 * Returns DIR_POS_X if dx > 0, DIR_NEG_X if dx < 0, and when dx == 0: DIR_NONE if dy == 0,
 * DIR_NEG_Y if dy < 0, else DIR_POS_Y. */
u32 battle_dirFromDelta(s32 dx, s32 dy, bool flip) {
    if (flip) {
        dx = 0u - dx;
    }
    if (dx > 0) {
        return DIR_POS_X;
    }
    if (dx < 0) {
        return DIR_NEG_X;
    }
    if (dy == 0) {
        return DIR_NONE;
    }
    if (dy < 0) {
        return DIR_NEG_Y;
    }
    return DIR_POS_Y;
}

/* battle_getDirFromDelta(r0 = dx, r1 = dy, r2 = flip) -> r0, r3 = direction */
Next battle_getDirFromDelta(void) {
    R0 = battle_dirFromDelta((s32)R0, (s32)R1, R2 != 0);
    R3 = R0;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateColorShader_8016860 ── */
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
u32 object_read_flags(BattleObject *object);
u32 get_battle_mode(void);
u32 battle_get_chip_use_frame_counter(void);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);

enum {
    NAVI_FORM_STAT = 0x2C, /* offset in the navi stats */
    FIRST_FORM_WITHOUT_PULSE = 0x17,
    LAST_FORM_WITHOUT_PULSE = 0x18,
    ACTION_WITHOUT_PULSE = 0x56,
    OBJECT_FLAG_PULSES = 8,
    PULSE_FRAMES = 32,
    PULSE_COLOR_SHIFT = 5, /* moves the brightness from red to green */
    BATTLE_MODE_RED_PULSE = 1
};

/* Pulse the object's sprite colour, one step of the brightness table per frame, while its
 * flag asks for it. Two navi forms, and an object without an action, never pulse. */
void pulse_object_color_shader(BattleObject *obj) {
    u32 form = read_alliance_navi_stat(obj, NAVI_FORM_STAT).value;
    if (form >= FIRST_FORM_WITHOUT_PULSE && form <= LAST_FORM_WITHOUT_PULSE) {
        return;
    }
    if (obj->CurAction == 0 || obj->CurAction == ACTION_WITHOUT_PULSE) {
        return;
    }
    if ((object_read_flags(obj) & OBJECT_FLAG_PULSES) == 0) {
        return;
    }

    u32 shift = get_battle_mode() == BATTLE_MODE_RED_PULSE ? 0 : PULSE_COLOR_SHIFT;
    u32 brightness = byte_80168A8[battle_get_chip_use_frame_counter() % PULSE_FRAMES];
    set_color_shader(brightness << shift, (ObjectHeader *)obj);
}

/* battleObject_updateColorShader_8016860(r5 = battle object) */
Next battleObject_updateColorShader_8016860(void) {
    pulse_object_color_shader(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyStatusSpriteTint_80168C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_applyStatusSpriteTint_80168C8(BattleObject *object) {
    return object_read_flags(object);
}

u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    return battle_get_chip_use_frame_counter();
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* Status-tint flag: bit 11 of the object's flags (0x08 << 8). */
#define STATUS_TINT_FLAG 0x800u

/* Bit of the battle state value that selects the tint colour; it doubles as the
 * byte offset into the two-entry halfword colour table. */
#define TINT_COLOUR_SELECT_BIT 2u

/* Tints the sprite with the status colour when the object has the status-tint flag set.
 * Returns the object, which the entry point hands back to its caller. */
u32 tint_sprite_for_status(BattleObject *object) {
    if ((call_object_getFlag_battle_applyStatusSpriteTint_80168C8(object) & STATUS_TINT_FLAG) == 0) {
        return (uintptr_t)object;
    }

    u32 colour_offset = call_battle_getStateUnk40_800A704() & TINT_COLOUR_SELECT_BIT;
    u32 colour = dword_80168EC[colour_offset /
                               sizeof(*dword_80168EC)]; /* no struct or typed array for the status tint colour table */

    call_sprite_setColorShader(colour, (ObjectHeader *)object);
    return (uintptr_t)object;
}

/* battle_applyStatusSpriteTint_80168C8(r5 = object); leaves the object in r5. */
Next battle_applyStatusSpriteTint_80168C8(void) {
    R5 = tint_sprite_for_status(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_applyTintIfFlag16_80168F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_applyTintIfFlag16_80168F0(BattleObject *object) {
    return object_read_flags(object);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_object_applyTintIfFlag16_80168F0(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* object_getFlag returns a flag word; bit 16 selects the tint. */
#define OBJECT_FLAG_TINT (1u << 16)

/* Fixed palette color shader used for the tint. */
#define TINT_SHADER_ID 0x7E94

/* Apply the tint shader to the object's sprites if its bit-16 flag is set.
 * Returns the object, which the caller keeps using. */
u32 apply_tint_if_flag16(BattleObject *object) {
    u32 flags = call_object_getFlag_object_applyTintIfFlag16_80168F0(object);
    if (flags & OBJECT_FLAG_TINT) {
        call_sprite_setColorShader_object_applyTintIfFlag16_80168F0(TINT_SHADER_ID, (ObjectHeader *)object);
    }
    return (uintptr_t)object;
}

/* object_applyTintIfFlag16_80168F0(r5 = object) -> r5 = object */
Next object_applyTintIfFlag16_80168F0(void) {
    R5 = apply_tint_if_flag16(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyStateSpriteColorShader_801690A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_applyStateSpriteColorShader_801690A(BattleObject *object) {
    return object_read_flags(object);
}

u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_applyStateSpriteColorShader_801690A(void) {
    return battle_get_chip_use_frame_counter();
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_battle_applyStateSpriteColorShader_801690A(u32 color_shader,
                                                                                         ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* battle_applyStateSpriteColorShader_801690A: 0801690A-08016934 THUMB, bn6f asm00_2.s:18287
 *
 * If the object's shader flag (bit 0x4000) is set, pick a color-shader value from a
 * two-entry table using one bit of the battle state, then apply it to the sprite.
 */
#define OBJECT_SHADER_FLAG 0x4000u

enum {
    /* Battle state bit that picks the shader. It doubles as the byte offset into the halfword table. */
    STATE_SHADER_SELECT_BIT = 2
};

/* Returns the battle object, which the caller keeps using. */
u32 apply_state_sprite_color_shader(BattleObject *battle_object) {
    /* Only objects with the shader flag set are recolored. */
    if (call_object_getFlag_battle_applyStateSpriteColorShader_801690A(battle_object) & OBJECT_SHADER_FLAG) {
        u32 table_offset =
            call_battle_getStateUnk40_800A704_battle_applyStateSpriteColorShader_801690A() & STATE_SHADER_SELECT_BIT;
        u32 shader_value = word_8016930[table_offset / sizeof(*word_8016930)];

        call_sprite_setColorShader_battle_applyStateSpriteColorShader_801690A(shader_value,
                                                                              (ObjectHeader *)battle_object);
    }
    return (uintptr_t)battle_object;
}

/* battle_applyStateSpriteColorShader_801690A(r5 = object, r10 = toolkit) */
Next battle_applyStateSpriteColorShader_801690A(void) {
    R5 = apply_state_sprite_color_shader(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── blindVisualHandledHere_8016934 ── */
u32 battle_time_stop_flag(void);
u32 object_read_flags(BattleObject *object);
FindPlayerResult find_player_actor(u32 alliance);
void run_selected_routines(u32 mask);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

enum {
    SHOWN_IN_ANY_CASE = 0x100,  /* object flag: the rules below do not hide the object */
    FLASHING = 0x202,           /* object flags of the two kinds of flashing invincibility */
    FLASH_HIDDEN_FRAMES = 2,    /* bit of the timer: two frames shown, two hidden */
    BLINDED = 0x2000,           /* object flag */
    BLIND_OVERLAY_ROUTINES = 5, /* the two interface routines that a blinded player goes without */
    ACTOR_TYPE_OF_PLAYER = 2
};

/* Show or hide the object in this frame: a flashing one blinks, and a player who is blinded does not see the other
 * side's objects. The player's own object switches the interface for it. */
void blind_visual_handled_here(BattleObject *obj) {
    if (!battle_time_stop_flag()) {
        obj->Flags |= OBJECT_FLAG_VISIBLE;
    }
    u32 flags = object_read_flags(obj);
    if (flags & SHOWN_IN_ANY_CASE) {
        return;
    }
    if ((flags & FLASHING) && (obj->CollisionDataPtr->FlashingInvisTimer & FLASH_HIDDEN_FRAMES)) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    }
    if (eToolkit.BattleStatePtr->PlayerSide != obj->Alliance) {
        BattleObject *player = find_player_actor(obj->Alliance ^ 1).actor;
        if (player != NULL && (object_read_flags(player) & BLINDED)) {
            obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        }
        return;
    }
    if (obj->CurAction != 0 && obj->AIDataPtr->ActorType == ACTOR_TYPE_OF_PLAYER) {
        run_selected_routines(BLIND_OVERLAY_ROUTINES);
        if (object_read_flags(obj) & BLINDED) {
            run_update_handlers_dispatch_801DACC(BLIND_OVERLAY_ROUTINES, false);
        }
    }
}

Next blindVisualHandledHere_8016934(void) {
    u32 object = R5;
    blind_visual_handled_here(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── handleRenderBlindForSpecificObjectsMaybe_80169BE ── */
u32 battle_time_stop_flag(void);

u32 object_read_flags(BattleObject *object);

PlayerSearch search_player_actor(u32 alliance, u32 version);
void run_selected_routines(u32 mask);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

/* handleRenderBlindForSpecificObjectsMaybe_80169BE: 080169BE-08016A38 THUMB.
 * Flags: the adapter sets C and V with a CMP whose operands give them, then sets N and Z
 * with a flag-only update. That update leaves C and V alone, as TST and MOVS do. */

#define OBJ_STATE_BLIND_BIT   0x2000u     /* object flag tested by this function */
#define ACTOR_TYPE_SPECIAL    2u          /* AI actor type this function checks */
#define BLIND_DISPATCH_ARG    5u          /* routine/update mask for both dispatch calls */
#define LARGEST_POSITIVE_WORD 0x7FFFFFFFu /* compare operand that produces signed overflow */
#define ALL_ONES_WORD         0xFFFFFFFFu

/* The path ends with a compare: N, Z, C and V are those of left - right. */
static RenderBlindResult compare_result(u32 value, u32 detail, BattleObject *obj, u32 left, u32 right) {
    RenderBlindResult res;
    res.action_type_or_flags = value;
    res.alliance_or_blind_flag = detail;
    res.object = obj;
    res.cmpA = left;
    res.cmpB = right;
    res.nzValue = left - right;
    return res;
}

/* The path ends with a bit test: C and V are those of left - right, N and Z those of tested. */
static RenderBlindResult tested_result(u32 value, u32 detail, BattleObject *obj, u32 left, u32 right, u32 tested) {
    RenderBlindResult res = compare_result(value, detail, obj, left, right);
    res.nzValue = tested;
    return res;
}

/* The object is on the same side as the player: react to its current action. */
static RenderBlindResult same_side_result(BattleObject *obj, u32 alliance) {
    u32 curAction = obj->CurAction;
    u32 actorType;
    u32 flags;
    DispatchResult_dispatch_801DACC handlers;
    u32 seed;
    u32 addend;
    u32 sum;
    bool carry;
    bool overflow;

    if (curAction == 0) {
        return compare_result(curAction, alliance, obj, curAction, 0);
    }

    actorType = obj->AIDataPtr->ActorType;
    if (actorType != ACTOR_TYPE_SPECIAL) {
        return compare_result(actorType, alliance, obj, actorType, ACTOR_TYPE_SPECIAL);
    }

    /* The scene setup routines end with carry and overflow clear (0 - 1 gives the same). */
    run_selected_routines(BLIND_DISPATCH_ARG);
    flags = object_read_flags(obj);
    if ((flags & OBJ_STATE_BLIND_BIT) == 0) {
        return tested_result(flags, OBJ_STATE_BLIND_BIT, obj, 0, 1, flags & OBJ_STATE_BLIND_BIT);
    }

    handlers = run_update_handlers_dispatch_801DACC(BLIND_DISPATCH_ARG, false);

    /* The last handler ends with the request record in hand. The final flags are those of adding the low bit of the seed to the seed. */
    seed = handlers.overflow_seed;
    addend = seed & 1;
    sum = seed + addend;
    carry = sum < seed;
    overflow = ((~(seed ^ addend) & (seed ^ sum)) >> 31) != 0;

    if (carry) {
        return tested_result(handlers.last_value, (uintptr_t)&eStruct2035280, obj, 0, 0, sum);
    }
    if (overflow) {
        return tested_result(handlers.last_value, (uintptr_t)&eStruct2035280, obj, LARGEST_POSITIVE_WORD, ALL_ONES_WORD,
                             sum);
    }
    return tested_result(handlers.last_value, (uintptr_t)&eStruct2035280, obj, 0, 1, sum);
}

/* The object is on the other side: look up the player of the opposite alliance. */
static RenderBlindResult other_side_result(BattleObject *obj, u32 alliance) {
    PlayerSearch search = search_player_actor(alliance ^ 1u, 0);
    FindPlayerResult found = search.found;
    u32 flags;
    u32 cleared;

    /* No such player: report the second value as the lookup left it. */
    if (found.actor == NULL) {
        return tested_result(0, search.side_bytes_or_ai_index, obj, found.flags_lhs, found.flags_rhs, 0);
    }

    flags = object_read_flags(found.actor);
    if ((flags & OBJ_STATE_BLIND_BIT) == 0) {
        return tested_result(flags, OBJ_STATE_BLIND_BIT, obj, found.flags_lhs, found.flags_rhs,
                             flags & OBJ_STATE_BLIND_BIT);
    }

    /* Clear the blind bit on the object itself. */
    cleared = obj->Flags & ~OBJECT_FLAG_VISIBLE;
    obj->Flags = cleared;
    return tested_result(cleared, OBJECT_FLAG_VISIBLE, obj, found.flags_lhs, found.flags_rhs, cleared);
}

/* Update the blind bit of an object according to time stop and the side it is on. */
static RenderBlindResult update_blind_for_object(BattleObject *obj) {
    BattleState *battleState;
    u32 playerSide;
    u32 alliance;

    /* Set the blind bit when the time-stop check reports no time stop. */
    if (battle_time_stop_flag() == 0) {
        obj->Flags |= OBJECT_FLAG_VISIBLE;
    }

    battleState = eToolkit.BattleStatePtr;
    playerSide = battleState->PlayerSide;
    alliance = obj->Alliance;
    if (playerSide == alliance) {
        return same_side_result(obj, alliance);
    }
    return other_side_result(obj, alliance);
}

RenderBlindResult render_blind_for_object(BattleObject *obj_addr) {
    return update_blind_for_object(obj_addr);
}

Next handleRenderBlindForSpecificObjectsMaybe_80169BE(void) {
    RenderBlindResult res = update_blind_for_object(G(BattleObject, R5));
    R0 = res.action_type_or_flags;
    R1 = res.alliance_or_blind_flag;
    R5 = (u32)(uintptr_t)res.object;
    SET_FLAGS_CMP(res.cmpA, res.cmpB); /* final C and V */
    SET_FLAGS_NZ(res.nzValue);         /* final N and Z; keeps C and V */
    RETURN_TO_CALLER();
}

/* ── battle_applyFormColorCyclingShader ── */
u32 battle_get_chip_use_frame_counter(void);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);

/* Length of each form's colour cycle, in halfword shader colours. */
#define FORM_SHADER_CYCLE_LENGTH 26
/* The one form that uses its own colour cycle (byte_8016A9C). */
#define FORM_WITH_ALTERNATE_CYCLE 0x18

/* Tint the sprite with the current step of its form's colour cycle. */
FormColorCycleResult apply_form_color_cycle(u32 form, ObjectHeader *header) {
    const u16 *color_table = byte_8016A68;
    if (form == FORM_WITH_ALTERNATE_CYCLE) {
        color_table = byte_8016A9C;
    }

    s32 counter = battle_get_chip_use_frame_counter();
    s32 step = counter % FORM_SHADER_CYCLE_LENGTH;

    FormColorCycleResult result;
    result.color_offset = step * sizeof(u16);
    result.color = color_table[step];
    result.sprite_offset = set_color_shader(result.color, header);
    return result;
}

/* battle_applyFormColorCyclingShader(r0 = form, r5 = object) */
Next battle_applyFormColorCyclingShader(void) {
    FormColorCycleResult result = apply_form_color_cycle(R0, G(ObjectHeader, R5));
    R0 = result.color;
    R1 = result.color_offset;
    R3 = R5 + result.sprite_offset;
    RETURN_TO_CALLER();
}

/* ── battle_cycleSpritePalette ── */
/*
 * battle_cycleSpritePalette: Each frame, picks one of 26 palette slots from a cycle table and applies it to the
 * current object's sprite, producing a palette-cycling animation driven by the battle-state counter.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08016AD0-08016B02
 * THUMB, bn6f asm00_2.s:19028). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_cycleSpritePalette_typed) */
static Next L_battle_cycleSpritePalette(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 08016AD0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08016AD2: bl battle_getStateUnk40_800A704 */
    {
        SYNC_SNAP(R1) LR = (u32)0x8016AD6 | 1u;
        CALL_LEAF(battle_getStateUnk40_800A704, 0x8016AD6);
        SYNC_CHECK(0x8016AD6, R1);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8016AD6);
    }
    /* 08016AD6: mov r1, #0x1a // (battleObject_initAndRunAI_8016B02 - 0x8016ae8) */
    r1 = (A_battleObject_initAndRunAI_8016B02 - 0x8016AE8);
    /* 08016AD8: svc 6 */
    SWI(6);
    /* 08016ADA: ldr r0, off_8016AE4 // =off_8016AE8 */
    r0 = A_off_8016AE8;
    /* 08016ADC: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 08016ADE: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1) LR = (u32)0x8016AE2 | 1u;
        CALL_LEAF(sprite_setPalette, 0x8016AE2);
        SYNC_CHECK(0x8016AE2, R1);
        lr = LR;
        RET_ASSERT(0x8016AE2);
    }
    /* 08016AE2: pop {pc} */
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
static void battle_cycleSpritePalette_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_cycleSpritePalette);
    LR = return_address;
}

/*
 * battle_cycleSpritePalette(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_cycleSpritePalette(void) {
    battle_cycleSpritePalette_typed(R5);
    return DONE;
}

/* ── battleObject_initAndRunAI_8016B02 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void battle_resetCollisionState(BattleObject *battleObject);
/* generated wrapper: battle_resetCollisionState_80101C4 calls its typed function battle_resetCollisionState directly (C values, no guest registers) */
static inline void call_battle_resetCollisionState_80101C4_battleObject_initAndRunAI_8016B02(
    BattleObject *battleObject) {
    battle_resetCollisionState(battleObject);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_initAndRunAI_8016B02(BattleObject *object) {
    return object_read_flags(object);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
void dispatch_actor_ai_by_type_and_ai_idx(u32 actor_r4, BattleObject *actor_r5, u32 actor_r7, u32 actor_r8);

/* battleObject_initAndRunAI_8016B02, 08016B02-08016B36 THUMB (bn6f asm00_2.s:18518).
 * Runs the object's AI once after it is first initialized, then promotes the pending
 * state action unless the gate bit is still set. */

#define OBJECT_CLEAR_FLAG_MASK 0x100000u  /* flag cleared on first init */
#define OBJECT_FLAG_GATE_BIT   (1u << 11) /* while set, the pending action waits */

AiInitResult battleObject_initAndRunAI(BattleObject *obj, u32 aiData, u32 attackVars, u32 collisionData) {
    AiInitResult res;

    res.objectAddr = obj;

    /* First call for this object: clear its flag, run its AI dispatch, reset collision. */
    if (obj->PhaseInitialized == 0) {
        clear_object_flags(OBJECT_CLEAR_FLAG_MASK, obj);
        dispatch_actor_ai_by_type_and_ai_idx(aiData, obj, attackVars, collisionData);
        call_battle_resetCollisionState_80101C4_battleObject_initAndRunAI_8016B02(obj);
        obj->RelatedObject1Ptr = NULL;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    res.returnValue = call_object_getFlag_battleObject_initAndRunAI_8016B02(obj);
    res.flagTest = res.returnValue & OBJECT_FLAG_GATE_BIT;

    /* Gate bit set: leave the pending action where it is. */
    if (res.flagTest != 0) {
        return res;
    }

    /* Gate clear: promote the pending action to the current one and clear the pending slot. */
    {
        u32 pendingAction = obj->PendingStateAction;
        obj->CurStateActionPhaseAndPhaseInitialized = pendingAction;
    }
    obj->PendingStateAction = 0;
    res.returnValue = 0;
    return res;
}

/* Thin adapter. */
Next battleObject_initAndRunAI_8016B02(void) {
    AiInitResult res = battleObject_initAndRunAI(G(BattleObject, R5), R4, R7, R8);
    R1 = OBJECT_FLAG_GATE_BIT;
    R5 = (u32)(uintptr_t)res.objectAddr;
    RETURN_TO_CALLER();
}

/* ── battle_objectStatePendingCommit ── */
enum {
    PENDING_COMMIT_CLEARED_FLAG = 0x100000, /* object flag cleared on first entry into the pending-commit phase */
    PENDING_COMMIT_HOLD_FLAG = 0x10000,     /* while this object flag is set, the pending state is not committed yet */
    PENDING_COMMIT_SOUND = 0x118,           /* sound effect played on first entry */
};

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
void dispatch_actor_ai_handler(u32 r4Arg, BattleObject *battleObject, u32 r7Arg, u32 r8Arg);
void battle_resetCollisionState(BattleObject *battleObject);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 object_read_flags(BattleObject *object);

/* On first entry: reset the object's collision, drop its related object and play a sound.
 * Then, unless the hold flag is set, make the pending state/action the current one. */
PendingCommitResult commit_pending_state(u32 ai_data, BattleObject *object, u32 ai_state, u32 collision_data,
                                         bool overflow) {
    PendingCommitResult result;
    result.overflow = overflow;

    if (object->PhaseInitialized == 0) {
        clear_object_flags(PENDING_COMMIT_CLEARED_FLAG, object);
        dispatch_actor_ai_handler(ai_data, object, ai_state, collision_data);
        battle_resetCollisionState(object);
        u32 reset_flags = object_read_flags(object);
        object->RelatedObject1Ptr = NULL;
        SoundQueueFlags sound = play_sound_effect(PENDING_COMMIT_SOUND, reset_flags);
        u32 sum = sound.lhs + sound.rhs;
        result.overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.object_flags = object_read_flags(object);
    if (result.object_flags & PENDING_COMMIT_HOLD_FLAG) {
        return result;
    }

    object->CurStateActionPhaseAndPhaseInitialized = object->PendingStateAction;
    object->PendingStateAction = 0;
    result.object_flags = 0;
    return result;
}

/* battle_objectStatePendingCommit(r5 = battle object; r4, r7, r8 passed on to battleObject_dispatchAiHandler_800F3B0) */
Next battle_objectStatePendingCommit(void) {
    u32 object = R5;
    PendingCommitResult result = commit_pending_state(R4, G(BattleObject, object), R7, R8, OVERFLOW_FLAG());
    R1 = PENDING_COMMIT_HOLD_FLAG;
    R5 = object;
    /* C ends clear and V is the result's: 0x40000000 + 0x40000000 overflows without carry, 0 + 0 does neither */
    RETURN_TO_CALLER();
}

/* ── battle_hoverBobObjectUpdate ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
void dispatch_actor_ai_handlers(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data);
u32 reset_collision_and_get_flags(BattleObject *battleObject);
u32 object_read_flags(BattleObject *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    u32 sound_param;
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_hoverBobObjectUpdate;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_hoverBobObjectUpdate call_PlaySoundEffect_battle_hoverBobObjectUpdate(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_hoverBobObjectUpdate){
        sound_param, (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum {
    OBJECT_FLAG_HOVERING = 0x100000, /* cleared when the hover bob starts */
    SOUND_HOVER_START = 0x12D,
    SOUND_HOVER_END = 0x124,
    SOUND_HOVER_END_PARAM = 0x2C, /* second sound argument when the hover ends */
    WAVE_STEP_MASK = 0x1F         /* the bob wave has 32 steps */
};

/* Bit 31 of the object flags keeps the object hovering. */
#define HOVER_KEEP_FLAG 0x80000000u

/* Addends used to produce a wanted carry and overflow. */
#define ADDEND_SIGN_BIT     0x80000000u
#define ADDEND_ALL_ONES     0xFFFFFFFFu
#define ADDEND_MAX_POSITIVE 0x7FFFFFFFu

/* Pick two addends whose sum produces the wanted carry and overflow flags. */
static void flag_addends(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry && overflow) {
        *a = ADDEND_SIGN_BIT;
        *b = ADDEND_SIGN_BIT;
    } else if (carry) {
        *a = ADDEND_ALL_ONES;
        *b = 1;
    } else if (overflow) {
        *a = ADDEND_MAX_POSITIVE;
        *b = 1;
    } else {
        *a = 0;
        *b = 0;
    }
}

/* Bob a hovering object up and down around its saved height. When the object
 * loses its hover flag, switch to the pending action and restore the height. */
HoverBobResult hover_bob_update(BattleObject *object, u32 attack_vars, u32 collision_address) {
    /* The hover flag mask is handed back to the caller on both paths; every
     * member starts as the mask and the other results are set below. */
    HoverBobResult result = {HOVER_KEEP_FLAG, HOVER_KEEP_FLAG, HOVER_KEEP_FLAG, HOVER_KEEP_FLAG};
    AIData *aiData = object->AIDataPtr;

    if (object->PhaseInitialized == 0) {
        clear_object_flags(OBJECT_FLAG_HOVERING, object);

        dispatch_actor_ai_handlers(object, (uintptr_t)aiData, attack_vars, collision_address);

        u32 collision_flags = reset_collision_and_get_flags(object);
        object->RelatedObject1Ptr = NULL;
        call_PlaySoundEffect_battle_hoverBobObjectUpdate(SOUND_HOVER_START, collision_flags);
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Height = saved height + a 32-step wave, advancing every 4 timer ticks. */
    CollisionData *collision = object->CollisionDataPtr;
    u32 timer = (s16)collision->HitStunTimer;
    u32 step = (timer >> 2) & WAVE_STEP_MASK;
    s32 bob = byte_8016BDC[step];
    object->Z16 = bob + aiData->SavedZ16;

    u32 flags = object_read_flags(object);
    if (flags & HOVER_KEEP_FLAG) {
        result.flagResult = HOVER_KEEP_FLAG;
        flag_addends(false, false, &result.addA, &result.addB);
        return result;
    }

    call_PlaySoundEffect_result_battle_hoverBobObjectUpdate sound =
        call_PlaySoundEffect_battle_hoverBobObjectUpdate(SOUND_HOVER_END, SOUND_HOVER_END_PARAM);

    object->CurStateActionPhaseAndPhaseInitialized = object->PendingStateAction;
    object->PendingStateAction = 0;

    u32 savedZ = aiData->SavedZ16;
    object->Z16 = savedZ;

    result.flagResult = 0;
    flag_addends(sound.c, sound.v, &result.addA, &result.addB);
    return result;
}

Next battle_hoverBobObjectUpdate(void) {
    u32 saved_r4 = R4; /* the original pushes and pops it */
    HoverBobResult result = hover_bob_update(G(BattleObject, R5), R7, R8);
    R1 = result.collision_flags;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── stepBattleObjectWobble_8016BFC ── */
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);

enum {
    WOBBLE_PREVENT_ANIM = 4, /* PreventAnim value while the rest pose is saved */
    WOBBLE_FRAMES = 30,      /* wobble length, re-armed while damage is pending */
    WOBBLE_JITTER_MASK = 3   /* range of the random X/Z offset */
};

/* Battle-object wobble tick.
 * - If no wobble is in progress, save the X/Z rest pose and mark the object busy.
 * - Pending damage in the collision data restarts the wobble timer.
 * - While the timer runs, count it down and place the object at a randomly
 *   jittered position around the rest pose.
 * - Once it has expired, put X/Z back to the rest pose. */
WobbleResult step_battle_object_wobble(BattleObject *obj, u32 z_in) {
    WobbleResult result;

    if (!obj->PreventAnim) {
        obj->ChipID = obj->X16; /* ChipID holds the rest X here */
        obj->Z16Save = obj->Z16;
        obj->WobbleOrEffectTimer = 0;
        obj->PreventAnim = WOBBLE_PREVENT_ANIM;
    }

    u32 damage = obj->CollisionDataPtr->FinalDamage;
    if (damage) {
        obj->WobbleOrEffectTimer = WOBBLE_FRAMES;
    }

    u32 timer = obj->WobbleOrEffectTimer;
    if (timer) {
        obj->WobbleOrEffectTimer = timer - 1;
        u32 rest_x = obj->ChipID << 16;
        u32 y = obj->YCoord;
        u32 rest_z = obj->Z16Save << 16;
        VarianceResult jittered = add_random_variance_to_two_coords(rest_x, rest_z, WOBBLE_JITTER_MASK, y, 0, 0, 0);
        obj->XCoord = jittered.x;
        obj->YCoord = jittered.kept_a;
        obj->ZCoord = jittered.y;
        result.x_or_damage = jittered.x;
        result.z = jittered.y;
    } else {
        obj->X16 = obj->ChipID;
        obj->Z16 = obj->Z16Save;
        result.x_or_damage = damage;
        result.z = z_in;
    }
    return result;
}

Next stepBattleObjectWobble_8016BFC(void) {
    WobbleResult result = step_battle_object_wobble(G(BattleObject, R5), R3);
    R1 = result.x_or_damage;
    R3 = result.z;
    RETURN_TO_CALLER();
}

/* ── battleObject_destroy_8016C4E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void remove_battle_object_panel_reserves(ObjectHeader *object);
/* generated wrapper: RemoveBattleObjectPanelReserves calls its typed function remove_battle_object_panel_reserves directly (C values, no guest registers) */
static inline void call_RemoveBattleObjectPanelReserves(u32 object) {
    remove_battle_object_panel_reserves(G(ObjectHeader, object));
}

void free_collision_data(CollisionData *collisionData);
/* generated wrapper: object_freeCollisionData calls its typed function free_collision_data directly (C values, no guest registers) */
static inline void call_object_freeCollisionData(u32 collisionData) {
    free_collision_data(G(CollisionData, collisionData));
}

void decrement_alliance_counter_slot4(BattleObject *battle_object_addr);
/* generated wrapper: battle_DecrementAllianceCounterSlot4_800A104 calls its typed function decrement_alliance_counter_slot4 directly (C values, no guest registers) */
static inline void call_battle_DecrementAllianceCounterSlot4_800A104(BattleObject *battle_object_addr) {
    decrement_alliance_counter_slot4(battle_object_addr);
}

u32 free_ai_data_bits(Rec_free_ai_data_bits_aiData *aiData);
/* generated wrapper: battle_freeAIDataBits_800ED80 calls its typed function free_ai_data_bits directly (C values, no guest registers) */
static inline void call_sub_800ED80(u32 aiData) {
    free_ai_data_bits(G(Rec_free_ai_data_bits_aiData, aiData));
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_battleObject_destroy_8016C4E(u32 obj) {
    release_battle_object_memory(G(BattleObject, obj));
}

/* Tear down a battle object whose phase was initialized: release its panel
 * reservations, collision data and alliance slot, detach it from its
 * subordinate AI slot, then free its memory (once per object).
 * Returns the object's address, which the caller keeps using. */
u32 destroy_battle_object_battleObject_destroy_8016C4E(BattleObject *obj) {
    enum { NO_SUBORDINATE_SLOT = 0xFF };
    u32 object_address = (uintptr_t)obj;
    AIData *ai_data;

    if (obj->PhaseInitialized != 0) {
        return object_address;
    }

    ai_data = obj->AIDataPtr;

    call_RemoveBattleObjectPanelReserves(object_address);
    call_object_freeCollisionData((uintptr_t)obj->CollisionDataPtr);
    call_battle_DecrementAllianceCounterSlot4_800A104(obj);

    /* Clear the subordinate link if one is set. */
    if (ai_data->AISubordinateSlot != NO_SUBORDINATE_SLOT) {
        ai_data->AISubordinateSlot = NO_SUBORDINATE_SLOT;
    }

    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;

    if (ai_data->IsUncountedActor == 0) {
        return object_address;
    }

    if (ai_data != NULL) {
        call_sub_800ED80((uintptr_t)ai_data);
    }
    call_object_freeMemory_battleObject_destroy_8016C4E(object_address);
    return object_address;
}

Next battleObject_destroy_8016C4E(void) {
    R5 = destroy_battle_object_battleObject_destroy_8016C4E(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_genericDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

void remove_battle_object_panel_reserves(ObjectHeader *object);
/* generated wrapper: RemoveBattleObjectPanelReserves calls its typed function remove_battle_object_panel_reserves directly (C values, no guest registers) */
static inline void call_RemoveBattleObjectPanelReserves_object_genericDestroy(ObjectHeader *object) {
    remove_battle_object_panel_reserves(object);
}

void free_collision_data(CollisionData *collisionData);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Release reserved panels and collision data before freeing the object's slot.
 * Returns what the slot release reports. */
UnscalableResult destroy_and_report_slot_release(BattleObject *object) {
    call_RemoveBattleObjectPanelReserves_object_genericDestroy((ObjectHeader *)object);
    free_collision_data(object->CollisionDataPtr);
    return release_battle_object_memory(object);
}

/* Destroy the object and return its address; the slot release's report is not passed on. */
u32 release_battle_object_object_genericDestroy(BattleObject *object) {
    destroy_and_report_slot_release(object);
    return (uintptr_t)object;
}

/* Keep the existing interface for direct callers. */
void destroy_battle_object_object_genericDestroy(BattleObject *battleObject_addr) {
    release_battle_object_object_genericDestroy(battleObject_addr);
}

Next object_genericDestroy(void) {
    UnscalableResult res = destroy_and_report_slot_release(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeMemoryWrapper_8016C9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* object_freeMemoryWrapper_8016C9C is a bare tail call: the caller passes the battle object to release
 * in r5, and this routine just forwards it to object_freeMemory. Everything the
 * callers see afterwards (r0-r3, r5, the flags) is exactly what the callee leaves
 * behind, so nothing needs to be copied or recomputed here. */
void free_battle_object_object_freeMemoryWrapper_8016C9C(BattleObject *object) {
    call_object_freeMemory(object);
}

Next object_freeMemoryWrapper_8016C9C(void) {
    free_battle_object_object_freeMemoryWrapper_8016C9C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_applyEmotionShaderIfCounterReady_8016CA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
typedef struct {
    u32 result;
    u32 battleState;
} call_battle_isBattleOver_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4;
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline call_battle_isBattleOver_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4
call_battle_isBattleOver_battleObject_applyEmotionShaderIfCounterReady_8016CA4(void) {
    BattleOverResult result = check_battle_over();
    return (call_battle_isBattleOver_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4){
        result.result, (u32)(uintptr_t)result.battleState};
}

BattleEmotion forward_battle_emotion(u32 alliance);

u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battleObject_applyEmotionShaderIfCounterReady_8016CA4(void) {
    return battle_get_chip_use_frame_counter();
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_setColorShader_battleObject_applyEmotionShaderIfCounterReady_8016CA4(
    u32 color_shader, ObjectHeader *header) {
    u32 result = set_color_shader(color_shader, header);
    return (u32)(uintptr_t)header + result;
}

enum {
    SHADER_TRIGGER_EMOTION = 2, /* player emotion that enables the counter highlight */
    SHADER_BLINK_FRAME_BIT = 2  /* bit of the frame counter that alternates the shader */
};

/* Flash opposing objects during their counter window when the player has the triggering emotion. */
EmotionShaderResult apply_emotion_shader_if_counter_ready(BattleObject *object, u32 mood) {
    call_battle_isBattleOver_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4 battle =
        call_battle_isBattleOver_battleObject_applyEmotionShaderIfCounterReady_8016CA4();
    if (battle.result) {
        return (EmotionShaderResult){mood, battle.battleState};
    }

    BattleState *battleState = eToolkit.BattleStatePtr;
    u8 playerSide = battleState->PlayerSide;
    u8 alliance = object->Alliance;
    if (alliance == playerSide) {
        return (EmotionShaderResult){mood, battle.battleState};
    }

    BattleEmotion playerEmotion = forward_battle_emotion(alliance ^ 1);
    if (playerEmotion.emotion != SHADER_TRIGGER_EMOTION) {
        return (EmotionShaderResult){playerEmotion.mood, playerEmotion.beastOutCounter};
    }

    CollisionData *collisionData = object->CollisionDataPtr;
    if (!collisionData->CounterTimer) {
        return (EmotionShaderResult){playerEmotion.mood, (uintptr_t)collisionData};
    }

    /* Alternate between the normal color and the counter highlight. */
    u32 shaderOffset = call_battle_getStateUnk40_800A704_battleObject_applyEmotionShaderIfCounterReady_8016CA4() &
                       SHADER_BLINK_FRAME_BIT;
    u16 shader = dword_8016CE4[shaderOffset / sizeof(*dword_8016CE4)];
    u32 spriteAddress = call_sprite_setColorShader_battleObject_applyEmotionShaderIfCounterReady_8016CA4(
        shader, (ObjectHeader *)object);
    return (EmotionShaderResult){playerEmotion.mood, spriteAddress};
}

Next battleObject_applyEmotionShaderIfCounterReady_8016CA4(void) {
    EmotionShaderResult result = apply_emotion_shader_if_counter_ready(G(BattleObject, R5), R2);
    R2 = result.mood;
    R3 = result.leftover;
    RETURN_TO_CALLER();
}

/* ── battleObjectStateDispatcher_8016CE8 ── */
u32 battle_phase_advance(BattleObject *obj, u32 ai_data, u32 attack_vars, u32 collision_data);
LandingResult land_on_destination_panel(BattleObject *object, u32 slideRow);
u32 battle_object_countdown_phase_or_reset(BattleObject *obj, u32 collision_data);

enum { /* MoveSubState, a byte offset into off_8016CFC */
       SLIDE_STEP_START = 0,
       SLIDE_STEP_MOVE = 4,
       SLIDE_STEP_WAIT = 8
};

/* One frame of an object that is pushed or slides from panel to panel. The last three parameters are for the handler of
 * the object's kind. */
void dispatch_move_phase(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data) {
    switch (object->MoveSubState) {
    case SLIDE_STEP_START:
        battle_phase_advance(object, ai_data, attack_vars, collision_data);
        break;
    case SLIDE_STEP_MOVE:
        land_on_destination_panel(object, 0);
        break;
    case SLIDE_STEP_WAIT:
        battle_object_countdown_phase_or_reset(object, 0);
        break;
    }
}

/* battleObjectStateDispatcher_8016CE8(r5 = object) */
Next battleObjectStateDispatcher_8016CE8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_move_phase(G(BattleObject, R5), R4, R7, R8);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleAdvanceObjectPhase_8016D08 ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void dispatch_actor_turn_by_type_and_ai_idx(u32 *actorTable, BattleObject *actor, u32 aiData, u32 attackVars,
                                            u32 collisionData);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
u32 reset_collision_and_get_flags(BattleObject *battleObject);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
ContactOffset get_contact_offset(BattleObject *object);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);

enum {
    SLIDE_OBJECT_FLAG = 0x100000, /* set while the object is pushed over the panels */
    SLIDE_ENDED_OBJECT_FLAG = 0x1000,
    SLIDE_SPEED_X = 0xA0000, /* 10 pixels a frame */
    SLIDE_SPEED_Y = 0x60000, /* 6 pixels a frame */
    SLIDE_SUB_STATE_MOVE = 4,
    SLIDE_SUB_STATE_END = 8,
    SLIDE_PHASE_AFTER = 0x18
};

/* The object has arrived on the panel it was pushed to: make that its panel, then look whether a contact pushes it on.
 * The last three parameters are for the handler of the object's kind. Returns the panel index checked last. */
u32 battle_phase_advance(BattleObject *obj, u32 ai_data, u32 attack_vars, u32 collision_data) {
    object_set_flag1(SLIDE_OBJECT_FLAG, obj);
    dispatch_actor_turn_by_type_and_ai_idx(actor_turn_tables, obj, ai_data, attack_vars, collision_data);
    obj->RelatedObject1Ptr = NULL;
    obj->PanelXY = obj->FuturePanelXY;
    set_coordinates_from_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
    clear_object_flags(SLIDE_ENDED_OBJECT_FLAG, obj);
    reset_collision_and_get_flags(obj);
    u32 checked_panel = release_panel_reservation(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj).checkedIndex;

    ContactOffset push = get_contact_offset(obj);
    obj->ContactPanelOffsetX = push.x;
    obj->ContactOffsetY = push.y;
    obj->PhaseInitialized = push.extra;
    if (obj->PhaseInitialized == 0) {
        obj->CurPhase = SLIDE_PHASE_AFTER;
        obj->MoveSubState = SLIDE_SUB_STATE_END;
        return checked_panel;
    }
    s32 panels_x = (s8)push.x, panels_y = (s8)push.y;
    obj->XVelocity = SLIDE_SPEED_X * panels_x;
    obj->YVelocity = SLIDE_SPEED_Y * panels_y;
    u32 next_x = obj->PanelX + panels_x, next_y = obj->PanelY + panels_y;
    obj->FuturePanelX = next_x;
    obj->FuturePanelY = next_y;
    checked_panel = reserve_panel_with_lookup(next_x, next_y, (ObjectHeader *)obj).checkedIndex;
    obj->MoveSubState = SLIDE_SUB_STATE_MOVE;
    return checked_panel;
}

Next battleAdvanceObjectPhase_8016D08(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    R3 = battle_phase_advance(G(BattleObject, object), R4, R7, R8);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_landOnDestinationPanel_8016D8C ── */
/* prototypes of the game functions it calls */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
u32 is_value_in_range(s32 value, s32 bound_a, s32 bound_b);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check_panel_by_alliance(u32 panel_x, u32 panel_y, u32 r3_in,
                                                                                   BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_landOnDestinationPanel_8016D8C(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

enum { SLIDE_PANEL_TYPE_ICE = 7, SLIDE_IMMUNE_ELEMENT_AQUA = 2, LANDED_CUR_PHASE = 0x14, LANDED_MOVE_SUB_STATE = 8 };

LandingResult land_on_destination_panel(BattleObject *object, u32 slideRow) {
    PanelPos_object_getCoordinatesForPanels destination =
        panel_to_screen_coords(object->FuturePanelX, object->FuturePanelY);

    /* Reaching the destination on either axis completes this step. */
    u32 oldX = object->XCoord;
    u32 newX = oldX + object->XVelocity;
    object->XCoord = newX;

    if (!is_value_in_range(destination.x, newX, oldX)) {
        u32 oldY = object->YCoord;
        u32 newY = oldY + object->YVelocity;
        object->YCoord = newY;

        if (!is_value_in_range(destination.y, newY, oldY)) {
            /* Still moving between panels. */
            update_object_panels(object);
            CollisionPanelsResult moving = update_collision_panels_object_updateCollisionPanels(object);
            return (LandingResult){slideRow, moving.delta_y, {moving.old_y, 0, 0}};
        }
    }

    remove_panel_reserve(object->FuturePanelX, object->FuturePanelY, (uintptr_t)object);

    PanelDataLookup lookup = panel_data_lookup(object->FuturePanelX, object->FuturePanelY);

    /* Ice extends the slide unless the object is Aqua element. */
    if (lookup.panelData->Type == SLIDE_PANEL_TYPE_ICE) {
        CollisionData *collision = object->CollisionDataPtr;
        if (collision->PrimaryElement != SLIDE_IMMUNE_ELEMENT_AQUA) {
            object->PhaseInitialized++;
        }
    }

    s32 stepsLeft = object->PhaseInitialized - 1;
    object->PhaseInitialized = stepsLeft;

    if (stepsLeft > 0) {
        /* Continue in the same direction if the next panel is available. */
        u32 slideColumn = object->FuturePanelX + (s8)object->ContactPanelOffsetX;
        slideRow = object->FuturePanelY + (s8)object->ContactOffsetY;

        PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check =
            check_panel_by_alliance(slideColumn, slideRow, lookup.checkedIndex, object);
        if (check.flag_a + check.flag_b != 0) {
            object->FuturePanelX = slideColumn;
            object->FuturePanelY = slideRow;
            reserve_panel_result reservation = reserve_panel(slideColumn, slideRow, (ObjectHeader *)object);
            return (LandingResult){slideRow, reservation.object_flags, check};
        }
    }

    /* Finish movement at the center of the destination panel. */
    object->PanelXY = object->FuturePanelXY;
    call_object_setCoordinatesFromPanels_battleObject_landOnDestinationPanel_8016D8C(object);
    CollisionPanelsResult landed = update_collision_panels_object_updateCollisionPanels(object);
    object->CurPhase = LANDED_CUR_PHASE;
    object->MoveSubState = LANDED_MOVE_SUB_STATE;

    return (LandingResult){slideRow, landed.delta_y, {landed.old_y, 0, 0}};
}

Next battleObject_landOnDestinationPanel_8016D8C(void) {
    LandingResult result = land_on_destination_panel(G(BattleObject, R5), R7);
    R1 = result.rowDeltaOrObjectFlags;
    R3 = result.panelCheck.r3;
    R7 = result.slideRow;
    RETURN_TO_CALLER();
}

/* ── battle_objectCountdownPhaseOrReset_8016E3C ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);

enum { PHASE_RESET_OBJECT_FLAGS1 = 0x101000, PHASE_RESET_OBJECT_FLAGS2 = 0x10 };

/* Count down the object's phase; when it expires, clear its flags, reset the AI and resume the
 * saved state. Returns the collision data from the flag clear, or the value passed in while the
 * countdown is still running. */
u32 battle_object_countdown_phase_or_reset(BattleObject *obj, u32 collision_data) {
    /* The phase expires when the countdown underflows. */
    if (obj->CurPhase-- != 0) {
        return collision_data;
    }

    clear_object_flags(PHASE_RESET_OBJECT_FLAGS1, obj);
    FlagUpdate update = clear_object_flags2(PHASE_RESET_OBJECT_FLAGS2, obj);

    /* Reset the AI and resume the saved state. */
    obj->AIType = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = obj->PendingStateAction;
    obj->PendingStateAction = 0;

    return update.collisionData;
}

Next battle_objectCountdownPhaseOrReset_8016E3C(void) {
    R1 = battle_object_countdown_phase_or_reset(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSprite_8016E64 ── */
u32 battle_time_stop_flag(void);
u32 get_battle_mode(void);
BattlePauseQuery query_battle_paused(void);
u32 object_read_flags(BattleObject *object);
u32 get_object_flags2(BattleObject *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    OBJECT_FLAGS_FROZEN_battleObject_updateSprite_8016E64 = 0x80110C00,
    OBJECT_FLAG2_FROZEN = 8,
    BATTLE_MODE_NO_PAUSE = 1
};

/* Whether the animation of the object runs on in this frame. */
static bool battle_object_sprite_runs(BattleObject *obj) {
    bool moves_without_hp =
        obj->NameID >= BATTLE_OBJECT_NAME_ID_BLOCK_FIRST && obj->NameID <= BATTLE_OBJECT_NAME_ID_BLOCK_LAST;

    return !(obj->Flags & OBJECT_FLAG_STOP_SPRITE_UPDATE) && !battle_time_stop_flag() &&
           (moves_without_hp || obj->HP != 0) &&
           (get_battle_mode() == BATTLE_MODE_NO_PAUSE || !query_battle_paused().paused) &&
           !(object_read_flags(obj) & OBJECT_FLAGS_FROZEN_battleObject_updateSprite_8016E64) &&
           !(get_object_flags2(obj) & OBJECT_FLAG2_FROZEN);
}

/* Show the next frame of the object's animation, or start the one that was asked for. */
void update_battle_object_sprite_battleObject_updateSprite_8016E64(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    if (!battle_object_sprite_runs(obj)) {
        return;
    }
    if (obj->CurAnim != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation(header, obj->CurAnim);
        load_sprite_animation_data_sprite_loadAnimationData(header);
        obj->CurAnimCopy = obj->CurAnim;
    }
    sprite_update_frame(header);
}

/* battleObject_updateSprite_8016E64(r5 = object) */
Next battleObject_updateSprite_8016E64(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_battle_object_sprite_battleObject_updateSprite_8016E64(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_defeatPhaseDispatch ── */
/* Defeat phases of a battle object: CurPhase is a byte offset into the phase handlers. */
enum { DEFEAT_PHASE_DEFEAT_OBJECT = 0, DEFEAT_PHASE_DELETE_WITH_EFFECT = 4 };

SlotReleaseResult reset_defeated_object_with_checked_battle_flag(BattleObject *object, u32 *checked_battle_flag);
DeleteObjectScan delete_object_unless_time_stopped(BattleObject *object, u32 slot_count);

/* Run the defeat step for the object based on its current phase.
 * carried_value is handed on to the deletion step.
 * checked_battle_flag is the flag the destroy events looked at, 0 if none; it stays as it is when no object is defeated.
 * remaining is set from the last defeat_object call; it stays as it is when there is none. */
void dispatch_defeat_phase(BattleObject *object, u32 carried_value, u32 *checked_battle_flag, u32 *remaining) {
    switch (object->CurPhase) {
    case DEFEAT_PHASE_DEFEAT_OBJECT:
        *checked_battle_flag = 0;
        *remaining = reset_defeated_object_with_checked_battle_flag(object, checked_battle_flag).remaining;
        break;
    case DEFEAT_PHASE_DELETE_WITH_EFFECT:
        DeleteObjectScan object_scan = delete_object_unless_time_stopped(object, *remaining);
        *remaining = object_scan.slot_count;
        *checked_battle_flag = object_scan.list_end;
        break;
    default: /* no handler for any other phase */
        break;
    }
}

/* battle_defeatPhaseDispatch (08016EC4): r5 = battle object. */
Next battle_defeatPhaseDispatch(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    dispatch_defeat_phase(G(BattleObject, R5), R4, &R1, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_defeatObject ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(BattleObject *battle_object);
void battle_resetCollisionState(BattleObject *battleObject);
SlotReleaseResult release_slot_by_value(u32 value);
void clear_AI_data_and_barrier(BattleObject *battleObject);
u32 remove_actor_from_battle(BattleObject *battle_object);
DispatchDestroyResult dispatch_destroy_events_with_checked_battle_flag(BattleObject *dispatch_state,
                                                                       u32 *checked_battle_flag);

enum {
    NO_CHIP = 0xFFFF /* chip field value when no chip is selected */
};

/* Mark a battle object as defeated: clear its collision and AI state, drop its chip and related-object
 * links, run the destroy events, then zero its HP and put it in the teardown phase.
 * Returns what the slot release reported.
 * checked_battle_flag is set by the last of these calls: clear_collision_region_object_clearCollisionRegion, dispatch_destroy_events. */
SlotReleaseResult reset_defeated_object_with_checked_battle_flag(BattleObject *object, u32 *checked_battle_flag) {
    clear_collision_region_object_clearCollisionRegion(object);
    *checked_battle_flag = 0;
    clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(object);
    battle_resetCollisionState(object);
    SlotReleaseResult release = release_slot_by_value((uintptr_t)object);

    /* No chips held, no chip selected, no related object. */
    object->ChipsHeld = 0;
    object->Chip = NO_CHIP;
    object->RelatedObject1Ptr = NULL;

    clear_AI_data_and_barrier(object);

    /* Only objects with Param2 == 0 also leave their alliance's actor count and turn list. */
    if (object->Param2 == 0) {
        remove_actor_from_battle(object);
    }

    dispatch_destroy_events_with_checked_battle_flag(object, checked_battle_flag);

    object->HP = 0;
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    return release;
}

/* The same for callers that do not need checked_battle_flag. */
SlotReleaseResult reset_defeated_object(BattleObject *object) {
    u32 checked_battle_flag = 0;
    return reset_defeated_object_with_checked_battle_flag(object, &checked_battle_flag);
}

/* Defeat a battle object; returns the phase it was left in. */
u32 defeat_object(BattleObject *object) {
    u32 checked_battle_flag = 0;
    reset_defeated_object_with_checked_battle_flag(object, &checked_battle_flag);
    return BATTLE_OBJ_PHASE_TEARDOWN;
}

Next battle_defeatObject(void) {
    u32 saved_r5 = R5;
    R1 = 0; /* left by the collision region clear; later steps may overwrite it */
    SlotReleaseResult release = reset_defeated_object_with_checked_battle_flag(G(BattleObject, R5), &R1);
    R3 = release.remaining;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_deleteObjectWithEffect ── */
void clear_alliance_target_slot_if_self(BattleObject *battle_object);
/* generated wrapper: battle_ClearAllianceTargetSlotIfSelf_802CDD0 calls its typed function clear_alliance_target_slot_if_self directly (C values, no guest registers) */
static inline void call_battle_ClearAllianceTargetSlotIfSelf_802CDD0_battle_deleteObjectWithEffect(
    BattleObject *battle_object) {
    clear_alliance_target_slot_if_self(battle_object);
}

u32 battle_time_stop_flag(void);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
u32 notify_spawner_if_present(BattleObject *spawner, u32 unchanged_value);
RemoveActorScan remove_alive_actor(u32 actor_id);

enum {
    TIME_STOP_BATTLE_FLAG_battle_deleteObjectWithEffect = 4, /* battle flag that the time-stop check tests */
    DELETION_EFFECT_PARAMS = 0x14,                           /* spawn parameters of the deletion poof */
    ALIVE_LIST_SLOT_COUNT = 8                                /* entries in the alive-actor list */
};

/* Delete a battle object unless time is stopped. The object's effect is spawned
 * first, then it is removed from its panel, the spawner is notified, and it is
 * taken off the alive list and marked for destruction. */
DeleteObjectScan delete_object_unless_time_stopped(BattleObject *object, u32 slot_count) {
    if (battle_time_stop_flag() != 0) {
        /* Time stop: nothing happens. */
        return (DeleteObjectScan){TIME_STOP_BATTLE_FLAG_battle_deleteObjectWithEffect, slot_count};
    }

    /* Spawn the destruction effect at the object's position. */
    BattleObject *effect =
        spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord, DELETION_EFFECT_PARAMS);
    effect->Flags |= OBJECT_FLAG_PAUSE_UPDATE;

    call_battle_ClearAllianceTargetSlotIfSelf_802CDD0_battle_deleteObjectWithEffect(object);

    /* Release the panel the object had reserved for its next move. */
    RemovePanelReserveOutcome release =
        release_panel_reservation(object->FuturePanelX, object->FuturePanelY, (uintptr_t)object);

    /* Tell the spawner, if there is one, that this object is gone. */
    notify_spawner_if_present(object->AIDataPtr->SpawnedSourceObjectPtr, release.result.panel_flags_or_owner);

    RemoveActorScan scan = remove_alive_actor((uintptr_t)object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    return (DeleteObjectScan){scan.end_ptr, ALIVE_LIST_SLOT_COUNT};
}

/* Entry for other C code, which has no use for the result. */
DeleteObjectResult delete_object_with_effect(BattleObject *object, u32 preserved_value) {
    (void)preserved_value;
    delete_object_unless_time_stopped(object, 0);
    return (DeleteObjectResult){0};
}

Next battle_deleteObjectWithEffect(void) {
    u32 saved_value = R4;
    u32 object = R5;
    DeleteObjectScan scan = delete_object_unless_time_stopped(G(BattleObject, R5), R3);
    R1 = scan.list_end;
    R3 = scan.slot_count;
    R4 = saved_value;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initNaviObject_8016F56 ── */
void dispatch_actor_handler(u32 *actor_type_tables, u32 ai_data, BattleObject *object, u32 caller_data,
                            u32 caller_value);
u8 *lookup_enemy_struct1(u32 enemy_index);
Struct2Lookup lookup_enemy_struct2(u32 enemy_idx);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 get_battle_object_palette(BattleObject *obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 get_battle_mode(void);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
void set_secondary_element_weakness(BattleObject *battle_object, u8 weakness);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void register_custom_arm(BattleObject *battleObject, u32 *searchResult);
PlayerSearch search_player_actor(u32 alliance, u32 version);
void store_battle_object_in_ai_data(BattleObject *battle_object_ptr, BattleObject *battle_object);
u32 get_battle_panel_column_pattern(void);
ArmRefreshResult refresh_flip_and_arm(BattleObject *object);
void follow_ai_battle_object(BattleObject *selfObject, u32 *arm_table_offset);
u32 dispatch_popup_for_object(u32 object_addr, BattleObject *battle_object, u32 routine_arg);
u32 get_navi_stats_hword_GetBattleNaviStatsHword(u32 alliance, u32 offset);
void dispatch_actor_by_type_and_ai_index(u32 *actorTypeTable, BattleObject *actor, u32 handlerValue, u32 handlerData,
                                         u32 handlerExtra);

enum {
    NAVI_SPRITE_FLAGS = 0x80,
    NAVI_BATTLE_MODE_6 = 6,
    NAVI_COLLISION_SELF = 1,
    NAVI_COLLISION_SELF_FLOATING = 0x10,
    NAVI_COLLISION_TARGET = 2,
    NAVI_COLLISION_HIT_MODIFIER = 3,
    /* what an enemy can do from the start */
    ENEMY_HAS_SUPER_ARMOR = 1,
    ENEMY_HAS_AIR_SHOES = 2,
    ENEMY_HAS_FLOAT_SHOES = 4,
    ENEMY_IS_ICE = 8,
    ENEMY_HAS_FLAG_27 = 0x10,
    /* panel patterns where the sides are mixed: nobody turns to his opponent */
    PANEL_PATTERN_30 = 0x30,
    PANEL_PATTERN_38 = 0x38,
    PANEL_PATTERN_3C = 0x3C,
    OPPONENT_HP_PER_TIER = 100, /* the difficulty of the AI follows from the opponent's HP limit */
    DIFFICULTY_TIER_MAX = 10
};
#define OBJECT_FLAG1_ICE (1u << 25)
#define OBJECT_FLAG1_27  (1u << 27)

/* The first record of an enemy; layout as this function uses it. */
typedef struct {
    u8 SpriteCategory;
    u8 SpriteIndex;
    u8 pad_02[2];
    u8 Unk_04;
    u8 Element;
    u8 SecondaryElementWeakness;
    u8 HasShadow;
} EnemyLooks;

/* Load the sprite with its first animation. */
static void load_navi_sprite(BattleObject *object, const EnemyLooks *looks) {
    ObjectHeader *header = (ObjectHeader *)object;

    load_object_sprite_sprite_load(NAVI_SPRITE_FLAGS, looks->SpriteCategory, looks->SpriteIndex, header);
    if (looks->HasShadow) {
        set_sprite_shadow_flags(header);
    } else {
        set_sprite_no_shadow(header);
    }
    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(get_battle_object_palette(object), header);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
}

/* Set the object flags that follow from the abilities. */
static void set_ability_flags(BattleObject *object, u32 abilities) {
    if (abilities & ENEMY_HAS_FLAG_27) {
        object_set_flag1(OBJECT_FLAG1_27, object);
    }
    if (abilities & ENEMY_IS_ICE) {
        object_set_flag1(OBJECT_FLAG1_ICE, object);
    }
    if (abilities & ENEMY_HAS_FLOAT_SHOES) {
        object_set_flag1(OBJECT_FLAGS_FLOATSHOE, object);
    }
    if (abilities & ENEMY_HAS_AIR_SHOES) {
        object_set_flag1(OBJECT_FLAGS_AIRSHOE, object);
    }
    if (abilities & ENEMY_HAS_SUPER_ARMOR) {
        object_set_flag1(1u << OBJECT_FLAGS_SUPERARMOR_BIT, object);
    }
}

/* Take the player of the other side as the target and turn to it. Returns a leftover for the popup's handler. */
static u32 face_opponent(BattleObject *object) {
    u32 pattern = get_battle_panel_column_pattern();
    u32 arm_offset;

    store_battle_object_in_ai_data(search_player_actor(object->Alliance ^ 1, 0).found.actor, object);
    if (pattern == PANEL_PATTERN_38 || pattern == PANEL_PATTERN_30 || pattern == PANEL_PATTERN_3C) {
        object->DirectionFlip = 0;
        return refresh_flip_and_arm(object).table_offset;
    }
    follow_ai_battle_object(object, &arm_offset);
    return arm_offset;
}

static u32 ai_difficulty_tier(const BattleObject *object) {
    u32 hp_limit = get_navi_stats_hword_GetBattleNaviStatsHword(object->Alliance ^ 1, offsetof(NaviStats, MaxBaseHP));
    u32 tier = hp_limit / OPPONENT_HP_PER_TIER;

    if (tier > DIFFICULTY_TIER_MAX) {
        return DIFFICULTY_TIER_MAX;
    }
    return tier == 0 ? 1 : tier;
}

/* First frame of a Navi or a virus in battle: sprite, collision data, abilities, target and AI, then start its updates.
 * The last two values are only handed on to the handlers of its kind. */
void init_navi_object(u32 ai_data, BattleObject *object, u32 caller_data, u32 caller_value) {
    dispatch_actor_handler((u32 *)(uintptr_t)A_off_800F36C, ai_data, object, caller_data, caller_value);

    const EnemyLooks *looks = (const EnemyLooks *)lookup_enemy_struct1(object->NameID);
    load_navi_sprite(object, looks);
    object->Element |= looks->Element;
    if (get_battle_mode() == NAVI_BATTLE_MODE_6 && byte_80170A4[looks->Unk_04] == 0) {
        object->DamageAndStaminaDamageCounterDisabler = 0;
    }

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }
    u32 abilities = lookup_enemy_struct2(object->NameID).version_record[enemy_getStruct2_struct_UnkFlags_03];
    u32 self = abilities & ENEMY_HAS_FLOAT_SHOES ? NAVI_COLLISION_SELF_FLOATING : NAVI_COLLISION_SELF;
    u32 frozen_flags, search_result; /* not needed here */
    setup_collision_data_reporting_frozen_flags(collision, object, object, self, NAVI_COLLISION_TARGET,
                                                NAVI_COLLISION_HIT_MODIFIER, &frozen_flags);
    set_secondary_element_weakness(object, looks->SecondaryElementWeakness);
    set_ability_flags(object, abilities);
    register_custom_arm(object, &search_result);

    u32 popup_value = face_opponent(object);
    dispatch_popup_for_object((uintptr_t)object, object, popup_value);
    object->AIDataPtr->AiDifficultyTier = ai_difficulty_tier(object);
    dispatch_actor_by_type_and_ai_index((u32 *)(uintptr_t)A_off_800F388, object, abilities, (uintptr_t)looks,
                                        caller_value);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initNaviObject_8016F56(r5 = object; r4, r7 and r8 go to the handlers of its kind) */
Next battleObject_initNaviObject_8016F56(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_navi_object(R4, G(BattleObject, R5), R7, R8);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseByPaused_80170C4 ── */
BattleObjectDestroyLeftovers destroy_battle_object_battleObject_destroy_80170E4(BattleObject *obj);
void windRecovery_tick(BattleObject *object, u32 linkedSpawnZ);

/* Selectors of off_80170DC (a byte offset; the ROM words, in order: 0x080170e5, 0x08017123). */
enum {
    RUN_BATTLE_OBJECT_DESTROY = 0,
    RUN_BATTLE_OBJECT_RUN_WIND_RECOVERY_STATE = 4,
};

/* Run the handler of the current phase while the battle is not paused. The selector is a byte offset into the handler table. */
void dispatch_phase_unless_paused(BattleObject *object, u32 linkedSpawnZ) {
    switch (object->CurPhase) {
    case RUN_BATTLE_OBJECT_DESTROY:
        destroy_battle_object_battleObject_destroy_80170E4(object);
        break;
    case RUN_BATTLE_OBJECT_RUN_WIND_RECOVERY_STATE:
        windRecovery_tick(object, linkedSpawnZ);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_dispatchPhaseByPaused_80170C4(r5 = the object) */
Next battleObject_dispatchPhaseByPaused_80170C4(void) {
    dispatch_phase_unless_paused(G(BattleObject, R5), R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_destroy_80170E4 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(BattleObject *battle_object);
void battle_resetCollisionState(BattleObject *battleObject);
void clear_pwr_atk_state(BattleObject *battle_object);
SlotReleaseResult release_slot_by_value(u32 value);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void clear_AI_data_and_barrier(BattleObject *battleObject);
u32 remove_actor_from_battle(BattleObject *battle_object);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);

enum { NO_CHIP_SELECTED = 0xFFFF };

/* What the last callees of the teardown leave for the caller. */

/* Tear down a battle object: clear its collision and attack state, release its
 * slot, clear its held chips and chip id, reapply its flip, clear AI data, fire
 * destroy events, and set its phase to teardown. */
BattleObjectDestroyLeftovers destroy_battle_object_battleObject_destroy_80170E4(BattleObject *obj) {
    BattleObjectDestroyLeftovers result;
    SpriteFlipResult spriteFlip;
    u32 facing;

    clear_collision_region_object_clearCollisionRegion(obj);
    clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(obj);
    battle_resetCollisionState(obj);
    clear_pwr_atk_state(obj);
    release_slot_by_value((uintptr_t)obj);

    /* No chips held and no chip selected. */
    obj->ChipsHeld = 0;
    obj->Chip = NO_CHIP_SELECTED;

    /* Reapply the object's current facing to its sprite. */
    facing = read_object_flip(obj).flipped;
    spriteFlip = set_sprite_flip_sprite_setFlip(facing, (uintptr_t)obj);
    result.spriteFrame = spriteFlip.frame;
    result.flipOrMemberCount = spriteFlip.flip;
    result.sprite = spriteFlip.sprite;

    clear_AI_data_and_barrier(obj);

    /* With Param2 clear, remove the actor from its alliance and the turn list. */
    if (obj->Param2 == 0) {
        result.flipOrMemberCount = remove_actor_from_battle(obj);
    }

    dispatch_destroy_events(obj);
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    return result;
}

/* Tear down a battle object (see destroy_battle_object_battleObject_destroy_80170E4). */
void battleObject_destroy(BattleObject *battleObject) {
    destroy_battle_object_battleObject_destroy_80170E4(battleObject);
}

Next battleObject_destroy_80170E4(void) {
    u32 object = R5;
    BattleObjectDestroyLeftovers result = destroy_battle_object_battleObject_destroy_80170E4(G(BattleObject, R5));
    R0 = BATTLE_OBJ_PHASE_TEARDOWN;
    R2 = result.flipOrMemberCount;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_runWindRecoveryState_8017122 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isTimeStop_result_battleObject_runWindRecoveryState_8017122;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battleObject_runWindRecoveryState_8017122
call_battle_isTimeStop_battleObject_runWindRecoveryState_8017122(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battleObject_runWindRecoveryState_8017122){4, result == 0};
}

SpawnedBattleObject spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *parent, u32 *slot_addr);

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

void clear_alliance_target_slot_if_self(BattleObject *battle_object);
/* generated wrapper: battle_ClearAllianceTargetSlotIfSelf_802CDD0 calls its typed function clear_alliance_target_slot_if_self directly (C values, no guest registers) */
static inline void call_battle_ClearAllianceTargetSlotIfSelf_802CDD0(BattleObject *battle_object) {
    clear_alliance_target_slot_if_self(battle_object);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battleObject_runWindRecoveryState_8017122(u32 gridX, u32 gridY,
                                                                                            u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

u32 notify_spawner_if_present(BattleObject *spawner, u32 unchanged_value);

void battle_getObjectNameID(BattleObject *battleObject);

RemoveActorScan remove_alive_actor(u32 actor_id);
/* generated wrapper: RemoveGivenAliveBattleActorFromList calls its typed function remove_alive_actor directly (C values, no guest registers) */
static inline u32 call_RemoveGivenAliveBattleActorFromList(u32 actor_id) {
    remove_alive_actor(actor_id);
    return 8;
}

FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);
typedef struct {
    u32 palette;
    u32 value;
} call_sprite_forceWhitePalette_result;
/* generated wrapper: sprite_forceWhitePalette calls its typed function force_white_palette_sprite_forceWhitePalette directly (C values, no guest registers) */
static inline call_sprite_forceWhitePalette_result call_sprite_forceWhitePalette(ObjectHeader *object) {
    FinalPaletteResult result = force_white_palette_sprite_forceWhitePalette(object);
    return (call_sprite_forceWhitePalette_result){result.palette, (u32)(uintptr_t)result.sprite};
}

enum {
    LINKED_OBJECT_PARAMS = 1,
    WIND_EFFECT_PARAMS = 3,
    WIND_EFFECT_Z_OFFSET = 0x20 << 16, /* the effect appears this far above the object */
    WIND_OBJECT_FLAG_VISIBLE = 1 << 1,
    WIND_FLASH_TIMER_BIT = 1 << 1 /* the sprite is white while this timer bit is set */
};

/* One frame of the wind-recovery state of a battle object.
 * linkedSpawnZ is the Z coordinate given to the linked object. */
void windRecovery_tick(BattleObject *object, u32 linkedSpawnZ) {
    AIData *aiData;
    s32 timer;

    /* First frame: start the recovery and spawn its objects. */
    if (object->PhaseInitialized == 0) {
        call_battle_isTimeStop_result_battleObject_runWindRecoveryState_8017122 timeStop =
            call_battle_isTimeStop_battleObject_runWindRecoveryState_8017122();
        BattleObject *effect;

        if (!timeStop.z) {
            return; /* time is stopped: try again next frame */
        }

        object->PreventAnim = 0;
        object->RelatedObject1Ptr = NULL;
        aiData = object->AIDataPtr;
        aiData->TempAttackObjectPtr = NULL;
        object->CurAnim = CUR_ANIM_SETTLE;

        /* The linked object's X is the value the time-stop check leaves, its Y the AI data address. */
        spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(timeStop.value, (uintptr_t)aiData, linkedSpawnZ,
                                                               LINKED_OBJECT_PARAMS, object,
                                                               (u32 *)&aiData->SpawnedSourceObjectPtr);

        /* Spawn the wind effect above the object. */
        effect = spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord + WIND_EFFECT_Z_OFFSET,
                                       WIND_EFFECT_PARAMS);
        effect->Timer = BATTLE_OBJECT_TIMER_TIMED_DESTROY_DELAY;
        object->Timer = BATTLE_OBJECT_TIMER_TIMED_DESTROY_DELAY;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count the timer down. */
    timer = object->Timer - 1;
    object->Timer = timer;

    if (timer < 0) {
        /* Time is up: release the panel and alliance links, then destroy the object. */
        call_battle_ClearAllianceTargetSlotIfSelf_802CDD0(object);
        call_object_removePanelReserve_battleObject_runWindRecoveryState_8017122(
            object->FuturePanelX, object->FuturePanelY, (uintptr_t)object);

        aiData = object->AIDataPtr;
        notify_spawner_if_present(aiData->SpawnedSourceObjectPtr, 0);
        battle_getObjectNameID(object);
        call_RemoveGivenAliveBattleActorFromList((uintptr_t)object);

        object->Flags &= ~WIND_OBJECT_FLAG_VISIBLE;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    } else if (timer & WIND_FLASH_TIMER_BIT) {
        /* Still running: flash white. */
        call_sprite_forceWhitePalette((ObjectHeader *)object);
    }
}

/* battleObject_runWindRecoveryState_8017122 (0x08017122) */
Next battleObject_runWindRecoveryState_8017122(void) {
    u32 object = R5;
    u32 kept4 = R4;
    u32 kept7 = R7;
    windRecovery_tick(G(BattleObject, R5), R3);
    R4 = kept4;
    R5 = object;
    R7 = kept7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runDestroyPhaseUnlessPaused_80171A6 ── */
BattlePauseQuery query_battle_paused(void);
void destroy_battle_and_mute_music(BattleObject *battle_object);
VanishRegs white_flash_vanish(BattleObject *self, u32 r1, u32 r3);
FadeEndResult step_on_fade_end(BattleObject *object);

/* Byte offsets of the destroy phases, as held in the object's CurPhase. */
enum { DESTROY_PHASE_DESTROY_AND_MUTE = 0, DESTROY_PHASE_WHITE_FLASH = 4, DESTROY_PHASE_STEP_ON_FADE_END = 8 };

/* Unless the battle is paused, run the handler for the object's current phase:
 * destroy and mute music, white flash vanish, or step once the fade ends.
 * carried_value is the incoming value that the white flash handler carries along. */
static void update_destroy_phase(BattleObject *object, u32 carried_value) {
    if (query_battle_paused().paused) {
        return;
    }

    switch (object->CurPhase) {
    case DESTROY_PHASE_DESTROY_AND_MUTE:
        destroy_battle_and_mute_music(object);
        break;
    case DESTROY_PHASE_WHITE_FLASH:
        /* the handler's first pass-through value is not read by this function's callers */
        white_flash_vanish(object, 0, carried_value);
        break;
    case DESTROY_PHASE_STEP_ON_FADE_END:
        step_on_fade_end(object);
        break;
    default:
        break; /* past the phase table: out of domain */
    }
}

/* battleObject_runDestroyPhaseUnlessPaused_80171A6(r5 = battle object) */
Next battleObject_runDestroyPhaseUnlessPaused_80171A6(void) {
    u32 saved_r4 = R4;
    update_destroy_phase(G(BattleObject, R5), R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_destroyAndMuteMusic ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObjectDestroyLeftovers destroy_battle_object_battleObject_destroy_80170E4(BattleObject *obj);
typedef struct {
    u32 first;
    u32 second;
} call_battleObject_destroy_80170E4_result;
/* generated wrapper: battleObject_destroy_80170E4 calls its typed function destroy_battle_object_battleObject_destroy_80170E4 directly (C values, no guest registers) */
static inline call_battleObject_destroy_80170E4_result call_battleObject_destroy_80170E4(BattleObject *obj) {
    BattleObjectDestroyLeftovers result = destroy_battle_object_battleObject_destroy_80170E4(obj);
    return (call_battleObject_destroy_80170E4_result){BATTLE_OBJ_PHASE_TEARDOWN, result.flipOrMemberCount};
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in);
}

/* Tear down the battle object, then call the music routine that silences the battle track.
 * musicGameState_8000784 takes the two values the destroy routine leaves behind.
 * The output registers are all left behind by the two callees. */
void destroy_battle_and_mute_music(BattleObject *battle_object) {
    call_battleObject_destroy_80170E4_result destroyed = call_battleObject_destroy_80170E4(battle_object);

    call_musicGameState_8000784(destroyed.first, destroyed.second);
}

/* battle_destroyAndMuteMusic: battle object arrives in R5; the toolkit register is not used */
Next battle_destroyAndMuteMusic(void) {
    u32 saved_r5 = R5;
    destroy_battle_and_mute_music(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_whiteFlashVanishHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isTimeStop_result_battle_whiteFlashVanishHandler;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battle_whiteFlashVanishHandler
call_battle_isTimeStop_battle_whiteFlashVanishHandler(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battle_whiteFlashVanishHandler){4, result == 0};
}

RemoveActorScan remove_alive_actor(u32 actor_id);
/* generated wrapper: RemoveGivenAliveBattleActorFromList calls its typed function remove_alive_actor directly (C values, no guest registers) */
static inline void call_RemoveGivenAliveBattleActorFromList_battle_whiteFlashVanishHandler(u32 actor_id) {
    remove_alive_actor(actor_id);
}

SpawnedBattleObject spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *parent, u32 *slot_addr);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void clear_alliance_target_slot_if_self(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 notify_spawner_if_present(BattleObject *spawner, u32 unchanged_value);
void battle_getObjectNameID(BattleObject *battleObject);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);

enum {
    VANISH_FRAMES = 0x5A,         /* frames between the vanish starting and the object being removed */
    KEEP_ANIM_NAME_FIRST = 0x173, /* NameIDs in this range keep their current animation */
    KEEP_ANIM_NAME_LAST = 0x17E,
    VANISH_EFFECT_HEIGHT = 0x200000, /* added to the object's Z coordinate for the effect */
    VANISH_EFFECT_PARAMS = 3,
    WHITE_BLINK_TIMER_BIT = 2, /* white on 2 frames out of every 4 */
    VANISH_FADE_TYPE = 4,
    VANISH_FADE_STEP = 4
};

/* Vanish an object behind a white flash. First frame (once time is not stopped): freeze its pose,
 * spawn the effects and start the timer. Every frame after: blink the sprite white. When the timer
 * runs out, release the object's target slot, panel reservation and actor list entry, fade the screen
 * and advance the phase. self is the battle object. previous_value and spawn_z are handed back, updated
 * by the steps that leave something in them. */
VanishRegs white_flash_vanish(BattleObject *self, u32 previous_value, u32 spawn_z) {
    u32 left_value = previous_value;
    u32 left_z = spawn_z;

    if (self->PhaseInitialized == 0) {
        call_battle_isTimeStop_result_battle_whiteFlashVanishHandler time_stop =
            call_battle_isTimeStop_battle_whiteFlashVanishHandler();
        left_value = time_stop.value;
        if (!time_stop.z) {
            return (VanishRegs){left_value, left_z};
        }

        self->PreventAnim = 0;
        self->RelatedObject1Ptr = NULL;
        AIData *ai_data = self->AIDataPtr;
        ai_data->TempAttackObjectPtr = NULL;

        u32 name_id = self->NameID;
        u32 name_bound = KEEP_ANIM_NAME_FIRST;
        bool keep_anim = false;
        if (name_id >= KEEP_ANIM_NAME_FIRST) {
            name_bound = KEEP_ANIM_NAME_LAST;
            keep_anim = name_id <= KEEP_ANIM_NAME_LAST;
        }
        if (!keep_anim) {
            self->CurAnim = CUR_ANIM_SETTLE;
        }

        spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(name_bound, (uintptr_t)ai_data, left_z, 1, self,
                                                               (u32 *)&self->AIDataPtr->SpawnedSourceObjectPtr);

        /* Effect above the object's position. */
        Rec_white_flash_vanish_position *position = (Rec_white_flash_vanish_position *)&self->XCoord;
        u32 x = position->unk_00;
        u32 y = position->unk_04;
        u32 z = position->unk_08 + VANISH_EFFECT_HEIGHT;
        BattleObject *effect = spawn_effect_object_0(x, y, z, VANISH_EFFECT_PARAMS);
        left_value = VANISH_FRAMES;
        left_z = z;

        effect->Timer = VANISH_FRAMES;
        self->Timer = VANISH_FRAMES;
        self->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 timer = self->Timer - 1;
    self->Timer = timer;

    if (timer >= 0) {
        if (timer & WHITE_BLINK_TIMER_BIT) {
            FinalPaletteResult palette = force_white_palette_sprite_forceWhitePalette((ObjectHeader *)self);
            left_value = palette.palette;
            left_z = (uintptr_t)palette.sprite;
        }
        return (VanishRegs){left_value, left_z};
    }

    clear_alliance_target_slot_if_self(self);

    u32 panel_x = self->FuturePanelX;
    u32 panel_y = self->FuturePanelY;
    RemovePanelReserveResult reserve = remove_panel_reserve(panel_x, panel_y, (uintptr_t)self);

    AIData *ai_data = self->AIDataPtr;
    notify_spawner_if_present(ai_data->SpawnedSourceObjectPtr, reserve.panel_flags_or_owner);

    battle_getObjectNameID(self);
    call_RemoveGivenAliveBattleActorFromList_battle_whiteFlashVanishHandler((uintptr_t)self);

    ScreenFadeResult fade = set_screen_fade(VANISH_FADE_TYPE, VANISH_FADE_STEP, 0);

    /* The second linked object takes what the fade setup left behind as its coordinates. */
    SpawnedBattleObject linked = spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(
        fade.timer, fade.fade_params, fade.slot_offset, 1, self, (u32 *)&self->AIDataPtr->SpawnedSourceObjectPtr);
    left_value = linked.list_head_or_slot_map;
    left_z = linked.z_or_pool_end;

    self->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
    return (VanishRegs){left_value, left_z};
}

Next battle_whiteFlashVanishHandler(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    VanishRegs regs = white_flash_vanish(G(BattleObject, R5), R1, R3);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_stepOnFadeEnd ── */
/* Fade status bit that makes the object flash white. */
enum { FADE_STATUS_WHITE_FLASH_MASK = 2 };

u32 screen_fade_active_flag(void);
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);

/* Values left over for the caller: from the fade check, or from the palette write when it runs. */

/* While the screen fade is running, make the sprite flicker white. Once the fade
 * has ended, move the object into its destroy state. */
FadeEndResult step_on_fade_end(BattleObject *object) {
    u32 fade_status = screen_fade_active_flag();
    FadeEndResult result = {1, 0};

    if (fade_status == 0) {
        /* Sets the state and clears action, phase and phase-initialized in one write. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return result;
    }

    /* The flash-white bit of the fade status gates the white palette. */
    if (fade_status & FADE_STATUS_WHITE_FLASH_MASK) {
        FinalPaletteResult white = force_white_palette_sprite_forceWhitePalette((ObjectHeader *)object);
        result.palette = white.palette;
        result.sprite_address = (uintptr_t)white.sprite;
    }
    return result;
}

/* object_stepOnFadeEnd(battle object) */
Next object_stepOnFadeEnd(void) {
    FadeEndResult result = step_on_fade_end(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
