/*
 * battle/random_panels.c
 * Picks random panels that pass a filter.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_pickRandomAllianceFilteredPanel_8015C48 ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

enum { BATTLEFIELD_PANELS = 18 };

/* A panel in one byte: column in the low half, row in the high half. */
typedef union {
    struct {
        u8 Column : 3;
        u8 : 1;
        u8 Row : 4;
    };
    u8 packed;
} PanelByte;

/* Pick a random panel, other than the object's own, that passes the filter of its alliance. If
 * there is none, it is the object's own panel. */
PickedPanel_sub_8015C48 pickRandomPanel(BattleObject *object) {
    PanelByte panels[BATTLEFIELD_PANELS];
    const Rec_byte_8015C84 *filter = &byte_8015C84[object->Alliance]; /* required and forbidden flags */
    u32 count = get_other_panels_filtered(filter->unk_00, filter->unk_04, object, &panels->packed);
    if (count == 0) {
        return (PickedPanel_sub_8015C48){object->PanelX, object->PanelY, 0, 0, filter->unk_04};
    }
    BiosDivision random = bios_divide(step_positive_rng().value, count);
    PanelByte picked = panels[random.remainder];
    return (PickedPanel_sub_8015C48){picked.Column, picked.Row, picked.Column, 0, random.magnitude};
}

/* battle_pickRandomAllianceFilteredPanel_8015C48(r5 = battle object) -> r0 = panel X, r1 = panel Y, r3, flags */
Next battle_pickRandomAllianceFilteredPanel_8015C48(void) {
    PickedPanel_sub_8015C48 picked = pickRandomPanel(G(BattleObject, R5));
    R0 = picked.x;
    R1 = picked.y;
    R3 = picked.third_left;
    SET_FLAGS_ADD(picked.flagsLhs, picked.flagsRhs);
    RETURN_TO_CALLER();
}

/* ── sub_8015C94 ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

/* sub_8015C94: 08015C94-08015CC0 THUMB, bn6f asm00_2.s:16701
 *
 * Picks a panel for a battle object. If there are other panels that pass the
 * attribute filter, one is chosen at random. Otherwise the object's own panel
 * is returned.
 */

enum {
    PANEL_LIST_SIZE_sub_8015C94 = 0x18, /* bytes reserved for the candidate list */
    PANEL_X_MASK = 0x7                  /* panel entry: low bits are X, high nibble is Y */
};

PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj) {
    u8 panel_list[PANEL_LIST_SIZE_sub_8015C94];
    u32 count = get_other_panels_filtered(required, forbidden, obj, panel_list);

    PanelPick_sub_8015C94 pick;
    if (count == 0) {
        /* No other panel to pick: stay on the object's own panel. */
        pick.panel_x = obj->PanelX;
        pick.panel_y = obj->PanelY;
        pick.seed_or_required = required;
        pick.quotient_or_forbidden = forbidden;
        pick.flag_value = 0;
    } else {
        /* The RNG value and the count are both non-negative. */
        PositiveRngResult rng = step_positive_rng();
        u32 entry = panel_list[rng.value % count];
        pick.panel_x = entry & PANEL_X_MASK;
        pick.panel_y = entry >> 4;
        pick.seed_or_required = rng.seed_shl1;
        pick.quotient_or_forbidden = rng.value / count;
        pick.flag_value = pick.panel_x;
    }
    return pick;
}

Next sub_8015C94(void) {
    PanelPick_sub_8015C94 pick = pick_random_other_panel_sub_8015C94(R2, R3, G(BattleObject, R5));
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    R3 = pick.quotient_or_forbidden;
    SET_FLAGS_ADD(pick.flag_value, 0); /* C and V end up clear on both paths */
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelAlongRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_object_getAllianceDirection_battle_pickRandomPanelAlongRow(u32 alliance) {
    u32 result = alliance_direction_offset(alliance);
    return 0u - result;
}

u32 get_panel_parameters(u32 object, u32 extra);

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_battle_pickRandomPanelAlongRow(u32 object, u32 aux, u32 wanted_set,
                                                                                  u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 valid;
    u32 row;
} call_object_isValidPanel_result;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result call_object_isValidPanel(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result){result.valid, result.row};
}

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_battle_pickRandomPanelAlongRow(void) {
    return step_positive_rng().value;
}

enum { ROW_CANDIDATE_MAX = 8, PACKED_PANEL_COLUMN_MASK = 0x07 };

/* Scan against the object's facing direction. Collect matching panels once
 * the requested number of owned panels has been reached, stopping at the
 * next owned panel or the edge of the field. */
PickedPanel pick_random_panel_along_row(u32 startX, u32 y, u32 requiredFlags, u32 forbiddenFlags, s32 ownedToSkip,
                                        BattleObject *obj) {
    u8 candidates[ROW_CANDIDATE_MAX];
    u32 candidateCount = 0;
    s32 ownedCount = 0;
    PickedPanel result;

    u32 step = 0u - call_object_getAllianceDirection_battle_pickRandomPanelAlongRow(obj->Alliance);
    u32 x = startX + step;
    u32 ownerMask = byte_8015D78[obj->Alliance];

    for (;;) {
        u32 panelFlags = get_panel_parameters(x, y);
        if (panelFlags & ownerMask) {
            ownedCount++;
            if (ownedCount > ownedToSkip) {
                result.y = ownedToSkip;
                break;
            }
        }

        if (ownedCount == ownedToSkip) {
            if (call_object_checkPanelParameters_battle_pickRandomPanelAlongRow(x, y, requiredFlags, forbiddenFlags)) {
                candidates[candidateCount++] = x | (y << 4);
            }
        }

        x += step;
        call_object_isValidPanel_result nextPanel = call_object_isValidPanel(x, y);
        if (!nextPanel.valid) {
            result.y = nextPanel.row;
            break;
        }
    }

    result.x = candidateCount;
    if (candidateCount != 0) {
        u32 rng = call_GetPositiveSignedRNG_battle_pickRandomPanelAlongRow();
        u32 panel = candidates[(s32)rng % (s32)candidateCount];
        result.x = panel & PACKED_PANEL_COLUMN_MASK;
        result.y = panel >> 4;
    }
    return result;
}

/* battle_pickRandomPanelAlongRow(r0 = X, r1 = Y, r2 = required panel flags,
 * r3 = forbidden panel flags, r4 = owned panels to skip, r5 = battle object)
 * -> r0 = X, r1 = Y */
Next battle_pickRandomPanelAlongRow(void) {
    PickedPanel picked = pick_random_panel_along_row(R0, R1, R2, R3, (s32)R4, G(BattleObject, R5));
    R0 = picked.x;
    R1 = picked.y;
    RETURN_TO_CALLER();
}

/* ── panelFlagCheck_8015D80 ── */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PositiveRngResult step_positive_rng(void);

/* panelFlagCheck_8015D80 (bn6f 0x08015D80): walk a table of (dx, dy) signed byte
 * pairs ending at a terminator. Each offset is scaled by the enemy's direction (dx only),
 * added to the panel position, and kept if the panel check accepts it.
 * One accepted entry is picked at random with the RNG modulo the count; its
 * low 3 bits become the result, with the high nibble as y.
 *
 * Notes:
 *   - When no entry is accepted, no random number is drawn: the result is 0 and
 *     what the last panel check left behind stays in place.
 *   - Flags: the empty case gives N0 Z1 C1 V0 (from the loop's final compare),
 *     and the picked case gives N0 Z(bits==0) C0, with V as the RNG step left it.
 *   - The packed-entry buffer mirrors the 24 bytes the original keeps below its
 *     locals; tables longer than that are not supported. */

enum {
    PANEL_TABLE_END = 0x7F,     /* terminator of the relative panel table */
    PANEL_TABLE_ENTRY_SIZE = 2, /* one (dx, dy) pair of signed bytes */
    MAX_PACKED_ENTRIES = 24,    /* size of the accepted-panel buffer */
    PACKED_BITS_MASK = 7        /* low bits of the picked entry returned as the result */
};

/* seed_sign is set by the last of these calls: check_panel_flags, step_positive_rng; it stays as it is when there is none. */
PanelDraw draw_flagged_panel_with_seed_sign(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                            BattleObject *enemy_object, u32 *seed_sign) {
    PanelDraw draw;
    u32 direction = get_alliance_direction_object_getEnemyDirection(enemy_object).direction;
    u8 packed[MAX_PACKED_ENTRIES];
    u32 count = 0;
    u32 check_aux = 0; /* second result of the latest panel check */
    bool checked_any = false;

    for (const s8 *entry = table; entry[0] != PANEL_TABLE_END; entry += PANEL_TABLE_ENTRY_SIZE) {
        s32 dx = entry[0]; /* relative x offset */
        s32 dy = entry[1]; /* relative y offset */
        u32 x = dx * direction + panel_x;
        u32 y = dy + panel_y;
        PanelCheckResult_object_checkPanelParameters check =
            test_panel_with_checked_index(x, y, arg2, arg3, seed_sign).check;

        check_aux = check.panel_aux;
        checked_any = true;
        if (check.result != 0) {
            packed[count++] = x | (y << 4);
        }
    }

    if (count == 0) {
        /* Nothing accepted: result 0. */
        draw.panel.resultBits = 0;
        draw.panel.pickedY = check_aux;
        draw.panel.quotient = 0;
        draw.panel.keepMask = 0;
        draw.panel.flagA = ~0u; /* -1 + 1: N0 Z1 C1 V0 */
        draw.panel.flagB = 1;
        draw.second_value = check_aux;
        draw.second_mask = 0;
        if (checked_any) {
            draw.second_mask = ~0u;
        }
        draw.seed_shl1 = 0;
        draw.overflow = false;
        return draw;
    }

    /* Pick one accepted entry: index = random % count. */
    PositiveRngResult roll = step_positive_rng();
    *seed_sign = roll.seed_sign;
    u8 picked = packed[roll.value % count];
    u32 sum = roll.flag_lhs + roll.flag_rhs;

    draw.panel.resultBits = picked & PACKED_BITS_MASK;
    draw.panel.pickedY = picked >> 4;
    draw.panel.quotient = roll.value / count; /* the roll is never negative */
    draw.panel.keepMask = ~0u;
    draw.panel.flagA = draw.panel.resultBits; /* bits + 0: N0 Z(bits==0) C0 */
    draw.panel.flagB = 0;
    draw.second_value = draw.panel.pickedY;
    draw.second_mask = ~0u;
    draw.seed_shl1 = roll.seed_shl1;
    draw.overflow = ((~(roll.flag_lhs ^ roll.flag_rhs) & (roll.flag_lhs ^ sum)) >> 31) != 0;
    return draw;
}

/* The same for callers that do not need seed_sign. */
PanelDraw draw_flagged_panel(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                             BattleObject *enemy_object) {
    u32 seed_sign = 0;
    return draw_flagged_panel_with_seed_sign(panel_x, panel_y, arg2, arg3, table, enemy_object, &seed_sign);
}

PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object) {
    u32 seed_sign = 0;
    return draw_flagged_panel_with_seed_sign(panel_x, panel_y, arg2, arg3, table, enemy_object, &seed_sign).panel;
}

/* panelFlagCheck_8015D80(panel x, panel y, arg2, arg3, table, enemy object) -> result bits */
Next panelFlagCheck_8015D80(void) {
    PanelDraw draw = draw_flagged_panel_with_seed_sign(R0, R1, R2, R3, G(s8, R4), G(BattleObject, R5), &R3);

    R0 = draw.panel.resultBits;
    R1 = (draw.second_value & draw.second_mask) | (R1 & ~draw.second_mask);
    R3 = (draw.panel.quotient & draw.panel.keepMask) | (R3 & ~draw.panel.keepMask);
    cpu.v = draw.overflow;
    RETURN_TO_CALLER();
}

/* ── object_pickRandomMatchingPanel ── */
/*
 * object_pickRandomMatchingPanel: Scans a 0x7F-terminated list of (x,y) panel coordinates, keeps the ones whose
 * panel flags match two masks, and returns one of them chosen at random.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08015DF0-08015E46
 * THUMB, bn6f asm00_2.s:17411). Contract: inputs r2 r3 r4 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_pickRandomMatchingPanel_typed) */
static Next L_object_pickRandomMatchingPanel(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 08015DF0: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08015DF2: sub sp, sp, #0x38 */
    SP = SP - 0x38;
    /* 08015DF4: str r2, [sp,#0x24] */
    ST32(SP + 0x24, r2);
    /* 08015DF6: str r3, [sp,#0x28] */
    ST32(SP + 0x28, r3);
    /* 08015DF8: mov r0, #0 */
    r0 = 0;
    /* 08015DFA: str r0, [sp,#0x2c] */
    ST32(SP + 0x2C, r0);
L_08015DFC:;
    /* 08015DFC: ldrb r0, [r4] */
    r0 = LD8(r4);
    /* 08015DFE: cmp r0, #0x7f */
    if (r0 == 0x7F) {
        goto L_08015E2A;
    }
    /* 08015E00: beq loc_8015E2A */
    /* 08015E02: ldrb r1, [r4,#1] */
    r1 = LD8(r4 + 1);
    /* 08015E04: str r0, [sp,#0x30] */
    ST32(SP + 0x30, r0);
    /* 08015E06: str r1, [sp,#0x34] */
    ST32(SP + 0x34, r1);
    /* 08015E08: ldr r2, [sp,#0x24] */
    r2 = LD32(SP + 0x24);
    /* 08015E0A: ldr r3, [sp,#0x28] */
    r3 = LD32(SP + 0x28);
    /* 08015E0C: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        LR = (u32)0x8015E10 | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x8015E10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8015E10);
    }
    /* 08015E10: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08015E26;
    }
    /* 08015E12: beq loc_8015E26 */
    /* 08015E14: ldr r0, [sp,#0x30] */
    r0 = LD32(SP + 0x30);
    /* 08015E16: ldr r1, [sp,#0x34] */
    r1 = LD32(SP + 0x34);
    /* 08015E18: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 08015E1A: orr r0, r1 */
    r0 = r0 | r1;
    /* 08015E1C: ldr r1, [sp,#0x2c] */
    r1 = LD32(SP + 0x2C);
    /* 08015E1E: add r2, sp, #0 */
    r2 = SP;
    /* 08015E20: strb r0, [r2,r1] */
    ST8(r2 + r1, r0);
    /* 08015E22: add r1, #1 */
    r1 = r1 + 1;
    /* 08015E24: str r1, [sp,#0x2c] */
    ST32(SP + 0x2C, r1);
L_08015E26:;
    /* 08015E26: add r4, #2 */
    r4 = r4 + 2;
    /* 08015E28: b loc_8015DFC */
    goto L_08015DFC;
L_08015E2A:;
    /* 08015E2A: ldr r0, [sp,#0x2c] */
    r0 = LD32(SP + 0x2C);
    /* 08015E2C: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08015E42;
    }
    /* 08015E2E: beq loc_8015E42 */
    /* 08015E30: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4) LR = (u32)0x8015E34 | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x8015E34);
        SYNC_CHECK(0x8015E34, R4);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8015E34);
    }
    /* 08015E34: ldr r1, [sp,#0x2c] */
    r1 = LD32(SP + 0x2C);
    /* 08015E36: svc 6 */
    SWI(6);
    /* 08015E38: add r0, sp, #0 */
    r0 = SP;
    /* 08015E3A: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 08015E3C: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 08015E3E: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 08015E40: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
L_08015E42:;
    /* 08015E42: add sp, sp, #0x38 */
    SP = SP + 0x38;
    /* 08015E44: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, and LR is kept as GUEST_CALL keeps it
 */
static void object_pickRandomMatchingPanel_typed(u32 required_flags_mask, u32 forbidden_flags_mask, u32 ptr) {
    R2 = required_flags_mask;
    R3 = forbidden_flags_mask;
    R4 = ptr;
    u32 return_address = LR;
    run(L_object_pickRandomMatchingPanel);
    LR = return_address;
}

/*
 * object_pickRandomMatchingPanel(r2 = required_flags_mask, r3 = forbidden_flags_mask, r4 = ptr) -> nothing. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_pickRandomMatchingPanel(void) {
    object_pickRandomMatchingPanel_typed(R2, R3, R4);
    return DONE;
}

/* ── GetRandomRelativePanelFiltered ── */
RelativePanelResult pick_random_relative_panel(u32 panel_x, u32 panel_y, u32 set_params, u32 clear_params,
                                               const s8 *offsets, u32 alliance, u32 *last_word);

/* Pick a random panel relative to the given one. The caller names a list of candidate panel
 * offsets by its index in PanelOffsetListsPointerTable. */
RandomPanelPick pick_random_panel_from_offset_list(u32 panel_x, u32 panel_y, u32 required_flags, u32 forbidden_flags,
                                                   u32 list_index, u32 direction) {
    u32 last_word = forbidden_flags;
    RelativePanelResult picked =
        pick_random_relative_panel(panel_x, panel_y, required_flags, forbidden_flags,
                                   PanelOffsetListsPointerTable[list_index], direction, &last_word);
    return (RandomPanelPick){picked.panel_x, picked.panel_y, (last_word & picked.last_check_mask) | picked.abs_quotient,
                             picked.match_count};
}

/* GetRandomRelativePanelFiltered(r0 = panel x, r1 = panel y, r2 = set flags, r3 = clear flags, r4 = offset list,
 * r6 = alliance) -> r0, r1 = panel, r2 = matches, r3, flags */
Next GetRandomRelativePanelFiltered(void) {
    RelativePanelResult picked = pick_random_relative_panel(R0, R1, R2, R3, PanelOffsetListsPointerTable[R4], R6, &R3);
    R0 = picked.panel_x;
    R1 = picked.panel_y;
    R2 = picked.match_count;
    R3 = (R3 & picked.last_check_mask) | picked.abs_quotient;
    SET_FLAGS_ADD(picked.match_count, 0);
    RETURN_TO_CALLER();
}

/* ── _GetRandomRelativePanelFiltered ── */
u32 alliance_direction_offset(u32 alliance);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PositiveRngResult step_positive_rng(void);

enum {
    RELATIVE_PANEL_LIST_END = 0x7F,
    RELATIVE_PANEL_ENTRY_BYTES = 2, /* a list entry: dx and dy as signed bytes */
    MATCH_SLOTS = 28,
    PACKED_PANEL_X_MASK = 7, /* a matching panel: x in the low bits, y in the high nibble */
    PACKED_PANEL_Y_SHIFT = 4,
    KEEP_ALL_BITS = -1
};

/* Check every panel in the list of offsets from (panel_x, panel_y), mirrored to the alliance's facing direction,
 * and pick one of the matching panels at random.
 * last_word is set by the last of these calls: test_panel_with_checked_index, step_positive_rng. */
RelativePanelResult pick_random_relative_panel(u32 panel_x, u32 panel_y, u32 set_params, u32 clear_params,
                                               const s8 *offsets, u32 alliance, u32 *last_word) {
    u8 matches[MATCH_SLOTS];
    u32 match_count = 0;
    u32 left_y = panel_y; /* the last panel check's second result, returned when nothing matched */
    u32 direction = 0u - alliance_direction_offset(alliance); /* +1 or -1 */

    for (; offsets[0] != RELATIVE_PANEL_LIST_END; offsets += RELATIVE_PANEL_ENTRY_BYTES) {
        u32 x = panel_x + offsets[0] * direction;
        u32 y = panel_y + offsets[1];
        PanelCheckResult_object_checkPanelParameters check =
            test_panel_with_checked_index(x, y, set_params, clear_params, last_word).check;

        left_y = check.panel_aux;
        if (check.result != 0) {
            matches[match_count] = (y << PACKED_PANEL_Y_SHIFT) | x;
            match_count++;
        }
    }

    if (match_count == 0) {
        return (RelativePanelResult){0, left_y, 0, KEEP_ALL_BITS, 0};
    }

    PositiveRngResult rng = step_positive_rng();
    *last_word = rng.seed_sign;
    s32 quotient = (s32)rng.value / (s32)match_count;
    u32 packed = matches[(s32)rng.value % (s32)match_count];
    return (RelativePanelResult){packed & PACKED_PANEL_X_MASK, packed >> PACKED_PANEL_Y_SHIFT, match_count, 0,
                                 quotient < 0 ? -quotient : quotient};
}

/* _GetRandomRelativePanelFiltered(r0 = panel x, r1 = panel y, r2 = set params, r3 = clear params, r4 = list, r6 = alliance)
 * -> r0 = panel x or 0, r1 = panel y, r2, r3, Z = nothing matched */
Next _GetRandomRelativePanelFiltered(void) {
    RelativePanelResult res = pick_random_relative_panel(R0, R1, R2, R3, G(const s8, R4), R6, &R3);
    R0 = res.panel_x;
    R1 = res.panel_y;
    R2 = res.match_count;
    R3 = (R3 & res.last_check_mask) | res.abs_quotient;
    SET_FLAGS_ADD(res.match_count, 0);
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelInNearestColumn ── */
/*
 * ai_pickRandomPanelInNearestColumn: Battle AI helper: collects all matching panels except the object's own,
 * finds the column nearest to the object, then returns a randomly chosen row in that column.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08015EC6-08016004 THUMB, bn6f asm00_2.s:17554). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_pickRandomPanelInNearestColumn_typed) */
static Next L_ai_pickRandomPanelInNearestColumn(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08015EC6: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 08015EC8: sub sp, sp, #0x10 */
    SP = SP - 0x10;
    /* 08015ECA: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 08015ECC: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 08015ECE: ldr r1, off_8015F30 // =byte_8015F38 */
    r1 = A_byte_8015F38;
    /* 08015ED0: ldr r2, [r1,r0] */
    r2 = LD32(r1 + r0);
    /* 08015ED2: mov r3, #0 */
    r3 = 0;
    /* 08015ED4: add r7, sp, #0 */
    r7 = SP;
    /* 08015ED6: bl object_getPanelsExceptCurrentFiltered */
    {
        R2 = r2;
        R3 = r3;
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x8015EDA | 1u;
        CALL_LEAF(object_getPanelsExceptCurrentFiltered, 0x8015EDA);
        SYNC_CHECK(0x8015EDA, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8015EDA);
    }
    /* 08015EDA: mov r4, r0 */
    {
        u32 a = r0, b = 0;
        r4 = a + b;
        if ((u32)(a + b) == 0) {
            goto L_08015F2A;
        }
    }
    /* 08015EDC: beq loc_8015F2A */
    /* 08015EDE: mov r6, #6 */
    r6 = 6;
    /* 08015EE0: add r7, sp, #0 */
    r7 = SP;
L_08015EE2:;
    /* 08015EE2: ldrb r0, [r7] */
    r0 = LD8(r7);
    /* 08015EE4: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 08015EE6: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 08015EE8: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
    /* 08015EEA: ldrb r0, [r5,#0x13] */
    r0 = LD8(r5 + 0x13);
    /* 08015EEC: sub r0, r0, r1 */
    r0 = r0 - r1;
    /* 08015EEE: cmp r0, #0 */
    if ((s32)r0 >= (s32)0) {
        goto L_08015EF4;
    }
    /* 08015EF0: bge loc_8015EF4 */
    /* 08015EF2: neg r0, r0 */
    r0 = 0 - r0;
L_08015EF4:;
    /* 08015EF4: cmp r0, r6 */
    if ((s32)r0 >= (s32)r6) {
        goto L_08015EFC;
    }
    /* 08015EF6: bge loc_8015EFC */
    /* 08015EF8: mov r6, r0 */
    r6 = r0;
    /* 08015EFA: str r1, [sp,#4] */
    ST32(SP + 4, r1);
L_08015EFC:;
    /* 08015EFC: sub r4, #1 */
    {
        u32 a = r4, b = 1;
        r4 = a - b;
        if ((s32)a > (s32)b) {
            goto L_08015EE2;
        }
    }
    /* 08015EFE: bgt loc_8015EE2 */
    /* 08015F00: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 08015F02: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 08015F04: ldr r1, off_8015F34 // =byte_8015F40 */
    r1 = A_byte_8015F40;
    /* 08015F06: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 08015F08: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 08015F0A: ldr r3, [r1,#4] */
    r3 = LD32(r1 + 4);
    /* 08015F0C: ldr r0, [sp,#4] */
    r0 = LD32(SP + 4);
    /* 08015F0E: add r7, sp, #0 */
    r7 = SP;
    /* 08015F10: bl object_getPanelsInRowFiltered */
    {
        R0 = r0;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x8015F14 | 1u;
        CALL_LEAF(object_getPanelsInRowFiltered, 0x8015F14);
        SYNC_CHECK(0x8015F14, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8015F14);
    }
    /* 08015F14: mov r4, r0 */
    {
        u32 a = r0, b = 0;
        r4 = a + b;
        if ((u32)(a + b) == 0) {
            goto L_08015F2A;
        }
    }
    /* 08015F16: beq loc_8015F2A */
    /* 08015F18: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8015F1C | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x8015F1C);
        SYNC_CHECK(0x8015F1C, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8015F1C);
    }
    /* 08015F1C: mov r1, r4 */
    r1 = r4;
    /* 08015F1E: svc 6 */
    SWI(6);
    /* 08015F20: add r0, sp, #0 */
    r0 = SP;
    /* 08015F22: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 08015F24: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 08015F26: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 08015F28: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
L_08015F2A:;
    /* 08015F2A: add sp, sp, #0x10 */
    SP = SP + 0x10;
    /* 08015F2C: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void ai_pickRandomPanelInNearestColumn_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_ai_pickRandomPanelInNearestColumn);
    LR = return_address;
}

/*
 * ai_pickRandomPanelInNearestColumn(r5 = battle_object) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next ai_pickRandomPanelInNearestColumn(void) {
    ai_pickRandomPanelInNearestColumn_typed(R5);
    return DONE;
}

/* ── battle_pickRandomOpposingPanel_8016004 ── */
PanelList collect_object_panels(u32 list, u8 *out);
PositiveRngResult step_positive_rng(void);

enum {
    PANEL_LIST_SIZE = 24,
    PANEL_COLUMN_MASK = 7, /* a packed panel: column in the low bits, row in the high nibble */
    PANEL_ROW_SHIFT = 4
};

/* Pick a random panel among those that the other side's objects stand on. Without one, x is 0, y and side are what the list
 * builder left behind, and notPast is notPastIn. */
RandomPanel pick_random_opposing_panel(BattleObject *object, u32 notPastIn) {
    u8 panels[PANEL_LIST_SIZE];
    PanelList list = collect_object_panels(object->Alliance ^ 1, panels);

    if (list.count == 0) {
        return (RandomPanel){0, list.slotsSeen, list.lastPanelY, notPastIn};
    }

    u32 panel = panels[(s32)step_positive_rng().value % (s32)list.count];
    u32 x = panel & PANEL_COLUMN_MASK;
    bool notPast = object->PanelX >= x;
    return (RandomPanel){x, panel >> PANEL_ROW_SHIFT, object->Alliance ^ notPast, notPast};
}

/* battle_pickRandomOpposingPanel_8016004(r5 = battle object) -> r0 = panel x (0 if none), r1 = panel y, r2, r3 */
Next battle_pickRandomOpposingPanel_8016004(void) {
    RandomPanel panel = pick_random_opposing_panel(G(BattleObject, R5), R3);
    R0 = panel.x;
    R1 = panel.y;
    R2 = panel.side;
    R3 = panel.notPast;
    RETURN_TO_CALLER();
}

/* ── battle_scanForwardForFlaggedPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_scanForwardForFlaggedPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 row;
    bool z;
} call_object_isValidPanel_result_battle_scanForwardForFlaggedPanel;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_battle_scanForwardForFlaggedPanel
call_object_isValidPanel_battle_scanForwardForFlaggedPanel(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_battle_scanForwardForFlaggedPanel){result.row, result.valid == 0};
}

PanelQuery query_panel(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_scanForwardForFlaggedPanel(
    u32 object, u32 extra, u32 *object_get_panel_data_offset_address, u32 *checked_index) {
    *object_get_panel_data_offset_address = A__object_getPanelDataOffset + 1;
    PanelQuery panel_query = query_panel(object, extra);
    *checked_index = panel_query.checkedIndex;
    return panel_query.lookup.flags;
}

enum {
    COLUMN_CHECK_ROW = 2, /* a row that is on the field, so only the column is tested */
    PROBES_PER_COLUMN = 3 /* panels probed in each column, per object row */
};

/* Result of the forward scan. The last two values are only meaningful when a panel was found. */

/* Walks forward from the object's front panel one column at a time, stopping at the
 * edge of the field. In each column it probes three panels, in the order the table
 * gives for the object's row, and reports the first one whose parameters carry the
 * alliance's flag bit.
 * object_get_panel_data_offset_address is set from the last find_panel_parameters call; it stays as it is when there is none.
 * checked_index is set from the last find_panel_parameters call; it stays as it is when there is none. */
FlaggedPanelAhead find_flagged_panel_ahead(BattleObject *obj, u32 *object_get_panel_data_offset_address,
                                           u32 *checked_index) {
    FlaggedPanelAhead out = {0};
    u32 front = call_object_getFrontDirection_battle_scanForwardForFlaggedPanel(obj);
    u32 column = front + obj->PanelX;
    u32 alliance = obj->Alliance;
    u32 flag_mask = byte_8016290[alliance];
    s32 first_probe = (obj->PanelY - 1) * PROBES_PER_COLUMN;

    for (;;) {
        call_object_isValidPanel_result_battle_scanForwardForFlaggedPanel column_check =
            call_object_isValidPanel_battle_scanForwardForFlaggedPanel(column, COLUMN_CHECK_ROW);
        if (column_check.z) { /* column is off the field: nothing flagged */
            out.column = 0;
            out.row = column_check.row;
            out.found = false;
            return out;
        }

        for (s32 probe = 0; probe < PROBES_PER_COLUMN; probe++) {
            u32 row = byte_8016298[first_probe + probe];
            u32 panel_flags = call_object_getPanelParameters_battle_scanForwardForFlaggedPanel(
                column, row, object_get_panel_data_offset_address, checked_index);
            if (panel_flags & flag_mask) {
                /* Flagged panel found. Its side of the object is a signed compare of
                 * the object's column against the panel's. */
                out.column = column;
                out.row = row;
                out.not_right_of_object = (obj->PanelX >= (s32)column) ? 1 : 0;
                out.side_by_alliance = alliance ^ out.not_right_of_object;
                out.found = true;
                return out;
            }
        }

        column += front; /* next column ahead */
    }
}

/* Thin adapter. When nothing is flagged, r2 and r3 keep the callee's leftover values:
 * keep is all ones in that case, so the masks below leave the guest registers alone. */
Next battle_scanForwardForFlaggedPanel(void) {
    FlaggedPanelAhead panel = find_flagged_panel_ahead(G(BattleObject, R5), &R2, &R3);
    u32 keep = 0u - (u32)!panel.found;
    R0 = panel.column;
    R1 = panel.row;
    R2 = (R2 & keep) | (panel.side_by_alliance & ~keep);
    R3 = (R3 & keep) | (panel.not_right_of_object & ~keep);
    RETURN_TO_CALLER();
}

/* ── battle_listObjectPanels_801632C ── */
enum { OBJECT_LIST_SLOTS = 4 };

/* Write the packed panel position (x | y << 4) of every object present in one of
 * the battle state's 4-slot object lists to `out`, with no gaps.
 * `list` selects the list through the offset table at byte_801636C. */
PanelList collect_object_panels(u32 list, u8 *out) {
    BattleState *battleState = eToolkit.BattleStatePtr;
    BattleObject **objectList = (BattleObject **)((u8 *)battleState + byte_801636C[list]);
    PanelList result;
    u32 slot;

    result.count = 0;
    /* with no object in the list, this stays the offset table's address */
    result.lastPanelY = A_byte_801636C;

    for (slot = 0; slot < OBJECT_LIST_SLOTS; slot++) {
        BattleObject *object = objectList[slot];
        u32 panelX, panelY;

        if (object == NULL) {
            continue;
        }

        panelX = object->PanelX;
        panelY = object->PanelY;
        out[result.count] = panelX | (panelY << 4);
        result.count++;
        result.lastPanelY = panelY;
    }

    result.slotsSeen = slot;
    return result;
}

/* battle_listObjectPanels_801632C(r0 = list index, r7 = output buffer, r10 = toolkit) -> r0 = count */
Next battle_listObjectPanels_801632C(void) {
    PanelList panels = collect_object_panels(R0, G(u8, R7));
    R0 = panels.count;
    R1 = panels.slotsSeen;
    R2 = panels.lastPanelY;
    RETURN_TO_CALLER();
}
