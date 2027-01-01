# Bugs of the original game that the port fixes

Rule (user, 2026-12-31): undefined behaviour of the original is not copied into the C. The C does what the code was
most likely meant to do, and this file logs each fix. Undefined here means: a read or write through a wrong address, a
value that was never set, a jump or a return with a stack frame that does not fit. bn6f stays byte-identical; its code
is not changed.

Each entry says what the original does, what was meant and why we think so, what the C does, and where a player can see
it. A fixed function differs from the original on that path, so no route or stored call may take it: they compare with
the original.

## Fixed

### 1. Cancelled attack without a linked object: `battle_endRelatedObject2Anim_80F0700`
- **Original:** with no second related object it branches to `loc_80F073E`, in the middle of
  `aiAttack_windupThenSpawnHitsAhead_80F0728`. That code counts down another attack, can strike the panels ahead, and
  ends in `pop {r4,r6,pc}` on a frame of one word, so it also takes the return addresses of its two callers.
- **Meant:** return. `battle_resetObjectOnBattleEnd` and `battle_endRelatedObjectAnims` make the same check and just
  go on. bn6f marks the branch as an error.
- **C:** does nothing without a related object.
- **Seen:** only if the player's attack with AI index 1, action 9 is cancelled before its object exists. Found by a
  made-up scenario; no recorded play does it.
- **Show:** `grep -n -A12 '^battle_endRelatedObject2Anim_80F0700:' bn6f/asm/asm31.s`

### 2. Objects without free collision data: wrong return
- **Original:** these set-up functions save `{r7,lr}` (the aura `{r4,lr}`), free the object when there is no room for its
  collision data, and then return with `pop {pc}`. That jumps to the value of r7 or r4.
- **Where:** `battleObject_t3_0x2_initMovingHitbox_80C51CC`, `battleObject_auraInit_80C57F4`,
  `battleObject_initSpawnAndLaunch_80CF3DC`, `battleObject_initLaunchToTargetPanel_80DBF04`,
  `battle_initFlyToPanelAttack`; in dead code also `battle_initLinkedBarrier`.
- **Meant:** a normal return; the object is already freed.
- **C:** returns normally (since their conversion; the dead one is kept as it is).
- **Show:** `grep -n 'pop {pc}' bn6f/asm/asm31.s | grep -E '^(31273|32179|54830|84558|88835|46666):'`

### 3. Chatbox check command out of range: `chatbox_EF_checkflag`
- **Original:** a command number above the table reads past it and jumps to whatever is there.
- **Meant:** no script has such a number.
- **C:** ignores the command (since its conversion).
- **Show:** `grep -n 'out-of-range opcodes would read past' cport/src/game/chatbox.c`

### 4. Rock on the field: `battle_spawnRockObject_80D2430`
- **Original:** reads the new rock's old flags with `ldrb r2,[r1]`, where r1 is the panel column (1 to 6). That is an
  address in the BIOS, so the console returns a leftover of its last BIOS call.
- **Meant:** `ldrb r2,[r0]`: the rock's own flags. The next line writes the result to the rock.
- **C:** adds the rock's two flag bits to its own flags.
- **Show:** `grep -n -A22 '^battle_spawnRockObject_80D2430:' bn6f/asm/asm31.s`
- **Seen in play:** the stray value makes the original draw a new rock one frame early, behind the black screen of a battle that
  loads (`beastsp_r1`, game frame 305840). That one difference is listed in `tools/verify/known_route_diffs.tsv`.

### 5. Panel ahead without an opposing player: `object_getNextPanelCoordsTowardDiagonalPlayer_80DCA38`
- **Original:** the direction is stored only after a player was found, but used in any case ("can be accessed before
  written to", bn6f).
- **Meant:** the panel straight ahead, as for a player who is not on a diagonal.
- **C:** asks for the direction first.
- **Show:** `grep -n -A62 '^object_getNextPanelCoordsTowardDiagonalPlayer_80DCA38:' bn6f/asm/asm31.s`

### 6. Clearing the marks of a list: `battle_fieldLockDispatch_8120018`
- **Original:** before a sort, empty entries get the mark 0x7FFFFFFF; after it the marks go back to 0. At the first row
  without a mark, `bne` skips the line that restores the base address, and the other rows are read at wild addresses.
- **Meant:** look at every row.
- **C:** does.
- **Show:** `grep -n -A62 '^battle_fieldLockDispatch_8120018:' bn6f/asm/asm32.s`

### 7. Judge Man's panel: `judgemanChoosePanel_80FCCBC`
- **Original:** tries fixed offsets or a panel region, and the other one if the first finds nothing. After a region search
  the offset index still holds the region's number (0x10), so only one entry behind the table of 6 is read.
- **Meant:** try all six offsets.
- **C:** starts at 0.
- **Show:** `grep -n -A88 '^judgemanChoosePanel_80FCCBC:' bn6f/asm/asm31.s`

### 8. Mark written into ROM: `object_spawnType4Obj8CAtPanel_80EA11C`
- **Original:** sets a byte through r7, which is a jump table in ROM here ("oops!", bn6f). The console ignores the write.
- **Meant:** mark a byte in RAM; which one is unknown.
- **C:** writes only when the address is not ROM.
- **Show:** `grep -n -A30 '^object_spawnType4Obj8CAtPanel_80EA11C:' bn6f/asm/asm31.s`

### 9. Code letters in the library view: `drawCodedChipRow_8047664`
- **Original:** the library view should show no code letter for a chip that neither event flag 0x1E20 + chip nor
  0x2420 + chip marks. The test reads the view through r5, which the drawing of the name has just used for something else, so
  the letter is never hidden.
- **Meant:** hide it. The strip beside it does the same for the same chips (`draw_chip_row_strip`).
- **C:** takes the view from the menu.
- **Show:** `grep -n -A46 '^drawCodedChipRow_8047664:' bn6f/asm/asm03_2.s`

### 10. Link strengths after a failed request: `rfu_STC_readChildList` (wireless adapter)
- **Original:** when the request fails it still uses the four link strengths on its stack, which were never filled.
- **Meant:** no strength known, so no child counts as seen.
- **C:** starts them at 0.
- **Show:** `grep -n -A60 '^rfu_STC_readChildList:' bn6f/asm/libs.s`

### 11. Card animation without a player: `battle_cardDrawAnimUpdate` (dead code)
- **Original:** without a player it leaves the saved object on the stack and returns to that address.
- **C:** returns normally (since its conversion).

### 12. Charge effect: `battle_emitArmEffectFromTimer`
- **Original:** saves `{lr}` and returns with `pop {r4,pc}`: r4 gets its own return address and it returns to the caller of
  its caller, `object_runParam3StateHandler`. That one had nothing left to do, so nobody notices.
- **Meant:** `pop {pc}`.
- **C:** returns normally, and its caller no longer builds a stack frame for it.
- **Show:** `grep -n -A40 '^battle_emitArmEffectFromTimer:' bn6f/asm/asm31.s`

### 13. Value of a boss's thrown attack: `battle_runBossAttackPhase`
- **Original:** looks the attack's value up by the attack variant at r7 + 3 (`aiAttack_lookupTierAttackValue_80EBB34`), but never
  sets r7. It still holds the object's list node from the loop over all objects, so the byte read is the top byte of a RAM
  address: 2.
- **Meant:** the value of an ordinary attack. Variants 0 to 11 all have 3 in `byte_80EBB64`, and so does the stray 2.
- **C:** uses 3.
- **Seen:** nowhere; the value is the same.
- **Show:** `grep -n -A50 '^battle_runBossAttackPhase:' bn6f/asm/asm31.s; grep -n -A62 'ldr r7, .eBattleObjectsLinkedListStart_p' bn6f/asm/asm00_1.s`

## Open
- `battle_targetActorTwoColumnsAhead_80E72C8`: without a target it jumps into `battle_updateTrackedHpGauges`, which returns on a
  frame that is not its own. Recorded play takes this path. What was meant is not clear yet (which phase comes next?), so
  the C still does the same (`loc_80E73C4` in asm31_80E0F02.c).
- `ai_invalidateRelatedObjectAnimCopy` overwrites its return address and leaves through another function's `pop {pc}`. bn6f
  explains why this does no harm; to be written as a plain return when its table is typed.

## Looked at, not a fault of the game
- **Garbage colours:** three made-up boss attack steps (AI index 1, 5 and 16) load a palette through an invalid pointer,
  because the boss's sprite has no such animation. The original shows its copy loop's own instructions
  (`3e04 51aa`), the port an instruction of its own (`e581e000`). The scenario was wrong, not the game: the steps are
  taken out of `scn_u3_actors`.

## Strange, but well defined: kept
These follow a fixed rule on every console, so they are part of how the game plays.
- `search_player_actor` (asm00_2.c) tests the same first slot on every pass.
- `count_matching_entries` (asm03_2.c) goes on with the new count in place of the searched ID.
