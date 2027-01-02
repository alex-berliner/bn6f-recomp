/*
 * menu/submenu_helpers.c
 * Shared helpers of the submenus: cursor moves, confirm, fade and icon rows.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── IsButtonPressed ── */
/* Joypad state: the Pressed field of the joypad block that the toolkit points to.
 * Returns the 16-bit pressed-button bitmask. */
u32 read_pressed_buttons(void) {
    Joypad *joypad = eToolkit.JoypadPtr;
    return joypad->Pressed;
}

/* IsButtonPressed(button mask) -> pressed buttons, flags from mask & pressed */
Next IsButtonPressed(void) {
    R1 = read_pressed_buttons();
    SET_FLAGS_NZ(R0 & R1);
    RETURN_TO_CALLER();
}

/* ── menu_adjustCursorOrValue_811F7F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_menu_adjustCursorOrValue_811F7F8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    MENU_KEY_R = 0x100,
    MENU_KEY_L = 0x200,
    MENU_KEY_UP = 0x40,
    MENU_KEY_DOWN = 0x80,

    MENU_MUTE_CURSOR_SOUND = 2, /* bit of the mode argument; its other bits enable wrapping */

    /* flag bits of the options argument, above the visible row count */
    MENU_OPTION_NO_STEPPING = 0x40,
    MENU_OPTION_NO_PAGING = 0x80,

    MENU_CHANGED = 0xFF /* "moved" result when the cursor or scroll position changed */
};

static s32 scroll_up(s32 scroll, s32 step) {
    return scroll > step ? scroll - step : 0;
}

/* Move the cursor and scroll position of a list menu according to the pressed keys. */
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base) {
    Rec_adjust_menu_cursor_menu *menu = (Rec_adjust_menu_cursor_menu *)(base + menuOffset);
    /* options: visible row count, plus two bits which disable inputs */
    bool pagingDisabled = (options >> 7) != 0;
    bool steppingDisabled = ((options << 1) >> 7) != 0;
    s32 lastRow = (options & ~(MENU_OPTION_NO_PAGING | MENU_OPTION_NO_STEPPING)) - 1;
    s32 pageSize = lastRow + 1;
    u32 wrap = mode & ~MENU_MUTE_CURSOR_SOUND;

    s32 entryCount = menu->unk_1E;
    s32 oldCursor = menu->unk_20;
    s32 oldScroll = menu->unk_24;
    s32 cursor = oldCursor;
    s32 scroll = oldScroll;
    u32 paged = 0;

    if (!pagingDisabled && (keys & MENU_KEY_L)) {
        paged = 1;
        scroll = scroll_up(scroll, pageSize);
    } else {
        bool movedPastTop = false;

        if (!steppingDisabled && (keys & MENU_KEY_UP)) {
            cursor -= 1;
            if (cursor < 0) {
                movedPastTop = true;
                cursor = 0;
                if (wrap != 0 && scroll == 0) {
                    /* wrap around to the bottom of the list */
                    cursor = lastRow;
                    scroll = entryCount - 1 - lastRow + 1;
                }
                scroll = scroll_up(scroll, 1);
            }
        }

        /* R and Down are still checked unless Up ran off the top row */
        if (!movedPastTop) {
            s32 lastEntry = entryCount - 1;
            s32 scrollStep = 0;
            bool scrollDown = false;

            if (!pagingDisabled && (keys & MENU_KEY_R)) {
                paged = 1;
                scrollStep = pageSize;
                scrollDown = true;
            } else if (!steppingDisabled && (keys & MENU_KEY_DOWN)) {
                if (lastEntry >= lastRow) {
                    lastEntry = lastRow;
                }
                cursor += 1;
                if (cursor > lastEntry) {
                    cursor = lastEntry;
                    scrollStep = 1;
                    scrollDown = true;
                }
            }

            /* only lists that fill the window can scroll */
            if (scrollDown && lastEntry >= lastRow) {
                s32 maxScroll = entryCount - lastRow - 1;

                scroll += scrollStep;
                if (scroll > maxScroll) {
                    scroll = maxScroll;
                    if (wrap != 0) {
                        /* wrap around to the top of the list */
                        cursor = 0;
                        scroll = 0;
                    }
                }
            }
        }
    }

    u32 moved = 0;
    if (cursor != oldCursor || scroll != oldScroll) {
        if (!(mode & MENU_MUTE_CURSOR_SOUND)) {
            call_PlaySoundEffect_menu_adjustCursorOrValue_811F7F8(SOUND_MENU_CUR_MOVE, cursor);
        }
        moved = MENU_CHANGED;
    }

    menu->unk_20 = cursor;
    menu->unk_24 = scroll;

    MenuCursorResult result = {moved, paged, cursor, scroll, lastRow, wrap};
    return result;
}

/* menu_adjustCursorOrValue_811F7F8(r0 = keys, r1 = options, r2 = mode, r3 = menu offset,
 * r5 = menu base) -> r0 = moved, r1 = paged, r2 = cursor, r3 = scroll, r9, r12 */
Next menu_adjustCursorOrValue_811F7F8(void) {
    MenuCursorResult result = adjust_menu_cursor(R0, R1, R2, R3, G(u8, R5));
    R0 = result.moved;
    R1 = result.paged;
    R2 = result.cursor, R3 = result.scroll;
    R9 = result.lastRow, R12 = result.wrap;
    RETURN_TO_CALLER();
}

/* ── submenu_moveGridCursor ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

#define MENU_KEY_R_submenu_moveGridCursor             0x100u
#define MENU_KEY_L_submenu_moveGridCursor             0x200u
#define MENU_KEY_UP_submenu_moveGridCursor            0x040u
#define MENU_KEY_DOWN_submenu_moveGridCursor          0x080u
#define MENU_PAGE_STEP                                5u
#define PAGE_KEYS_DISABLED_BIT_submenu_moveGridCursor 0x80u
/* result when the cursor or the scroll position changed */
#define CURSOR_MOVED_RESULT_submenu_moveGridCursor 0xFFu

/* Scroll back by step, stopping at the top (signed compare, as the original's bgt). */
static u32 scroll_back(u32 scroll, u32 step) {
    if ((s32)scroll > (s32)step) {
        return scroll - step;
    }
    return 0;
}

/* Move the menu cursor and scroll position by the pressed keys, playing the
 * cursor sound if either changed. */
GridCursorMove move_grid_cursor(u32 keys, u32 window_rows, u32 wrap_enabled, SubMenu *base, u32 offset) {
    GridCursorMove out;
    /* offset is a byte offset that selects which list's count, cursor and scroll are used */
    SubMenu *list = (SubMenu *)((u8 *)base + offset);
    u32 visible_last = (window_rows & ~PAGE_KEYS_DISABLED_BIT_submenu_moveGridCursor) - 1;
    u32 item_last = list->EntryCount - 1;
    u32 cursor = list->CursorA;
    u32 scroll = list->CursorB;
    u32 old_cursor = cursor;
    u32 old_scroll = scroll;
    bool paging = (window_rows >> 7) == 0; /* bit 7 of the row count disables the L/R page keys */
    bool page_wanted = false;
    u32 page_step = 0;
    u32 page_last = item_last;
    bool moved;

    if (paging && (keys & MENU_KEY_L_submenu_moveGridCursor)) {
        /* L: page up */
        scroll = scroll_back(scroll, MENU_PAGE_STEP);
    } else if ((keys & MENU_KEY_UP_submenu_moveGridCursor) && cursor < 1) {
        /* Up at the top of the window: scroll up by 1, or wrap to the bottom */
        cursor = 0;
        if (wrap_enabled != 0 && scroll == 0) {
            cursor = visible_last;
            scroll = item_last - visible_last + 1;
        }
        scroll = scroll_back(scroll, 1);
    } else {
        if (keys & MENU_KEY_UP_submenu_moveGridCursor) {
            cursor -= 1;
        }

        if (paging && (keys & MENU_KEY_R_submenu_moveGridCursor)) {
            /* R: page down */
            page_wanted = true;
            page_step = MENU_PAGE_STEP;
        } else if (keys & MENU_KEY_DOWN_submenu_moveGridCursor) {
            page_last = ((s32)item_last < (s32)visible_last) ? item_last : visible_last;
            cursor += 1;
            if ((s32)cursor > (s32)page_last) {
                /* Past the last visible row: clamp and scroll down by 1 */
                cursor = page_last;
                page_wanted = true;
                page_step = 1;
            }
        }
    }

    if (page_wanted && (s32)page_last >= (s32)visible_last) {
        /* Only scroll when the list is longer than the window */
        u32 max_scroll = item_last - visible_last;
        u32 next_scroll = scroll + page_step;
        if ((s32)next_scroll <= (s32)max_scroll) {
            scroll = next_scroll;
        } else {
            scroll = max_scroll;
            if (wrap_enabled != 0) {
                cursor = 0;
                scroll = 0;
            }
        }
    }

    moved = (cursor != old_cursor) || (scroll != old_scroll);
    out.result = 0;
    if (moved) {
        play_sound_effect(SOUND_MENU_CUR_MOVE, cursor);
        out.result = CURSOR_MOVED_RESULT_submenu_moveGridCursor;
    }

    list->CursorA = cursor;
    list->CursorB = scroll;

    out.visible_last = visible_last;
    out.wrap_flag = wrap_enabled;
    out.base = base;
    return out;
}

Next submenu_moveGridCursor(void) {
    GridCursorMove out = move_grid_cursor(R0, R1, R2, G(SubMenu, R5), R3);
    R0 = out.result;
    R5 = (u32)(uintptr_t)out.base;
    R9 = out.visible_last;
    R12 = out.wrap_flag;
    RETURN_TO_CALLER();
}

/* ── menu_moveCursorLeftRight_811FA0C ── */
/* D-pad bits that step the cursor backwards / forwards in the shared body */
#define CURSOR_KEY_PREVIOUS 0x20 /* Left */
#define CURSOR_KEY_NEXT     0x10 /* Right */

/* Bit of the cursor flags that allows vertical movement; cleared for a
 * horizontal-only menu. */
enum {
    CURSOR_FLAG_VERTICAL_MOVE = 2,
};

/* Flags for the shared cursor mover: the caller's flags with vertical movement off. */
static u32 horizontal_only_cursor_flags(u32 flags) {
    return flags & ~CURSOR_FLAG_VERTICAL_MOVE;
}

/* The cursor mover's shared body (menu_moveCursor_811FA36 enters it in the original). */
CursorMove move_cursor(u32 keys, u32 count, u32 wrap, u32 index, u32 prevKeys, u32 nextKeys, u32 startIndex,
                       u32 options);

/* Left/Right cursor mover: Left steps back, Right steps forward. */
CursorMove move_cursor_left_right(u32 keys, u32 count, u32 flags, u32 index) {
    return move_cursor(keys, count, horizontal_only_cursor_flags(flags), index, CURSOR_KEY_PREVIOUS, CURSOR_KEY_NEXT,
                       index, flags);
}

/* menu_moveCursorLeftRight_811FA0C(r0 = keys, r1 = count, r2 = flags, r3 = index) -> r0 = new index */
Next menu_moveCursorLeftRight_811FA0C(void) {
    CursorMove r = move_cursor_left_right(R0, R1, R2, R3);
    R0 = r.index;
    R1 = r.item_count;
    R2 = r.wrap_or_sound;
    R3 = r.last_loaded;
    RETURN_TO_CALLER();
}

/* ── menu_moveCursorUpDown_811FA22 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CURSOR_KEY_UP = 0x40,
    CURSOR_KEY_DOWN = 0x80,
    CURSOR_NO_SOUND = 2 /* option bit: move silently (not part of the wrap setting) */
};

/* The cursor mover's stack frame; layout as this function uses it. */
typedef struct {
    u32 PrevKeys;
    u32 NextKeys;
    u32 StartIndex;
    u32 Options;
} CursorFrame;

/* Step a menu cursor back or forward according to the keys, wrapping around the
 * ends if `wrap` is non-zero (else stopping there). Plays the cursor sound when
 * the cursor moved, unless the options ask for silence. */
CursorMove move_cursor(u32 keys, u32 count, u32 wrap, u32 index, u32 prevKeys, u32 nextKeys, u32 startIndex,
                       u32 options) {
    CursorMove result;
    u32 cursor = index;
    u32 lastLoaded = prevKeys; /* the last key mask or starting index looked at */
    bool moved = false;

    if (keys & prevKeys) {
        cursor--;
        if ((s32)cursor >= 0) {
            moved = true;
        } else {
            /* past the first entry: go to the last one, or to the first if not wrapping */
            cursor = (wrap != 0) ? count - 1 : 0;
            lastLoaded = startIndex;
            moved = cursor != startIndex;
        }
    } else {
        lastLoaded = nextKeys;
        if (keys & nextKeys) {
            cursor++;
            if ((s32)cursor < (s32)count) {
                moved = true;
            } else if (wrap != 0) {
                cursor = 0;
                lastLoaded = startIndex;
                moved = cursor != startIndex;
            } else {
                cursor--; /* stay on the last entry */
            }
        }
    }

    result.index = cursor;
    result.item_count = count;
    result.wrap_or_sound = wrap;
    result.last_loaded = lastLoaded;

    if (moved) {
        result.item_count = CURSOR_NO_SOUND;
        if (!(options & CURSOR_NO_SOUND)) {
            play_sound_effect(SOUND_MENU_CUR_MOVE, wrap);
        }
    }
    return result;
}

/* Up/Down cursor mover: Up steps back, Down steps forward. */
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index) {
    return move_cursor(keys, count, options & ~CURSOR_NO_SOUND, index, CURSOR_KEY_UP, CURSOR_KEY_DOWN, index, options);
}

/* Shared body entered by the other cursor movers, with their key masks,
 * starting index and options already stored in their stack frame. */
static CursorMove move_cursor_with_frame(u32 keys, u32 count, u32 wrap, u32 index, const CursorFrame *frame) {
    u32 prevKeys = frame->PrevKeys;
    u32 nextKeys = frame->NextKeys;
    u32 startIndex = frame->StartIndex;
    u32 options = frame->Options;

    return move_cursor(keys, count, wrap, index, prevKeys, nextKeys, startIndex, options);
}

/* menu_moveCursorUpDown_811FA22(r0 = keys, r1 = count, r2 = options, r3 = index) -> r0 = new index */
Next menu_moveCursorUpDown_811FA22(void) {
    CursorMove r = move_cursor_up_down(R0, R1, R2, R3);
    R0 = r.index;
    R1 = r.item_count;
    R2 = r.wrap_or_sound;
    R3 = r.last_loaded;
    RETURN_TO_CALLER();
}

/* menu_moveCursor_811FA36(r0 = keys, r1 = count, r2 = wrap, r3 = index; frame at sp) -> r0 = new index */
Next menu_moveCursor_811FA36(void) {
    CursorMove r = move_cursor_with_frame(R0, R1, R2, R3, G(CursorFrame, SP));
    R0 = r.index;
    R1 = r.item_count;
    R2 = r.wrap_or_sound;
    R3 = r.last_loaded;
    SP += 0x10;
    RETURN_POP_FRAME(0xF0);
}

/* ── object_computeAndQueueOamEntry_811FA98 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    OAM_ATTR0_SHAPE_TALL = 0x8000 /* attr0 (low half of attr01): vertical sprite shape */
};

/* What was queued, or the inputs unchanged when nothing was. */

/* Queue one OAM entry for an object past the origin line. The sprite's offset scales
 * with numerator / (layer - origin). The queue layer and order are unpacked from
 * the packed word. */
ScaledOamEntry queue_scaled_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base,
                                      u32 numerator) {
    u32 ratio, scaledOffset, lowHalf, newAttr01, attr2, queueLayer, queueOrder;

    /* Skip when attr01 is negative (signed) or layer is not past the origin (signed). */
    if ((s32)attr01 < 0 || (s32)layer <= (s32)origin) {
        return (ScaledOamEntry){attr01, layer, scale};
    }

    ratio = bios_divide(numerator << 16, (layer - origin) << 4).quotient;
    scaledOffset = (ratio * scale) >> 12;

    lowHalf = attr01 & 0xFFFF;
    newAttr01 = (attr01 & ~0xFFFF) | (lowHalf + scaledOffset) | OAM_ATTR0_SHAPE_TALL;

    attr2 = attr2Base | ((packed >> 16) << 10);
    queueLayer = (packed & 0xFFFF) >> 8;
    queueOrder = packed & 0xFF;

    queue_sprite_oam_entry(newAttr01, attr2, queueLayer, queueOrder);
    return (ScaledOamEntry){newAttr01, queueLayer, queueOrder};
}

/* Returns the queued attr01, or attr01 unchanged if nothing was queued. */
u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base,
                                u32 numerator) {
    return queue_scaled_oam_entry(attr01, packed, layer, scale, origin, attr2Base, numerator).attr01;
}

/* object_computeAndQueueOamEntry_811FA98(r0 = attr01, r1 = packed, r2 = layer, r3 = scale,
 * r4 = origin, r6 = attr2Base, r7 = numerator) -> r2, r3 */
Next object_computeAndQueueOamEntry_811FA98(void) {
    ScaledOamEntry entry = queue_scaled_oam_entry(R0, R1, R2, R3, R4, R6, R7);
    R0 = entry.attr01;
    R2 = entry.layer;
    R3 = entry.order;
    RETURN_TO_CALLER();
}

/* ── battleObject_queueOamFromTableRow_811FAF4 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

#define ROW_BLINK_FLAG  0x80000000u /* row bit 31: flicker, hidden one frame in every four */
#define ROW_REPEAT_LAST 0xFFFF      /* table entry: hold the previous row */

enum {
    BLINK_PHASE_MASK = 3 /* frame counter bits: a blinking row hides when both are clear */
};

/* The following row number, plus the values the original leaves behind for its callers:
 * the queued OAM arguments when the row was drawn, else what it had worked out or was given. */

/* Queue the sprite for one row of a u16 tile table and return the following row number.
 *
 * coords:  OAM attributes 0/1, merged with extra_attr; negative means draw nothing
 * packed:  bits 0-7 list position, bits 8-15 layer, bits 16-31 palette bits for attribute 2
 * row:     table row, plus ROW_BLINK_FLAG
 * tiles:   the tile table; table_address is its address as the caller gave it
 *
 * If nothing is drawn, the current row is returned. */
RowDrawResult draw_table_row(u32 coords, u32 packed, u32 row, const u16 *tiles, u32 table_address, u32 extra_attr) {
    u32 palette = packed >> 16;
    u32 layer = (packed & 0xFFFF) >> 8;
    u32 position = packed & 0xFF;
    u32 current_row = row & ~ROW_BLINK_FLAG;
    s32 index;
    u32 tile, attr2;

    if ((s32)coords < 0) {
        return (RowDrawResult){current_row, layer, row, table_address};
    }

    if (row & ROW_BLINK_FLAG) {
        if ((*eToolkit.CurFramePtr & BLINK_PHASE_MASK) == 0) {
            return (RowDrawResult){current_row, BLINK_PHASE_MASK, row, table_address};
        }
    }

    index = current_row;
    tile = tiles[index];
    if (tile == ROW_REPEAT_LAST) {
        index--;
        tile = tiles[index];
    } else if (tile == 0) {
        /* end of the animation: wrap to the first row */
        tile = *(const u32 *)tiles;
        index = 0;
    }

    attr2 = tile | (palette << 10);
    queue_sprite_oam_entry(coords | extra_attr, attr2, layer, position);
    return (RowDrawResult){(index & ~ROW_BLINK_FLAG) + 1, attr2, layer, position};
}

/* Draw one table row for another routine; *leftover_r1 receives the attribute 2 value if the
 * sprite was queued, else the layer or the blink mask. */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1) {
    /* the callers pass the table address as a number */
    RowDrawResult drawn = draw_table_row(coords, packed, row, table, (uintptr_t)table, extra_attr);

    *leftover_r1 = drawn.attr2_left;
    return drawn.next_row;
}

/* battleObject_queueOamFromTableRow_811FAF4(r0 = coords, r1 = packed attributes, r2 = row,
 * r3 = tile table, r4 = extra attributes) -> r0 = next row */
Next battleObject_queueOamFromTableRow_811FAF4(void) {
    RowDrawResult drawn = draw_table_row(R0, R1, R2, G(const u16, R3), R3, R4);
    R0 = drawn.next_row;
    R2 = drawn.layer_left;
    R3 = drawn.order_left;
    RETURN_TO_CALLER();
}

/* ── submenu_ConfirmExitAndFade_811FB64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

enum {
    EXIT_SUBMENU_FADE_TYPE = 0xC, /* screen fade used when leaving a submenu */
    EXIT_SUBMENU_FADE_STEP = 0x10 /* how fast that fade advances */
};

/* submenu_ConfirmExitAndFade_811FB64: 0811FB64-0811FB78 THUMB
 * Stores the chosen menu entry, plays the exit-submenu sound, and starts the screen fade.
 * The caller's sound parameter is handed on unchanged to the sound effect call. */
void submenu_confirm_exit_and_fade(u8 selection, SubMenu *menu, u32 sound_param) {
    menu->JumpOffset01 = selection; /* remember the selection in the menu struct */
    call_PlaySoundEffect(SOUND_EXIT_SUBMENU, sound_param);
    call_SetScreenFade(EXIT_SUBMENU_FADE_TYPE, EXIT_SUBMENU_FADE_STEP);
}

/* Thin adapter: r0 = selection, r2 = sound parameter, r5 = menu struct pointer. */
Next submenu_ConfirmExitAndFade_811FB64(void) {
    submenu_confirm_exit_and_fade((u8)R0, G(SubMenu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── clearS2001c04Byte6_811FB78 ── */
/* The start of the S2001c04 work area, layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u8 unk_06;
} S2001c04ClearRecord;

/* Zero one byte of the game's S2001c04 work area. */
void clear_s2001c04_field_byte(void) {
    S2001c04ClearRecord *work = (S2001c04ClearRecord *)eToolkit.S2001c04_Ptr;
    work->unk_06 = 0;
}

/* clearS2001c04Byte6_811FB78() -> nothing (zeroes byte 6 of the S2001c04 block) */
Next clearS2001c04Byte6_811FB78(void) {
    clear_s2001c04_field_byte();
    RETURN_TO_CALLER();
}

/* ── getKeyedTableEntry_811FB84 ── */
/* getKeyedTableEntry_811FB84: look up an ID in one of five key tables and hand back the
 * pointer stored for it. tableIndex selects a (key list, slot-list table)
 * pair from two parallel tables of pointers; the key list is a series of
 * word-sized IDs terminated by 0xFFFFFFFF. When the key is found, the
 * pointer list at the same position is indexed by the slot number taken
 * from byte 6 of the toolkit's S2001c04 struct and that word is the
 * result. A key of 0xFFFFFFFF finds nothing and yields 0xFFFFFFFF.
 * The last ID read and the last list followed are handed back too, and the
 * four carried values pass through unchanged. */

#define KEY_LIST_END 0xFFFFFFFF
#define NO_ENTRY     0xFFFFFFFF

/* The toolkit's S2001c04 memory, layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u8 slot; /* which pointer of a key's slot list to return */
} KeyTableSettings;

KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 carriedFirst, u32 carriedSecond, u32 carriedThird,
                         u32 carriedFourth) {
    /* Initialized by position, in KeyLookup's member order: the result, the last ID,
     * the last list, then the four carried values. */
    KeyLookup out = {
        0, 0, 0, carriedFirst, carriedSecond, carriedThird, carriedFourth,
    };

    const u32 *keyList = off_811FBBC[tableIndex];
    const u32 *const *slotListTable = (const u32 *const *)off_811FBD4[tableIndex];

    u32 position = 0;
    u32 entry = keyList[position];

    for (;;) {
        if (entry == key) {
            /* Matched: use the slot chosen by the settings byte. */
            const u32 *slotList = slotListTable[position];
            const KeyTableSettings *settings = (const KeyTableSettings *)eToolkit.S2001c04_Ptr;
            out.value = slotList[settings->slot];
            out.lastKey = entry;
            out.slotList = (uintptr_t)slotList;
            return out;
        }
        position++;
        if (key == KEY_LIST_END) {
            /* The key is the terminator itself: no entry matches. */
            out.value = NO_ENTRY;
            out.lastKey = KEY_LIST_END;
            out.slotList = (uintptr_t)keyList;
            return out;
        }
        entry = keyList[position];
    }
}

Next getKeyedTableEntry_811FB84(void) {
    KeyLookup out = find_key_entry(R0, R1, R4, R5, R6, R7);
    R0 = out.value;
    R2 = out.lastKey, R3 = out.slotList;
    R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    RETURN_TO_CALLER();
}
