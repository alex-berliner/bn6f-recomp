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
    pokes = [(s["poke"], ",".join(writes)), *s.get("more", ())]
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
