#!/usr/bin/env python3
"""Script scenarios: overworld scenarios (tools/traces/scenarios/scn_*.toml, docs/workflows/scenario.md, kind `script`)
that run map, cutscene, camera and NPC script commands no route runs, from a script written into RAM.

  tools/script_scenarios.py write [NAME ...]   write tools/traces/scenarios/NAME.toml (default: all of SCENARIOS)
  tools/script_scenarios.py show NAME          the assembled bytes, by label

How it works: the scripts are data (byte code) that the game's own interpreters read. The poke writes a map script, a
cutscene script and what they point at (camera script, NPC script list, flag list) into RAM the game leaves unused
(0x0203F900 up; zero in every dump of beastsp_r11, and no symbol of bn6f lies above 0x0203F800), and in the same frame sets
eMapScriptState.SecondaryContinuousMapScriptPtr (0x02011E70), the field MapScriptCmd_run_or_end_secondary_continuous_map_script
sets for the scripts that want a second per-frame map script. The next overworld frame runs it; it runs its own commands
once, clears the field and starts the cutscene with the ordinary start_cutscene command.

These states are SYNTHETIC: most of the commands here are used by no script in the ROM (their macros in
bn6f/include/bytecode/*.inc have no user in bn6f/data or bn6f/maps), so no save can reach them. What the scenario tests is the
command handlers with well-formed arguments, in the running game.

The opcode of a command is its index in the jump table (the macro files' numbers drift from 0x5B on); the camera's opcodes
are byte offsets. A command below is (opcode, fields...); a field is an int (byte), H(n) (halfword), W(x) (word: a number, a
symbol of bn6f.elf or a label of the script).
"""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RAM = 0x0203F900
RAM_END = 0x02040000
FIRST_OBJECT = 0x02011EE0 + 21 * 0x78      # the first free eOverworldMapObjects entry on beastsp_r11 at frame 60920
SECONDARY_MAP_SCRIPT = 0x02011E70      # eMapScriptState.SecondaryContinuousMapScriptPtr
TEXT = 0x0202DA04                      # eTextScript202DA04, where decomp_text_archive puts an archive
COMPRESSED = 0x80000000


class H(int):
    """A halfword field."""


class W:
    """A word field: a number, a label or a bn6f symbol, plus an offset."""
    def __init__(self, value, add=0):
        self.value, self.add = value, add


def symbols() -> dict[str, int]:
    out = subprocess.run(["arm-none-eabi-nm", str(ROOT / "bn6f/bn6f.elf")], capture_output=True, text=True, check=True, timeout=60)
    return {f[2]: int(f[0], 16) for line in out.stdout.splitlines() if len(f := line.split()) == 3}


def size(command) -> int:
    return sum(4 if isinstance(f, W) else 2 if isinstance(f, H) else 1 for f in command)


def assemble(blocks: dict[str, list]) -> tuple[dict[str, int], dict[str, bytes]]:
    """{label: address} and {label: bytes}. Blocks follow each other, each on a word boundary; a command may be the
    string of a local label."""
    at, addresses = RAM, {}
    for label, commands in blocks.items():
        at = (at + 3) & ~3
        addresses[label] = at
        for c in commands:
            if isinstance(c, str):
                addresses[c] = at
            else:
                at += size(c)
    if at > RAM_END:
        raise SystemExit(f"script too long: ends at {at:#x}")
    syms = symbols()

    def word(f: W) -> int:
        v = f.value if isinstance(f.value, int) else addresses.get(f.value, syms.get(f.value))
        if v is None:
            raise SystemExit(f"no symbol or label {f.value}")
        return (v + f.add) & 0xFFFFFFFF
    data = {}
    for label, commands in blocks.items():
        raw = bytearray()
        for c in commands:
            for f in () if isinstance(c, str) else c:
                raw += (word(f).to_bytes(4, "little") if isinstance(f, W) else (int(f) & 0xFFFF).to_bytes(2, "little")
                        if isinstance(f, H) else bytes([f & 0xFF]))
        data[label] = bytes(raw)
    return addresses, data


def both(opcode, *fields, label):
    """A conditional jump whose target is the next command, so the script goes on whichever way it goes."""
    return [(opcode, *fields, W(label)), label]


FLAGS = [H(0x170A), H(0x170B), H(-1)]      # two flags endOfSection_NaviSetup_80340F6 clears: transient, no story meaning
SCRIPTS = {
    # the map script commands, once, then the cutscene
    "map": [
        *both(0x08, 0x2C, 1, 99, label="m1"),                 # jump_if_key_item_in_range (rush food)
        *both(0x09, H(1), 0, 1, 99, label="m2"),              # jump_if_chip_count_in_range (Cannon A)
        *both(0x0E, 0, label="m3"),                           # jump_if_coord_interaction_value_equals
        *both(0x14, H(0), label="m4"),                        # jump_if_game_state_44_equals
        *both(0x15, H(0), label="m5"),                        # jump_if_game_state_44_not_equal
        (0x17, W("m6"), W("m6"), W("m6")), "m6",              # switch_case_from_navi_stats_4c
        *both(0x18, 0, label="m7"),                           # cmd_8035cd6 (jump if the time tier is byte1)
        *both(0x19, 0, label="m8"),                           # cmd_8035cf8 (jump if it is not)
        *both(0x1A, label="m9"),                              # jump_if_fade_active
        *both(0x1B, label="ma"),                              # jump_if_eStruct200a6a0_initialized
        (0x23, W("flags")), (0x24, W("flags")),               # set_event_flag_list, clear_event_flag_list
        (0x27, W("scratch"), 0x5A), (0x28, W("scratch"), H(0x1234)),   # write_byte, write_hword
        (0x45, 0, 0, 0, W("mb")), "mb",                       # rush_food_cmd
        (0x40, 0, W("objects")),                              # spawn_or_free_objects: an empty list
        (0x3A, 1),                                            # end the secondary script (this one)
        (0x26, W("cutscene"), W("eOverworldNPCObjects", 0x18)),   # start_cutscene; parameter: camera command 0x24 reads x, y, z at +0xC
        (0x00,)],
    "flags": [FLAGS],
    "scratch": [(0, 0, 0, 0)],
    "objects": [(0xFF, 0, 0, 0)],
    "cutscene": [
        (0x3E, W("CompText87A9420", COMPRESSED)),             # decomp_text_archive: the archive of cutscenescript_8083454
        (0x02, 0xFF, 1),
        (0x4A, 2, W("npcs")),                                 # spawn_ow_npc_objects_from_list
        (0x03, 0xFF, H(4)),                                   # long_pause
        (0x2D, W("flags")), (0x0D, H(0x170A)),                # set_event_flag_list, wait_if_flag_clear
        (0x2E, W("flags")), (0x0E, H(0x170A)),                # clear_event_flag_list, wait_if_flag_set
        (0x0B,), (0x0F,), (0x10,),                            # the other wait_if_* commands; none of their conditions holds
        *both(0x1D, 0x2C, 1, 99, label="c1"),
        *both(0x1E, H(1), 0, 1, 99, label="c2"),
        *both(0x25, 3, label="c3"), *both(0x26, 3, label="c4"),   # jump_if_title_screen_icon_count_(not_)equal
        (0x2F, W("scratch"), 1), (0x30, W("scratch"), H(2)),
        (0x5B, 0), (0x5C,), (0x5D,), (0x5E,),                 # the four empty commands
        (0x68, H(1)),                                         # encryption_applyPack of chip 1
        (0x6F, 0, H(100)), (0x6F, 1, H(100)),                 # give, take zenny
        (0x70, 0, H(5)), (0x70, 1, H(5)),                     # give, take bug frags
        (0x74, 0, H(0x90), 0, 1), (0x74, 1, H(0x90), 0, 1),   # give, take a NaviCust program
        (0x75, 0, W("idle")), (0x75, 1),                      # run, end a secondary map script
        (0x79, 0, 0, 0, W("c5")), "c5", (0x7A,),              # rush_food_cmd, set_beast_out_counter_to_3
        (0x7C, 0, 0, 0, W("c6"), W("c6")), "c6",              # if_in_real_world_jump_else_jump
        (0x43, 0xFF, 4), (0x45, 0, 0x30, 0x30, 0), (0x02, 0xFF, 8), (0x45, 2, 8, 1, 1, 0), (0x45, 1),   # the player's sprite
        (0x46, 0, H(0x7C1F)), (0x02, 0xFF, 8), (0x46, 1),     # its colour, and the default again
        (0x02, 0xFF, 60),                                     # let the NPC's leaps end
        (0x54, 0, W("camera")), (0x08,), (0x54, 1),           # run the camera script, wait for it, stop it
        (0x48, 0, 4),                                         # the player to NPC 0's place
        (0x44, W(0)), (0x51,), (0x02, 0xFF, 30),                            # stop_sound
        (0x01,)],                                             # end_for_map_reload_maybe_80376dc
    "idle": [(0x00,)],
    "camera": [
        (0x10, 10, 1), (0x24, 0, 0, 0, 0, 0, 0, H(30)),       # shake; scroll to the coordinates at the cutscene parameter
        (0x28, 0, W(TEXT)), (0x2C,),                          # run_text_script, wait_chatbox
        (0x30, W("gfxAnimScript_8098458")), (0x0C, H(4)), (0x34, W(0x0E)),   # load a graphics animation, terminate animation 0x0E
        (0x38, 0x0C, 8), (0x3C,), (0x38, 0x08, 8), (0x3C,),   # fade out, wait, fade in, wait
        (0x40, H(0x170A)), (0x44, H(0x170A)), (0x48, 8, 0x1F), (0x4C, H(0x10)), (0x14,), (0x08,)],
    "npcs": [(W("npc"), W(0xFF))],
    "npc": [
        (0x08,), (0x17, 0x37), (0x14, H(0x001A), H(-0x136), H(0x10)), (0x16, 7),   # as byte_80747FC sets up its NPC
        (0x0B, 8), (0x0D,), (0x19,), (0x1D, 1), (0x10, 4), (0x1E, 1), (0x20,), (0x26,), (0x10, 4), (0x26,),
        (0x2D, 4, 4), (0x10, 8), (0x2D, 0, 0), (0x44, 0, W(TEXT)), (0x46, 1), (0x10, 4), (0x46, 0), (0x48,), (0x49,),
        (0x4A, 1, H(8)), (0x4B, 7, W("n1")), "n1", (0x53, W("n2")), "n2", (0x3E, 8, 1, W("n3")), "n3", (0x36, W("sub")),
        (0x4E, 0, 1, 8, 8), (0x4F, 0, 1, 8), (0x50, 0, 1, 8, 8), (0x10, 1), (0x00,)],
    "sub": [(0x3A,)],                                         # return_to_link
}



def archive(*scripts: list) -> list[tuple]:
    """A text archive (bn6f/include/bytecode/text_script.inc): a halfword offset per script, then the scripts."""
    offsets, body = [], []
    at = 2 * len(scripts)
    for script in scripts:
        offsets.append((H(at),))
        body += script
        at += sum(map(size, script))
    return offsets + body


def text(s: str) -> tuple:
    """Characters of the game's font (bn6f/charmap.inc): digits, capitals, small letters, space, newline."""
    return tuple(0 if c == " " else 0xE9 if c == "\n" else ord(c) - 48 + 1 if c.isdigit() else ord(c) - 65 + 0x0B if c.isupper()
                 else ord(c) - 97 + 0x26 for c in s)


def option(right: int, left: int, updown: int) -> tuple:
    return (0xEB, 1, left << 4 | right, updown << 4 | updown)        # ts_option


def number_menu(char: int, select: tuple) -> list[tuple]:
    """Two characters to set with UP and DOWN and an OK, laid out as the password machines' script (CompText8761698) lays out its three."""
    return [(0xF2,), option(1, 2, 0), (0x00,), (0xFE, char, 0), text("0"), option(2, 0, 1), (0x00,), (0xFE, char, 1), text("0"),
            option(0, 1, 2), (0x00,), text("OK"), select]


F = 0xFF                                    # as a jump target: go on with the next command
TEXTS = archive(
    [(0xE6,)],                              # script 0: end
    [   # script 1: every command that goes on by itself
        (0xE8, 0), text("A"),
        (0xEE, 0, H(120)), (0xFA, 0x0B, 0), (0xF6, 1, 0),                 # ts_print_buffered_short_string and ts_color_buffered of TextParam1 (poked)
        (0xF6, 0, 0),                                                     # ts_color
        (0xEA, 2, H(0x170A)), (0xEA, 3, H(0x170A), 2), (0xEA, 4, H(0x170A), 2),   # ts_flag_toggle, _multi_set, _multi_clear
        (0xEA, 7, H(0x1CA0)), (0xEA, 8, H(0)), (0xEA, 9, H(0x17A0)), (0xEA, 0x0A, H(0x1B60)),   # ts_flag_add_mail; the empty flag command; _b_b_s_message, _request
        (0xEF, 0x06, F, F), (0xEF, 0x1A, 0x2C, 2, F, F), (0xEF, 0x20, 0x2C, 2, F, F),   # ts_check_chip_gate, _have_one_item, _have_two_item
        (0xEF, 0x21, F, F, F, F), (0xEF, 0x2B, F, F), (0xEF, 0x2E, 0, *[F] * 12),       # _battle_result, _double_souls, _link_navi
        (0xEF, 0x31, H(500), F, F), (0xEF, 0x32, F, F), (0xEF, 0x33, 0, 0, 200, F, F), (0xEF, 0x3B, *[F] * 5),   # _base_h_p, _library_dark_full, _library, _request_b_b_s_rank
        (0xF7, 1), (0xF7, 3),                                             # the two empty position commands
        (0xFA, 6, 0x43, 0),                                               # ts_print_navi_data_chip_stat
        (0xFD, 4), (0xFD, 0x0A), (0xFD, 8),                               # ts_sound_stop, _play_area_bgm, _enable_choice_sfx
        (0xFB, 0, 0, W(100)), (0xFB, 1, 0, 1, 0),                         # ts_start_give_random_zenny, _chip_code (one entry each)
        (0xFC, 3, 3, 0), (0xFC, 3, 0x14, 0), (0xFC, 3, 0x0E, 0), (0xFC, 3, 6, 0), (0xFC, 3, 9, 0), (0xFC, 3, 0x0A, 1),   # ts_call_*
        (0xFC, 3, 0x0B, 0), (0xFC, 3, 0x0D, 0),                           # ts_call_add_all_b_b_s_messages, _requests
        (0xFC, 5), (0xFC, 8, F, F), (0xFC, 9, 0), (0xFC, 0x0F, 0),        # _give_all_navi_cust_programs, _check_outside_jack_in, _disturb_icon, _change_navi (MegaMan)
        (0xF8, 0), (0xF8, 2),                                             # ts_player_lock, _unlock
        (0xF7, 6, 12, 3),                                                 # ts_position_text_center
        (0xE8, 1), (0xE6,)],
    # scripts 2 and 3: the number and the letter password, both without a jump; script 4: the Crossover Points
    [(0xE8, 0), *number_menu(2, (0xFE, 3, F, F, F)), (0xE8, 1), (0xE6,)],
    [(0xE8, 0), *number_menu(4, (0xFE, 5, F, F, F)), (0xE8, 1), (0xE6,)],
    [(0xE8, 0), option(0, 0, 0), (0x00,), (0xFE, 0x11, 0), text("1"), (0xFE, 0x11, 1), text("0"), (0xFE, 0x12), (0xE8, 1), (0xEF, 0x29, 0), (0xE6,)],   # ts_check_water_god_program (0x02011A9D is 0xFF: no jump)
    [(0xE8, 0), (0xFF, 0, 0)],              # script 5: ts_ereader_name (the save's name buffer holds four characters and an end)
    [(0xFC, 4), (0xFB, 0x0B, 0x0B)],        # script 6: ts_call_fade_out, ts_start_map
)


# Left out: 0xFA 2, 0xFA 0x0D and 0xFE 0x0E do not move the script pointer, so the interpreter never leaves them.
def run_texts(*ids: int) -> list[tuple]:
    out = []
    for i in ids:
        out += [(0x3A, 0xFF, i), (0x04, 0x80), (0x02, 0xFF, 20)]   # run_text_script, wait_chatbox, short pause
    return out


TEXT_SCRIPTS = {
    "map": [(0x3A, 1), (0x26, W("cutscene"), W(0)), (0x00,)],
    "cutscene": [(0x3E, W("texts")), (0x2F, W(0x02011A9D), F), *run_texts(1, 2, 3, 4, 5, 6), (0x01,)],
    "param": [(*text("ABC"), 0), *[(H(0x7FFF),)] * 14],
    "texts": TEXTS,
}


BOARD = 0x02011A90                          # the work area map objects 6, 7, 9 and 0x0A read


def field(offset: int, value: int) -> tuple:
    return (0x34, 0, offset, value)         # write_byte_to_extended_var_plus_param: a byte of the map object of slot 0


def pause(frames: int) -> tuple:
    return (0x02, F, frames)


def board(offset: int, value: int) -> tuple:
    return (0x2F, W(BOARD + offset), value)  # write_byte


def record(action: int) -> tuple:
    return (0x2F, W(0x02006670 + 6), action)  # write_byte: the action of map object 0x0F's record 0


def map_object(kind: int, *steps: tuple, param: int = 0, free: int = 8) -> list[tuple]:
    """Spawn map object KIND (OverworldMapObjectUpdateJumptable) next to the player in slot 0, run STEPS, then set its CurState to
    its free handler."""
    return [(0x49, 0x10, kind, H(0), H(0), H(0), W(param)), pause(4), *steps, field(8, free), pause(2)]


OBJECT_SCRIPTS = {
    "map": [(0x3A, 1), (0x26, W("cutscene"), W(0)), (0x00,)],
    "cutscene": [
        (0x3F, 0),                                                        # lock the player
        *map_object(0x08, field(9, 0), (0x31, W(FIRST_OBJECT + 0x24), W("actions")), pause(100), param=0x00A01C47),
        *map_object(0x00), *map_object(0x01, param=0x04010800), *map_object(0x04),
        *map_object(0x06, board(7, 2), pause(3), board(7, 0)),            # the camera pans to the board's target
        *map_object(0x07, board(5, 3), pause(30), board(5, 0)),
        *map_object(0x09, board(9, 1), field(0x34, 1), pause(120), field(0x34, 0), pause(3), board(9, 0)),
        *map_object(0x0A, board(9, 1), field(0x24, 1), pause(120), field(0x24, 0), pause(3), board(9, 0)),
        *map_object(0x0C), *map_object(0x0E),
        *map_object(0x0F, record(0x0C), pause(150), record(0x10), pause(3), record(0x14), pause(3), record(0)),
        *map_object(0x10), *map_object(0x12), *map_object(0x14), *map_object(0x16, free=0x0C), *map_object(0x18), *map_object(0x1A, pause(20)),
        *map_object(0x1E, pause(30), param=0xFF010800), *map_object(0x25), *map_object(0x27), *map_object(0x29), *map_object(0x2A),
        *map_object(0x2D), *map_object(0x2E),
        (0x3F, 0x08), pause(2), (0x3F, 0x0C), pause(2), (0x3F, 0x24), pause(2), (0x3F, 0x2C), (0x3F, 0x28), pause(2),   # lock and unlock, shadows
        (0x40, 0, F, 1), pause(2), (0x3F, 0x20), (0x40, 8, F, 1), pause(4), (0x40, 8, F, 0),   # layer override, palette
        (0x3F, 4), (0x01,)],
    # the action list of map object 8: a halfword of JumpTable_80A6ABC per action, then its arguments
    "actions": [(H(0x34),), (H(0x2C), H(8)), (H(0x04), H(4)), (H(0x30),), (H(0x40), H(4)), (H(0x04), H(4)), (H(0x44),), (H(0x3C), H(0x73)),
                (H(0x14), H(0)), (H(0x00), H(16), H(16), H(0), H(0x400)), (H(0x10),)],
}


def navi_stats(navi: int) -> list[tuple]:
    """Become NAVI with each of its 15 Navi Link entries: the entry number goes where petNaviSelect writes it."""
    return [c for entry in range(15) for c in ((0x31, W(0x02001C34), W(0x141 + 15 * navi + entry)), (0x6A, navi), pause(1))]


def native(thumb: int) -> tuple:
    """call_native_with_return_value: runs the function every frame until it returns 0."""
    return (0x4B, W(thumb))


def background(shape: int, step: int) -> list[tuple]:
    """The fullscreen background of Seaside Town: init_eStruct200a6a0 with the ROM script's own two functions, then its end."""
    return [(0x58, W(0x0804C511), W(0x0804C52D), W(shape | step << 8)), pause(20), (0x59,), pause(4)]


# functions of the game's own cutscenes byte_808C930, byte_809CAD8, byte_808F690 and byte_808F788, called as those scripts call them
NAVI_SCRIPTS = {
    "map": [(0x3A, 1), (0x26, W("cutscene"), W(0)), (0x00,)],
    "cutscene": [
        (0x3F, 0), (0x29, F, H(0x163)), *navi_stats(0), *navi_stats(6), *navi_stats(11), *navi_stats(0)[:3],
        *background(0, 0), *background(4, 4), *background(4, 8),
        native(0x0808C949), pause(2),                                     # free camera: directions move it, L ends it
        native(0x0809CDD5), native(0x0809CD45), pause(2),
        (0x29, F, H(0xBE7)), native(0x0808FB19), pause(2), native(0x0808FB4D), native(0x0808FB69), native(0x0808FBED), pause(2),
        (0x3F, 4), native(0x0809CB89), (0x01,)],                          # the last one waits for a dialog and stays
}


def navi_battle(navi: int) -> dict[str, list]:
    """Become a link navi as the game's own cutscenes do (change_navi, dat26 cutsceneBranch_80928F7), then start one of the
    map's random battles as cutsceneRandomBattleStart_8086832 does (start_random_battle and the lines after it)."""
    return {"map": [(0x3A, 1), (0x26, W("cutscene"), W(0)), (0x00,)],
            "cutscene": [(0x6A, navi), (0x02, 0xFF, 2), (0x56,), (0x02, 0xFF, 1), (0x00,)]}


NAVI_NOTE = ("beastsp_r11 on an Internet map: a cutscene script in unused RAM (tools/script_scenarios.py) makes the player {name} "
             "(change_navi {navi}) and starts one of the map's random battles (start_random_battle); eBattleFolder replaced "
             "after the fill by 30 of {name}'s navi chip {chip:#x} plus its ownership byte; chip_use with B holds and B+LEFT. The story "
             "gives {name} to the player, but on other maps")


# turns: as `wf scenario calibrate` found them (it writes them into the TOML; copy them here)
def navi_scenario(name: str, navi: int, chip: int, code: int, pile_frame: int, turns: list[int]) -> dict:
    pile = ",".join(f"{0x0203CDB0 + 2 * i:#x}={chip | code << 9:#x}/2" for i in range(30))
    return dict(base="beastsp_r11", frm=54900, to=60900, poke=54915, blocks=navi_battle(navi),
                note=NAVI_NOTE.format(name=name, navi=navi, chip=chip),
                inputs=f'generator = "chip_use"\nseed = {navi}\nlength = 5984\nstart = 54916\nbmix = true\nbleft = true\nchips = {[[chip]] * 6}\nturns = {turns}\n',
                more=[(pile_frame, f"{pile},{0x02004C20 + chip:#x}=*{0x020008A0 + chip:#x}^0x81/1")])


SCENARIOS = {
    "scn_u1_tengu": navi_scenario("TenguMan", 8, 0x197, 0x13, 55002, [55098, 55896, 56696, 57510, 58135]),
    "scn_u1_ground": navi_scenario("GroundMan", 9, 0x198, 0x06, 55002, [55098, 55910, 56751, 57609, 58410, 59266, 60063, 60564]),
    "scn_u1_script": dict(base="beastsp_r11", frm=60920, to=62020, poke=60930, blocks=SCRIPTS,
                          note="beastsp_r11 idle on the overworld; a map script written to unused RAM (0x0203F900) and set as the "
                               "secondary continuous map script runs the map, cutscene, camera and NPC script commands no route "
                               "runs, each with well-formed arguments (tools/script_scenarios.py). SYNTHETIC: no ROM script uses "
                               "most of these commands, so no save reaches this state"),
    "scn_u2_text": dict(base="beastsp_r11", frm=60920, to=61412, poke=60930, blocks=TEXT_SCRIPTS,
                        note="beastsp_r11 idle on the overworld; a text archive written to unused RAM (0x0203F980), run by a cutscene script "
                             "beside it, holds the text commands no route runs, each with well-formed arguments; UP, START and A answer "
                             "its number, letter and Crossover Points menus. It ends in the fade of ts_start_map, before the original "
                             "jumps through the empty entry 0x40 of main_subsystemJumpTable and hangs. "
                             "eChatbox.TextParam1 "
                             "(0x02009D1C) is set to 32 bytes of the script for the two commands that read through it: no script sets a "
                             "pointer there. SYNTHETIC: most of these commands have no user in the ROM's scripts, so no save reaches them",
                        inputs='generator = "key_script"\nseed = 1\nlength = 780\nscript = [' + ", ".join(['"UP"', '"START"', '"A"'] * 5)
                               + ']\nscript_from = 60960\nstep = 24\ntail = "A"\ntail_every = 40\n',
                        more=[(61010, "0x2009d1c={param:#x}/4")]),
    "scn_u2_objects": dict(base="beastsp_r11", frm=60920, to=62100, poke=60930, blocks=OBJECT_SCRIPTS,
                           note="beastsp_r11 idle on the overworld; a cutscene script in unused RAM (tools/script_scenarios.py) spawns 23 kinds of map object "
                                "next to the player, one after the other, and with the game's own field-write command sets each to its free handler "
                                "(CurState 8 or 0x0C), which no object sets by itself; map object 8 also runs a written action list, objects 6, 7, 9, "
                                "0x0A and 0x0F their unrun actions; then the player's lock, shadow, layer and palette commands. SYNTHETIC: the "
                                "objects belong to other maps, and no ROM script writes CurState, so no save reaches these states"),
    "scn_u2_navi": dict(base="beastsp_r11", frm=60920, to=61500, poke=60930, blocks=NAVI_SCRIPTS,
                        note="beastsp_r11 idle on the overworld; a cutscene script in unused RAM (tools/script_scenarios.py) sets the Navi Link flag "
                             "(EVENT_163) and changes the player's navi through 45 Navi Link entries (written to eS2001c04+0x30, where the link "
                             "gate's select screen writes them), shows the three fullscreen backgrounds with Seaside Town's own functions, and "
                             "calls the functions of four of the game's cutscenes as those call them. Input: directions, A and B move the free "
                             "camera, L ends it. SYNTHETIC: Navi Link needs the Beast Link Gate, the free camera runs with EVENT_9D4, which a text script of another map sets, the "
                             "rest belongs to other maps",
                        inputs='generator = "key_script"\nseed = 1\nlength = 580\nscript = ["RIGHT*8", "DOWN*8", "RIGHT+DOWN*8", "LEFT+B*8", '
                               '"UP*8", "UP+LEFT*8", "L*8"]\nscript_from = 61190\nstep = 12\ntail = "A"\ntail_every = 40\n'),
}


def toml(name: str) -> str:
    s = SCENARIOS[name]
    addresses, data = assemble(s["blocks"])
    writes = []
    for label, raw in data.items():
        raw += bytes(-len(raw) % 4)
        for i in range(0, len(raw), 4):
            writes.append(f"{addresses[label] + i:#x}={int.from_bytes(raw[i:i + 4], 'little'):#x}/4")
    writes.append(f"{SECONDARY_MAP_SCRIPT:#x}={addresses['map']:#x}/4")
    key_script = (f'generator = "key_script"\nseed = 1\nlength = {s["to"] - s["frm"]}\nscript = []\ntail = "A"\n'
                  "tail_every = 30\n")
    pokes = [(s["poke"], ",".join(writes)), *((f, w.format(**addresses)) for f, w in s.get("more", ()))]
    return (f"# written by tools/script_scenarios.py write {name}; docs/workflows/scenario.md, kind `script`\n"
            f'base = "{s["base"]}"\nkind = "script"\nfrom = {s["frm"]}\nto = {s["to"]}\nnote = "{s["note"]}"\n\n'
            f'[inputs]\n{s.get("inputs", key_script)}'
            + "".join(f'\n[[pokes]]\nframe = {frame}\nlanded = {frame}\nwrites = "{w}"\n' for frame, w in pokes))


def main() -> None:
    if len(sys.argv) < 2 or sys.argv[1] not in ("write", "show"):
        raise SystemExit(__doc__)
    if sys.argv[1] == "show":
        addresses, data = assemble(SCENARIOS[sys.argv[2]]["blocks"])
        for label, raw in data.items():
            print(f"{addresses[label]:#010x} {label}: {raw.hex(' ')}")
        return
    for name in sys.argv[2:] or SCENARIOS:
        path = ROOT / "tools/traces/scenarios" / f"{name}.toml"
        path.write_text(toml(name))
        print(path)


if __name__ == "__main__":
    main()
