```c
/* Drop the NPC sprite's scaling and step the script pointer past the one-byte command. */
static u32 npc_remove_transform(u32 npcSprite, u32 scriptPtr) {
    call_sprite_makeUnscalable(npcSprite);
    return scriptPtr + 1;
}

/* NPCCommand_remove_transform(r5 = NPC sprite, r6 = script pointer) -> r6 */
Next NPCCommand_remove_transform(void) {
    R6 = npc_remove_transform(R5, R6);
    RETURN_TO_CALLER();
}
```
