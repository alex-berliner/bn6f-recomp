/*
 * overworld/story_event_steps.c
 * Steps of story events: CopyBot, beast changes, board rewards and the wait for a link partner.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── clearBeastOutState ── */
/* EVENT_F5 as the two flag bytes passed to the flag clear, and the PET effect queued here */
enum {
    EVENT_F5_BANK = 0x00,
    EVENT_F5_STATE = 0xF5,
    BEAST_OUT_PET_EFFECT = 1,
};

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);
void init_effect_state(void);
void init_struct_2001010(void);
void clear_effect_active_flag(void);
u32 ack_new_flag_byte(void);

/* clearBeastOutState: clears the two beast-out event flags, queues the PET
 * effect, reinitializes and deactivates the scenario effect state, and acks
 * the new-flag byte. effect_arg is passed through to the PET effect call. */
static void clear_beast_out_state(u32 effect_arg) {
    /* clear event flag EVENT_F5 */
    story_flag_clear_from_immediate(EVENT_F5_BANK, EVENT_F5_STATE);
    /* clear event flag EVENT_1725 */
    story_flag_clear_from_immediate(EVENT_FLAG_BANK_BEAST_OUT, EVENT_FLAG_STATE_RESET);

    do_pet_effect(BEAST_OUT_PET_EFFECT, effect_arg);
    init_effect_state();
    init_struct_2001010();
    clear_effect_active_flag();
    ack_new_flag_byte();
}

/* clearBeastOutState(effect_arg = R2) -> R0 = 0, flags from R0 */
Next clearBeastOutState(void) {
    clear_beast_out_state(R2);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── pet_exitToPetMenuReturnZero_809ADA8 ── */
u32 pet_return_to_menu(void);

/* Leaves the current PET screen: pet_returnToPetMenu ends the scenario and restores the PET menu,
 * using the current cutscene script context. */
static void exit_to_pet_menu(u32 script_cursor, u32 cutscene_state, u32 script_value, u32 script_table) {
    pet_return_to_menu();
}

/* pet_exitToPetMenuReturnZero_809ADA8: leave the current screen and return to the PET menu.
 * Always reports 0. */
Next pet_exitToPetMenuReturnZero_809ADA8(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_r9 = R9, entry_r11 = R11;
    exit_to_pet_menu(R4, R5, R6, R7);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7, R9 = entry_r9, R11 = entry_r11;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00 ── */
void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void
call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(
    u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

void setup_overworld_player_sprite(void);
/* generated wrapper: ow_player_setupOverworldSprite_809E4F8 calls its typed function setup_overworld_player_sprite directly (C values, no guest registers) */
static inline void call_sub_809E4F8(void) {
    setup_overworld_player_sprite();
}

u32 set_player_coords(u32 x, u32 y, u32 z);
u32 set_ow_player_facing_direction(u8 facing);
u32 zero_ow_player_navi_palette_index(void);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
EventFlagByte story_flag_set(u32 flag);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
u32 set_camera_xyz(u32 camera_x, u32 camera_y, u32 camera_z);

enum {
    ENTRY_MAP_OBJECT_INDEX = 0x2E, /* overworld map object spawned on entry */
    CUTSCENE_PARAM_COPYBOT_INACTIVE = 0x2D,
    CUTSCENE_PARAM_COPYBOT_ACTIVE = 0x2E
};

/* One record per CopyBot spot, layout as this function uses it */
typedef struct {
    u8 pad_00[0x20];
    u32 EventFlag; /* event flag to set on entry, 0 = none */
    u32 PlayerX;
    u32 PlayerY;
    u32 PlayerFacing;
    u32 ObjectX;
    u32 ObjectY;
    u32 ObjectParam;
} CopyBotSpawnRecord;

/* Place the player and a map object from the current CopyBot spot's spawn record, then
 * center the camera halfway between them. */
static u32 load_spawn_and_center_camera(CutsceneState *cutscene, CopyBotSpawnRecord *spawn_table) {
    GameState *game_state = eToolkit.GameStatePtr;
    CopyBotSpawnRecord *entry = &spawn_table[game_state->CopyBotSpotIndex];

    /* set up the overworld player */
    set_player_coords(entry->PlayerX, entry->PlayerY, 0);
    set_ow_player_facing_direction(entry->PlayerFacing);
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(
        entry->PlayerFacing);
    zero_ow_player_navi_palette_index();
    call_sub_809E4F8();

    spawn_overworld_map_object(ENTRY_MAP_OBJECT_INDEX, entry->ObjectX, entry->ObjectY, 0, entry->ObjectParam, 0);

    u32 event_flag = entry->EventFlag;
    if (event_flag != 0) {
        story_flag_set(event_flag);
    }

    /* the cutscene parameter depends on whether the CopyBot is active */
    u32 cutscene_param = CUTSCENE_PARAM_COPYBOT_INACTIVE;
    EventFlagByte copybot = story_flag_test_from_immediate(EVENT_COPYBOT_ACTIVE >> 8, EVENT_COPYBOT_ACTIVE & 0xFF);
    if (copybot.value & copybot.mask) {
        cutscene_param = CUTSCENE_PARAM_COPYBOT_ACTIVE;
    }
    cutscene->CutsceneParam32 = cutscene_param;

    /* the camera's position source is the bit mask left over from the flag test */
    set_camera_shake_and_source(0, copybot.mask);

    /* center the camera on the midpoint of the player and the spawned object */
    s32 sum_x = entry->PlayerX + entry->ObjectX;
    s32 sum_y = entry->PlayerY + entry->ObjectY;
    u32 centering;
    centering = sum_y >> 1;
    set_camera_xyz(sum_x >> 1, centering, 0);
    return centering;
}

/* owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(r5 = map object, r10 = toolkit) */
Next owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(void) {
    u32 saved_r4 = R4, saved_object = R5, saved_r7 = R7;
    u32 centering = load_spawn_and_center_camera(G(CutsceneState, saved_object), G(CopyBotSpawnRecord, A_byte_809ADB4));
    R2 = 0; /* camera z */
    R4 = saved_r4, R5 = saved_object, R7 = saved_r7;
    SET_FLAGS_NZ(0); /* the original ends with `mov r0, #0` */
    RETURN_TO_CALLER();
}

/* ── owPlayer_prepareCopyBotScene_809AF7C ── */
/* prototypes of the typed callees */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 set_player_coords(u32 x, u32 y, u32 z);
u32 set_ow_player_facing_direction(u8 facing);
void set_owPlayer_fixed_animation_select(u8 animation_select);
u32 zero_ow_player_navi_palette_index(void);

enum {
    SPOT_ENTRY_BYTES = 0x3C,        /* table stride for one CopyBot spot */
    PRE_COPYBOT_START_OFFSET = 0x10 /* variant used while the CopyBot event is not active */
};

/* One scene start of a byte_809ADB4 entry, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 Facing; /* also the fixed animation */
    u32 X;
    u32 Y;
    u32 Z;
} CopyBotSceneStart;

/* Picks the scene start for the current CopyBot spot (the pre-CopyBot variant unless
 * EVENT_COPYBOT_ACTIVE is set), stores it in the cutscene state, then places and poses
 * the OW player there and resets the Navi palette. */
static u32 apply_ow_player_state(CutsceneState *cutscene) {
    u32 spot = eToolkit.GameStatePtr->CopyBotSpotIndex;
    u32 start_address = A_byte_809ADB4 + SPOT_ENTRY_BYTES * spot;

    EventFlagByte flag = story_flag_test_from_immediate(EVENT_COPYBOT_ACTIVE >> 8, EVENT_COPYBOT_ACTIVE & 0xFF);
    if (!(flag.value & flag.mask)) {
        start_address += PRE_COPYBOT_START_OFFSET;
    }

    cutscene->DefaultScriptTable = start_address;

    /* the stored word, seen as the pointer it is */
    const CopyBotSceneStart *start = (const CopyBotSceneStart *)cutscene->DefaultPhaseTable;
    u32 setup;
    setup = start->Z;
    set_player_coords(start->X, start->Y, setup);
    set_ow_player_facing_direction(start->Facing);
    set_owPlayer_fixed_animation_select(start->Facing);
    zero_ow_player_navi_palette_index();
    return setup;
}

Next owPlayer_prepareCopyBotScene_809AF7C(void) {
    u32 setup = apply_ow_player_state(G(CutsceneState, R5));
    R0 = 0;
    R2 = setup;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_setupCoordTriggerRequest ── */
CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords);

enum {
    FIRST_TRIGGER_ID = 0xC0,           /* trigger id that maps to table entry 0 */
    COORD_TRIGGER_REQUEST_KIND = 0x1A, /* stored for every coordinate trigger request */
    HIGH_GROUND_HEIGHT = 0x3C,         /* lowest player height that counts as high ground */
    VARIANT_HIGH_GROUND = 2,
    VARIANT_LOW_GROUND = 3,
    LOW_GROUND_PAUSE_FRAMES = 0x18
};

/* Fill in a request based on the coordinate trigger the player is standing on.
 * Returns the player's height and the trigger's shape type. */
static u32 setup_coord_trigger_request(CutsceneState *request) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    CoordinateTrigger trigger = find_coordinate_trigger((Rec_check_player_interaction_coords *)&player->X);

    request->CutsceneParam32 = dword_809B050[(trigger.id - FIRST_TRIGGER_ID)];
    request->Unk_05 = COORD_TRIGGER_REQUEST_KIND;

    /* the variant and its pause depend on how high the player is */
    player = game_state->OverworldPlayerObjectPtr;
    s32 height = (s32)player->Z >> 16;
    bool is_high = height >= HIGH_GROUND_HEIGHT;

    request->Unk_06 = is_high ? VARIANT_HIGH_GROUND : VARIANT_LOW_GROUND;
    request->CutsceneScript4LongPauseTimer = is_high ? 0 : LOW_GROUND_PAUSE_FRAMES;
    request->CutsceneScript3LongPauseTimer = -1;

    return trigger.type;
}

Next ow_setupCoordTriggerRequest(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    u32 setup = setup_coord_trigger_request(G(CutsceneState, R5));
    R2 = setup;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_beastTransformStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ow_beastTransformStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 zero_ow_player_navi_palette_index(void);
/* generated wrapper: ZeroOWPlayerNaviPaletteIndex calls its typed function zero_ow_player_navi_palette_index directly (C values, no guest registers) */
static inline void call_ZeroOWPlayerNaviPaletteIndex_ow_beastTransformStep(void) {
    zero_ow_player_navi_palette_index();
}

u32 store_ow_player_navi_palette_index(u8 palette_index);
/* generated wrapper: SetOWPlayerNaviPaletteIndex calls its typed function store_ow_player_navi_palette_index directly (C values, no guest registers) */
static inline void call_SetOWPlayerNaviPaletteIndex(u32 palette_index) {
    store_ow_player_navi_palette_index((u8)palette_index);
}

MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} call_SpawnOverworldMapObject_result_ow_beastTransformStep;
/* generated wrapper: SpawnOverworldMapObject calls its typed function spawn_overworld_map_object directly (C values, no guest registers) */
static inline call_SpawnOverworldMapObject_result_ow_beastTransformStep
call_SpawnOverworldMapObject_ow_beastTransformStep(u32 index, u32 x, u32 y, u32 z, u32 objectId) {
    spawn_overworld_map_object(index, x, y, z, objectId, false);
    return (call_SpawnOverworldMapObject_result_ow_beastTransformStep){x, y, z};
}

/* ow_beastTransformStep: 0809B054-0809B0D8 THUMB.
 * Updates the unit's beast-form state from the controller timer. On a form change, or
 * when a beast form has no pending flag, it plays the transition sound, updates the navi
 * palette, and spawns the beast map object at the player's position. */

enum {
    BEAST_FORM_LATE = 2,  /* form once the timer has reached the threshold */
    BEAST_FORM_EARLY = 3, /* form before that */
    BEAST_FORM_TIMER_THRESHOLD = 60,
    BEAST_NAVI_PALETTE = 4,
    BEAST_SPAWN_SHIFT_XY = 0x40, /* subtracted from x, added to y */
    BEAST_SPAWN_RAISE_LATE = 0x50,
    BEAST_SPAWN_RAISE_EARLY = 0x40,

    /* used only by this step */
    BEAST_SOUND_LATE_TRANSITION = 0xE2,
    BEAST_SOUND_EARLY_TRANSITION = 0xE1,
    BEAST_MAP_OBJECT_INDEX = 0xB,
    BEAST_MAP_OBJECT_PARAM = 0x48020000 /* last spawn word of the beast map object */
};

/* Result of one step. status is 1 if nothing changed and 0 after a transition; the
 * adapter sets N/Z from it. The other three are the current form and two untouched
 * values when nothing changed, or the spawn position after a transition. */
typedef struct {
    u32 status;
    u32 y;
} BeastStepResult;

/* The overworld player object the beast controller follows. */
static OWPlayerObject *beast_object(void) {
    return eToolkit.GameStatePtr->OverworldPlayerObjectPtr;
}

/* The object's Z is 16.16 fixed point; its integer part is the timer. */
static s32 beast_timer_whole(void) {
    return (s32)beast_object()->Z >> 16;
}

/* No change: report the current form and pass the other two values through. */
static BeastStepResult unchanged_result(u32 form, u32 pass_y, u32 pass_z) {
    BeastStepResult res = {.status = 1, .y = pass_y};
    return res;
}

/* Plays the transition sound, switches the navi palette, and spawns the beast map object.
 * Positions are read before the sound call, as in the original. */
static BeastStepResult beast_transition(u32 sound_id, u32 z_raise, bool to_beast) {
    OWPlayerObject *obj = beast_object();
    u16 whole_x = obj->X >> 16;
    u32 x = whole_x - BEAST_SPAWN_SHIFT_XY;
    u16 whole_y = obj->Y >> 16;
    u32 y = whole_y + BEAST_SPAWN_SHIFT_XY;
    u16 whole_z = obj->Z >> 16;
    u32 z = whole_z + z_raise;

    call_PlaySoundEffect_ow_beastTransformStep(sound_id, y);
    if (to_beast) {
        call_SetOWPlayerNaviPaletteIndex(BEAST_NAVI_PALETTE);
    } else {
        call_ZeroOWPlayerNaviPaletteIndex_ow_beastTransformStep();
    }

    call_SpawnOverworldMapObject_result_ow_beastTransformStep spawn =
        call_SpawnOverworldMapObject_ow_beastTransformStep(BEAST_MAP_OBJECT_INDEX, x << 16, y << 16, z << 16,
                                                           BEAST_MAP_OBJECT_PARAM);
    BeastStepResult res = {.status = 0, .y = spawn.y};
    return res;
}

/* The state machine proper. unit is the beast state block. */
static BeastStepResult beast_transform_step(CutsceneState *unit, u32 pass_y, u32 pass_z) {
    /* The target form depends on whether the timer has reached the threshold. */
    u32 new_form = BEAST_FORM_EARLY;
    if (beast_timer_whole() >= BEAST_FORM_TIMER_THRESHOLD) {
        new_form = BEAST_FORM_LATE;
    }
    unit->Unk_07 = new_form;

    u32 old_form = unit->Unk_06;
    if (old_form == BEAST_FORM_LATE) {
        /* Already in this beast form: stop while the pending flag is set. */
        if (unit->OWPlayerCoordSpecialTimer != 0) {
            return unchanged_result(old_form, pass_y, pass_z);
        }
        return beast_transition(BEAST_SOUND_LATE_TRANSITION, BEAST_SPAWN_RAISE_LATE, true);
    }

    /* Form unchanged: nothing to do. */
    if (new_form == old_form) {
        return unchanged_result(old_form, pass_y, pass_z);
    }

    return beast_transition(BEAST_SOUND_EARLY_TRANSITION, BEAST_SPAWN_RAISE_EARLY, false);
}

/* Thin adapter: r5 = unit. */
Next ow_beastTransformStep(void) {
    BeastStepResult res = beast_transform_step(G(CutsceneState, R5), R2, R3);
    R2 = res.y;
    SET_FLAGS_NZ(res.status);
    RETURN_TO_CALLER();
}

/* ── ow_periodicObjectSpawner ── */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);

enum {
    SPAWN_AFTER_EXPIRY = 2,        /* Unk_06: spawn once the lifetime has run out */
    SPAWN_WHILE_ALIVE_VARIANT = 2, /* Unk_07: variant that spawns during the lifetime */
    SPAWN_PERIOD_MASK = 7,         /* spawn on every 8th armed tick */
    SPAWNED_OBJECT_INDEX = 0xB,
    SPAWNED_OBJECT_ID_BASE = 0x48000001
};

/* Values the spawner leaves for its caller: the period mask or spawn position. */
typedef struct {
    u32 maskOrX; /* period mask between spawns, player X on a spawn */
    u32 y;       /* player Y on a spawn */
    u32 z;       /* player Z on a spawn */
} PeriodicSpawnerValues;

/* Per-frame tick of the periodic overworld map-object spawner.
 *
 * The signed lifetime counts down every tick. The spawner is armed either
 * after the lifetime has run out, or (in the other mode) while it is still
 * running and the variant asks for it. While armed, a tick counter advances
 * and every 8th tick a map object is spawned at the overworld player's
 * position, with the variant folded into its object ID.
 * Values not produced on a path are returned as they were passed in. */
static PeriodicSpawnerValues periodic_object_spawn(PeriodicSpawnerValues values, CutsceneState *spawner) {
    bool armed;
    if (spawner->Unk_06 == SPAWN_AFTER_EXPIRY) {
        s32 lifetime = (s16)spawner->CutsceneScript4LongPauseTimer - 1;
        spawner->CutsceneScript4LongPauseTimer = lifetime;
        armed = lifetime <= 0;
    } else {
        s32 lifetime = (s16)spawner->CutsceneScript4LongPauseTimer - 1;
        spawner->CutsceneScript4LongPauseTimer = lifetime;
        armed = lifetime > 0 && spawner->Unk_07 == SPAWN_WHILE_ALIVE_VARIANT;
    }
    if (!armed) {
        return values;
    }

    values.maskOrX = SPAWN_PERIOD_MASK;
    if (++spawner->CutsceneScript3LongPauseTimer & SPAWN_PERIOD_MASK) {
        return values;
    }

    OWPlayerObject *player = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;
    u32 objectId = SPAWNED_OBJECT_ID_BASE | (spawner->Unk_07 << 16);
    values.maskOrX = player->X;
    values.y = player->Y;
    values.z = player->Z;

    /* The tick increment cannot overflow, so the incoming overflow is clear. */
    spawn_overworld_map_object(SPAWNED_OBJECT_INDEX, values.maskOrX, values.y, values.z, objectId, 0);
    return values;
}

/* ow_periodicObjectSpawner (0x0809B0D8)
 * inputs: r5 r10 lr; outputs: nz r1 r2 r3 r4 r5 r7; preserved: r4 r5 r6 r7 */
Next ow_periodicObjectSpawner(void) {
    PeriodicSpawnerValues values = periodic_object_spawn((PeriodicSpawnerValues){R1, R2, R3}, G(CutsceneState, R5));
    R1 = values.maskOrX;
    R2 = values.y;
    R3 = values.z;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_startCutsceneOnTriggerC0toCF_809B130 ── */
u32 start_cutscene_StartCutscene(u32 script, u32 param);
CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

enum {
    COPYBOT_TRIGGER_MIN = 0xC0,
    COPYBOT_TRIGGER_MAX = 0xCF,
    /* the two bytes of EVENT_COPYBOT_ACTIVE */
    COPYBOT_ACTIVE_FLAG_HIGH = 0x17,
    COPYBOT_ACTIVE_FLAG_LOW = 0x29,
    ENTRANCE_INTERACT_CUTSCENE_PARAM = 0x08010002
};

typedef struct {
    u32 detail;     /* shape test result, or the cutscene param once a cutscene starts */
    u32 shape_type; /* shape type of the trigger */
    u32 leftover;   /* the flag's byte address once the flag was tested, else the value passed in */
} CopybotTriggerResult;

/* If the player is standing on one of the coordinate triggers 0xC0..0xCF,
 * start a cutscene: the Copybot cutscene when EVENT_COPYBOT_ACTIVE is set,
 * otherwise the entrance-interact cutscene. */
static CopybotTriggerResult start_copybot_trigger_cutscene(u32 check_leftover) {
    CoordinateTrigger trigger = find_coordinate_trigger(
        (Rec_check_player_interaction_coords *)&eToolkit.GameStatePtr->OverworldPlayerObjectPtr->X);
    s32 trigger_id = trigger.id;
    CopybotTriggerResult outcome = {trigger.result, trigger.type, check_leftover};

    if (trigger_id < COPYBOT_TRIGGER_MIN || trigger_id > COPYBOT_TRIGGER_MAX) {
        return outcome;
    }

    EventFlagByte copybot_flag = story_flag_test_from_immediate(COPYBOT_ACTIVE_FLAG_HIGH, COPYBOT_ACTIVE_FLAG_LOW);
    outcome.leftover = copybot_flag.address;

    if (copybot_flag.value & copybot_flag.mask) {
        outcome.detail = 0;
        start_cutscene_StartCutscene(A_byte_809AFC0, outcome.detail);
    } else {
        outcome.detail = ENTRANCE_INTERACT_CUTSCENE_PARAM;
        start_cutscene_StartCutscene(A_CutsceneScriptEntranceInteract_8098384, outcome.detail);
    }
    return outcome;
}

Next ow_startCutsceneOnTriggerC0toCF_809B130(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    CopybotTriggerResult outcome = start_copybot_trigger_cutscene(R8);
    R1 = outcome.detail;
    R2 = outcome.shape_type;
    R3 = outcome.leftover;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── owPlayer_applyStepAnimTable ── */
u32 set_ow_player_facing_direction(u8 facing);
void set_owPlayer_fixed_animation_select(u8 animation_select);

/* Poses the player from the step animation table entry of the current map group:
 * copies the entry's animation and facing bytes into the cutscene state, sets the
 * player's facing and fixed animation, and clears the warp state. */
static u32 apply_step_anim_table(CutsceneState *cutscene) {
    GameState *state = eToolkit.GameStatePtr;
    const Rec_byte_809B7D4 *entry = &byte_809B7D4[state->MapGroup];
    u32 result;

    cutscene->CutsceneParam32 = entry->unk_00;

    u8 facing = entry->unk_01;
    cutscene->Unk_05 = facing;

    set_ow_player_facing_direction(facing);
    set_owPlayer_fixed_animation_select(entry->unk_02);

    eToolkit.Warp2011bb0_Ptr->WarpState = 0;

    result = 0;
    return result;
}

Next owPlayer_applyStepAnimTable(void) {
    u32 result = apply_step_anim_table(G(CutsceneState, R5));
    R0 = result;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_storeFacingDir4to7 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ow_player_facing_direction(void);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction();
}

/* ow_storeFacingDir4to7: 0809B7EC-0809B800 THUMB, bn6f asm28_0.s:3472
 *
 * Reads the overworld player's facing direction, rotates it by 4 steps
 * (mod 8), and stores the result as a byte in the overworld object.
 */
#define OW_FACING_MASK   7
#define OW_FACING_ROTATE 4

static void store_facing_dir_4to7(OverworldNPCObject *object) {
    u32 facing = call_GetOWPlayerFacingDirection();
    u32 rotated = (facing + OW_FACING_ROTATE) & OW_FACING_MASK;
    object->MovementDistance = rotated;
}

Next ow_storeFacingDir4to7(void) {
    store_facing_dir_4to7(G(OverworldNPCObject, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_mapObject_initFromTableEntry_809B800 ── */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear(u32 flag);

enum {
    SPAWNED_OBJECT_INDEX_ow_mapObject_initFromTableEntry_809B800 = 0xC, /* index argument of the map object spawn */
    OBJECT_SETUP_FIRST_EVENT_FLAG = 0x38,                               /* low byte of EVENT_38 */
    OBJECT_SETUP_SECOND_EVENT_FLAG = 0x39                               /* low byte of EVENT_39 */
};

/* What the setup leaves behind for its caller. */

/* Set up an object from its table entry: record the entry, spawn the matching
 * overworld map object, and reset the related event flags. */
static u32 init_object_from_entry(Rec_init_object_from_entry_self *self) {
    const Rec_byte_809B174 *entry = &byte_809B174[self->unk_08];
    self->unk_34 = (uintptr_t)entry;

    /* Spawn position in 16.16 fixed point, kept in the object with the spawned object's ID. */
    u32 x = entry->unk_10 << 16;
    self->unk_70 = x;
    u32 y = entry->unk_12 << 16;
    self->unk_74 = y;
    u32 z = entry->unk_14 << 16;
    self->unk_78 = z;
    u32 objectId = entry->unk_16 >> 1;
    self->unk_7C = objectId;

    /* The overflow input only feeds the spawn's flag results, which are not used here. */
    MapObjectSpawn spawn = spawn_overworld_map_object(SPAWNED_OBJECT_INDEX_ow_mapObject_initFromTableEntry_809B800, x,
                                                      y, z, objectId, false);
    self->unk_80 = (uintptr_t)spawn.object;
    self->unk_84 = entry->unk_1E;
    self->unk_8C = 0;
    self->unk_14 = 0;

    story_flag_set_from_immediate(0, OBJECT_SETUP_FIRST_EVENT_FLAG);
    EventFlagByte lastFlag = story_flag_set_from_immediate(0, OBJECT_SETUP_SECOND_EVENT_FLAG);

    u32 flagToClear = entry->unk_20; /* 0 = none */
    if (flagToClear != 0) {
        lastFlag = story_flag_clear(flagToClear);
    }

    return y;
}

/* ow_mapObject_initFromTableEntry_809B800(r5 = object) */
Next ow_mapObject_initFromTableEntry_809B800(void) {
    u32 result = init_object_from_entry(G(Rec_init_object_from_entry_self, R5));
    R2 = result;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── object_setEventFlagsLoadRecord ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* Point the object at its ROM record, then set event flags 0x38 and 0x39.
 * Returns what setting the second flag produced. */
static EventFlagByte set_event_flags_and_load_record(Rec_set_event_flags_and_load_record_object *object) {
    object->unk_34 = A_byte_809B174 + object->unk_08 * sizeof(Rec_byte_809B174);

    /* The setter takes a flag number split into high and low bytes. */
    story_flag_set_from_immediate(EVENT_38 >> 8, EVENT_38 & 0xFF);
    return story_flag_set_from_immediate(EVENT_39 >> 8, EVENT_39 & 0xFF);
}

/* object_setEventFlagsLoadRecord(r5 = object) */
Next object_setEventFlagsLoadRecord(void) {
    EventFlagByte last_flag = set_event_flags_and_load_record(G(Rec_set_event_flags_and_load_record_object, R5));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutscene_stepMoveByPhaseTableThenSound_809B890 ── */
StepResult_cutscene_addPhaseTableStepToXY_809B9EC add_phase_table_step(const Rec_add_phase_table_step_entry *table,
                                                                       u32 step_index,
                                                                       Rec_add_phase_table_step_obj *obj);
SubEntryAttr read_sub_entry_attr(ObjectHeader *obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    PHASE_FIRST = 0,
    PHASE_SECOND = 1,
    PHASE_THIRD = 2,
    SUB_ENTRY_ATTR_HIDDEN_MASK = 0x08, /* the attribute bit the hidden check tests */
    MOVER_HIDDEN_SOUND = 0x18C         /* sound played once the mover's sprite is hidden */
};

/* The mover record inside the cutscene state, layout as this function uses it. */
typedef struct {
    Rec_add_phase_table_step_obj position; /* 0x00: x, y and the step table row */
    ObjectHeader *sprite;                  /* 0x10 */
    s32 countdown;                         /* 0x14: counts down to zero, one per frame */
    u8 pad_18[4];                          /* 0x18 */
    u32 soundPlayed;                       /* 0x1C */
} PhaseMover_cutscene_stepMoveByPhaseTableThenSound_809B890;

struct PhaseStepOut {
    u32 queued;        /* 0 = all phases done, 1 = step queued */
    u32 xOrHiddenMask; /* new X position, or the hidden mask after the sprite check */
    u32 yDelta;        /* scaled Y delta of the step */
    u32 frameYOrEntry; /* frame counter, new Y position, or checked sprite sub-entry address */
};

/* Advances the frame counter and countdown, moves the mover by the current
 * phase's step, and plays the sound once when the mover's sprite is hidden.
 * When all phases are done, the X and Y delta passed in are returned unchanged. */
static struct PhaseStepOut step_phase_table(CutsceneState *state, const Rec_add_phase_table_step_entry *stepTable,
                                            u32 untouchedX, u32 untouchedYDelta) {
    struct PhaseStepOut out;

    Rec_step_phase_table_table *table = state->DefaultPhaseTable;
    PhaseMover_cutscene_stepMoveByPhaseTableThenSound_809B890 *mover =
        (PhaseMover_cutscene_stepMoveByPhaseTableThenSound_809B890 *)state->pad_70;
    /* This step uses the two long pause timers at this place as one 32-bit frame counter. */
    u32 *frameCounter = (u32 *)&state->CutsceneScript1LongPauseTimer;
    s32 frame;
    u32 phase;
    StepResult_cutscene_addPhaseTableStepToXY_809B9EC step;

    /* Advance the frame counter. */
    frame = ++*frameCounter;

    /* Count the mover's countdown down, but never below zero. */
    if (mover->countdown >= 1) {
        mover->countdown--;
    }

    /* Pick the phase from the frame counter. */
    if (frame < table->unk_18) {
        phase = PHASE_FIRST;
    } else if (frame < table->unk_1A) {
        phase = PHASE_SECOND;
    } else if (frame < table->unk_1C) {
        phase = PHASE_THIRD;
    } else {
        /* All phases finished: nothing queued. */
        out.queued = 0;
        out.xOrHiddenMask = untouchedX;
        out.yDelta = untouchedYDelta;
        out.frameYOrEntry = frame;
        return out;
    }

    /* Apply this phase's movement step. */
    step = add_phase_table_step(stepTable, phase, &mover->position);
    out.queued = 1;
    out.xOrHiddenMask = step.x;
    out.yDelta = step.dy;
    out.frameYOrEntry = step.y;

    /* Play the sound once, after the sprite check passes. */
    if (mover->soundPlayed == 0) {
        SubEntryAttr sub = read_sub_entry_attr(mover->sprite);
        out.xOrHiddenMask = SUB_ENTRY_ATTR_HIDDEN_MASK;
        out.frameYOrEntry = (uintptr_t)mover->sprite + sub.entry_offset;
        if (sub.hidden != 0) {
            mover->soundPlayed = 1;
            play_sound_effect(MOVER_HIDDEN_SOUND, step.dy);
        }
    }
    return out;
}

/* cutscene_stepMoveByPhaseTableThenSound_809B890 (r5 = cutscene state) -> r0, nz. */
Next cutscene_stepMoveByPhaseTableThenSound_809B890(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    struct PhaseStepOut out =
        step_phase_table(G(CutsceneState, R5), G(Rec_add_phase_table_step_entry, A_byte_809B8F0), R1, R2);
    R0 = out.queued, R1 = out.xOrHiddenMask, R2 = out.yDelta, R3 = out.frameYOrEntry;
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_mapObject_refreshCameraFocus_809B910 ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear(u32 flag);
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);

enum {
    CAMERA_FOCUS_FLAG_HIGH = 0,          /* high byte of both event flags below */
    CAMERA_FOCUS_FIRST_FLAG_LOW = 0x38,  /* EVENT_38 */
    CAMERA_FOCUS_SECOND_FLAG_LOW = 0x39, /* EVENT_39 */
    CAMERA_REQUEST_INITIAL_UNK_14 = 0x10
};

typedef struct {
    u32 request_address; /* the camera request record inside the object */
    Camera *camera;
} CameraFocusRefresh;

/* Sign-extended 16-bit value as 16.16 fixed point. */
static u32 fixed16_from_s16(s32 v) {
    return v << 16;
}

/* Fill this object's camera request record from the object's data block, set
 * two event flags, clear the flag named in the data block if one is given,
 * then hand the record to the camera. */
static CameraFocusRefresh refresh_camera_focus(Rec_refresh_camera_focus_obj *obj) {
    Rec_refresh_camera_focus_data *data = obj->unk_34; /* per-object data block */
    CameraFocusRefresh result;
    EventFlagByte flag_byte;
    u32 entry_flag;

    /* Focus position in 16.16 fixed point, then the remaining record fields. */
    obj->unk_70 = fixed16_from_s16(data->unk_22);
    obj->unk_74 = fixed16_from_s16(data->unk_24);
    obj->unk_78 = fixed16_from_s16(data->unk_26);
    obj->unk_7C = data->unk_28 >> 1;
    obj->unk_88 = data->unk_30;
    obj->unk_84 = CAMERA_REQUEST_INITIAL_UNK_14;
    obj->unk_8C = 0;
    obj->unk_14 = 0;

    story_flag_set_from_immediate(CAMERA_FOCUS_FLAG_HIGH, CAMERA_FOCUS_FIRST_FLAG_LOW);
    flag_byte = story_flag_set_from_immediate(CAMERA_FOCUS_FLAG_HIGH, CAMERA_FOCUS_SECOND_FLAG_LOW);

    entry_flag = data->unk_32;
    if (entry_flag != 0) {
        flag_byte = story_flag_clear(entry_flag);
    }

    obj->unk_09 = 0;
    result.request_address = (uintptr_t)&obj->unk_70;
    result.camera = set_camera_shake_and_source(1, result.request_address);
    return result;
}

Next ow_mapObject_refreshCameraFocus_809B910(void) {
    CameraFocusRefresh r = refresh_camera_focus(G(Rec_refresh_camera_focus_obj, R5));
    R2 = (u32)(uintptr_t)r.camera;
    SET_FLAGS_NZ(0); /* the original ends by zeroing its return value: N = 0, Z = 1 */
    RETURN_TO_CALLER();
}

/* ── cutscene_stepMoveByPhaseTable_809B974 ── */
enum {
    MOVE_SOUND_EFFECT = 0x18D, /* sound effect played once per scripted move */
    /* phase = how many of the table's three frame thresholds have been reached */
    PHASE_START = 0,
    PHASE_PAST_FIRST_THRESHOLD = 1,
    PHASE_PAST_SECOND_THRESHOLD = 2,
    PHASE_PAST_THIRD_THRESHOLD = 3
};

/* The mover record inside the cutscene state; layout as this function uses it. */
typedef struct {
    Rec_add_phase_table_step_obj position; /* 0x00: X, Y and the step table row */
    u8 pad_10[8];
    s32 FramesLeft;  /* 0x18 */
    u32 SoundPlayed; /* 0x1C */
} CutsceneMover;

StepResult_cutscene_addPhaseTableStepToXY_809B9EC add_phase_table_step(const Rec_add_phase_table_step_entry *table,
                                                                       u32 step_index,
                                                                       Rec_add_phase_table_step_obj *obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* cutscene_stepMoveByPhaseTable_809B974: advance a scripted move by one frame.
 * Counts down the move timer (sets the done byte once it has run out), picks the
 * current phase from the frame count and the table's three thresholds, adds that
 * phase's step to the position, and plays the move sound once.
 * Returns the step's new position and Y delta. */
static StepResult_cutscene_addPhaseTableStepToXY_809B9EC cutscene_step_move_by_phase_table(
    Rec_cutscene_step_move_by_phase_table_obj *obj, const Rec_add_phase_table_step_entry *step_table) {
    Rec_cutscene_step_move_by_phase_table_table *thresholds = obj->unk_34;
    CutsceneMover *mover = (CutsceneMover *)((CutsceneState *)obj)->pad_70;
    s32 frames_left;
    s32 frame;
    u32 phase = PHASE_START;
    StepResult_cutscene_addPhaseTableStepToXY_809B9EC step;

    /* Advance the frame counter and count down the move timer. */
    obj->unk_14++;
    frames_left = mover->FramesLeft;
    if (frames_left < 1) {
        obj->unk_09 = 1; /* timer ran out */
    } else {
        mover->FramesLeft = frames_left - 1;
    }

    frame = obj->unk_14;
    if (frame >= thresholds->unk_2A) {
        phase = PHASE_PAST_FIRST_THRESHOLD;
        if (frame >= thresholds->unk_2C) {
            phase = PHASE_PAST_SECOND_THRESHOLD;
            if (frame >= thresholds->unk_2E) {
                phase = PHASE_PAST_THIRD_THRESHOLD;
            }
        }
    }

    /* Apply this frame's step of the move. */
    step = add_phase_table_step(step_table, phase, &mover->position);

    /* Play the move sound the first time through. */
    if (mover->SoundPlayed == 0) {
        mover->SoundPlayed = 1;
        play_sound_effect(MOVE_SOUND_EFFECT, step.dy);
    }

    return step;
}

/* cutscene_stepMoveByPhaseTable_809B974(r5 = object) -> flags NZ from the final mov r0,#1 */
Next cutscene_stepMoveByPhaseTable_809B974(void) {
    StepResult_cutscene_addPhaseTableStepToXY_809B9EC step = cutscene_step_move_by_phase_table(
        G(Rec_cutscene_step_move_by_phase_table_obj, R5), G(Rec_add_phase_table_step_entry, A_byte_809B9CC));
    R2 = step.dy;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── cutscene_addPhaseTableStepToXY_809B9EC ── */
/* Result of one phase-table step: the updated X and Y positions and the scaled
 * Y delta. */

enum {
    STEPS_PER_PHASE = 4,      /* step pairs in one phase row of the table */
    POSITION_DELTA_SHIFT = 14 /* scales a signed-byte delta to the position's fixed point */
};

/* Advance a cutscene mover's X/Y position by one step of a phase table.
 * table:      step pairs (dx, dy), one row per phase
 * step_index: step within the current phase's row
 * obj:        mover record holding X, Y and the current phase */
StepResult_cutscene_addPhaseTableStepToXY_809B9EC add_phase_table_step(const Rec_add_phase_table_step_entry *table,
                                                                       u32 step_index,
                                                                       Rec_add_phase_table_step_obj *obj) {
    const Rec_add_phase_table_step_entry *entry = &table[obj->unk_0C * STEPS_PER_PHASE + step_index];

    /* Sign-extend each delta, then scale it. */
    u32 dx = entry->unk_00 << POSITION_DELTA_SHIFT;
    u32 dy = entry->unk_01 << POSITION_DELTA_SHIFT;

    u32 x = obj->unk_00 + dx;
    obj->unk_00 = x;

    u32 y = obj->unk_04 + dy;
    obj->unk_04 = y;

    StepResult_cutscene_addPhaseTableStepToXY_809B9EC result = {x, dy, y};
    return result;
}

Next cutscene_addPhaseTableStepToXY_809B9EC(void) {
    StepResult_cutscene_addPhaseTableStepToXY_809B9EC step =
        add_phase_table_step(G(Rec_add_phase_table_step_entry, R3), R4, G(Rec_add_phase_table_step_obj, R6));
    R2 = step.dy;
    RETURN_TO_CALLER();
}

/* ── battle_loadBeastSpDmg_809BA14 ── */
/* Beast special damage values kept in the cutscene state block. */
enum { BEAST_SP_DMG_COUNT_MAX = 0x10 };

/* Read the beast special damage parameters from the cutscene state.
 * The count is capped at 16; values compared as signed, so negative
 * counts pass through unchanged. */
BeastSpDmg load_beast_sp_dmg(void) {
    /* the block starts right where the overworld map object pointer list ends */
    Rec_load_beast_sp_dmg_block *block =
        (Rec_load_beast_sp_dmg_block *)(&eToolkit.CutsceneStatePtr->owMapObjectPtrs_44 + 1);
    BeastSpDmg result;

    result.value_00 = block->unk_00;
    result.value_04 = block->unk_04;
    result.value_08 = block->unk_08;
    result.value_0C = block->unk_0C;

    s32 count = block->unk_14;
    if (count > BEAST_SP_DMG_COUNT_MAX) {
        count = BEAST_SP_DMG_COUNT_MAX;
    }
    result.count = count;
    return result;
}

/* battle_loadBeastSpDmg_809BA14() -> r0..r3 = values, r4 = capped count
 * (r5/r6 are saved and restored by the original, so they stay unchanged) */
Next battle_loadBeastSpDmg_809BA14(void) {
    BeastSpDmg dmg = load_beast_sp_dmg();
    R0 = dmg.value_00;
    R1 = dmg.value_04;
    R2 = dmg.value_08;
    R3 = dmg.value_0C;
    R4 = dmg.count;
    RETURN_TO_CALLER();
}

/* ── ow_warpTableSpawnAndTeleport ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear(u32 flag);
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
u32 set_player_coords(u32 x, u32 y, u32 z);

enum {
    FORCE_WARP_EVENT_FLAG = 0x128, /* while set, the forced warp entry is used */
    WARP_FIRST_EVENT_FLAG = 0x38,  /* both are set when a warp object is spawned */
    WARP_SECOND_EVENT_FLAG = 0x39,
    FORCED_WARP_INDEX = 3,
    WARP_ENTRY_COUNT = 0x10,
    WARP_MAP_OBJECT_INDEX = 0xC, /* index given to the spawned map object */
    WARP_CAMERA_SHAKE_EFFECT = 1
};

/* Game state up to the map that was left, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x0C];
    u16 PrevMapId; /* map group/number that was left */
} WarpGameState;

/* What the last step of the warp leaves for the caller. */
typedef struct {
    u32 playerY;
    u32 playerZ;
} WarpTeleportResult;

/* Find which warp entry matches the map transition that just happened. */
static u32 find_warp_index(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 prev_map = ((const WarpGameState *)game_state)->PrevMapId;
    u32 cur_map = game_state->MapId;
    const Rec_byte_809BE6C *route = byte_809BE6C;
    u32 index = 0;

    while (route->unk_02 != cur_map || route->unk_00 != prev_map) {
        route += 1;
        index++;
    }
    return index;
}

/* Spawn the warp's map object, set up the warp work data and point the camera at it. */
static void spawn_warp_object(Rec_spawn_warp_object_warper *warper, u32 index) {
    /* the warp work data is inside the warper object */
    Rec_spawn_warp_object_warp *warp = (Rec_spawn_warp_object_warp *)&warper->unk_70;
    const Rec_byte_809BA30 *entry = &byte_809BA30[index];
    warp->unk_1C = (uintptr_t)entry;

    /* 16.16 fixed-point position */
    u32 x = entry->unk_00 << 16;
    warp->unk_00 = x;
    u32 y = entry->unk_02 << 16;
    warp->unk_04 = y;
    u32 z = entry->unk_04 << 16;
    warp->unk_08 = z;
    u32 object_id = entry->unk_06 >> 1;
    warp->unk_0C = object_id;

    /* the overflow flag is clear at this point */
    MapObjectSpawn spawn = spawn_overworld_map_object(WARP_MAP_OBJECT_INDEX, x, y, z, object_id, 0);
    warp->unk_10 = (uintptr_t)spawn.object;
    warp->unk_14 = entry->unk_0E;
    warper->unk_14 = 0;

    story_flag_set_from_immediate(WARP_FIRST_EVENT_FLAG >> 8, WARP_FIRST_EVENT_FLAG & 0xFF);
    story_flag_set_from_immediate(WARP_SECOND_EVENT_FLAG >> 8, WARP_SECOND_EVENT_FLAG & 0xFF);

    u32 flag_to_clear = entry->unk_10;
    if (flag_to_clear != 0) {
        story_flag_clear(flag_to_clear);
    }

    set_camera_shake_and_source(WARP_CAMERA_SHAKE_EFFECT, (uintptr_t)warp);
}

/* Pick the warp entry (forced while the force-warp event flag is set), spawn its
 * object if the index is valid, then place the player at the saved coordinates. */
static WarpTeleportResult warp_spawn_and_teleport(Rec_spawn_warp_object_warper *warper) {
    u32 index;
    EventFlagByte forced = story_flag_test_from_immediate(FORCE_WARP_EVENT_FLAG >> 8, FORCE_WARP_EVENT_FLAG & 0xFF);
    if ((forced.value & forced.mask) != 0) {
        index = FORCED_WARP_INDEX;
    } else {
        index = find_warp_index();
    }
    warper->unk_08 = index;

    if ((s32)index < WARP_ENTRY_COUNT) {
        spawn_warp_object(warper, index);
    }

    GameState *game_state = eToolkit.GameStatePtr;
    WarpTeleportResult result;
    u32 player_x = game_state->PlayerX;
    result.playerY = game_state->PlayerY;
    result.playerZ = game_state->PlayerZ;
    set_player_coords(player_x, result.playerY, result.playerZ);
    return result;
}

/* ow_warpTableSpawnAndTeleport(r5 = warper object, r10 = toolkit) */
Next ow_warpTableSpawnAndTeleport(void) {
    WarpTeleportResult result = warp_spawn_and_teleport(G(Rec_spawn_warp_object_warper, R5));
    R2 = result.playerZ;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutscene_stepMoveByPhaseTableUntilEnd_809BEC0 ── */
StepResult_cutscene_addPhaseTableStepToXY_809B9EC add_phase_table_step(const Rec_add_phase_table_step_entry *table,
                                                                       u32 step_index,
                                                                       Rec_add_phase_table_step_obj *obj);

enum {
    PHASE_COUNT = 3 /* movement phases described by one phase table */
};

/* layout as this function uses it: the frame at which each movement phase ends */
typedef struct {
    u8 pad_00[0x8];
    u16 PhaseEndFrame[PHASE_COUNT];
} MovePhaseTable;

/* layout as this function uses it: the mover record that the phase step moves */
typedef struct {
    u8 pad_00[0x14];
    s32 Timer; /* countdown, stops at 0 */
    u8 pad_18[0x4];
    const MovePhaseTable *PhaseTable;
} PhaseMover;

/* layout as this function uses it: the cutscene state that owns the mover record */
typedef struct {
    u8 pad_00[0x14];
    u32 StepCounter; /* frames stepped so far */
    u8 pad_18[0x58];
    PhaseMover Mover;
} PhaseMoveState;

typedef struct {
    u32 queued;  /* 1: a phase step was applied, 0: the table has run out */
    u32 y_delta; /* scaled Y delta of a step, else the incoming value */
} PhaseStepResult;

/* Count one frame and move the mover by the step of the current phase,
 * until the step counter is past the last phase's end frame. */
static PhaseStepResult step_phase_table_until_end(PhaseMoveState *state, const Rec_add_phase_table_step_entry *steps,
                                                  u32 incoming_y_delta) {
    PhaseMover *mover = &state->Mover;
    const MovePhaseTable *table = mover->PhaseTable;

    /* Advance the step counter once per call. */
    state->StepCounter++;

    /* Count the timer down, but never below zero. */
    s32 timer = mover->Timer;
    if (timer >= 1) {
        mover->Timer = timer - 1;
    }

    /* Find the first phase whose end frame is still ahead. */
    u32 counter = state->StepCounter;
    for (u32 phase = 0; phase < PHASE_COUNT; phase++) {
        if ((s32)counter < table->PhaseEndFrame[phase]) {
            StepResult_cutscene_addPhaseTableStepToXY_809B9EC step =
                add_phase_table_step(steps, phase, (Rec_add_phase_table_step_obj *)mover);
            return (PhaseStepResult){1, step.dy};
        }
    }

    /* Past the last phase: the table is finished. */
    return (PhaseStepResult){0, incoming_y_delta};
}

Next cutscene_stepMoveByPhaseTableUntilEnd_809BEC0(void) {
    PhaseStepResult res =
        step_phase_table_until_end(G(PhaseMoveState, R5), G(Rec_add_phase_table_step_entry, A_byte_809BF04), R2);
    R0 = res.queued;
    R2 = res.y_delta;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_loadEnterMapEntry ── */
/* Table of enter-map entries at byte_809BF24, 0x1C bytes each. */
#define ENTER_MAP_NO_FADE             0xFF
#define ENTER_MAP_DEFAULT_FADE_PARAM2 0x10

/* lastFadeValue: the fade byte if there is no fade, else the default fade param 2.
 * gameState: the game-state pointer. */

/* Copy the table entry for the map index stored in the map entry into the map entry,
 * then, if the entry has a fade byte, set the game's fade parameters. */
static u32 load_enter_map_entry(GameState *mapEntry) {
    u32 out;
    u32 index = mapEntry->MapGroup;
    const Rec_byte_809BF24 *entry = &byte_809BF24[index];

    /* Store the table entry pointer, then copy three transition bytes from the table entry. */
    mapEntry->SavedRealWorldCoords_FacingDirection_MapId = (uintptr_t)entry;
    mapEntry->MapNumber = entry->unk_13;
    mapEntry->GameProgress = entry->unk_10;
    mapEntry->MapSubArea = entry->unk_11;

    GameState *gameState = eToolkit.GameStatePtr;
    u8 fadeParam1 = entry->unk_12;

    if (fadeParam1 != ENTER_MAP_NO_FADE) {
        gameState->EnterMapFadeType = fadeParam1;
        gameState->EnterMapFadeParam2 = ENTER_MAP_DEFAULT_FADE_PARAM2;
    }
    out = (uintptr_t)gameState;
    return out;
}

/* Adapter: R5 holds the map entry; returns the last fade value in R1 and the game state in R2. */
Next ow_loadEnterMapEntry(void) {
    u32 res = load_enter_map_entry(G(GameState, R5));
    R2 = res;
    SET_FLAGS_NZ(0); /* the final move of 0 sets N and Z */
    RETURN_TO_CALLER();
}

/* ── start_resetProgressAndPetNavi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(void);
/* generated wrapper: writeCurPETNaviToS2001c04_Unk07_80010c6 calls its typed function write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6 directly (C values, no guest registers) */
static inline void call_writeCurPETNaviToS2001c04_Unk07_80010c6(void) {
    write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6();
}

EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void store_game_progress(u32 slot);
EventFlagByte story_flag_clear(u32 flag);
u32 set_cur_pet_navi_SetCurPETNavi(u8 navi);
ReloadNaviResult reload_with_frame(void);
void reset_pet_navi_setup(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                          u32 entry_r12);

enum {
    CONFIGURED_GAME_PROGRESS = 0x80, /* progress value the script step jumps to */
    PROGRESS_ARCHIVE_SLOT = 0        /* buffer slot that keeps the old progress */
};

/* Reset game progress and set up the PET navi from the script step's settings block:
 * the navi id, the flag that gates the progress reset and the flag to clear (0 = none).
 * The caller_* values are only handed on to the navi reload and setup. */
static void reset_progress_and_pet_navi(CutsceneState *cutscene, u32 caller_value_a, u32 caller_value_b,
                                        u32 caller_value_d, u32 caller_value_e, u32 caller_value_f) {
    Rec_reset_progress_and_pet_navi_params *params =
        (Rec_reset_progress_and_pet_navi_params *)cutscene->DefaultPhaseTable;

    /* If the gate flag and EVENT_120 are both set, archive the progress and jump ahead */
    EventFlagByte gate = story_flag_test(params->unk_16);
    if ((gate.value & gate.mask) != 0) {
        EventFlagByte event = story_flag_test_from_immediate(EVENT_120 >> 8, EVENT_120 & 0xFF);
        if ((event.value & event.mask) != 0) {
            store_game_progress(PROGRESS_ARCHIVE_SLOT);
            eToolkit.GameStatePtr->GameProgress = CONFIGURED_GAME_PROGRESS;
        }
    }

    /* Clear the event flag named in the settings block, if any */
    params = (Rec_reset_progress_and_pet_navi_params *)cutscene->DefaultPhaseTable;
    u32 clear_flag = params->unk_18;
    if (clear_flag != 0) {
        story_flag_clear(clear_flag);
    }

    /* Select the navi and reload its stats and setup */
    call_writeCurPETNaviToS2001c04_Unk07_80010c6();
    set_cur_pet_navi_SetCurPETNavi(params->unk_14);

    u32 cutscene_address = (uintptr_t)cutscene;
    reload_with_frame();
    reset_pet_navi_setup(caller_value_a, cutscene_address, caller_value_b, (uintptr_t)params, caller_value_d,
                         caller_value_e, caller_value_f);
}

/* start_resetProgressAndPetNavi(r5 = cutscene state, r10 = toolkit, r4, r6, r8, r9, r11, r12) -> Z set */
Next start_resetProgressAndPetNavi(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    reset_progress_and_pet_navi(G(CutsceneState, R5), R4, R6, R9, R11, R12);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── bbs_grantPostMailAndMarkRead_809C09C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reqBBS_read_state(void);
/* generated wrapper: reqBBS_8140974 calls its typed function reqBBS_read_state directly (C values, no guest registers) */
static inline u32 call_reqBBS_8140974(void) {
    return reqBBS_read_state();
}

AddMailResult add_mail_entry(u32 raw_id);

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag_sub_809C09C(u32 flag) {
    story_flag_clear(flag);
}

EventFlagByte story_flag_set(u32 flag);
typedef struct {
    u32 mask;
    u32 address;
} call_SetEventFlag_result_sub_809C09C;
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline call_SetEventFlag_result_sub_809C09C call_SetEventFlag_sub_809C09C(u32 flag) {
    EventFlagByte result = story_flag_set(flag);
    return (call_SetEventFlag_result_sub_809C09C){result.mask, result.address};
}

/* Event flag bases for BBS posts: one block of flags per board, indexed by
 * the post number plus the board offset returned by reqBBS_8140974. */
#define BBS_MAIL_BASE       0x1CA0
#define BBS_POST_FLAG_CLEAR 0x1D20
#define BBS_POST_FLAG_SET   0x1DA0

/* Flag/mail id for this post: base + post number (byte 6 of the script
 * entry) + the current board's offset. */
static u32 bbs_post_id(u32 base, CutsceneState *entry) {
    u32 board_offset = call_reqBBS_8140974();
    return base + entry->Unk_06 + board_offset;
}

/* Send the mail tied to a BBS post; if byte 7 of the entry is set, also
 * swap the post's flags (clear one, set the other). */
static void send_bbs_post_mail(CutsceneState *entry) {
    add_mail_entry(bbs_post_id(BBS_MAIL_BASE, entry));

    if (entry->Unk_07 == 0) {
        return;
    }

    call_ClearEventFlag_sub_809C09C(bbs_post_id(BBS_POST_FLAG_CLEAR, entry));
    call_SetEventFlag_sub_809C09C(bbs_post_id(BBS_POST_FLAG_SET, entry));
}

Next bbs_grantPostMailAndMarkRead_809C09C(void) {
    send_bbs_post_mail(G(CutsceneState, R5));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── camera_restartWithScriptHead ── */
u32 set_cutscene_camera_script(u32 script_ptr);

/* Byte positions in the camera script head built in byte_20065E0 */
enum {
    SCRIPT_HEAD_START = 0,
    SCRIPT_HEAD_COORD0_LO = 1,
    SCRIPT_HEAD_COORD0_HI = 2,
    SCRIPT_HEAD_COORD1_LO = 3,
    SCRIPT_HEAD_COORD1_HI = 4,
    SCRIPT_HEAD_COORD2_LO = 5,
    SCRIPT_HEAD_COORD2_HI = 6,
    SCRIPT_HEAD_TRIGGER = 7
};

enum { CAMERA_SCRIPT_TRIGGER_BYTE = 8 };

/* Cutscene state as this function uses it: the address of the coordinate data and the copy it keeps */
typedef struct {
    u8 pad_00[0x4];
    const Rec_camera_restart_with_script_head_script_data *ScriptData;
    u8 pad_08[0x68];
    const Rec_camera_restart_with_script_head_script_data *ScriptDataCopy;
} CameraRestartCutsceneState;

/* Prepare the cutscene camera script buffer from the coordinate data the cutscene
 * state points to, flag the camera script as active, and load the script.
 * Returns the value SetCutsceneCameraScript hands back. */
static u32 camera_restart_with_script_head(CutsceneState *cutscene) {
    CameraRestartCutsceneState *source = (CameraRestartCutsceneState *)cutscene;
    const Rec_camera_restart_with_script_head_script_data *script_data = source->ScriptData;
    source->ScriptDataCopy = script_data;

    u8 *buf = byte_20065E0;
    buf[SCRIPT_HEAD_START] = 0;

    /* Pack the upper half of each coordinate, shifted left by 4, into two bytes */
    u32 coord = (script_data->unk_00 >> 16) << 4;
    buf[SCRIPT_HEAD_COORD0_LO] = coord;
    buf[SCRIPT_HEAD_COORD0_HI] = coord >> 8;

    coord = (script_data->unk_04 >> 16) << 4;
    buf[SCRIPT_HEAD_COORD1_LO] = coord;
    buf[SCRIPT_HEAD_COORD1_HI] = coord >> 8;

    coord = (script_data->unk_08 >> 16) << 4;
    buf[SCRIPT_HEAD_COORD2_LO] = coord;
    buf[SCRIPT_HEAD_COORD2_HI] = coord >> 8;

    buf[SCRIPT_HEAD_TRIGGER] = CAMERA_SCRIPT_TRIGGER_BYTE;

    cutscene->CutsceneCameraScriptActive = 1;
    cutscene->CutsceneCameraScriptPtr = (uintptr_t)buf;

    /* Load the script into the camera system */
    return set_cutscene_camera_script((uintptr_t)buf);
}

Next camera_restartWithScriptHead(void) {
    R2 = camera_restart_with_script_head(G(CutsceneState, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_player_updateCoords_809C7FC ── */
void move_overworld_player(u32 new_x, u32 new_y, u32 new_z);

/* The Y and Z coordinates handed to the player relocation, which callers of the
 * update still receive. */
typedef struct {
    u32 y;
    u32 z;
} OwPlayerCoordUpdateResult;

/* Per-frame overworld player-object callback: relocate the player to the
 * (X, Y, Z) held in the object's coordinate block. */
static OwPlayerCoordUpdateResult ow_run_player_coord_update(Rec_ow_run_player_coord_update_player *player) {
    Rec_ow_run_player_coord_update_coords *coords = player->unk_70;
    u32 x = coords->unk_00;
    OwPlayerCoordUpdateResult result;

    result.y = coords->unk_04;
    result.z = coords->unk_08;
    move_overworld_player(x, result.y, result.z);
    return result;
}

Next ow_player_updateCoords_809C7FC(void) {
    OwPlayerCoordUpdateResult result = ow_run_player_coord_update(G(Rec_ow_run_player_coord_update_player, R5));
    R2 = result.z;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_setFixedAnimationFromLookup ── */
void set_owPlayer_fixed_animation_select(u8 animation_select);

/* Apply the player's fixed overworld animation: the state block the player
 * points at holds an index into the table of animation ids at dword_809C82C
 * (1, 3, 5, 7). */
static void setFixedAnimationFromLookup(Rec_setFixedAnimationFromLookup_player *player) {
    Rec_setFixedAnimationFromLookup_state *state = player->unk_70;
    u8 pose_index = state->unk_0C;

    set_owPlayer_fixed_animation_select(dword_809C82C[pose_index]);
}

/* owPlayer_setFixedAnimationFromLookup(r5 = player, r10 = context) -> nz, r4, r5, r7 */
Next owPlayer_setFixedAnimationFromLookup(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    setFixedAnimationFromLookup(G(Rec_setFixedAnimationFromLookup_player, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    SET_FLAGS_NZ(0); /* mov r0, #0: Z set, N clear */
    RETURN_TO_CALLER();
}

/* ── loadWorkByteFromStepTable_809C830 ── */
/* loadWorkByteFromStepTable_809C830 -- copy one lookup byte into the work object.
 *
 * The work object points to a state block that holds two selector bytes:
 * the first picks one of the four words of the step table, the second picks a
 * byte within that word. The byte is stored in the work object. The byte index,
 * the picked word and the state block are also handed back to the caller.
 */

static u8 *lookup_work_byte(CutsceneState *work) {
    u8 *out;

    /* the state block pointer lies in a part of CutsceneState the header leaves unnamed */
    Rec_lookup_work_byte_state *state = *(Rec_lookup_work_byte_state **)work->pad_70;
    u8 *table_word = off_809C850[state->unk_0C];
    u32 byte_index = state->unk_0D;

    work->Unk_05 = table_word[byte_index];

    out = table_word;
    return out;
}

Next loadWorkByteFromStepTable_809C830(void) {
    u8 *out = lookup_work_byte(G(CutsceneState, R5));
    R2 = (u32)(uintptr_t)out;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── setByte6FromByte5Table_809C870 ── */
/* setByte6FromByte5Table_809C870: 0809C870-0809C890 THUMB
 * Copies a lookup-table byte into the object's second byte field.
 * The table is indexed by the object's first byte at +5 and stores the result at +6. */
static void update_object_level_from_table(Rec_update_object_level_from_table_object *object) {
    u8 table_index = object->unk_05;
    u8 table_value = byte_809C884[table_index];
    object->unk_06 = table_value;
}

/* setByte6FromByte5Table_809C870(r5 = object) -> nothing (r0 is clobbered and set to 0 by the original) */
Next setByte6FromByte5Table_809C870(void) {
    update_object_level_from_table(G(Rec_update_object_level_from_table_object, R5));
    RETURN_TO_CALLER();
}

/* ── ow_applyCutsceneDirOffset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PlayerPos read_player_position(void);
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} call_ow_getPlayerPosition_result;
/* generated wrapper: ow_getPlayerPosition calls its typed function read_player_position directly (C values, no guest registers) */
static inline call_ow_getPlayerPosition_result call_ow_getPlayerPosition(void) {
    PlayerPos result = read_player_position();
    return (call_ow_getPlayerPosition_result){result.x, result.y, result.z};
}

enum {
    COORD_FRACTION_BITS = 16 /* positions are 16.16 fixed point */
};

/* The object the cutscene state points to for the facing direction (layout as this function uses it). */
typedef struct {
    u8 pad_00[0x0C];
    u8 Facing;
} CutsceneFacingSource;

/* Read the player's position, add the offset selected by the cutscene's
 * facing direction and the actor's slot byte, and return the sum in 16.16
 * fixed point with the fraction cleared. The actor is passed through. */
CutsceneDirOffsetResult cutscene_dir_offset(OverworldMapObject *actor) {
    CutsceneDirOffsetResult res;

    call_ow_getPlayerPosition_result pos = call_ow_getPlayerPosition();
    u32 playerX = pos.x >> COORD_FRACTION_BITS;
    u32 playerY = pos.y >> COORD_FRACTION_BITS;
    u32 playerZ = pos.z >> COORD_FRACTION_BITS;

    /* The pointer to the facing source lies in an unnamed part of the cutscene state. */
    CutsceneFacingSource *facingSource = *(CutsceneFacingSource **)eCutsceneState.pad_70;
    u32 facing = facingSource->Facing;

    /* One row of offsets per facing direction, one entry per actor slot. */

    const CutsceneDirOffset *offset = &off_809C8CC[facing][actor->Param1];

    res.x = (playerX + offset->X) << COORD_FRACTION_BITS;
    res.y = (playerY + offset->Y) << COORD_FRACTION_BITS;
    res.z = (playerZ + offset->Z) << COORD_FRACTION_BITS;
    res.actor = actor;
    return res;
}

/* ow_applyCutsceneDirOffset(r5 = actor, r10 = context) -> r1 r2 r3 r5 */
Next ow_applyCutsceneDirOffset(void) {
    CutsceneDirOffsetResult res = cutscene_dir_offset(G(OverworldMapObject, R5));
    R1 = res.x;
    R2 = res.y;
    R3 = res.z;
    R5 = (u32)(uintptr_t)res.actor;
    RETURN_TO_CALLER();
}

/* ── cutscene_clearEntryEventFlags_809C940 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag_sub_809C940(u32 flag) {
    story_flag_clear(flag);
}

/* Clear the event flag given by the entry flag word of the record that the
 * cutscene state points to. The caller's map object is handed back unchanged. */
OverworldMapObject *clear_cutscene_entry_flags(OverworldMapObject *mapObject) {
    /* the record pointer sits just past the map object pointers, in a gap of CutsceneState */
    Rec_clear_cutscene_entry_flags_cutsceneState *entryRecord =
        *(Rec_clear_cutscene_entry_flags_cutsceneState **)eCutsceneState.pad_70;

    /* the whole word is the flag argument (entry flag bitfield) */
    call_ClearEventFlag_sub_809C940(entryRecord->unk_14);
    return mapObject;
}

Next cutscene_clearEntryEventFlags_809C940(void) {
    R5 = (u32)(uintptr_t)clear_cutscene_entry_flags(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_setEventFlagFromStruct ── */
EventFlagByte story_flag_set(u32 flag);

/* e_setEventFlagFromStruct: raise the event flag recorded in an object's state block.
 *
 * The object holds a pointer to a state block, and the block holds the id of the
 * event flag to set. Returns what setting the flag reports about the flag's byte.
 * The original ends by loading zero, which is what callers see in the N/Z flags
 * (N clear, Z set). */
static EventFlagByte set_event_flag_from_struct(Rec_set_event_flag_from_struct_object *object) {
    Rec_set_event_flag_from_struct_state *state = object->unk_70;
    return story_flag_set(state->unk_10);
}

/* inputs: r5 r10 lr; clobbers: c v r0 lr */
Next e_setEventFlagFromStruct(void) {
    EventFlagByte flag = set_event_flag_from_struct(G(Rec_set_event_flag_from_struct_object, R5));
    SET_FLAGS_NZ(0); /* mov r0, #0 after the call */
    RETURN_TO_CALLER();
}

/* ── overworldCoordInteractionUpdate_809C968 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool player_advance_allowed(void);
/* generated wrapper: check_playerCanAdvanceForward_8034C36 calls its typed function player_advance_allowed directly (C values, no guest registers) */
static inline bool call_check_playerCanAdvanceForward_8034C36(void) {
    bool result = player_advance_allowed();
    return ((u32)result) == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_overworldCoordInteractionUpdate_809C968(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);

u32 start_cutscene_StartCutscene(u32 script, u32 param);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_overworldCoordInteractionUpdate_809C968(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_overworldCoordInteractionUpdate_809C968(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

enum {
    /* Event flags, each as its group and index within the group. */
    INTERACTION_ENABLED_FLAG_GROUP = 2,
    INTERACTION_ENABLED_FLAG_INDEX = 0x24,
    VALUE_RECORDED_FLAG_GROUP = 1,
    VALUE_RECORDED_FLAG_INDEX = 0xB9,
    CONTACT_ARMED_FLAG_GROUP = 1,
    CONTACT_ARMED_FLAG_INDEX = 0xBA,

    PLAYER_COORD_VALUE_OFFSET = 0x83, /* where the player object keeps the chosen coord value */
    COORD_VALUE_MIN = 0x30,
    COORD_VALUE_MAX = 0x33,
    COORD_MAP_GROUP_MIN = 0x80,
    COORD_MAP_GROUP_BASE = 0x90,
    COORD_KEY_ITEM = 0x2C
};

/* Player object byte holding the recorded coord value; layout as this function uses it. */
typedef struct {
    u8 pad_00[PLAYER_COORD_VALUE_OFFSET];
    u8 CoordValue;
} CoordPlayerRecord;

/* One interaction of a map, one per coord value; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xD];
    u8 KeyLevel;
    u8 pad_0E[2];
    u32 BlockingFlag;
    u8 pad_14[4];
} CoordInteractionEntry;

/* Z is clear when the flag is set. */
static bool immediate_flag_set(u32 group, u32 index) {
    return !call_TestEventFlagFromImmediate_overworldCoordInteractionUpdate_809C968(group, index);
}

static bool event_flag_set(u32 flag) {
    return !call_TestEventFlag(flag);
}

static bool cutscene_running(void) {
    return !call_IsCutsceneScriptNonNull();
}

static bool can_advance_forward(void) {
    return !call_check_playerCanAdvanceForward_8034C36();
}

static void clear_interaction_flags(void) {
    call_ClearEventFlagFromImmediate_overworldCoordInteractionUpdate_809C968(CONTACT_ARMED_FLAG_GROUP,
                                                                             CONTACT_ARMED_FLAG_INDEX);
    call_ClearEventFlagFromImmediate_overworldCoordInteractionUpdate_809C968(VALUE_RECORDED_FLAG_GROUP,
                                                                             VALUE_RECORDED_FLAG_INDEX);
}

/* No value recorded yet. If the player is on an interaction tile with a valid value,
 * remember that value and set the "recorded" flag. Returns the sound parameter,
 * which recording a value replaces with the record's offset. */
static u32 first_contact(u32 sound_param) {
    u32 mapGroup = eToolkit.GameStatePtr->MapGroup;
    if (mapGroup < COORD_MAP_GROUP_MIN || cutscene_running()) {
        clear_interaction_flags();
        return sound_param;
    }

    GameState *gameState = eToolkit.GameStatePtr;
    u32 coordValue = gameState->CoordInteractionValue;
    if (coordValue < COORD_VALUE_MIN || coordValue > COORD_VALUE_MAX) {
        clear_interaction_flags();
        return sound_param;
    }

    ((CoordPlayerRecord *)&eOWPlayerObject)->CoordValue = coordValue;
    call_SetEventFlagFromImmediate(VALUE_RECORDED_FLAG_GROUP, VALUE_RECORDED_FLAG_INDEX);
    return PLAYER_COORD_VALUE_OFFSET;
}

/* Value recorded and contact armed. If the tile has a script and the key item
 * condition is met, start its cutscene; otherwise play the "can't jack in" sound.
 * Once an entry is looked up, the sound parameter is the size of an entry. */
static u32 second_contact(u32 sound_param) {
    GameState *gameState = eToolkit.GameStatePtr;
    if (gameState->CoordInteractionValue != 0) {
        clear_interaction_flags();
        return sound_param;
    }

    u8 recordedValue = ((CoordPlayerRecord *)&eOWPlayerObject)->CoordValue;
    gameState = eToolkit.GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;

    /* Two-level table: by map group (offset from the first one), then by map number. */
    const CoordInteractionEntry *const *mapTable =
        (const CoordInteractionEntry *const *)off_809C0F0[(mapGroup - COORD_MAP_GROUP_BASE)];
    const CoordInteractionEntry *entries = mapTable[mapNumber];
    if (entries == NULL) {
        clear_interaction_flags();
        return sound_param;
    }

    u32 entrySize = sizeof(CoordInteractionEntry);
    const CoordInteractionEntry *entry = &entries[recordedValue - COORD_VALUE_MIN];
    if (event_flag_set(entry->BlockingFlag)) {
        clear_interaction_flags();
        return entrySize;
    }

    CheckKeyItemResult key = check_key_item_CheckKeyItem(COORD_KEY_ITEM);
    s32 requiredKeyLevel = entry->KeyLevel + 1;
    if (key.item_count < requiredKeyLevel) {
        u32 sound = call_PlaySoundEffect_overworldCoordInteractionUpdate_809C968(SOUND_CANT_JACK_IN, entrySize);
        clear_interaction_flags();
        return sound;
    }

    start_cutscene_StartCutscene(A_byte_809C354, (uintptr_t)entry);
    clear_interaction_flags();
    return entrySize;
}

/* Runs the coord interaction for this frame. The sound parameter is passed in and
 * returned, changed when a coord value gets recorded or an entry is looked up. */
u32 overworld_coord_interaction_update(u32 sound_param) {
    if (!can_advance_forward() || !immediate_flag_set(INTERACTION_ENABLED_FLAG_GROUP, INTERACTION_ENABLED_FLAG_INDEX)) {
        clear_interaction_flags();
        return sound_param;
    }

    if (!immediate_flag_set(VALUE_RECORDED_FLAG_GROUP, VALUE_RECORDED_FLAG_INDEX)) {
        return first_contact(sound_param);
    }

    if (!immediate_flag_set(CONTACT_ARMED_FLAG_GROUP, CONTACT_ARMED_FLAG_INDEX)) {
        call_SetEventFlagFromImmediate(CONTACT_ARMED_FLAG_GROUP, CONTACT_ARMED_FLAG_INDEX);
        return sound_param;
    }

    return second_contact(sound_param);
}

Next overworldCoordInteractionUpdate_809C968(void) {
    R2 = overworld_coord_interaction_update(R2);
    RETURN_TO_CALLER();
}

/* ── ow_testMapRecordEventFlag_809CA40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_809CA40(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    FIRST_RECORD_INDEX = 0x30,
    LAST_RECORD_INDEX = 0x33,
    FIRST_TABLE_MAP_GROUP_ow_testMapRecordEventFlag_809CA40 = 0x90 /* map group of the first entry in off_809C0F0 */
};

/* One map record, layout as this function uses it: only the event flag is read. */
typedef struct {
    u8 pad_00[0x10];
    u32 EventFlag;
    u8 pad_14[0x4];
} MapEventRecord;

/* Result of the map-entry check. `stride` is the record size on paths that reach the
 * record lookup, otherwise the value passed in. */

/* Checks whether the event flag of one of the current map's records is set.
 * Only indices FIRST_RECORD_INDEX..LAST_RECORD_INDEX have a record. Returns 1 if the flag is set, else 0.
 * `stride_in` is returned unchanged on the early-out paths. */
MapEntryCheck check_map_entry_flag(u32 index, u32 stride_in) {
    MapEntryCheck result = {0, stride_in};

    /* signed range check */
    if (index < FIRST_RECORD_INDEX || index > LAST_RECORD_INDEX) {
        return result;
    }

    /* Two-level table: first by map group, then by map number. */
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;
    const MapEventRecord *const *map_record_lists =
        (const MapEventRecord *const *)off_809C0F0[map_group - FIRST_TABLE_MAP_GROUP_ow_testMapRecordEventFlag_809CA40];
    const MapEventRecord *records = map_record_lists[map_number];

    /* No record list for this map: nothing to check. */
    if (records == NULL) {
        return result;
    }

    const MapEventRecord *record = &records[index - FIRST_RECORD_INDEX];
    u32 event_flag = record->EventFlag;

    result.stride = sizeof(MapEventRecord);
    /* The test is true when the flag is clear. */
    if (call_TestEventFlag_sub_809CA40(event_flag)) {
        result.found = 0;
    } else {
        result.found = 1;
    }
    return result;
}

/* ow_testMapRecordEventFlag_809CA40(r0 = index, r2 = stride) -> r0 = found (0/1), r2 = stride; NZ from r0 */
Next ow_testMapRecordEventFlag_809CA40(void) {
    MapEntryCheck check = check_map_entry_flag(R0, R2);
    R0 = check.found;
    R2 = check.stride;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_lookupScenarioTileData_809CA84 ── */
enum {
    FIRST_TABLE_MAP_GROUP = 0x90, /* map group of the first row of the tile table */
    FIRST_TILE_RECORD_ID = 0x30   /* player's byte value that selects the first record */
};

/* layout as this function uses it: the overworld player object's byte that picks the tile record */
typedef struct {
    u8 pad_00[131];
    u8 TileRecordId;
} OWPlayerTileRecordView;

/* layout as this function uses it: the ROM tile table has one row per map group,
 * each row points to one record array per map number (or NULL) */
typedef Rec_tile_lookup_tile_ptr *const *MapGroupTileRow;

/* Look up the player's entry in the current map's tile data table.
 * Returns 0 when the map has no table; otherwise the byte at offset 0xD of the
 * player's record, plus 1. On a hit the record stride is returned too; on a miss
 * the stride passed in is returned unchanged. */
struct TileLookupResult tile_lookup(u32 prev_stride) {
    struct TileLookupResult res;
    res.value = 0;
    res.stride = prev_stride;

    u8 record_id = ((const OWPlayerTileRecordView *)&eOWPlayerObject)->TileRecordId;
    GameState *game_state = eToolkit.GameStatePtr;
    s32 group_row = game_state->MapGroup - FIRST_TABLE_MAP_GROUP;
    u8 map_number = game_state->MapNumber;

    const MapGroupTileRow *tile_table = (const MapGroupTileRow *)off_809C0F0;
    Rec_tile_lookup_tile_ptr *records = tile_table[group_row][map_number];

    if (records != NULL) {
        res.stride = sizeof(*records);
        res.value = records[record_id - FIRST_TILE_RECORD_ID].unk_0D + 1;
    }

    return res;
}

/* ow_lookupScenarioTileData_809CA84(r10 = toolkit) -> r0, r2; preserves r4-r7 */
Next ow_lookupScenarioTileData_809CA84(void) {
    struct TileLookupResult res = tile_lookup(R2);
    R0 = res.value;
    R2 = res.stride;
    RETURN_TO_CALLER();
}

/* ── pet_runEffect0AndChatbox30 ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);
u32 set_effect_bit_if_active(u32 caller_value);
u32 set_flag2001010_bit7(u32 current_value);

/* Script index for the PET chatbox message shown by this routine. */
#define PET_EFFECT0_CHATBOX_SCRIPT 0x1E

/* Runs PET effect 0, sets the top bit of the two effect state bytes if they are active,
 * shows the chatbox script, then resets the state of the caller's object and clears its
 * backup of the next Y position. Returns 0.
 * size is set from the last chatbox_runScript_impl call. */
static u32 run_pet_effect0_and_chatbox30(u32 effect_arg, u16 *text_archive, OverworldNPCObject *object, u32 *size) {
    do_pet_effect(0, effect_arg);
    u32 state_value = set_effect_bit_if_active(0);
    set_flag2001010_bit7(state_value);

    *size = reset_and_run_chatbox_script(text_archive, PET_EFFECT0_CHATBOX_SCRIPT).size;

    object->CurState = NPC_CUR_STATE_INIT;
    object->NextYBackup = 0;
    return 0;
}

/* doPETEffect0AndChatbox30 entry point (r2 = effect argument, r5 = object). */
Next pet_runEffect0AndChatbox30(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7; /* the original pops these on return */
    R0 = run_pet_effect0_and_chatbox30(R2, G(u16, A_eTextScript2033404), G(OverworldNPCObject, R5), &R2);
    SET_FLAGS_NZ(R0);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── petNaviSelectDialogStep ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(void);
u32 set_cur_pet_navi_SetCurPETNavi(u8 navi);

enum {
    CHATBOX_FLAG_SELECT_ACTIVE = 0x8, /* clear: the dialog is over */
    CHATBOX_FLAG_SHOW_PROMPT = 0x100,

    DIALOG_STEP_START = 0,
    DIALOG_STEP_UNAVAILABLE = 1,
    DIALOG_STEP_PROMPT = 2,

    UNAVAILABLE_TEXT_SCRIPT = 0x1F,
    SELECT_PROMPT_TEXT_SCRIPT = 0x20,

    /* event flag 0x163 (EVENT_163), passed as two bytes */
    NAVI_SELECT_EVENT_HIGH = 0x1,
    NAVI_SELECT_EVENT_LOW = 0x63,

    DEFAULT_PET_NAVI = 0
};

/* Run a text script from the pet-navi select archive, store the next dialog
 * step in the dialog object, and return 0. */
static u32 run_text_and_set_step(Rec_pet_navi_select_dialog_step_dialog *dialog, u16 *textArchive, u32 scriptIdx,
                                 u32 nextStep, u32 *size) {
    *size = reset_and_run_chatbox_script(textArchive, scriptIdx).size;
    dialog->unk_08 = nextStep;
    return 0;
}

/* Test event flag EVENT_163. */
static bool event_163_is_set(void) {
    EventFlagByte flag = story_flag_test_from_immediate(NAVI_SELECT_EVENT_HIGH, NAVI_SELECT_EVENT_LOW);
    return (flag.value & flag.mask) != 0;
}

/* One step of the pet-navi selection dialog. Returns 1 when the dialog is done, else 0.
 * size is set from the last chatbox_runScript_impl call; it stays as it is when there is none. */
static u32 pet_navi_select_dialog_step(Rec_pet_navi_select_dialog_step_dialog *dialog, u16 *textArchive, u32 *size) {
    /* Active flag clear: nothing to select, the dialog is done. */
    if (chatbox_mask_eFlags(CHATBOX_FLAG_SELECT_ACTIVE) == 0) {
        return 1;
    }

    /* Prompt flag set: show the selection prompt. */
    if (chatbox_mask_eFlags(CHATBOX_FLAG_SHOW_PROMPT) != 0) {
        return run_text_and_set_step(dialog, textArchive, SELECT_PROMPT_TEXT_SCRIPT, DIALOG_STEP_PROMPT, size);
    }

    if (chatbox_get_state() == 0) {
        if (event_163_is_set()) {
            /* Event set: make the default navi the current one, then start over. */
            write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6();
            set_cur_pet_navi_SetCurPETNavi(DEFAULT_PET_NAVI);
            dialog->unk_70 = 0;
            return run_text_and_set_step(dialog, textArchive, SELECT_PROMPT_TEXT_SCRIPT, DIALOG_STEP_START, size);
        }
        /* Event clear: show the "not available" text. */
        return run_text_and_set_step(dialog, textArchive, UNAVAILABLE_TEXT_SCRIPT, DIALOG_STEP_UNAVAILABLE, size);
    }

    if (event_163_is_set()) {
        return run_text_and_set_step(dialog, textArchive, UNAVAILABLE_TEXT_SCRIPT, DIALOG_STEP_UNAVAILABLE, size);
    }
    return run_text_and_set_step(dialog, textArchive, SELECT_PROMPT_TEXT_SCRIPT, DIALOG_STEP_START, size);
}

/* petNaviSelectDialogStep(r5 = dialog) -> r0 */
Next petNaviSelectDialogStep(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = pet_navi_select_dialog_step(G(Rec_pet_navi_select_dialog_step_dialog, R5), G(u16, A_eTextScript2033404), &R2);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_waitLink ── */
void clear_word_200AD04(void);
u32 reset_state_for_new_battle(u32 battleType);
LinkStateCode probe_link_state(u32 first_context, u32 second_context);
u32 store_byte_word_200AD04(u8 value);
void chatbox_runScript_impl(u16 *archive, u32 script_idx);
u32 store_second_halfword(u16 value);

enum {
    LINK_WAIT_TIMEOUT_FRAMES = 240,      /* countdown started on the first call */
    BATTLE_WAIT_LINK_TEXT_SCRIPT = 0x22, /* text script queued when the link wait ends with the flag set */
};

/* Wait for the link partner before a battle. Returns 1 while the caller should keep waiting, 0 once done.
 * link_word gets the word that the link reset or the link probe leaves. */
static u32 battle_waitLink_step(Rec_battle_waitLink_step_state *state, u32 *link_word) {
    u32 startChatbox = 1;

    /* first call: reset the battle/link state and start the countdown */
    if (state->unk_70 == 0) {
        state->unk_70 = 1;
        clear_word_200AD04();
        *link_word = reset_state_for_new_battle(0);
        store_second_halfword(LINK_WAIT_TIMEOUT_FRAMES);
        return 1;
    }

    LinkStateCode link = probe_link_state(startChatbox, (uintptr_t)state);
    *link_word = link.sound_or_compare_mask;
    if (link.code != 0) {
        u32 delay = word_200AD06;

        startChatbox = 0;
        /* count down before reporting that the wait is over */
        if (delay != 0) {
            word_200AD06 = delay - 1;
            return 1;
        }
    }

    store_byte_word_200AD04(startChatbox);
    state->unk_08 = startChatbox;
    if (startChatbox != 0) {
        chatbox_runScript_impl(eTextScript2033404, BATTLE_WAIT_LINK_TEXT_SCRIPT);
    }
    return 0;
}

/* battle_waitLink(r5 = state) -> r0 = still waiting */
Next battle_waitLink(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7, entryR12 = R12;
    R0 = battle_waitLink_step(G(Rec_battle_waitLink_step_state, R5), &R2);
    R4 = entryR4, R5 = entryR5, R6 = entryR6, R7 = entryR7, R12 = entryR12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── pet_confirmNaviSelect ── */
bool link_partner_choice_missing(Rec_close_navi_select_battle_obj *menu);
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_pet_confirmNaviSelect(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_pet_confirmNaviSelect(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(void);
/* generated wrapper: writeCurPETNaviToS2001c04_Unk07_80010c6 calls its typed function write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6 directly (C values, no guest registers) */
static inline void call_writeCurPETNaviToS2001c04_Unk07_80010c6_pet_confirmNaviSelect(void) {
    write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6();
}

u32 set_cur_pet_navi_SetCurPETNavi(u8 navi);
/* generated wrapper: SetCurPETNavi calls its typed function set_cur_pet_navi_SetCurPETNavi directly (C values, no guest registers) */
static inline void call_SetCurPETNavi_pet_confirmNaviSelect(u32 navi) {
    set_cur_pet_navi_SetCurPETNavi((u8)navi);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_pet_confirmNaviSelect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void chatbox_runScript_impl(u16 *archive, u32 script_idx);
/* generated wrapper: chatbox_runScript calls its typed function chatbox_runScript_impl directly (C values, no guest registers) */
static inline void call_chatbox_runScript_pet_confirmNaviSelect(u16 *archive, u32 script_idx) {
    chatbox_runScript_impl(archive, script_idx);
}

void reset_comm_hardware(void);
/* generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 calls its typed function reset_comm_hardware directly (C values, no guest registers) */
static inline void call_link_resetHardwareAndClearLinkBuffers_81440D8_pet_confirmNaviSelect(void) {
    reset_comm_hardware();
}

enum {
    PETCONFIRM_RANGE_COUNT = 7,        /* cursor ranges, one word each */
    PETCONFIRM_RANGE_SPAN = 0xF,       /* each range covers 15 cursor values */
    PETCONFIRM_CHATBOX_FLAG = 0x8,     /* chatbox event flag that marks a confirm */
    PETCONFIRM_CANCEL_KEY = 0x2,       /* joypad bit that cancels the selection */
    PETCONFIRM_NAVI_EVENT_HIGH = 0x01, /* EVENT_163, high byte */
    PETCONFIRM_NAVI_EVENT_LOW = 0x63,  /* EVENT_163, low byte */
    PETCONFIRM_SELECT_SOUND = 0x8D,
    PETCONFIRM_ACCEPT_TEXT_SCRIPT = 0x23,
    PETCONFIRM_CANCEL_TEXT_SCRIPT = 0x20
};

/* layout as this function uses it: the menu state that keeps the confirmed cursor value */
typedef struct {
    u8 pad_00[0x30];
    u32 ConfirmedCursor;
} PetNaviSelectMenu;

/* Ends the navi selection: reset the link hardware and mark the step done. */
static void close_navi_select(Rec_close_navi_select_battle_obj *battle_obj) {
    call_link_resetHardwareAndClearLinkBuffers_81440D8_pet_confirmNaviSelect();
    battle_obj->unk_08 = 1;
}

/* Confirms the navi under the cursor. Returns 0xFF-style "handled" as 0 and
 * "nothing to do" as 1, matching the original return values. */
static u32 confirm_navi_select(Rec_close_navi_select_battle_obj *battle_obj) {
    /* Link camera check failed: clear the done flag and report not handled. */
    if (link_partner_choice_missing(battle_obj)) {
        battle_obj->unk_08 = 0;
        return 0;
    }

    /* The confirm flag is not set for this menu: nothing to confirm. */
    if (call_chatbox_mask_eFlags2009F38_pet_confirmNaviSelect(PETCONFIRM_CHATBOX_FLAG)) {
        return 1;
    }

    u32 cursor = battle_obj->unk_74;

    /* Find the cursor range that contains the current cursor value. */
    for (u32 range = 0; range < PETCONFIRM_RANGE_COUNT; range++) {
        s32 range_start = byte_809CCF8[range];
        if ((s32)cursor < range_start || (s32)cursor >= range_start + PETCONFIRM_RANGE_SPAN) {
            continue;
        }

        /* A navi was picked: record it and start the navi change. */
        u32 navi_id = byte_809CD18[range];
        PetNaviSelectMenu *menu = (PetNaviSelectMenu *)eToolkit.S2001c04_Ptr;
        menu->ConfirmedCursor = cursor;
        battle_obj->unk_78 = navi_id;

        call_SetEventFlagFromImmediate_pet_confirmNaviSelect(PETCONFIRM_NAVI_EVENT_HIGH, PETCONFIRM_NAVI_EVENT_LOW);
        call_writeCurPETNaviToS2001c04_Unk07_80010c6_pet_confirmNaviSelect();

        Chatbox *pet_state = eToolkit.ChatboxPtr;
        pet_state->TextParam1 = navi_id;
        call_SetCurPETNavi_pet_confirmNaviSelect(navi_id);
        call_PlaySoundEffect_pet_confirmNaviSelect(PETCONFIRM_SELECT_SOUND, (uintptr_t)pet_state);
        call_chatbox_runScript_pet_confirmNaviSelect(eTextScript2033404, PETCONFIRM_ACCEPT_TEXT_SCRIPT);

        close_navi_select(battle_obj);
        return 0;
    }

    /* No range matched: cancel if the cancel key is pressed. */
    u16 keys = eToolkit.JoypadPtr->Pressed;
    if ((keys & PETCONFIRM_CANCEL_KEY) == 0) {
        return 1;
    }

    call_PlaySoundEffect_pet_confirmNaviSelect(SOUND_UNSELECT_68, A_byte_809CCF8);
    call_writeCurPETNaviToS2001c04_Unk07_80010c6_pet_confirmNaviSelect();
    call_chatbox_runScript_pet_confirmNaviSelect(eTextScript2033404, PETCONFIRM_CANCEL_TEXT_SCRIPT);

    close_navi_select(battle_obj);
    return 0;
}

/* pet_confirmNaviSelect(r5 = battle object, r8/r9/r11/r12 passed through) -> r0 */
Next pet_confirmNaviSelect(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r12 = R12;
    R0 = confirm_navi_select(G(Rec_close_navi_select_battle_obj, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R12 = saved_r12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_runGlobalScript21 ── */

enum {
    GLOBAL_SCRIPT_INDEX = 0x21 /* entry of the global text-script archive that this function runs */
};

/* Run the global text script 0x21 from the global text-script archive.
 * Always returns 0. */
static u32 chatbox_run_global_script_21(u16 *archive) {
    chatbox_runScript_impl(archive, GLOBAL_SCRIPT_INDEX);
    return 0;
}

/* chatbox_runGlobalScript21: 0809CD34-0809CD44 THUMB
 * inputs: r10 lr; outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr; preserved: r4 r5 r6 r7 */
Next chatbox_runGlobalScript21(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = chatbox_run_global_script_21(G(u16, A_eTextScript2033404));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_endScenarioEffect ── */
void init_effect_state(void);
void init_struct_2001010(void);
void clear_effect_active_flag(void);
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);
u32 ack_new_flag_byte(void);

enum {
    TEARDOWN_PET_EFFECT = 1, /* PET effect queued when a scenario effect ends */
};

typedef struct {
    bool carry; /* carry and overflow as the PET effect left them */
    bool overflow;
} EndScenarioEffectResult;

/* Teardown for the overworld scenario effect: queues the PET effect,
 * resets the effect state, clears the work struct, clears the active
 * flag, and acknowledges the new flag byte. The sound argument is passed
 * through to the PET effect. */
static EndScenarioEffectResult end_scenario_effect(u32 sound_arg) {
    PetEffectFlags pet_flags = do_pet_effect(TEARDOWN_PET_EFFECT, sound_arg);
    init_effect_state();
    init_struct_2001010();
    clear_effect_active_flag();
    ack_new_flag_byte();

    return (EndScenarioEffectResult){pet_flags.carry, pet_flags.overflow};
}

Next ow_endScenarioEffect(void) {
    EndScenarioEffectResult result = end_scenario_effect(R2);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_pollLinkStateThenRunScript31_809CD60 ── */
void clear_word_200AD04(void);
u32 reset_state_for_new_battle(u32 battleType);
u32 store_second_halfword(u16 value);
LinkStateCode probe_link_state(u32 first_context, u32 second_context);
u32 store_byte_word_200AD04(u8 value);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
void chatbox_runScript_impl(u16 *archive, u32 script_idx);

enum {
    LINK_EXIT_TIMEOUT_FRAMES = 0xF0, /* longest wait for the link to go idle */
    LINK_EXIT_EVENT_FLAG = 0x163,    /* EVENT_163 */
    LINK_EXIT_TEXT_SCRIPT = 0x31     /* closing chatbox script of the link battle */
};

/* Leaving a link battle: on the first frame reset the battle state and start the
 * countdown. After that, wait for the link to go idle (or for the countdown to run
 * out), then clear the link event flag and start the closing chatbox script.
 * Returns 1 while still waiting, 0 once the script has started. link_word gets the word that the link reset or the link probe leaves. */
static u32 update_link_battle_exit(Rec_battle_waitLink_step_state *state, u32 *link_word) {
    u8 linkIdle;

    if (state->unk_70 == 0) {
        state->unk_70 = 1;
        clear_word_200AD04();
        *link_word = reset_state_for_new_battle(0);
        store_second_halfword(LINK_EXIT_TIMEOUT_FRAMES); /* countdown halfword after word_200AD04 */
        return 1;
    }

    LinkStateCode link = probe_link_state(1, (uintptr_t)state);
    *link_word = link.sound_or_compare_mask;
    if (link.code == 0) {
        linkIdle = 1;
    } else {
        linkIdle = 0;
        u32 countdown = word_200AD06;
        if (countdown != 0) {
            word_200AD06 = countdown - 1;
            return 1;
        }
    }

    store_byte_word_200AD04(linkIdle);
    state->unk_08 = linkIdle;
    story_flag_clear_from_immediate(LINK_EXIT_EVENT_FLAG >> 8, LINK_EXIT_EVENT_FLAG & 0xFF);
    chatbox_runScript_impl(eTextScript2033404, LINK_EXIT_TEXT_SCRIPT);
    return 0;
}

/* battle_pollLinkStateThenRunScript31_809CD60(r5 = state) -> r0 = still busy, N/Z of it; r4-r7 and r12 are preserved */
Next battle_pollLinkStateThenRunScript31_809CD60(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR12 = R12;
    R0 = update_link_battle_exit(G(Rec_battle_waitLink_step_state, R5), &R2);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R12 = savedR12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript1F_809CDC4 ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);

enum {
    AREA_TEXT_SCRIPT = 0x1F /* script of the archive that this function runs */
};

/* Runs one chatbox text script from the given archive. Always returns 0.
 * size is set from the last chatbox_runScript_impl call. */
static u32 run_chatbox_script_1f(u16 *archive, u32 *size) {
    *size = reset_and_run_chatbox_script(archive, AREA_TEXT_SCRIPT).size;
    return 0;
}

/* chatbox_runScript1F_809CDC4(void) -> r0 = 0 */
Next chatbox_runScript1F_809CDC4(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = run_chatbox_script_1f(G(u16, A_eTextScript2033404), &R2);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── petNaviGrantElementFolderEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_petNaviGrantElementFolderEvent(void) {
    return read_cur_pet_navi().navi;
}

void copy_navi_stats_to_first_navi(void);
ReloadNaviResult reload_with_frame(void);
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void);
ElementFolderOutcome try_give_element_folder(u32 skip_check);

/* generated wrapper: chatbox_runScript calls its typed function chatbox_runScript_impl directly (C values, no guest registers) */
static inline void call_chatbox_runScript_petNaviGrantElementFolderEvent(u16 *archive, u32 script_idx) {
    chatbox_runScript_impl(archive, script_idx);
}

enum {
    /* outcome codes of the folder grant; 0 means there is nothing to announce */
    GRANT_OUTCOME_NONE = 0,
    GRANT_OUTCOME_ALTERNATE_A = 0x10,
    GRANT_OUTCOME_ALTERNATE_B = 0xF,

    /* chatbox scripts announcing the grant */
    GRANT_SCRIPT_ALTERNATE_A = 0x32,
    GRANT_SCRIPT_DEFAULT = 0x33,
    GRANT_SCRIPT_ALTERNATE_B = 0x34,
};

/* Refreshes the current PET navi's stats, tries to grant the element folder, and
 * shows the matching chatbox message if the grant reports an outcome.
 *
 * Navi 0 refreshes by copying stat fields to the first navi; any other navi
 * reloads its base stats. The stat boosts are applied on top afterwards. */
static void grant_element_folder_event(void) {
    if (call_GetCurPETNavi_petNaviGrantElementFolderEvent() == 0) {
        copy_navi_stats_to_first_navi();
    } else {
        reload_with_frame();
    }

    reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();

    ElementFolderOutcome outcome = try_give_element_folder(0);
    if (outcome.code == GRANT_OUTCOME_NONE) {
        return;
    }

    u32 script_index;
    if (outcome.code == GRANT_OUTCOME_ALTERNATE_A) {
        script_index = GRANT_SCRIPT_ALTERNATE_A;
    } else if (outcome.code == GRANT_OUTCOME_ALTERNATE_B) {
        script_index = GRANT_SCRIPT_ALTERNATE_B;
    } else {
        script_index = GRANT_SCRIPT_DEFAULT;
    }

    call_chatbox_runScript_petNaviGrantElementFolderEvent(eTextScript2033404, script_index);
}

/* Always returns 0; N/Z come from that result, C/V stay as the last callee left them. */
Next petNaviGrantElementFolderEvent(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    grant_element_folder_event();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_checkLinkPartnerCamera ── */
LinkStateCode probe_link_state(u32 first_context, u32 second_context);
u32 last_compared_result(LinkSlotWords *words);
ModeLookupResult mode_table_lookup(void);

enum { LINK_PROBE_CONTEXT = 1, UNSET_LINK_SLOT_WORD = 0xA6C0 };

/* Ask whether the link partner's choice has arrived; if it has, store it as the menu's cursor.
 * Returns 0 when the cursor was stored, else 1. */
bool link_partner_choice_missing(Rec_close_navi_select_battle_obj *menu) {
    if (probe_link_state(LINK_PROBE_CONTEXT, (uintptr_t)menu).code != 0) {
        return true;
    }
    LinkSlotWords words;
    if (last_compared_result(&words) == UNSET_LINK_SLOT_WORD) {
        return true;
    }
    ModeLookupResult slot = mode_table_lookup();
    if (slot.is_empty) {
        return true;
    }
    menu->unk_74 = slot.partner_slot_value;
    return false;
}

/* battle_checkLinkPartnerCamera(r5 = navi select menu) -> r0, flags from it */
Next battle_checkLinkPartnerCamera(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r12 = R12;
    R0 = link_partner_choice_missing(G(Rec_close_navi_select_battle_obj, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R12 = saved_r12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── pet_copyNaviStatsFieldsToFirstNavi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_pet_copyNaviStatsFieldsToFirstNavi(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Stat ids copied between NAVI slots, from the ROM table at A_byte_809CE84.
 * The list ends at the 0xFFFFFFFF sentinel. */
static const u32 navi_stat_ids[] = {0x2D, 0x2E, 0x2F, 0x30, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0xFFFFFFFF};
#define NAVI_STAT_LIST_END 0xFFFFFFFFu
#define NAVI_STAT_MAX      10

/* Read each stat of the currently selected PET NAVI (the NAVI id is the byte
 * at +7 of the NAVI struct that the toolkit points to at +0x40), then write
 * those values into the first NAVI slot. */
void copy_navi_stats_to_first_navi(void) {
    u32 source_navi = eToolkit.S2001c04_Ptr->CurPETNaviId;
    u32 saved[NAVI_STAT_MAX];
    u32 i;

    /* Read every stat into a local buffer first. */
    for (i = 0; navi_stat_ids[i] != NAVI_STAT_LIST_END; i++) {
        saved[i] = call_GetCurPETNaviStatsByte(source_navi, navi_stat_ids[i]);
    }

    /* Then write them to NAVI slot 0. */
    for (i = 0; navi_stat_ids[i] != NAVI_STAT_LIST_END; i++) {
        call_SetCurPETNaviStatsByte_pet_copyNaviStatsFieldsToFirstNavi(0, navi_stat_ids[i], saved[i]);
    }
}

Next pet_copyNaviStatsFieldsToFirstNavi(void) {
    copy_navi_stats_to_first_navi();
    RETURN_TO_CALLER();
}

/* ── tryStartBbsGuiCutscene_809CF2C ── */
PlayerAdvanceCheck check_player_advance(void);
BbsAdvance try_advance_bbs_request(u32 pointIndexIn);
u32 start_cutscene_StartCutscene(u32 script, u32 param);

/* cutscene parameter for the first BBS request; the others follow it */
enum { FIRST_BBS_CUTSCENE_PARAM = 0x32 };

/* Once the player may move and a BBS request was picked, start the BBS cutscene for it.
 * Hands back what the last check worked with. */
static BbsAdvance start_bbs_gui_cutscene_from(u32 point_index) {
    PlayerAdvanceCheck check = check_player_advance();
    if (!check.allowed) {
        return (BbsAdvance){0, check.compared_with, point_index, check.flag_address};
    }

    BbsAdvance request = try_advance_bbs_request(point_index);
    if (request.advanced == 0) {
        return request;
    }

    /* Convert the one-based BBS selection to a cutscene parameter. */
    u32 param = FIRST_BBS_CUTSCENE_PARAM + (eReqBBSGui.RequestRank - 1);
    start_cutscene_StartCutscene(A_byte_809CEB4, param);
    request.maskOrLimit = param;
    request.pointIndex = offsetof(ReqBBSGui, RequestRank); /* the original still has the offset it read at */
    return request;
}

void try_start_bbs_gui_cutscene(void) {
    start_bbs_gui_cutscene_from(0);
}

Next tryStartBbsGuiCutscene_809CF2C(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    BbsAdvance last = start_bbs_gui_cutscene_from(R2);
    R1 = last.maskOrLimit;
    R2 = last.pointIndex;
    R3 = last.flagAddress;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}
