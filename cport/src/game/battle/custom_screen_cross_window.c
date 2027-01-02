/*
 * battle/custom_screen_cross_window.c
 * The cross and Beast Out window of the custom screen, with the emotion picture and the beast counter.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── beastsp_uploadBeastImageAndTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

#define BEAST_IMAGE_BYTES       0x240      /* 9x2 tiles, 4bpp */
#define BEAST_IMAGE_VRAM        0x0600A720 /* VRAM for the first slot's image */
#define BEASTS_PER_SET          5
#define SECOND_SET_MIN_SELECTOR 2 /* selectors from here on use the second set */
#define BEAST_TILEMAP_BG        3
#define BEAST_TILEMAP_X         1
#define BEAST_TILEMAP_Y         1
#define BEAST_WIDTH_TILES       9
#define BEAST_HEIGHT_TILES      2
#define BEAST_TILEMAP_BYTES     (BEAST_WIDTH_TILES * BEAST_HEIGHT_TILES * 2)

/* Show a beast's image in the given slot: queue its graphics for upload to VRAM,
 * then write the slot's 9x2 tile map. A high enough set_selector picks the
 * second set of five images. */
void upload_beast_image_and_tiles(u32 slot, u32 beast, s32 set_selector) {
    u32 image = beast;
    if (set_selector >= SECOND_SET_MIN_SELECTOR) {
        image += BEASTS_PER_SET;
    }

    call_QueueEightWordAlignedGFXTransfer(A_beastSpImageGfx_86E7DCC + image * BEAST_IMAGE_BYTES,
                                          BEAST_IMAGE_VRAM + slot * BEAST_IMAGE_BYTES, BEAST_IMAGE_BYTES);

    /* each slot has its own tile ids and sits two tile rows below the previous one */
    call_CopyBackgroundTiles(BEAST_TILEMAP_X, BEAST_TILEMAP_Y + slot * BEAST_HEIGHT_TILES, BEAST_TILEMAP_BG,
                             A_byte_8029DF8 + slot * BEAST_TILEMAP_BYTES, BEAST_WIDTH_TILES, BEAST_HEIGHT_TILES);
}

/* beastsp_uploadBeastImageAndTiles(r0 = slot, r1 = beast, r2 = image set selector) */
Next beastsp_uploadBeastImageAndTiles(void) {
    upload_beast_image_and_tiles(R0, R1, (s32)R2);
    RETURN_TO_CALLER();
}

/* ── sprite_queueTileGfx ── */
/* Size of one tile in the sprite sheet and of the upload this function queues. */
enum { TILE_GFX_BYTES = 0x20 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_sprite_queueTileGfx(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* sprite_queueTileGfx: queue an 0x20-byte tile upload.
 * The source is tile `tileIndex` in the 0x20-byte-per-tile table at
 * A_spriteSheetTileGfx_86E944C; the destination is the fixed VRAM staging buffer
 * at A_unk_3001AA0. Registers r4-r6 are left as the callee set them. */
void queue_cross_tile_gfx(u32 tileIndex) {
    u32 srcAddr = A_spriteSheetTileGfx_86E944C + tileIndex * TILE_GFX_BYTES;
    u32 destAddr = A_unk_3001AA0;
    call_QueueEightWordAlignedGFXTransfer_sprite_queueTileGfx(srcAddr, destAddr, TILE_GFX_BYTES);
}

/* sprite_queueTileGfx(r0 = tile index) */
Next sprite_queueTileGfx(void) {
    queue_cross_tile_gfx(R0);
    RETURN_TO_CALLER();
}

/* ── countUnmaskedEventFlags_8029EC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    EVENT_FLAG_TABLE_COUNT = 5, /* number of event flags in byte_8029F4C */
    MASK_FIRST_BIT = 5          /* mask bit of table entry 0 in dword_20349A0 */
};

/* Count the flags in the table that are set but not masked in dword_20349A0.
 * Bit (entry + MASK_FIRST_BIT) of the mask word hides table entry 'entry'.
 * Returns the number of unmasked, set flags. */
u32 count_unmasked_event_flags(void) {
    u32 count = 0;
    for (u32 entry = 0; entry < EVENT_FLAG_TABLE_COUNT; entry++) {
        u32 event_flag = byte_8029F4C[entry];
        if (call_TestEventFlag(event_flag)) {
            continue; /* flag is not set */
        }
        u32 masked_bit = 1u << (entry + MASK_FIRST_BIT);
        if (dword_20349A0 & masked_bit) {
            continue; /* flag is masked */
        }
        count++;
    }
    return count;
}

/* countUnmaskedEventFlags_8029EC8(-> r0) */
Next countUnmaskedEventFlags_8029EC8(void) {
    R0 = count_unmasked_event_flags();
    RETURN_TO_CALLER();
}

/* ── battle_buildSelectableNaviList_8029EF8 ── */
/* battle_buildSelectableNaviList_8029EF8: Build the list of selectable candidates into the caller's work area.
 *
 * Five candidates (index 0..4) are considered.  Candidate i is listed only when
 *  - its story event flag is set (flags 0xE7..0xEB, table at byte_8029F4C),
 *  - bit (5 + i) of the mask word at dword_20349A0 is clear, and
 *  - PET navi stats byte 0x17 does not name it as the active one (it reads 6 + i).
 * The n-th listed candidate writes its index to ListedIds[n] and 0 to ListedZero[n].
 * Returns how many candidates were listed.
 */

#define CANDIDATE_COUNT 5 /* one slot per candidate, indices 0..4 */

#define EVENT_FLAG_TABLE  byte_8029F4C  /* ROM table of the candidates' event flags */
#define EXCLUDE_MASK      dword_20349A0 /* RAM word: bit 5+index set = candidate unavailable */
#define EXCLUDE_MASK_BIT  5
#define ACTIVE_STATS_BYTE 0x17 /* PET navi stats byte reporting the active candidate */
#define ACTIVE_ID_BASE    6    /* ...as 6+index, i.e. 6..10 for candidates 0..4 */

/* The caller's work area, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x50];
    u8 ListedIds[CANDIDATE_COUNT];  /* index of the n-th listed candidate */
    u8 ListedZero[CANDIDATE_COUNT]; /* parallel byte, always cleared to 0 */
} SelectableNaviList;

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set(u16 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u8 call_pet_navi_stats_byte(u32 navi, u32 stat) {
    NaviStatsByteResult result = find_curpet_navi_stats_byte(navi, stat);
    return (u8)result.value;
}

u32 list_selectable_candidates(u8 *work) {
    SelectableNaviList *list = (SelectableNaviList *)work;
    u32 listed = 0;

    for (u32 i = 0; i < CANDIDATE_COUNT; i++) {
        if (!call_event_flag_set(EVENT_FLAG_TABLE[i])) {
            continue; /* not unlocked yet */
        }
        if (EXCLUDE_MASK & (1u << (EXCLUDE_MASK_BIT + i))) {
            continue; /* masked out */
        }
        if (call_pet_navi_stats_byte(0, ACTIVE_STATS_BYTE) == ACTIVE_ID_BASE + i) {
            continue; /* skip the active candidate */
        }

        list->ListedIds[listed] = i;
        list->ListedZero[listed] = 0;
        listed++;
    }

    return listed;
}

Next battle_buildSelectableNaviList_8029EF8(void) {
    R0 = list_selectable_candidates(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8029F70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_sub_8029F70(void) {
    return get_battle_mode();
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_8029F70(void) {
    return get_battle_effects_GetBattleEffects();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_8029F70(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_TestBattleFlag_0x40(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked == 0;
}

/* Battle effect bit that blocks the check outright. */
#define BATTLE_EFFECT_BLOCK_BIT 0x200000

/* EVENT_163 is passed as group 1, index 0x63 (0x163 overall). */
#define EVENT_163_GROUP 1
#define EVENT_163_INDEX 0x63

/* Battle mode that always passes. */
#define BATTLE_MODE_ALWAYS_PASS 8

/* Battle modes 0, 0xA and 0xB go on to the effect and flag checks. */
#define BATTLE_MODE_NORMAL 0
#define BATTLE_MODE_ALT_A  0xA
#define BATTLE_MODE_ALT_B  0xB

/* Returns 1 if the unit may proceed, else 0.
 * unit is the object pointer the original keeps in r5. */
u32 battle_action_allowed(S20364C0 *unit) {
    u32 mode = call_GetBattleMode_sub_8029F70();

    if (mode == BATTLE_MODE_ALWAYS_PASS) {
        return 1;
    }
    if (mode != BATTLE_MODE_NORMAL && mode != BATTLE_MODE_ALT_A && mode != BATTLE_MODE_ALT_B) {
        return 0;
    }

    if (call_GetBattleEffects_sub_8029F70() & BATTLE_EFFECT_BLOCK_BIT) {
        return 0;
    }

    if (call_TestEventFlagFromImmediate_sub_8029F70(EVENT_163_GROUP, EVENT_163_INDEX)) {
        /* EVENT_163 not set: allowed only if the battle flag is set. */
        return call_TestBattleFlag_0x40() ? 1 : 0;
    }

    /* EVENT_163 set: allowed only if the unit's byte is zero. */
    return unit->ScrollPending == 0 ? 1 : 0;
}

/* sub_8029F70(r5 = unit) -> r0 = result.
 * The original restores r4 with its pop, so r4 is left as it was on entry. */
Next sub_8029F70(void) {
    R0 = battle_action_allowed(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── checkBattleEventGate_8029FB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_checkBattleEventGate_8029FB4(void) {
    return get_battle_mode();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_checkBattleEventGate_8029FB4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_TestBattleFlag_0x40_checkBattleEventGate_8029FB4(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked == 0;
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_checkBattleEventGate_8029FB4(void) {
    return get_battle_effects_GetBattleEffects();
}

/* Battle mode 5 is the scripted battle mode. */
#define BATTLE_MODE_SCRIPTED 5

/* Event flags tested by the gate (group 1 for EVENT_163, group 0 for EVENT_E0). */
#define EVENT_163_INDEX_checkBattleEventGate_8029FB4 0x63
#define EVENT_E0_INDEX                               0xE0

#define EFFECT_BIT_0x200000 0x200000

/* True when the event flag is set. The wrapper's Z flag is clear when it is set. */
static bool is_event_flag_set(u32 flag_group, u32 flag_index) {
    return !call_TestEventFlagFromImmediate_checkBattleEventGate_8029FB4(flag_group, flag_index);
}

/* True when the current battle flags have bit 0x40 set (the Z flag is clear). */
bool battle_flag_0x40_set(void) {
    return !call_TestBattleFlag_0x40_checkBattleEventGate_8029FB4();
}

/* Decide whether an overworld event gate is open during a battle.
 * Returns 1 if the battle is in scripted mode, or if all of:
 *   - the battle-state byte at +0x10 is zero (no active sub-state),
 *   - EVENT_163 is NOT set,
 *   - battle flag 0x40 is NOT set,
 *   - no 0x200000 effect is active,
 *   - EVENT_E0 IS set.
 * Returns 0 otherwise. */
u32 check_event_gate(BattleState *battle_state) {
    if (call_GetBattleMode_checkBattleEventGate_8029FB4() == BATTLE_MODE_SCRIPTED) {
        return 1;
    }

    /* battle-state byte at +0x10: sub-state, zero when none is active */
    if (battle_state->LoserSide != 0) {
        return 0;
    }

    if (is_event_flag_set(1, EVENT_163_INDEX_checkBattleEventGate_8029FB4)) {
        return 0;
    }

    if (battle_flag_0x40_set()) {
        return 0;
    }

    if (call_GetBattleEffects_checkBattleEventGate_8029FB4() & EFFECT_BIT_0x200000) {
        return 0;
    }

    if (!is_event_flag_set(0, EVENT_E0_INDEX)) {
        return 0;
    }

    return 1;
}

/* checkBattleEventGate_8029FB4(r5 = battle state pointer) -> r0 = gate open? */
Next checkBattleEventGate_8029FB4(void) {
    R0 = check_event_gate(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── chipIDIs13f_8029FF4 ── */
/* Returns 1 if chip_id matches either of the two ID entries in the table at
 * A_dword_802A02C (entry 0 at +0, entry 1 at +4), else 0. */
u32 chip_id_is_13f(u32 chip_id) {
    /* ROM table of the two 13F chip IDs, first entry */
    if (chip_id == dword_802A02C) {
        return 1;
    }
    /* ROM table of the two 13F chip IDs, second entry */
    if (chip_id == dword_802A030) {
        return 1;
    }
    return 0;
}

/* chipIDIs13f_8029FF4(chip id in R0) -> R0 = 1 if it is a 13F chip ID, else 0.
 * The other registers are left as they were, so only R0 is written. */
Next chipIDIs13f_8029FF4(void) {
    R0 = chip_id_is_13f(R0);
    RETURN_TO_CALLER();
}

/* ── customScreen_checkSpecialIdMatch_802A00C ── */
/* Low 9 bits of the argument are the value being matched. */
#define MATCH_VALUE_MASK 0x1FF

/* The two special IDs the game compares against. Both literal-pool words
 * hold 0x13F in this build. */
#define SPECIAL_ID_PRIMARY   0x13F
#define SPECIAL_ID_SECONDARY 0x13F

/* Returns 1 if the low 9 bits of the ID equal either special ID, else 0.
 * The original's stack save/restore is not reproduced; the callee-saved
 * registers it restores are left untouched here. */
u32 matches_special_id(u32 id) {
    u32 key = id & MATCH_VALUE_MASK;
    if (key == SPECIAL_ID_PRIMARY) {
        return 1;
    }
    if (key == SPECIAL_ID_SECONDARY) {
        return 1;
    }
    return 0;
}

/* customScreen_checkSpecialIdMatch_802A00C(r0 = id) -> r0 */
Next customScreen_checkSpecialIdMatch_802A00C(void) {
    R0 = matches_special_id(R0);
    RETURN_TO_CALLER();
}

/* ── customScreen_getConstant13F_802A034 ── */
/* The fixed result of the getter. Its game meaning is not known yet. */
enum { SUB_802A034_FIXED_RESULT = 0x13F };

/* Returns the fixed result (319). */
u32 get_fixed_result(void) {
    return SUB_802A034_FIXED_RESULT;
}

/* customScreen_getConstant13F_802A034() -> r0 = fixed result, all other registers preserved */
Next customScreen_getConstant13F_802A034(void) {
    R0 = get_fixed_result();
    RETURN_TO_CALLER();
}

/* ── e_loadHudBattleFormByte ── */
BattleEmotion forward_battle_emotion(u32 alliance);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 emotion;
    u32 unused_a;
} call_callPossiblyGetBattleEmotion_8015B54_result;
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    BattleEmotion res = forward_battle_emotion(r0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){res.transformation, res.beastOutCounter};
}

call_sub_8015BA8_result sub_8015B5C_forward(u32 arg);
/* generated wrapper: battle_getPlayerEmotionPriorityThunk_8015B5C calls its typed function sub_8015B5C_forward directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerEmotionPriorityThunk_8015B5C(u32 arg) {
    return sub_8015B5C_forward(arg).transformation;
}

u32 emotion_bonus(u32 slot, Rec_emotion_bonus_object *object);

enum {
    HUD_FORM_INDEX_BASE = 0xC /* added to a form/emotion number before the lookup */
};

/* Parts of the HUD state at eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x16];
    u8 EmotionHold; /* checked together with the navi status graphics index */
    u8 pad_17[0x31];
    BattleObject *Player; /* the player's battle object */
    u8 FormByte;          /* the looked-up battle form value */
} HudFormRecord;

/* The player's current battle emotion, for the HUD. */
static u32 hud_player_emotion(void) {
    HudFormRecord *hud = (HudFormRecord *)&eStruct2035280;
    u32 alliance = hud->Player->Alliance;

    if (eStruct2035280.NaviStatusGfxIdx != 0 && hud->EmotionHold == 0) {
        return call_callPossiblyGetBattleEmotion_8015B54(alliance).emotion;
    }
    return call_battle_getPlayerEmotionPriorityThunk_8015B5C(alliance);
}

/* Look up the HUD byte for a battle form and store it in the HUD state.
 * A form of 0 means "no form given": the player's emotion is used instead.
 * Returns caller_value, which the original saves and restores around its own use of that slot. */
u32 load_hud_battle_form_byte(u32 form, u32 caller_value) {
    if (form == 0) {
        form = hud_player_emotion();
    }

    u32 form_value = emotion_bonus(form + HUD_FORM_INDEX_BASE, (Rec_emotion_bonus_object *)&eStruct2035280);
    ((HudFormRecord *)&eStruct2035280)->FormByte = form_value;
    return caller_value;
}

/* e_loadHudBattleFormByte(r0 = battle form) */
Next e_loadHudBattleFormByte(void) {
    R5 = load_hud_battle_form_byte(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_loadPlayerEmotionStatusGfx_802A088 ── */
BattleEmotion forward_battle_emotion(u32 alliance);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 emotion;
    u32 unused_1;
} call_callPossiblyGetBattleEmotion_8015B54_result_sub_802A088;
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_sub_802A088
call_callPossiblyGetBattleEmotion_8015B54_sub_802A088(u32 r0) {
    BattleEmotion res = forward_battle_emotion(r0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_sub_802A088){res.transformation, res.beastOutCounter};
}

call_sub_8015BA8_result sub_8015B5C_forward(u32 arg);
/* generated wrapper: battle_getPlayerEmotionPriorityThunk_8015B5C calls its typed function sub_8015B5C_forward directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerEmotionPriorityThunk_8015B5C_sub_802A088(u32 arg) {
    return sub_8015B5C_forward(arg).transformation;
}

u32 emotion_bonus(u32 slot, Rec_emotion_bonus_object *object);

enum {
    EMOTION_GFX_BASE = 6,         /* first graphic index of the emotion set */
    EMOTION_GFX_ALT_OFFSET = 0xC, /* offset to the alternate set */
    EMOTION_ALT_THRESHOLD = 0xB   /* emotions from here on use the alternate set */
};

/* Status block at eStruct2035280: layout of the members the header leaves as gaps, as this function uses them. */
typedef struct {
    u8 pad_00[0x16];
    u8 unk_16;
    u8 pad_17[0x31];
    BattleObject *Object; /* object whose alliance is shown */
    u8 EmotionAdjustedValue;
} PlayerEmotionStatus;

/* Store the emotion-adjusted value for the player's current emotion in the status block. */
KeptRegs_sub_802A088 load_emotion_status_gfx(u32 gfx_variant, KeptRegs_sub_802A088 kept) {
    PlayerEmotionStatus *status = (PlayerEmotionStatus *)&eStruct2035280;
    u32 gfx_index = gfx_variant + EMOTION_GFX_BASE;
    u32 alliance = status->Object->Alliance;
    s32 emotion;

    if (eStruct2035280.NaviStatusGfxIdx != 0 && status->unk_16 == 0) {
        emotion = call_callPossiblyGetBattleEmotion_8015B54_sub_802A088(alliance).emotion;
    } else {
        emotion = call_battle_getPlayerEmotionPriorityThunk_8015B5C_sub_802A088(alliance);
    }

    if (emotion >= EMOTION_ALT_THRESHOLD) {
        gfx_index += EMOTION_GFX_ALT_OFFSET;
    }

    status->EmotionAdjustedValue = emotion_bonus(gfx_index, (Rec_emotion_bonus_object *)&eStruct2035280);

    return kept;
}

/* battle_loadPlayerEmotionStatusGfx_802A088(r0 = graphic variant); r4, r5, r6 come back unchanged */
Next battle_loadPlayerEmotionStatusGfx_802A088(void) {
    KeptRegs_sub_802A088 kept = load_emotion_status_gfx(R0, (KeptRegs_sub_802A088){R4, R5, R6});
    R4 = kept.r4;
    R5 = kept.r5;
    R6 = kept.r6;
    RETURN_TO_CALLER();
}

/* ── battle_storeEmotionAdjustedValue_802A0C8 ── */
/* Layout as this function uses it: the byte of eStruct2035280 that receives
 * the emotion-adjusted value. */
typedef struct {
    u8 pad_00[0x4C];
    u8 EmotionAdjustedValue;
} EmotionValueRecord;

EmotionAdjustedValue adjust_value_for_emotion(u32 slot, Rec_emotion_bonus_object *object);

enum {
    FIRST_EMOTION_SLOT = 0xD /* slot that belongs to index 1 */
};

/* Look up the emotion-adjusted base value for the slot of this index (counted
 * from 1) and store its low byte in eStruct2035280. Returns the offset of the
 * stored byte, which the original leaves behind for its caller.
 * beast_out_counter is set from the last emotion_bonus call. */
u32 store_emotion_value_with_beast_out_counter(u32 index, u32 *beast_out_counter) {
    u32 slot = index - 1 + FIRST_EMOTION_SLOT;
    EmotionAdjustedValue adjusted_value = adjust_value_for_emotion(slot, (Rec_emotion_bonus_object *)&eStruct2035280);
    *beast_out_counter = adjusted_value.beastOutCounter;
    u32 value = adjusted_value.value;
    EmotionValueRecord *record = (EmotionValueRecord *)&eStruct2035280;

    record->EmotionAdjustedValue = value;

    return offsetof(EmotionValueRecord, EmotionAdjustedValue);
}

/* The same for callers that do not need beast_out_counter. */
u32 store_emotion_value(u32 index) {
    u32 beast_out_counter = 0;
    return store_emotion_value_with_beast_out_counter(index, &beast_out_counter);
}

/* battle_storeEmotionAdjustedValue_802A0C8(r0 = index, r10 = toolkit, lr) -> r2, r3, r5 */
Next battle_storeEmotionAdjustedValue_802A0C8(void) {
    u32 caller_r5 = R5;
    R2 = store_emotion_value_with_beast_out_counter(R0, &R3);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battle_ClearPendingEventFlag_802A0EC ── */
/* Offset of the pending-event byte within eStruct2035280 (byte_20352CC). */
enum { PENDING_EVENT_FLAG_OFFSET = 0x4C };

/* eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[PENDING_EVENT_FLAG_OFFSET];
    u8 PendingEventFlag;
} PendingEventRecord;

/* Clear the pending-event byte, marking the battle event it tracks as finished.
 * Returns the byte's offset, which the original also hands back to its caller. */
u32 clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC(void) {
    PendingEventRecord *record = (PendingEventRecord *)&eStruct2035280;

    record->PendingEventFlag = 0;
    return PENDING_EVENT_FLAG_OFFSET;
}

/* battle_ClearPendingEventFlag_802A0EC(lr) -> r2 */
Next battle_ClearPendingEventFlag_802A0EC(void) {
    R2 = clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC();
    RETURN_TO_CALLER();
}

/* ── battle_DispatchPendingEvent_802A0F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_battle_DispatchPendingEvent_802A0F8(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

u32 clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC(void);

enum {
    UPDATE_REQUEST_PENDING_EVENT = 0x4000 /* update handler requested for a queued battle event */
};

/* eStruct2035280, layout as this function uses it: the pending-event byte lies in a gap of the header struct */
typedef struct {
    u8 pad_00[0x4C];
    u8 PendingEvent;
} PendingEventRecord_battle_DispatchPendingEvent_802A0F8;

/* battle_DispatchPendingEvent_802A0F8: 0802A0F8-0802A11C THUMB.
 * If a battle event is pending, run its update handler.
 * Then always clear the pending-event flag, and return what the clear leaves behind. */
u32 dispatch_pending_event(void) {
    const PendingEventRecord_battle_DispatchPendingEvent_802A0F8 *record =
        (const PendingEventRecord_battle_DispatchPendingEvent_802A0F8 *)&eStruct2035280;

    if (record->PendingEvent != 0) {
        call_dispatch_801DACC_battle_DispatchPendingEvent_802A0F8(UPDATE_REQUEST_PENDING_EVENT);
    }

    return clear_pending_event_flag_battle_ClearPendingEventFlag_802A0EC();
}

/* battle_DispatchPendingEvent_802A0F8(void) -> r2 = result of the flag clear */
Next battle_DispatchPendingEvent_802A0F8(void) {
    R2 = dispatch_pending_event();
    RETURN_TO_CALLER();
}

/* ── battle_getNaviStatWithBonusSaturated ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
s32 get_navi_stats_s8(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsSignedByte calls its typed function get_navi_stats_s8 directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsSignedByte(u32 alliance, u32 offset) {
    s32 result = get_navi_stats_s8(alliance, offset);
    return (u32)result;
}

enum {
    BONUS_STAT_OFFSET = 0x32, /* byte of the navi stats record that receives the slot bonus */
    BONUS_STAT_MAX = 9,
};

/* The player's navi stat plus the bonus that byte_802A148 holds at the stat slot.
 * A total above the maximum gives the maximum; a negative total gives 1. */
u32 navi_stat_with_bonus_saturated(u32 stat_slot) {
    u32 bonus = byte_802A148[stat_slot];
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u8 player_side = battle_state->PlayerSide;

    u32 base_stat = call_GetBattleNaviStatsSignedByte(player_side, BONUS_STAT_OFFSET);

    s32 total = base_stat + bonus;
    if (total > BONUS_STAT_MAX) {
        return BONUS_STAT_MAX;
    }
    if (total < 0) {
        return 1;
    }
    return total;
}

/* battle_getNaviStatWithBonusSaturated(r0 = stat slot, r10 = toolkit) -> r0 */
Next battle_getNaviStatWithBonusSaturated(void) {
    R0 = navi_stat_with_bonus_saturated(R0);
    RETURN_TO_CALLER();
}

/* ── battle_setUnk20349A5Flag_802A210 ── */
enum { FIELD_CHANGE_FLAG_SET = 0xFF };

/* Signal a pending battle field change. */
void flag_field_change_if_pending(BattleState *battleState) {
    if (battleState->PendingFieldChange == 0) {
        return;
    }

    byte_20349A5 = FIELD_CHANGE_FLAG_SET;
}

/* battle_setUnk20349A5Flag_802A210(r5 = battle state), returns to lr */
Next battle_setUnk20349A5Flag_802A210(void) {
    flag_field_change_if_pending(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_computePuppeteerSwitchElement_802A220 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 flag_id_left, flag_scratch;
    bool z, n, c, v;
} call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result
call_TestEventFlagFromImmediate_battleObject_computePuppeteerSwitchElement_802A220(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){
        R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battleObject_computePuppeteerSwitchElement_802A220(void) {
    return get_battle_effects_GetBattleEffects();
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battleObject_computePuppeteerSwitchElement_802A220(void) {
    return get_battle_mode();
}

NaviStatsByte read_navi_stats_byte(u32 alliance, u32 offset);
typedef struct {
    u32 value;
    u32 offset_left;
} call_GetBattleNaviStatsByte_result;
/* generated wrapper: GetBattleNaviStatsByte calls its typed function read_navi_stats_byte directly (C values, no guest registers) */
static inline call_GetBattleNaviStatsByte_result call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    NaviStatsByte result = read_navi_stats_byte(alliance, offset);
    return (call_GetBattleNaviStatsByte_result){result.value, result.table_base};
}

typedef struct {
    u32 element, scratch, query_left, scratch_high, saved;
    BattleObject *object;
    u32 switch_state;
} call_sub_8120B54_result;
/* register form: generated wrapper: style_getChipOverrideCode_8120B54 has no typed C interface yet */
static inline call_sub_8120B54_result call_sub_8120B54(u32 r2) {
    R2 = r2;
    GUEST_CALL(style_getChipOverrideCode_8120B54);
    return (call_sub_8120B54_result){R0, R1, R2, R3, R4, G(BattleObject, R5), R7};
}

#define NO_ELEMENT 0xFFu

/* Chooses the element for a puppeteer-style switch, or returns NO_ELEMENT.
 * query:       passed to the chip override lookup unchanged.
 * second_out:  receives the secondary value left by the last helper that produced one;
 *              the caller of this routine gets it back alongside the element.
 * element_bit: receives the element's bit when it is tested against the mask; else left alone. */
u32 compute_puppeteer_switch_element_with_bit(u32 query, u32 *second_out, u32 *element_bit) {
    u32 player_side, navi_stat, effects, mode;
    u32 element, shift, bit;
    call_TestEventFlagFromImmediate_result event_flag;
    call_GetBattleNaviStatsByte_result navi_read;
    call_sub_8120B54_result chip_override;

    /* Give up while event flag 0x163 is set (Z clear means set). */
    event_flag = call_TestEventFlagFromImmediate_battleObject_computePuppeteerSwitchElement_802A220(1, 0x63);
    *second_out = event_flag.flag_id_left;
    if (!event_flag.z) {
        return NO_ELEMENT;
    }

    /* Give up if battle effect bit 0x200000 is active. */
    effects = call_GetBattleEffects_battleObject_computePuppeteerSwitchElement_802A220();
    if (effects & 0x200000) {
        return NO_ELEMENT;
    }

    /* Only battle modes 0, 10 and 11 can switch. */
    mode = call_GetBattleMode_battleObject_computePuppeteerSwitchElement_802A220();
    if (mode != 0 && mode != 0xA && mode != 0xB) {
        return NO_ELEMENT;
    }

    /* Give up if the player's navi stat 0x29 is in the range 1..11. */
    player_side = eToolkit.BattleStatePtr->PlayerSide;
    navi_read = call_GetBattleNaviStatsByte(player_side, 0x29);
    *second_out = navi_read.offset_left;
    navi_stat = navi_read.value;
    if (navi_stat >= 1 && navi_stat <= 0xB) {
        return NO_ELEMENT;
    }

    /* The switch state byte must be set (not 0xFF). */
    if (byte_20349A5 == 0xFF) {
        return NO_ELEMENT;
    }

    chip_override = call_sub_8120B54(query);
    *second_out = chip_override.scratch;
    element = chip_override.element;
    if (element == 0xFF) {
        return NO_ELEMENT;
    }

    /* The lookup may hand back a different object, so use the one it returns. No switch if the element equals the object's halfword in the Y16 slot (member picked by
     * offset, assuming this is a battle object). */
    if (element == chip_override.object->Y16) {
        return NO_ELEMENT;
    }

    /* Bit (element & 0xFF) of the state block's 16-bit element mask; shifts of 32+ give 0. */
    shift = element & 0xFF;
    bit = (shift < 32) ? (1u << shift) : 0u;
    *element_bit = bit;
    if (word_20349AE[0] & bit) {
        return NO_ELEMENT;
    }

    /* Without battle effect bit 8, the element is chosen. */
    effects = call_GetBattleEffects_battleObject_computePuppeteerSwitchElement_802A220();
    if ((effects & 0x8) == 0) {
        return element;
    }

    /* With bit 8, the element is chosen only while the state byte is below 2. */
    if (*&byte_20349A5 < 2) {
        return element;
    }

    return NO_ELEMENT;
}

/* The same for callers that do not need the element's bit. */
u32 compute_puppeteer_switch_element(u32 query, u32 *second_out) {
    u32 element_bit;
    return compute_puppeteer_switch_element_with_bit(query, second_out, &element_bit);
}

/* battleObject_computePuppeteerSwitchElement_802A220: r2 = query -> r0 = chosen element, or 0xFF; r2 = its bit if tested. */
Next battleObject_computePuppeteerSwitchElement_802A220(void) {
    u32 second_value;
    R0 = compute_puppeteer_switch_element_with_bit(R2, &second_value, &R2);
    RETURN_TO_CALLER();
}

/* ── custMenu_dispatchState_802A2B0 ── */
void fade_and_advance_state(S20364C0 *state, u32 *stride_or_fade_params, u32 *slot_offset);
FadeSequenceStep step_fade_sequence(S20364C0 *fadeSeq);
void start_fade_for_slot_chip(S20364C0 *state);
FadeSoundStepResult advance_fade_sound_step(S20364C0 *fadeState);
enum { CUST_MENU_TICKS = 64 };

/* Selectors of off_802A2D8 (a byte offset; the ROM words, in order: 0x0802a2e9, 0x0802a30d, 0x0802a33f, 0x0802a363). */
enum {
    RUN_FADE_SCREEN_AND_ADVANCE_STATE = 0,
    RUN_SOUND_STEP_FADE_SEQUENCE = 4,
    RUN_CHIP_SELECT_START_FADE_FOR_SLOT_CHIP = 8,
    RUN_SOUND_PLAY_FADE_SOUND_STEP = 12,
};

/* Run the handler of the custom screen's closing step (a byte offset into the handler table) and count the frame. */
void custMenu_dispatchState(S20364C0 *screen) {
    /* what the handlers leave in these is not read after the call */
    u32 stride_or_fade_params = 0;
    u32 slot_offset = 0;
    switch (screen->JumpOffset12) {
    case RUN_FADE_SCREEN_AND_ADVANCE_STATE:
        fade_and_advance_state(screen, &stride_or_fade_params, &slot_offset);
        break;
    case RUN_SOUND_STEP_FADE_SEQUENCE:
        step_fade_sequence(screen);
        break;
    case RUN_CHIP_SELECT_START_FADE_FOR_SLOT_CHIP:
        start_fade_for_slot_chip(screen);
        break;
    case RUN_SOUND_PLAY_FADE_SOUND_STEP:
        advance_fade_sound_step(screen);
        break;
    default: /* past the handler table */
        break;
    }
    screen->TickCounter = (screen->TickCounter + 1) % CUST_MENU_TICKS;
}

/* custMenu_dispatchState_802A2B0(r5 = the object) */
Next custMenu_dispatchState_802A2B0(void) {
    custMenu_dispatchState(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── fadeScreenAndAdvanceState_802A2E8 ── */
SelectedChipAttrCheck selected_slot_chip_has_attr20(S20364C0 *menu, u32 chip_table_stride);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    FADE_ID_FIRST = 0x54,
    FADE_ID_SECOND = 0x5C,
    FADE_LENGTH_FRAMES = 0xA,
    SECOND_FADE_SLOT = 0x20, /* where the second slot starts in eScreenFade */
    STATE_STEP_AFTER_FADE = 4
};

/* If the selected slot's chip has attribute 20, start both screen fades and advance the state machine to the
 * step after the fade. stride_or_fade_params and slot_offset receive what the chip check and the fade leave. */
void fade_and_advance_state(S20364C0 *state, u32 *stride_or_fade_params, u32 *slot_offset) {
    SelectedChipAttrCheck check = selected_slot_chip_has_attr20(state, *stride_or_fade_params);
    *stride_or_fade_params = check.chipTableStride;
    if (check.hasAttr20 == 0) {
        return;
    }

    set_screen_fade(FADE_ID_FIRST, FADE_LENGTH_FRAMES, 0);
    ScreenFadeResult fade = set_screen_fade(FADE_ID_SECOND, FADE_LENGTH_FRAMES, SECOND_FADE_SLOT);
    *stride_or_fade_params = fade.fade_params;
    *slot_offset = fade.slot_offset;

    state->FadeSeqIndex = 0;
    state->JumpOffset12 = STATE_STEP_AFTER_FADE;
}

/* fadeScreenAndAdvanceState_802A2E8(r5 = custom screen) -> r2, r3 */
Next fadeScreenAndAdvanceState_802A2E8(void) {
    fade_and_advance_state(G(S20364C0, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── sound_stepFadeSequence ── */
void sound_dispatch_request(u32 request_idx, u32 arg1, u32 arg2);
u32 screen_fade_active_flag(void);
ScreenFadeCheck check_default_screen_fade_active(void);

enum {
    FIRST_FADE_SOUND_REQUEST = 0x1F,
    SECOND_FADE_SOUND_REQUEST = 0x16,
    FADE_SOUND_REQUEST_ARG = 0xFFFF,
    FADE_SEQ_ENTRY_SIZE = sizeof(u16), /* the sequence index is a byte offset into the fade tables */
    JUMP_OFFSET_FADE_DONE = 8
};

/* Advance the screen-fade sound sequence by one step. Each step sends the two
 * fade sound requests for the current table entry, moves on to the next entry,
 * and once the screen fade has finished, arms the jump offset to end the sequence. */
FadeSequenceStep step_fade_sequence(S20364C0 *fadeSeq) {
    u32 offset = fadeSeq->FadeSeqIndex;
    FadeSequenceStep step;
    ScreenFadeCheck fade;

    sound_dispatch_request(FIRST_FADE_SOUND_REQUEST, FADE_SOUND_REQUEST_ARG,
                           byte_802A3F4[offset / FADE_SEQ_ENTRY_SIZE]);
    step.second_sound_arg = byte_802A400[offset / FADE_SEQ_ENTRY_SIZE];
    sound_dispatch_request(SECOND_FADE_SOUND_REQUEST, FADE_SOUND_REQUEST_ARG, step.second_sound_arg);

    fadeSeq->FadeSeqIndex = offset + FADE_SEQ_ENTRY_SIZE;

    screen_fade_active_flag();
    fade = check_default_screen_fade_active();
    if (fade.active_flag == 0) {
        fadeSeq->JumpOffset12 = JUMP_OFFSET_FADE_DONE;
    }

    step.fade_offset = fade.fade_offset;
    return step;
}

Next sound_stepFadeSequence(void) {
    FadeSequenceStep step = step_fade_sequence(G(S20364C0, R5));
    R2 = step.second_sound_arg;
    R3 = step.fade_offset;
    RETURN_TO_CALLER();
}

/* ── chipSelect_startFadeForSlotChip ── */
SelectedChipAttrCheck selected_slot_chip_has_attr20(S20364C0 *menu, u32 chip_table_stride);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    CHIP_FADE_FIRST = 0x50, /* the fades of the two slots */
    CHIP_FADE_SECOND = 0x58,
    CHIP_FADE_SPEED = 10,
    FADE_SLOT_FIRST = 0,
    FADE_SLOT_SECOND = 0x20,
    CHIP_FADE_JUMP_OFFSET = 0xC
};

/* Fade the screen for the chip that was picked, if it is one of those that do so. */
void start_fade_for_slot_chip(S20364C0 *state) {
    if (selected_slot_chip_has_attr20(state, 0).hasAttr20) {
        return;
    }
    set_screen_fade(CHIP_FADE_FIRST, CHIP_FADE_SPEED, FADE_SLOT_FIRST);
    set_screen_fade(CHIP_FADE_SECOND, CHIP_FADE_SPEED, FADE_SLOT_SECOND);
    state->FadeSeqIndex = 0;
    state->JumpOffset12 = CHIP_FADE_JUMP_OFFSET;
}

/* chipSelect_startFadeForSlotChip(r5 = custom screen) */
Next chipSelect_startFadeForSlotChip(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    start_fade_for_slot_chip(G(S20364C0, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sound_playFadeSoundStep ── */
void sound_dispatch_request(u32 request_idx, u32 arg1, u32 arg2);
u32 screen_fade_active_flag(void);
ScreenFadeCheck check_default_screen_fade_active(void);

/* Sound request ids and the "no parameter" argument used by the fade sound steps. */
#define SOUND_FADE_REQ_A    0x1F
#define SOUND_FADE_REQ_B    0x16
#define SOUND_FADE_NO_PARAM 0xFFFF

enum {
    FADE_SEQ_ENTRY_BYTES = 2 /* the sequence index is a byte offset into halfword tables */
};

/* Play the next pair of sounds of the fade sound sequence and advance its index.
 * Clears the state byte once the screen fade has finished. */
FadeSoundStepResult advance_fade_sound_step(S20364C0 *fadeState) {
    u8 seqOffset = fadeState->FadeSeqIndex;
    FadeSoundStepResult result;

    sound_dispatch_request(SOUND_FADE_REQ_A, SOUND_FADE_NO_PARAM, byte_802A400[seqOffset / FADE_SEQ_ENTRY_BYTES]);

    result.last_sound_value = byte_802A3F4[seqOffset / FADE_SEQ_ENTRY_BYTES];
    sound_dispatch_request(SOUND_FADE_REQ_B, SOUND_FADE_NO_PARAM, result.last_sound_value);

    fadeState->FadeSeqIndex = seqOffset + FADE_SEQ_ENTRY_BYTES;

    screen_fade_active_flag();
    ScreenFadeCheck fade = check_default_screen_fade_active();
    result.fade_offset = fade.fade_offset;

    if (fade.active_flag == 0) {
        fadeState->JumpOffset12 = 0;
    }

    return result;
}

/* sound_playFadeSoundStep(r5 = fade state) -> r2 = last sound value, r3 = fade offset */
Next sound_playFadeSoundStep(void) {
    FadeSoundStepResult result = advance_fade_sound_step(G(S20364C0, R5));
    R2 = result.last_sound_value;
    R3 = result.fade_offset;
    RETURN_TO_CALLER();
}

/* ── chipSelect_selectedSlotChipHasAttr20_802A394 ── */
ActiveChipLoc locate_active_chip(u32 slot);
u32 get_chip_id(u32 chip_id);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

enum {
    /* Custom menu states in which the selected slot's chip is checked. */
    CUST_MENU_STATE_CHECK_A = 0x18,
    CUST_MENU_STATE_CHECK_B = 0x04,

    CHIP_ID_MASK = 0x1FF, /* chip number is the low 9 bits */
    CHIP_ATTR_20 = 0x20
};

/* Active-chip entry, layout as this function uses it. */
typedef struct {
    u8 busy;
    u8 pad_01[7];
    u16 *chipRef;
} SelectedChipEntry;

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[9];
    u8 attrFlags;
} SelectedChipData;

/* Checks whether the chip in the selected chip-select slot has attribute 0x20. */
SelectedChipAttrCheck selected_slot_chip_has_attr20(S20364C0 *menu, u32 chip_table_stride) {
    SelectedChipAttrCheck check = {0, chip_table_stride};

    u32 menu_state = menu->CustMenuState;
    if (menu_state != CUST_MENU_STATE_CHECK_A && menu_state != CUST_MENU_STATE_CHECK_B) {
        return check;
    }

    /* Find the active-chip entry for this slot; it must not be busy. */
    SelectedChipEntry *entry = (SelectedChipEntry *)locate_active_chip(menu->ChipSelectCursorPos).entry;
    if (entry->busy != 0) {
        return check;
    }

    /* Read the chip reference and resolve it to a chip number. */
    u32 which_chip = get_chip_id(*entry->chipRef) & CHIP_ID_MASK;

    /* Test the attribute bit in the chip's data record. */
    ChipDataPtr found = chip_data_ptr_getChip8021DA8(which_chip);
    check.chipTableStride = found.stride;
    SelectedChipData *chip_data = (SelectedChipData *)found.addr;
    if (chip_data->attrFlags & CHIP_ATTR_20) {
        check.hasAttr20 = 1;
    }
    return check;
}

Next chipSelect_selectedSlotChipHasAttr20_802A394(void) {
    SelectedChipAttrCheck check = selected_slot_chip_has_attr20(G(S20364C0, R5), R2);
    R0 = check.hasAttr20;
    R2 = check.chipTableStride;
    RETURN_TO_CALLER();
}

/* ── sound_playCrossTransformationJingle_802A3CC ── */
void sound_dispatch_request(u32 request_idx, u32 arg1, u32 arg2);

/* Parameter pair sent with every transformation sound request. */
enum {
    SOUND_REQUEST_PARAM_GENERIC_A = 0xFFFF,
    SOUND_REQUEST_PARAM_GENERIC_B = 0x100,
};

/* Sound IDs played when the Cross/Beast transformation sequence starts. */
enum {
    SOUND_CROSS_TRANSFORMATION_JINGLE = 0x1F,
    SOUND_BEAST_ROAR = 0x16,
};

/* Request one transformation sound with the generic parameter pair. */
static void play_transformation_sound(u32 sound_id) {
    sound_dispatch_request(sound_id, SOUND_REQUEST_PARAM_GENERIC_A, SOUND_REQUEST_PARAM_GENERIC_B);
}

/* Request the pair of sounds played when the Cross/Beast transformation
 * sequence starts (jingle, then roar). */
void play_transformation_sounds(void) {
    play_transformation_sound(SOUND_CROSS_TRANSFORMATION_JINGLE);
    play_transformation_sound(SOUND_BEAST_ROAR);
}

Next sound_playCrossTransformationJingle_802A3CC(void) {
    play_transformation_sounds();
    R3 = A_eToolkit; /* the sound dispatch leaves the toolkit address behind */
    RETURN_TO_CALLER();
}

/* ── battle_updateBeastOutCounter_802A40C ── */
/* battle_updateBeastOutCounter_802A40C: compute how many beast-out turns the current
 * Navi has left (from the battle mode, Navi stats and a global bonus byte) and store
 * the count in the custom screen data. */

enum {
    /* battle modes that always use the fixed counter: FIRST..LAST and EXTRA */
    FIXED_COUNTER_MODE_FIRST = 2,
    FIXED_COUNTER_MODE_LAST = 5,
    FIXED_COUNTER_MODE_EXTRA = 8,
    FIXED_MODE_COUNTER = 5,
    /* transformations that are exempt from the Beast Over override */
    BEAST_OVER_EXEMPT_FORM_FIRST = 0xA,
    BEAST_OVER_EXEMPT_FORM_SECOND = 0x16,
    /* Navi stat offsets */
    NAVI_STAT_BASE_COUNTER = 0xA,
    NAVI_STAT_AGITATION = 0x63,
    MAX_BASE_COUNTER = 8,
    BEAST_OVER_COUNTER = 0xA,
    MIN_DRAINED_COUNTER = 2
};

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_guest_get_battle_mode(void) {
    return get_battle_mode();
}

BattleEmotion forward_battle_emotion(u32 alliance);
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline u8 call_guest_get_transformation(u8 alliance) {
    BattleEmotion result = forward_battle_emotion(alliance);
    return (u8)result.transformation;
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u8 call_guest_get_battle_navi_stats_byte(u8 alliance, u16 stat_id) {
    u32 result = get_navi_stats_byte_GetBattleNaviStatsByte(alliance, stat_id);
    return (u8)result;
}

u32 is_beast_over_enabled(void);
/* generated wrapper: battle_isBeastOverEnabled_802A5A0 calls its typed function is_beast_over_enabled directly (C values, no guest registers) */
static inline bool call_guest_is_beast_over_enabled(void) {
    u32 result = is_beast_over_enabled();
    return result != 0;
}

/* Compute the beast-out counter and write it to the custom screen data. */
void beast_update_out_counter(S20364C0 *dest) {
    BattleState *battle_state = eToolkit.BattleStatePtr;

    /* Some battle modes always give the same counter. */
    u32 mode = call_guest_get_battle_mode();
    if ((mode >= FIXED_COUNTER_MODE_FIRST && mode <= FIXED_COUNTER_MODE_LAST) || mode == FIXED_COUNTER_MODE_EXTRA) {
        dest->Unk_06 = FIXED_MODE_COUNTER;
        return;
    }

    u8 alliance = battle_state->PlayerSide;

    /* Two transformations bypass the Beast Over override. */
    u8 transformation = call_guest_get_transformation(alliance);
    bool is_exempt_form =
        (transformation == BEAST_OVER_EXEMPT_FORM_FIRST || transformation == BEAST_OVER_EXEMPT_FORM_SECOND);

    /* Base counter: Navi stat plus the global bonus byte, clamped; the excess is kept. */
    u8 base_counter = call_guest_get_battle_navi_stats_byte(alliance, NAVI_STAT_BASE_COUNTER);
    u8 bonus = byte_20349B1;
    u32 total = base_counter + bonus;

    u8 counter;
    s32 excess;
    if (total > MAX_BASE_COUNTER) {
        excess = total - MAX_BASE_COUNTER;
        counter = MAX_BASE_COUNTER;
    } else {
        excess = 0;
        counter = total;
    }

    /* Beast Over: force its counter and take the whole bonus byte as the excess. */
    if (!is_exempt_form && call_guest_is_beast_over_enabled()) {
        counter = BEAST_OVER_COUNTER;
        excess = byte_20349B1;
    }

    /* Agitation drain: once the battle phase reaches a nonzero agitation value,
     * use up the excess first, then shorten the counter. */
    u8 agitation = call_guest_get_battle_navi_stats_byte(alliance, NAVI_STAT_AGITATION);
    if (agitation != 0) {
        u8 phase = battle_state->BattlePhase;
        if (phase >= agitation) {
            excess -= phase - agitation + 1;
            if (excess < 0) {
                s32 drained = counter + excess;
                counter = (drained < MIN_DRAINED_COUNTER) ? MIN_DRAINED_COUNTER : drained;
            }
        }
    }

    dest->Unk_06 = counter;
}

/* battle_updateBeastOutCounter_802A40C: updates the counter in the given custom screen data */
Next battle_updateBeastOutCounter_802A40C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    beast_update_out_counter(G(S20364C0, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── tickBeastOutCounter_802A49C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_tickBeastOutCounter_802A49C(void) {
    return get_battle_mode();
}

typedef struct {
    u32 emotion;
} call_callPossiblyGetBattleEmotion_8015B54_result_tickBeastOutCounter_802A49C;
BattleEmotion forward_battle_emotion(u32 alliance);
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_tickBeastOutCounter_802A49C
call_callPossiblyGetBattleEmotion_8015B54_tickBeastOutCounter_802A49C(u32 r0) {
    BattleEmotion result = forward_battle_emotion(r0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_tickBeastOutCounter_802A49C){result.transformation};
}

call_sub_8015BA8_result sub_8015B5C_forward(u32 arg);
/* generated wrapper: battle_getPlayerEmotionPriorityThunk_8015B5C calls its typed function sub_8015B5C_forward directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerEmotionPriorityThunk_8015B5C_tickBeastOutCounter_802A49C(u32 arg) {
    return sub_8015B5C_forward(arg).transformation;
}

enum {
    /* battle modes in which the counter never runs */
    NO_BEAST_OUT_MODE_A = 2,
    NO_BEAST_OUT_MODE_B = 3,
    NO_BEAST_OUT_MODE_C = 4,
    NO_BEAST_OUT_MODE_D = 5,
    NO_BEAST_OUT_MODE_E = 8,
    /* emotions that advance the counter */
    COUNTED_EMOTION_A = 5,
    COUNTED_EMOTION_B = 0x11,
    BEAST_OUT_COUNTER_MAX = 3
};

/* Beast-out counter: ticked every frame of battle. It counts up while the
 * player's emotion stays at a beast-out trigger, up to a cap, and resets to 0
 * in any other case. */
void tick_beast_out_counter(S20364C0 *unit) {
    u32 mode = call_GetBattleMode_tickBeastOutCounter_802A49C();

    /* Some battle modes never allow beast-out; neither does a unit with its
     * pending flag set. */
    if (mode == NO_BEAST_OUT_MODE_A || mode == NO_BEAST_OUT_MODE_B || mode == NO_BEAST_OUT_MODE_C ||
        mode == NO_BEAST_OUT_MODE_D || mode == NO_BEAST_OUT_MODE_E || unit->ScrollPending != 0) {
        byte_20349B1 = 0;
        return;
    }

    /* The unit picks which emotion check applies. */
    u32 player_side = eToolkit.BattleStatePtr->PlayerSide;
    u32 emotion;
    if (unit->Unk_15 == 0) {
        emotion = call_callPossiblyGetBattleEmotion_8015B54_tickBeastOutCounter_802A49C(player_side).emotion;
    } else {
        emotion = call_battle_getPlayerEmotionPriorityThunk_8015B5C_tickBeastOutCounter_802A49C(player_side);
    }

    if (emotion == COUNTED_EMOTION_A || emotion == COUNTED_EMOTION_B) {
        /* Advance the counter, capped. */
        u32 next = byte_20349B1 + 1;
        if (next > BEAST_OUT_COUNTER_MAX) {
            next = BEAST_OUT_COUNTER_MAX;
        }
        byte_20349B1 = next;
    } else {
        byte_20349B1 = 0;
    }
}

/* tickBeastOutCounter_802A49C: r5 = unit, r10 = toolkit. Writes no registers. */
Next tickBeastOutCounter_802A49C(void) {
    tick_beast_out_counter(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── folder_tallyChipsByClass_802A4FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_tally_chips_by_class_chipData *call_getChip8021DA8_folder_tallyChipsByClass_802A4FC(u32 which_chip) {
    return G(Rec_tally_chips_by_class_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

enum {
    FOLDER_LIST_ABSENT = 0xFF, /* first byte of the list block: nothing to count */
    FOLDER_SLOT_END = 0xFFFF,  /* terminator of the slot list */
    SLOT_CHIP_ID_MASK = 0x1FF, /* low 9 bits of a slot entry are the chip id */
    TALLIED_CLASS_COUNT = 3    /* chip classes 0..2 have a tally */
};

/* The block at byte_20366C0, layout as this function uses it. */
typedef struct {
    u8 Status;
    u8 pad_01[0x31];
    u16 Slots[];
} FolderChipList;

/* Counts the chips in the folder's slot list by class into one byte tally per
 * class; chips of other classes are skipped. The list ends at a terminator.
 * Does nothing if the list block is marked absent. */
void tally_chips_by_class(void) {
    if (byte_20366C0 == FOLDER_LIST_ABSENT) {
        return;
    }

    const FolderChipList *folder = (const FolderChipList *)&byte_20366C0;
    const u16 *slot = folder->Slots;
    u8 *classTallies = (u8 *)&dword_20367E0;

    while (*slot != FOLDER_SLOT_END) {
        u32 chipId = *slot & SLOT_CHIP_ID_MASK;
        Rec_tally_chips_by_class_chipData *chipData = call_getChip8021DA8_folder_tallyChipsByClass_802A4FC(chipId);

        /* ChipData +7 holds the chip's class. */
        u32 chipClass = chipData->unk_07;
        if (chipClass < TALLIED_CLASS_COUNT) {
            classTallies[chipClass]++;
        }

        slot++;
    }
}

/* folder_tallyChipsByClass_802A4FC: 0802A4FC-0802A53C THUMB */
Next folder_tallyChipsByClass_802A4FC(void) {
    tally_chips_by_class();
    RETURN_TO_CALLER();
}

/* ── battle_getChipWordIfUsable ── */
u32 can_use_chip(u32 chip);

/* battle_getChipWordIfUsable: if the chip can be used, return the chip word unchanged.
 * Otherwise return the 0x3785 fallback word. The caller's saved value is passed
 * through unchanged. */

#define CHIP_WORD_FALLBACK 0x3785u

ChipWordResult chip_word_if_usable(u32 chipId, u32 callerValue) {
    ChipWordResult out;
    out.preservedValue = callerValue; /* the caller's value is restored on return */

    if (can_use_chip(chipId) == 0) { /* zero: chip is usable */
        out.chipWord = chipId;
    } else { /* not usable: return the fallback word */
        out.chipWord = CHIP_WORD_FALLBACK;
    }

    return out;
}

/* battle_getChipWordIfUsable(chip id, preserved value) -> chip word */
Next battle_getChipWordIfUsable(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r6 = R6;
    ChipWordResult res = chip_word_if_usable(R0, R4);
    R0 = res.chipWord;
    R4 = res.preservedValue;
    R1 = saved_r1;
    R2 = saved_r2;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── getChipID_802A54E ── */
s32 check_battle_chip(u32 packedChip);

/* getChipID_802A54E: 0802A54E-0802A564 THUMB
 * Returns the chip ID unchanged when the anti-cheat check passes; otherwise returns the
 * fallback chip ID 0x3785. Callers only read the returned chip ID, and all other registers are preserved. */
#define CHIP_ID_FALLBACK 0x3785u

/* Called directly by other files, so it is not static. */
u32 get_chip_id(u32 chip_id) {
    if (check_battle_chip(chip_id) != 0) { /* the anti-cheat check failed, use the fallback ID */
        return CHIP_ID_FALLBACK;
    }
    return chip_id;
}

/* getChipID_802A54E: chip ID in, chip ID out */
Next getChipID_802A54E(void) {
    u32 saved1 = R1, saved2 = R2, saved3 = R3, saved6 = R6;
    R0 = get_chip_id(R0);
    R1 = saved1, R2 = saved2, R3 = saved3, R6 = saved6;
    RETURN_TO_CALLER();
}

/* ── battle_getActorEmotion_802A564 ── */
BattleEmotion forward_battle_emotion(u32 alliance);
PlayerEmotionPriority player_emotion_priority(u32 alliance);

/* battle_getActorEmotion_802A564: the emotion of the player on this side, for the
 * alliance of ACTOR. Alliance 0 takes the battle emotion, any other the player's
 * emotion priority; transformation, mood and Beast Out counter come with both. */
BattleEmotion battle_getActorEmotion(Rec_battle_getActorEmotion_actor *actor) {
    u32 player_side = eToolkit.BattleStatePtr->PlayerSide;

    if (actor->unk_15 == 0) {
        return forward_battle_emotion(player_side);
    }

    PlayerEmotionPriority player = player_emotion_priority(player_side);
    return (BattleEmotion){.emotion = player.priority,
                           .transformation = player.transformation,
                           .mood = player.mood,
                           .beastOutCounter = player.beast_out_counter};
}

/* battle_getActorEmotion_802A564(r5 = actor) -> r0 emotion, r1 transformation, r2 mood, r3 Beast Out counter */
Next battle_getActorEmotion_802A564(void) {
    BattleEmotion res = battle_getActorEmotion(G(Rec_battle_getActorEmotion_actor, R5));
    R0 = res.emotion;
    R1 = res.transformation;
    R2 = res.mood;
    R3 = res.beastOutCounter;
    RETURN_TO_CALLER();
}

/* ── battle_checkEmotionAllowsAction_802A57E ── */
BattleEmotion battle_getActorEmotion(Rec_battle_getActorEmotion_actor *actor);

enum {
    EMOTION_NEVER_ALLOWS = 5,     /* this emotion always forbids the action */
    EMOTION_ALLOWS_WITH_FLAG = 1, /* this emotion needs byte_20349B0 set */
    TRANSFORMATION_LIMIT = 0xB    /* allowed only for transformations below this */
};

/* Check whether the actor's battle emotion allows some action:
 *   - the never-allowing emotion                     -> no
 *   - the flag-dependent emotion with the flag clear -> no
 *   - otherwise only while the transformation value is below the limit (signed) */
EmotionCheck check_emotion(S20364C0 *actor) {
    BattleEmotion state = battle_getActorEmotion((Rec_battle_getActorEmotion_actor *)actor);
    EmotionCheck check = {0, state.beastOutCounter};

    if (state.emotion == EMOTION_NEVER_ALLOWS) {
        return check;
    }
    if (state.emotion == EMOTION_ALLOWS_WITH_FLAG && byte_20349B0 == 0) {
        return check;
    }

    check.allowed = (s32)state.transformation < TRANSFORMATION_LIMIT;
    return check;
}

u32 check_emotion_ok(S20364C0 *actor) {
    return check_emotion(actor).allowed;
}

Next battle_checkEmotionAllowsAction_802A57E(void) {
    EmotionCheck check = check_emotion(G(S20364C0, R5));
    R0 = check.allowed;
    R3 = check.beastOutCounter;
    RETURN_TO_CALLER();
}

/* ── battle_isBeastOverEnabled_802A5A0 ── */
ActiveChipLoc locate_active_chip(u32 slot);
u32 get_battle_mode(void);
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);

enum {
    BEAST_OVER_CHECK_SLOT = 8,     /* active-chip entry examined by the check */
    BEAST_OVER_BLOCKING_VALUE = 8, /* first byte of that entry which rules Beast Over out */
    NAVI_STAT_BEAST_OVER = 0x61,   /* NaviStats byte offset: 1 when Beast Over is on */

    /* battle modes without Beast Over */
    FIRST_EXCLUDED_BATTLE_MODE = 1,
    SECOND_EXCLUDED_BATTLE_MODE = 6,
    THIRD_EXCLUDED_BATTLE_MODE = 7,
    FOURTH_EXCLUDED_BATTLE_MODE = 9
};

/* Beast Over is enabled when the examined active-chip entry does not hold the
 * blocking value, the battle mode is not one of the excluded modes, and the
 * player's Beast Over navi stat is 1.
 * Returns 1 if enabled, else 0. */
u32 is_beast_over_enabled(void) {
    ActiveChipLoc chip = locate_active_chip(BEAST_OVER_CHECK_SLOT);
    if (*((u8 *)chip.entry) == BEAST_OVER_BLOCKING_VALUE) {
        return 0;
    }

    u32 battle_mode = get_battle_mode();
    if (battle_mode == FIRST_EXCLUDED_BATTLE_MODE || battle_mode == SECOND_EXCLUDED_BATTLE_MODE ||
        battle_mode == THIRD_EXCLUDED_BATTLE_MODE || battle_mode == FOURTH_EXCLUDED_BATTLE_MODE) {
        return 0;
    }

    u32 player_side = eToolkit.BattleStatePtr->PlayerSide;
    return get_navi_stats_byte_GetBattleNaviStatsByte(player_side, NAVI_STAT_BEAST_OVER) == 1;
}

/* battle_isBeastOverEnabled_802A5A0(r10 = battle toolkit) -> r0 */
Next battle_isBeastOverEnabled_802A5A0(void) {
    R0 = is_beast_over_enabled();
    RETURN_TO_CALLER();
}

/* ── battle_checkActiveSlot8NaviStatReady_802A5DA ── */
/* layout as this function uses it: one 12-byte entry of the active-chip list */

enum {
    CHECKED_CHIP_SLOT = 8,
    EMPTY_CHIP_ENTRY = 8,      /* first byte of a slot that holds no chip */
    REGULAR_BATTLE_MODE_A = 0, /* the battle modes that check the navi's stats */
    REGULAR_BATTLE_MODE_B = 5,
    REGULAR_BATTLE_MODE_C = 8,
    REGULAR_BATTLE_MODE_D = 10,
    REGULAR_BATTLE_MODE_E = 11,
    NAVI_STATS_READY_OFFSET = 0x60, /* byte of the NaviStats record */
    NAVI_STATS_READY = 1
};

ActiveChipLoc locate_active_chip(u32 slot);

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_checkActiveSlot8NaviStatReady_802A5DA(void) {
    return get_battle_mode();
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_battle_checkActiveSlot8NaviStatReady_802A5DA(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

/* Whether an active Navi's ready status is checked in this battle mode. */
static bool battle_mode_checks_navi_stats(u32 mode) {
    return mode == REGULAR_BATTLE_MODE_A || mode == REGULAR_BATTLE_MODE_B || mode == REGULAR_BATTLE_MODE_C ||
           mode == REGULAR_BATTLE_MODE_D || mode == REGULAR_BATTLE_MODE_E;
}

/* Returns 1 if active chip slot 8 holds a chip, the battle mode checks navi stats
 * and the player side's navi stats mark it ready, else 0. */
u32 check_active_slot8_navi_ready(void) {
    ActiveChipLoc loc = locate_active_chip(CHECKED_CHIP_SLOT);

    ActiveChipEntry *chip = loc.entry;
    if (chip->unk_00 == EMPTY_CHIP_ENTRY) {
        return 0;
    }

    if (!battle_mode_checks_navi_stats(call_GetBattleMode_battle_checkActiveSlot8NaviStatReady_802A5DA())) {
        return 0;
    }

    u32 player_side = eToolkit.BattleStatePtr->PlayerSide;
    u32 navi_stat =
        call_GetBattleNaviStatsByte_battle_checkActiveSlot8NaviStatReady_802A5DA(player_side, NAVI_STATS_READY_OFFSET);
    return navi_stat == NAVI_STATS_READY;
}

/* battle_checkActiveSlot8NaviStatReady_802A5DA: inputs r10 lr; outputs r0 (r4 is preserved).
 * The original sets r4 to 0/1 internally, but its final pop {r4,pc} restores the caller's r4
 * on every path, so the adapter must leave R4 untouched. */
Next battle_checkActiveSlot8NaviStatReady_802A5DA(void) {
    R0 = check_active_slot8_navi_ready();
    RETURN_TO_CALLER();
}

/* ── battle_clearActiveChipState2 ── */
FolderScan scan_folder_chips(void);
ActiveChipLoc locate_active_chip(u32 slot);

enum {
    CHIP_STATE_TO_CLEAR = 2 /* active-chip state byte value that is reset to 0 */
};

/* Walk the active chip slots and reset any slot in the state to clear.
 * The number of slots visited is the folder chip count, capped by the owner's slot limit.
 * The first slot is always visited, even if that limit is 0.
 * Returns the folder scan. */
FolderScan clear_active_chip_state2(S20364C0 *owner) {
    FolderScan folder = scan_folder_chips();
    s32 chipCount = folder.count;
    s32 slotLimit = owner->Unk_06;
    s32 numSlots = chipCount < slotLimit ? chipCount : slotLimit;
    s32 slot = 0;

    do {
        /* the slot lookup yields the entry's address as a plain number */
        ActiveChipEntry *chip = locate_active_chip(slot).entry;
        if (chip->unk_07 == CHIP_STATE_TO_CLEAR) {
            chip->unk_07 = 0;
        }
        slot++;
    } while (slot < numSlots);

    return folder;
}

/* battle_clearActiveChipState2(r5 = owner of the chip limit) -> r2, r3 as the folder scan leaves them */
Next battle_clearActiveChipState2(void) {
    u32 savedR4 = R4;
    FolderScan folder = clear_active_chip_state2(G(S20364C0, R5));
    R2 = folder.entryAddr;
    R3 = folder.slotsLeft;
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── expireBattleFlag_802A646 ── */
void expire_battle_flag(Rec_expire_battle_flag_battleObject *battleObject) {
    BattleState *battleState = eToolkit.BattleStatePtr;

    if (!battleState->HasTagChipPair) {
        return;
    }

    /* Clear the flag once the object's counter passes the expiration threshold. */
    u8 threshold = battleState->TagChipFolderIndex;
    u8 counter = battleObject->unk_06;
    if (counter > threshold) {
        battleState->HasTagChipPair = 0;
    }
}

Next expireBattleFlag_802A646(void) {
    expire_battle_flag(G(Rec_expire_battle_flag_battleObject, R5));
    RETURN_TO_CALLER();
}
