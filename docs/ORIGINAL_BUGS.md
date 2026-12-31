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

### 2. Attack object without free collision data: `sub_80C51CC`
- **Original:** on the failure path it pushes `{r7,lr}` and returns with `pop {pc}`, so it jumps to the caller's r7.
- **Meant:** a normal return; the object is already freed at that point.
- **C:** returns normally (since its conversion).
- **Show:** `grep -n 'Original bug, on the failure path' cport/src/game/asm31.c`

### 3. Chatbox check command out of range: `chatbox_EF_checkflag`
- **Original:** a command number above the table reads past it and jumps to whatever is there.
- **Meant:** no script has such a number.
- **C:** ignores the command (since its conversion).
- **Show:** `grep -n 'out-of-range opcodes would read past' cport/src/game/chatbox.c`

## Still copied, to be fixed

| Where | What the original does |
|---|---|
| `battle_spawnRockObject_80D2430` | reads the new object's flags through the panel X number used as an address |
| `find_facing_panel` (asm31_80C6CE4.c) | uses a direction that was never set when there is no opposing player |
| the spawn in asm31_80E0F02.c, "original bug kept" | writes through a pointer to a table in ROM |
| `lock_sweep_clear_marks` (asm32_811CAEC.c) | loses the base address at the first entry without a mark |
| `choose_judgeman_panel` (asm31_80EBE00.c) | reads one entry past the offset table after a region search |
| `draw_coded_chip_row` (routine_8047594.c) | tests the library view through a register that no longer holds the screen |
| `read_child_list` (libs.c, wireless) | reads link strengths that were never received when the poll fails |

## Looked at, not a fault of the game
- **Garbage colours:** three made-up boss attack steps (AI index 1, 5 and 16) load a palette through an invalid pointer,
  because the boss's sprite has no such animation. The original shows its copy loop's own instructions
  (`3e04 51aa`), the port an instruction of its own (`e581e000`). The scenario was wrong, not the game: the steps are
  taken out of `scn_u3_actors`.

## Strange, but well defined: kept
These follow a fixed rule on every console, so they are part of how the game plays.
- `search_player_actor` (asm00_2.c) tests the same first slot on every pass.
- `count_matching_entries` (asm03_2.c) goes on with the new count in place of the searched ID.
