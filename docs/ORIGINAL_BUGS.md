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
- **Show:** `grep -n 'out-of-range opcodes would read past' cport/src/game/text/chatbox_commands.c`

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

### 14. Chip that shares HP, without a target: `battle_targetActorTwoColumnsAhead_80E72C8`
- **Original:** when the battle forbids the chip, when nobody stands two columns ahead, or when there is no other opponent, it
  branches to `loc_80E73C4`, in the middle of `battle_updateTrackedHpGauges`. That code ends in `add sp,#0xc; pop {r4,r6,r7,pc}` on a
  frame of four words, so it returns to the caller of `t4_0x5c_80E7260`, three callers up, with return addresses in r4, r6 and r7.
- **Meant:** a normal return. None of the three callers had anything left to do. The code it runs on the way is useful: it
  counts the timer down and then ends the action, as after a hit, so the battle goes on.
- **C:** does the same count (`tick_hp_gauges`) and returns normally. When no object slot is free for the marker, the original writes the
  marker's position to address 0x34; the C leaves it out.
- **Seen:** nothing differs on the screen. Recorded play takes the path (`scn_c11_6`), so its 10 calls are listed in
  `tools/retest_known.tsv` ("return target differs").
- **Show:** `grep -n -A100 '^battle_targetActorTwoColumnsAhead_80E72C8:' bn6f/asm/asm31.s`

### 15. Link menu without a link: `submenu_step`
- **Original:** when the link step is not busy, asks for nothing and byte 5 of `eS200BC50` is 0, it sets the menu's state to 0x10. Its table has
  only the states 0 to 0xC, so the handler's address is read from the code behind the table.
- **Meant:** a fifth handler, which this version does not have. No recorded play sets the state.
- **C:** sets the state and runs no handler.
- **Show:** `grep -n -A46 '^submenu_step:' bn6f/asm/asm36.s`

### 16. Length of a text command: `sub_3006C8E`
- **Original:** to skip a command of the stream it loads the first word of its table of lengths (0x05040404) instead of the table's address, and
  takes the length from palette memory ("oops! forgot the pool label!", bn6f).
- **Meant:** the length from the table `byte_3006C9C`, by the command's kind.
- **C:** does, and keeps the tile position, which the load of the table overwrites too. `render_script_to_buffer` skips such a command itself.
  No recorded play runs it.
- **Show:** `grep -n -A14 '^sub_3006C8E:' bn6f/asm/asm38.s`

### 17. Return of an attack step: `ai_invalidateRelatedObjectAnimCopy`
- **Original:** the call inside it overwrites its return address, which it never saved. It then branches into `sub_8107E72` behind that
  function's `push {lr}`, so the `pop {pc}` there takes the frame of `indexByActorTypeAndAIIdxThenDispatch_800F420`, its caller, and returns
  to the caller of that.
- **Meant:** a normal return. The caller had only its own `pop {pc}` left to do.
- **C:** does the same work and returns normally. The C of the caller has no such frame, so the old return would have taken a wrong word.
- **Seen:** nothing differs on the screen. Recorded play runs it (`scn_n_r4_ai18`), so its 2 calls are listed in
  `tools/retest_known.tsv` ("return target differs").
- **Show:** `grep -n -A10 '^ai_invalidateRelatedObjectAnimCopy:' bn6f/asm/asm31.s`

### 18. Text commands without a handler: `textGfx_renderScriptToBuffer_3006B94`
- **Original:** the handler table has no routine for 0xEB, 0xED, 0xF0, 0xF3, 0xF4, 0xF7 to 0xF9 and 0xFB to 0xFE. Such a command jumps to
  address 0.
- **Meant:** no use of such a command is known; ending the script is our choice.
- **C:** the script ends there.
- **Seen:** no recorded call shows it: all of them end the same in the original and in the C
  (`python3 tools/retest.py textGfx_renderScriptToBuffer_3006B94`).
- **Show:** `grep -n -A60 '^textGfx_renderScriptToBuffer_3006B94:' bn6f/asm/asm38.s`

### 19. Registers of the caller: `chatbox_drawCustomBoxTiles_30070B4`
- **Original:** saves r8 and r9 and takes them from the stack in the wrong order, so its caller gets the two exchanged.
- **Meant:** both as they were.
- **C:** leaves both as they were.
- **Seen:** nothing known: the two callers, `chatbox_interpreteAndDrawDialogChar` and its twin, use neither register.
- **Show:** `grep -n -A175 '^chatbox_drawCustomBoxTiles_30070B4:' bn6f/asm/asm38.s | grep -B2 -A2 'push {r\|pop {r\|, r[89]$'`

### 20. Store into the BIOS: `chatbox_initTextWindowGfx_804C348`
- **Original:** after it clears the text window, r5 holds the bottom edge of the cleared area (0x20) and no longer the chatbox, so
  the store of 4 at r5 + 0x10 goes to address 0x30 in the BIOS, where a store does nothing.
- **Meant:** probably the step byte at +0x10 of the record.
- **C:** leaves the store out, so the step byte keeps its value, as on the console.
- **Seen:** nothing: the store has no effect.
- **Show:** `grep -n -A50 '^chatbox_initTextWindowGfx_804C348:' bn6f/asm/asm03_2.s | grep -B2 'r5,#0x10'`

### 21. Count at a leftover address: `custMenuPressOK_8028D3A`
- **Original:** `custMenu_storeRequestFromCursorPhase_80293B0` counts a request at the address in a register that the chip walk before
  it left, a small number: an address in the BIOS, where a store does nothing.
- **Meant:** probably the request count of the menu's cursor record (a guess from the field offset).
- **C:** counts in a local record that is thrown away.
- **Seen:** nothing: the count is lost on both.
- **Show:** `grep -n -A40 '^custMenu_storeRequestFromCursorPhase_80293B0:' bn6f/asm/asm03_0.s`

### 22. Wrong register saved: `object_updateCollisionPanels_300777C`
- **Original:** copies r8 to r3, then pushes r0 instead of r3. At its end r8 gets that word, so every function above it finds the
  collision record there instead of its own r8. For a region that covers the whole field it also refreshes the flags of the panel
  (row, r8) instead of the panel (column, row) whose bit it has just set; r8 is then whatever a caller left.
- **Meant:** r8 as it was, and a refresh of each panel that got the bit, as the path for the other regions does.
- **C:** does both. The reference of the function test is repaired in the same way (`tools/lifter/repairs.txt`), so the functions above
  it are compared with r8 kept. The routes compare with a copy of the original ROM that has the repairs 22 to 24
  (`tools/verify/repaired_rom.py`); against the unrepaired one 42 of 140 routes differ, against the copy none.
- **Seen:** no function above it reads r8. In the original the wrong refresh finds no such panel and does nothing, so the flags of
  these panels follow later.
- **Show:** `grep -n -A90 '^object_updateCollisionPanels_300777C:' bn6f/asm/asm38.s | grep 'r8\|push {r0}\|pop {r0}'`

### 23. Position loaded once for two spawns: `battleObject_beginDestructionSequence_801746E`
- **Original:** loads the object's position into r1 to r3 and calls the spawner twice. The first call leaves other values there (the
  address of an object list, for one), so the second effect stands at a meaningless place.
- **Meant:** two effects at the object's position.
- **C:** spawns both there.
- **Seen:** the second effect is off the screen in the original.
- **Show:** `grep -n -A40 '^battleObject_beginDestructionSequence_801746E:' bn6f/asm/asm00_2.s | grep -A4 'ldmia'`

### 24. Vertical drift read from the BIOS: `battle_addDriftToBg3Scroll_804CE0C`
- **Original:** loads the horizontal drift over its own table pointer, so it reads the vertical drift from BIOS address 9 and not
  from the table, which holds 8 for both.
- **Meant:** both from the table.
- **C:** does that, and so do the references of the function test and of the routes.
- **Seen:** the BIOS cannot be read from outside, so the console gives the BIOS word it fetched last, and the vertical speed of the
  background hangs on that. With the repair it moves down as fast as across.
- **Show:** `grep -n -A8 '^battle_addDriftToBg3Scroll_804CE0C:' bn6f/asm/asm03_2.s`

### 25. Collision flags joined and then lost: `object_presentCollisionData`
- **Original:** joins the flags of this frame's collisions with the collected ones in r0, but stores r1, which is whatever the
  caller left there: an address, a coordinate, a count. Outside a time stop the word is cleared again at once; in a time stop it stays.
- **Meant:** store the joined flags, so that hits during a time stop are collected.
- **C:** does that, and so do the references of the function test and of the routes. About 250 calls handed the leftover value on.
- **Show:** `grep -n -A14 '^object_presentCollisionData:' bn6f/asm/asm00_2.s`

### 40. Row that a sword enemy avoids: `aiSwordy_selectTurnAction_810B49C`
- **Original:** it calls the panel picker `aiSwordy_pickRandomFreePanel_810B65E` with the flag word of `object_getFlag` still in r0.
  The picker takes that as an object and reads its panel row (+0x13): a byte of the BIOS or of no meaning.
- **Meant:** the target in r0. The attack step that calls the same picker through `PanelChooseCallback`
  (`ai_attackStepMoveToTargetPanel`) loads `TargetObjectPtr` into r0, and the closest enemy was stored there just before.
- **C:** passes the closest enemy. So the enemy moves to a panel outside the row of its target, or into that row when no
  other panel is free. Without an enemy the picker finds no panel, and the enemy waits; it also rolls no random number then.
  The steps that load the callback itself into r0 (`aiAttack_reservePanelOrExit_80F2FE4` and others) do not run with this picker:
  it is only stored here, for action 0xD, whose handler is `genericAI_movementRelated_8109952`.
- **Seen:** the panel a sword enemy moves to. 3 of the 6 recorded calls (route `scn_st2_r11_sw`) differ, and 2 of the 10 filled
  ones, so a recorded battle with such an enemy may go on differently.
- **Show:** `grep -n -A60 '^aiSwordy_selectTurnAction_810B49C:' bn6f/asm/asm31.s | grep -B3 'aiSwordy_pickRandom'`

### 41. Panels of three enemies, without an enemy: `ai_sortEnemyPanelCoords`
- **Original:** it writes the panels of three enemies, and takes the first one again when there are fewer. With no enemy at all
  the first entry of its list is never written, so it takes a leftover stack word as an object and reads a panel from there.
- **Meant:** nothing: the attack is made for a battle with an enemy in it.
- **C:** writes 0 for each panel, which is no panel.
- **Seen:** never in the recorded calls: all of them have an enemy. One filled call has none (`tools/retest_known.tsv`).
- **Show:** `grep -n -A30 '^ai_sortEnemyPanelCoords:' bn6f/asm/asm31.s`

### 42. Second attack with one panel: `ai_spawnAttackOnShuffledPanels_80FAC34`
- **Original:** after the attack on the target's panel it goes through the shuffled panel list from entry 1 on, and tests the end of
  the list only after an attack. With one panel in the list, entry 1 is a stack byte that was never written.
- **Meant:** no further attack when the list has no further panel.
- **C:** tests the end first, so there is no second attack then.
- **Seen:** nothing in the recorded and filled calls: none has a list of one panel.
- **Show:** `grep -n -A50 '^ai_spawnAttackOnShuffledPanels_80FAC34:' bn6f/asm/asm31.s | grep -A14 'loc_80FAC6C:'`

### 50. Entry of an empty address: `battle_getHitSlideDelta`
- **Original:** the function picks a table entry by the slide bits 2 to 5 of the hit modifier. With none of them set, the entry's
  address stays the small number it started with, so the slide is read from the BIOS.
- **Meant:** no slide.
- **C:** returns no slide and keeps the direction.
- **Seen:** nothing in the recorded calls; three synthetic calls show it (`tools/retest_known.tsv`).
- **Show:** `grep -n -A40 '^battle_getHitSlideDelta:' bn6f/asm/asm00_2.s`

### 51. Table on the stack too small: `battle_rollChargeShotOutcome_8013D5E`
- **Original:** it fills a table of 16 bytes on the stack with as many marks as the chance says, without a limit. A chance above 16
  overwrites the saved registers and the return address.
- **Meant:** 16 is certainty.
- **C:** stops at 16 marks.
- **Seen:** nothing in the recorded calls; two synthetic calls show it (`tools/retest_known.tsv`).
- **Show:** `grep -n -A40 '^battle_rollChargeShotOutcome_8013D5E:' bn6f/asm/asm00_2.s`

### 52. List over its own variables: `battle_pickRandomRewardId_80AAA3C`
- **Original:** the rewards of the wanted rarity go into a list of halfwords at the start of a 12-byte stack frame, whose second word
  is the reward being looked at and whose third word is their number. From the third reward on the list and those two
  words overwrite each other, and from the seventh on it overwrites the saved registers.
- **Meant:** each reward of the wanted rarity has the same chance.
- **C:** counts them and then picks one.
- **Seen:** one synthetic call (`tools/retest_known.tsv`): the overwritten r4 and r5. The random number is used in the same way.
- **Show:** `grep -n -A60 '^battle_pickRandomRewardId_80AAA3C:' bn6f/asm/asm29.s`

### 60. Panel stored before the collision data exists: `battleObject_initOnRandomPanel_80CDD64`
- **Original:** the set-up picks a random panel and stores its column and row through the object's collision data pointer, but it
  creates the collision data only after that. The pointer of a new object is empty, so the two bytes go to the BIOS, which
  ignores them.
- **Meant:** nothing is lost: `object_setupCollisionData` copies the panel later.
- **C:** stores them only if there already is collision data.
- **Seen:** no difference in the function test.
- **Show:** `grep -n -A50 '^battleObject_initOnRandomPanel_80CDD64:' bn6f/asm/asm31.s`

### 80. List of length zero is sorted: `battle_fieldLockDispatch_8120018`
- **Original:** with no entries in the list, the sort loops still run once and compare and swap the 32 bytes in front of the
  list.
- **Meant:** there is nothing to sort.
- **C:** sorts nothing.
- **Seen:** not in a recorded game.
- **Show:** `grep -n -A60 '^battle_fieldLockDispatch_8120018:' bn6f/asm/asm32.s`

### 81. Entry written through a status number: `link_waitBothRecordsThenAdvancePuzzle_812F858`
- **Original:** when the link status says that nothing is sent but the records are checked, no outgoing record is fetched. The
  puzzle entry is then written through the status number, so it goes to an address near zero in the BIOS, which ignores it.
- **Meant:** the entry belongs in the outgoing record.
- **C:** writes the entry only when there is a record.
- **Seen:** no difference in the function test.
- **Show:** `grep -n -A50 '^link_waitBothRecordsThenAdvancePuzzle_812F858' bn6f/data/dat35.s`

### 82. Comparison goes on at a jump offset: `link_updateChoiceInput_812C884`
- **Original:** when the partner's record has the wrong marker and the menu's jump offset is not zero, the jump offset stays in
  the record register, and the next test reads memory at the offset plus 0x10.
- **Meant:** without a valid partner record there is nothing to compare.
- **C:** returns.
- **Seen:** not in a recorded game.
- **Show:** `grep -n -A60 '^link_updateChoiceInput_812C884' bn6f/data/dat33.s`

### 83. Row of no enemy: `battle_findApproachPanelTowardEnemy`
- **Original:** when no enemy is left, the search returns zero and the row is read from address 0x13 in the BIOS.
- **Meant:** there is no panel to approach.
- **C:** returns no panel.
- **Seen:** route `scn_vm_1`, game frame 3440: MegaMan has just been deleted, and a Mettaur hops one row down (the BIOS byte counts as a row
  below its own). In the repaired original (`tools/verify/repaired_rom.py`) and in the port it stays.
- **Show:** `grep -n -A30 '^battle_findApproachPanelTowardEnemy:' bn6f/asm/asm31.s`

### 84. Random pick from an emptied list: `ai_pickPanelInFrontOfEnemies`
- **Original:** the object's own panel is taken out of the list before the random pick. If two others stand so that the list
  holds only that panel twice, the list is empty and the random number is divided by zero.
- **Meant:** the object stays where it is, as it does when its own panel is the only entry.
- **C:** stays there.
- **Seen:** not in a recorded game.
- **Show:** `grep -n -A90 '^ai_pickPanelInFrontOfEnemies:' bn6f/asm/asm32.s`

### 85. An empty panel list is walked 2^32 times: `object_filterRebasedPanelRefs_8112426`
- **Original:** the loop tests its counter after the first pass, so a count of 0 wraps around and the loop runs on past the list.
- **Meant:** no panel is kept.
- **C:** returns 0.
- **Seen:** not in a recorded game.
- **Show:** `grep -n -A40 '^object_filterRebasedPanelRefs_8112426:' bn6f/asm/asm32.s`

### 90. Empty result compared with an address: `link_commMenuStepMatchPeerRecords_812AD04`
- **Original:** `link_storeRecordsAndGetCounterSlot_81323B0` returns 0xFFFFFFFF if there are no records. This step compares the
  result with the address of its own word `off_812AE30` instead. So without records it goes on, and reads the peer's record
  from 0xFFFFFFFF + 4, which is in the BIOS.
- **Meant:** no records, no match. The twin step `camera_checkLinkEndSync` compares with 0xFFFFFFFF.
- **C:** without records the peer does not match (`link_peer_types_match`).
- **Seen:** no difference in the function test.
- **Show:** `grep -n -A165 '^link_commMenuStepMatchPeerRecords_812AD04:' bn6f/asm/asm33.s`

### 91. Search for another class hangs: `chip_rollMarkedChipWithCode_80AABA4`
- **Original:** if the picked class has no chips, the function looks for one downwards, then upwards. The upward search adds 4 to
  the class itself, not only to the address. So its first round reads the picked class again, which is empty, and the class is
  then past the limit of 5. The function ends in an endless loop (`loc_80AAC1C`).
- **Meant:** the next class above that has chips.
- **C:** searches upwards one class at a time (`pick_random_chip`).
- **Seen:** no difference in the function test.
- **Show:** `grep -n -A110 '^chip_rollMarkedChipWithCode_80AABA4:' bn6f/asm/asm29.s`

### 92. Starting barrier loses the charge effect: `battle_applyNaviStartupState_8013892`
- **Original:** for a navi that starts a battle with a barrier, the function puts the barrier's number in r4 and does not restore the
  caller's r4. The caller, `playerObject_init_80172F0`, still needs r4 as the address of the navi's AI data. It adds 0x58 and stores
  the link to the charge effect there: at 0x59, in the BIOS, where nothing is written. The effect also takes its parameters from r4.
- **Meant:** the link goes into the AI data. `battle_destroyBattleObject_801741C` clears it there when the navi is deleted, and the
  effect ends itself when its link is 0 (`chargeShotChargeObject_update_80E0E20`).
- **C:** keeps r4, and so do the references of the function test and of the routes.
- **Seen:** route `scn_r4_boss1`: the charge effect is gone from frame 29015 on, in the original it stays.
- **Show:** `grep -n -A62 '^battle_applyNaviStartupState_8013892:' bn6f/asm/asm00_2.s`

### 100. Flip decided by a register that was never set: `object_setupVariantSprite`
- **Original:** the sprite of kind 4 comes in from the left or from the right (`Param3` picks the start and the direction). At the end
  it is flipped if r6 is not zero, but the function never sets r6. It holds what the caller of `entity_runAllUpdateHandlers_80465BC`
  left in r12.
- **Meant:** flip the one from the right. `sprite_initSidedVariantSprite_811D2F8`, the same function for the other sprites with two
  sides, loads r6 from `Param3` and ends with the same test.
- **C:** flips when `Param3` is not zero. The repaired original tests r2, which still holds the side.
- **Seen:** can show in any route that puts up a kind 4 sprite, as a mirrored picture.
- **Show:** `grep -n -A62 '^object_setupVariantSprite:' bn6f/asm/asm32.s`

## Open
Nothing at the moment.

## Looked at, not a fault of the game
- **Garbage colours:** three made-up boss attack steps (AI index 1, 5 and 16) load a palette through an invalid pointer,
  because the boss's sprite has no such animation. The original shows its copy loop's own instructions
  (`3e04 51aa`), the port an instruction of its own (`e581e000`). The scenario was wrong, not the game: the steps are
  taken out of `scn_u3_actors`.

### 101. A button read through a register that the attack has changed: `battle_runPwrAtkStep`
- **Original:** in a power attack it runs the step of the frame and then looks at `oAIData_JoypadPressed` through r4, which its caller
  set to the AI data. In the last step the attack itself runs, and several attacks change r4 and do not put it back (DollThunder sets
  it to 0x29 or 0x1906), so the button comes from another address, often in the BIOS.
- **Meant:** remember a press of A of the navi that attacks; it lets the next chip follow at once.
- **C:** reads the button from the AI data of the object. The repaired original does the same.
- **Seen:** can show in a route only if A is pressed (or the wrong address has bit 0 set) in the one frame in which such an attack
  changes r4, as a chip that follows or not.
- **Show:** `grep -A34 '^battle_runPwrAtkStep:' bn6f/asm/asm31.s; grep -A12 '^dollThunderAttack_init_80EE0DC:' bn6f/asm/asm31.s`

## Strange, but well defined: kept
These follow a fixed rule on every console, so they are part of how the game plays.
- `battle_chipSelectWaitButtonThenBranch_802C280` ends with a branch to another function's `pop {r6,pc}` when there is new virus
  data to show. That also leaves its caller, `battle_chipSelectStep_802BDC0`, which then draws no meter blocks and pushes no
  sound request in that frame. `run_chip_select_step` (battle/chip_select_list_screen.c) does the same with a return value.
- `search_player_actor` (battle/object_status.c) tests the same first slot on every pass.
- `count_matching_entries` (menu/chip_trader.c) goes on with the new count in place of the searched ID.
