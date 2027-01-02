/*
 * menu/folder_edit_menu.c
 * The folder edit screen: states, input, sort and dialogs.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battleObject_dispatchUpdateByState_8133200 ── */
void init_chip_select(void);
void dispatch_object_update_or_effect(SubMenu *menu, u32 sound_param, u32 b_press_arg, u32 panel_arg, u32 *queue_word,
                                      u32 *ai_arg, u32 *list_last_row, u32 *list_wrap);
void run_state_handler_and_draw_box(SubMenu *object);
void dispatch_state_draw(SubMenu *submenu, u32 script_context);

/* Selectors of off_8133214 (a byte offset; the ROM words, in order: 0x08133229, 0x081333a1, 0x0813399d, 0x08133229, 0x08133a45). */
enum {
    RUN_BATTLE_INIT_CHIP_SELECT_FROM_OVERLAY = 0,
    RUN_BATTLE_DISPATCH_OBJECT_UPDATE_OR_EFFECT = 4,
    RUN_SUB_8133200 = 8,
    RUN_BATTLE_INIT_CHIP_SELECT_FROM_OVERLAY_3 = 12,
    RUN_SUBMENU_DISPATCH_STATE_DRAW = 16,
};

/* Run the handler of the current menu state. The selector is a byte offset into the handler table. */
void dispatch_battle_update(SubMenu *menu, u32 sound_param, u32 b_press_arg, u32 panel_arg) {
    /* what the handlers leave in these is not read after the call */
    u32 queue_word = 0;
    u32 ai_arg = 0;
    u32 list_last_row = 0;
    u32 list_wrap = 0;
    switch (menu->JumpOffset01) {
    case RUN_BATTLE_INIT_CHIP_SELECT_FROM_OVERLAY:
        init_chip_select();
        break;
    case RUN_BATTLE_DISPATCH_OBJECT_UPDATE_OR_EFFECT:
        dispatch_object_update_or_effect(menu, sound_param, b_press_arg, panel_arg, &queue_word, &ai_arg,
                                         &list_last_row, &list_wrap);
        break;
    case RUN_SUB_8133200:
        run_state_handler_and_draw_box(menu);
        break;
    case RUN_BATTLE_INIT_CHIP_SELECT_FROM_OVERLAY_3:
        init_chip_select();
        break;
    case RUN_SUBMENU_DISPATCH_STATE_DRAW:
        dispatch_state_draw(menu, b_press_arg);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_dispatchUpdateByState_8133200(r5 = menu) */
Next battleObject_dispatchUpdateByState_8133200(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_battle_update(G(SubMenu, R5), R2, R4, R6);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initChipSelectFromOverlay_8133228 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_battle_initChipSelectFromOverlay_8133228(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_battle_initChipSelectFromOverlay_8133228(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_battle_initChipSelectFromOverlay_8133228(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_battle_resetEStructRecords_8046664_result;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result
call_battle_resetEStructRecords_8046664_battle_initChipSelectFromOverlay_8133228(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result){R4, R5, R6, R7};
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battle_initChipSelectFromOverlay_8133228;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battle_initChipSelectFromOverlay_8133228
call_battleObject_advanceAnimTableBy0xFF_8120CC8_battle_initChipSelectFromOverlay_8133228(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battle_initChipSelectFromOverlay_8133228){
        result.index, result.byte};
}

u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_isOpen_81355D8_battle_initChipSelectFromOverlay_8133228(void) {
    u32 result = submenu_state_not_0x20();
    return result == 0;
}

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_battle_initChipSelectFromOverlay_8133228(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

typedef struct {
    u32 r5;
    bool z, n;
} call_battle_buildChipPackFromFolderEntriesAltEntry_result;
/* register form: generated wrapper: battle_buildChipPackFromFolderEntriesAltEntry has no typed C interface yet */
static inline call_battle_buildChipPackFromFolderEntriesAltEntry_result
call_battle_buildChipPackFromFolderEntriesAltEntry(u32 *r0, Rec_register_counter_hit_source *r1, u32 r2, u32 r3, u32 r4,
                                                   u32 r5, u32 r6, u32 r7) {
    R0 = (u32)(uintptr_t)r0;
    R1 = (u32)(uintptr_t)r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_buildChipPackFromFolderEntriesAltEntry);
    return (call_battle_buildChipPackFromFolderEntriesAltEntry_result){R5, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r5;
    bool z, n;
} call_battle_buildChipPackFromFolderEntries_811FCB8_result;
/* register form: generated wrapper: battle_buildChipPackFromFolderEntries_811FCB8 has no typed C interface yet */
static inline call_battle_buildChipPackFromFolderEntries_811FCB8_result
call_battle_buildChipPackFromFolderEntries_811FCB8_battle_initChipSelectFromOverlay_8133228(
    u32 r0, Rec_register_counter_hit_source *r1, u32 r2, Rec_unk_20343E0 *r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = (u32)(uintptr_t)r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_buildChipPackFromFolderEntries_811FCB8);
    return (call_battle_buildChipPackFromFolderEntries_811FCB8_result){R5, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r4;
    SubMenu *r5;
    u32 r7;
} call_screen_initData_8133EC0_result;
/* register form: generated wrapper: screen_initData_8133EC0 has no typed C interface yet */
static inline call_screen_initData_8133EC0_result call_screen_initData_8133EC0(void) {
    GUEST_CALL(screen_initData_8133EC0);
    return (call_screen_initData_8133EC0_result){R4, G(SubMenu, R5), R7};
}

typedef struct {
    u32 r2, r3, r5, r6, r7;
} call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_initChipSelectFromOverlay_8133228;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_initChipSelectFromOverlay_8133228
call_chatbox_runScript_803FD9C_on_eTextScript2028A20_battle_initChipSelectFromOverlay_8133228(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_initChipSelectFromOverlay_8133228){
        R2, R3, R5, R6, R7};
}

void battle_clear_buffer(u32 dst);
/* generated wrapper: battle_ClearBuffer_811FE34 calls its typed function battle_clear_buffer directly (C values, no guest registers) */
static inline void call_battle_ClearBuffer_811FE34_battle_initChipSelectFromOverlay_8133228(u32 dst) {
    battle_clear_buffer(dst);
}

void zero_fill_0xA000_words(u32 dst);
/* generated wrapper: zeroFill_0xA000Words_811FF6C calls its typed function zero_fill_0xA000_words directly (C values, no guest registers) */
static inline void call_zeroFill_0xA000Words_811FF6C(u32 dst) {
    zero_fill_0xA000_words(dst);
}

u32 take_chips_from_other_folders(u32 selectedFolder);
/* generated wrapper: sub_811FDB8 calls its typed function take_chips_from_other_folders directly (C values, no guest registers) */
static inline bool call_sub_811FDB8(u32 selectedFolder) {
    u32 result = take_chips_from_other_folders(selectedFolder);
    return result == 0;
}

typedef struct {
    u32 r0;
    SubMenu *r5;
} call_buildChipSearchTable_811FE7C_result;
/* register form: generated wrapper: buildChipSearchTable_811FE7C has no typed C interface yet */
static inline call_buildChipSearchTable_811FE7C_result call_buildChipSearchTable_811FE7C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(buildChipSearchTable_811FE7C);
    return (call_buildChipSearchTable_811FE7C_result){R0, G(SubMenu, R5)};
}

typedef struct {
    u32 r4, r5, r6, r7, r9, r10, r11, r12;
} call_battle_fieldLockDispatch_8120018_result_battle_initChipSelectFromOverlay_8133228;
/* register form: generated wrapper: battle_fieldLockDispatch_8120018 has no typed C interface yet */
static inline call_battle_fieldLockDispatch_8120018_result_battle_initChipSelectFromOverlay_8133228
call_battle_fieldLockDispatch_8120018_battle_initChipSelectFromOverlay_8133228(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(battle_fieldLockDispatch_8120018);
    return (call_battle_fieldLockDispatch_8120018_result_battle_initChipSelectFromOverlay_8133228){R4, R5,  R6,  R7,
                                                                                                   R9, R10, R11, R12};
}

void setup_chip_select_e_structs(u32 fallback_owner);
/* generated wrapper: battle_setupChipSelectEStructs calls its typed function setup_chip_select_e_structs directly (C values, no guest registers) */
static inline void call_battle_setupChipSelectEStructs(u32 fallback_owner) {
    setup_chip_select_e_structs(fallback_owner);
}

typedef struct {
    SubMenu *r5;
    u32 r7;
} call_battle_spawnChipSelectHeaderEntries_81340DC_result;
/* register form: generated wrapper: battle_spawnChipSelectHeaderEntries_81340DC has no typed C interface yet */
static inline call_battle_spawnChipSelectHeaderEntries_81340DC_result call_battle_spawnChipSelectHeaderEntries_81340DC(
    void) {
    GUEST_CALL(battle_spawnChipSelectHeaderEntries_81340DC);
    return (call_battle_spawnChipSelectHeaderEntries_81340DC_result){G(SubMenu, R5), R7};
}

typedef struct {
    SubMenu *r5;
} call_battleObject_handleMoveAlignment_81352A0_result;
/* register form: generated wrapper: battleObject_handleMoveAlignment_81352A0 has no typed C interface yet */
static inline call_battleObject_handleMoveAlignment_81352A0_result call_battleObject_handleMoveAlignment_81352A0(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, SubMenu *r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(battleObject_handleMoveAlignment_81352A0);
    return (call_battleObject_handleMoveAlignment_81352A0_result){G(SubMenu, R5)};
}

typedef struct {
    SubMenu *r5;
} call_registerBattleStartScript_81355EC_result;
/* register form: generated wrapper: registerBattleStartScript_81355EC has no typed C interface yet */
static inline call_registerBattleStartScript_81355EC_result call_registerBattleStartScript_81355EC(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(registerBattleStartScript_81355EC);
    return (call_registerBattleStartScript_81355EC_result){G(SubMenu, R5)};
}

BattleFieldsResult setBattleFieldsFromObject(SubMenu *obj);
/* generated wrapper: battle_setFieldsFromObj_81340FC calls its typed function setBattleFieldsFromObject directly (C values, no guest registers) */
static inline u32 call_battle_setFieldsFromObj_81340FC_battle_initChipSelectFromOverlay_8133228(SubMenu *obj) {
    setBattleFieldsFromObject(obj);
    return (u32)(uintptr_t)obj;
}

/* Fields of the chip select work struct (r5, handed back by the callees). */
#define oChipSelect_SubState    0x02
#define oChipSelect_FolderIndex 0x0C

#define FOLDER_DATA_SIZE           0x3C
#define CHIP_SELECT_STATE_RUNNING  4
#define CHIP_SELECT_SUBSTATE_ERROR 8

/* Set the display control and zero the background scroll registers for chip select. */
static void reset_render_info(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u32 offset;

    render_info->LCDControl = 0x1F40;
    for (offset = 0x10; offset <= 0x1A; offset += 2) {
        ST16((uintptr_t)render_info + offset, 0);
    }
}

/* Clear the chip select work struct to its starting values. */
static void reset_chip_select_work(Rec_reset_chip_select_work_work *work) {
    u32 packed_frames;

    work->unk_18 = 0;
    work->unk_1A = 0;
    work->unk_0E = 0;
    work->unk_0F = 0;
    work->unk_24 = 0;
    work->unk_20 = 0;
    work->unk_26 = 0;
    work->unk_22 = 0;
    work->unk_2E = 0;
    work->unk_2A = 0;
    work->unk_30 = 0;
    work->unk_2C = 0;
    work->unk_38 = 0;
    work->unk_34 = 0;
    work->unk_3A = 0;
    work->unk_36 = 0;
    work->unk_10 = 0;
    work->unk_11 = 0;
    work->unk_4C = 0;
    work->unk_44 = 0;
    work->unk_48 = 0;

    /* two animation table results packed into one byte (low and high nibble) */
    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battle_initChipSelectFromOverlay_8133228 anim =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_battle_initChipSelectFromOverlay_8133228(
            0, G(u8, A_dword_81331FC));
    packed_frames = anim.index | (anim.byte << 4);
    work->unk_12 = packed_frames;
    work->unk_13 = packed_frames;
    work->unk_15 = packed_frames;
    work->unk_16 = packed_frames;

    work->unk_1E = 0x1E;
    work->unk_17 = 0x1E;
    work->unk_1C = 0xFFFF;
    work->unk_5C = 0xFFFF;
    work->unk_60 = 0xFFFF;
    work->unk_64 = 0;
}

/* Set up the chip select screen: build the chip pack from the folder (showing an error script if that
 * fails), then create the screen's objects. */
void init_chip_select(void) {
    bool pack_failed;
    u32 r7;

    call_ZeroFillGFX30025c0_battle_initChipSelectFromOverlay_8133228();
    call_toolkit_applyOverlayPalette_80015FC_battle_initChipSelectFromOverlay_8133228(0x10);
    reset_render_info();
    call_SetScreenFade_battle_initChipSelectFromOverlay_8133228(8, 0x10);

    call_battle_resetEStructRecords_8046664_result records =
        call_battle_resetEStructRecords_8046664_battle_initChipSelectFromOverlay_8133228();
    reset_chip_select_work(G(Rec_reset_chip_select_work_work, records.r5));

    if (!call_submenu_isOpen_81355D8_battle_initChipSelectFromOverlay_8133228()) {
        call_CopyBytes_battle_initChipSelectFromOverlay_8133228(G(u8, A_unk_20251A0), G(u8, A_unk_20376AC),
                                                                FOLDER_DATA_SIZE);
        pack_failed = !call_battle_buildChipPackFromFolderEntriesAltEntry(
                           unk_20251A0, G(Rec_register_counter_hit_source, A_word_202A020), 1, A_unk_20343E0,
                           records.r4, records.r5, records.r6, records.r7)
                           .z;
    } else {
        pack_failed =
            !call_battle_buildChipPackFromFolderEntries_811FCB8_battle_initChipSelectFromOverlay_8133228(
                 LD8(records.r5 + oChipSelect_FolderIndex), G(Rec_register_counter_hit_source, A_word_202A020), 0,
                 unk_20343E0, records.r4, records.r5, records.r6, records.r7)
                 .z;
    }

    if (!pack_failed) {
        call_screen_initData_8133EC0_result screen = call_screen_initData_8133EC0();

        if (!call_submenu_isOpen_81355D8_battle_initChipSelectFromOverlay_8133228()) {
            call_zeroFill_0xA000Words_811FF6C(A_unk_202A3E0);
            screen.r5->PieceXOrCount = 0;
            screen.r5->JumpOffset02 = 0;
            r7 = screen.r7;
        } else if (!call_sub_811FDB8(screen.r5->SubStateOffset)) {
            pack_failed = true;
        } else {
            call_buildChipSearchTable_811FE7C_result table = call_buildChipSearchTable_811FE7C(A_unk_202A3E0, 0);
            table.r5->PieceXOrCount = table.r0;

            call_battle_fieldLockDispatch_8120018_result_battle_initChipSelectFromOverlay_8133228 lock =
                call_battle_fieldLockDispatch_8120018_battle_initChipSelectFromOverlay_8133228(A_unk_202A3E0, table.r0,
                                                                                               7, 0);
            S2001c04 *toolkit_data = eToolkit.S2001c04_Ptr;
            ST8((uintptr_t)toolkit_data + 2, 7);
            ST8((uintptr_t)toolkit_data + 3, 0);
            ST8(lock.r5 + oChipSelect_SubState, 0);
            r7 = lock.r7;
        }
    }

    if (pack_failed) {
        call_screen_initData_8133EC0_result screen = call_screen_initData_8133EC0();
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_initChipSelectFromOverlay_8133228 chatbox =
            call_chatbox_runScript_803FD9C_on_eTextScript2028A20_battle_initChipSelectFromOverlay_8133228(
                0, screen.r4, (u32)(uintptr_t)screen.r5);
        call_battle_ClearBuffer_811FE34_battle_initChipSelectFromOverlay_8133228(A_word_202A020);
        call_zeroFill_0xA000Words_811FF6C(A_unk_202A3E0);
        ST8(chatbox.r5 + oChipSelect_SubState, CHIP_SELECT_SUBSTATE_ERROR);
        r7 = chatbox.r7;
    }

    call_battle_setupChipSelectEStructs(r7);
    call_battle_spawnChipSelectHeaderEntries_81340DC_result header = call_battle_spawnChipSelectHeaderEntries_81340DC();
    SubMenu *work = header.r5;

    if (call_submenu_isOpen_81355D8_battle_initChipSelectFromOverlay_8133228()) {
        call_battleObject_handleMoveAlignment_81352A0_result aligned = call_battleObject_handleMoveAlignment_81352A0(
            A_word_202A020, A_byte_8133154, 0xA5, 0x28, 4, work, header.r7);
        work = call_registerBattleStartScript_81355EC(aligned.r5).r5;
    }

    work = G(SubMenu, call_battle_setFieldsFromObj_81340FC_battle_initChipSelectFromOverlay_8133228(work));
    work->JumpOffset01 = CHIP_SELECT_STATE_RUNNING;
}

Next battle_initChipSelectFromOverlay_8133228(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_chip_select();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectUpdateOrEffect_81333A0 ── */
BattleFieldsResult setBattleFieldsFromObject(SubMenu *obj);
void draw_submenu_box(Rec_draw_submenu_box_battle_object *submenu);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites_with_queue_word(u32 *queue_word);
void run_shield_or_status_effect_action(u8 *object);
spawn_fixed_arg_result battle_spawnFixedArgEffect_wrapper(u32 kept_a, u8 *object, u32 kept_c);
PanelGridResult queue_oam_panel_grid(SubMenu *obj, u32 unchanged_row, u32 *leftover);
ShieldEffectUpdate apply_shield_status_effect(u8 *object);
void battle_object_update_battle_objectUpdate_8133400(SubMenu *submenu, u32 caller_value);
u32 folder_edit_dispatch(SubMenu *menu, u32 sound_param, u32 b_press_arg, u32 panel_arg, u32 *ai_arg,
                         u32 *list_last_row, u32 *list_wrap);
void submenu_handleSelectAFromList(SubMenu *menu);
u32 run_submenu_dispatch(SubMenu *submenu, u32 sound_arg, u32 picked_panel, u32 *wrap_mode, u32 *last_visible_row);
SubMenu *beast_out_menu_update(SubMenu *submenu);

enum {
    /* byte offsets into the update handler table (submenu byte 2) */
    MENU_OBJECT_UPDATE = 0,
    MENU_FOLDER_EDIT = 4,
    MENU_SELECT_FROM_LIST = 8,
    MENU_BEAST_SP = 0xC,
    MENU_BEAST_OUT = 0x10,

    /* folder edit step (submenu byte 3) on which no effects or panel grid are drawn */
    FOLDER_EDIT_STEP_WITHOUT_EFFECTS = 0xC,
};

/* One submenu frame: run the handler of the current submenu, draw the box and the sprites,
 * then the effects that belong on top of this submenu. */
void dispatch_object_update_or_effect(SubMenu *menu, u32 sound_param, u32 b_press_arg, u32 panel_arg, u32 *queue_word,
                                      u32 *ai_arg, u32 *list_last_row, u32 *list_wrap) {
    switch (menu->JumpOffset02) {
    case MENU_OBJECT_UPDATE:
        battle_object_update_battle_objectUpdate_8133400(menu, b_press_arg);
        break;
    case MENU_FOLDER_EDIT:
        folder_edit_dispatch(menu, sound_param, b_press_arg, panel_arg, ai_arg, list_last_row, list_wrap);
        break;
    case MENU_SELECT_FROM_LIST:
        submenu_handleSelectAFromList(menu);
        break;
    case MENU_BEAST_SP:
        u32 last_visible_row = 0;
        run_submenu_dispatch(menu, 0, 0, list_wrap, list_last_row);
        break;
    case MENU_BEAST_OUT:
        beast_out_menu_update(menu);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }

    setBattleFieldsFromObject(menu);
    draw_submenu_box((Rec_draw_submenu_box_battle_object *)menu);
    run_all_update_handlers();

    /* The handler's values must outlast the sprite update. */
    u32 saved_ai_arg = *ai_arg;
    u32 saved_last_row = *list_last_row;
    u32 saved_wrap = *list_wrap;
    update_estruct_sprites_with_queue_word(queue_word);
    *ai_arg = saved_ai_arg;
    *list_last_row = saved_last_row;
    *list_wrap = saved_wrap;

    u32 menu_offset = menu->JumpOffset02;
    if (menu_offset == MENU_BEAST_SP) {
        if (menu->JumpOffset03 != 0) {
            apply_shield_status_effect((u8 *)menu);
        }
        return;
    }
    if (menu_offset == MENU_FOLDER_EDIT && menu->JumpOffset03 == FOLDER_EDIT_STEP_WITHOUT_EFFECTS) {
        return;
    }

    /* Shield/status effect, fixed-argument effect, then the panel grid. */
    run_shield_or_status_effect_action((u8 *)menu);
    spawn_fixed_arg_result spawned = battle_spawnFixedArgEffect_wrapper(b_press_arg, (u8 *)menu, panel_arg);
    queue_oam_panel_grid(menu, spawned.second, queue_word);
}

Next battle_dispatchObjectUpdateOrEffect_81333A0(void) {
    dispatch_object_update_or_effect(G(SubMenu, R5), R2, R4, R6, &R3, &R8, &R9, &R12);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdate_8133400 ── */
u32 screen_fade_active_flag(void);
void ensure_submenu_cleared(SubMenu *menu);
object_resolve_regs resolve_table_entry_by_index(SubMenu *object);
void render_folder_and_chips(SubMenu *submenu);
align_row_offset_result battleObject_alignRowOffsetCheckSN3(u32 preserved_value, SubMenu *check_context_in);
u32 battle_ai_run_turn(u32 panel_context, u32 sub_mode, SubMenu *turn_arg);

enum {
    FADE_FLAG_ACTIVE = 1,      /* value of the first fade slot's active flag that skips the state change */
    SUBMENU_STATE_NO_FADE = 4, /* submenu state entered when the fade flag is not set */
    TURN_ACTION_FIRST = 5,     /* first turn action dispatched each frame */
    TURN_ACTION_SECOND = 6     /* second turn action dispatched each frame */
};

/*
 * Per-frame update of the battle submenu object.
 * Unless the screen fade flag is active, moves the submenu to its no-fade state
 * and restarts that state's step.  Then clears the background if the menu is
 * closed, resolves the table entry, draws the folder and chips, checks the row
 * alignment and runs the two turn actions.
 */
void battle_object_update_battle_objectUpdate_8133400(SubMenu *submenu, u32 caller_value) {
    if (screen_fade_active_flag() != FADE_FLAG_ACTIVE) {
        submenu->JumpOffset02 = SUBMENU_STATE_NO_FADE;
        submenu->JumpOffset03 = 0;
    }

    ensure_submenu_cleared(submenu);
    resolve_table_entry_by_index(submenu);
    render_folder_and_chips(submenu);
    battleObject_alignRowOffsetCheckSN3(caller_value, submenu);
    battle_ai_run_turn(TURN_ACTION_FIRST, 0, submenu);
    battle_ai_run_turn(TURN_ACTION_SECOND, 1, submenu);
}

/* battle_objectUpdate_8133400(r5 = submenu) */
Next battle_objectUpdate_8133400(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    u32 entry_r7 = R7;
    battle_object_update_battle_objectUpdate_8133400(G(SubMenu, R5), entry_r4);
    R4 = entry_r4;
    R5 = entry_r5;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_handleSelectAFromList_8133434 ── */
void ensure_submenu_cleared(SubMenu *menu);

object_resolve_regs resolve_table_entry_by_index(SubMenu *object);
/* generated wrapper: object_resolveTableEntryByIndex_8134538 calls its typed function resolve_table_entry_by_index directly (C values, no guest registers) */
static inline SubMenu *call_object_resolveTableEntryByIndex_8134538_submenu_handleSelectAFromList_8133434(
    SubMenu *object) {
    return resolve_table_entry_by_index(object).value_b;
}

void apply_beast_status_effect(u8 *object);

void resolve_table_entry_fixed_args(SubMenu *submenu_addr);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_submenu_handleSelectAFromList_8133434(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_submenu_handleSelectAFromList_8133434(void) {
    return chatbox_get_state();
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_submenu_handleSelectAFromList_8133434(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void submenu_confirm_exit_and_fade(u8 selection, SubMenu *menu, u32 r2);

enum {
    CHATBOX_FLAG_LIST_HANDLES_A = 0x80, /* clear: A only closes the list */
    CHATBOX_FLAG_CONFIRM_READY = 0x20,  /* clear: A does nothing yet */
    SUBMENU_STEP_CLOSE_LIST = 4,
    EXIT_CONFIRM_SELECTION = 8,
    /* Second argument of the sound calls, only queued: the queued m4a_SongNumStart never reads it. */
    EXIT_SOUND_PARAM = 0
};

/* Handles A on a select-from-list submenu. The list is closed unless chatbox flag 0x80
 * is set. Flag 0x20 gates the confirm path, and the sound/confirm choice depends on
 * chatbox state. */
void submenu_handleSelectAFromList(SubMenu *menu) {
    ensure_submenu_cleared(menu);
    call_object_resolveTableEntryByIndex_8134538_submenu_handleSelectAFromList_8133434(menu);
    apply_beast_status_effect((u8 *)menu);
    resolve_table_entry_fixed_args(menu);

    /* Flag 0x80 clear: just close the list. */
    if (call_chatbox_mask_eFlags2009F38_submenu_handleSelectAFromList_8133434(CHATBOX_FLAG_LIST_HANDLES_A)) {
        menu->JumpOffset02 = SUBMENU_STEP_CLOSE_LIST;
        menu->JumpOffset03 = menu->YesNoCursor;
        return;
    }

    /* Flag 0x20 clear: nothing to do. */
    if (call_chatbox_mask_eFlags2009F38_submenu_handleSelectAFromList_8133434(CHATBOX_FLAG_CONFIRM_READY)) {
        return;
    }

    /* Chatbox has a state: play the select sound and close the list. */
    if (call_chatbox_GetState_8045F4C_submenu_handleSelectAFromList_8133434() != 0) {
        call_PlaySoundEffect_submenu_handleSelectAFromList_8133434(SOUND_MENU_SELECT, EXIT_SOUND_PARAM);
        menu->JumpOffset02 = SUBMENU_STEP_CLOSE_LIST;
        menu->JumpOffset03 = menu->YesNoCursor;
        return;
    }

    /* Otherwise confirm the exit and fade out. */
    submenu_confirm_exit_and_fade(EXIT_CONFIRM_SELECTION, menu, EXIT_SOUND_PARAM);
    menu->JumpOffset02 = SUBMENU_STEP_CLOSE_LIST;
}

/* submenu_handleSelectAFromList_8133434: r5 = menu, left unchanged */
Next submenu_handleSelectAFromList_8133434(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    submenu_handleSelectAFromList(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuDispatchByBeastSpIndex_8133484 ── */
u32 beastsp_handleInputAndScripts_impl(u32 sound_arg, Chatbox *chatbox);
void dispatch_mode_handler_battle_dispatchModeHandler_8133540(SubMenu *object, u32 picked_panel, u32 *wrap,
                                                              u32 *last_row);
void run_object_state_handler_object_dispatchState(SubMenu *submenu, u32 *active_submenu, u32 *wrap_mode,
                                                   u32 *last_visible_row);
void show_beast_sp_text_unless_done(void);
void render_folder_and_chips(SubMenu *submenu);
void ensure_submenu_cleared(SubMenu *menu);
object_resolve_regs resolve_table_entry_by_index(SubMenu *object);
align_row_offset_result battleObject_alignRowOffsetCheckSN3(u32 preserved_value, SubMenu *check_context_in);
u32 battle_ai_run_turn(u32 panel_context, u32 sub_mode, SubMenu *turn_arg);

/* Step handlers, as byte offsets into the handler table */
enum {
    STEP_INPUT_AND_SCRIPTS = 0,
    STEP_MODE_HANDLER = 4,
    STEP_STATE_DISPATCH = 8,
    STEP_SHOW_TEXT = 0xC,
};

/* The two AI turn runs that end each frame */
enum {
    FIRST_AI_TURN_ACTION = 5,
    FIRST_AI_TURN_SUB_MODE = 0,
    SECOND_AI_TURN_ACTION = 6,
    SECOND_AI_TURN_SUB_MODE = 1,
};

/* Runs the Beast-SP submenu step picked by the byte at +3, redraws the folder and
 * chips, then runs the two AI turns. Returns the submenu address. */
u32 run_submenu_dispatch(SubMenu *submenu, u32 sound_arg, u32 picked_panel, u32 *wrap_mode, u32 *last_visible_row) {
    switch (submenu->JumpOffset03) {
    case STEP_INPUT_AND_SCRIPTS:
        /* the submenu stays in place across the input handler */
        beastsp_handleInputAndScripts_impl(sound_arg, (Chatbox *)submenu);
        break;
    case STEP_MODE_HANDLER:
        dispatch_mode_handler_battle_dispatchModeHandler_8133540(submenu, picked_panel, wrap_mode, last_visible_row);
        break;
    case STEP_STATE_DISPATCH: {
        /* the submenu in use stays the same after the state handler */
        u32 state_submenu = (uintptr_t)submenu;
        run_object_state_handler_object_dispatchState(submenu, &state_submenu, wrap_mode, last_visible_row);
        break;
    }
    case STEP_SHOW_TEXT:
        show_beast_sp_text_unless_done();
        break;
    default:
        break; /* no handler: out of domain */
    }

    render_folder_and_chips(submenu);
    ensure_submenu_cleared(submenu);
    submenu = resolve_table_entry_by_index(submenu).value_b;
    battleObject_alignRowOffsetCheckSN3(picked_panel, submenu);

    battle_ai_run_turn(FIRST_AI_TURN_ACTION, FIRST_AI_TURN_SUB_MODE, submenu);
    battle_ai_run_turn(SECOND_AI_TURN_ACTION, SECOND_AI_TURN_SUB_MODE, submenu);
    return (uintptr_t)submenu;
}

/* The submenu dispatch for callers that only have the submenu: no sound argument or
 * picked panel is given, and the list's wrap mode and last visible row are not kept. */
u32 battleObject_submenuDispatch(SubMenu *battle_object) {
    u32 wrap_mode = 0;
    u32 last_visible_row = 0;
    return run_submenu_dispatch(battle_object, 0, 0, &wrap_mode, &last_visible_row);
}

/* battleObject_submenuDispatchByBeastSpIndex_8133484: r2, r4, r5 -> r5, r9, r12 */
Next battleObject_submenuDispatchByBeastSpIndex_8133484(void) {
    u32 saved_r4 = R4;
    R5 = run_submenu_dispatch(G(SubMenu, R5), R2, R4, &R12, &R9);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── beastsp_handleInputAndScripts ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_isOpen_81355D8_beastsp_handleInputAndScripts(void) {
    u32 result = submenu_state_not_0x20();
    return result == 0;
}

u32 submenu_get_unk02(void);
/* generated wrapper: submenu_getUnk02 calls its typed function submenu_get_unk02 directly (C values, no guest registers) */
static inline u32 call_submenu_getUnk02(void) {
    return submenu_get_unk02();
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_beastsp_handleInputAndScripts(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_beastsp_handleInputAndScripts(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_beastsp_handleInputAndScripts(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void run_eTextScript2028A20_script(u32 scriptIdx);
/* generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 calls its typed function run_eTextScript2028A20_script directly (C values, no guest registers) */
static inline void call_chatbox_runScript_803FD9C_on_eTextScript2028A20(u32 scriptIdx) {
    run_eTextScript2028A20_script(scriptIdx);
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

u32 reset_battle_object_slots(SubMenu *obj);
/* generated wrapper: battleObject_resetSlotFieldsAndFlags_8134FE0 calls its typed function reset_battle_object_slots directly (C values, no guest registers) */
static inline void call_sub_8134FE0(Chatbox *obj) {
    reset_battle_object_slots((SubMenu *)obj);
}

/* Highlighted submenu entries */
enum {
    SUBMENU_SELECTION_OK = 0x24,
    SUBMENU_SELECTION_CANCEL = 0x30,
};

/* Chatbox event flag bit: a selection prompt is showing */
#define CHATBOX_FLAG_PROMPT_SHOWING 0x20

/* Chatbox sub-states written by this handler */
enum {
    CHATBOX_SUBSTATE_DONE = 4,
    CHATBOX_SUBSTATE_NEXT_PAGE = 8,
    CHATBOX_SUBSTATE_CANCEL = 0xC,
};

/* Value stored in the menu's state word when another page follows */
#define CHATBOX_NEXT_SCRIPT_PAGE_PENDING 0xC

/* Value stored in the current-line byte when the player exits */
#define CHATBOX_LINE_EXIT 0x10

/* Text scripts run by this handler */
enum {
    BEASTSP_SCRIPT_EXIT = 0xB,
    BEASTSP_SCRIPT_NEXT_PAGE = 0x10,
    BEASTSP_SCRIPT_DONE = 0x11,
};

/*
 * Beast SP sub-menu tick handler.
 *
 * Each input frame this dispatches based on whether the sub-menu is open:
 *  - If open: check the current highlight (OK / Cancel / other).
 *  - If closed: either exit on SELECT+B, or advance the chatbox script
 *    when the chatbox is displaying a selection prompt.
 *
 * Returns the chatbox address, which the caller keeps unchanged.
 */
u32 beastsp_handleInputAndScripts_impl(u32 sound_arg, Chatbox *chatbox) {
    Chatbox *chatbox_addr = chatbox;

    /* --- Sub-menu open case: decide via the current highlight value --- */
    bool is_open = call_submenu_isOpen_81355D8_beastsp_handleInputAndScripts();

    if (!is_open) {
        u32 selection = call_submenu_getUnk02();

        if (selection == SUBMENU_SELECTION_OK) {
            /* "OK" highlighted: consume the input, do nothing else. */
            return (uintptr_t)chatbox_addr;
        }
        if (selection == SUBMENU_SELECTION_CANCEL) {
            /* "Cancel" highlighted: mark the state and close. */
            chatbox->SubState = CHATBOX_SUBSTATE_CANCEL;
            return (uintptr_t)chatbox_addr;
        }
        /* Other value: fall through to the closed-submenu path below. */
    }

    bool flag_check = call_chatbox_mask_eFlags2009F38_beastsp_handleInputAndScripts(CHATBOX_FLAG_PROMPT_SHOWING);

    if (!flag_check) {
        /* A chatbox prompt is showing: play select sound, then advance or finish the script. */
        (void)call_PlaySoundEffect_beastsp_handleInputAndScripts(SOUND_MENU_SELECT, sound_arg);

        u32 chatbox_state = call_chatbox_GetState_8045F4C();

        if (chatbox_state != 0) {
            /* Chatbox still has content: push next page. */
            (void)call_sub_8134FE0(chatbox_addr);
            ((SubMenu *)chatbox)->SpawnState = CHATBOX_NEXT_SCRIPT_PAGE_PENDING;
            (void)call_chatbox_runScript_803FD9C_on_eTextScript2028A20(BEASTSP_SCRIPT_NEXT_PAGE);
            chatbox->SubState = CHATBOX_SUBSTATE_NEXT_PAGE;
        } else {
            /* Chatbox exhausted: run the "done" script, reset state. */
            (void)call_chatbox_runScript_803FD9C_on_eTextScript2028A20(BEASTSP_SCRIPT_DONE);
            chatbox->SubState = CHATBOX_SUBSTATE_DONE;
            ((SubMenu *)chatbox)->SpawnState = 0;
        }
    } else {
        /* No prompt showing: check for exit on SELECT or B. */
        bool button = call_IsButtonPressed_beastsp_handleInputAndScripts(JOYPAD_SELECT | JOYPAD_B);

        if (!button) {
            /* Button pressed: mark exit, play sound, run exit script. */
            chatbox->CurrLine = CHATBOX_LINE_EXIT;
            (void)call_PlaySoundEffect_beastsp_handleInputAndScripts(SOUND_EXIT_SUBMENU, sound_arg);
            (void)call_chatbox_runScript_803FD9C_on_eTextScript2028A20(BEASTSP_SCRIPT_EXIT);
        }
    }
    return (uintptr_t)chatbox_addr;
}

/* beastsp_handleInputAndScripts(r2, r4, r5) -> r5 */
Next beastsp_handleInputAndScripts(void) {
    R5 = beastsp_handleInputAndScripts_impl(R2, G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchModeHandler_8133540 ── */
SubmenuListRows handle_confirm_or_exit(SubMenu *submenu, u32 lastRow, u32 wrap);
u32 spawn_panel_and_return(u32 picked_panel, SubMenu *object);
void battle_waitChatFlagThenReset(void);
void update_chatbox_state_fields(BattleObject *obj);

/* The object's mode is a byte offset into the handler table. */
enum {
    MODE_CONFIRM_OR_EXIT = 0,
    MODE_CONFIRM_SPAWN_PANEL = 4,
    MODE_WAIT_CHAT_FLAG = 8,
    MODE_UPDATE_CHATBOX_STATE = 12
};

/* Run the handler for the object's current mode.
 * wrap is set from the last submenu_confirm_or_exit call; it stays as it is when there is none.
 * last_row is set from the last handle_confirm_or_exit call; it stays as it is when there is none. */
void dispatch_mode_handler_battle_dispatchModeHandler_8133540(SubMenu *object, u32 picked_panel, u32 *wrap,
                                                              u32 *last_row) {
    switch (object->SpawnState) {
    case MODE_CONFIRM_OR_EXIT:
        SubmenuListRows list_rows = handle_confirm_or_exit(object, *last_row, *wrap);
        *last_row = list_rows.lastRow;
        *wrap = list_rows.wrap;
        break;
    case MODE_CONFIRM_SPAWN_PANEL:
        spawn_panel_and_return(picked_panel, object);
        break;
    case MODE_WAIT_CHAT_FLAG:
        battle_waitChatFlagThenReset();
        break;
    case MODE_UPDATE_CHATBOX_STATE:
        update_chatbox_state_fields((BattleObject *)object);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* battle_dispatchModeHandler_8133540: dispatch on the object's mode; whatever the chosen
 * handler leaves behind is this function's result. */
Next battle_dispatchModeHandler_8133540(void) {
    dispatch_mode_handler_battle_dispatchModeHandler_8133540(G(SubMenu, R5), R4, &R12, &R9);
    RETURN_TO_CALLER();
}

/* ── submenu_handleConfirmOrExitInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_submenu_handleConfirmOrExitInput(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_handleConfirmOrExitInput(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_submenu_handleConfirmOrExitInput(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_isOpen_81355D8_submenu_handleConfirmOrExitInput(void) {
    u32 result = submenu_state_not_0x20();
    return result == 0;
}

void run_eTextScript2028A20_script(u32 scriptIdx);

enum {
    CHATBOX_FLAG_BLOCKS_SUBMENU_INPUT = 0x80,
    SUBMENU_LIST_OPTIONS = 7,
    SUBMENU_STATE_CONFIRMED = 4,
    CLOSE_SCRIPT_NO_SUBMENU = 0x0A,
    CLOSE_SCRIPT_SUBMENU_OPEN = 0x1B
};

/* The list values the menu cursor handler reports; kept as passed in when it does not run. */

/* Handle A/B input on an open submenu.
 *
 *  While the blocking chatbox flag is set, nothing happens.
 *  Otherwise the low-sensitivity held buttons go to the list cursor; if the cursor
 *  or scroll position moved, that is all for this frame.
 *  A pressed: mark the submenu as confirmed (handled by the main loop).
 *  B pressed: play the exit sound, run the closing chatbox script that fits whether
 *  a submenu is open, and clear the submenu's input state.
 */
SubmenuListRows handle_confirm_or_exit(SubMenu *submenu, u32 lastRow, u32 wrap) {
    SubmenuListRows rows = {lastRow, wrap};

    if (!call_chatbox_mask_eFlags2009F38_submenu_handleConfirmOrExitInput(CHATBOX_FLAG_BLOCKS_SUBMENU_INPUT)) {
        return rows;
    }

    Joypad *joypad = eToolkit.JoypadPtr;
    u32 held = joypad->LowSensitivityHeld;

    MenuCursorResult list = adjust_menu_cursor(held, SUBMENU_LIST_OPTIONS, 0, 0, (u8 *)submenu);
    rows.lastRow = list.lastRow;
    rows.wrap = list.wrap;
    if (list.moved != 0) {
        return rows;
    }

    if (!call_IsButtonPressed_submenu_handleConfirmOrExitInput(JOYPAD_A)) {
        submenu->SpawnState = SUBMENU_STATE_CONFIRMED;
        return rows;
    }

    if (call_IsButtonPressed_submenu_handleConfirmOrExitInput(JOYPAD_B)) {
        return rows;
    }

    /* B pressed: exit the submenu */
    call_PlaySoundEffect_submenu_handleConfirmOrExitInput(SOUND_EXIT_SUBMENU, list.cursor);

    u32 script = CLOSE_SCRIPT_NO_SUBMENU;
    if (!call_submenu_isOpen_81355D8_submenu_handleConfirmOrExitInput()) {
        script = CLOSE_SCRIPT_SUBMENU_OPEN;
    }

    run_eTextScript2028A20_script(script);

    /* Clear the submenu's input state */
    submenu->JumpOffset03 = 0;
    submenu->SpawnState = 0;
    return rows;
}

void submenu_confirm_or_exit(SubMenu *submenu) {
    handle_confirm_or_exit(submenu, 0, 0);
}

/* submenu_handleConfirmOrExitInput(r5 = submenu state ptr, r10 = toolkit) */
Next submenu_handleConfirmOrExitInput(void) {
    /* the script runner can change these two; the original keeps them */
    u32 saved_r4 = R4;
    u32 object = R5;
    SubmenuListRows rows = handle_confirm_or_exit(G(SubMenu, object), R9, R12);
    R4 = saved_r4;
    R5 = object;
    R9 = rows.lastRow;
    R12 = rows.wrap;
    RETURN_TO_CALLER();
}

/* ── battle_confirmSpawnPanelWrap ── */
/* battle_confirmSpawnPanel: confirms a panel choice for placing a battle object.
 * Defined elsewhere in the port. */
void confirm_spawn_panel(u32 picked_panel, SubMenu *object);

/* battle_confirmSpawnPanelWrap: 081335B8-081335C0 THUMB, bn6f asm36.s:7029
 * Tail call: passes the picked panel and the object to battle_confirmSpawnPanel
 * and returns to the caller. The callee does not change the picked panel, so the
 * picked panel is returned unchanged for the adapter to write back. */
u32 spawn_panel_and_return(u32 picked_panel, SubMenu *object) {
    confirm_spawn_panel(picked_panel, object);
    return picked_panel;
}

/* battle_confirmSpawnPanelWrap: passes the picked panel and object on, then returns. */
Next battle_confirmSpawnPanelWrap(void) {
    R4 = spawn_panel_and_return(R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitChatFlagThenReset_81335C0 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
void run_eTextScript2028A20_script(u32 scriptIdx);

enum {
    CHAT_WAIT_FLAG = 0x80,         /* chatbox event flag that holds the reset back */
    FLAG_CLEAR_TEXT_SCRIPT = 0x14, /* text script run once the flag is clear */
};

/* While the chatbox flag is set, do nothing. Once it is clear, run the follow-up text script and
 * reset the submenu's state word. The two arguments are handed on to the text script; the object
 * this mode handler works on is always the submenu. */
void battle_waitChatFlagThenReset(void) {
    if (chatbox_mask_eFlags(CHAT_WAIT_FLAG) != 0) {
        return;
    }

    run_eTextScript2028A20_script(FLAG_CLEAR_TEXT_SCRIPT);
    sSubmenu.SpawnState = 0;
}

/* Thin adapter. */
Next battle_waitChatFlagThenReset_81335C0(void) {
    battle_waitChatFlagThenReset();
    RETURN_TO_CALLER();
}

/* ── battle_setBytes2And3IfFlag80Clear_81335D8 ── */
/* Chatbox event flag bit tested before updating an object (bit of eFlags2009F38). */
static const u32 CHATBOX_EVENT_FLAG = 0x80;
/* Object state set while the chatbox flag is up. */
static const u8 OBJECT_STATE_CHATBOX = 4;

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_81335D8(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* If the chatbox flag is clear, do nothing. Otherwise set the object's
 * state to the chatbox state and copy its move sub-state into the list index. */
void update_chatbox_state_fields(BattleObject *obj) {
    if (!call_chatbox_mask_eFlags2009F38_sub_81335D8(CHATBOX_EVENT_FLAG)) {
        return;
    }
    obj->Type = OBJECT_STATE_CHATBOX;
    obj->ListIndex = obj->MoveSubState;
}

/* battle_setBytes2And3IfFlag80Clear_81335D8(r5 = object) */
Next battle_setBytes2And3IfFlag80Clear_81335D8(void) {
    update_chatbox_state_fields(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_dispatchState ── */
u32 handle_jack_in_result(SubMenu *chatAddress);
u32 react_to_jack_in_check(SubMenu *battleObj);
void run_script_12_once(SubMenu *chatbox);
ChatboxCursorRows handle_chatbox_input(SubMenu *obj, u32 lastVisibleRow, u32 wrapMode);
void step_run_script_12_if_flag_80_clear(SubMenu *submenu);
void checkFlagAndAdvanceState(SubMenu *submenu);

/* The submenu's state is a byte offset into the handler table. */
enum {
    STATE_JACK_IN_RESULT = 0x0,
    STATE_JACK_IN_CHECK = 0x4,
    STATE_RUN_SCRIPT_ONCE = 0x8,
    STATE_CHATBOX_INPUT = 0xC,
    STATE_STEP_RUN_SCRIPT = 0x10,
    STATE_WAIT_FLAG_AND_ADVANCE = 0x14
};

/* Runs the handler for the submenu's current state. Handlers that select a new
 * active submenu store it in active_submenu; the others leave it alone.
 * wrap_mode is set from the last submenu_chatbox_input call; it stays as it is when there is none.
 * last_visible_row is set from the last handle_chatbox_input call; it stays as it is when there is none. */
void run_object_state_handler_object_dispatchState(SubMenu *submenu, u32 *active_submenu, u32 *wrap_mode,
                                                   u32 *last_visible_row) {
    switch (submenu->SpawnState) {
    case STATE_JACK_IN_RESULT:
        *active_submenu = handle_jack_in_result(submenu);
        break;
    case STATE_JACK_IN_CHECK:
        *active_submenu = react_to_jack_in_check(submenu);
        break;
    case STATE_RUN_SCRIPT_ONCE:
        run_script_12_once(submenu);
        break;
    case STATE_CHATBOX_INPUT:
        ChatboxCursorRows cursor_rows = handle_chatbox_input(submenu, *last_visible_row, *wrap_mode);
        *last_visible_row = cursor_rows.lastVisibleRow;
        *wrap_mode = cursor_rows.wrapMode;
        *active_submenu = (uintptr_t)submenu;
        break;
    case STATE_STEP_RUN_SCRIPT:
        step_run_script_12_if_flag_80_clear(submenu);
        break;
    case STATE_WAIT_FLAG_AND_ADVANCE:
        checkFlagAndAdvanceState(submenu);
        break;
    default:
        break; /* past the handler table: never happens in the game */
    }
}

/* object_dispatchState (0x081335EC): r5 = submenu. The handler may change the
 * registers this function outputs, so the adapter only restores the return
 * address. */
Next object_dispatchState(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    u32 returnAddress = LR;
    run_object_state_handler_object_dispatchState(G(SubMenu, R5), &R5, &R12, &R9);
    LR = returnAddress;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_handleJackInResult ── */
JackInResult try_jack_in_sub_8133D64(SubMenu *battle_obj, SpawnCellRecord *spawn_cells, const u32 *turn_actions);
void show_cant_jack_in_message(u32 reason);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_eTextScript2028A20_script(u32 scriptIdx);

enum {
    JACK_IN_ACCEPTED = 0,
    JACK_IN_SKIP_MESSAGE = 0x10,
    CHATBOX_NEXT_AFTER_SKIP = 0x08,
    CHATBOX_NEXT_AFTER_JACK_IN = 0x0C,
    CHATBOX_NEXT_AFTER_DENIAL = 0x10,
    JACK_IN_SUCCESS_TEXT_SCRIPT = 0x0C
};

/* Select the next chatbox state and display the jack-in result.
 * Returns the address of the menu, which stays the same on every path. */
u32 handle_jack_in_result(SubMenu *chatAddress) {
    JackInResult attempt = try_jack_in_sub_8133D64(chatAddress, (SpawnCellRecord *)word_202A020, jackInTurnActions);

    if (attempt.reason == JACK_IN_ACCEPTED) {
        play_sound_effect(SOUND_MENU_SELECT, attempt.soundParam);

        /* Set the next state before starting the successful jack-in script. */
        chatAddress->SpawnState = CHATBOX_NEXT_AFTER_JACK_IN;
        run_eTextScript2028A20_script(JACK_IN_SUCCESS_TEXT_SCRIPT);
    } else if (attempt.reason == JACK_IN_SKIP_MESSAGE) {
        chatAddress->SpawnState = CHATBOX_NEXT_AFTER_SKIP;
    } else {
        /* Show the denial message before advancing the chatbox state. */
        show_cant_jack_in_message(attempt.reason);
        chatAddress->SpawnState = CHATBOX_NEXT_AFTER_DENIAL;
    }

    return (uintptr_t)chatAddress;
}

Next chatbox_handleJackInResult(void) {
    u32 entry_r7 = R7;
    R5 = handle_jack_in_result(G(SubMenu, R5));
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_handleSub8133D64Result_8133648 ── */
u32 react_to_jack_in_check(SubMenu *battleObj);
JackInResult try_jack_in_sub_8133D64(SubMenu *battle_obj, SpawnCellRecord *spawn_cells, const u32 *turn_actions);
void show_cant_jack_in_message(u32 reason);
u32 update_history(SubMenu *menu, u32 unchanged_result, u32 preserved_word);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_eTextScript2028A20_script(u32 scriptIdx);

enum {
    JACK_IN_ALLOWED = 0,
    JACK_IN_SPECIAL_REFUSAL = 0x10, /* refusal code that shows no message here */

    MENU_STATE_JACK_IN_REFUSED = 8,
    MENU_STATE_JACK_IN_SPECIAL = 0xC,
    MENU_STATE_JACK_IN_STARTED = 0x14,

    JACK_IN_TEXT_SCRIPT = 0x1A
};

/* Act on the result of a jack-in attempt: start the jack-in, or record why it was refused.
 * Returns the address of the menu. */
u32 react_to_jack_in_check(SubMenu *battleObj) {
    JackInResult check = try_jack_in_sub_8133D64(battleObj, (SpawnCellRecord *)word_202A020, jackInTurnActions);

    if (check.reason == JACK_IN_ALLOWED) {
        /* Update the history rows, play the select sound and start the jack-in script. */
        u32 soundParam = update_history(battleObj, check.soundParam, 0);
        play_sound_effect(SOUND_SELECT_82, soundParam);
        battleObj->SpawnState = MENU_STATE_JACK_IN_STARTED;
        run_eTextScript2028A20_script(JACK_IN_TEXT_SCRIPT);
    } else if (check.reason == JACK_IN_SPECIAL_REFUSAL) {
        battleObj->SpawnState = MENU_STATE_JACK_IN_SPECIAL;
    } else {
        /* Refused: show the "can't jack in" message. */
        show_cant_jack_in_message(check.reason);
        battleObj->SpawnState = MENU_STATE_JACK_IN_REFUSED;
    }

    return (uintptr_t)battleObj;
}

/* battle_handleSub8133D64Result_8133648: r5 -> r5 (r7 is kept across the jack-in attempt). */
Next battle_handleSub8133D64Result_8133648(void) {
    u32 saved_word = R7;
    R5 = react_to_jack_in_check(G(SubMenu, R5));
    R7 = saved_word;
    RETURN_TO_CALLER();
}

/* ── chatbox_showCantJackInMsg ── */
void run_eTextScript2028A20_script(u32 scriptIdx);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

#define CANT_JACK_IN_SCRIPTS ((const u32 *)(uintptr_t)A_byte_8133694)

enum { CANT_JACK_IN_FIRST_REASON = 4 /* the reasons are 4, 8 and 12: byte offsets past this one */ };

/* Show why the player cannot jack in, with the error sound. */
void show_cant_jack_in_message(u32 reason) {
    run_eTextScript2028A20_script(CANT_JACK_IN_SCRIPTS[(reason - CANT_JACK_IN_FIRST_REASON) / sizeof(u32)]);
    play_sound_effect(SOUND_CANT_JACK_IN, 0);
}

/* chatbox_showCantJackInMsg(r0 = reason) */
Next chatbox_showCantJackInMsg(void) {
    show_cant_jack_in_message(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_stateRunScript12Once ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
void run_eTextScript2028A20_script(u32 scriptIdx);

enum {
    CHATBOX_MASKED_FLAG = 0x80,
    CHATBOX_NO_SCRIPT = 0xFFFF,     /* pending operation value: there is no script to run */
    RUN_ONCE_SCRIPT = 12,           /* index in the eTextScript2028A20 archive */
    CHATBOX_STATE_AFTER_SCRIPT = 12 /* spawn state recorded once this step is done */
};

/* Unless chatbox flag 0x80 is set: run script 12 (if there is one) and advance the chatbox state. */
void run_script_12_once(SubMenu *chatbox) {
    if (chatbox_mask_eFlags(CHATBOX_MASKED_FLAG) != 0) {
        return;
    }

    if (chatbox->PendingOperation != CHATBOX_NO_SCRIPT) {
        run_eTextScript2028A20_script(RUN_ONCE_SCRIPT);
    }

    chatbox->SpawnState = CHATBOX_STATE_AFTER_SCRIPT;
}

Next chatbox_stateRunScript12Once(void) {
    run_script_12_once(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_chatboxInputHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_submenu_chatboxInputHandler(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_chatboxInputHandler(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

void run_eTextScript2028A20_script(u32 scriptIdx);

u32 reset_battle_object_slots(SubMenu *obj);
/* generated wrapper: battleObject_resetSlotFieldsAndFlags_8134FE0 calls its typed function reset_battle_object_slots directly (C values, no guest registers) */
static inline void call_battleObject_resetSlotFieldsAndFlags_8134FE0(SubMenu *obj) {
    reset_battle_object_slots(obj);
}

u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_isOpen_81355D8_submenu_chatboxInputHandler(void) {
    u32 result = submenu_state_not_0x20();
    return result == 0;
}

enum {
    CHATBOX_BUSY_FLAG_submenu_chatboxInputHandler = 0x80,
    CHATBOX_MENU_OPTIONS = 7,
    NO_PENDING_OPERATION = 0xFFFF,
    STATE_START = 0,
    STATE_CONFIRMED = 4,
    STATE_EXIT = 8,
    CANCEL_TEXT_SCRIPT_MAIN_MENU = 0x0A,
    CANCEL_TEXT_SCRIPT_IN_SUBMENU = 0x1B,
    EXIT_PENDING_TEXT_SCRIPT = 0x0D
};

/* Values the menu cursor reports, which the handler's caller also receives. */

/* Handles the cursor, A (confirm) and B (cancel) for the chatbox submenu.
 * The row values passed in are returned unchanged if the cursor is not run. */
ChatboxCursorRows handle_chatbox_input(SubMenu *obj, u32 lastVisibleRow, u32 wrapMode) {
    ChatboxCursorRows rows = {lastVisibleRow, wrapMode};

    /* Chatbox is busy: do nothing. */
    if (!call_chatbox_mask_eFlags2009F38_submenu_chatboxInputHandler(CHATBOX_BUSY_FLAG_submenu_chatboxInputHandler)) {
        return rows;
    }

    /* Read the held d-pad/buttons and move the cursor. Stop if it reports a change. */
    u32 joy_held = eToolkit.JoypadPtr->LowSensitivityHeld;
    MenuCursorResult cursor = adjust_menu_cursor(joy_held, CHATBOX_MENU_OPTIONS, 0, 0, (u8 *)obj);
    rows.lastVisibleRow = cursor.lastRow;
    rows.wrapMode = cursor.wrap;
    if (cursor.moved != 0) {
        return rows;
    }

    /* A pressed: restart if no operation is pending, otherwise confirm it. */
    if (!call_IsButtonPressed_submenu_chatboxInputHandler(JOYPAD_A)) {
        u32 state;
        if (obj->PendingOperation == NO_PENDING_OPERATION) {
            state = STATE_START;
        } else {
            state = STATE_CONFIRMED;
        }
        obj->SpawnState = state;
        return rows;
    }

    /* Neither A nor B pressed: nothing to do. */
    if (call_IsButtonPressed_submenu_chatboxInputHandler(JOYPAD_B)) {
        return rows;
    }

    /* B pressed: play the exit sound and close the submenu. */
    play_sound_effect(SOUND_EXIT_SUBMENU, cursor.cursor);

    if (obj->PendingOperation == NO_PENDING_OPERATION) {
        /* Nothing pending: show the text for where we are, then clear the menu state. */
        u32 text = CANCEL_TEXT_SCRIPT_MAIN_MENU;
        if (!call_submenu_isOpen_81355D8_submenu_chatboxInputHandler()) {
            text = CANCEL_TEXT_SCRIPT_IN_SUBMENU;
        }
        run_eTextScript2028A20_script(text);
        obj->JumpOffset03 = 0;
        obj->SpawnState = STATE_START;
        return rows;
    }

    /* Operation pending: run the exit script, reset the slots, and move to the exit state. */
    run_eTextScript2028A20_script(EXIT_PENDING_TEXT_SCRIPT);
    call_battleObject_resetSlotFieldsAndFlags_8134FE0(obj);
    obj->SpawnState = STATE_EXIT;
    return rows;
}

/* submenu_chatboxInputHandler(menu object) -> the same menu object */
u32 submenu_chatbox_input(SubMenu *obj) {
    handle_chatbox_input(obj, 0, 0);
    return (uintptr_t)obj;
}

/* Thin adapter. The callees may change r4 and r5, but the original keeps them,
 * so restore their entry values before returning. */
Next submenu_chatboxInputHandler(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    ChatboxCursorRows rows = handle_chatbox_input(G(SubMenu, R5), R9, R12);
    R4 = saved_r4;
    R5 = object;
    R9 = rows.lastVisibleRow;
    R12 = rows.wrapMode;
    RETURN_TO_CALLER();
}

/* ── chatbox_stepRunScript12IfFlag80Clear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_stepRunScript12IfFlag80Clear(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 reset_battle_object_slots(SubMenu *obj);
void run_eTextScript2028A20_script(u32 scriptIdx);

enum {
    CHATBOX_FLAG_SKIP_SLOT_RESET = 0x80, /* chatbox flag that makes this step do nothing */
    SPAWN_STATE_AFTER_SLOT_RESET = 0x0C,
    SLOT_RESET_TEXT_SCRIPT = 0x12 /* text script run after the slot reset */
};

/* Chat box step: if flag 0x80 is clear, reset the battle object's slot fields,
 * advance the spawn state and run the follow-up text script. If the flag is set,
 * do nothing. */
void step_run_script_12_if_flag_80_clear(SubMenu *submenu) {
    if (!call_chatbox_mask_eFlags2009F38_chatbox_stepRunScript12IfFlag80Clear(CHATBOX_FLAG_SKIP_SLOT_RESET)) {
        return;
    }

    reset_battle_object_slots(submenu);
    submenu->SpawnState = SPAWN_STATE_AFTER_SLOT_RESET;
    run_eTextScript2028A20_script(SLOT_RESET_TEXT_SCRIPT);
}

Next chatbox_stepRunScript12IfFlag80Clear(void) {
    u32 return_addr = LR;
    step_run_script_12_if_flag_80_clear(G(SubMenu, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── submenu_checkFlagAndAdvanceState_813375C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_submenu_checkFlagAndAdvanceState_813375C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

enum { CHATBOX_WAIT_FLAG = 0x80, SUBMENU_STATE_AFTER_CHATBOX = 4 };

/* Wait for the chatbox flag to clear, then advance using the saved choice. */
void checkFlagAndAdvanceState(SubMenu *submenu) {
    bool flag_clear = call_chatbox_mask_eFlags2009F38_submenu_checkFlagAndAdvanceState_813375C(CHATBOX_WAIT_FLAG);
    if (!flag_clear) {
        return;
    }

    submenu->JumpOffset02 = SUBMENU_STATE_AFTER_CHATBOX;
    submenu->JumpOffset03 = submenu->YesNoCursor;
}

/* r5 = submenu */
Next submenu_checkFlagAndAdvanceState_813375C(void) {
    checkFlagAndAdvanceState(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_showBeastSpTextUnlessDone_8133770 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 submenu_get_unk02(void);
void run_eTextScript2028A20_script(u32 scriptIdx);

enum {
    SUBMENU_JUMP_OFFSET_TEXT_DONE = 0x30, /* submenu selection for which the text is skipped */
    BEAST_SP_TEXT_SCRIPT = 0x1B           /* script index in the eTextScript2028A20 archive */
};

/* Show the beast SP intro text unless it has already been shown: run the script, then clear the
 * submenu's pending sub-state byte. */
void show_beast_sp_text_unless_done(void) {
    if (submenu_get_unk02() == SUBMENU_JUMP_OFFSET_TEXT_DONE) {
        return;
    }

    run_eTextScript2028A20_script(BEAST_SP_TEXT_SCRIPT);
    sSubmenu.JumpOffset03 = 0;
}

Next submenu_showBeastSpTextUnlessDone_8133770(void) {
    u32 return_addr = LR;
    show_beast_sp_text_unless_done();
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutMenuStateUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_isOpen_81355D8_battle_beastOutMenuStateUpdate(void) {
    u32 result = submenu_state_not_0x20();
    return result == 0;
}

void run_eTextScript2028A20_script(u32 scriptIdx);
void ensure_submenu_cleared(SubMenu *menu);
object_resolve_regs resolve_table_entry_by_index(SubMenu *object);
void apply_beast_status_effect(u8 *object);
void resolve_table_entry_fixed_args(SubMenu *submenu_addr);

/* battle_beastOutMenuStateUpdate: 08133788-081337C4 THUMB, bn6f asm36.s:7312.
 * Runs the beast-out menu: while the chatbox flag is clear, either shows the
 * prompt script (submenu open) or copies the yes/no choice (submenu closed),
 * then refreshes the submenu and applies the beast status effect. */

enum {
    BEAST_OUT_MENU_FLAG = 0x80,    /* chatbox mask bit that gates the menu */
    BEAST_OUT_SCRIPT_ID = 0x17,    /* text script shown when the menu is open */
    BEAST_OUT_PROMPT_STATE = 0x10, /* first jump offset while the menu is open */
    BEAST_OUT_DONE_STATE = 4       /* second jump offset once the menu is closed */
};

/* Returns the submenu handed back by the table lookup. */
SubMenu *beast_out_menu_update(SubMenu *submenu) {
    if (call_chatbox_mask_eFlags2009F38(BEAST_OUT_MENU_FLAG)) {
        if (call_submenu_isOpen_81355D8_battle_beastOutMenuStateUpdate()) {
            /* Menu closed: mark it done and copy the stored choice across. */
            submenu->JumpOffset02 = BEAST_OUT_DONE_STATE;
            submenu->JumpOffset03 = submenu->YesNoCursor;
        } else {
            /* Menu open: set the prompt state and run its script. */
            submenu->JumpOffset01 = BEAST_OUT_PROMPT_STATE;
            submenu->JumpOffset02 = 0;
            run_eTextScript2028A20_script(BEAST_OUT_SCRIPT_ID);
        }
    }

    /* Clear the background if needed, look up the table entry, apply the beast effect. */
    ensure_submenu_cleared(submenu);
    SubMenu *resolved = resolve_table_entry_by_index(submenu).value_b;
    apply_beast_status_effect((u8 *)resolved);
    resolve_table_entry_fixed_args(resolved);
    return resolved;
}

Next battle_beastOutMenuStateUpdate(void) {
    SubMenu *submenu = beast_out_menu_update(G(SubMenu, R5));
    R5 = (u32)(uintptr_t)submenu;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchSubmenuFolderEditState_81337C4 ── */
/* Folder-edit menu state dispatcher: runs the handler for the submenu's current state. */

submenu_tick_result submenu_tick(u32 r2, u32 r4, SubMenu *r5, u32 r8, u32 r9, u32 r12);
FolderEditStepResult folder_edit_step(SubMenu *folder_obj, u32 list_last_row, u32 list_wrap);
u32 submenuFolderEditTick(SubMenu *obj, u32 caller_value_a, u32 caller_value_b);
void battleObject_submenuLoopStep(u32 ctxA, SubMenu *obj);

/* Byte offsets into the state handler table, as held in the submenu's state byte. */
enum {
    STATE_INPUT = 0x0,
    STATE_FOLDER_EDIT = 0x4,
    STATE_PANEL_TICK = 0x8,
    STATE_LOOP = 0xC,
};

/* Run one frame of the current folder-edit state and return the submenu object's address.
 * The AI argument and the list cursor values are updated only by the states that produce them. */
u32 folder_edit_dispatch(SubMenu *menu, u32 sound_param, u32 b_press_arg, u32 panel_arg, u32 *ai_arg,
                         u32 *list_last_row, u32 *list_wrap) {
    switch (menu->JumpOffset03) {
    case STATE_INPUT: {
        submenu_tick_result tick = submenu_tick(sound_param, b_press_arg, menu, *ai_arg, *list_last_row, *list_wrap);
        *ai_arg = tick.ai_arg;
        *list_last_row = tick.list_last_row;
        *list_wrap = tick.list_wrap;
        return tick.menu;
    }
    case STATE_FOLDER_EDIT: {
        FolderEditStepResult step = folder_edit_step(menu, *list_last_row, *list_wrap);
        *list_last_row = step.list_last_row;
        *list_wrap = step.list_wrap;
        return (uintptr_t)step.menu;
    }
    case STATE_PANEL_TICK:
        return submenuFolderEditTick(menu, b_press_arg, panel_arg);
    case STATE_LOOP:
        battleObject_submenuLoopStep(sound_param, menu);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
    return (uintptr_t)menu;
}

/* battleObject_dispatchSubmenuFolderEditState_81337C4(r2 r4 r5 r6 r7 r8 r10 lr) -> r5 r8 r9 r10 r11 r12 (flags clobbered) */
Next battleObject_dispatchSubmenuFolderEditState_81337C4(void) {
    R5 = folder_edit_dispatch(G(SubMenu, R5), R2, R4, R6, &R8, &R9, &R12);
    RETURN_TO_CALLER();
}

/* ── battleObject_runSubmenuInputHandler_81337E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_isOpen_81355D8(void) {
    u32 result = submenu_state_not_0x20();
    return result == 0;
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_81337E8(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

u32 navi_submenu_handle_b(SubMenu *menu);
typedef struct {
    u32 value;
    SubMenu *value2;
    bool z;
} call_sub_8133BB4_result;
/* generated wrapper: battleObject_submenuHandleBPress_8133BB4 calls its typed function navi_submenu_handle_b directly (C values, no guest registers) */
static inline call_sub_8133BB4_result call_sub_8133BB4(u32 r2, u32 r4, SubMenu *r5) {
    u32 handled = navi_submenu_handle_b(r5);
    return (call_sub_8133BB4_result){r2, r5, handled == 0};
}

s32 check_folder_edit(u32 mode_offset, u8 *mode_base);
typedef struct {
    u32 mode_base;
    bool z;
} call_checkLeftRightInputForFolderEdit_8133E3C_result;
/* generated wrapper: checkLeftRightInputForFolderEdit_8133E3C calls its typed function check_folder_edit directly (C values, no guest registers) */
static inline call_checkLeftRightInputForFolderEdit_8133E3C_result call_checkLeftRightInputForFolderEdit_8133E3C(
    u32 mode_offset, u8 *mode_base) {
    u32 result = check_folder_edit(mode_offset, mode_base);
    return (call_checkLeftRightInputForFolderEdit_8133E3C_result){(u32)(uintptr_t)mode_base, result == 0};
}

void save_state_and_set_state8(SubMenu *obj);
/* generated wrapper: object_saveStateAndSetState8_8133E7C calls its typed function save_state_and_set_state8 directly (C values, no guest registers) */
static inline void call_object_saveStateAndSetState8_8133E7C(SubMenu *obj) {
    save_state_and_set_state8(obj);
}

object_resolve_regs resolve_table_entry_by_index(SubMenu *object);
/* generated wrapper: object_resolveTableEntryByIndex_8134538 calls its typed function resolve_table_entry_by_index directly (C values, no guest registers) */
static inline u32 call_sub_8134538(SubMenu *object) {
    return (u32)(uintptr_t)resolve_table_entry_by_index(object).value_b;
}

void run_eTextScript2028A20_script(u32 scriptIdx);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
s32 handle_submenu_toggle(SubMenu *menu, u32 sound_extra);
u32 folder_AConfirmPress(SubMenu *menu, u32 *scratch_out);
u32 chatbox_select_press(u32 sfx_arg, SubMenu *box);
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);
void set_lookup_entry_state(u32 flag, u32 key);
void render_folder_and_chips(SubMenu *submenu);
void ensure_submenu_cleared(SubMenu *menu);
align_row_offset_result battleObject_alignRowOffsetCheckSN3(u32 preserved_value, SubMenu *check_context_in);
u32 battle_ai_run_turn(u32 panel_context, u32 sub_mode, SubMenu *turn_arg);

/* Per-frame input handling of the custom-screen submenu object. */

enum {
    STEP_IGNORES_BUTTONS = 0x24,     /* submenu step in which Start/A/B are not refused */
    MENU_FLAG_IGNORE_BUTTONS = 0x40, /* menu flag with the same effect */
    SUBMENU_STATE_REFUSAL = 0x10,    /* state entered to show the refusal message */
    REFUSAL_TEXT_SCRIPT = 0x17,
    LIST_VISIBLE_ROWS = 7,
    FOLDER_MODE_OFFSET = 3, /* offset of the folder/pack mode byte in the submenu */
    LOOKUP_STATE_ON = 1,
    FOLDER_EXIT_ENTRY_KEY = 3,
    TURN_ACTION_FIRST_battleObject_runSubmenuInputHandler_81337E8 = 5,
    TURN_ACTION_SECOND_battleObject_runSubmenuInputHandler_81337E8 = 6
};

/* Common tail: redraw folder and chips, clear the background if closed, align the
 * rows and run the two turn-handler steps. */
static void submenu_refresh_tail(SubMenu *menu, u32 context_value) {
    render_folder_and_chips(menu);
    ensure_submenu_cleared(menu);
    call_sub_8134538(menu);
    battleObject_alignRowOffsetCheckSN3(context_value, menu);
    battle_ai_run_turn(TURN_ACTION_FIRST_battleObject_runSubmenuInputHandler_81337E8, 0, menu);
    battle_ai_run_turn(TURN_ACTION_SECOND_battleObject_runSubmenuInputHandler_81337E8, 1, menu);
}

/* Select press, then list cursor movement, then left/right to leave folder edit. */
static submenu_tick_result submenu_select_flow(u32 sound_param, u32 context_value, SubMenu *menu, u32 cursor_context,
                                               u32 last_row, u32 wrap_mode) {
    if (chatbox_select_press(sound_param, menu) == 0) {
        u32 keys = eToolkit.JoypadPtr->LowSensitivityHeld;
        MenuCursorResult cursor = adjust_menu_cursor(keys, LIST_VISIBLE_ROWS, 0, 0, (u8 *)menu);
        last_row = cursor.lastRow;
        wrap_mode = cursor.wrap;

        /* The cursor stayed put and no submenu is open: watch left/right. */
        if (cursor.moved == 0 && call_submenu_isOpen_81355D8()) {
            if (call_checkLeftRightInputForFolderEdit_8133E3C(FOLDER_MODE_OFFSET, (u8 *)menu).z) {
                call_object_saveStateAndSetState8_8133E7C(menu);
                set_lookup_entry_state(LOOKUP_STATE_ON, FOLDER_EXIT_ENTRY_KEY);
            }
        }
    }

    submenu_refresh_tail(menu, context_value);
    return (submenu_tick_result){(uintptr_t)menu, cursor_context, last_row, wrap_mode};
}

submenu_tick_result submenu_tick(u32 sound_param, u32 context_value, SubMenu *menu, u32 cursor_context, u32 last_row,
                                 u32 wrap_mode) {
    if (call_submenu_isOpen_81355D8()) {
        /* No submenu open: offer the input to each handler until one takes it. */
        call_sub_8133BB4_result b_press = call_sub_8133BB4(sound_param, context_value, menu);
        sound_param = b_press.value;
        menu = b_press.value2;
        if (b_press.z && handle_submenu_toggle(menu, sound_param) == 0 &&
            folder_AConfirmPress(menu, &sound_param) == 0) {
            return submenu_select_flow(sound_param, context_value, menu, cursor_context, last_row, wrap_mode);
        }
    } else if (sSubmenu.JumpOffset02 != STEP_IGNORES_BUTTONS && (sSubmenu.MenuFlags & MENU_FLAG_IGNORE_BUTTONS) == 0) {
        /* A submenu is open: pressing Start, B or A shows the refusal message. */
        sound_param = MENU_FLAG_IGNORE_BUTTONS;
        if (call_IsButtonPressed_sub_81337E8(JOYPAD_START | JOYPAD_B | JOYPAD_A)) {
            return submenu_select_flow(sound_param, context_value, menu, cursor_context, last_row, wrap_mode);
        }
        menu->JumpOffset01 = SUBMENU_STATE_REFUSAL;
        menu->JumpOffset02 = 0;
        run_eTextScript2028A20_script(REFUSAL_TEXT_SCRIPT);
        play_sound_effect(SOUND_UNSELECT_7B, sound_param);
    }

    submenu_refresh_tail(menu, context_value);
    return (submenu_tick_result){(uintptr_t)menu, cursor_context, last_row, wrap_mode};
}

/* battleObject_runSubmenuInputHandler_81337E8(r2 r4 r5 r10) -> r5, r8, r9, r12 */
Next battleObject_runSubmenuInputHandler_81337E8(void) {
    u32 saved_r7 = R7;
    submenu_tick_result r = submenu_tick(R2, R4, G(SubMenu, R5), R8, R9, R12);
    R5 = r.menu;
    R7 = saved_r7;
    R8 = r.ai_arg;
    R9 = r.list_last_row;
    R12 = r.list_wrap;
    RETURN_TO_CALLER();
}

/* ── folderEdit_step_813388C ── */
u32 navi_submenu_handle_b(SubMenu *menu);
s32 handle_submenu_toggle(SubMenu *menu, u32 sound_param);
u32 folder_AConfirmPress(SubMenu *menu, u32 *scratch_out);
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);
s32 check_folder_edit(u32 mode_offset, u8 *mode_base);
void save_state_and_set_state8(SubMenu *obj);
void draw_folder_edit_screen(SubMenu *object);
void apply_beast_status_effect(u8 *object);
void resolve_table_entry_fixed_args(SubMenu *submenu_addr);

enum {
    CHIP_LIST_VISIBLE_ROWS = 7, /* rows shown by the scrolling chip list */
    CHIP_LIST_CURSOR_MODE = 0,
    CHIP_LIST_MENU_OFFSET = 0xA, /* where the chip list's cursor data sits in the submenu */
    FOLDER_VIEW_MODE_OFFSET = 3  /* submenu byte used by the left/right view switch */
};

/* One frame of the folder-edit object step.
 *
 * The B press, START/B exit prompt and A press handlers must all return 0 for
 * the rest of the input handling to run. When the object's halfword at +0x28
 * is set, the low-sensitivity held buttons first scroll the chip list; if the
 * list moved, nothing else happens. Otherwise left/right may switch views, and
 * if it does not, the state is saved and state 8 is entered. The drawing and
 * effect helpers run on every path. */
FolderEditStepResult folder_edit_step(SubMenu *folder_obj, u32 list_last_row, u32 list_wrap) {
    SubMenu *menu = folder_obj;
    u32 prompt_sound_param = 0;

    if (navi_submenu_handle_b(menu) == 0 && handle_submenu_toggle(menu, prompt_sound_param) == 0 &&
        folder_AConfirmPress(menu, &prompt_sound_param) == 0) {
        bool list_moved = false;

        if (menu->PieceXOrCount) {
            MenuCursorResult cursor = adjust_menu_cursor(eToolkit.JoypadPtr->LowSensitivityHeld, CHIP_LIST_VISIBLE_ROWS,
                                                         CHIP_LIST_CURSOR_MODE, CHIP_LIST_MENU_OFFSET, (u8 *)menu);
            list_last_row = cursor.lastRow;
            list_wrap = cursor.wrap;
            list_moved = cursor.moved != 0;
        }

        if (!list_moved && check_folder_edit(FOLDER_VIEW_MODE_OFFSET, (u8 *)menu) == 0) {
            save_state_and_set_state8(menu);
        }
    }

    draw_folder_edit_screen(menu);
    apply_beast_status_effect((u8 *)menu);
    resolve_table_entry_fixed_args(menu);

    return (FolderEditStepResult){menu, list_last_row, list_wrap};
}

/* folderEdit_step_813388C(r2 r4 r5 r10 lr) -> r5, r9, r12 */
Next folderEdit_step_813388C(void) {
    u32 saved_r7 = R7;
    FolderEditStepResult result = folder_edit_step(G(SubMenu, R5), R9, R12);
    R5 = (u32)(uintptr_t)result.menu;
    R7 = saved_r7;
    R9 = result.list_last_row;
    R12 = result.list_wrap;
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuFolderEditTick_81338D4 ── */
/* callees, called directly through their typed functions */
void set_lookup_entry_state(u32 flag, u32 key);
RestoredRegs_bg_redrawScrollingLayers_8133E88 reload_background_tiles(SubMenu *layout, u32 caller_value_a,
                                                                      u32 caller_value_b, u32 caller_value_c);
void ensure_submenu_cleared(SubMenu *menu);
void apply_beast_status_effect(u8 *object);
object_resolve_regs resolve_table_entry_by_index(SubMenu *object);
void resolve_table_entry_fixed_args(SubMenu *submenu_addr);
void render_folder_and_chips(SubMenu *submenu);
void draw_folder_edit_screen(SubMenu *object);
align_row_offset_result battleObject_alignRowOffsetCheckSN3(u32 preserved_value, SubMenu *check_context_in);
u32 battle_ai_run_turn(u32 panel_context, u32 sub_mode, SubMenu *turn_arg);

enum {
    CURSOR_STATE_CLOSING = 4,     /* YesNoCursor value while the panel slides out */
    PANEL_STATE_OPEN = 4,         /* state stored once the panel is fully in */
    PANEL_SLIDE_STEP = 2,         /* slide change per frame */
    PANEL_SLIDE_OPEN = 0x1E,      /* slide value of the fully open panel */
    FOLDER_EDIT_LOOKUP_KEY = 3,   /* lookup-table key notified when the panel has closed */
    FOLDER_TURN_FIRST_ACTION = 5, /* first turn-handler action id */
    FOLDER_TURN_SECOND_ACTION = 6 /* second turn-handler action id */
};

/* Per-frame tick of the folder-edit submenu object.
 *
 * The slide value is remembered, then moved one step: the panel slides in up to
 * PANEL_SLIDE_OPEN (clamped there and marked open), or, while closing, slides out
 * toward 0. Sliding past 0 notifies the lookup table and resets the slide value
 * and the panel state. Then the submenu update/render pipeline runs and the turn
 * handler is run twice.
 *
 * Returns the object's address. */
u32 submenuFolderEditTick(SubMenu *obj, u32 caller_value_a, u32 caller_value_b) {
    SubMenu *address = obj;

    /* remember this frame's slide value */
    obj->ScrollXPrev = obj->ScrollX;

    if (obj->YesNoCursor == CURSOR_STATE_CLOSING) {
        /* closing: slide out */
        s32 slide = obj->ScrollX - PANEL_SLIDE_STEP;
        obj->ScrollX = slide;
        if (slide < 0) {
            /* slid past the bottom: tell the lookup table, then reset */
            set_lookup_entry_state(0, FOLDER_EDIT_LOOKUP_KEY);
            obj->ScrollX = 0;
            obj->JumpOffset03 = 0;
        }
    } else {
        /* opening: slide in, clamped at the open position */
        s32 slide = obj->ScrollX + PANEL_SLIDE_STEP;
        obj->ScrollX = slide;
        if (slide > PANEL_SLIDE_OPEN) {
            obj->ScrollX = PANEL_SLIDE_OPEN;
            obj->JumpOffset03 = PANEL_STATE_OPEN;
        }
    }

    /* submenu update pipeline */
    reload_background_tiles(obj, caller_value_a, caller_value_b, (uintptr_t)address);
    ensure_submenu_cleared(address);
    apply_beast_status_effect((u8 *)address);
    resolve_table_entry_by_index(obj);
    resolve_table_entry_fixed_args(address);
    render_folder_and_chips(obj);
    draw_folder_edit_screen(obj);
    battleObject_alignRowOffsetCheckSN3(caller_value_a, obj);
    battle_ai_run_turn(FOLDER_TURN_FIRST_ACTION, 0, obj);
    battle_ai_run_turn(FOLDER_TURN_SECOND_ACTION, 1, obj);

    return (uintptr_t)address;
}

Next battleObject_submenuFolderEditTick_81338D4(void) {
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    u32 entry_r7 = R7;
    R5 = submenuFolderEditTick(G(SubMenu, R5), entry_r4, entry_r6);
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuLoopStep_8133944 ── */
s32 handle_submenu_toggle(SubMenu *menu, u32 sound_extra);
bool confirm_ai_selection(u32 sound_param, SubMenu *menu);
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
void copy_background_tiles_813471C(BattleObject *object);
void process_object_tiles(SubMenu *obj);
void ensure_submenu_cleared(SubMenu *menu);
void apply_beast_status_effect(u8 *object);
object_resolve_regs resolve_table_entry_by_index(SubMenu *object);
void resolve_table_entry_fixed_args(SubMenu *submenu_addr);
void render_folder_and_chips(SubMenu *submenu);
void draw_folder_edit_screen(SubMenu *object);
align_row_offset_result battleObject_alignRowOffsetCheckSN3(u32 preserved_value, SubMenu *check_context_in);
u32 battle_ai_run_turn(u32 panel_context, u32 sub_mode, SubMenu *turn_arg);

enum {
    CURSOR_LAST_ROW = 7, /* the menu has rows 0 to this one */
    CURSOR_MOVE_OPTIONS = 1,
    FIRST_TURN_ACTION = 5,
    SECOND_TURN_ACTION = 6,
};

/* Moves the submenu cursor from the held direction keys. */
static void submenu_stepCursorFromJoypad(SubMenu *obj) {
    u32 heldKeys = eToolkit.JoypadPtr->LowSensitivityHeld;
    u32 cursorRow = obj->CursorRow;

    obj->CursorRow = move_cursor_up_down(heldKeys, CURSOR_LAST_ROW, CURSOR_MOVE_OPTIONS, cursorRow).index;
}

/* Per-frame update for the battle submenu. Unless the Start/B handling takes over, the A-button
 * handler runs and the cursor may move; the rendering and battle-turn steps run either way. */
void battleObject_submenuLoopStep(u32 sound_param, SubMenu *obj) {
    if (handle_submenu_toggle(obj, sound_param) == 0) {
        /* A was not pressed: the d-pad moves the cursor */
        if (!confirm_ai_selection(sound_param, obj)) {
            submenu_stepCursorFromJoypad(obj);
        }

        copy_background_tiles_813471C((BattleObject *)obj);
        process_object_tiles(obj);
    }

    ensure_submenu_cleared(obj);
    apply_beast_status_effect((u8 *)obj);
    resolve_table_entry_by_index(obj);
    resolve_table_entry_fixed_args(obj);
    render_folder_and_chips(obj);
    draw_folder_edit_screen(obj);
    battleObject_alignRowOffsetCheckSN3(0, obj);
    battle_ai_run_turn(FIRST_TURN_ACTION, 0, obj);
    battle_ai_run_turn(SECOND_TURN_ACTION, 1, obj);
}

/* battleObject_submenuLoopStep_8133944(r2 = ctx, r5 = object, r8 = AI argument) */
Next battleObject_submenuLoopStep_8133944(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battleObject_submenuLoopStep(R2, G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_813399C ── */
/* the handlers of off_81339B4 (typed functions, called directly) */
void refresh_pet_navi_stats(SubMenu *state);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_submenu_box(Rec_draw_submenu_box_battle_object *submenu);
/* generated wrapper: menu_drawSubmenuBox_8134490 calls its typed function draw_submenu_box directly (C values, no guest registers) */
static inline void call_menu_drawSubmenuBox_8134490_sub_813399C(u32 submenu) {
    draw_submenu_box(G(Rec_draw_submenu_box_battle_object, submenu));
}

/* Selectors of off_81339B4 (a byte offset; the ROM words, in order: 0x081339bd, 0x081339bd). */
enum {
    RUN_PET_NAVI_PER_FRAME_UPDATE_81339BC = 0,
    RUN_PET_NAVI_PER_FRAME_UPDATE_81339BC_AT_4 = 4,
};

/* Runs the per-state handler for the object in r5, then draws the submenu box
 * for that object. The state index is the byte at object + 2. */
void run_state_handler_and_draw_box(SubMenu *object) {
    u32 state = object->JumpOffset02;
    u32 object_after_handler;
    switch (state) {
    case RUN_PET_NAVI_PER_FRAME_UPDATE_81339BC:
    case RUN_PET_NAVI_PER_FRAME_UPDATE_81339BC_AT_4:
        refresh_pet_navi_stats(object);
        object_after_handler = (uintptr_t)object;
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf000b500) */
        object_after_handler = (uintptr_t)object;
        break;
    }
    call_menu_drawSubmenuBox_8134490_sub_813399C(object_after_handler);
}

/* sub_813399C: 0813399C-081339BC THUMB, bn6f asm36.s:7586
 * inputs: r5 r10 lr; outputs: nz c v r0 r1 r2 r3 r8 r9 r10 r11 r12 lr
 * The wrapper call leaves r0-r3 and the flags as the callee set them. */
Next sub_813399C(void) {
    run_state_handler_and_draw_box(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── petNavi_perFrameUpdate_81339BC ── */
/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();
}

/* register form: calls battle_setFieldsFromObj_81340FC outside this file, which has no typed C interface yet */
static void sub_81340FC_call(void) {
    GUEST_CALL(battle_setFieldsFromObj_81340FC);
}

/* register form: calls entity_runAllUpdateHandlers_80465BC outside this file, which has no typed C interface yet */
static void entity_runAllUpdateHandlers_80465BC_call(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
}

/* register form: calls battle_updateEStructSprites_80465F8 outside this file, which has no typed C interface yet */
static void sub_80465F8_call(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
}

/* register form: calls battle_resetEStructRecords_8046664 outside this file, which has no typed C interface yet */
static void sub_8046664_call(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
}

/* register form: calls zeroFill_e2002230 outside this file, which has no typed C interface yet */
static void zeroFill_e2002230_call(void) {
    GUEST_CALL(zeroFill_e2002230);
}

/* register form: calls timer_setNoTimeout_8137700 outside this file, which has no typed C interface yet */
static void timer_setNoTimeout_8137700_call(void) {
    GUEST_CALL(timer_setNoTimeout_8137700);
}

/* register form: calls chip_giveRewardEntryList_81206C4 outside this file, which has no typed C interface yet */
static void sub_81206C4_call(u32 addr) {
    R0 = addr;
    GUEST_CALL(chip_giveRewardEntryList_81206C4);
}

/* register form: calls pack_reAddChipsFromFolders outside this file, which has no typed C interface yet */
static void sub_8120740_call(u32 value) {
    R0 = value;
    GUEST_CALL(pack_reAddChipsFromFolders);
}

/* register form: calls pack_installChipFolderFromChipList outside this file, which has no typed C interface yet */
static void sub_81206F8_call(u32 addr, u32 value) {
    R0 = addr;
    R1 = value;
    GUEST_CALL(pack_installChipFolderFromChipList);
}

/* register form: calls SetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static void SetCurPETNaviStatsByte_call(u32 a1, u32 a2, u32 a3) {
    R0 = a1;
    R1 = a2;
    R2 = a3;
    GUEST_CALL(SetCurPETNaviStatsByte);
}

/* register form: calls submenu_clearBgIfClosed_8134594 outside this file, which has no typed C interface yet */
static void sub_8134594_call(void) {
    GUEST_CALL(submenu_clearBgIfClosed_8134594);
}

/* register form: calls object_resolveTableEntryByIndex_8134538 outside this file, which has no typed C interface yet */
static void sub_8134538_call(void) {
    GUEST_CALL(object_resolveTableEntryByIndex_8134538);
}

/* register form: calls battleObject_runBeastStatusEffect_81345B0 outside this file, which has no typed C interface yet */
static void sub_81345B0_call(void) {
    GUEST_CALL(battleObject_runBeastStatusEffect_81345B0);
}

/* register form: calls object_resolveTableEntryWrapper_8134548 outside this file, which has no typed C interface yet */
static void sub_8134548_call(void) {
    GUEST_CALL(object_resolveTableEntryWrapper_8134548);
}

/* Per-frame PET/Navi update: drive the update pipeline, and while a screen fade
 * is active, refresh the current PET/Navi stats from `state` and reset its
 * small header fields. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void refresh_pet_navi_stats_inner(SubMenu *state) {
    sub_81340FC_call();
    entity_runAllUpdateHandlers_80465BC_call();
    sub_80465F8_call();

    if (!screen_fade_active()) {
        /* Stable screen: just run the trailing update pipeline. */
        sub_8134594_call();
        sub_8134538_call();
        sub_81345B0_call();
        sub_8134548_call();
        return;
    }

    /* Screen is fading: clear scratch buffers, disable timeouts, then sync
     * the current PET/Navi's stats from `state` before resetting its header. */
    sub_8046664_call();
    zeroFill_e2002230_call();
    timer_setNoTimeout_8137700_call();

    sub_81206C4_call(A_unk_202A3E0);
    sub_8120740_call(state->SubStateOffset);
    sub_81206F8_call(A_word_202A020, state->SubStateOffset);

    if (state->JumpOffset02 == 0) {
        u32 navi_idx = state->SubStateOffset;

        /* Sync the half-word at state+0x1C into stats byte 0x2E+navi. */
        SetCurPETNaviStatsByte_call(state->PetSlot, navi_idx + 0x2E, state->SavedIndex);

        /* Copy the two words at state+0x5C..0x60 into stats bytes
         * 0x56..0x57 (one stats byte per word, indexed by navi). */
        u32 off = 0x5C;
        u32 stats_byte = 0x56;
        while (off <= 0x60) {
            SetCurPETNaviStatsByte_call(state->PetSlot, ((u32)state->SubStateOffset << 1) + stats_byte,
                                        LD32((u32)(uintptr_t)state + off));
            stats_byte += 1;
            off += 4;
        }
    }

    /* Reset the small header fields of the state struct. */
    state->idx_00 = 0;
    state->JumpOffset01 = 0xC;
    state->JumpOffset02 = 0;

    sub_8134594_call();
    sub_8134538_call();
    sub_81345B0_call();
    sub_8134548_call();
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void refresh_pet_navi_stats(SubMenu *state) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)state;
    refresh_pet_navi_stats_inner(state);
    R5 = kept_r5;
}

Next petNavi_perFrameUpdate_81339BC(void) {
    refresh_pet_navi_stats(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchStateDraw ── */
/* submenu_dispatchStateDraw: 08133A44-08133A68 THUMB, bn6f asm36.s:7840 */

void draw_submenu_box(Rec_draw_submenu_box_battle_object *battle_object);
void tick_beast_sp_text_sequence(SubMenu *obj, u32 scratch4);
void tick_beast_sp_text_state(u32 scriptContext, u8 *submenu);
void run_battle_object_frame(SubMenu *battle_object, u32 script_context);

/* Byte offsets into the draw-state handler table. */
enum { DRAW_STATE_TEXT_SEQUENCE = 0, DRAW_STATE_TEXT_TICK = 4, DRAW_STATE_RUN_SCRIPT = 8 };

/* Runs the handler for the submenu's current draw state, then draws the submenu box.
 * The extra arguments are only handed on to the handlers. */
void dispatch_state_draw(SubMenu *submenu, u32 script_context) {
    switch (submenu->JumpOffset02) {
    case DRAW_STATE_TEXT_SEQUENCE:
        tick_beast_sp_text_sequence(submenu, script_context);
        break;
    case DRAW_STATE_TEXT_TICK:
        tick_beast_sp_text_state(script_context, (u8 *)submenu);
        break;
    case DRAW_STATE_RUN_SCRIPT:
        run_battle_object_frame(submenu, script_context);
        break;
    default:
        break; /* past the handler table: does not occur */
    }
    draw_submenu_box((Rec_draw_submenu_box_battle_object *)submenu);
}

/* submenu_dispatchStateDraw(r5 = submenu) */
Next submenu_dispatchStateDraw(void) {
    dispatch_state_draw(G(SubMenu, R5), R4);
    RETURN_TO_CALLER();
}

/* ── submenu_tickBeastSpTextSequence_8133A68 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 submenu_get_unk02(void);
/* generated wrapper: submenu_getUnk02 calls its typed function submenu_get_unk02 directly (C values, no guest registers) */
static inline u32 call_submenu_getUnk02_submenu_tickBeastSpTextSequence_8133A68(void) {
    return submenu_get_unk02();
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_submenu_tickBeastSpTextSequence_8133A68(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_submenu_tickBeastSpTextSequence_8133A68(void) {
    return chatbox_get_state();
}

void submenu_set_state_to_8(void);
/* generated wrapper: submenu_setStateTo8 calls its typed function submenu_set_state_to_8 directly (C values, no guest registers) */
static inline void call_submenu_setStateTo8(void) {
    submenu_set_state_to_8();
}

void submenu_store_unk26(u16 value);
/* generated wrapper: submenu_setUnk26 calls its typed function submenu_store_unk26 directly (C values, no guest registers) */
static inline void call_submenu_setUnk26(u32 value) {
    submenu_store_unk26((u16)value);
}

/* 0x20-byte record read by the row packer; layout as that routine uses it. */
typedef struct {
    u8 pad_00[0x1C];
    u32 unk_1C;
} PackedRowRecord;

void run_eTextScript2028A20_script(u32 scriptIdx);
void pack_row_entries(PackedRowRecord *rows, u16 *out);
void apply_stat_mods_to_cur_navi(void);
BattleFieldsResult setBattleFieldsFromObject(SubMenu *obj);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void run_shield_or_status_effect_action(u8 *object);
spawn_fixed_arg_result battle_spawnFixedArgEffect_wrapper(u32 kept_a, u8 *effect_context, u32 kept_c);
void ensure_submenu_cleared(SubMenu *menu);
object_resolve_regs resolve_table_entry_by_index(SubMenu *object);
void apply_beast_status_effect(u8 *object);
void resolve_table_entry_fixed_args(SubMenu *submenu_addr);

/* Beast SP text sequence tick (bn6f 08133A68).
 * The submenu object holds the sequence state: text mode, step, flag and the step saved while suspended. */
#define BEAST_SP_MODE_TEXT         0x04
#define BEAST_SP_STEP_SUSPENDED    0x08
#define BEAST_SP_STEP_SHOW_TEXT    0x04
#define BEAST_SP_STEP_SHOW_CONFIRM 0x0C

#define BEAST_SP_MENU_READY     0x30
#define BEAST_SP_FLAG_A         0x120
#define BEAST_SP_FLAG_B         0x100
#define BEAST_SP_SCRIPT_INTRO   0x0B
#define BEAST_SP_SCRIPT_CONFIRM 0x1B
#define BEAST_SP_SCRIPT_APPLY   0x18

#define BEAST_SP_CHAT_STATE_CONFIRM    2
#define BEAST_SP_SUBMENU_STATE_APPLIED 4

/* kept_value is only carried into the stat modifier routine. */
static void run_beast_sp_text_sequence(SubMenu *obj, u32 script_context, u32 kept_value) {
    if (call_submenu_getUnk02_submenu_tickBeastSpTextSequence_8133A68() == BEAST_SP_MENU_READY) {
        /* Menu closed: park the sequence and remember the step to resume at. */
        obj->YesNoCursor = obj->JumpOffset02;
        obj->JumpOffset02 = BEAST_SP_STEP_SUSPENDED;
    } else if (!call_chatbox_mask_eFlags2009F38_submenu_tickBeastSpTextSequence_8133A68(BEAST_SP_FLAG_A)) {
        if (call_chatbox_mask_eFlags2009F38_submenu_tickBeastSpTextSequence_8133A68(BEAST_SP_FLAG_B)) {
            /* Flag B clear: follow the chatbox state. */
            u32 chat_state = call_chatbox_GetState_8045F4C_submenu_tickBeastSpTextSequence_8133A68();
            if (chat_state == 0) {
                /* Apply the stat modifiers, then show the result text. */
                pack_row_entries((PackedRowRecord *)word_202A020, unk_2039AA0);
                apply_stat_mods_to_cur_navi();
                run_eTextScript2028A20_script(BEAST_SP_SCRIPT_APPLY);
                call_submenu_setUnk26(BEAST_SP_SUBMENU_STATE_APPLIED);
                obj->JumpOffset02 = BEAST_SP_STEP_SHOW_TEXT;
            } else if (chat_state == BEAST_SP_CHAT_STATE_CONFIRM) {
                /* Confirmation dialog. */
                run_eTextScript2028A20_script(BEAST_SP_SCRIPT_CONFIRM);
                obj->JumpOffset01 = BEAST_SP_MODE_TEXT;
                obj->JumpOffset02 = BEAST_SP_STEP_SHOW_CONFIRM;
                obj->JumpOffset03 = 0;
            } else {
                call_submenu_setStateTo8();
            }
        } else {
            /* Intro text, then move to the text step. */
            run_eTextScript2028A20_script(BEAST_SP_SCRIPT_INTRO);
            obj->JumpOffset01 = BEAST_SP_MODE_TEXT;
            obj->JumpOffset02 = BEAST_SP_STEP_SHOW_TEXT;
            obj->JumpOffset03 = 0;
        }
    }

    /* Common tail: run every per-frame object update. */
    setBattleFieldsFromObject(obj);
    run_all_update_handlers();
    update_estruct_sprites();
    run_shield_or_status_effect_action((u8 *)obj);
    battle_spawnFixedArgEffect_wrapper(script_context, (u8 *)obj, 0);
    ensure_submenu_cleared(obj);
    obj = resolve_table_entry_by_index(obj).value_b;
    apply_beast_status_effect((u8 *)obj);
    resolve_table_entry_fixed_args(obj);
}

/* Entry for the submenu dispatcher, which has no kept value to hand to the stat modifier routine. */
void tick_beast_sp_text_sequence(SubMenu *obj, u32 scratch4) {
    run_beast_sp_text_sequence(obj, scratch4, 0);
}

/* submenu_tickBeastSpTextSequence_8133A68 (r5 = object, r4/r7/r8/r9/r11/r12 passed to callees) */
Next submenu_tickBeastSpTextSequence_8133A68(void) {
    u32 object = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12, return_addr = LR;
    run_beast_sp_text_sequence(G(SubMenu, R5), R4, R7);
    R5 = object, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12, LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── submenu_beastSpTextStateTick_8133B18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 submenu_get_unk02(void);
/* generated wrapper: submenu_getUnk02 calls its typed function submenu_get_unk02 directly (C values, no guest registers) */
static inline u32 call_submenu_getUnk02_submenu_beastSpTextStateTick_8133B18(void) {
    return submenu_get_unk02();
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_beastSpTextStateTick_8133B18(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

void submenu_store_unk26(u16 value);
/* generated wrapper: submenu_setUnk26 calls its typed function submenu_store_unk26 directly (C values, no guest registers) */
static inline void call_submenu_setUnk26_submenu_beastSpTextStateTick_8133B18(u32 value) {
    submenu_store_unk26((u16)value);
}

void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_entity_runAllUpdateHandlers_80465BC_submenu_beastSpTextStateTick_8133B18(void) {
    run_all_update_handlers();
}

void run_eTextScript2028A20_script(u32 scriptIdx);
BattleFieldsResult setBattleFieldsFromObject(SubMenu *obj);
EStructLastValues update_estruct_sprites(void);
void run_shield_or_status_effect_action(u8 *object);
spawn_fixed_arg_result battle_spawnFixedArgEffect_wrapper(u32 kept_a, u8 *effect_context, u32 kept_c);
void ensure_submenu_cleared(SubMenu *menu);
object_resolve_regs resolve_table_entry_by_index(SubMenu *object);
void apply_beast_status_effect(u8 *object);
void resolve_table_entry_fixed_args(SubMenu *submenu_addr);

enum {
    STEP_SAVE_AND_SWITCH = 0x30, /* step on which the current step is saved and replaced */
    STEP_AFTER_SAVE = 8,
    CANCEL_TEXT_SCRIPT = 0xB, /* script run when B cancels the text */
    CANCEL_STATE = 4,
    CANCEL_STEP = 4
};

/* Per-frame tick of the beast-SP text state: handle the step change or a B cancel,
 * then keep the battle scene behind the text updating.
 * submenu is the address of the submenu state, sSubmenu. */
void tick_beast_sp_text_state(u32 scriptContext, u8 *submenu) {
    SubMenu *menu = &sSubmenu;

    if (call_submenu_getUnk02_submenu_beastSpTextStateTick_8133B18() == STEP_SAVE_AND_SWITCH) {
        /* Save the current step before switching to the next one. */
        menu->YesNoCursor = menu->JumpOffset02;
        menu->JumpOffset02 = STEP_AFTER_SAVE;
    } else if (!call_IsButtonPressed_submenu_beastSpTextStateTick_8133B18(JOYPAD_B)) {
        /* B pressed: run the cancel script and reset the submenu state. */
        run_eTextScript2028A20_script(CANCEL_TEXT_SCRIPT);
        menu->JumpOffset01 = CANCEL_STATE;
        menu->JumpOffset02 = CANCEL_STEP;
        menu->JumpOffset03 = 0;
        call_submenu_setUnk26_submenu_beastSpTextStateTick_8133B18(0);
    }

    /* Keep battle entities, sprites and effects updating during the text. */
    setBattleFieldsFromObject(menu);
    call_entity_runAllUpdateHandlers_80465BC_submenu_beastSpTextStateTick_8133B18();
    update_estruct_sprites();
    run_shield_or_status_effect_action(submenu);
    /* The last argument is only handed back in the result, which is not used here. */
    battle_spawnFixedArgEffect_wrapper(scriptContext, submenu, 0);
    ensure_submenu_cleared((SubMenu *)submenu);
    menu = resolve_table_entry_by_index(menu).value_b;
    apply_beast_status_effect((u8 *)menu);
    resolve_table_entry_fixed_args(menu);
}

Next submenu_beastSpTextStateTick_8133B18(void) {
    u32 savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    tick_beast_sp_text_state(R4, G(u8, R5));
    R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── submenu_runScriptIfUnk02Is18AndUpdate_8133B74 ── */
u32 submenu_get_unk02(void);
void run_eTextScript2028A20_script(u32 scriptIdx);
BattleFieldsResult setBattleFieldsFromObject(SubMenu *obj);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void run_shield_or_status_effect_action(u8 *object);
spawn_fixed_arg_result battle_spawnFixedArgEffect_wrapper(u32 kept_a, u8 *effect_context, u32 kept_c);
void ensure_submenu_cleared(SubMenu *menu);
object_resolve_regs resolve_table_entry_by_index(SubMenu *object);
void apply_beast_status_effect(u8 *object);
void resolve_table_entry_fixed_args(SubMenu *submenu_addr);

/* Per-frame update of the submenu. If it is in the text-prompt state, copy the
 * yes/no cursor into byte 0x02 and play the matching chatbox script. Then run
 * the fixed chain of update and drawing routines. */

enum {
    SUBMENU_STATE_TEXT_PROMPT = 0x18,
    CHATBOX_SCRIPT_DEFAULT = 0x17,
    CHATBOX_SCRIPT_ALT = 0x18,
    CURSOR_CHOICE_ALT = 4,
};

static void maybe_run_chatbox_script(SubMenu *submenu) {
    if (submenu_get_unk02() != SUBMENU_STATE_TEXT_PROMPT) {
        return;
    }

    u32 script_id = CHATBOX_SCRIPT_DEFAULT;
    u32 cursor_choice = submenu->YesNoCursor;
    submenu->JumpOffset02 = cursor_choice;
    if (cursor_choice == CURSOR_CHOICE_ALT) {
        script_id = CHATBOX_SCRIPT_ALT;
    }

    run_eTextScript2028A20_script(script_id);
}

/* Returns the submenu pointer as the routines leave it. carried_value is only
 * handed through the effect spawner. */
static SubMenu *update_submenu_frame(SubMenu *submenu, u32 script_context, u32 carried_value) {
    maybe_run_chatbox_script(submenu);

    setBattleFieldsFromObject(submenu);
    run_all_update_handlers();
    update_estruct_sprites();
    run_shield_or_status_effect_action((u8 *)submenu);
    battle_spawnFixedArgEffect_wrapper(script_context, (u8 *)submenu, carried_value);
    ensure_submenu_cleared(submenu);
    submenu = resolve_table_entry_by_index(submenu).value_b;
    apply_beast_status_effect((u8 *)submenu);
    resolve_table_entry_fixed_args(submenu);
    return submenu;
}

void run_battle_object_frame(SubMenu *battle_object, u32 script_context) {
    update_submenu_frame(battle_object, script_context, 0);
}

Next submenu_runScriptIfUnk02Is18AndUpdate_8133B74(void) {
    u32 saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    SubMenu *submenu = update_submenu_frame(G(SubMenu, R5), R4, R6);
    R5 = (u32)(uintptr_t)submenu;
    R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuHandleBPress_8133BB4 ── */
u32 read_pressed_buttons(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_eTextScript2028A20_script(u32 scriptIdx);
void submenu_confirm_exit_and_fade(u8 selection, SubMenu *menu, u32 sound_param);

enum {
    FOLDER_MENU_EXIT_ON_B = 0x1E, /* then B leaves the whole menu */
    FOLDER_MENU_EXIT_STEP = 8,
    FOLDER_MENU_ASK_STEP = 8,
    SCRIPT_ASK_TO_LEAVE = 2
};

/* B in the folder screen: it first lets go of a marked chip; else it leaves the menu, or asks whether to. Returns not 0
 * if the button did something. */
u32 navi_submenu_handle_b(SubMenu *menu) {
    if ((read_pressed_buttons() & JOYPAD_B) == 0) {
        return 0;
    }

    if (menu->MarkedChipList != 0) {
        menu->PieceShapePtr = 0;
        SoundQueueFlags queued = play_sound_effect(SOUND_EXIT_SUBMENU, 0);
        return queued.lhs + queued.rhs; /* 0 too when the sound went into the last place of the queue */
    }

    if (menu->Unk_17 == FOLDER_MENU_EXIT_ON_B) {
        submenu_confirm_exit_and_fade(FOLDER_MENU_EXIT_STEP, menu, 0);
        menu->JumpOffset02 = 0;
        return 1;
    }

    menu->YesNoCursor = menu->JumpOffset03;
    menu->JumpOffset02 = FOLDER_MENU_ASK_STEP;
    eToolkit.ChatboxPtr->TextParam1 = menu->NextIndex;
    run_eTextScript2028A20_script(SCRIPT_ASK_TO_LEAVE);
    play_sound_effect(SOUND_CANT_JACK_IN, 0);
    return 1;
}

/* battleObject_submenuHandleBPress_8133BB4(r5 = folder screen) -> NZ of whether B did something */
Next battleObject_submenuHandleBPress_8133BB4(void) {
    SET_FLAGS_NZ(navi_submenu_handle_b(G(SubMenu, R5)));
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuHandleExitStartOrB_8133C0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool z;
    bool n;
} call_PlaySoundEffect_result_sub_8133C0C;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_sub_8133C0C call_PlaySoundEffect_sub_8133C0C(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_sub_8133C0C){(u32)result.lhs + (u32)result.rhs == 0,
                                                     (s32)((u32)result.lhs + (u32)result.rhs) < 0};
}

enum { SUBMENU_OPEN_STATE = 0x0C };

/* START toggles the submenu. B can only close it. */
s32 handle_submenu_toggle(SubMenu *menu, u32 sound_extra) {
    u8 state = menu->JumpOffset03;
    u32 sound_id;

    /* The button wrapper returns true when no requested button was pressed. */
    if (call_IsButtonPressed(JOYPAD_START)) {
        if (state != SUBMENU_OPEN_STATE || call_IsButtonPressed(JOYPAD_B)) {
            return 0;
        }
    }

    /* Ignore input while the menu is busy. */
    if (menu->MarkedChipList != 0) {
        return 0;
    }

    if (state == SUBMENU_OPEN_STATE) {
        /* Restore the state saved when the submenu opened. */
        menu->JumpOffset03 = menu->YesNoCursor;
        sound_id = SOUND_EXIT_SUBMENU;
    } else {
        /* Save the current state and open the submenu at the first row. */
        menu->YesNoCursor = state;
        menu->JumpOffset03 = SUBMENU_OPEN_STATE;
        menu->CursorRow = 0;
        sound_id = SOUND_MENU_SELECT;
    }

    call_PlaySoundEffect_result_sub_8133C0C sound = call_PlaySoundEffect_sub_8133C0C(sound_id, sound_extra);
    if (sound.z) {
        return 0;
    }
    return sound.n ? -1 : 1;
}

/* battleObject_submenuHandleExitStartOrB_8133C0C(r2, r5, r10, lr) -> nz */
Next battleObject_submenuHandleExitStartOrB_8133C0C(void) {
    SET_FLAGS_NZ(handle_submenu_toggle(G(SubMenu, R5), R2));
    RETURN_TO_CALLER();
}

/* ── chatbox_selectPress_8133C58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_chatbox_selectPress_8133C58(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_isOpen_81355D8_chatbox_selectPress_8133C58(void) {
    u32 result = submenu_state_not_0x20();
    return result == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_eTextScript2028A20_script(u32 scriptIdx);

enum {
    SELECT_NEXT_MENU_STEP = 0xC,      /* menu step entered after a handled press */
    SELECT_SCRIPT_NO_SUBMENU = 0xA,   /* text script when no submenu is open */
    SELECT_SCRIPT_SUBMENU_OPEN = 0x1B /* text script when a submenu is open */
};

/* Select button on the chatbox: play the select sound, reset the cursor
 * byte, run the script for the chosen action and remember the new state.
 * Returns 1 if the press was handled, 0 otherwise (used for the Z flag). */
u32 chatbox_select_press(u32 sfx_arg, SubMenu *box) {
    u32 script_id;

    /* Select not pressed: nothing to do */
    if (call_IsButtonPressed_chatbox_selectPress_8133C58(JOYPAD_SELECT)) {
        return 0;
    }

    /* Ignore the press while the blocking flag is set */
    if (box->MarkedChipList != 0) {
        return 0;
    }

    play_sound_effect(SOUND_MENU_SELECT, sfx_arg);
    box->JumpOffset03 = 0;

    script_id = SELECT_SCRIPT_NO_SUBMENU;
    if (!call_submenu_isOpen_81355D8_chatbox_selectPress_8133C58()) {
        script_id = SELECT_SCRIPT_SUBMENU_OPEN;
    }

    run_eTextScript2028A20_script(script_id);

    box->JumpOffset02 = SELECT_NEXT_MENU_STEP;
    box->YesNoCursor = box->JumpOffset03;
    return 1;
}

/* chatbox_selectPress_8133C58(r2 = sound arg, r5 = chatbox state, r10 = ctx) -> nz, r5
 * r4 is saved and restored, as the original's push/pop does; r5 keeps the chatbox state. */
Next chatbox_selectPress_8133C58(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 handled = chatbox_select_press(R2, G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    SET_FLAGS_NZ(handled);
    RETURN_TO_CALLER();
}

/* ── battle_confirmSpawnPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_getStructFrom2008450_result_battle_confirmSpawnPanel_address *address;
    u32 offset;
    bool z;
} call_getStructFrom2008450_result_battle_confirmSpawnPanel;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_battle_confirmSpawnPanel
call_getStructFrom2008450_battle_confirmSpawnPanel(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_battle_confirmSpawnPanel){
        G(Rec_getStructFrom2008450_result_battle_confirmSpawnPanel_address, result.address), result.offset,
        result.flagByte == 0};
}

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_battle_confirmSpawnPanel(EmotionRecord *record) {
    spawn_emotion_records(record);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_eTextScript2028A20_script(u32 scriptIdx);
SpawnCostCheck check_spawn_cell_cost(SubMenu *battle_obj, SpawnCellRecord *spawn_cells);
align_row_offset_result battleObject_alignRowOffsetCheckSN3(u32 preserved_value, SubMenu *check_context_in);

enum {
    /* spawn-panel handler states */
    SPAWN_STATE_CLOSED = 0x0,
    SPAWN_STATE_MESSAGE = 0x8,
    SPAWN_STATE_DONE = 0xC,

    SPAWN_FLAG_PLACED = 1, /* state flag: a spawn panel is currently placed */
    NO_PANEL = 0xFFFF,     /* no placed panel, or an unused blocked slot */

    PLACEMENT_RECORD_INDEX = 4,        /* effect record of the placed panel */
    PLACEMENT_RECORD_STATE_REMOVE = 8, /* written to that record when the placement is undone */

    COST_CHECK_REFUSED = 1,   /* cost check bit that forbids the placement */
    PANEL_SELECT_STEP = 4,    /* jump offset set when refused with a zero cost */
    ROW_ALIGN_CHECK_Y = 0x28, /* value the row-alignment check leaves as the sound parameter */

    /* text scripts */
    SCRIPT_COST_REFUSED = 1,
    SCRIPT_PANEL_BLOCKED = 0xE,
    SCRIPT_PANEL_PLACED = 0x19,
    SCRIPT_PLACEMENT_UNDONE = 0x21
};

/* The player confirmed the panel under the cursor (CursorA + CursorB).
 * - Confirming the panel that is already placed takes the placement back.
 * - The two blocked panels are refused with a message.
 * - Otherwise the cell cost is checked, then the panel is placed.
 * caller_value is the caller's value that stays live for the message script. */
void confirm_spawn_panel(u32 caller_value, SubMenu *obj) {
    call_getStructFrom2008450_result_battle_confirmSpawnPanel record =
        call_getStructFrom2008450_battle_confirmSpawnPanel(PLACEMENT_RECORD_INDEX);
    u32 cell = obj->CursorA + obj->CursorB;
    u32 script_context = caller_value;

    if (!record.z) {
        /* While the record is in use, the message scripts get its address */
        script_context = (uintptr_t)record.address;

        /* Same panel confirmed again: undo the placement */
        if (cell == obj->SavedIndex) {
            record.address->unk_08 = PLACEMENT_RECORD_STATE_REMOVE;
            obj->StateFlags &= ~SPAWN_FLAG_PLACED;
            obj->SavedIndex = NO_PANEL;
            play_sound_effect(SOUND_EXIT_SUBMENU, record.offset);
            run_eTextScript2028A20_script(SCRIPT_PLACEMENT_UNDONE);
            obj->SpawnState = SPAWN_STATE_DONE;
            return;
        }
    }

    /* Panels blocked for spawning (held in the two words below) */
    if ((obj->PendingOperation != NO_PANEL && obj->PendingOperation == cell) ||
        (obj->HistoryCursor != NO_PANEL && obj->HistoryCursor == cell)) {
        run_eTextScript2028A20_script(SCRIPT_PANEL_BLOCKED);
        obj->SpawnState = SPAWN_STATE_MESSAGE;
        return;
    }

    SpawnCostCheck cost = check_spawn_cell_cost(obj, (SpawnCellRecord *)word_202A020);
    if (cost.unsatisfied & COST_CHECK_REFUSED) {
        /* Can't place here */
        play_sound_effect(SOUND_CANT_JACK_IN, cost.threshold);
        if (cost.threshold == 0) {
            obj->JumpOffset03 = PANEL_SELECT_STEP;
            obj->SpawnState = SPAWN_STATE_CLOSED;
        } else {
            run_eTextScript2028A20_script(SCRIPT_COST_REFUSED);
            obj->SpawnState = SPAWN_STATE_MESSAGE;
        }
        return;
    }

    /* First placement: spawn the panel's effect objects */
    if (!(obj->StateFlags & SPAWN_FLAG_PLACED)) {
        call_battle_spawnEStructRecordsFromTable_80465A0_battle_confirmSpawnPanel(byte_8133154);
    }

    obj->SavedIndex = obj->CursorA + obj->CursorB;
    align_row_offset_result align = battleObject_alignRowOffsetCheckSN3(script_context, obj);
    obj->StateFlags |= SPAWN_FLAG_PLACED;
    play_sound_effect(SOUND_SELECT_82, ROW_ALIGN_CHECK_Y);
    run_eTextScript2028A20_script(SCRIPT_PANEL_PLACED);
    obj->SpawnState = SPAWN_STATE_DONE;
}

/* battle_confirmSpawnPanel(r4 = caller value, r5 = spawn-panel object) */
Next battle_confirmSpawnPanel(void) {
    confirm_spawn_panel(R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tryJackIn_8133D64 ── */
StructEntryLookup lookup_struct_entry(u32 index);
SpawnCostCheck check_spawn_cell_cost(SubMenu *battle_obj, SpawnCellRecord *spawn_cells);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 battle_ai_run_turn(u32 panel_context, u32 sub_mode, SubMenu *turn_arg);

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_sub_8133D64(u32 record) {
    spawn_emotion_records(G(EmotionRecord, record));
}

enum {
    FIRST_JACK_IN_SLOT = 5, /* struct entries that can take a jacked-in program */
    LAST_JACK_IN_SLOT = 6,
    SPAWN_CHECK_BLOCKS_JACK_IN = 2, /* spawn cost check bit that refuses the jack-in */

    JACK_IN_OK = 0,
    JACK_IN_REFUSED_COST = 0x4,
    JACK_IN_REFUSED_SAME_AS_SAVED = 0xC,
    JACK_IN_REFUSED_SAME_AS_OTHER_SLOT = 0x8,
    JACK_IN_REFUSED_DISABLED_CELL = 0x10
};

/* Finish a successful jack-in: add the cost to the running total, spawn the slot's
 * E-struct records if its flag bit is clear, record the slot's span, run the AI turn
 * handler, set the slot's flag bit, and play the menu-select sound.
 * Returns the turn handler's result. */
static u32 commit_jack_in(SubMenu *battle_obj, u32 index, u32 cost, const u32 *turn_actions) {
    u32 *battle_words = (u32 *)battle_obj; /* the slot's span word is located by a byte-offset table */
    u32 mask;
    u32 span_offset;
    u32 turn_result;

    battle_obj->AltFlag += cost;

    mask = byte_8133E1C[index];
    if ((battle_obj->StateFlags & mask) == 0) {
        call_battle_spawnEStructRecordsFromTable_80465A0_sub_8133D64(off_8133E0C[index]);
    }

    span_offset = off_8133E28[index];
    battle_words[span_offset / sizeof(u32)] = battle_obj->CursorA + battle_obj->CursorB;

    turn_result = battle_ai_run_turn(turn_actions[index], index, battle_obj);

    battle_obj->StateFlags |= mask;
    play_sound_effect(SOUND_MENU_SELECT, turn_result);
    return turn_result;
}

/* Try to jack a program into one of the battle object's free slots. */
JackInResult try_jack_in_sub_8133D64(SubMenu *battle_obj, SpawnCellRecord *spawn_cells, const u32 *turn_actions) {
    u32 slot = FIRST_JACK_IN_SLOT;
    u32 index;
    JackInResult result = {JACK_IN_OK, SPAWN_CHECK_BLOCKS_JACK_IN};
    SpawnCostCheck cost;

    /* Scan the jack-in slots for a free one.
     * If none is free, the slot ends one past the last, which gives index 2. */
    for (;;) {
        if (lookup_struct_entry(slot).flagByte == 0) {
            break;
        }
        slot++;
        if (slot > LAST_JACK_IN_SLOT) {
            break;
        }
    }
    index = slot - FIRST_JACK_IN_SLOT;

    cost = check_spawn_cell_cost(battle_obj, spawn_cells);

    if (cost.unsatisfied & SPAWN_CHECK_BLOCKS_JACK_IN) {
        result.reason = (cost.threshold == 0) ? JACK_IN_REFUSED_DISABLED_CELL : JACK_IN_REFUSED_COST;
    } else {
        u32 span = battle_obj->CursorA + battle_obj->CursorB;
        result.soundParam = battle_obj->CursorB;

        if (battle_obj->SavedIndex == span) {
            result.reason = JACK_IN_REFUSED_SAME_AS_SAVED;
        } else {
            const u32 *battle_words = (const u32 *)battle_obj;
            u32 other_span = battle_words[off_8133E28[1 ^ index] / sizeof(u32)];
            if (span == other_span) {
                result.reason = JACK_IN_REFUSED_SAME_AS_OTHER_SLOT;
            }
        }
    }

    if (result.reason != JACK_IN_OK) {
        play_sound_effect(SOUND_CANT_JACK_IN, result.soundParam);
    } else {
        result.soundParam = commit_jack_in(battle_obj, index, cost.threshold, turn_actions);
    }

    return result;
}

/* battle_tryJackIn_8133D64(r5 = battle object) -> r0 = status, r2 = sound parameter.
 * The original pops r4-r7 on return, so r4 and r7 keep their entry values. */
Next battle_tryJackIn_8133D64(void) {
    u32 entry_r4 = R4;
    u32 entry_r7 = R7;
    JackInResult result =
        try_jack_in_sub_8133D64(G(SubMenu, R5), G(SpawnCellRecord, A_word_202A020), G(u32, A_byte_8133E34));
    R0 = result.reason;
    R2 = result.soundParam;
    R4 = entry_r4;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── checkLeftRightInputForFolderEdit_8133E3C ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_play_buzzer(u32 sound_id, u32 dir_mask) {
    play_sound_effect(sound_id, dir_mask);
}

enum {
    FOLDER_NAV_DENIED = 0,         /* arrow points past the current view */
    FOLDER_NAV_ACCEPTED = 1,       /* switch between folder and pack view */
    FOLDER_NAV_NO_INPUT = 2,       /* neither left nor right is held */
    FOLDER_NAV_DENIED_SOUND = 0x7A /* buzzer for a denied arrow */
};

/* Check left/right d-pad for folder-edit navigation.
 * Returns whether the direction was accepted (switch view), denied (buzzer played)
 * or no direction was pressed.
 *   mode_offset: byte offset into the mode table
 *   mode_base:   pointer to the mode table */
s32 check_folder_edit(u32 mode_offset, u8 *mode_base) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 held = joypad->LowSensitivityHeld;
    u32 view = mode_base[mode_offset] >> 2; /* bit 2: 0=folder, 1=pack */

    s32 result = FOLDER_NAV_NO_INPUT;
    u32 dir = JOYPAD_LEFT;

    if (held & JOYPAD_LEFT) {
        /* Left arrow: allowed in pack view, denied in folder view */
        result = view ? FOLDER_NAV_DENIED : FOLDER_NAV_ACCEPTED;
        /* Left arrow: allowed in folder view, denied in pack view */
    } else {
        dir = JOYPAD_RIGHT;
        if (held & JOYPAD_RIGHT) {
            /* Right arrow: allowed in pack view, denied in folder view */
            result = view ? FOLDER_NAV_ACCEPTED : FOLDER_NAV_DENIED;
        }
    }

    if (result == FOLDER_NAV_DENIED) {
        call_play_buzzer(FOLDER_NAV_DENIED_SOUND, dir);
    }

    return result;
}

/* Left/right input check while editing the folder; N/Z follow the result. */
Next checkLeftRightInputForFolderEdit_8133E3C(void) {
    R0 = check_folder_edit(R0, G(u8, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_saveStateAndSetState8_8133E7C ── */
/* Object field offsets used by this routine (the original uses literal offsets). */
#define OBJ_STATE_NEXT 8 /* state the object switches to */

/* Remember the object's current state, then switch it to state 8.
 * The original leaves r0 holding the new state; callers do not use it. */
void save_state_and_set_state8(SubMenu *obj) {
    u8 current_state = obj->JumpOffset03;
    obj->YesNoCursor = current_state;
    obj->JumpOffset03 = OBJ_STATE_NEXT;
}

/* object_saveStateAndSetState8_8133E7C(r5 = object) */
Next object_saveStateAndSetState8_8133E7C(void) {
    save_state_and_set_state8(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── bg_redrawScrollingLayers_8133E88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_sub_8133E88(u32 start_col, u32 start_row, u32 block_index,
                                                        u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

void update_battle_sprite_pos(SubMenu *obj_ptr);
/* generated wrapper: sprite_battleUpdatePosAndFlipSide_8134138 calls its typed function update_battle_sprite_pos directly (C values, no guest registers) */
static inline void call_sub_8134138(SubMenu *obj_ptr) {
    update_battle_sprite_pos(obj_ptr);
}

enum {
    LAYER_TILE_BLOCK = 1, /* background tile block both layers are drawn into */
    BASE_LAYER_WIDTH = 30,
    BASE_LAYER_HEIGHT = 20,
    SCROLL_LAYER_START_ROW = 2,
    SCROLL_LAYER_WIDTH = 60,
    SCROLL_LAYER_HEIGHT = 17
};

/* bg_redrawScrollingLayers_8133E88: 08133E88-08133EC0 THUMB, bn6f asm36.s:8250
 * Redraws the two background tile layers of the submenu.
 * Layer 1: fixed 30x20 block at (0, 0).
 * Layer 2: 60x17 block at row 2, its start column being the negated ScrollX.
 * Then updates the battle sprite position and side flip from the submenu.
 * The three caller values are handed back untouched, together with the submenu. */

RestoredRegs_bg_redrawScrollingLayers_8133E88 reload_background_tiles(SubMenu *layout, u32 caller_value_a,
                                                                      u32 caller_value_b, u32 caller_value_c) {
    /* Layer 1: fixed base layer at (0, 0). */
    call_CopyBackgroundTiles_sub_8133E88(0, 0, LAYER_TILE_BLOCK, A_unk_201CA20, BASE_LAYER_WIDTH, BASE_LAYER_HEIGHT);

    /* Layer 2: wide layer, scrolled horizontally against the submenu's signed offset. */
    call_CopyBackgroundTiles_sub_8133E88(-layout->ScrollX, SCROLL_LAYER_START_ROW, LAYER_TILE_BLOCK, A_unk_2020A20,
                                         SCROLL_LAYER_WIDTH, SCROLL_LAYER_HEIGHT);

    call_sub_8134138(layout);

    RestoredRegs_bg_redrawScrollingLayers_8133E88 kept = {caller_value_a, layout, caller_value_b, caller_value_c};
    return kept;
}

/* bg_redrawScrollingLayers_8133E88(r5 = layout, r4/r6/r7 preserved) -> r5 */
Next bg_redrawScrollingLayers_8133E88(void) {
    RestoredRegs_bg_redrawScrollingLayers_8133E88 regs = reload_background_tiles(G(SubMenu, R5), R4, R6, R7);
    R4 = regs.r4;
    R5 = (u32)(uintptr_t)regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── screen_initData_8133EC0 ── */
void decompress_navi_graphic(u32 *bank_table, u8 *dest_buf, u32 *out_buf);
/* generated wrapper: battle_loadTileGridByNavi_8123300 calls its typed function decompress_navi_graphic directly (C values, no guest registers) */
static inline void call_sub_8123300(u32 bank_table, u8 *dest_buf, u32 *out_buf) {
    decompress_navi_graphic(G(u32, bank_table), dest_buf, out_buf);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_sub_8133EC0(u32 start_col, u32 start_row, u32 block_index,
                                                        u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);

enum {
    KEYED_TABLE_WORDS = 16,    /* four records of key, table index and two copy words */
    COPY_WORDS_PER_RECORD = 2, /* words copied unchanged after each looked-up pointer */

    FIRST_MAP_WIDTH = 30,
    FIRST_MAP_HEIGHT = 20,
    SECOND_MAP_ROW = 2,
    SECOND_MAP_WIDTH = 60,
    SECOND_MAP_HEIGHT = 17
};

/* Build the screen's copy list, decompress the referenced data,
 * load the text-script table, and blit two background tile blocks. */
void init_screen_data(void) {
    u32 in_index = 0;
    u32 out_index = 0;

    /* Each record: look up a keyed table entry, then copy the two words that follow it. */
    while (in_index < KEYED_TABLE_WORDS) {
        u32 key = off_8133F70[in_index++];
        u32 table_index = off_8133F70[in_index++];
        KeyLookup found = find_key_entry(key, table_index, A_eDecompInitRefsBuffer, A_off_8133F70,
                                         out_index * sizeof(u32), in_index * sizeof(u32));
        eDecompInitRefsBuffer[out_index++] = found.value;
        for (s32 i = 0; i < COPY_WORDS_PER_RECORD; i++) {
            eDecompInitRefsBuffer[out_index++] = off_8133F70[in_index++];
        }
    }
    eDecompInitRefsBuffer[out_index] = 0; /* null terminator */

    /* Decompress-and-copy using the list just built, then the fixed one.
     * Both lists have entries and the results are not used, so the two
     * pass-through arguments are zero. */
    process_copy_list((const CopyListEntry *)eDecompInitRefsBuffer);
    process_copy_list((const CopyListEntry *)off_8133FB8);

    /* Load the script-text pointer table. */
    call_sub_8123300(A_off_8133F30, eTextScript2028A20, (u32 *)eDecompBuffer2013A00);

    /* Background tile block 1: 30x20 tiles from unk_201CA20. */
    call_CopyBackgroundTiles_sub_8133EC0(0, 0, 1, A_unk_201CA20, FIRST_MAP_WIDTH, FIRST_MAP_HEIGHT);
    /* Background tile block 1: 60x17 tiles from unk_2020A20. */
    call_CopyBackgroundTiles_sub_8133EC0(0, SECOND_MAP_ROW, 1, A_unk_2020A20, SECOND_MAP_WIDTH, SECOND_MAP_HEIGHT);
}

/* screen_initData_8133EC0: initialises a screen's table data and background tiles.
 * The original saves and restores r4-r7, so they are held across the call. */
Next screen_initData_8133EC0(void) {
    u32 save_r4 = R4, save_r5 = R5, save_r6 = R6, save_r7 = R7;
    init_screen_data();
    R4 = save_r4;
    R5 = save_r5;
    R6 = save_r6;
    R7 = save_r7;
    RETURN_TO_CALLER();
}

/* ── battle_setupChipSelectEStructs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_battle_setupChipSelectEStructs(
    EmotionRecord *record) {
    spawn_emotion_records(record);
}

StructEntryLookup lookup_struct_entry(u32 index);

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

enum { CHIP_SELECT_SLOT_COUNT = 3, OWNER_SLOT = 0, CHIP_SELECT_SPRITE_X = 0x30, CHIP_SELECT_SPRITE_Y = 0x58 };

/* One 0x58-byte E-struct record; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    u32 owner; /* address of the record in the owner slot, or the fallback owner */
    u8 pad_18[0x40];
} ChipSelectEStruct;

/* Sprite placement for the chip-select E-structs. The struct in slot 0, if
 * valid, becomes the owner; every valid slot gets its sprite placed at the
 * chip-select position and records the owner. */
void setup_chip_select_e_structs(u32 fallback_owner) {
    u32 owner = fallback_owner;

    call_battle_spawnEStructRecordsFromTable_80465A0_battle_setupChipSelectEStructs(byte_813313C);

    for (u32 slot = 0; slot < CHIP_SELECT_SLOT_COUNT; slot++) {
        StructEntryLookup found = lookup_struct_entry(slot);
        if (found.flagByte == 0) {
            continue; /* no struct in this slot */
        }

        ChipSelectEStruct *entry = (ChipSelectEStruct *)found.address;
        if (slot == OWNER_SLOT) {
            owner = (uintptr_t)entry;
        }

        call_sprite_setCoordinates(CHIP_SELECT_SPRITE_X, CHIP_SELECT_SPRITE_Y, (BattleObject *)entry);
        entry->owner = owner;
    }
}

/* battle_setupChipSelectEStructs: the callees above overwrite r4-r7 in guest
 * state; the original restores them from the stack on return, so do the same. */
Next battle_setupChipSelectEStructs(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    setup_chip_select_e_structs(saved_r7);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnChipSelectHeaderEntries_81340DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Chip-select header layout: the eStruct entry index, and the sprite position (x, y). */
#define CHIP_SELECT_HEADER_ENTRY 3    /* eStruct entry index of the header */
#define CHIP_SELECT_HEADER_X     0xC0 /* header sprite x */
#define CHIP_SELECT_HEADER_Y     3    /* header sprite y */

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_battle_spawnChipSelectHeaderEntries_81340DC(
    u32 record) {
    spawn_emotion_records(G(EmotionRecord, record));
}

StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *resource_ptr;
    bool entry_unused;
} call_getStructFrom2008450_result_battle_spawnChipSelectHeaderEntries_81340DC;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_battle_spawnChipSelectHeaderEntries_81340DC
call_getStructFrom2008450_battle_spawnChipSelectHeaderEntries_81340DC(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_battle_spawnChipSelectHeaderEntries_81340DC){result.address,
                                                                                          result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_battle_spawnChipSelectHeaderEntries_81340DC(u32 x, u32 y,
                                                                                          BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Spawn the chip-select header entries: load the record table, then place the
 * header sprite at (CHIP_SELECT_HEADER_X, CHIP_SELECT_HEADER_Y) if the header
 * eStruct entry is in use. The callees clobber the saved registers and the
 * return address; the adapter restores them. */
void spawn_chip_select_header_entries(void) {
    call_battle_spawnEStructRecordsFromTable_80465A0_battle_spawnChipSelectHeaderEntries_81340DC(A_byte_813314C);

    call_getStructFrom2008450_result_battle_spawnChipSelectHeaderEntries_81340DC header =
        call_getStructFrom2008450_battle_spawnChipSelectHeaderEntries_81340DC(CHIP_SELECT_HEADER_ENTRY);
    if (header.entry_unused) {
        return;
    }

    call_sprite_setCoordinates_battle_spawnChipSelectHeaderEntries_81340DC(CHIP_SELECT_HEADER_X, CHIP_SELECT_HEADER_Y,
                                                                           header.resource_ptr);
}

/* battle_spawnChipSelectHeaderEntries_81340DC: takes the return address and
 * restores the callee-saved registers and the return address on exit. */
Next battle_spawnChipSelectHeaderEntries_81340DC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, return_addr = LR;

    spawn_chip_select_header_entries();

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_setFieldsFromObj_81340FC ── */
/* One battle-table entry (0x20 bytes), layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    u32 PackedFields;
} BattleTableEntry;

enum {
    PRIMARY_TABLE_ENTRIES = 30, /* the primary table ends where the alternate one starts */
    FIELD_LOW_MASK = 0x7F,      /* bits 6..0 of the packed word */
    FIRST_TABLE_INDEX = 0       /* the setter starts at the first of its three entries */
};

SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);

/*
 * Select the battle-table entry for the menu object, unpack two bit-fields
 * from it and forward them to the shared three-table-entry setter.
 *
 * If PaletteStep is set, the entry comes from the alternate table and is
 * indexed by the list position (ListRow + ListTop); otherwise it comes from
 * the primary table and is indexed by the cursors (CursorA + CursorB).
 */
BattleFieldsResult setBattleFieldsFromObject(SubMenu *obj) {
    BattleTableEntry *table;
    BattleFieldsResult result;

    if (obj->PaletteStep != 0) {
        table = (BattleTableEntry *)unk_202A3E0;
        result.entryIndex = obj->ListRow + obj->ListTop;
    } else {
        table = (BattleTableEntry *)unk_202A3E0 - PRIMARY_TABLE_ENTRIES;
        result.entryIndex = obj->CursorA + obj->CursorB;
    }

    u32 packedFields = table[result.entryIndex].PackedFields;

    /* Bits 15..7 and bits 6..0 of the packed word. */
    u32 fieldHigh = (packedFields << 16) >> 23;
    u32 fieldLow = packedFields & FIELD_LOW_MASK;

    result.setter = set_fields_in_three_entries(fieldHigh, fieldLow, FIRST_TABLE_INDEX, result.entryIndex);
    return result;
}

Next battle_setFieldsFromObj_81340FC(void) {
    R2 = FIRST_TABLE_INDEX; /* stays unless the setter changes it */
    BattleFieldsResult res = setBattleFieldsFromObject(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_battleUpdatePosAndFlipSide_8134138 ── */
IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);

enum {
    SIDE_SPRITE_Y = 0x58,    /* screen y of the three-sprite group */
    SIDE_0_FLIP_MIN_X = 0xB, /* side 0 flips only once x has reached this */
    SIDE_1_FLIP_MAX_X = 0x13 /* side 1 flips back only once x is down to this */
};

/* Place the battle sprite group at its side's base x minus the scroll x (8 pixels
 * per step), remember the current side, then pick the new side from the direction
 * of x relative to the previous x and a threshold on x itself.
 * PaletteStep holds the side flag (0 or 1), FrameCounter the previous one. */
void update_battle_sprite_pos(SubMenu *obj_ptr) {
    u16 base_x = dword_813418C[obj_ptr->PaletteStep];
    u32 sprite_x = base_x - (obj_ptr->ScrollX << 3);

    /* the last argument is only handed back to the caller and is not used here */
    setPositionForIdRange3(sprite_x, SIDE_SPRITE_Y, 0, 0);

    obj_ptr->FrameCounter = obj_ptr->PaletteStep;

    u8 side = obj_ptr->PaletteStep;
    u16 x = obj_ptr->ScrollX;
    u16 previous_x = obj_ptr->ScrollXPrev;
    s32 x_delta = x - previous_x;
    u8 new_side;

    if (side == 0) {
        /* flip to 1 only when x has grown and is past the threshold */
        new_side = (x_delta > 0 && x >= SIDE_0_FLIP_MIN_X) ? 1 : 0;
    } else {
        /* flip to 0 only when x has shrunk and is back within the threshold */
        new_side = (x_delta < 0 && x <= SIDE_1_FLIP_MAX_X) ? 0 : 1;
    }

    obj_ptr->PaletteStep = new_side;
}

Next sprite_battleUpdatePosAndFlipSide_8134138(void) {
    u32 kept_value = R5;
    update_battle_sprite_pos(G(SubMenu, R7));
    R5 = kept_value;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FD9C_on_eTextScript2028A20 ── */
u32 run_script_from_top(u32 archive, u32 script_index);

/* chatbox_runScript_803FD9C_on_eTextScript2028A20: 08134190-081341A0 THUMB, bn6f asm36.s:8603.
 * Runs the script at index scriptIdx of the eTextScript2028A20 archive from the top.
 * The two extra arguments stay in the interface for the callers; the script runner's
 * typed interface takes only the archive and the script index. */
void run_eTextScript2028A20_script(u32 scriptIdx) {
    run_script_from_top(A_eTextScript2028A20, scriptIdx);
}

/* Thin adapter. The original's push {lr} / pop {pc} keeps the caller's return address,
 * so LR is saved before the call and restored before returning. */
Next chatbox_runScript_803FD9C_on_eTextScript2028A20(void) {
    u32 return_addr = LR;
    run_eTextScript2028A20_script(R0);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuRenderFolderAndChips_81341A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_chip_select_names(u32 first_index, ChipFolderEntry *list, u16 *dest, u32 palette, s32 count);
/* generated wrapper: battle_drawChipSelectFighterNames_81200EC calls its typed function draw_chip_select_names directly (C values, no guest registers) */
static inline void call_battle_drawChipSelectFighterNames_81200EC_battleObject_submenuRenderFolderAndChips_81341A0(
    u32 first_index, u32 list, u32 dest, u32 palette, u32 r5) {
    draw_chip_select_names(first_index, G(ChipFolderEntry, list), G(u16, dest), palette, (s32)r5);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_battleObject_submenuRenderFolderAndChips_81341A0(
    u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

void load_folder_chip_gfx(u32 first_entry, ChipFolderEntry *entry_array, FolderChipSlot *dest, u32 template_src,
                          u32 gfx_slots, s32 count);
/* generated wrapper: battle_loadFolderChipGfx_8120390 calls its typed function load_folder_chip_gfx directly (C values, no guest registers) */
static inline void call_battle_loadFolderChipGfx_8120390_battleObject_submenuRenderFolderAndChips_81341A0(
    u32 first_entry, u32 entry_array, u32 dest, u32 template_src, u32 gfx_slots, u32 r5) {
    load_folder_chip_gfx(first_entry, G(ChipFolderEntry, entry_array), G(FolderChipSlot, dest), template_src, gfx_slots,
                         (s32)r5);
}

void build_chip_slot_list(u32 entry_index, ChipFolderEntry *entry_base, ChipTilePair *out_list, u32 slot_base,
                          u32 count);
/* generated wrapper: battle_buildChipFolderOamPack_81203E4 calls its typed function build_chip_slot_list directly (C values, no guest registers) */
static inline void call_battle_buildChipFolderOamPack_81203E4_battleObject_submenuRenderFolderAndChips_81341A0(
    u32 entry_index, u32 entry_base, u32 out_list, u32 slot_base, u32 count) {
    build_chip_slot_list(entry_index, G(ChipFolderEntry, entry_base), G(ChipTilePair, out_list), slot_base, count);
}

void load_chip_icon_slots(u32 list_pos, const ChipIconListEntry *list, Rec_load_chip_icon_slots_entry *table, s32 count,
                          u32 tile_base);
/* generated wrapper: battle_loadChipIconSlots_8120458 calls its typed function load_chip_icon_slots directly (C values, no guest registers) */
static inline void call_battle_loadChipIconSlots_8120458_battleObject_submenuRenderFolderAndChips_81341A0(
    u32 list_pos, u32 list, u32 table, u32 tile_base, u32 r5) {
    load_chip_icon_slots(list_pos, G(ChipIconListEntry, list), G(Rec_load_chip_icon_slots_entry, table), (s32)r5,
                         tile_base);
}

void fill_chip_pack_entries(u32 first_index, ChipFolderEntry *records, u32 *entries, u32 pack_arg, s32 count);
/* generated wrapper: battle_fillChipPackEntries_81204C4 calls its typed function fill_chip_pack_entries directly (C values, no guest registers) */
static inline void call_battle_fillChipPackEntries_81204C4_battleObject_submenuRenderFolderAndChips_81341A0(
    u32 first_index, u32 records, u32 *entries, u32 pack_arg, u32 r5) {
    fill_chip_pack_entries(first_index, G(ChipFolderEntry, records), entries, pack_arg, (s32)r5);
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_battleObject_submenuRenderFolderAndChips_81341A0(u32 x, u32 y, u32 background,
                                                                                          u32 tile, u32 width,
                                                                                          u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

enum {
    LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0 = 7, /* chip rows shown at once */
    PANEL_BLOCK = 2,                                                /* background tile block the panel is drawn on */

    /* panel rows: a header strip, then the list body */
    HEADER_TOP = 2,
    HEADER_HEIGHT_battleObject_submenuRenderFolderAndChips_81341A0 = 2,
    PANEL_TOP_battleObject_submenuRenderFolderAndChips_81341A0 = 4,
    PANEL_HEIGHT_battleObject_submenuRenderFolderAndChips_81341A0 = 0xE,
    WHOLE_PANEL_HEIGHT = 0x10, /* header and body together */

    /* home columns and widths of the strips when the panel has not slid */
    NAMES_COLUMN = 0xF,
    NAMES_WIDTH = 8,
    CHIP_GFX_COLUMN_battleObject_submenuRenderFolderAndChips_81341A0 = 0xD,
    CHIP_GFX_WIDTH_battleObject_submenuRenderFolderAndChips_81341A0 = 2,
    FOLDER_PAGE_COLUMN = 0x17,
    FOLDER_PAGE_WIDTH = 2,
    CHIP_ICON_COLUMN_battleObject_submenuRenderFolderAndChips_81341A0 = 0x19,
    CHIP_ICON_WIDTH_battleObject_submenuRenderFolderAndChips_81341A0 = 1,
    CHIP_PACK_COLUMN_battleObject_submenuRenderFolderAndChips_81341A0 = 0x1A,
    CHIP_PACK_WIDTH_battleObject_submenuRenderFolderAndChips_81341A0 = 2,

    /* edges of the panel, for blanking uncovered columns */
    HEADER_LEFT_COLUMN = 0xB,
    BODY_LEFT_COLUMN = CHIP_GFX_COLUMN_battleObject_submenuRenderFolderAndChips_81341A0,
    PANEL_RIGHT_EDGE = 0x1C,

    /* tile settings and graphics destinations of the chip list */
    NAMES_PALETTE = 0xB,
    CHIP_GFX_VRAM_battleObject_submenuRenderFolderAndChips_81341A0 = 0x6007200,
    FOLDER_PAGE_TILE_BASE = 0xA35C,
    CHIP_ICON_TILE_BASE = 0xB216,
    CHIP_PACK_TILE_BASE = 0x934F
};

/* Copy one vertical strip of the panel to the background, shifted by the slide amount. */
static void draw_panel_strip(SubMenu *submenu, s32 homeColumn, u32 tileIds, u32 width) {
    s32 slide = submenu->ScrollX;

    call_CopyBackgroundTiles_battleObject_submenuRenderFolderAndChips_81341A0(
        homeColumn - slide, PANEL_TOP_battleObject_submenuRenderFolderAndChips_81341A0, PANEL_BLOCK, tileIds, width,
        PANEL_HEIGHT_battleObject_submenuRenderFolderAndChips_81341A0);
}

/* Blank the columns uncovered at the left edge when the panel moves back right.
 * The area is clipped at the left side of the screen. */
static void clear_left_of_panel(s32 homeColumn, s32 slide, s32 width, u32 top, u32 height) {
    s32 column = homeColumn - slide - width;

    if (column < 0) {
        width += column;
        if (width < 0) {
            return;
        }
        column = 0;
    }
    call_call_sub_3005EBA_battleObject_submenuRenderFolderAndChips_81341A0(column, top, PANEL_BLOCK, 0, width, height);
}

/* Build the chip folder submenu's tiles, draw each strip at its sliding position,
 * then erase whatever the panel no longer covers. */
void render_folder_and_chips(SubMenu *submenu) {
    /* fighter names */
    call_battle_drawChipSelectFighterNames_81200EC_battleObject_submenuRenderFolderAndChips_81341A0(
        submenu->CursorB, A_word_202A020, A_unk_2034458, NAMES_PALETTE,
        LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0);
    draw_panel_strip(submenu, NAMES_COLUMN, A_unk_2034458, NAMES_WIDTH);

    /* chip graphics */
    call_battle_loadFolderChipGfx_8120390_battleObject_submenuRenderFolderAndChips_81341A0(
        submenu->CursorB, A_word_202A020, A_submenuChipPanelTileIds, A_byte_813317C,
        CHIP_GFX_VRAM_battleObject_submenuRenderFolderAndChips_81341A0,
        LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0);
    draw_panel_strip(submenu, CHIP_GFX_COLUMN_battleObject_submenuRenderFolderAndChips_81341A0,
                     A_submenuChipPanelTileIds, CHIP_GFX_WIDTH_battleObject_submenuRenderFolderAndChips_81341A0);

    call_battle_buildChipFolderOamPack_81203E4_battleObject_submenuRenderFolderAndChips_81341A0(
        submenu->CursorB, A_word_202A020, A_chipFolderPageTileIds, FOLDER_PAGE_TILE_BASE,
        LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0);
    draw_panel_strip(submenu, FOLDER_PAGE_COLUMN, A_chipFolderPageTileIds, FOLDER_PAGE_WIDTH);

    /* chip icons */
    call_battle_loadChipIconSlots_8120458_battleObject_submenuRenderFolderAndChips_81341A0(
        submenu->CursorB, A_word_202A020, A_unk_20345A8, CHIP_ICON_TILE_BASE,
        LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0);
    draw_panel_strip(submenu, CHIP_ICON_COLUMN_battleObject_submenuRenderFolderAndChips_81341A0, A_unk_20345A8,
                     CHIP_ICON_WIDTH_battleObject_submenuRenderFolderAndChips_81341A0);

    call_battle_fillChipPackEntries_81204C4_battleObject_submenuRenderFolderAndChips_81341A0(
        submenu->CursorB, A_word_202A020, unk_20345C4, CHIP_PACK_TILE_BASE,
        LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0);
    draw_panel_strip(submenu, CHIP_PACK_COLUMN_battleObject_submenuRenderFolderAndChips_81341A0, A_unk_20345C4,
                     CHIP_PACK_WIDTH_battleObject_submenuRenderFolderAndChips_81341A0);

    s32 slide = submenu->ScrollX;
    s32 prevSlide = submenu->ScrollXPrev;

    if (slide >= prevSlide) {
        /* moved left (or not at all): blank the columns uncovered on the right */
        s32 column = PANEL_RIGHT_EDGE - slide;

        if (column >= 0) {
            call_call_sub_3005EBA_battleObject_submenuRenderFolderAndChips_81341A0(
                column, HEADER_TOP, PANEL_BLOCK, 0, slide - prevSlide, WHOLE_PANEL_HEIGHT);
        }
    } else {
        /* moved right: blank the columns uncovered on the left, in two parts */
        s32 distance = prevSlide - slide;

        clear_left_of_panel(HEADER_LEFT_COLUMN, slide, distance, HEADER_TOP,
                            HEADER_HEIGHT_battleObject_submenuRenderFolderAndChips_81341A0);
        clear_left_of_panel(BODY_LEFT_COLUMN, slide, distance,
                            PANEL_TOP_battleObject_submenuRenderFolderAndChips_81341A0,
                            PANEL_HEIGHT_battleObject_submenuRenderFolderAndChips_81341A0);
    }
}

/* register form: r4 and r5 must come back unchanged, but the callee wrappers load both
 * with their arguments, so the adapter saves and restores them. */
/* battleObject_submenuRenderFolderAndChips_81341A0(r5 = submenu object) -> r5 unchanged */
Next battleObject_submenuRenderFolderAndChips_81341A0(void) {
    u32 savedR4 = R4;
    SubMenu *submenu = G(SubMenu, R5);

    render_folder_and_chips(submenu);
    R4 = savedR4;
    R5 = (u32)(uintptr_t)submenu;
    RETURN_TO_CALLER();
}
