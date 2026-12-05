# How battle chips use the player's buttons

Question: which chips read input while they run (steer, hold, mash, timing), and what must a scenario press so
those branches run? Machine-readable answer: `tools/traces/chip_inputs.tsv` (made by `tools/chip_inputs.py --write`).

Answer, short:

1. **No chip steers.** No chip's code reads the D-pad to move its projectile or object. The only D-pad helper,
   playerObject_checkDirectionButtons_800FA54, serves MegaMan's own move/attack actions (AIAttackJumptable 0x10, 0x11,
   0x16, 0x1D, 0x1E, 0x33 and the form tables). No chip has those attack families.
2. **17 of 401 chips read input**, in 9 code paths:
   - 2 **select**: VarSwrd and NeoVari read a held button sequence.
   - 1 **mash/combo**: Z Saver reads B+LEFT for a fourth hit.
   - 3 **hold**: SlashMan, SlashMn[EX] and SlashMn[SP] check B held.
   - 11 **time**: ElementMan, EraseMan, BurnSqr, Magnum and CircGun lock a cycling cursor/element with A, else a timeout picks it.
   The other 384 chips read no input. They only need to be selected and used.
3. **Input gates almost no never-run code.** 1,201 never-run target functions sit under the chip launch entries.
   1,063 of them are under chips that read no input. 138 are under the 17 input chips, and only 6 sit on an input branch:
   - `sub_8012792`: the VarSwrd/NeoVari sequence matcher, called only while A is held.
   - Z Saver's wave, 5 functions: battle_spawnAndInitObject58 and t3 0x58. SonicBom and SprSonic reach these too, without input.
   The "time" chips' A branch and their timeout branch lead to the same next state.

So the scenario lever is still **select the chip and press A**. Recipes matter for VarSwrd, NeoVari and Z Saver
(the code paths only input reaches), and for steering a "time" chip's choice (element, target column).

## How input reaches battle code

- battle_updateNaviAIJoypad_8012DFC copies each navi's raw buttons (dword_2036820 + 8*navi + 2) into its AIData
  every frame. The main chain is +0x22 held, +0x24 pressed, +0x26 released edge and +0x28 previous held.
  **During a time stop** a second chain runs too: +0x2A held, +0x2C newly pressed, +0x2E newly released and
  +0x30 previous held. All four are zero outside a time stop. The names oAIData_FrozenJoypadReleased,
  TimeStopMirrorHeld, JoypadHeldPrev and JoypadFrozen do not match what the fields hold; their symbols/db summaries
  now say what they hold.
- pwrAtkRelated_readsFromJoypad_8012FC8 turns the main chain into AIFlags (+0x44) requests:
  - 4: use the chip on A.
  - 8: charged chip.
  - 1/2: buster.
  - 0x10: B+back.
  - 0x20000/0x40000: hold A/B for a form's power attack.
  - 0x800: A during a time stop with a chip in hand.
  - L/R: the custom screen.

  Chip code reads none of these input flags. The only AIFlags reads in attack code are in families no chip uses (0x3B, 0x5A)
  and in MegaMan's form AI.
- Chip objects reach the user's AIData through RelatedObject1Ptr -> +0x58, battle_findPlayer -> +0x58, or
  ExtraVars -> +0x58. The scan follows registers loaded from +0x58 and the AIData getters, so raw-offset reads are
  covered. One example is battle_hazardPanelExtendTimer: its old summary called the bits "panel element flags",
  but they are D-pad presses.

## Input-reading code per chip

Offsets are frames after the A press that uses the chip. The recipe column is the TSV's column 2. "never-run" counts
the never-run target functions under the chip's launch entry (build/never_run_roots.tsv anchor and offset). "behind
input" counts those that run only on the input branch.

| chip ids | name | fam/sub | reader (field) | what the input does | recipe (TSV) | other branches | never-run / behind input |
|---|---|---|---|---|---|---|---|
| 0x17D | Z Saver | 0x5B | battle_chargeAttackStep -> battle_checkKeyComboBuffer (Pressed) | 3 slashes of 22 frames. In the 3rd, from about frame 53 of the action, a 12-frame window opens: B and LEFT pressed within 3 frames of each other add a 4th cycle, a wave (battle_spawnAndInitObject58, t3 0x58) | `56:B+LEFT:2 60:B+LEFT:2 64:B+LEFT:2` | no input: 3 slashes | 6 / 5 |
| 0x52 | VarSwrd | 0x53 | ai_pickAttackChip (Held & 0x3FF) -> sub_8012792 | Keep A held. Within 48 frames the held-state sequence picks the sword: DOWN, DOWN+RIGHT, RIGHT = LongSwrd 0x49; LEFT, DOWN+LEFT, DOWN, DOWN+RIGHT, RIGHT = FtrSword 0x172; UP, RIGHT, DOWN = WideSwrd 0x48; DOWN, LEFT, UP, RIGHT, DOWN = LifeSrd 0x153; LEFT, B, RIGHT, B = SonicBom 0x173 (A held in every step). Releasing A or the timeout gives Sword 0x47 | SonicBom: `0:A:6 6:A+LEFT:3 9:A+B:3 12:A+RIGHT:3 15:A+B:3 18:A:4` | LifeSrd `0:A:6 6:A+DOWN:3 9:A+LEFT:3 12:A+UP:3 15:A+RIGHT:3 18:A+DOWN:3 21:A:4`; FtrSword `0:A:6 6:A+LEFT:3 9:A+DOWN+LEFT:3 12:A+DOWN:3 15:A+DOWN+RIGHT:3 18:A+RIGHT:3 21:A:4`; WideSwrd `0:A:6 6:A+UP:3 9:A+RIGHT:3 12:A+DOWN:3 15:A:4`; LongSwrd `0:A:6 6:A+DOWN:3 9:A+DOWN+RIGHT:3 12:A+RIGHT:3 15:A:4`; Sword: tap A | 4 / 1 |
| 0x53 | NeoVari | 0x54 | ai_selectNaviChip (Held & 0x3FF) -> sub_8012792 | Same scheme: DOWN, RIGHT, UP = CrosSwrd 0x176; LEFT, RIGHT, LEFT, B = SprSonic 0x177; UP, B, DOWN, B, UP, B = DblDream 0x178. Otherwise Sword 0x47 | DblDream: `0:A:6 6:A+UP:3 9:A+B:3 12:A+DOWN:3 15:A+B:3 18:A+UP:3 21:A+B:3 24:A:4` | SprSonic `0:A:6 6:A+LEFT:3 9:A+RIGHT:3 12:A+LEFT:3 15:A+B:3 18:A:4`; CrosSwrd `0:A:6 6:A+DOWN:3 9:A+RIGHT:3 12:A+UP:3 15:A:4` | 3 / 1 (shared) |
| 0x10D-0x10F | ElmntMan (EX, SP) | 0x1B/0x10 | battle_timeStopFlashPhase (time-stop pressed, A) | The element cycles every Param1 frames for Param1*20 frames. A picks the shown element, otherwise a random one | `80:A:2 110:A:2 140:A:2 170:A:2` | vary the first A for each element; no A = random | 32 / 0 |
| 0x6E-0x70 | BurnSqr1-3 | 0x15/0x17 | sub_80BB048 -> battle_mirrorTimerStateUpdate (time-stop pressed, A) | The target cursor steps every 6 frames. A locks it, otherwise it fires after 300 frames | `60:A:2 90:A:2 120:A:2` | no A | 22 / 0 |
| 0x8E | CircGun | 0x15/0x13 | sub_80D65FC (time-stop pressed, A, via battle_findPlayer) | While the angle is unset, A or the Timer2 timeout sets it from Param2 | `40:A:2 70:A:2 100:A:2` | no A | 19 / 0 |
| 0x8D | Magnum | 0x15/0x18 | sub_80BB398 -> battle_phasePeriodicSoundWait (time-stop pressed, A) | The column cursor steps every 12 frames. A locks it, otherwise it fires after 300 frames | `60:A:2 90:A:2 120:A:2` | no A | 18 / 0 |
| 0xEC-0xEE | EraseMan (EX, SP) | 0x1B/0x05 | sub_80BB710 -> battle_isTimeStopMirrorActive (time-stop pressed, A) | A sweep line every Param1 frames for 360 frames. A ends the sweep early (same next action) | `150:A:2 200:A:2` | no A | 18 / 0 |
| 0xE9-0xEB | SlashMan (EX, SP) | 0x1B/0x04 | battle_delayPhaseWait -> sub_80D0A80 (Held B, via RelatedObject1Ptr) | The wave object T3 0x62 with Param1 != 0: B held in its delay phase sets Param2 = 1 and plays SOUND_OK. No reader of that Param2 was found | `20:B:200` | no B | 16 / 0 |

Ranking by never-run functions behind input: Z Saver 5, VarSwrd 1, NeoVari 1 (the same sub_8012792), then 0 for the
rest. By never-run functions in the whole input chip's entry: ElementMan 32, BurnSqr 22, CircGun 19, Magnum 18,
EraseMan 18, SlashMan 16, Z Saver 6, VarSwrd 4, NeoVari 3.

Timing notes:
- The recipes assume MegaMan on the left (DirectionFlip 0). On the right, LEFT and RIGHT swap: the tables at
  off_80EF670 + 0x14 and off_80EF824 + 0xC are mirrored.
- VarSwrd/NeoVari: progress is not reset by a wrong state, so extra frames between steps are harmless. A must stay
  held from the press to the last step. Directions start at +6 so the attack action has begun; a direction before
  that could move MegaMan.
- Z Saver: the window is about frames 54-65 of the attack action. The three presses cover an action start delay of
  0 to about 10 frames.
- Time-stop chips: the A test is on the time-stop chain, so it counts only during the freeze. The freeze intro length
  was not measured, so the recipes press A several times. The first press inside the phase decides. An extra A in a
  freeze may queue the next chip (AIFlags 0x800).

## Input reads that are not chips

Found by the same scan (`tools/chip_inputs.py --readers`). A recipe can run these, but they belong to other scenario kinds:

| reader | input | reached from |
|---|---|---|
| playerObject_checkDirectionButtons_800FA54 | Held D-pad | MegaMan's move/attack actions, AIAttackJumptable 0x10/0x11/0x16/0x1D/0x1E/0x33, all form tables |
| ai_busterShotUpdate, battle_aiAttackVarsTryResetAndProcessAction_80EC67E | Held B (repeat) | AIAttackJumptable 0x1D, 0x1E (buster attacks, no chip) |
| ai_chargeAttackUpdate | global joypad, A held | PlayerObjectAIAttackJumptables[0xA] (a form's charge attack) |
| battle_runPwrAtkStep | Pressed A | RunAIAttack, power attacks (off_80117D4) |
| battleObject_actionParalyze_80175B8, battle_recoverToPanelPhase, battleObject_jumpLandStep_8017768 | any Pressed: one frame off the stun counter | status effects of every navi (mash to recover) |
| battle_dpadHoldCountdownTick | Pressed D-pad, 3+ per 30 frames: the timer drops by 20 | CircusMan's trap, off_80F23AC[0xE] (mash to escape) |
| battle_hazardPanelExtendTimer | same as above | T3 0x63, unreachable (coverage-exclude) |
| sub_80D0A80 | Held B | also PlayerObjectAIAttackJumptables[3] (a cross's sword) |

## Method

1. `tools/chip_inputs.py --sites` scans every function's THUMB code linearly:
   - It tracks registers loaded from +0x58 (oBattleObject_AIDataPtr) or returned by the AIData getters.
   - It reports ldrh at +0x22..+0x30 (joypad) and ldr at +0x44 (AIFlags), plus calls to GetAIData_Unk_44_Flag,
     each with the constants tested next.
   - Global joypad reads (oToolkit_JoypadPtr, eJoypad) come from the source. In battle-object code (asm31.s) the
     only one is ai_chargeAttackUpdate.
2. `--readers` walks the tools/never_run_roots.py referrer graph back from each reader to the launch tables: chip
   families and subfamilies, form tables, navi AI. Only the 9 paths above lead to a chip entry.
3. Each reader's branch was read in the assembly: the button, held or pressed, the window and the effect. The
   recipes are in `RECIPES` in tools/chip_inputs.py. Evidence is on each reader's symbols/db entry.
4. Never-run counts come from build/never_run_roots.tsv, by anchor and offset: AIAttackJumptable[family], or the
   family's subtable (off_802CCB4, off_802CD5C, off_80EC3F0) for 0x15, 0x1B and 0x1C. "Behind input" is the forward
   closure of the call targets only the input branch has: battle_spawnAndInitObject58 and sub_8012792.

Caveats:
- A chip whose object follows MegaMan's row after its attack action ends would steer through MegaMan's own
  movement. That is not a read in the chip's code, and this scan does not find it.
- The linear register tracking ignores control flow. A pointer kept on the stack, or one loaded far from its use,
  would be missed. The joypad offsets read through other struct names (0 hits near AIData pointers) were checked
  separately.
- No recipe was run yet. The offsets of the time-stop chips are estimates.

Reproduce:

    python3 tools/chip_inputs.py --sites            # every joypad/AIFlags read with its masks
    python3 tools/chip_inputs.py --readers          # reader -> launch entries
    python3 tools/chip_inputs.py --write            # tools/traces/chip_inputs.tsv (needs build/never_run_roots.tsv)

## All chips

kind: none = the chip's code reads no input. Launch function = AIAttackJumptable[family] (-> the family's subtable entry).

| id | name | family/sub | launch function | never-run in entry | input |
|---|---|---|---|---|---|
| 0x000 | MegaBstr | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x001 | Cannon | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x002 | HiCannon | 0x14/0x01 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x003 | M-Cannon | 0x14/0x02 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x004 | AirShot | 0x21/0x00 | battle_aiAttackStateDispatch_80EC884 | 0 | none |
| 0x005 | Vulcan1 | 0x17/0x00 | battle_aiAttackHandlerDispatch_80EBF10 | 0 | none |
| 0x006 | Vulcan2 | 0x17/0x01 | battle_aiAttackHandlerDispatch_80EBF10 | 0 | none |
| 0x007 | Vulcan3 | 0x17/0x02 | battle_aiAttackHandlerDispatch_80EBF10 | 0 | none |
| 0x008 | SuprVulc | 0x17/0x03 | battle_aiAttackHandlerDispatch_80EBF10 | 0 | none |
| 0x009 | Spreadr1 | 0x25/0x00 | bubbleShotAttack_80ECBB0 | 0 | none |
| 0x00a | Spreadr2 | 0x25/0x00 | bubbleShotAttack_80ECBB0 | 0 | none |
| 0x00b | Spreadr3 | 0x25/0x00 | bubbleShotAttack_80ECBB0 | 0 | none |
| 0x00c | TankCan1 | 0x24/0x00 | ai_attackElementDispatch | 4 | none |
| 0x00d | TankCan2 | 0x24/0x00 | ai_attackElementDispatch | 4 | none |
| 0x00e | TankCan3 | 0x24/0x00 | ai_attackElementDispatch | 4 | none |
| 0x00f | GunDelS1 | 0x37/0x00 | ai_hitReactDispatchByElement | 9 | none |
| 0x010 | GunDelS2 | 0x37/0x01 | ai_hitReactDispatchByElement | 9 | none |
| 0x011 | GunDelS3 | 0x37/0x02 | ai_hitReactDispatchByElement | 9 | none |
| 0x012 | GunDelEX | 0x37/0x03 | ai_hitReactDispatchByElement | 9 | none |
| 0x013 | YoYo | 0x18/0x00 | sub_80EC02A | 0 | none |
| 0x014 | FireBrn1 | 0x27/0x00 | battle_hitElementDispatch | 0 | none |
| 0x015 | FireBrn2 | 0x27/0x00 | battle_hitElementDispatch | 0 | none |
| 0x016 | FireBrn3 | 0x27/0x00 | battle_hitElementDispatch | 0 | none |
| 0x017 | WideSht | 0x30/0x00 | sub_80ED55C | 12 | none |
| 0x018 | TrnArrw1 | 0x28/0x00 | ai_dispatchElementSlashAttack | 0 | none |
| 0x019 | TrnArrw2 | 0x28/0x00 | ai_dispatchElementSlashAttack | 0 | none |
| 0x01a | TrnArrw3 | 0x28/0x00 | ai_dispatchElementSlashAttack | 0 | none |
| 0x01b | BblStar1 | 0x2d/0x00 | sub_80ED2F8 | 7 | none |
| 0x01c | BblStar2 | 0x2d/0x00 | sub_80ED2F8 | 7 | none |
| 0x01d | BblStar3 | 0x2d/0x00 | sub_80ED2F8 | 7 | none |
| 0x01e | Thunder | 0x1f/0x00 | sub_80EC7A6 | 0 | none |
| 0x01f | DolThdr1 | 0x3e/0x00 | dollThunderAttack_80EE0BC | 4 | none |
| 0x020 | DolThdr2 | 0x3e/0x00 | dollThunderAttack_80EE0BC | 4 | none |
| 0x021 | DolThdr3 | 0x3e/0x00 | dollThunderAttack_80EE0BC | 4 | none |
| 0x022 | ElcPuls1 | 0x42/0x00 | sub_80EE55E | 0 | none |
| 0x023 | ElcPuls2 | 0x42/0x00 | sub_80EE55E | 0 | none |
| 0x024 | ElcPuls3 | 0x42/0x00 | sub_80EE55E | 0 | none |
| 0x025 | RskyHny1 | 0x39/0x00 | riskyHoneyAttack_80EDD80 | 21 | none |
| 0x026 | RskyHny2 | 0x39/0x00 | riskyHoneyAttack_80EDD80 | 21 | none |
| 0x027 | RskyHny3 | 0x39/0x00 | riskyHoneyAttack_80EDD80 | 21 | none |
| 0x028 | RlngLog1 | 0x36/0x00 | sub_80ED9AE | 4 | none |
| 0x029 | RlngLog2 | 0x36/0x00 | sub_80ED9AE | 4 | none |
| 0x02a | RlngLog3 | 0x36/0x00 | sub_80ED9AE | 4 | none |
| 0x02b | MachGun1 | 0x29/0x00 | sub_80ECF2E | 0 | none |
| 0x02c | MachGun2 | 0x29/0x00 | sub_80ECF2E | 0 | none |
| 0x02d | MachGun3 | 0x29/0x00 | sub_80ECF2E | 0 | none |
| 0x02e | HeatDrgn | 0x51/0x00 | ai_attackStepDispatch | 30 | none |
| 0x02f | ElecDrgn | 0x51/0x01 | ai_attackStepDispatch | 30 | none |
| 0x030 | AquaDrgn | 0x51/0x02 | ai_attackStepDispatch | 30 | none |
| 0x031 | WoodDrgn | 0x51/0x03 | ai_attackStepDispatch | 30 | none |
| 0x032 | AirHocky | 0x26/0x00 | aiAttack_dispatchElementHandler | 0 | none |
| 0x033 | DrilArm | 0x2e/0x00 | battle_elementHitDispatcher | 0 | none |
| 0x034 | Tornado | 0x2f/0x01 | tornadoAiAttack_80ED454 | 11 | none |
| 0x035 | Static | 0x2f/0x02 | tornadoAiAttack_80ED454 | 11 | none |
| 0x036 | MiniBomb | 0x12/0x00 | ai_attackDispatchHitElement | 0 | none |
| 0x037 | EnergBom | 0x12/0x01 | ai_attackDispatchHitElement | 0 | none |
| 0x038 | MegEnBom | 0x12/0x01 | ai_attackDispatchHitElement | 0 | none |
| 0x039 | FlshBom1 | 0x12/0x0e | ai_attackDispatchHitElement | 0 | none |
| 0x03a | FlshBom2 | 0x12/0x0e | ai_attackDispatchHitElement | 0 | none |
| 0x03b | FlshBom3 | 0x12/0x0e | ai_attackDispatchHitElement | 0 | none |
| 0x03c | BlkBomb | 0x12/0x06 | ai_attackDispatchHitElement | 0 | none |
| 0x03d | AquaNdl1 | 0x32/0x00 | ai_attackTickDispatchByHitElement | 0 | none |
| 0x03e | AquaNdl2 | 0x32/0x00 | ai_attackTickDispatchByHitElement | 0 | none |
| 0x03f | AquaNdl3 | 0x32/0x00 | ai_attackTickDispatchByHitElement | 0 | none |
| 0x040 | CornSht1 | 0x2a/0x00 | ai_dispatchDelayedAttackStrikeByHitElement | 15 | none |
| 0x041 | CornSht2 | 0x2a/0x00 | ai_dispatchDelayedAttackStrikeByHitElement | 15 | none |
| 0x042 | CornSht3 | 0x2a/0x00 | ai_dispatchDelayedAttackStrikeByHitElement | 15 | none |
| 0x043 | BugBomb | 0x12/0x07 | ai_attackDispatchHitElement | 0 | none |
| 0x044 | GrasSeed | 0x12/0x0d | ai_attackDispatchHitElement | 0 | none |
| 0x045 | IceSeed | 0x12/0x09 | ai_attackDispatchHitElement | 0 | none |
| 0x046 | PoisSeed | 0x12/0x0c | ai_attackDispatchHitElement | 0 | none |
| 0x047 | Sword | 0x13/0x00 | aiAttack_runAttackSpawnState | 0 | none |
| 0x048 | WideSwrd | 0x13/0x01 | aiAttack_runAttackSpawnState | 0 | none |
| 0x049 | LongSwrd | 0x13/0x02 | aiAttack_runAttackSpawnState | 0 | none |
| 0x04a | WideBlde | 0x13/0x03 | aiAttack_runAttackSpawnState | 0 | none |
| 0x04b | LongBlde | 0x13/0x04 | aiAttack_runAttackSpawnState | 0 | none |
| 0x04c | FireSwrd | 0x13/0x0c | aiAttack_runAttackSpawnState | 0 | none |
| 0x04d | AquaSwrd | 0x13/0x0d | aiAttack_runAttackSpawnState | 0 | none |
| 0x04e | ElecSwrd | 0x13/0x0e | aiAttack_runAttackSpawnState | 0 | none |
| 0x04f | BambSwrd | 0x13/0x0f | aiAttack_runAttackSpawnState | 0 | none |
| 0x050 | WindRack | 0x3f/0x00 | sub_80EE192 | 0 | none |
| 0x051 | StepSwrd | 0x13/0x01 | aiAttack_runAttackSpawnState | 0 | none |
| 0x052 | VarSwrd | 0x53/0x00 | sub_80EF62E | 4 | select |
| 0x053 | NeoVari | 0x54/0x00 | ai_callChipSelectByHitElement | 3 | select |
| 0x054 | MoonBld | 0x40/0x00 | sub_80EE2A0 | 10 | none |
| 0x055 | Muramasa | 0x13/0x08 | aiAttack_runAttackSpawnState | 0 | none |
| 0x056 | MchnSwrd | 0x49/0x00 | sub_80EEB4C | 4 | none |
| 0x057 | ElemSwrd | 0x49/0x01 | sub_80EEB4C | 4 | none |
| 0x058 | AssnSwrd | 0x49/0x02 | sub_80EEB4C | 4 | none |
| 0x059 | CrakShot | 0x22/0x00 | sub_80EC960 | 0 | none |
| 0x05a | DublShot | 0x22/0x01 | sub_80EC960 | 0 | none |
| 0x05b | TrplShot | 0x22/0x02 | sub_80EC960 | 0 | none |
| 0x05c | WaveArm1 | 0x31/0x00 | aiAttack_dispatchHitElement | 3 | none |
| 0x05d | WaveArm2 | 0x31/0x00 | aiAttack_dispatchHitElement | 3 | none |
| 0x05e | WaveArm3 | 0x31/0x00 | aiAttack_dispatchHitElement | 3 | none |
| 0x05f | AuraHed1 | 0x43/0x00 | sub_80EE634 | 10 | none |
| 0x060 | AuraHed2 | 0x43/0x00 | sub_80EE634 | 10 | none |
| 0x061 | AuraHed3 | 0x43/0x00 | sub_80EE634 | 10 | none |
| 0x062 | LilBolr1 | 0x12/0x03 | ai_attackDispatchHitElement | 0 | none |
| 0x063 | LilBolr2 | 0x12/0x03 | ai_attackDispatchHitElement | 0 | none |
| 0x064 | LilBolr3 | 0x12/0x03 | ai_attackDispatchHitElement | 0 | none |
| 0x065 | SandWrm1 | 0x1c/0x0c | sub_80EC39C -> sandwormAttack_80DEDE0 | 21 | none |
| 0x066 | SandWrm2 | 0x1c/0x0c | sub_80EC39C -> sandwormAttack_80DEDE0 | 21 | none |
| 0x067 | SandWrm3 | 0x1c/0x0c | sub_80EC39C -> sandwormAttack_80DEDE0 | 21 | none |
| 0x068 | AirRaid1 | 0x15/0x0d | ai_runChipAttackState -> sub_80E5F78 | 18 | none |
| 0x069 | AirRaid2 | 0x15/0x0d | ai_runChipAttackState -> sub_80E5F78 | 18 | none |
| 0x06a | AirRaid3 | 0x15/0x0d | ai_runChipAttackState -> sub_80E5F78 | 18 | none |
| 0x06b | FireHit1 | 0x1c/0x08 | sub_80EC39C -> sub_80CFE08 | 8 | none |
| 0x06c | FireHit2 | 0x1c/0x08 | sub_80EC39C -> sub_80CFE08 | 8 | none |
| 0x06d | FireHit3 | 0x1c/0x08 | sub_80EC39C -> sub_80CFE08 | 8 | none |
| 0x06e | BurnSqr1 | 0x15/0x17 | ai_runChipAttackState -> battle_spawnObject59 | 22 | time |
| 0x06f | BurnSqr2 | 0x15/0x17 | ai_runChipAttackState -> battle_spawnObject59 | 22 | time |
| 0x070 | BurnSqr3 | 0x15/0x17 | ai_runChipAttackState -> battle_spawnObject59 | 22 | time |
| 0x071 | Sensor1 | 0x15/0x1c | ai_runChipAttackState -> sub_80E7CA8 | 25 | none |
| 0x072 | Sensor2 | 0x15/0x1c | ai_runChipAttackState -> sub_80E7CA8 | 25 | none |
| 0x073 | Sensor3 | 0x15/0x1c | ai_runChipAttackState -> sub_80E7CA8 | 25 | none |
| 0x074 | Boomer | 0x1c/0x01 | sub_80EC39C -> battle_playSideVariantAnim | 0 | none |
| 0x075 | HiBoomer | 0x1c/0x01 | sub_80EC39C -> battle_playSideVariantAnim | 0 | none |
| 0x076 | M-Boomer | 0x1c/0x01 | sub_80EC39C -> battle_playSideVariantAnim | 0 | none |
| 0x077 | Lance | 0x1c/0x04 | sub_80EC39C -> battle_spawnMirrorTriplet_80D2596 | 0 | none |
| 0x078 | GolmHit1 | 0x1c/0x15 | sub_80EC39C -> battle_setupCrackPanelEffect | 0 | none |
| 0x079 | GolmHit2 | 0x1c/0x15 | sub_80EC39C -> battle_setupCrackPanelEffect | 0 | none |
| 0x07a | GolmHit3 | 0x1c/0x15 | sub_80EC39C -> battle_setupCrackPanelEffect | 0 | none |
| 0x07b | IronShl1 | 0x2c/0x00 | sub_80ED25C | 9 | none |
| 0x07c | IronShl2 | 0x2c/0x00 | sub_80ED25C | 9 | none |
| 0x07d | IronShl3 | 0x2c/0x00 | sub_80ED25C | 9 | none |
| 0x07e | AirSpin1 | 0x38/0x00 | airspinAttack_80EDCC0 | 0 | none |
| 0x07f | AirSpin2 | 0x38/0x00 | airspinAttack_80EDCC0 | 0 | none |
| 0x080 | AirSpin3 | 0x38/0x00 | airspinAttack_80EDCC0 | 0 | none |
| 0x081 | Wind | 0x15/0x08 | ai_runChipAttackState -> battle_spawnChipObject | 18 | none |
| 0x082 | Fan | 0x15/0x08 | ai_runChipAttackState -> battle_spawnChipObject | 18 | none |
| 0x083 | Rflectr1 | 0x2b/0x00 | ai_attack_dispatch_80ED13E | 0 | none |
| 0x084 | Rflectr2 | 0x2b/0x01 | ai_attack_dispatch_80ED13E | 0 | none |
| 0x085 | Rflectr3 | 0x2b/0x02 | ai_attack_dispatch_80ED13E | 0 | none |
| 0x086 | Snake | 0x15/0x0c | ai_runChipAttackState -> sub_80E59C6 | 25 | none |
| 0x087 | SumnBlk1 | 0x15/0x24 | ai_runChipAttackState -> sub_80E91B8 | 5 | none |
| 0x088 | SumnBlk2 | 0x15/0x24 | ai_runChipAttackState -> sub_80E91B8 | 5 | none |
| 0x089 | SumnBlk3 | 0x15/0x24 | ai_runChipAttackState -> sub_80E91B8 | 5 | none |
| 0x08a | NumbrBl | 0x15/0x16 | ai_runChipAttackState -> battle_spawnType4Init | 18 | none |
| 0x08b | Meteors | 0x15/0x10 | ai_runChipAttackState -> sub_80E4288 | 9 | none |
| 0x08c | JustcOne | 0x1c/0x13 | sub_80EC39C -> sub_80DB4B4 | 9 | none |
| 0x08d | Magnum | 0x15/0x18 | ai_runChipAttackState -> battle_spawnObj5bWithChipFields | 18 | time |
| 0x08e | CircGun | 0x15/0x13 | ai_runChipAttackState -> sub_80E7600 | 19 | time |
| 0x08f | RockCube | 0x15/0x06 | ai_runChipAttackState -> sub_80E46B6 | 4 | none |
| 0x090 | TimeBom1 | 0x15/0x0a | ai_runChipAttackState -> sub_80E3242 | 20 | none |
| 0x091 | Mine | 0x15/0x0b | ai_runChipAttackState -> sub_80E349E | 13 | none |
| 0x092 | Fanfare | 0x15/0x09 | ai_runChipAttackState -> battle_spawnObj74InitFromRelated | 22 | none |
| 0x093 | Discord | 0x15/0x09 | ai_runChipAttackState -> battle_spawnObj74InitFromRelated | 22 | none |
| 0x094 | Timpani | 0x15/0x09 | ai_runChipAttackState -> battle_spawnObj74InitFromRelated | 22 | none |
| 0x095 | Silence | 0x15/0x09 | ai_runChipAttackState -> battle_spawnObj74InitFromRelated | 22 | none |
| 0x096 | VDoll | 0x12/0x08 | ai_attackDispatchHitElement | 0 | none |
| 0x097 | Guardian | 0x15/0x0e | ai_runChipAttackState -> sub_80E67E6 | 4 | none |
| 0x098 | Anubis | 0x15/0x11 | ai_runChipAttackState -> sub_80E4164 | 12 | none |
| 0x099 | Otenko | 0x15/0x12 | ai_runChipAttackState -> battle_spawnType5FObject | 13 | none |
| 0x09a | Recov10 | 0x20/0x00 | sub_80EC844 | 0 | none |
| 0x09b | Recov30 | 0x20/0x01 | sub_80EC844 | 0 | none |
| 0x09c | Recov50 | 0x20/0x02 | sub_80EC844 | 0 | none |
| 0x09d | Recov80 | 0x20/0x03 | sub_80EC844 | 0 | none |
| 0x09e | Recov120 | 0x20/0x04 | sub_80EC844 | 0 | none |
| 0x09f | Recov150 | 0x20/0x05 | sub_80EC844 | 0 | none |
| 0x0a0 | Recov200 | 0x20/0x06 | sub_80EC844 | 0 | none |
| 0x0a1 | Recov300 | 0x20/0x07 | sub_80EC844 | 0 | none |
| 0x0a2 | PanlGrab | 0x15/0x00 | ai_runChipAttackState -> sub_80E07E0 | 0 | none |
| 0x0a3 | AreaGrab | 0x15/0x00 | ai_runChipAttackState -> sub_80E07E0 | 0 | none |
| 0x0a4 | GrabBnsh | 0x15/0x0f | ai_runChipAttackState -> object_spawnChipObject | 17 | none |
| 0x0a5 | GrabRvng | 0x15/0x0f | ai_runChipAttackState -> object_spawnChipObject | 17 | none |
| 0x0a6 | PnlRetrn | 0x15/0x05 | ai_runChipAttackState -> battle_spawnChipAttackObjectKind20 | 0 | none |
| 0x0a7 | Geddon | 0x15/0x03 | ai_runChipAttackState -> sub_80E2566 | 11 | none |
| 0x0a8 | HolyPanl | 0x15/0x05 | ai_runChipAttackState -> battle_spawnChipAttackObjectKind20 | 0 | none |
| 0x0a9 | Snctuary | 0x15/0x05 | ai_runChipAttackState -> battle_spawnChipAttackObjectKind20 | 0 | none |
| 0x0aa | ComingRd | 0x15/0x05 | ai_runChipAttackState -> battle_spawnChipAttackObjectKind20 | 0 | none |
| 0x0ab | GoingRd | 0x15/0x05 | ai_runChipAttackState -> battle_spawnChipAttackObjectKind20 | 0 | none |
| 0x0ac | SloGauge | 0x15/0x19 | ai_runChipAttackState -> sub_80E24B8 | 0 | none |
| 0x0ad | FstGauge | 0x15/0x19 | ai_runChipAttackState -> sub_80E24B8 | 0 | none |
| 0x0ae | FullCust | 0x1c/0x05 | sub_80EC39C -> battle_fillCustGauge | 0 | none |
| 0x0af | BusterUp | 0x1c/0x0a | sub_80EC39C -> battle_addNaviStatByteAndSpawnArmEffect | 0 | none |
| 0x0b0 | BugFix | 0x15/0x1a | ai_runChipAttackState -> sub_80E49A2 | 18 | none |
| 0x0b1 | Invisibl | 0x15/0x01 | ai_runChipAttackState -> battle_spawnChipAttackObjectKind5D | 0 | none |
| 0x0b2 | Barrier | 0x15/0x04 | ai_runChipAttackState -> sub_80E3B50 | 0 | none |
| 0x0b3 | Barr100 | 0x15/0x04 | ai_runChipAttackState -> sub_80E3B50 | 0 | none |
| 0x0b4 | Barr200 | 0x15/0x04 | ai_runChipAttackState -> sub_80E3B50 | 0 | none |
| 0x0b5 | BblWrap | 0x15/0x04 | ai_runChipAttackState -> sub_80E3B50 | 0 | none |
| 0x0b6 | LifeAur | 0x15/0x04 | ai_runChipAttackState -> sub_80E3B50 | 0 | none |
| 0x0b7 | MagCoil | 0x44/0x00 | sub_80EE6FC | 10 | none |
| 0x0b8 | WhiCapsl | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x0b9 | Uninstll | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x0ba | AntiNavi | 0x15/0x14 | ai_runChipAttackState -> spawnBattleTrapMaybe_80E353E | 0 | none |
| 0x0bb | AntiDmg | 0x15/0x14 | ai_runChipAttackState -> spawnBattleTrapMaybe_80E353E | 0 | none |
| 0x0bc | AntiSwrd | 0x15/0x14 | ai_runChipAttackState -> spawnBattleTrapMaybe_80E353E | 0 | none |
| 0x0bd | AntiRecv | 0x15/0x14 | ai_runChipAttackState -> spawnBattleTrapMaybe_80E353E | 0 | none |
| 0x0be | CopyDmg | 0x23/0x00 | sub_80ECA34 | 0 | none |
| 0x0bf | LifeSync | 0x15/0x07 | ai_runChipAttackState -> sub_80E7464 | 12 | none |
| 0x0c0 | Atk+10 | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x0c1 | Navi+20 | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x0c2 | ColorPt | 0x15/0x1b | ai_runChipAttackState -> object_spawnType50Init | 0 | none |
| 0x0c3 | Atk+30 | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x0c4 | DblPoint | 0x15/0x1b | ai_runChipAttackState -> object_spawnType50Init | 0 | none |
| 0x0c5 | ElemTrap | 0x15/0x14 | ai_runChipAttackState -> spawnBattleTrapMaybe_80E353E | 0 | none |
| 0x0c6 | ColArmy | 0x1c/0x16 | sub_80EC39C -> battle_queuePartyObjectSprites | 12 | none |
| 0x0c7 | BlzrdBal | 0x15/0x15 | ai_runChipAttackState -> sub_80E7008 | 21 | none |
| 0x0c8 | TimeBom2 | 0x15/0x0a | ai_runChipAttackState -> sub_80E3242 | 20 | none |
| 0x0c9 | TimeBom3 | 0x15/0x0a | ai_runChipAttackState -> sub_80E3242 | 20 | none |
| 0x0ca | BigBomb | 0x12/0x0f | ai_attackDispatchHitElement | 0 | none |
| 0x0cb | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0cc | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0cd | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0ce | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0cf | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0d0 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0d1 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0d2 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0d3 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0d4 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0d5 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0d6 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0d7 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0d8 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0d9 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0da | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0db | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0dc | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x0dd | Roll | 0x1b/0x00 | sub_80EC350 -> sub_80C0DD8 | 0 | none |
| 0x0de | Roll2 | 0x1b/0x00 | sub_80EC350 -> sub_80C0DD8 | 0 | none |
| 0x0df | Roll3 | 0x1b/0x00 | sub_80EC350 -> sub_80C0DD8 | 0 | none |
| 0x0e0 | ProtoMan | 0x1b/0x01 | sub_80EC350 -> sub_80C2A4C | 15 | none |
| 0x0e1 | ProtoMn[EX] | 0x1b/0x01 | sub_80EC350 -> sub_80C2A4C | 15 | none |
| 0x0e2 | ProtoMn[SP] | 0x1b/0x01 | sub_80EC350 -> sub_80C2A4C | 15 | none |
| 0x0e3 | HeatMan | 0x1b/0x02 | sub_80EC350 -> spawnType7BattleObject | 11 | none |
| 0x0e4 | HeatMan[EX] | 0x1b/0x02 | sub_80EC350 -> spawnType7BattleObject | 11 | none |
| 0x0e5 | HeatMan[SP] | 0x1b/0x02 | sub_80EC350 -> spawnType7BattleObject | 11 | none |
| 0x0e6 | ElecMan | 0x1b/0x03 | sub_80EC350 -> object_spawnKind8Attached | 10 | none |
| 0x0e7 | ElecMan[EX] | 0x1b/0x03 | sub_80EC350 -> object_spawnKind8Attached | 10 | none |
| 0x0e8 | ElecMan[SP] | 0x1b/0x03 | sub_80EC350 -> object_spawnKind8Attached | 10 | none |
| 0x0e9 | SlashMan | 0x1b/0x04 | sub_80EC350 -> sub_80BA1B0 | 16 | hold |
| 0x0ea | SlashMn[EX] | 0x1b/0x04 | sub_80EC350 -> sub_80BA1B0 | 16 | hold |
| 0x0eb | SlashMn[SP] | 0x1b/0x04 | sub_80EC350 -> sub_80BA1B0 | 16 | hold |
| 0x0ec | EraseMan | 0x1b/0x05 | sub_80EC350 -> sub_80BB7F6 | 18 | time |
| 0x0ed | EraseMn[EX] | 0x1b/0x05 | sub_80EC350 -> sub_80BB7F6 | 18 | time |
| 0x0ee | EraseMn[SP] | 0x1b/0x05 | sub_80EC350 -> sub_80BB7F6 | 18 | time |
| 0x0ef | ChrgeMan | 0x1b/0x06 | sub_80EC350 -> sub_80BBAC6 | 12 | none |
| 0x0f0 | ChrgeMn[EX] | 0x1b/0x06 | sub_80EC350 -> sub_80BBAC6 | 12 | none |
| 0x0f1 | ChrgeMn[SP] | 0x1b/0x06 | sub_80EC350 -> sub_80BBAC6 | 12 | none |
| 0x0f2 | SpoutMan | 0x1b/0x07 | sub_80EC350 -> object_spawnType9WithProps | 12 | none |
| 0x0f3 | SpoutMn[EX] | 0x1b/0x07 | sub_80EC350 -> object_spawnType9WithProps | 12 | none |
| 0x0f4 | SpoutMn[SP] | 0x1b/0x07 | sub_80EC350 -> object_spawnType9WithProps | 12 | none |
| 0x0f5 | TmhkMan | 0x1b/0x08 | sub_80EC350 -> object_spawnType10Linked | 9 | none |
| 0x0f6 | TmhkMan[EX] | 0x1b/0x08 | sub_80EC350 -> object_spawnType10Linked | 9 | none |
| 0x0f7 | TmhkMan[SP] | 0x1b/0x08 | sub_80EC350 -> object_spawnType10Linked | 9 | none |
| 0x0f8 | TenguMan | 0x1b/0x09 | sub_80EC350 -> sub_80B9F0E | 10 | none |
| 0x0f9 | TenguMn[EX] | 0x1b/0x09 | sub_80EC350 -> sub_80B9F0E | 10 | none |
| 0x0fa | TenguMn[SP] | 0x1b/0x09 | sub_80EC350 -> sub_80B9F0E | 10 | none |
| 0x0fb | GrndMan | 0x1b/0x0a | sub_80EC350 -> battle_setupSpawnedType17Object | 0 | none |
| 0x0fc | GrndMan[EX] | 0x1b/0x0a | sub_80EC350 -> battle_setupSpawnedType17Object | 0 | none |
| 0x0fd | GrndMan[SP] | 0x1b/0x0a | sub_80EC350 -> battle_setupSpawnedType17Object | 0 | none |
| 0x0fe | DustMan | 0x1b/0x0b | sub_80EC350 -> sub_80BC0DA | 19 | none |
| 0x0ff | DustMan[EX] | 0x1b/0x0b | sub_80EC350 -> sub_80BC0DA | 19 | none |
| 0x100 | DustMan[SP] | 0x1b/0x0b | sub_80EC350 -> sub_80BC0DA | 19 | none |
| 0x101 | BlastMan | 0x1b/0x0c | sub_80EC350 -> battle_spawnType6Object | 10 | none |
| 0x102 | BlastMn[EX] | 0x1b/0x0c | sub_80EC350 -> battle_spawnType6Object | 10 | none |
| 0x103 | BlastMn[SP] | 0x1b/0x0c | sub_80EC350 -> battle_spawnType6Object | 10 | none |
| 0x104 | DiveMan | 0x1b/0x0d | sub_80EC350 -> sub_80B9B6E | 0 | none |
| 0x105 | DiveMan[EX] | 0x1b/0x0d | sub_80EC350 -> sub_80B9B6E | 0 | none |
| 0x106 | DiveMan[SP] | 0x1b/0x0d | sub_80EC350 -> sub_80B9B6E | 0 | none |
| 0x107 | CrcusMan | 0x1b/0x0e | sub_80EC350 -> battle_spawnType14Object | 17 | none |
| 0x108 | CrcusMn[EX] | 0x1b/0x0e | sub_80EC350 -> battle_spawnType14Object | 17 | none |
| 0x109 | CrcusMn[SP] | 0x1b/0x0e | sub_80EC350 -> battle_spawnType14Object | 17 | none |
| 0x10a | JudgeMan | 0x1b/0x0f | sub_80EC350 -> spawn_battleObjectF | 26 | none |
| 0x10b | JudgeMn[EX] | 0x1b/0x0f | sub_80EC350 -> spawn_battleObjectF | 26 | none |
| 0x10c | JudgeMn[SP] | 0x1b/0x0f | sub_80EC350 -> spawn_battleObjectF | 26 | none |
| 0x10d | ElmntMan | 0x1b/0x10 | sub_80EC350 -> sub_80BAE16 | 32 | time |
| 0x10e | ElmntMn[EX] | 0x1b/0x10 | sub_80EC350 -> sub_80BAE16 | 32 | time |
| 0x10f | ElmntMn[SP] | 0x1b/0x10 | sub_80EC350 -> sub_80BAE16 | 32 | time |
| 0x110 | Colonel | 0x1b/0x11 | sub_80EC350 -> sub_80B84EC | 17 | none |
| 0x111 | Colonel[EX] | 0x1b/0x11 | sub_80EC350 -> sub_80B84EC | 17 | none |
| 0x112 | Colonel[SP] | 0x1b/0x11 | sub_80EC350 -> sub_80B84EC | 17 | none |
| 0x113 | HackJack | 0x1b/0x12 | sub_80EC350 -> 0x0 | 0 | none |
| 0x114 | HackJck[EX] | 0x1b/0x12 | sub_80EC350 -> 0x0 | 0 | none |
| 0x115 | HackJck[SP] | 0x1b/0x12 | sub_80EC350 -> 0x0 | 0 | none |
| 0x116 | Django | 0x1b/0x13 | sub_80EC350 -> 0x0 | 0 | none |
| 0x117 | Django2 | 0x1b/0x13 | sub_80EC350 -> 0x0 | 0 | none |
| 0x118 | Django3 | 0x1b/0x13 | sub_80EC350 -> 0x0 | 0 | none |
| 0x119 | PunchArm | 0x15/0x26 | ai_runChipAttackState -> sub_80E979C | 9 | none |
| 0x11a | NeedlArm | 0x15/0x26 | ai_runChipAttackState -> sub_80E979C | 9 | none |
| 0x11b | PuzzlArm | 0x15/0x26 | ai_runChipAttackState -> sub_80E979C | 9 | none |
| 0x11c | BoomrArm | 0x15/0x26 | ai_runChipAttackState -> sub_80E979C | 9 | none |
| 0x11d | SyncTrgr | 0x1c/0x0d | sub_80EC39C -> sub_80EC44C | 1 | none |
| 0x11e | DrkSword | 0x13/0x06 | aiAttack_runAttackSpawnState | 0 | none |
| 0x11f | DarkThnd | 0x1f/0x00 | sub_80EC7A6 | 0 | none |
| 0x120 | DrkRecov | 0x20/0x08 | sub_80EC844 | 0 | none |
| 0x121 | DarkInvs | 0x15/0x26 | ai_runChipAttackState -> sub_80E979C | 9 | none |
| 0x122 | DarkPlus | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x123 | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x124 | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x125 | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x126 | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x127 | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x128 | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x129 | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x12a | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x12b | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x12c | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x12d | Bass | 0x1b/0x1a | sub_80EC350 -> spawnBassChipObject_80C3B30 | 16 | none |
| 0x12e | BigHook | 0x1b/0x17 | sub_80EC350 -> sub_80EA11C | 0 | none |
| 0x12f | DeltaRay | 0x1b/0x1c | sub_80EC350 -> sub_80C2F96 | 21 | none |
| 0x130 | ColForce | 0x1c/0x0f | sub_80EC39C -> battle_spawnKind80InheritingElement | 14 | none |
| 0x131 | BugRSwrd | 0x15/0x26 | ai_runChipAttackState -> sub_80E979C | 9 | none |
| 0x132 | BassAnly | 0x1b/0x1b | sub_80EC350 -> sub_80C3E98 | 26 | none |
| 0x133 | MetrKnuk | 0x15/0x20 | ai_runChipAttackState -> object_spawnType76WithFields | 22 | none |
| 0x134 | CrossDiv | 0x1b/0x11 | sub_80EC350 -> sub_80B84EC | 17 | none |
| 0x135 | HubBatc | 0x15/0x26 | ai_runChipAttackState -> sub_80E979C | 9 | none |
| 0x136 | BgDthThd | 0x15/0x26 | ai_runChipAttackState -> sub_80E979C | 9 | none |
| 0x137 | DblBeast | 0x15/0x25 | ai_runChipAttackState -> sub_80E943E | 47 | none |
| 0x138 | Gregar | 0x15/0x22 | ai_runChipAttackState -> 0x0 | 0 | none |
| 0x139 | Falzar | 0x15/0x23 | ai_runChipAttackState -> 0x0 | 0 | none |
| 0x13a | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x13b | BatCan1 | 0x19/0x00 | sub_80EC0E6 | 12 | none |
| 0x13c | BatCan2 | 0x19/0x01 | sub_80EC0E6 | 12 | none |
| 0x13d | BatCan3 | 0x19/0x02 | sub_80EC0E6 | 12 | none |
| 0x13e | BatCan4 | 0x19/0x03 | sub_80EC0E6 | 12 | none |
| 0x13f | BeastOut | 0x1c/0x00 | sub_80EC39C -> battle_stepObjectForward | 0 | none |
| 0x140 | GigaCan1 | 0x14/0x04 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x141 | GigaCan2 | 0x14/0x05 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x142 | GigaCan3 | 0x14/0x06 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x143 | WideBrn1 | 0x27/0x00 | battle_hitElementDispatch | 0 | none |
| 0x144 | WideBrn2 | 0x27/0x00 | battle_hitElementDispatch | 0 | none |
| 0x145 | WideBrn3 | 0x27/0x00 | battle_hitElementDispatch | 0 | none |
| 0x146 | FlmHook1 | 0x1c/0x0e | sub_80EC39C -> sub_80EA11C | 0 | none |
| 0x147 | FlmHook2 | 0x1c/0x0e | sub_80EC39C -> sub_80EA11C | 0 | none |
| 0x148 | FlmHook3 | 0x1c/0x0e | sub_80EC39C -> sub_80EA11C | 0 | none |
| 0x149 | PwrWave1 | 0x31/0x01 | aiAttack_dispatchHitElement | 3 | none |
| 0x14a | PwrWave2 | 0x31/0x01 | aiAttack_dispatchHitElement | 3 | none |
| 0x14b | PwrWave3 | 0x31/0x01 | aiAttack_dispatchHitElement | 3 | none |
| 0x14c | CornFsta | 0x15/0x1d | ai_runChipAttackState -> object_spawnBattleChip | 21 | none |
| 0x14d | ParaShl | 0x2c/0x00 | sub_80ED25C | 9 | none |
| 0x14e | DestPuls | 0x42/0x00 | sub_80EE55E | 0 | none |
| 0x14f | TimeBom+ | 0x15/0x0a | ai_runChipAttackState -> sub_80E3242 | 20 | none |
| 0x150 | StreamHd | 0x43/0x01 | sub_80EE634 | 10 | none |
| 0x151 | SuprSpr | 0x30/0x01 | sub_80ED55C | 12 | none |
| 0x152 | H-Burst | 0x34/0x0a | sub_80ED810 | 11 | none |
| 0x153 | LifeSrd | 0x13/0x05 | aiAttack_runAttackSpawnState | 0 | none |
| 0x154 | GreatYo | 0x18/0x01 | sub_80EC02A | 0 | none |
| 0x155 | PitHocky | 0x26/0x00 | aiAttack_dispatchElementHandler | 0 | none |
| 0x156 | PoisPhar | 0x15/0x11 | ai_runChipAttackState -> sub_80E4164 | 12 | none |
| 0x157 | BodyGrd | 0x15/0x14 | ai_runChipAttackState -> spawnBattleTrapMaybe_80E353E | 0 | none |
| 0x158 | DblHero | 0x15/0x1e | ai_runChipAttackState -> spawnDblHeroSetupObject_80E8058 | 26 | none |
| 0x159 | Darkness | 0x1b/0x18 | sub_80EC350 -> battle_spawnChildObjectAtPanel | 27 | none |
| 0x15a | MstrCros | 0x1b/0x16 | sub_80EC350 -> battle_spawnType23ObjectWithProps | 41 | none |
| 0x15b | SunMoon | 0x1b/0x19 | sub_80EC350 -> spawnType1Object_0x24_80BF6AE | 37 | none |
| 0x15c | TwinLdrs | 0x1b/0x14 | sub_80EC350 -> sub_80BD9A2 | 32 | none |
| 0x15d | CrosOver | 0x1b/0x15 | sub_80EC350 -> sub_80BE3E8 | 30 | none |
| 0x15e | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x15f | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x160 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x161 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x162 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x163 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x164 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x165 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x166 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x167 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x168 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x169 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x16a | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x16b | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x16c | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x16d | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x16e | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x16f | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x170 | - | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x171 | ???? | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x172 | FtrSword | 0x13/0x09 | aiAttack_runAttackSpawnState | 0 | none |
| 0x173 | SonicBom | 0x55/0x00 | ai_attackEndDispatchByHitElement | 4 | none |
| 0x174 | Curse | 0x55/0x00 | ai_attackEndDispatchByHitElement | 4 | none |
| 0x175 | Punisher | 0x55/0x00 | ai_attackEndDispatchByHitElement | 4 | none |
| 0x176 | CrosSwrd | 0x13/0x0a | aiAttack_runAttackSpawnState | 0 | none |
| 0x177 | SprSonic | 0x55/0x01 | ai_attackEndDispatchByHitElement | 4 | none |
| 0x178 | DblDream | 0x13/0x0b | aiAttack_runAttackSpawnState | 0 | none |
| 0x179 | Rush | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x17a | Beat | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x17b | Tango | 0x14/0x00 | aiAttack_dispatchStateHandler_80EBC0E | 0 | none |
| 0x17c | IceCube | 0x15/0x06 | ai_runChipAttackState -> sub_80E46B6 | 4 | none |
| 0x17d | Z Saver | 0x5b/0x00 | sub_80EFEE0 | 6 | mash |
| 0x17e | WhiCapsl | 0x15/0x01 | ai_runChipAttackState -> battle_spawnChipAttackObjectKind5D | 0 | none |
| 0x17f | PrpCapsl | 0x15/0x03 | ai_runChipAttackState -> sub_80E2566 | 11 | none |
| 0x180 | PnkCapsl | 0x15/0x03 | ai_runChipAttackState -> sub_80E2566 | 11 | none |
| 0x181 | HealBall | 0x15/0x03 | ai_runChipAttackState -> sub_80E2566 | 11 | none |
| 0x182 | MagPanl | 0x15/0x03 | ai_runChipAttackState -> sub_80E2566 | 11 | none |
| 0x183 | FinalGun | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x184 | NumTrap | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x185 | - | 0x1c/0x00 | sub_80EC39C -> battle_stepObjectForward | 0 | none |
| 0x186 | BeastOut | 0x15/0x03 | ai_runChipAttackState -> sub_80E2566 | 11 | none |
| 0x187 | BeastOut | 0x15/0x03 | ai_runChipAttackState -> sub_80E2566 | 11 | none |
| 0x188 | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x189 | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x18a | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x18b | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x18c | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x18d | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x18e | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x18f | - | 0x1c/0x03 | sub_80EC39C -> battle_onHit | 0 | none |
| 0x19a | StepSwrd | 0x13/0x01 | aiAttack_runAttackSpawnState | 0 | none |

Last updated: 2026-12-05 12:20 EST
