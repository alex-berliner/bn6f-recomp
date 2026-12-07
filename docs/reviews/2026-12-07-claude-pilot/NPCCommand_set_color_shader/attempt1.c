```c
/* Read the shader id (a halfword) following the command byte, apply it to the NPC sprite,
 * and step the script pointer past the three-byte command. */
static u32 npc_set_color_shader(u32 npcSprite, u32 scriptPtr) {
    u32 shader = call_ReadNPCScriptHalfword(scriptPtr + 1);
    call_sprite_setColorShader(shader, npcSprite);
    return scriptPtr + 3;
}

/* NPCCommand_set_color_shader(r5 = NPC sprite, r6 = script pointer) -> r6 */
Next NPCCommand_set_color_shader(void) {
    R6 = npc_set_color_shader(R5, R6);
    RETURN_TO_CALLER();
}
```
