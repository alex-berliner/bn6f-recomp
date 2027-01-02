/*
 * battle/enemies/swordy_ai.c
 * The AI of the virus Swordy.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_attackStepDispatchSubStep ── */
/* AI attack step sub-step dispatcher (0x0810AF30).
 * Reads the sub-step from the AI attack variable block and runs the matching
 * handler of the three-entry jump table: intro anim, middle phase, front
 * hitbox spawn. The result is the value the handler leaves for the caller. */

IntroAnimExit play_intro_anim_step(BattleObject *object, AIAttackVars *vars, u32 incomingAddress);
void ai_attack_step_sub_810AF90(BattleObject *obj, AIAttackVars *vars, PanelListRegs *highlight,
                                const u32 *sound_param);
FrontHitboxRegs ai_attackStepSpawnFrontHitbox_body(BattleObject *object, AIAttackVars *attackVars, u32 savedR4,
                                                   u32 savedR6, CollisionRegionResult *region);

/* Sub-steps, as byte offsets into the handler table. */
enum { SUBSTEP_INTRO_ANIM = 0, SUBSTEP_MIDDLE_PHASE = 4, SUBSTEP_FRONT_HITBOX = 8 };

/* Run the handler of the current sub-step. */
IntroAnimResult dispatch_attack_substep(BattleObject *object, AIAttackVars *attackVars, u32 listArgument,
                                        u32 incomingAddress, u32 callerScratch, u32 callerKept) {
    u32 subStep = attackVars->SubStepIndex;
    u32 handlerAddress = off_810AF44[subStep / sizeof(*off_810AF44)];
    /* Unless a handler replaces it, the caller is left with the handler's address. */
    IntroAnimResult leftover = {handlerAddress};

    switch (subStep) {
    case SUBSTEP_INTRO_ANIM: {
        IntroAnimExit intro = play_intro_anim_step(object, attackVars, incomingAddress);
        leftover = intro.result;
        break;
    }
    case SUBSTEP_MIDDLE_PHASE: {
        PanelListRegs highlight = {handlerAddress, listArgument, incomingAddress};
        ai_attack_step_sub_810AF90(object, attackVars, &highlight, &highlight.list_offset);
        leftover = (IntroAnimResult){highlight.panel_row};
        break;
    }
    case SUBSTEP_FRONT_HITBOX: {
        CollisionRegionResult region = {0};
        ai_attackStepSpawnFrontHitbox_body(object, attackVars, callerScratch, callerKept, &region);
        /* A spawned hitbox leaves its panel column behind. */
        leftover = (IntroAnimResult){(handlerAddress & ~region.done_mask) | region.panel_x};
        break;
    }
    default:
        break; /* past the end of the table: out of domain */
    }

    return leftover;
}

Next ai_attackStepDispatchSubStep(void) {
    u32 object = R5, kept = R6, vars = R7;
    IntroAnimResult result = dispatch_attack_substep(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, R4, R6);
    R1 = result.panel_or_handler;
    R5 = object;
    R6 = kept, R7 = vars;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepPlayIntroAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackStepPlayIntroAnim(u32 flagBits, BattleObject *object) {
    return object_set_flag1(flagBits, object).flags;
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    ANIMS_PER_TIER = 3,                                  /* animation slots per AI difficulty tier */
    ANIM_END_FLAG = 0x80,                                /* frame attribute bit: last frame of the animation */
    COUNTER_TIME_FRAMES_ai_attackStepPlayIntroAnim = 30, /* counter time armed after the intro */
    SUB_STEP_AFTER_INTRO = 4
};

/* Exit values of the step: the pair the exported function returns, plus the
 * address the last routine on the path leaves behind. */

/* AI attack state machine: play the intro animation of an attack.
 *
 * First call (AttackStepIndex == 0): start the intro animation - set the
 * object flag, clear the scratch word and select the intro animation slot
 * for the current AI difficulty tier (tier * 3 + 1).
 * Later calls: wait until the animation reports its end frame, then advance
 * the object's animation, start a 30-frame counter and move the attack to
 * sub-step 4.
 *
 * incomingAddress is handed back unchanged on the first call. */
IntroAnimExit play_intro_anim_step(BattleObject *object, AIAttackVars *vars, u32 incomingAddress) {
    if (vars->AttackStepIndex == 0) {
        /* First entry: kick off the intro animation. */
        vars->AttackStepIndex = 1;
        vars->ScratchVarWord = 0;
        u32 flags = call_object_setFlag1_ai_attackStepPlayIntroAnim(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        object->CurAnim = vars->AttackVariant * ANIMS_PER_TIER + 1;
        return (IntroAnimExit){{ANIMS_PER_TIER, flags}, incomingAddress};
    }

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
    u32 spriteAddress = (uintptr_t)frame.sprite;
    if ((frame.attr_flags & ANIM_END_FLAG) == 0) { /* intro animation not finished yet */
        return (IntroAnimExit){{ANIM_END_FLAG, frame.anim_index}, spriteAddress};
    }

    /* Intro animation reached its end frame: advance the animation and arm
     * the attack counter. */
    object->CurAnim++;
    CounterResult counter = set_counter_time(COUNTER_TIME_FRAMES_ai_attackStepPlayIntroAnim, object, spriteAddress);
    /* halfword store: covers SubStepIndex and the byte after it */
    *(u16 *)&vars->SubStepIndex = SUB_STEP_AFTER_INTRO;
    return (IntroAnimExit){{counter.actor_type_or_mask, (uintptr_t)counter.ai_data}, counter.collision_address};
}

/* ai_attackStepPlayIntroAnim: inputs r5 r7 r10 lr; lr is only the return address. */
Next ai_attackStepPlayIntroAnim(void) {
    IntroAnimExit step = play_intro_anim_step(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R1 = step.result.panel_or_handler;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStep_810AF90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_810AF90(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

FrontDirection front_direction_of(BattleObject *obj);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    HIGHLIGHT_BLINK_TIMER_BIT = 4, /* the panel is highlighted while this bit of the step timer is set */
    PANEL_LIST_VARIANT_ZERO = 4,   /* panel-offset list for attack variant 0 */
    PANEL_LIST_OTHER_VARIANTS = 2, /* panel-offset list for any other attack variant */
    ATTACK_STEP_SOUND = 0xB0,      /* sound played when the step timer runs out */
    SUB_STEP_AFTER_TIMER = 8       /* sub-step entered when the step timer runs out */
};

/* Advance one step of the AI attack sub-sequence for a battle object.
 * While the blink bit of the step timer is set, highlights the panels ahead of
 * the object, then decrements the step timer.  When the timer hits zero the
 * attack animation advances, the sound plays, the timer resets to the attack's
 * duration and the next sub-step is selected.
 * highlight receives what the panel highlight leaves behind; sound_param is read
 * only when the sound plays, after any highlight. */
void ai_attack_step_sub_810AF90(BattleObject *obj, AIAttackVars *vars, PanelListRegs *highlight,
                                const u32 *sound_param) {
    if (vars->StepTimer & HIGHLIGHT_BLINK_TIMER_BIT) {
        u32 front_column = front_direction_of(obj).facing_multiplier + obj->PanelX;
        u32 alliance = obj->Alliance;
        u32 side_flip = obj->DirectionFlip ^ alliance;
        u32 panel_list = (vars->AttackVariant != 0) ? PANEL_LIST_OTHER_VARIANTS : PANEL_LIST_VARIANT_ZERO;

        *highlight = highlight_panels_in_list(front_column, obj->PanelY, panel_list, side_flip);
    }

    if (--vars->StepTimer != 0) {
        return;
    }

    /* timer expired: advance the animation, play the sound, restart the timer */
    obj->CurAnim++;
    call_PlaySoundEffect_sub_810AF90(ATTACK_STEP_SOUND, *sound_param);

    vars->StepTimer = vars->AttackDuration;
    /* 16-bit store: also clears the byte after SubStepIndex */
    *(u16 *)&vars->SubStepIndex = SUB_STEP_AFTER_TIMER;
}

Next battle_aiAttackStep_810AF90(void) {
    PanelListRegs highlight = {R1, R2, R3};
    ai_attack_step_sub_810AF90(G(BattleObject, R5), G(AIAttackVars, R7), &highlight, &highlight.list_offset);
    R1 = highlight.panel_row;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepSpawnFrontHitbox ── */
ObjectFlip read_object_flip(BattleObject *obj);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* ai_attackStepSpawnFrontHitbox (0810AFD4): on attack step 4 the AI spawns the hitbox in front
 * of the battle object. The step timer then counts down, and the scratch flag is set when it
 * reaches zero. */

enum {
    FRONT_HITBOX_STEP_INDEX = 4,               /* step at which the hitbox spawns */
    FRONT_HITBOX_EFFECT_HEIGHT = 0x10 << 16,   /* effect Z position, 16.16 fixed point */
    FRONT_HITBOX_EFFECT_FIRST_VARIANT = 0x16,  /* effect used by attack variant 0 */
    FRONT_HITBOX_EFFECT_OTHER_VARIANTS = 0x17, /* effect used by the other attack variants */
    FRONT_HITBOX_COLLISION_FLAGS = 0x705FF00,
    FRONT_HITBOX_COLLISION_FIRST_VARIANT = 4,  /* low collision bits for attack variant 0 */
    FRONT_HITBOX_COLLISION_OTHER_VARIANTS = 2, /* low collision bits for the other variants */
    FRONT_HITBOX_REGION_COLORS = 3
};

/* Spawns the effect and the collision region at the panel in front of the object. */
static void spawn_front_hitbox(BattleObject *object, AIAttackVars *attackVars, CollisionRegionResult *region) {
    u32 flip = read_object_flip(object).flipped;
    u32 effectElement = object->Element;
    u32 effectVariant = attackVars->AttackVariant;
    u32 effectParams = (flip << 8) | (effectElement << 16) |
                       (effectVariant == 0 ? FRONT_HITBOX_EFFECT_FIRST_VARIANT : FRONT_HITBOX_EFFECT_OTHER_VARIANTS);

    u32 facing = front_direction_of(object).facing_multiplier;
    u32 panelX = facing + object->PanelX;
    u32 panelY = object->PanelY;
    PanelPos_object_getCoordinatesForPanels pixels = panel_to_screen_coords(panelX, panelY);

    spawn_effect_object_0(pixels.x, pixels.y, FRONT_HITBOX_EFFECT_HEIGHT, effectParams);

    u32 collisionFlags =
        FRONT_HITBOX_COLLISION_FLAGS |
        (attackVars->AttackVariant == 0 ? FRONT_HITBOX_COLLISION_FIRST_VARIANT : FRONT_HITBOX_COLLISION_OTHER_VARIANTS);
    u32 regionElement = object->Element;
    u32 damage = attackVars->DamageAndExtraDamage;

    *region = spawn_collision_region_impl(panelX, panelY, regionElement, 0, collisionFlags, object, damage,
                                          FRONT_HITBOX_REGION_COLORS);
}

/* Advances the attack step and spawns the hitbox on step 4. Then counts down the step
 * timer and raises the scratch flag when it hits zero. Returns the values the adapter puts
 * back, which the caller sees unchanged. */
FrontHitboxRegs ai_attackStepSpawnFrontHitbox_body(BattleObject *object, AIAttackVars *attackVars, u32 savedR4,
                                                   u32 savedR6, CollisionRegionResult *region) {
    u32 stepIndex = attackVars->AttackStepIndex + 1;
    attackVars->AttackStepIndex = stepIndex;

    if (stepIndex == FRONT_HITBOX_STEP_INDEX) {
        spawn_front_hitbox(object, attackVars, region);
    }

    u32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer == 0) {
        attackVars->ScratchVarWord = 1;
    }

    FrontHitboxRegs regs = {savedR4, savedR6, (uintptr_t)attackVars};
    return regs;
}

/* Thin entry point. The spawn calls may change r4 to r7, so they are restored here.
 * r1, r2 and r3 take the collision region's results when it provides them. */
Next ai_attackStepSpawnFrontHitbox(void) {
    CollisionRegionResult region = REGION_NOT_SPAWNED;
    u32 object = R5;
    FrontHitboxRegs regs =
        ai_attackStepSpawnFrontHitbox_body(G(BattleObject, R5), G(AIAttackVars, R7), R4, R6, &region);
    R3 = (R3 & ~region.done_mask) | region.element, R1 = (R1 & ~region.done_mask) | region.panel_x,
    R2 = (R2 & ~region.done_mask) | region.panel_y;
    R4 = regs.r4;
    R5 = object;
    R6 = regs.r6, R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchExitStep_810B042 ── */
AttackExitCheck check_attack_exit(BattleObject *object, AIAttackVars *vars, u32 dispatch_arg, u32 substep_address,
                                  u32 substep_value, u32 ai_data);

/* AttackStep is a byte offset into the attack handler table. */
enum { HANDLER_STEP_EXIT_ON_SCRATCH = 0 };

/* Run the attack handler selected by the attack's AttackStep byte (the table's
 * one entry exits the attack step on scratch).
 * attack_exit_value is set from the last attack_step_exit_on_scratch call; it stays as it is when there is none. */
static AttackStepExit run_attack_step_handler_sub_810B042(u32 dispatch_arg, BattleObject *obj, u32 attack_vars,
                                                          AIAttackVars *vars, u32 *attack_exit_value) {
    AttackStepExit result = {0};

    switch (vars->AttackStep) {
    case HANDLER_STEP_EXIT_ON_SCRATCH:
        AttackExitCheck exit_check = check_attack_exit(obj, vars, dispatch_arg, 0, 0, 0);
        *attack_exit_value = exit_check.handed_on.panel_or_handler;
        result = exit_check.exit;
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
    return result;
}

/* ai_attackDispatchExitStep_810B042(r7 = AI attack vars); r6 is kept across the handler. */
Next ai_attackDispatchExitStep_810B042(void) {
    u32 saved_r6 = R6;
    AttackStepExit result = run_attack_step_handler_sub_810B042(R2, G(BattleObject, R5), R7, G(AIAttackVars, R7), &R1);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepExitOnScratch ── */
IntroAnimResult dispatch_attack_substep(BattleObject *object, AIAttackVars *attackVars, u32 listArgument,
                                        u32 incomingAddress, u32 callerScratch, u32 callerKept);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* The step's flag values and what its last routine hands on to the step's caller. */

/* Run the current attack sub-step; once it has set the scratch variable,
 * leave the attack state. */
AttackExitCheck check_attack_exit(BattleObject *object, AIAttackVars *vars, u32 dispatch_arg, u32 substep_address,
                                  u32 substep_value, u32 ai_data) {
    AttackExitCheck check;
    check.handed_on = dispatch_attack_substep(object, vars, dispatch_arg, substep_address, substep_value, ai_data);
    /* the scratch variable is a 32-bit word: ScratchVar is the low half,
     * Unk_32 the high half */
    u32 exit_request = vars->ScratchVar | (vars->Unk_32 << 16);

    check.exit.result = 0;
    check.exit.cmp_a = 0;
    check.exit.nz_value = 0;
    if (exit_request == 0) {
        /* keep attacking: flags are those of comparing 0 with 0 */
        check.exit.cmp_b = 0;
    } else {
        ExitAttackResult done = exit_attack_state_object_exitAttackState(object);
        /* comparing 0 with 1 clears the carry, comparing 0 with 0 sets it */
        check.exit.cmp_b = done.carry ? 0 : 1;
        /* the exit hands on the address of the data it last worked on */
        check.handed_on = (IntroAnimResult){done.ai_or_collision_data};
    }
    return check;
}

/* The same step for callers that hold the object as an address number. */
AttackStepExit attack_step_exit_on_scratch(u32 dispatch_arg, BattleObject *obj, u32 attack_vars, AIAttackVars *vars) {
    (void)attack_vars; /* vars is the same block */
    return check_attack_exit(obj, vars, dispatch_arg, 0, 0, 0).exit;
}

Next ai_attackStepExitOnScratch(void) {
    u32 object = R5;
    AttackExitCheck check = check_attack_exit(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, R4, R6);
    R1 = check.handed_on.panel_or_handler;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchAttackByHitElement_810B06A ── */
u32 start_slide_lunge_attack(BattleObject *object, AIAttackVars *attackVars);
void lunge_toward_target_panel(BattleObject *object, AIAttackVars *attack, u32 *leftover_row, u32 *leftover_mask);
u32 ai_set_attack_target_panel(BattleObject *object, AIAttackVars *vars, u32 list_argument, u32 substep_address,
                               u32 step_work_value, u32 step_saved_value);
ExitAttackResult end_attack_into_move(BattleObject *object);

/* Byte offsets into the attack-step jump table (off_810B07C). */
enum {
    STEP_SLIDE_LUNGE_START = 0x0,
    STEP_LUNGE_TO_PANEL = 0x4,
    STEP_SET_TARGET_PANEL = 0x8,
    STEP_LUNGE_TO_NEW_PANEL = 0xC,
    STEP_END_INTO_MOVE = 0x10
};

/* Run the attack-action handler selected by the AttackStep byte of the AI
 * attack vars.  Returns the value the handler produces; a handler that
 * produces none leaves the handler's table address. */
static u32 run_attack_action(BattleObject *object, AIAttackVars *attack_vars, u32 list_argument, u32 substep_address,
                             u32 step_work_value, u32 step_saved_value) {
    u32 step = attack_vars->AttackStep;
    u32 result = off_810B07C[step / sizeof(*off_810B07C)];
    u32 lunge_mask = substep_address;

    switch (step) {
    case STEP_SLIDE_LUNGE_START:
        result = start_slide_lunge_attack(object, attack_vars);
        break;
    case STEP_LUNGE_TO_PANEL:
    case STEP_LUNGE_TO_NEW_PANEL:
        lunge_toward_target_panel(object, attack_vars, &result, &lunge_mask);
        break;
    case STEP_SET_TARGET_PANEL:
        result = ai_set_attack_target_panel(object, attack_vars, list_argument, substep_address, step_work_value,
                                            step_saved_value);
        break;
    case STEP_END_INTO_MOVE:
        result = end_attack_into_move(object).ai_or_collision_data;
        break;
    default:
        break; /* past the table: out of domain */
    }
    return result;
}

/* battle_dispatchAttackByHitElement_810B06A (r7 = AI attack vars) -> r1 */
Next battle_dispatchAttackByHitElement_810B06A(void) {
    u32 object = R5, savedR6 = R6, returnAddr = LR;
    R1 = run_attack_action(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, R4, R6);
    R5 = object;
    R6 = savedR6;
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── ai_slideLungeAttackStart ── */
bool object_can_move(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void lunge_toward_target_panel(BattleObject *object, AIAttackVars *attack, u32 *leftover_row, u32 *leftover_mask);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Start a sliding lunge: end the attack if the object is immobile, else remember
 * the starting panel and begin dashing toward the target.
 * Returns the leftover value of the last step taken. */
u32 start_slide_lunge_attack(BattleObject *object, AIAttackVars *attackVars) {
    if (!object_can_move(object)) {
        return exit_attack_state_object_exitAttackState(object).ai_or_collision_data;
    }

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* Save the starting panel before lunging toward the target. */
    u32 panelX = object->PanelX;
    u32 shiftedPanelY = object->PanelY << 4;
    attackVars->Unk_40 = panelX | shiftedPanelY;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    u32 leftoverRow = shiftedPanelY;
    u32 leftoverMask = 0;
    lunge_toward_target_panel(object, attackVars, &leftoverRow, &leftoverMask);
    return leftoverRow;
}

Next ai_slideLungeAttackStart(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, returnAddr = LR;
    R1 = start_slide_lunge_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── ai_lungeTowardTargetPanel ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_collision_panels_to_current(BattleObject *object_addr);

/* One tick of the lunge: slide toward the adjacent panel in the target's direction.
 * leftover_row and leftover_mask receive the values the attack step leaves behind for its caller;
 * on paths that do not produce one, it is left as it is (or as a callee left it). */
void lunge_toward_target_panel(BattleObject *object, AIAttackVars *attack, u32 *leftover_row, u32 *leftover_mask) {
    enum { LUNGE_SPEED = 0x80000, LUNGE_TIMER = 5, LUNGE_MIDPOINT = LUNGE_TIMER >> 1, ATTACK_STEP_SIZE = 4 };

    if (attack->StepInitialized == 0) {
        attack->StepInitialized = 1;

        u32 panel_x = object->PanelX;
        u32 target_x = attack->TargetPanelX;

        /* Advance the attack state if already in the target column. */
        if (target_x == panel_x) {
            attack->StepAndInitFlag = attack->AttackStep + ATTACK_STEP_SIZE;
            *leftover_row = 0;
            *leftover_mask = 1;
            return;
        }

        /* Check the adjacent panel in the direction of the target. */
        s32 direction = target_x < panel_x ? -1 : 1;
        object->XVelocity = direction * LUNGE_SPEED;

        u32 next_x = panel_x + direction;
        u32 next_y = object->PanelY;
        u32 wanted_set = attack->AiAttackParamWord;
        u32 wanted_clear = attack->PanelParamFlags2;
        *leftover_mask = wanted_clear;
        PanelCheckResult_object_checkPanelParameters check =
            check_panel_flags(next_x, next_y, wanted_set, wanted_clear);

        if (check.result == 0) {
            attack->StepAndInitFlag = attack->AttackStep + ATTACK_STEP_SIZE;
            *leftover_row = next_y;
            return;
        }

        /* Reserve the destination for the duration of the lunge. */
        object->FuturePanelX = next_x;
        object->FuturePanelY = next_y;
        reserve_panel(next_x, next_y, (ObjectHeader *)object);

        attack->ChargeCycles = LUNGE_TIMER;
        attack->ScratchPointerOrPanel = LUNGE_MIDPOINT;
    }

    u32 velocity = object->XVelocity;
    object->XCoord = object->XCoord + velocity;

    /* Update collision panels halfway through the lunge. */
    u32 timer = attack->ChargeCycles;
    u32 midpoint = attack->ScratchPointerOrPanel;
    *leftover_row = midpoint;

    if (timer == midpoint) {
        set_panels_from_object(object);
        update_collision_panels_object_updateCollisionPanels(object);
    }

    if (attack->ChargeCycles-- != 0) {
        return;
    }

    /* Finish on the reserved panel and snap to its center. */
    u32 destination_x = object->FuturePanelX;
    object->PanelX = destination_x;
    u32 destination_y = object->FuturePanelY;
    object->PanelY = destination_y;

    remove_panel_reserve(destination_x, destination_y, (uintptr_t)object);
    set_coordinates_from_panels(object);
    *leftover_row = set_collision_panels_to_current(object);
    attack->StepInitialized = 0;
}

Next ai_lungeTowardTargetPanel(void) {
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    u32 return_addr = LR;
    lunge_toward_target_panel(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_setAttackTargetPanel ── */
IntroAnimResult dispatch_attack_substep(BattleObject *object, AIAttackVars *attackVars, u32 listArgument,
                                        u32 incomingAddress, u32 callerScratch, u32 callerKept);

enum { TARGET_PANEL_X_MASK = 0x7 };

/* Run the current attack sub-step, then unpack the target panel if the sub-step has selected one.
 * Returns the panel row when it was unpacked, else what the sub-step reported. */
u32 ai_set_attack_target_panel(BattleObject *object, AIAttackVars *vars, u32 list_argument, u32 substep_address,
                               u32 step_work_value, u32 step_saved_value) {
    IntroAnimResult step =
        dispatch_attack_substep(object, vars, list_argument, substep_address, step_work_value, step_saved_value);

    /* The "target selected" word spans ScratchVar and Unk_32. */
    u32 target_selected;
    __builtin_memcpy(&target_selected, &vars->ScratchVar, sizeof(target_selected));
    if (target_selected == 0) {
        return step.panel_or_handler;
    }

    u32 packed_panel = vars->Unk_40;
    u32 panel_y = packed_panel >> 4;

    vars->TargetPanelX = packed_panel & TARGET_PANEL_X_MASK;
    vars->TargetPanelY = panel_y;

    /* Set AttackStep and clear StepInitialized in one halfword store. */
    u16 step_and_initialized = AI_ATTACK_STEP_INTRO;
    __builtin_memcpy(&vars->AttackStep, &step_and_initialized, sizeof(step_and_initialized));

    return panel_y;
}

Next ai_setAttackTargetPanel(void) {
    u32 object = R5;
    R1 = ai_set_attack_target_panel(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, R4, R6);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_endAttackIntoMove ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Object flag cleared when the attack hands over to movement. */
#define END_ATTACK_CLEARED_FLAG 0x40u

/* Finish the current attack and go straight into a move: update the battle
 * object's flags, then leave the attack state. Returns what leaving the attack
 * state reports, which the callers read. */
ExitAttackResult end_attack_into_move(BattleObject *object) {
    clear_object_flags(END_ATTACK_CLEARED_FLAG, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    return exit_attack_state_object_exitAttackState(object);
}

/* Adapter: the battle object comes in; the results are those of leaving the
 * attack state, where the second output keeps its value if the mask says so. */
Next ai_endAttackIntoMove(void) {
    ExitAttackResult result = end_attack_into_move(G(BattleObject, R5));
    R1 = result.ai_or_collision_data;
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchChargeDashStep_810B172 ── */
/* Byte offsets into the step table, held in the attack's AttackStep. */
enum {
    STEP_CHARGE_AT_TARGET_PANEL = 0,
    STEP_DASH_CHARGE_TICK = 4,
    STEP_SPAWN_SWEEP_EFFECT = 8,
    STEP_FINISH_CHARGE_START_DASH = 12,
    STEP_EXIT_ON_TIMER = 16
};

void attack_charge_at_target_panel(BattleObject *battle_object, AIAttackVars *ai_vars, u32 *exit_data);
DashChargeTickResult dash_attack_charge_tick(BattleObject *obj, AIAttackVars *attackVars, u32 sweepParam,
                                             u32 callerAttr, u32 callerParam, CollisionPanelsResult *panels);
SweepPanelResult spawn_sweep_panel_effect(BattleObject *object, AIAttackVars *attack, u32 list_argument);
DashFinishResult charge_finish_start_dash(AIAttackVars *attack_vars, BattleObject *obj, u32 caller_attr,
                                          u32 caller_param_a, u32 *collision_data, u32 *object_flags,
                                          CollisionPanelsResult *panels);
AttackStepTimerTick_genericAI_exitAttackStateOnStepTimer tick_attack_step_timer_genericAI_exitAttackStateOnStepTimer(
    BattleObject *battle_object, AIAttackVars *attack_vars, u32 scratch);

/* Runs one step of the charge-and-dash attack, chosen by AttackStep.
 * step_data receives the step's table entry before the step runs, so the step
 * may replace it; the finishing and exiting steps hand back their own data there. */
static void dispatch_charge_dash_step(u32 sweep_param, u32 caller_attr, u32 caller_param, BattleObject *obj,
                                      AIAttackVars *attack_vars, u32 *step_data) {
    u32 step = attack_vars->AttackStep;
    /* the step byte is already a byte offset into the handler table */
    u32 handler = off_810B184[step / sizeof(*off_810B184)];
    *step_data = handler;

    switch (step) {
    case STEP_CHARGE_AT_TARGET_PANEL:
        attack_charge_at_target_panel(obj, attack_vars, step_data);
        break;
    case STEP_DASH_CHARGE_TICK: {
        CollisionPanelsResult panels = {0};
        DashChargeTickResult tick =
            dash_attack_charge_tick(obj, attack_vars, sweep_param, caller_attr, caller_param, &panels);
        if (tick.finished) {
            *step_data = tick.left_value;
        }
        break;
    }
    case STEP_SPAWN_SWEEP_EFFECT:
        *step_data = spawn_sweep_panel_effect(obj, attack_vars, sweep_param).left_value;
        break;
    case STEP_FINISH_CHARGE_START_DASH: {
        CollisionPanelsResult panels = {0};
        u32 collision_data = handler;
        u32 object_flags = sweep_param;
        charge_finish_start_dash(attack_vars, obj, caller_attr, caller_param, &collision_data, &object_flags, &panels);
        *step_data = collision_data;
        break;
    }
    case STEP_EXIT_ON_TIMER:
        *step_data = tick_attack_step_timer_genericAI_exitAttackStateOnStepTimer(obj, attack_vars, handler)
                         .exit.ai_or_collision_data;
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* ai_attackDispatchChargeDashStep_810B172(attack vars in the AI attack state). The object and
 * the saved value are held across the step and written back before returning. */
Next ai_attackDispatchChargeDashStep_810B172(void) {
    u32 object = R5, saved_r6 = R6, saved_r4 = R4;
    dispatch_charge_dash_step(R2, R4, R6, G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R5 = object, R6 = saved_r6;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeAtTargetPanel ── */
bool object_can_move(BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackChargeAtTargetPanel: 0810B198-0810B1F4 THUMB */

enum {
    CHARGE_PANEL_REQUIRED_FLAGS = 0x10,
    CHARGE_PANEL_FORBIDDEN_FLAGS = 0x0F880080,
    CHARGE_CYCLES_ai_attackChargeAtTargetPanel = 3,
    CHARGE_EFFECT_HEIGHT = 0x10 << 16, /* 16.16 fixed point */
    TARGET_CHARGE_EFFECT_PARAMS = 0x15
};

/* Start a charge at the panel in front of the target. If the object cannot move or that
 * panel is not valid, nothing is reserved and the attack is cancelled. exit_data receives the
 * address that cancelling the attack hands back; a started charge does not write it. */
void attack_charge_at_target_panel(BattleObject *battle_object, AIAttackVars *ai_vars, u32 *exit_data) {
    if (object_can_move(battle_object)) {
        /* Panel = target's panel offset by our facing direction. */
        u32 facing = front_direction_of(battle_object).facing_multiplier;
        BattleObject *target_obj = ai_vars->TargetObjectPtr;
        u32 panel_x = target_obj->PanelX - facing;
        u32 panel_y = target_obj->PanelY;
        u32 checked_index;

        if (test_panel_with_checked_index(panel_x, panel_y, CHARGE_PANEL_REQUIRED_FLAGS, CHARGE_PANEL_FORBIDDEN_FLAGS,
                                          &checked_index)
                .check.result != 0) {
            PanelPos_object_getCoordinatesForPanels coords;

            ai_vars->TargetPanelX = panel_x;
            ai_vars->TargetPanelY = panel_y;

            /* Reserve our current panel and lock sliding. */
            reserve_panel_with_lookup(battle_object->PanelX, battle_object->PanelY, (ObjectHeader *)battle_object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battle_object);
            ai_vars->ChargeCycles = CHARGE_CYCLES_ai_attackChargeAtTargetPanel;

            /* Spawn the charge effect at the target panel's screen coordinates. */
            coords = panel_to_screen_coords(ai_vars->TargetPanelX, ai_vars->TargetPanelY);
            *exit_data =
                spawn_effect_object_0_report(coords.x, coords.y, CHARGE_EFFECT_HEIGHT, TARGET_CHARGE_EFFECT_PARAMS)
                    .list_head_or_slot_map;

            ai_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
            return;
        }
    }

    /* Cancel the attack. */
    *exit_data = exit_attack_state_object_exitAttackState(battle_object).ai_or_collision_data;
}

/* ai_attackChargeAtTargetPanel(r5 = battle object, r7 = AI attack vars) -> r1; r4 to r7 are kept */
Next ai_attackChargeAtTargetPanel(void) {
    u32 attr = R4, object = R5, param = R6, vars = R7;
    attack_charge_at_target_panel(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R4 = attr;
    R5 = object;
    R6 = param;
    R7 = vars;
    RETURN_TO_CALLER();
}

/* ── ai_dashAttackChargeTick ── */
/* ai_dashAttackChargeTick: 0810B1F4-0810B21C
 * Counts down the dash attack's charge. When the charge runs out, the dash
 * effect spawns, the object moves onto the target panel, a sweep effect plays,
 * and the attack advances to the step after the charge.
 * The result holds the tick's value and the two operands of the compare that
 * gives the carry and overflow flags. */

DashEffectCallerValues spawn_dash_effect(BattleObject *parent, BattleObject *obj, u32 caller_attr, u32 caller_param_a,
                                         AIAttackVars *caller_param_b);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
SweepPanelResult spawn_sweep_panel_effect(BattleObject *object, AIAttackVars *attack, u32 list_argument);

enum { DASH_STEP_AFTER_CHARGE = 8 };

DashChargeTickResult dash_attack_charge_tick(BattleObject *obj, AIAttackVars *attackVars, u32 sweepParam,
                                             u32 callerAttr, u32 callerParam, CollisionPanelsResult *panels) {
    u32 cycles = attackVars->ChargeCycles;
    u32 remaining = cycles - 1;

    attackVars->ChargeCycles = remaining;
    if (remaining != 0) {
        /* Still charging: the flags are those of counting down by one. */
        return (DashChargeTickResult){remaining, cycles, 1, false, 0};
    }

    /* Charge finished: spawn the dash effect and move the object onto the target panel. */
    DashEffectCallerValues kept = spawn_dash_effect(obj, obj, callerAttr, callerParam, attackVars);
    AIAttackVars *vars = kept.param_b;

    obj->PanelX = vars->TargetPanelX;
    obj->PanelY = vars->TargetPanelY;

    set_coordinates_from_panels(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);
    SweepPanelResult sweep = spawn_sweep_panel_effect(obj, vars, sweepParam);

    vars->StepAndInitFlag = DASH_STEP_AFTER_CHARGE;

    /* The carry is clear when the sweep effect was spawned. */
    return (DashChargeTickResult){DASH_STEP_AFTER_CHARGE, 0, sweep.swept ? 1 : 0, true, sweep.left_value};
}

Next ai_dashAttackChargeTick(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 attr = R4, object = R5;
    DashChargeTickResult res = dash_attack_charge_tick(G(BattleObject, R5), G(AIAttackVars, R7), R2, R4, R6, &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = attr, R5 = object;
    R0 = res.timer_or_next_step, R1 = set_or_kept(res.finished, res.left_value, R1);
    SET_FLAGS_CMP(res.cmpA, res.cmpB);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_spawnDashEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_ai_spawnDashEffect(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);

/* ai_spawnDashEffect: spawn the dash illusion at the object's position.
 * The attribute word is the object's facing in bits 24-31, OR'd with 0x404.
 * The caller's values are handed back unchanged. */

#define DASH_EFFECT_ATTR_LOW 0x404u
#define DASH_EFFECT_PARAM_A  0x83E0u
#define DASH_EFFECT_PARAM_B  0x1010014u

DashEffectCallerValues spawn_dash_effect(BattleObject *parent, BattleObject *obj, u32 caller_attr, u32 caller_param_a,
                                         AIAttackVars *caller_param_b) {
    /* Facing decides the effect's direction, stored in the top byte. */
    u32 facing = call_object_getFlip_ai_spawnDashEffect(parent);
    u32 attr = (facing << 24) | DASH_EFFECT_ATTR_LOW;

    /* Each position is read as a full 32-bit word, wider than the 16-bit member. */
    u32 x = *(u32 *)&obj->X;
    u32 y = *(u32 *)&obj->YFraction;
    u32 z = *(u32 *)&obj->Z;

    spawn_illusion_object(x, y, z, attr, parent, DASH_EFFECT_PARAM_A, DASH_EFFECT_PARAM_B);

    DashEffectCallerValues kept = {caller_attr, caller_param_a, caller_param_b};
    return kept;
}

Next ai_spawnDashEffect(void) {
    u32 object = R5;
    DashEffectCallerValues kept =
        spawn_dash_effect(G(BattleObject, R5), G(BattleObject, R5), R4, R6, G(AIAttackVars, R7));
    R4 = kept.attr;
    R5 = object;
    R6 = kept.param_a;
    R7 = (u32)(uintptr_t)kept.param_b;
    RETURN_TO_CALLER();
}

/* ── battle_spawnSweepPanelEffect ── */
IntroAnimResult dispatch_attack_substep(BattleObject *object, AIAttackVars *attackVars, u32 listArgument,
                                        u32 incomingAddress, u32 callerScratch, u32 callerKept);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

enum { SWEEP_EFFECT_Z = 0x10 << 16, SWEEP_EFFECT_PARAMS = 0x15, FRAMES_AFTER_SWEEP = 3, STEP_AFTER_SWEEP = 0x0C };

/* Run the attack's current sub-step; once it asks for the sweep, show the effect on the target panel and go on. Returns
 * whether it did. */
SweepPanelResult spawn_sweep_panel_effect(BattleObject *object, AIAttackVars *attack, u32 list_argument) {
    u32 left_value = dispatch_attack_substep(object, attack, list_argument, 0, 0, 0).panel_or_handler;
    if (attack->ScratchVarWord == 0) {
        return (SweepPanelResult){false, left_value};
    }
    PanelPos_object_getCoordinatesForPanels position =
        panel_to_screen_coords(object->FuturePanelX, object->FuturePanelY);
    left_value =
        spawn_effect_object_0_report(position.x, position.y, SWEEP_EFFECT_Z, SWEEP_EFFECT_PARAMS).list_head_or_slot_map;
    attack->ChargeCycles = FRAMES_AFTER_SWEEP;
    attack->StepAndInitFlag = STEP_AFTER_SWEEP;
    return (SweepPanelResult){true, left_value};
}

Next battle_spawnSweepPanelEffect(void) {
    R1 = spawn_sweep_panel_effect(G(BattleObject, R5), G(AIAttackVars, R7), R2).left_value;
    RETURN_TO_CALLER();
}

/* ── ai_attackFinishChargeStartDash ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
DashEffectCallerValues spawn_dash_effect(BattleObject *parent, BattleObject *obj, u32 caller_attr, u32 caller_param_a,
                                         AIAttackVars *caller_param_b);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    DASH_ATTACK_STEP = 0x10,         /* attack step of the dash, also the result of the step that starts it */
    DASH_CLEARED_OBJECT_FLAGS = 0x40 /* ObjectFlags1 bits dropped when the dash starts */
};

/* CMP operands for the flags of the dash-start path: N, Z, C and V all clear. */
static const u32 DASH_FLAGS_CMP_LHS = 8;
static const u32 DASH_FLAGS_CMP_RHS = 0xFFFFFFF8u;

/* ai_attackFinishChargeStartDash (0810B270): count down the charge. When it runs
 * out, spawn the dash effect, snap the object onto its future panel and start moving.
 * Returns the value for the result and the CMP operands for the flags:
 *  - still charging: the countdown's subtraction, the same flags as CMP(old cycles, 1);
 *  - dash started:   the attack step, with all flags clear.
 * collision_data and object_flags change only when the dash starts: they receive what
 * setting the moving flag returns. */
DashFinishResult charge_finish_start_dash(AIAttackVars *attack_vars, BattleObject *obj, u32 caller_attr,
                                          u32 caller_param_a, u32 *collision_data, u32 *object_flags,
                                          CollisionPanelsResult *panels) {
    DashFinishResult out;

    u32 charge_cycles = attack_vars->ChargeCycles;
    u32 remaining = charge_cycles - 1;
    attack_vars->ChargeCycles = remaining;

    if (remaining != 0) {
        /* Still charging. */
        out.result = remaining;
        out.flag_lhs = charge_cycles;
        out.flag_rhs = 1;
        return out;
    }

    /* Charge finished: start the dash. */
    spawn_dash_effect(obj, obj, caller_attr, caller_param_a, attack_vars);

    /* Move the object onto the panel it was heading for. */
    u32 future_x = obj->FuturePanelX;
    obj->PanelX = future_x;
    u32 future_y = obj->FuturePanelY;
    obj->PanelY = future_y;
    remove_panel_reserve(future_x, future_y, (uintptr_t)obj);
    set_coordinates_from_panels(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);

    obj->CurAnim = 0;
    clear_object_flags(DASH_CLEARED_OBJECT_FLAGS, obj);
    SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    *collision_data = (uintptr_t)moving.collisionData;
    *object_flags = moving.flags;

    /* Start the attack's step timer and set the attack step. The original stores
     * one 16-bit value at AttackStep, which covers AttackStep (low byte) and
     * StepInitialized (high byte). */
    attack_vars->StepTimer = attack_vars->AttackDuration;
    attack_vars->AttackStep = DASH_ATTACK_STEP;
    attack_vars->StepInitialized = 0;

    out.result = DASH_ATTACK_STEP;
    out.flag_lhs = DASH_FLAGS_CMP_LHS;
    out.flag_rhs = DASH_FLAGS_CMP_RHS;
    return out;
}

/* ai_attackFinishChargeStartDash: the battle object and attack vars come in through
 * the registers; the result and flags go back out the same way. The caller's saved
 * values are held across the call and put back. */
Next ai_attackFinishChargeStartDash(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 attr = R4, object = R5, param_a = R6, vars = R7, return_addr = LR;
    u32 collision_data = R1, object_flags = R2;
    DashFinishResult res = charge_finish_start_dash(G(AIAttackVars, R7), G(BattleObject, R5), attr, param_a,
                                                    &collision_data, &object_flags, &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R0 = res.result, R1 = collision_data, R2 = object_flags;
    R4 = attr, R5 = object, R6 = param_a, R7 = vars, LR = return_addr;
    SET_FLAGS_CMP(res.flag_lhs, res.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── genericAI_exitAttackStateOnStepTimer ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define KEEP_ALL_BITS_genericAI_exitAttackStateOnStepTimer                                                             \
    0xFFFFFFFF                      /* keep mask that leaves the caller's values as they were */
#define COUNTDOWN_ADDEND 0xFFFFFFFF /* adding it counts down by one, with the same flags */

/* What one tick of the attack step timer leaves for the caller. */

/* Counts down the attack step timer. When it reaches zero, leaves the attack state.
 * The incoming scratch value is handed back unchanged while the timer is still running. */
AttackStepTimerTick_genericAI_exitAttackStateOnStepTimer tick_attack_step_timer_genericAI_exitAttackStateOnStepTimer(
    BattleObject *battle_object, AIAttackVars *attack_vars, u32 scratch) {
    u32 timer = attack_vars->StepTimer;
    u32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;

    if (remaining != 0) {
        /* nothing is added to the caller's values */
        ExitAttackResult untouched = {scratch, 0, KEEP_ALL_BITS_genericAI_exitAttackStateOnStepTimer, 0, 0};
        AttackStepTimerTick_genericAI_exitAttackStateOnStepTimer counting = {remaining, timer, COUNTDOWN_ADDEND,
                                                                             untouched};
        return counting;
    }

    ExitAttackResult exit = exit_attack_state_object_exitAttackState(battle_object);
    AttackStepTimerTick_genericAI_exitAttackStateOnStepTimer expired = {0, 0u - exit.carry, exit.carry, exit};
    return expired;
}

Next genericAI_exitAttackStateOnStepTimer(void) {
    AttackStepTimerTick_genericAI_exitAttackStateOnStepTimer tick =
        tick_attack_step_timer_genericAI_exitAttackStateOnStepTimer(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = tick.exit.ai_or_collision_data;
    RETURN_TO_CALLER();
}

/* ── spawn_allyWithRandomDir_810B30C ── */
enum {
    ALLY_SPAWN_PARAMS = 0x7000404, /* parameter word of the spawned ally object */
    ALLY_SPAWN_EXTRA_VAR1 = 0xFF   /* initial value of the ally's second extra variable */
};

ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent);
PositiveRngResult step_positive_rng(void);

void set_object_extra_flag(BattleObject *object);
/* generated wrapper: battle_setObjectExtraFlagC_80C46C6 calls its typed function set_object_extra_flag directly (C values, no guest registers) */
static inline void call_sub_80C46C6(BattleObject *object) {
    set_object_extra_flag(object);
}

/* Spawn a generic type-1 ally for a battle object, pick a random movement direction (−1 or +1 from RNG
 * bit 0), and clear a status halfword at 0x6C. Returns the old RNG seed's sign bit, which the RNG step
 * hands back. */
static u32 init_battle_obj(u32 spawn_x, BattleObject *obj) {
    ChildSpawn spawn = spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(spawn_x, 0, ALLY_SPAWN_EXTRA_VAR1,
                                                                                ALLY_SPAWN_PARAMS, obj);
    obj->ExtraWord60 = (uintptr_t)spawn.object;

    /* Post-spawn hook. */
    call_sub_80C46C6(spawn.object);

    /* Direction: bit 0 of positive RNG → (0 or 2) - 1 = −1 or +1. */
    PositiveRngResult rng = step_positive_rng();
    obj->ExtraWord68 = ((rng.value & 1) << 1) - 1;

    /* Clear the status halfword. */
    obj->ExtraHalf6c = 0;

    return rng.seed_sign;
}

Next spawn_allyWithRandomDir_810B30C(void) {
    R3 = init_battle_obj(R1, G(BattleObject, R5));
    R4 = ALLY_SPAWN_PARAMS;
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateExtraVarsCall ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_setObjectStateActionPhase8_impl(BattleObject *object);
/* generated wrapper: battle_setObjectStateActionPhase8 calls its typed function battle_setObjectStateActionPhase8_impl directly (C values, no guest registers) */
static inline void call_battle_setObjectStateActionPhase8(BattleObject *object) {
    battle_setObjectStateActionPhase8_impl(object);
}

void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* battle_objectUpdateExtraVarsCall: 0810B338-0810B350 THUMB, bn6f asm31.s:185489.
 * If the object is in phase 0 and has extra vars, run its state action once,
 * then always run the phase dispatcher. The other arguments are not used here:
 * they are handed on unchanged to the dispatcher. */
static void update_object_extra_vars_and_dispatch(BattleObject *object, u32 dispatchParam, u32 dispatchExtra) {
    if (object->CurPhase == 0) {
        BattleObject *extraVars = object->ExtraObject60;
        if (extraVars != 0) {

            call_battle_setObjectStateActionPhase8(extraVars);
        }
    }
    update_object_dispatch_phase(object, dispatchParam, dispatchExtra);
}

/* Thin adapter. */
Next battle_objectUpdateExtraVarsCall(void) {
    u32 caller_r5 = R5;
    update_object_extra_vars_and_dispatch(G(BattleObject, R5), R2, R3);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchStateScriptStep_810B350 ── */
/* the handlers of off_810B364 (typed functions, called directly) */
u32 try_start_attack_sub_810B36C(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack);
u32 wait_then_reset_script(BattleObject *battleObj, AIState *aiState);

/* Selectors of off_810B364 (a byte offset; the ROM words, in order: 0x0810b36d, 0x0810b3cd). */
enum {
    RUN_AI_SWORDY_TRY_CHIP_ELSE_RUN_VERSION_HANDLER_810B36C = 0,
    RUN_AI_WAIT_THEN_RESET_SCRIPT = 4,
};

/* Reads the AI state's script id, looks up its handler in the table (indexed by the
 * raw byte, not scaled) and runs it. Ids 0 and 4 select ai_swordyTryChipElseRunVersionHandler_810B36C and
 * ai_waitThenResetScript. */
static void run_ai_script_ai_dispatchStateScriptStep_810B350(AIState *aiState, AIData *ai_data, BattleObject *object,
                                                             AIAttackVars *attack_vars, u32 *last_value) {
    u32 scriptId = aiState->ScriptId;
    *last_value =
        off_810B364[scriptId / sizeof(*off_810B364)]; /* the original enters the handler with this in the register */
    switch (scriptId) {
    case RUN_AI_SWORDY_TRY_CHIP_ELSE_RUN_VERSION_HANDLER_810B36C: {
        *last_value = try_start_attack_sub_810B36C(ai_data, object, aiState, attack_vars);
        break;
    }
    case RUN_AI_WAIT_THEN_RESET_SCRIPT: {
        u32 res = wait_then_reset_script(object, aiState);
        *last_value = res;
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x206cb500) */
        break;
    }
}

/* ai_dispatchStateScriptStep_810B350(r6 = AI state): run the script handler selected by its script id. */
Next ai_dispatchStateScriptStep_810B350(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    run_ai_script_ai_dispatchStateScriptStep_810B350(G(AIState, R6), G(AIData, R4), G(BattleObject, R5),
                                                     G(AIAttackVars, R7), &R1);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_swordyTryChipElseRunVersionHandler_810B36C ── */
u32 swordy_choose_and_begin_attack(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars,
                                   u32 previous_value);
SwordyStartAttackResult swordy_try_start_attack(BattleObject *obj, AIData *ai_data, AIAttackVars *attack_vars,
                                                u32 ai_address, const s8 *panel_offsets);
u32 choose_swordy_attack(BattleObject *object, AIData *ai_data, AIState *ai_state, AIAttackVars *attack_vars);
ChipUseOutcome try_use_selected_chip(BattleObject *object, AIAttackVars *attack_vars);
u32 object_read_flags(BattleObject *object);

enum {
    OBJECT_FLAG_ATTACK_AGAIN = 0x8000, /* with this flag, the object attacks even when nothing else was chosen */
    SCRIPT_ID_ATTACK = 4
};

/* The Swordy versions: indices of off_810B3B4 (ai_swordyChooseAttack_810B3E4, ai_swordyTryStartAttack,
 * aiSwordy_selectTurnAction_810B49C, and the same three again) */
enum {
    SWORDY_VERSION_1 = 0,
    SWORDY_VERSION_2 = 1,
    SWORDY_VERSION_3 = 2,
    SWORDY_VERSION_1_EX = 3,
    SWORDY_VERSION_2_EX = 4,
    SWORDY_VERSION_3_EX = 5
};

/* Choose what this version of the Swordy does now. Returns what the choice leaves for the caller. */
static u32 run_swordy_version(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack) {
    u32 left_value = off_810B3B4[ai_data->Version_16];
    switch (ai_data->Version_16) {
    case SWORDY_VERSION_1:
    case SWORDY_VERSION_1_EX:
        left_value = swordy_choose_and_begin_attack(ai_data, object, ai_state, attack, left_value);
        break;
    case SWORDY_VERSION_2:
    case SWORDY_VERSION_2_EX: {
        SwordyStartAttackResult result =
            swordy_try_start_attack(object, ai_data, attack, (uintptr_t)ai_state, swordy_neighbour_offsets);
        if (result.panel_y_mask != 0) {
            left_value = result.panel_y;
        }
        break;
    }
    case SWORDY_VERSION_3:
    case SWORDY_VERSION_3_EX:
        left_value = choose_swordy_attack(object, ai_data, ai_state, attack);
        break;
    default: /* no such version in the table */
        break;
    }
    return left_value;
}

/* The Swordy's turn: use the selected chip, or else let its version choose. When nothing was chosen and the object has the
 * flag for it, go to the attack script. Returns what the last call leaves for the caller. */
u32 try_start_attack_sub_810B36C(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack) {
    object->ExtraHalf6c = 0;
    object->ExtraWord64 = 0;
    ChipUseOutcome chip = try_use_selected_chip(object, attack);
    if (chip.used != 0) {
        return chip.chip_stat;
    }
    u32 left_value = run_swordy_version(ai_data, object, ai_state, attack);
    if (object->ExtraWord64 != 0) {
        return left_value;
    }
    if (object_read_flags(object) & OBJECT_FLAG_ATTACK_AGAIN) {
        ai_state->ScriptId = SCRIPT_ID_ATTACK;
    }
    return OBJECT_FLAG_ATTACK_AGAIN;
}

Next ai_swordyTryChipElseRunVersionHandler_810B36C(void) {
    R1 = try_start_attack_sub_810B36C(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_waitThenResetScript ── */
enum { WAIT_TIMER_LIMIT = 60 };

/* Layout of BattleObject.ExtraVars used by this AI script step. */
typedef struct {
    u8 pad_00[4];
    u32 unk_04;
    u8 pad_08[4];
    u16 WaitTimer;
} AIWaitVars;

/* Idle for 60 frames, then reset the AI script to script 0. */
u32 wait_then_reset_script(BattleObject *battleObj, AIState *aiState) {
    AIWaitVars *vars = (AIWaitVars *)battleObj->ExtraVars;
    u32 res;

    /* Clear the extra variable used by this AI. */
    vars->unk_04 = 0;

    /* Keep the full incremented count when the stored timer wraps. */
    res = vars->WaitTimer + 1;
    vars->WaitTimer = res;

    if (res < WAIT_TIMER_LIMIT) {
        return res;
    }

    aiState->ScriptId = 0;

    /* Comparing the limit with itself preserves carry and sets zero. */
    return res;
}

Next ai_waitThenResetScript(void) {
    u32 res = wait_then_reset_script(G(BattleObject, R5), G(AIState, R6));
    R1 = res;
    RETURN_TO_CALLER();
}

/* ── ai_swordyChooseAttack_810B3E4 ── */
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);
/* Mask that keeps every bit of a value */
#define KEEP_ALL_BITS_ai_swordyChooseAttack_810B3E4 0xFFFFFFFFu
u32 scan_actors_with_param64(BattleObject *actor);

/* Swordy attack choice: if the actor scan finds nothing and the panel ahead is reachable,
 * configure an attack and set its action. Otherwise pick a target panel and begin the attack. */

FrontDirection front_direction_of(BattleObject *obj);
u32 ai_checkPanelReachMask_impl(u32 panelData, u32 panelInfo, BattleObject *object);
u32 configure_ai_attack(u32 mode, AIData *ai_data, BattleObject *battle_obj, AIAttackVars *ai_attack_vars,
                        u32 seed_sign_in);
u32 set_attack_zero(u32 attack, BattleObject *object);
u32 object_read_flags(BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 ai_pick_panel_by_team_flag(BattleObject *battle_object, const u32 *param_table,
                                                                  const s8 *panel_offsets);
FrontPanelCheckedResult getFrontPanelParamChecked(BattleObject *obj, BattleObject *obj_addr, u32 unchanged_a,
                                                  BattleObject *unchanged_b);
PanelCheckResult_ai_swordyTryStepOrFlipDir swordy_try_step_or_flip_dir(BattleObject *obj);
AiAttackStepResult ai_swordy_begin_attack_impl(u32 target_panel_x, u32 target_panel_y, AIData *ai_data,
                                               AIAttackVars *attack_vars, BattleObject *object, u32 ai_address);

#define PANEL_FLAG_PICK_MASK 0xA000u /* object flag bits that select the team-panel pick */

enum {
    REACHABLE_ATTACK_ACTION = 0xB, /* action set when the panel ahead is reachable */
};

/* What the decision leaves for the attack start. */
typedef struct {
    u32 target_x; /* 0: no attack to begin */
    u32 target_y;
    u32 target_y_mask;     /* all-ones: target_y is handed on; zero: left as the callees had it */
    u32 random_value;      /* pick quotient or attack configuration result */
    u32 random_value_mask; /* all-ones: random_value is handed on; zero: left as the callees had it */
} AttackChoice;

/* Reach mask of the panel ahead; 0 (not probed) when the scan found actors. */
static u32 probe_front_reach(BattleObject *obj) {
    u32 actor_count = scan_actors_with_param64(obj);
    if (actor_count != 0) {
        return 0;
    }

    u32 facing = front_direction_of(obj).facing_multiplier;
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    return ai_checkPanelReachMask_impl(facing + panel_x, panel_y, obj);
}

/* Set up the reachable-panel attack, or else choose a target panel: by team flag when the
 * object flags ask for it, otherwise the panel in front, otherwise after a step or turn. */
static AttackChoice choose_attack(u32 reach_mask, u32 seed, AIData *ai_data, BattleObject *obj,
                                  AIAttackVars *attack_vars, const u32 *param_table, const s8 *panel_offsets) {
    AttackChoice choice = {0, 0, 0, 0, 0};

    if (reach_mask != 0) {
        choice.random_value = configure_ai_attack(reach_mask, ai_data, obj, attack_vars, seed);
        choice.random_value_mask = KEEP_ALL_BITS_ai_swordyChooseAttack_810B3E4;
        choice.target_y = set_object_attack(obj, REACHABLE_ATTACK_ACTION, 0).targetClearValue;
        choice.target_y_mask = KEEP_ALL_BITS_ai_swordyChooseAttack_810B3E4;
        return choice;
    }

    if ((object_read_flags(obj) & PANEL_FLAG_PICK_MASK) != 0) {
        PanelFlagResult_panelFlagCheck_8015D80 pick = ai_pick_panel_by_team_flag(obj, param_table, panel_offsets);
        choice.target_x = pick.resultBits;
        choice.target_y = pick.pickedY;
        choice.target_y_mask = pick.keepMask;
        choice.random_value = pick.quotient;
        choice.random_value_mask = pick.keepMask;
        return choice;
    }

    FrontPanelCheckedResult front = getFrontPanelParamChecked(obj, obj, (uintptr_t)ai_data, obj);
    choice.target_x = front.panel_x;
    choice.target_y = front.panel_y;
    choice.target_y_mask = KEEP_ALL_BITS_ai_swordyChooseAttack_810B3E4;

    if (choice.target_x == 0) {
        PanelCheckResult_ai_swordyTryStepOrFlipDir step = swordy_try_step_or_flip_dir(obj);
        choice.target_x = step.panel_x;
        choice.target_y = step.panel_y;
    }
    return choice;
}

/* Start the swordy attack on the chosen panel, if there is one. Returns what the first attack step leaves,
 * or unstarted_value when there is no attack to start. */
static u32 begin_attack_on_target(u32 target_x, u32 target_y, AIData *ai_data, AIAttackVars *attack_vars,
                                  BattleObject *object, u32 ai_address, u32 unstarted_value) {
    if (target_x == 0) {
        return unstarted_value;
    }
    return ai_swordy_begin_attack_impl(target_x, target_y, ai_data, attack_vars, object, ai_address).step_value;
}

/* Choose the Swordy's attack and begin it. Returns what the last call leaves for the caller, or previous_value. */
u32 swordy_choose_and_begin_attack(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars,
                                   u32 previous_value) {
    AttackChoice choice = choose_attack(probe_front_reach(object), 0, ai_data, object, attack_vars, byte_810B6E0,
                                        swordy_neighbour_offsets);
    u32 unstarted_value = choice.target_y_mask != 0 ? choice.target_y : previous_value;
    return begin_attack_on_target(choice.target_x, choice.target_y, ai_data, attack_vars, object, (uintptr_t)ai_state,
                                  unstarted_value);
}

/* ai_swordyChooseAttack_810B3E4(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) -> r1 */
Next ai_swordyChooseAttack_810B3E4(void) {
    R1 = swordy_choose_and_begin_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_swordyTryStartAttack ── */
u32 scan_actors_with_param64(BattleObject *actor);
FrontDirection front_direction_of(BattleObject *obj);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);
u32 ai_checkPanelReachMask_impl(u32 panelData, u32 panelInfo, BattleObject *object);
u32 configure_ai_attack(u32 mode, AIData *ai_data, BattleObject *battle_obj, AIAttackVars *ai_attack_vars,
                        u32 seed_sign_in);
u32 set_attack_zero(u32 attack, BattleObject *object);
u32 object_read_flags(BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 ai_pick_panel_by_team_flag(BattleObject *battle_object, const u32 *param_table,
                                                                  const s8 *panel_offsets);
PanelCheckResult_ai_swordyTryStepOrFlipDir swordy_try_step_or_flip_dir(BattleObject *obj);
AiAttackStepResult ai_swordy_begin_attack_impl(u32 target_panel_x, u32 target_panel_y, AIData *ai_data,
                                               AIAttackVars *attack_vars, BattleObject *object, u32 ai_address);

enum {
    SWORDY_IN_REACH_ATTACK = 0xC,     /* attack started on a reachable target in the row */
    FLAGS_PICK_PANEL_BY_TEAM = 0xA000 /* object flags that select the team-flag panel pick */
};

/* ai_swordyTryStartAttack (0810B436): sword AI. Looks for a target panel in the
 * object's row and starts a sword attack if one is reachable. Otherwise it tries
 * a flagged panel pick or a step/flip, and starts the attack if that succeeds. */
SwordyStartAttackResult swordy_try_start_attack(BattleObject *obj, AIData *ai_data, AIAttackVars *attack_vars,
                                                u32 ai_address, const s8 *panel_offsets) {
    if (scan_actors_with_param64(obj) == 0) {
        /* No actor found: aim at the closest panel in this row, offset by facing. */
        u32 facing = front_direction_of(obj).facing_multiplier;
        u32 alliance = obj->Alliance;
        u32 panel_y = obj->PanelY;
        PanelParamPair row_args = get_alliance_dependent_panel_param_args(byte_810B6E0, obj);
        u32 target_panel_x = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
                                 alliance, panel_y, row_args.param, row_args.args, (uintptr_t)ai_data, obj)
                                 .search.position;

        if (target_panel_x != 0) {
            attack_vars->TargetPanelX = target_panel_x;
            u32 reach_mask = ai_checkPanelReachMask_impl(target_panel_x + facing, panel_y, obj);

            if (reach_mask != 0) {
                /* Target is reachable: configure the attack and store its parameters. */
                configure_ai_attack(reach_mask, ai_data, obj, attack_vars, row_args.args);
                PanelParamPair params = get_alliance_dependent_panel_param_args(byte_810B6E0, obj);
                attack_vars->AiAttackParamWord = params.param;
                attack_vars->PanelParamFlags2 = params.args;
                return (SwordyStartAttackResult){set_object_attack(obj, SWORDY_IN_REACH_ATTACK, 0).targetClearValue,
                                                 -1};
            }
        }
    }

    /* Fallback path (no target was set up above). */
    if ((object_read_flags(obj) & FLAGS_PICK_PANEL_BY_TEAM) != 0) {
        /* Flagged actor: pick a panel by team flag and attack from it if one is found. */
        PanelFlagResult_panelFlagCheck_8015D80 pick = ai_pick_panel_by_team_flag(obj, byte_810B6E0, panel_offsets);
        if (pick.resultBits != 0) {
            AiAttackStepResult begun =
                ai_swordy_begin_attack_impl(pick.resultBits, pick.pickedY, ai_data, attack_vars, obj, ai_address);
            return (SwordyStartAttackResult){begun.step_value, -1};
        }
        return (SwordyStartAttackResult){pick.pickedY, -1};
    }

    /* Otherwise step toward a target or flip facing; start the attack if that succeeds. */
    PanelCheckResult_ai_swordyTryStepOrFlipDir step = swordy_try_step_or_flip_dir(obj);
    if (step.panel_x != 0) {
        AiAttackStepResult begun =
            ai_swordy_begin_attack_impl(step.panel_x, step.panel_y, ai_data, attack_vars, obj, ai_address);
        return (SwordyStartAttackResult){begun.step_value, -1};
    }
    return (SwordyStartAttackResult){step.panel_y, -1};
}

/* ai_swordyTryStartAttack(r4 r5 r6 r7) -> r1 */
Next ai_swordyTryStartAttack(void) {
    u32 caller_r5 = R5;
    u32 entry_r6 = R6;
    SwordyStartAttackResult result =
        swordy_try_start_attack(G(BattleObject, R5), G(AIData, R4), G(AIAttackVars, R7), R6, G(s8, A_byte_810B6D4));
    R1 = (result.panel_y & result.panel_y_mask) | (R1 & ~result.panel_y_mask);
    R6 = entry_r6; /* the original restores r6 from its push on return */
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── aiSwordy_selectTurnAction_810B49C ── */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PanelFlagResult_panelFlagCheck_8015D80 ai_pick_panel_by_team_flag(BattleObject *battle_object, const u32 *param_table,
                                                                  const s8 *panel_offsets);
u32 configure_ai_attack(u32 mode, AIData *ai_data, BattleObject *battle_obj, AIAttackVars *ai_attack_vars,
                        u32 seed_sign_in);
MoveToPanelResult genericAI_movementRelated(BattleObject *object, AIAttackVars *vars);
u32 scan_actors_with_param64(BattleObject *actor);
PanelChoice_sub_810B65E choose_reserved_panel(BattleObject *target, BattleObject *object);

enum {
    AI_OBJECT_FLAGS_TEAM_PICK = 0xA000, /* object flags that select the picker for the panels around the object */
    SPECIAL_ATTACK_TURNS = 3,           /* turns without a match before the special attack */
    SWORDY_ACTION_WAIT = 9,
    SWORDY_ACTION_MOVE = 0xD,
    SWORDY_ACTION_SPECIAL = 0xE,
    SWORDY_WAIT_FRAMES = 0x50,
    SWORDY_MOVE_FRAMES = 0x3C,
    SWORDY_MOVE_VARIANT = 2,
    SWORDY_MOVE_BOOST = 0x14,
    SWORDY_MOVE_ANIM_FRAMES = 0x15,
    SWORDY_MOVE_COUNT = 3
};

/* Count the turns in which the actor scan finds no match; true when it is time for the special attack. */
static bool special_attack_is_due(BattleObject *object, AIState *ai_state) {
    if (scan_actors_with_param64(object) != 0) {
        return false;
    }
    u32 turns = ai_state->TurnCounter;
    ai_state->TurnCounter = turns + 1;
    return turns >= SPECIAL_ATTACK_TURNS;
}

/* Choose the action of a sword enemy's turn: the special attack, a move to a panel, or a wait when no panel is free.
 * All of them target the closest opposing object. Returns what the last call leaves for the caller. */
u32 choose_swordy_attack(BattleObject *object, AIData *ai_data, AIState *ai_state, AIAttackVars *attack_vars) {
    bool special = special_attack_is_due(object, ai_state);
    if (special) {
        configure_ai_attack(step_positive_rng().value & 1, ai_data, object, attack_vars, 0);
    }
    BattleObject *target = find_closest_enemy(object->Alliance ^ 1, object).object;
    attack_vars->TargetObjectPtr = target;
    if (special) {
        ai_state->TurnCounter = 0;
        return set_object_attack(object, SWORDY_ACTION_SPECIAL, 0).targetClearValue;
    }

    u32 column, row;
    u32 chooser;
    if (object_read_flags(object) & AI_OBJECT_FLAGS_TEAM_PICK) {
        PanelFlagResult_panelFlagCheck_8015D80 panel =
            ai_pick_panel_by_team_flag(object, byte_810B6E0, swordy_neighbour_offsets);
        column = panel.resultBits;
        row = panel.pickedY;
        chooser = A_ai_pickPanelByTeamFlag + 1;
    } else {
        /* The original passes the flag word it just read in place of the target (docs/ORIGINAL_BUGS.md 40). */
        PanelChoice_sub_810B65E panel = choose_reserved_panel(target, object);
        column = panel.column;
        row = panel.row;
        chooser = A_aiSwordy_pickRandomFreePanel_810B65E + 1;
    }
    if (column == 0) {
        attack_vars->StepTimer = SWORDY_WAIT_FRAMES;
        return set_object_attack(object, SWORDY_ACTION_WAIT, 0).targetClearValue;
    }

    attack_vars->TargetPanelX = column;
    attack_vars->TargetPanelY = row;
    attack_vars->PanelChooseCallback = chooser; /* picks the panels of the next moves */
    attack_vars->AttackDuration = SWORDY_MOVE_FRAMES;
    attack_vars->AttackVariant = SWORDY_MOVE_VARIANT;
    attack_vars->AttackBoost2 = SWORDY_MOVE_BOOST;
    attack_vars->TimerOrCycles = SWORDY_MOVE_ANIM_FRAMES;
    attack_vars->ScratchVarWord = SWORDY_MOVE_COUNT;
    attack_vars->AiAttackParamWord = SWORDY_MOVE_COUNT;
    set_object_attack(object, SWORDY_ACTION_MOVE, 0);
    return genericAI_movementRelated(object, attack_vars).value;
}

/* aiSwordy_selectTurnAction_810B49C(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) */
Next aiSwordy_selectTurnAction_810B49C(void) {
    R1 = choose_swordy_attack(G(BattleObject, R5), G(AIData, R4), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_tryUseSelectedChip ── */
u32 battle_get_chip_use_frame_counter(void);
void decrement_chip_held_and_clear_chip(BattleObject *object_addr);
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
u32 constant_three(void);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    CHIP_ID_MASK_battle_tryUseSelectedChip = 0x1FF, /* a selected chip's id; the code is above it */
    CHIP_USE_MIN_FRAME_COUNT = 0x12C,               /* the chip use frame counter must reach this value */
    GATE_MIN_VALUE = 3                              /* the gate routine must return at least this */
};

/* Uses the object's selected chip if it holds one, the chip use frame counter is high enough,
 * and the gate routine passes. On success it writes the chip's parameters into the attack
 * variables, sets its attack, and clears the chip from the held slot.
 * The frame counter threshold takes the place of the chip's use frames once it has been checked
 * and failed, or the gate has failed. */
ChipUseOutcome try_use_selected_chip(BattleObject *object, AIAttackVars *attack_vars) {
    /* The lookup only saves and restores its second argument, so there is nothing to hand it. */
    ChipSelection_battle_getSelectedChipForUse_800ED90 selection =
        select_chip_for_use(object, 0, (Struct2035280 *)object, 0, (uintptr_t)attack_vars);
    ChipParamsResult params;

    /* No chip held. */
    if (selection.chips_held == 0) {
        return (ChipUseOutcome){0, selection.chip_stat};
    }

    /* The chip use frame counter must be high enough. */
    if ((s32)battle_get_chip_use_frame_counter() < CHIP_USE_MIN_FRAME_COUNT) {
        return (ChipUseOutcome){0, CHIP_USE_MIN_FRAME_COUNT};
    }

    /* The gate routine must pass. */
    if ((s32)constant_three() < GATE_MIN_VALUE) {
        return (ChipUseOutcome){0, CHIP_USE_MIN_FRAME_COUNT};
    }

    /* Use the chip. */
    params = write_chip_params(selection.chip & CHIP_ID_MASK_battle_tryUseSelectedChip, object, attack_vars, true);
    set_attack_zero(params.chipByteB, object);
    decrement_chip_held_and_clear_chip(object);

    return (ChipUseOutcome){1, selection.chip_stat};
}

/* battle_tryUseSelectedChip: r5 r7 -> r0 r1 (r4, r5 and r6 are preserved) */
Next battle_tryUseSelectedChip(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    ChipUseOutcome outcome = try_use_selected_chip(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = outcome.used;
    R1 = outcome.chip_stat;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── sub_810B584_return3_810B584 ── */
enum {
    CHIP_USE_GATE_RESULT = 3, /* fixed gate value handed to the selected-chip use logic */
};

/* Returns the fixed gate value and does nothing else. */
u32 constant_three(void) {
    return CHIP_USE_GATE_RESULT;
}

/* sub_810B584_return3_810B584(void) -> r0 = gate value; returns to the caller via lr. */
Next sub_810B584_return3_810B584(void) {
    R0 = constant_three();
    RETURN_TO_CALLER();
}

/* ── ai_scanActorsWithParam64 ── */
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);

enum {
    SWORDY_FIRST_NAME_ID = 0x13, /* the actors that are looked at: the Swordy family */
    SWORDY_LAST_NAME_ID = 0x18
};

/* Count the Swordies that have a nonzero value in their extra word at 0x64: those that are starting an attack. */
u32 scan_actors_with_param64(BattleObject *actor) {
    return find_nonzero_params(offsetof(BattleObject, ExtraWord64), SWORDY_FIRST_NAME_ID, SWORDY_LAST_NAME_ID, actor)
        .count;
}

Next ai_scanActorsWithParam64(void) {
    R0 = scan_actors_with_param64(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_checkPanelReachMask ── */
/* Parameter lists of the panel picker that the reach probe tries, and the
 * reach mask bit that each one sets. */
enum {
    PANEL_LIST_FIRST_PROBE = 4,
    PANEL_LIST_SECOND_PROBE = 2,
    REACH_BIT_FIRST_PROBE = 1 << 0,
    REACH_BIT_SECOND_PROBE = 1 << 1,
};

typedef struct {
    u32 mask;    /* REACH_BIT_* of the probes that found a panel */
    u32 panel_y; /* row result of the second probe */
} PanelReachCheck;

RandomPanelPick pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(u32 panel_x, u32 panel_y, u32 list_index,
                                                                               const u32 *param_table,
                                                                               BattleObject *object);

/* Probe the panel picker with two parameter lists, starting from the given
 * panel, and record which of them found a panel for the AI's battle object. */
static PanelReachCheck check_panel_reach(u32 panel_x, u32 panel_y, BattleObject *object) {
    PanelReachCheck reach;
    reach.mask = 0;

    RandomPanelPick first = pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(
        panel_x, panel_y, PANEL_LIST_FIRST_PROBE, ahead_panel_filters, object);
    if (first.panel_x != 0) {
        reach.mask = REACH_BIT_FIRST_PROBE;
    }

    RandomPanelPick second = pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(
        panel_x, panel_y, PANEL_LIST_SECOND_PROBE, ahead_panel_filters, object);
    if (second.panel_x != 0) {
        reach.mask |= REACH_BIT_SECOND_PROBE;
    }

    reach.panel_y = second.panel_y;
    return reach;
}

/* The 2-bit reach mask of the given panel for the AI's battle object. */
u32 ai_checkPanelReachMask_impl(u32 panel_x, u32 panel_y, BattleObject *object) {
    return check_panel_reach(panel_x, panel_y, object).mask;
}

/* ai_checkPanelReachMask(r0 = panel column, r1 = panel row, r5 = ai object) -> r0 = reach mask, r1 = picked row */
Next ai_checkPanelReachMask(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    PanelReachCheck reach = check_panel_reach(R0, R1, G(BattleObject, R5));
    R0 = reach.mask;
    R1 = reach.panel_y;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_swordyBeginAttack ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);
AiAttackStepResult dispatch_attack_step_aiAttack_dispatchAttackHandler_8109804(BattleObject *object, u32 ai,
                                                                               AIAttackVars *attack_vars,
                                                                               u32 *step_extra, u32 entry_object,
                                                                               u32 entry_ai);

enum {
    SWORDY_ATTACK_ACTION = 0xA, /* action state the object enters to attack with its sword */
};

/* Begin a sword-type AI attack: record the target panel, look up the per-version
 * scratch word and the panel parameters, put the object into its attack action
 * and run the first attack step. Returns what that step leaves behind. */
AiAttackStepResult swordy_begin_attack(u32 target_panel_x, u32 target_panel_y, AIData *ai_data,
                                       AIAttackVars *attack_vars, BattleObject *object, u32 ai) {
    attack_vars->TargetPanelX = target_panel_x;
    attack_vars->TargetPanelY = target_panel_y;
    attack_vars->AttackVariant = 1;

    /* per-version word, indexed by the AI data version */
    attack_vars->ScratchVarWord = byte_810B5F4[ai_data->Version_16];

    PanelParamPair panel = get_alliance_dependent_panel_param_args(byte_810B6E0, object);
    attack_vars->AiAttackParamWord = panel.param;
    attack_vars->PanelParamFlags2 = panel.args;

    u32 object_address = (uintptr_t)object;
    set_attack_zero(SWORDY_ATTACK_ACTION, object);
    return dispatch_attack_step_aiAttack_dispatchAttackHandler_8109804(object, ai, attack_vars, &panel.args,
                                                                       object_address, ai);
}

AiAttackStepResult ai_swordy_begin_attack_impl(u32 target_panel_x, u32 target_panel_y, AIData *ai_data,
                                               AIAttackVars *attack_vars, BattleObject *object, u32 ai_address) {
    return swordy_begin_attack(target_panel_x, target_panel_y, ai_data, attack_vars, object, ai_address);
}

Next ai_swordyBeginAttack(void) {
    u32 saved_r7 = R7;
    AiAttackStepResult step = swordy_begin_attack(R0, R1, G(AIData, R4), G(AIAttackVars, R7), G(BattleObject, R5), R6);
    R1 = step.step_value;
    R3 = step.step_extra;
    R5 = step.object_address;
    R6 = step.ai_address;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_getFrontPanelParamChecked ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_getFrontPanelParamChecked(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param_word;
    u32 args_ptr;
} call_GetAllianceDependentPanelParamArgs_result_battle_getFrontPanelParamChecked;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_getFrontPanelParamChecked
call_GetAllianceDependentPanelParamArgs_battle_getFrontPanelParamChecked(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_getFrontPanelParamChecked){result.param, result.args};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_battle_getFrontPanelParamChecked(u32 object, u32 aux, u32 wanted_set,
                                                                                    u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

/* Result of the checked front-panel lookup: the panel coordinates to return,
 * plus the two pass-through values which the original leaves exactly as it found them. */

/* battle_getFrontPanelParamChecked body.
 * Looks up the panel in front of the object (direction offset + PanelX/Y),
 * validates it against the alliance-dependent panel parameters, and returns
 * the coordinates. If the parameter check fails, x is forced to 0 while the
 * y coordinate is still returned unchanged, matching the original.
 * unchanged_a and unchanged_b are pass-through outputs: the original never modifies them. */
FrontPanelCheckedResult getFrontPanelParamChecked(BattleObject *obj, BattleObject *obj_addr, u32 unchanged_a,
                                                  BattleObject *unchanged_b) {
    u32 direction = call_object_getFrontDirection_battle_getFrontPanelParamChecked(obj_addr);
    u32 x = direction + obj->PanelX;
    u32 y = obj->PanelY;

    call_GetAllianceDependentPanelParamArgs_result_battle_getFrontPanelParamChecked params =
        call_GetAllianceDependentPanelParamArgs_battle_getFrontPanelParamChecked(A_byte_810B6E0, obj_addr);

    u32 panel_ok =
        call_object_checkPanelParameters_battle_getFrontPanelParamChecked(x, y, params.param_word, params.args_ptr);
    if (panel_ok == 0) {
        x = 0;
    }

    FrontPanelCheckedResult res;
    res.panel_x = x;
    res.panel_y = y;
    res.unchanged_a = unchanged_a;
    res.unchanged_b = unchanged_b;
    return res;
}

/* battle_getFrontPanelParamChecked(object) -> x, y, and the two pass-through values unchanged */
Next battle_getFrontPanelParamChecked(void) {
    FrontPanelCheckedResult res =
        getFrontPanelParamChecked(G(BattleObject, R5), G(BattleObject, R5), R4, G(BattleObject, R5));
    R0 = res.panel_x;
    R1 = res.panel_y;
    R4 = res.unchanged_a;
    R5 = (u32)(uintptr_t)res.unchanged_b;
    RETURN_TO_CALLER();
}

/* ── ai_swordyTryStepOrFlipDir ── */
PanelCheckResult_battle_checkAlliancePanelAtObjectPos check_alliance_panel_at_object(BattleObject *object);

/* Swordy AI, step attempt: checks the panel for the object's stored step
 * offset against its alliance. If that direction is blocked, the step offset
 * is negated (direction flipped) and the check runs again. Returns the last
 * check's panel coordinates and the object; the panel X is replaced by 0 when
 * both directions are blocked. The third result member is not produced here. */
PanelCheckResult_ai_swordyTryStepOrFlipDir swordy_try_step_or_flip_dir(BattleObject *obj) {
    PanelCheckResult_battle_checkAlliancePanelAtObjectPos check = check_alliance_panel_at_object(obj);

    /* Panel in the current direction is usable: report the check's result. */
    if (check.check_r0 != 0) {
        return (PanelCheckResult_ai_swordyTryStepOrFlipDir){check.panel_x, check.panel_y};
    }

    /* Blocked: flip the stored step offset and try the other direction. */
    obj->ExtraWord68 = 0 - obj->ExtraWord68;

    check = check_alliance_panel_at_object(obj);
    if (check.check_r0 != 0) {
        return (PanelCheckResult_ai_swordyTryStepOrFlipDir){check.panel_x, check.panel_y};
    }

    /* Opposite direction is blocked too: no step possible. */
    return (PanelCheckResult_ai_swordyTryStepOrFlipDir){0, check.panel_y};
}

/* ai_swordyTryStepOrFlipDir(r5 = battle object) -> r0, r1 */
Next ai_swordyTryStepOrFlipDir(void) {
    PanelCheckResult_ai_swordyTryStepOrFlipDir res = swordy_try_step_or_flip_dir(G(BattleObject, R5));
    R0 = res.panel_x;
    R1 = res.panel_y;
    RETURN_TO_CALLER();
}

/* ── battle_checkAlliancePanelAtObjectPos ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* Check whether the panel a battle object occupies is valid for its side.
 *
 * The panel position is (PanelX, PanelY + vertical offset). The table
 * byte_810B6E0 supplies the alliance-dependent flag masks, and the panel at
 * that position is tested against them. Gives the panel coordinates and the
 * check's result, which is nonzero when the panel passed. */
PanelCheckResult_battle_checkAlliancePanelAtObjectPos check_alliance_panel_at_object(BattleObject *object) {
    PanelCheckResult_battle_checkAlliancePanelAtObjectPos result;

    result.panel_x = object->PanelX;
    result.panel_y = object->PanelY + object->ExtraWord68;

    PanelParamPair masks = get_alliance_dependent_panel_param_args(byte_810B6E0, object);

    result.check_r0 = check_panel_flags(result.panel_x, result.panel_y, masks.param, masks.args).result;
    return result;
}

/* battle_checkAlliancePanelAtObjectPos(r5 = object) -> nz r0 r1 (r3 as the panel check leaves it; r4 r5 pass through) */
Next battle_checkAlliancePanelAtObjectPos(void) {
    PanelCheckResult_battle_checkAlliancePanelAtObjectPos result = check_alliance_panel_at_object(G(BattleObject, R5));
    R0 = result.panel_x;
    R1 = result.panel_y;
    SET_FLAGS_NZ(result.check_r0);
    RETURN_TO_CALLER();
}

/* ── aiSwordy_pickRandomFreePanel_810B65E ── */
u32 get_panels_in_row_filtered(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out, u32 *second_result);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
s32 scan_panels_filtered(u32 ignore_row, u32 wanted_set, u32 wanted_clear, u8 *panel_list);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
enum {
    SWORDY_PANEL_LIST_SIZE = 0x18,
    SWORDY_PANEL_COLUMN_BITS = 7 /* of a listed panel; the row is in the high half */
};

/* List the panels to move to: those outside the target's row, or else those in it. Returns how many there are.
 * ROW_LEFT is the row that goes with column 0 when there are none. */
static u32 list_free_panels(BattleObject *target, BattleObject *object, u8 *panels, u32 *row_left) {
    PanelParamPair flags = get_alliance_dependent_panel_param_args(byte_810B6E0, object);
    u32 count = scan_panels_filtered(target->PanelY, flags.param, flags.args, panels);
    if (count == 0) {
        count = get_panels_in_row_filtered(target->PanelY, flags.param, flags.args, panels, row_left);
    }
    return count;
}

/* Pick a random free panel for a sword enemy, at best outside the target's row. The object's own panel is reserved
 * during the search, which keeps it out of the list. The column is 0 when no panel is free, or when there is no target:
 * the original would then read the target's row from the BIOS, which means nothing. */
PanelChoice_sub_810B65E choose_reserved_panel(BattleObject *target, BattleObject *object) {
    PanelChoice_sub_810B65E choice = {0, 0, 0};
    if (target == NULL) {
        return choice;
    }

    u8 panels[SWORDY_PANEL_LIST_SIZE];
    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);
    u32 count = list_free_panels(target, object, panels, &choice.row);
    if (count != 0) {
        u32 panel = panels[step_positive_rng().value % count];
        choice.column = panel & SWORDY_PANEL_COLUMN_BITS;
        choice.row = panel >> 4;
    }
    choice.released_index = release_panel_reservation(object->PanelX, object->PanelY, (uintptr_t)object).checkedIndex;
    return choice;
}

/* aiSwordy_pickRandomFreePanel_810B65E(r0 = target, r5 = battle object) -> r0 = column, r1 = row, r3 */
Next aiSwordy_pickRandomFreePanel_810B65E(void) {
    PanelChoice_sub_810B65E choice = choose_reserved_panel(G(BattleObject, R0), G(BattleObject, R5));
    R0 = choice.column;
    R1 = choice.row;
    R3 = choice.released_index;
    RETURN_TO_CALLER();
}

/* ── ai_pickPanelByTeamFlag ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);

/* ai_pickPanelByTeamFlag: 0810B6B4-0810B6F0 THUMB, bn6f asm31.s:192059.
 * Reads the battle object's panel X/Y, looks up the team-dependent panel
 * parameters, then runs the panel flag check on them. */
PanelFlagResult_panelFlagCheck_8015D80 ai_pick_panel_by_team_flag(BattleObject *battle_object, const u32 *param_table,
                                                                  const s8 *panel_offsets) {
    u32 panel_x = battle_object->PanelX;
    u32 panel_y = battle_object->PanelY;

    /* Team-dependent panel parameters, chosen by the object's alliance. */
    PanelParamPair params = get_alliance_dependent_panel_param_args(param_table, battle_object);

    /* Pick a panel from the relative-offset candidate list, filtered by those parameters. */
    return panel_flag_check(panel_x, panel_y, params.param, params.args, panel_offsets, battle_object);
}

/* Thin adapter: r5 = battle object. Returns the flag check's result and flags. */
Next ai_pickPanelByTeamFlag(void) {
    PanelFlagResult_panelFlagCheck_8015D80 res =
        ai_pick_panel_by_team_flag(G(BattleObject, R5), G(u32, A_byte_810B6E0), G(s8, A_byte_810B6D4));
    R0 = res.resultBits;
    R1 = res.pickedY;
    R3 = (res.quotient & res.keepMask) | (R3 & ~res.keepMask);
    RETURN_TO_CALLER();
}

/* ── battle_configureAiAttack_810B6F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
typedef struct {
    u32 value;
    u32 seed_sign;
} call_GetPositiveSignedRNG_result_sub_810B6F0;
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline call_GetPositiveSignedRNG_result_sub_810B6F0 call_GetPositiveSignedRNG_sub_810B6F0(void) {
    PositiveRngResult result = step_positive_rng();
    return (call_GetPositiveSignedRNG_result_sub_810B6F0){result.value, result.seed_sign};
}

/* AI mode values that force a fixed difficulty tier; any other mode flips a coin. */
enum {
    AI_MODE_FIXED_TIER0 = 1,
    AI_MODE_FIXED_TIER1 = 2,
};

/* Select difficulty (fixed or random coin-flip), then fill AIAttackVars from the
 * version-indexed damage/timing tables and arm the BattleObject extra-var flag.
 * The seed sign is an output: set by GetPositiveSignedRNG on the random path,
 * otherwise the value passed in is returned unchanged. */
u32 configure_ai_attack(u32 mode, AIData *ai_data, BattleObject *battle_obj, AIAttackVars *ai_attack_vars,
                        u32 seed_sign_in) {
    u32 tier;
    const u8 *damage_table;
    u32 seed_sign = seed_sign_in;

    if (mode == AI_MODE_FIXED_TIER0) {
        tier = 0;
        damage_table = byte_810B740;
    } else if (mode == AI_MODE_FIXED_TIER1) {
        tier = 1;
        damage_table = byte_810B746;
    } else {
        /* Random difficulty: flip bit 0 of the RNG result */
        call_GetPositiveSignedRNG_result_sub_810B6F0 rng = call_GetPositiveSignedRNG_sub_810B6F0();
        seed_sign = rng.seed_sign;
        if (rng.value & 1) {
            tier = 1;
            damage_table = byte_810B746;
        } else {
            tier = 0;
            damage_table = byte_810B740;
        }
    }

    ai_attack_vars->AttackVariant = tier;
    ai_attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;

    u32 version = ai_data->Version_16;
    ai_attack_vars->Damage = damage_table[version];
    ai_attack_vars->StepTimer = byte_810B74C[version];
    ai_attack_vars->AttackDuration = byte_810B752[version];
    /* SubStepIndex (0x0E) is a 16-bit field: the original clears both bytes at 0x0E and 0x0F.
     * The header names only the u8 at 0x0E, so the whole halfword is cleared through the
     * member's address. Known compromise: this is a type-punned store, not a plain member write. */
    *(u16 *)&ai_attack_vars->SubStepIndex = 0;

    /* Signal that AI attack data is ready in the battle object's extra vars */
    battle_obj->ExtraWord64 = 1;

    return seed_sign;
}

Next battle_configureAiAttack_810B6F0(void) {
    configure_ai_attack(R0, G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}
