```c
#define PLAYER_TRACK_POS  0x40

/* Jump a sound track to the address given by the command at its read position:
 * sub_814E0B4 turns the command bytes at `pos` into the new position and a tag, and the track's
 * position is replaced by their combination. Returns the new position. */
static u32 track_goto(u32 track) {
    u32 pos = LD32(track + PLAYER_TRACK_POS);
    call_sub_814E0B4_result target = call_sub_814E0B4(pos);
    u32 newPos = target.r0 | target.r3;
    ST32(track + PLAYER_TRACK_POS, newPos);
    return newPos;
}

/* ply_goto(r1 = track) -> r0 = caller's return address (the original pops it into r0), flags from the new position */
Next ply_goto(void) {
    u32 caller = LR;
    u32 newPos = track_goto(R1);
    R0 = caller;
    SET_FLAGS_NZ(newPos);
    RETURN_TO_CALLER();
}
```
