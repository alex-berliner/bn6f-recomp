```c
#define PLAYER_TRACK_POS  0x40

/* Jump a sound track to the position stored in the command at its read position:
 * the command's bytes 1..3 become the upper bytes of the new position (sub_814E0B4 supplies
 * the low byte, zeroed when the position is out of range). Returns the new position. */
static u32 track_goto(u32 track) {
    u32 pos = LD32(track + PLAYER_TRACK_POS);
    u32 high = (LD8(pos + 3) << 24) | (LD8(pos + 2) << 16) | (LD8(pos + 1) << 8);
    call_sub_814E0B4_result low = call_sub_814E0B4(pos);
    u32 newPos = high | low.r3;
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
