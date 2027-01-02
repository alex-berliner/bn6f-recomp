/*
 * battle/object_attack_basics.c
 * Common start, damage and movement steps of battle objects, and how an attack begins and ends.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── nullsub_43 ── */
/* nullsub_43 (0x080114D4): a no-op that returns to its caller.
 * The words that follow it (0x104, 0x108, ...) are a data table, not code,
 * so this port does not reproduce them. Referenced by address elsewhere. */

/* Does nothing. */
void nullsub_43_body(void) {
}

/* nullsub_43(lr = return address) -> (none) */
Next nullsub_43(void) {
    nullsub_43_body();
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_8011504 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    BATTLE_SPRITE_LOAD_FLAGS = 0x80 /* sprite flags a battle object's sprite is loaded with */
};

/* Load a battle object's sprite, set its shadow and animation, then give it collision data.
 * packed_anim, bytes:      [0] sprite index, [1] sprite bank, [2] animation, [3] shadow flag
 * packed_collision, bytes: [1] hit modifier, [2] target collision type, [3] own collision type */
SpriteCollisionInit init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(u32 packed_anim,
                                                                                          u32 packed_collision,
                                                                                          BattleObject *object) {
    u32 sprite_index = packed_anim & 0xFF;
    u32 sprite_bank = (packed_anim >> 8) & 0xFF;
    u32 anim = (packed_anim >> 16) & 0xFF;
    u32 has_shadow = packed_anim >> 24;
    ObjectHeader *header = (ObjectHeader *)object;

    load_object_sprite_sprite_load(BATTLE_SPRITE_LOAD_FLAGS, sprite_bank, sprite_index, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    if (has_shadow != 0) {
        set_sprite_shadow_flags(header);
    } else {
        set_sprite_no_shadow(header);
    }

    /* Current animation is set; the animation copy is reset to 0xFF (no animation). */
    object->CurAnim = anim;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    /* Create the collision data. Without it, the init stops and reports failure. */
    CollisionAlloc collision = create_collision_data(object);
    if (collision.data == NULL) {
        return (SpriteCollisionInit){0, collision};
    }

    u32 own_type = packed_collision >> 24;
    u32 target_type = (packed_collision >> 16) & 0xFF;
    u32 hit_modifier = (packed_collision >> 8) & 0xFF;
    u32 frozen_self_flags = target_type;
    setup_collision_data_reporting_frozen_flags(collision.data, object, object, own_type, target_type, hit_modifier,
                                                &frozen_self_flags);

    /* Apply the object's current flip to its sprite. */
    ObjectFlip facing = read_object_flip(object);
    SpriteFlipResult sprite_flip = set_sprite_flip_sprite_setFlip(facing.flipped, (uintptr_t)object);

    /* The new sprite frame is what is left behind for the caller after a successful init. */
    CollisionAlloc after_flip = {collision.data, sprite_flip.frame};
    return (SpriteCollisionInit){1, after_flip};
}

/* Sprite and collision setup for a battle object. Returns 0 if no collision data could be created, else 1. */
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object) {
    return init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(packed_anim, packed_collision, object)
        .created;
}

/* Entry at the head of battleObject_initSpriteAndCollision_8011504: r0 -> r1 -> r7. */
Next battleObject_initSpriteAndCollision_8011504(void) {
    SpriteCollisionInit result =
        init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(R0, R1, G(BattleObject, R5));
    R0 = result.created;
    R1 = result.collision.r1;
    RETURN_TO_CALLER();
}

/* Entry at loc_8011508: r6 and r1 are already set, and the caller's {r6, r7, lr} are on the stack. */
Next loc_8011508(void) {
    SpriteCollisionInit result =
        init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(R6, R1, G(BattleObject, R5));
    R0 = result.created;
    R1 = result.collision.r1;
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 6 | 1u << 7);
}

/* ── BasicBattleObjectInitialize ── */
/* Fills in the basic battle-object fields of `object` and copies the alliance /
 * direction-flip halfword from `relatedObject` into it. Returns that halfword
 * (the original leaves it in r1). */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler) {
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damageCounterDisabler;

    u16 alliance = relatedObject->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = alliance;
    object->RelatedObject1Ptr = relatedObject;
    return alliance;
}

/* BasicBattleObjectInitialize(r0 = object, r1 = panel X, r2 = panel Y, r3 = element,
 * r5 = related object, r6 = damage counter disabler) -> r1 = alliance flags */
Next BasicBattleObjectInitialize(void) {
    R1 = basic_battle_object_initialize(G(BattleObject, R0), R1, R2, R3, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── basicHandleBattleObjectDamage_801156A ── */
HitEffectResult spawn_hit_effect(BattleObject *object, u32 soundArg, bool carry, bool overflow);
FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE
calc_final_damage_from_panel_damage(BattleObject *battleObject);
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    u32 sound_param;
    bool c;
    bool v;
} call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A
call_PlaySoundEffect_basicHandleBattleObjectDamage_801156A(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A){
        sound_param, (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum {
    HIT_KIND_NORMAL = 0,          /* HP update, normal hit sound */
    HIT_KIND_NO_HP_UPDATE = 1,    /* HP is left alone */
    HIT_KIND_ALTERNATE_SOUND = 2, /* HP update, the other hit sound */
    ALTERNATE_HIT_SOUND = 0x6D
};

/* Extreme signed values, used to build compare operands that overflow. */
#define S32_MIN_BITS 0x80000000u
#define S32_MAX_BITS 0x7FFFFFFFu

/* Operands for SET_FLAGS_CMP(a, b) that leave the C and V flags as given. */

/* Result of the routine: the return value, the hit kind or palette mask, and the operands that set C and V. */

/* CMP operands that produce the requested carry and overflow flags. */
static CmpOperands_basicHandleBattleObjectDamage_801156A cmp_operands_for_cv(bool c, bool v) {
    CmpOperands_basicHandleBattleObjectDamage_801156A ops;
    if (c) {
        if (v) {
            ops.a = S32_MIN_BITS;
            ops.b = 1;
        } /* C=1 V=1 */
        else {
            ops.a = 1;
            ops.b = 0;
        } /* C=1 V=0 */
    } else {
        if (v) {
            ops.a = S32_MAX_BITS;
            ops.b = -1;
        } /* C=0 V=1 */
        else {
            ops.a = 0;
            ops.b = 1;
        } /* C=0 V=0 */
    }
    return ops;
}

/* Hit path: clear the palette tint; if damage was dealt, flash the object white and
 * play a hit sound chosen by the damage kind. lastDataAddress receives the address
 * of the object data that the last palette step worked on. */
static DamageOutcome hit_battle_object(u32 kind, u32 damage, BattleObject *object, u32 *lastDataAddress) {
    DamageOutcome out;
    SpritePaletteInfo palette;
    FinalPaletteResult white;
    call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A sound;
    u32 objectAddress;
    u32 typeBits;
    u32 paletteAddress;

    palette = clear_final_palette((ObjectHeader *)object);
    objectAddress = (uintptr_t)object;
    typeBits = palette.shifted;
    paletteAddress = objectAddress + typeBits;
    *lastDataAddress = paletteAddress;
    out.result = 0;
    out.kind_or_palette_mask = kind;
    /* C and V are those of the palette address addition */
    out.flags = cmp_operands_for_cv(paletteAddress < objectAddress,
                                    ((~(typeBits ^ objectAddress) & (typeBits ^ paletteAddress)) >> 31) != 0);
    if (damage == 0) {
        return out;
    }

    white = force_white_palette_sprite_forceWhitePalette((ObjectHeader *)object);
    *lastDataAddress = (uintptr_t)white.sprite;
    out.kind_or_palette_mask = white.mask;
    if (kind == HIT_KIND_NORMAL) {
        sound = call_PlaySoundEffect_basicHandleBattleObjectDamage_801156A(SOUND_UNK_85, white.mask);
        out.kind_or_palette_mask = sound.sound_param;
        out.flags = cmp_operands_for_cv(sound.c, sound.v);
    } else if (kind == HIT_KIND_ALTERNATE_SOUND) {
        sound = call_PlaySoundEffect_basicHandleBattleObjectDamage_801156A(ALTERNATE_HIT_SOUND, white.mask);
        out.kind_or_palette_mask = sound.sound_param;
        out.flags = cmp_operands_for_cv(sound.c, sound.v);
    } else {
        /* No sound: the last flag setter is the comparison with the alternate-sound kind */
        out.result = 1;
        out.flags.a = kind;
        out.flags.b = HIT_KIND_ALTERNATE_SOUND;
    }
    return out;
}

/* Spawn the hit effect, total the panel damage and apply it to the object's HP. */
DamageOutcome apply_collision_damage(u32 kind, u32 spawnArg2, BattleObject *object, bool carry, bool overflow,
                                     u32 *lastDataAddress) {
    DamageOutcome out;
    FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE total;
    u32 damage;

    spawn_hit_effect(object, spawnArg2, carry, overflow);
    total = calc_final_damage_from_panel_damage(object);
    damage = total.finalDamage;
    *lastDataAddress = total.collisionData;

    if (kind != HIT_KIND_NO_HP_UPDATE) {
        s32 hp = object->HP;
        object->HP = hp - damage;
        /* Signed compare of the subtraction: is HP still above the damage? */
        if (hp <= (s32)damage) {
            /* HP ran out: report -1, with C and V clear (from 0 - 1) */
            out.result = -1;
            out.kind_or_palette_mask = kind;
            out.flags = cmp_operands_for_cv(false, false);
            return out;
        }
    }
    return hit_battle_object(kind, damage, object, lastDataAddress);
}

/* Apply damage to a battle object. Kind 1 skips the HP update. */
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object) {
    u32 lastDataAddress;

    /* The HP compare replaces the hit effect's C and V, so their starting values do not matter */
    return apply_collision_damage(kind, spawnArg2, object, false, false, &lastDataAddress);
}

Next basicHandleBattleObjectDamage_801156A(void) {
    u32 savedR4 = R4, savedR6 = R6;
    u32 lastDataAddress;
    DamageOutcome out =
        apply_collision_damage(R0, R2, G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG(), &lastDataAddress);
    R0 = out.result, R2 = out.kind_or_palette_mask, R3 = lastDataAddress;
    R4 = savedR4, R6 = savedR6;
    SET_FLAGS_CMP(out.flags.a, out.flags.b);
    RETURN_TO_CALLER();
}

/* ── battle_applyPanelDamageToCurrentObject ── */
/*
 * battle_applyPanelDamageToCurrentObject: Applies summed panel collision damage to the current battle object's
 * HP at [r5+0x24] (via object_spawnHiteffect + calcFinalDamage) and returns -1 if HP depletes, 1 if the
 * caller-supplied flag in r0 skips damage application, 0 if damaged with sound 85 played, and 0 if no panel
 * damage.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080115CE-0801162A
 * THUMB, bn6f asm00_2.s:6195). Contract: inputs r0 r2 r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_applyPanelDamageToCurrentObject_typed) */
static Next L_battle_applyPanelDamageToCurrentObject(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080115CE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080115D0: sub sp, sp, #0x10 */
    SP = SP - 0x10;
    /* 080115D2: str r0, [sp,#8] */
    ST32(SP + 8, r0);
    /* 080115D4: mov r0, #0 */
    r0 = 0;
    /* 080115D6: str r0, [sp,#4] */
    ST32(SP + 4, r0);
    /* 080115D8: bl object_spawnHiteffect */
    {
        SYNC_SNAP(R5) LR = (u32)0x80115DC | 1u;
        CALL_LEAF(object_spawnHiteffect, 0x80115DC);
        SYNC_CHECK(0x80115DC, R5);
        lr = LR;
        RET_ASSERT(0x80115DC);
    }
    /* 080115DC: bl calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE */
    {
        SYNC_SNAP(R5) LR = (u32)0x80115E0 | 1u;
        CALL_LEAF(calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE, 0x80115E0);
        SYNC_CHECK(0x80115E0, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80115E0);
    }
    /* 080115E0: str r0, [sp] */
    ST32(SP, r0);
    /* 080115E2: str r1, [sp,#0xc] */
    ST32(SP + 0xC, r1);
    /* 080115E4: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080115E6: ldr r2, [sp,#8] */
    r2 = LD32(SP + 8);
    /* 080115E8: tst r2, r2 */
    if ((r2 & r2) != 0) {
        goto L_080115FC;
    }
    /* 080115EA: bne loc_80115FC */
    /* 080115EC: ldrh r1, [r5,#0x24] */
    r1 = LD16(r5 + 0x24);
    /* 080115EE: sub r1, r1, r0 */
    r1 = SUBS(r1, r0);
    nz = r1;
    /* 080115F0: strh r1, [r5,#0x24] */
    ST16(r5 + 0x24, r1);
    /* 080115F2: bgt loc_80115FC */
    if (COND_GT) {
        goto L_080115FC;
    }
    /* 080115F4: mov r0, #0 */
    r0 = 0;
    /* 080115F6: sub r0, #1 */
    r0 = r0 - 1;
    /* 080115F8: str r0, [sp,#4] */
    ST32(SP + 4, r0);
    /* 080115FA: b loc_801161E */
    goto L_0801161E;
L_080115FC:;
    /* 080115FC: bl sprite_clearFinalPalette */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x8011600 | 1u;
        CALL_LEAF(sprite_clearFinalPalette, 0x8011600);
        SYNC_CHECK(0x8011600, R2, R5);
        lr = LR;
        RET_ASSERT(0x8011600);
    }
    /* 08011600: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 08011602: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0801161E;
    }
    /* 08011604: beq loc_801161E */
    /* 08011606: bl sprite_forceWhitePalette */
    {
        SYNC_SNAP(R5) LR = (u32)0x801160A | 1u;
        CALL_LEAF(sprite_forceWhitePalette, 0x801160A);
        SYNC_CHECK(0x801160A, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801160A);
    }
    /* 0801160A: ldr r0, [sp,#8] */
    r0 = LD32(SP + 8);
    /* 0801160C: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08011614;
    }
    /* 0801160E: beq loc_8011614 */
    /* 08011610: mov r0, #1 */
    r0 = 1;
    /* 08011612: b loc_801161C */
    goto L_0801161C;
L_08011614:;
    /* 08011614: mov r0, #SOUND_UNK_85 */
    r0 = SOUND_UNK_85;
    /* 08011616: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5) LR = (u32)0x801161A | 1u;
        CALL_LEAF(PlaySoundEffect, 0x801161A);
        SYNC_CHECK(0x801161A, R1, R2, R5);
        lr = LR;
        RET_ASSERT(0x801161A);
    }
    /* 0801161A: mov r0, #0 */
    r0 = 0;
L_0801161C:;
    /* 0801161C: str r0, [sp,#4] */
    ST32(SP + 4, r0);
L_0801161E:;
    /* 0801161E: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 08011620: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08011624;
    }
    /* 08011622: beq loc_8011624 */
L_08011624:;
    /* 08011624: ldr r0, [sp,#4] */
    r0 = LD32(SP + 4);
    /* 08011626: add sp, sp, #0x10 */
    SP = SP + 0x10;
    /* 08011628: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r2,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_applyPanelDamageToCurrentObject_typed(u32 flag, u32 a2, u32 a5) {
    R0 = flag;
    R2 = a2;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_applyPanelDamageToCurrentObject);
    LR = return_address;
}

/*
 * battle_applyPanelDamageToCurrentObject(r0 = flag, r2 = a2, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_applyPanelDamageToCurrentObject(void) {
    battle_applyPanelDamageToCurrentObject_typed(R0, R2, R5);
    return DONE;
}

/* ── object_applyDamage ── */
enum {
    SIGN_BIT = 0x80000000u,   /* most negative s32 */
    MAX_POSITIVE = 0x7FFFFFFF /* most positive s32 */
};

DamageOutcome apply_collision_damage(u32 kind, u32 spawnArg2, BattleObject *object, bool carry, bool overflow,
                                     u32 *lastDataAddress);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Pick CMP operands that set exactly this carry and overflow pair. */
static CmpOperands_object_applyDamage cmp_operands_for_cv_object_applyDamage(bool c, bool v) {
    CmpOperands_object_applyDamage ops;
    if (c) {
        ops.a = v ? SIGN_BIT : 0;
        ops.b = v ? 1 : 0;
    } else {
        ops.a = v ? MAX_POSITIVE : 0;
        ops.b = v ? -1 : 1;
    }
    return ops;
}

/* If the object took damage, spawn the hit effect at its position and play the hit sound.
 * The damage result is returned unchanged. The two slots receive what the damage handling
 * leaves behind on no hit; on a hit, what the spawn of the effect reports. */
static DamageResult apply_damage_with_effect(u32 hit_kind, u32 spawn_arg, BattleObject *object, u32 *kind_or_mask,
                                             u32 *data_address) {
    /* The entry carry and overflow only feed the callee's flags, which are replaced below. */
    u32 last_data_address;
    DamageOutcome damage = apply_collision_damage(hit_kind, spawn_arg, object, false, false, &last_data_address);
    *kind_or_mask = damage.kind_or_palette_mask;
    *data_address = last_data_address;

    if (damage.result == 0) {
        /* comparing the zero result with zero leaves carry set and overflow clear */
        return (DamageResult){damage.result, cmp_operands_for_cv_object_applyDamage(true, false)};
    }

    u32 effect_x = object->XCoord;
    u32 effect_y = object->YCoord;
    u32 effect_z = object->ZCoord;
    SpawnedBattleObject effect = spawn_effect_object_0_report(effect_x, effect_y, effect_z, 0);
    *kind_or_mask = effect.neighbor_or_slot_mask;
    *data_address = effect.z_or_pool_end;

    /* The sound call takes whatever the spawn left in the first slot. */
    SoundQueueFlags sound = play_sound_effect(SOUND_HIT_BOMB_1, *kind_or_mask);

    /* The flags are those of the addition that ends the sound call. */
    u32 sum = sound.lhs + sound.rhs;
    bool carry = sum < sound.lhs;
    bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;

    return (DamageResult){damage.result, cmp_operands_for_cv_object_applyDamage(carry, overflow)};
}

DamageResult object_apply_damage(u32 hit_kind, u32 spawn_arg, BattleObject *object) {
    u32 kind_or_mask;
    u32 data_address;
    return apply_damage_with_effect(hit_kind, spawn_arg, object, &kind_or_mask, &data_address);
}

/* object_applyDamage (0x0801162A): r0 r2 r5 r10 lr in, c v r0 r2 r3 r4 r5 r6 r7 r10 out. */
Next object_applyDamage(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    DamageResult res = apply_damage_with_effect(R0, R2, G(BattleObject, R5), &R2, &R3);
    R0 = res.check_result;
    R4 = saved_r4, R5 = object, R6 = saved_r6;
    SET_FLAGS_CMP(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* ── object_lerpPos ── */
/* BIOS Div (svc 6): signed numerator / denominator, returning the quotient. */
static u32 quotient_of(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* The interpolated point, and how far it lies from the start point. */

/* Linear interpolation of a 2D position: the point `step` / `totalSteps` of the
 * way from (startX, startY) to (endX, endY). The BIOS divide is signed. */
LerpedPos lerp_pos(u32 startX, u32 startY, u32 endX, u32 endY, u32 step, u32 totalSteps) {
    LerpedPos pos;
    u32 scaledDeltaX = (endX - startX) * step;
    u32 scaledDeltaY = (endY - startY) * step;

    pos.offsetX = quotient_of(scaledDeltaX, totalSteps);
    pos.offsetY = quotient_of(scaledDeltaY, totalSteps);
    pos.x = startX + pos.offsetX;
    pos.y = startY + pos.offsetY;
    return pos;
}

Next object_lerpPos(void) {
    LerpedPos pos = lerp_pos(R0, R1, R2, R3, R6, R7);
    /* flags of (start Y + Y offset); the divides have overwritten R1 by now */
    R0 = pos.x;
    R1 = pos.y;
    RETURN_TO_CALLER();
}

/* ── object_setAttack0 ── */
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

/* Start a type 0 attack: set the action and clear the attack state. Returns 0, the value the clear wrote. */
u32 set_attack_zero(u32 attack, BattleObject *object) {
    set_object_attack(object, attack, 0);
    return 0;
}

/* object_setAttack0(r0 = action, r5 = battle object) -> r0 = 0, r1 = target object, r2 = 0, flags */
Next object_setAttack0(void) {
    ClearPwrAtkResult cleared = set_object_attack(G(BattleObject, R5), R0, 0);
    R0 = 0, R1 = cleared.targetClearValue, R2 = 0;
    SET_FLAGS_ADD((u32)(uintptr_t)cleared.aiData, oAIData_AttackVars);
    RETURN_TO_CALLER();
}

/* ── object_setAttack1 ── */
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

/* Start a type 1 attack: set the action and clear the attack state. */
void set_attack1(u32 attack, BattleObject *object) {
    set_object_attack(object, attack, 1);
}

Next object_setAttack1(void) {
    set_attack1(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setAttack2 ── */
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

enum { ATTACK2_UNK_1C = 2 /* value of Unk_1c for a type 2 attack */ };

/* Start a type 2 attack: set the action and clear the attack state. */
void start_attack2(u32 action, BattleObject *object) {
    set_object_attack(object, action, ATTACK2_UNK_1C);
}

Next object_setAttack2(void) {
    start_attack2(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setAttack3 ── */
ClearPwrAtkResult clear_pwr_atk_fields(BattleObject *battleObj);

enum {
    AI_ATTACK_VARS_OFFSET_object_setAttack3 = 0xA0, /* attack variables inside the AI data */
    ATTACK3_UNK_1C = 3                              /* value of Unk_1c for a type 3 attack */
};

/* Start a type 3 attack: set the action, reset its phase and attack step, then clear the
 * power attack state. Returns the second value handed back by that clear. */
u32 set_attack3(u8 action, BattleObject *object) {
    object->CurAction = action;
    object->CurPhaseAndPhaseInitialized = 0;

    AIAttackVars *attackVars = (AIAttackVars *)((u8 *)object->AIDataPtr + AI_ATTACK_VARS_OFFSET_object_setAttack3);
    attackVars->StepAndInitFlag = 0;
    attackVars->Unk_1c = ATTACK3_UNK_1C;

    return clear_pwr_atk_fields(object).targetClearValue;
}

Next object_setAttack3(void) {
    set_attack3((u8)R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setAttack4 ── */
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

enum { ATTACK4_UNK_1C = 4 /* value of Unk_1c for a type 4 attack */ };

/* Start a type 4 attack: set the action and clear the attack state. */
void start_attack4(u32 action, BattleObject *object) {
    set_object_attack(object, action, ATTACK4_UNK_1C);
}

/* object_setAttack4(r0 = action, r5 = battle object) -> r0 = 0, r1 = target object, flags */
Next object_setAttack4(void) {
    ClearPwrAtkResult cleared = set_object_attack(G(BattleObject, R5), R0, ATTACK4_UNK_1C);
    R0 = 0, R1 = cleared.targetClearValue;
    SET_FLAGS_ADD((u32)(uintptr_t)cleared.aiData, oAIData_AttackVars);
    RETURN_TO_CALLER();
}

/* ── object_setAttack5 ── */
ClearPwrAtkResult clear_pwr_atk_fields(BattleObject *battleObj);

enum {
    SET_ATTACK5_UNK_1C = 5 /* value object_setAttack5 puts in the attack variable Unk_1c */
};

/* Attack setup shared by object_setAttack2..5 (bn6f 08011694-080116AE, THUMB).
 * Stores the action and attack variables on the battle object and clears the
 * power-attack state, returning what that clear hands back. */
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c) {
    /* Set the current action and reset the phase, so the new attack starts fresh. */
    object->CurAction = action;
    object->CurPhaseAndPhaseInitialized = 0;

    /* Clear the attack step and set the unk_1c byte in the AI attack variables. */
    AIAttackVars *attackVars = (AIAttackVars *)object->AIDataPtr->AttackVars;
    attackVars->StepAndInitFlag = 0;
    attackVars->Unk_1c = unk1c;

    return clear_pwr_atk_fields(object);
}

/* object_setAttack5: r0 = action, r5 = battle object; sets r2 = 5 first. */
Next object_setAttack5(void) {
    ClearPwrAtkResult cleared = set_object_attack(G(BattleObject, R5), R0, SET_ATTACK5_UNK_1C);
    R0 = 0;
    R1 = cleared.targetClearValue;
    R2 = SET_ATTACK5_UNK_1C;
    SET_FLAGS_ADD((u32)(uintptr_t)cleared.aiData, oAIData_AttackVars);
    RETURN_TO_CALLER();
}

/* loc_8011698: entered directly with r0 = action, r2 = unk_1c, r5 = battle object. */
Next loc_8011698(void) {
    ClearPwrAtkResult cleared = set_object_attack(G(BattleObject, R5), R0, R2);
    R0 = 0;
    R1 = cleared.targetClearValue;
    SET_FLAGS_ADD((u32)(uintptr_t)cleared.aiData, oAIData_AttackVars);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initVarsAndStart_80116AE ── */
void start_attack4(u32 action, BattleObject *object);
AttackStepResult_aiAttack_stepStateMachine_80EB04C step_attack_state_machine(BattleObject *object, AIAttackVars *vars,
                                                                             AIData *ai_data, u32 ai_state,
                                                                             u32 left_word);

enum {
    AI_ATTACK_ACTION = 0x10, /* action byte the AI attack is started with */
};

/* Store the attack parameters in the AI attack vars, clear the target, then set up
 * the attack and run one step of its state machine at once. */
AttackStepResult_aiAttack_stepStateMachine_80EB04C start_ai_attack_aiAttack_initVarsAndStart_80116AE(
    u32 attackBoost2, u32 duration, u32 difficultyTier, BattleObject *battleObject, u32 callerValue, u32 left_word) {
    AIData *aiData = battleObject->AIDataPtr;
    AIAttackVars *attackVars = (AIAttackVars *)aiData->AttackVars;

    attackVars->AttackBoost2 = attackBoost2;
    attackVars->AttackDuration = duration;
    attackVars->AttackVariant = difficultyTier;
    attackVars->TargetObjectPtr = NULL;

    start_attack4(AI_ATTACK_ACTION, battleObject);
    return step_attack_state_machine(battleObject, attackVars, aiData, callerValue, left_word);
}

/* Start the AI attack and hand the caller's two saved values back unchanged. */
SavedRegs_aiAttack_initVarsAndStart_80116AE init_attack_vars_and_start(u32 attackBoost2, u32 duration,
                                                                       u32 difficultyTier, BattleObject *battleObject,
                                                                       u32 callerValue, u32 savedFirst,
                                                                       u32 savedSecond) {
    start_ai_attack_aiAttack_initVarsAndStart_80116AE(attackBoost2, duration, difficultyTier, battleObject, callerValue,
                                                      0);

    return (SavedRegs_aiAttack_initVarsAndStart_80116AE){savedFirst, savedSecond};
}

/* Restores r4 and r7. */
Next aiAttack_initVarsAndStart_80116AE(void) {
    u32 keptR4 = R4, keptR7 = R7, saved_r5 = R5;
    AttackStepResult_aiAttack_stepStateMachine_80EB04C step =
        start_ai_attack_aiAttack_initVarsAndStart_80116AE(R0, R1, R2, G(BattleObject, R5), R6, R3);
    R1 = step.detail, R3 = step.left_word;
    R4 = keptR4;
    R7 = keptR7;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startBoostedAttack ── */
void start_attack4(u32 action, BattleObject *object);
AttackStepResult_aiAttack_stepStateMachine_80EB04C step_attack_state_machine(BattleObject *object, AIAttackVars *vars,
                                                                             AIData *ai_data, u32 ai_state,
                                                                             u32 left_word);

enum {
    BOOSTED_ATTACK_ACTION = 0x10 /* attack action started by a boosted attack */
};

/* Start a boosted attack on the battle object: store the attack's boost and duration in its
 * AI attack variables, set the attack variant to 1, clear the target, start the attack action,
 * then run one step of the attack state machine on those variables.
 * The caller's AI data and AI state values are passed on to that step unchanged. */
AttackStepResult_aiAttack_stepStateMachine_80EB04C start_boosted_attack(u32 boost, u32 duration, BattleObject *object,
                                                                        u32 caller_ai_data, u32 caller_ai_state) {
    AIAttackVars *ai_vars = (AIAttackVars *)object->AIDataPtr->AttackVars;

    ai_vars->AttackBoost2 = boost;
    ai_vars->AttackDuration = duration;
    ai_vars->AttackVariant = 1;
    ai_vars->TargetObjectPtr = NULL;

    start_attack4(BOOSTED_ATTACK_ACTION, object);
    return step_attack_state_machine(object, ai_vars, (AIData *)(uintptr_t)caller_ai_data, caller_ai_state, 0);
}

Next aiAttack_startBoostedAttack(void) {
    u32 saved_r7 = R7, saved_r5 = R5;
    AttackStepResult_aiAttack_stepStateMachine_80EB04C result =
        start_boosted_attack(R0, R1, G(BattleObject, R5), R4, R6);
    R7 = saved_r7;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startAttack ── */
/*
 * aiAttack_startAttack: Configures the player's AI-attack state struct with parameters, marks it active, and
 * immediately steps the attack state machine once.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080116F6-08011714
 * THUMB, bn6f asm00_2.s:6412). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_startAttack_typed) */
static Next L_aiAttack_startAttack(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR;
    /* 080116F6: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 080116F8: ldr r7, [r5,#0x58] */
    r7 = LD32(r5 + 0x58);
    /* 080116FA: add r7, #0xa0 */
    r7 = r7 + 0xA0;
    /* 080116FC: strb r0, [r7,#0x16] */
    ST8(r7 + 0x16, r0);
    /* 080116FE: strb r1, [r7,#0x17] */
    ST8(r7 + 0x17, r1);
    /* 08011700: strb r2, [r7,#0x18] */
    ST8(r7 + 0x18, r2);
    /* 08011702: mov r0, #2 */
    r0 = 2;
    /* 08011704: strb r0, [r7,#3] */
    ST8(r7 + 3, r0);
    /* 08011706: str r3, [r7,#0x2c] */
    ST32(r7 + 0x2C, r3);
    /* 08011708: mov r0, #0x10 */
    r0 = 0x10;
    /* 0801170A: bl object_setAttack4 */
    {
        R0 = r0;
        SYNC_SNAP(R3, R5, R7) LR = (u32)0x801170E | 1u;
        CALL_DIRECT(object_setAttack4);
        SYNC_CHECK(0x801170E, R3, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801170E);
    }
    /* 0801170E: bl aiAttack_stepStateMachine_80EB04C */
    {
        R7 = r7;
        LR = (u32)0x8011712 | 1u;
        CALL_LEAF(aiAttack_stepStateMachine_80EB04C, 0x8011712);
        lr = LR;
        RET_ASSERT(0x8011712);
    }
    /* 08011712: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void aiAttack_startAttack_typed(u32 a0, u32 a1, u32 three_bytes_stored, u32 word_stored, u32 a4,
                                       u32 battle_object, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = three_bytes_stored;
    R3 = word_stored;
    R4 = a4;
    R5 = battle_object;
    R6 = a6;
    u32 return_address = LR;
    run(L_aiAttack_startAttack);
    LR = return_address;
}

/*
 * aiAttack_startAttack(r0 = a0, r1 = a1, r2 = three_bytes_stored, r3 = word_stored, r4 = a4, r5 =
 * battle_object, r6 = a6) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_startAttack(void) {
    aiAttack_startAttack_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── object_exitAttackState ── */
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* Return a battle object to animation 0, then tear down its current AI attack. */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object) {
    battle_object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState_801171C(battle_object);
}

/* object_exitAttackState(r5 = battle object) -> r0, r1, r3, nz, c, v */
Next object_exitAttackState(void) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState(G(BattleObject, R5));
    R0 = 0;
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    SET_FLAGS_ADD(0u - result.carry, result.carry);
    RETURN_TO_CALLER();
}

/* ── object_exitAttackState_801171C ── */
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
u32 clear_pwr_atk_state_and_flags(BattleObject *battle_object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

enum {
    ATTACK_KIND_CHIP = 2,       /* ending it starts the chip lockout */
    ATTACK_KIND_B_LEFT = 3,     /* ending it starts the B+Left cooldown */
    ATTACK_KIND_KEEP_STATE = 4, /* ending it leaves the attack's flags and boost alone */
};

/* AI flags that belong to the attack that ends (the literal at dword_8011760). */
#define ATTACK_AI_FLAGS 0x1000003F

/* Result mask that keeps every bit of the value held before the call. */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* Leave a battle object's attack state: drop invincibility, apply the chip delay,
 * tear down the attack's flags (skipped for one attack kind) and set action 8. */
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object) {
    AIData *aiData = object->AIDataPtr;
    AIAttackVars *attackVars = (AIAttackVars *)aiData->AttackVars;
    ExitAttackResult result = {.ai_or_collision_data = (uintptr_t)aiData, .carry = 1, .keep_mask = KEEP_ALL_BITS};

    attackVars->IsInvincible = 0;

    u32 kind = attackVars->Unk_1c;
    if (kind != ATTACK_KIND_KEEP_STATE) {
        if (kind == ATTACK_KIND_CHIP) {
            aiData->ChipLockoutTimer = attackVars->ChipUseDelay;
        }
        if (kind == ATTACK_KIND_B_LEFT) {
            aiData->BLeftCooldownTimer = attackVars->ChipUseDelay;
        }
        aiData->QueuedAttackBoost = 0;

        clear_ai_data_flags_ClearAIData_Unk_44_Flag(ATTACK_AI_FLAGS, object);
        result.ai_data = clear_pwr_atk_state_and_flags(object);
        ObjectFlagsResult cleared = clear_object_flags(OBJECT_FLAGS_USING_ACTION, object);
        result.ai_or_collision_data = cleared.collision_data;
        result.object_flags = cleared.flags;
        result.carry = 0;
        result.keep_mask = 0;
    }

    object->CurAction = CUR_ACTION_DELAY_WAIT;
    attackVars->StepAndInitFlag = 0;
    return result;
}

/* object_exitAttackState_801171C(r5 = battle object) -> r0, r1, r3, nz, c, v */
Next object_exitAttackState_801171C(void) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState_801171C(G(BattleObject, R5));
    R0 = 0;
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    SET_FLAGS_ADD(0u - result.carry, result.carry);
    RETURN_TO_CALLER();
}

/* Shared entry: the jumping function has already pushed {r6, r7, lr}. */
Next loc_801171E(void) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState_801171C(G(BattleObject, R5));
    R0 = 0;
    R1 = result.ai_or_collision_data;
    R2 = (R2 & result.keep_mask) | result.object_flags;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    SET_FLAGS_ADD(0u - result.carry, result.carry);
    RETURN_POP_FRAME(1u << 6 | 1u << 7);
}
