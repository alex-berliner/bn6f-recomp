/*
 * npc_script.c — the overworld NPC state machine (bn6f npc.s).
 *
 * TryUpdateEachOverworldNPCObject_800461E (npc_update.c) calls
 * npc_dispatch_809E570 for every active NPC, which runs the NPC's current
 * state (CurState is a byte offset into jt_809E580): 0 init, 4 standard,
 * 8 in a chatbox. The standard state steps the NPC's script and its current
 * action (NPCCurActionJumptable: wait, walk, hop, wait for an animation
 * frame, native callback, wait for a cutscene variable, wait for mystery
 * data), then brings the sprite up to date with what the script changed.
 *
 * The sprite and script routines are still guest code: each call gets the
 * argument registers its lifted contract lists as inputs, set the way the
 * original sets them; nothing else is touched in between, so their other
 * inputs and the registers this leaves behind are the original's.
 */
#include "game.h"
#include "runtime.h"

