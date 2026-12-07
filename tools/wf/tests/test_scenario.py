"""Scenarios (wf/tools/scenario.py): the materialized trace, poke and routes.tsv line, the routes.tsv reader
(old three-column lines still work), the windows of the execution map and the suite command line for a `from` route."""
import subprocess
from pathlib import Path

import pytest

from wf.repo import REPO
from wf.routes import parse_routes
from wf.tools import scenario as sc

BASE_TRACE = "# gbarecomp-keyinput-v1\n# base\n0,0x3FF\n1337,0x3F7\n1342,0x3FF\n11010,0x3FE\n11020,0x3FF\n"


def make(**over: object) -> sc.Scenario:
    data: dict[str, object] = {
        "name": "scn_t", "base": "battles1", "kind": "virus", "from": 11000, "to": 13000, "note": "n",
        "inputs": {"generator": "battle_random", "seed": 1, "length": 300},
        "pokes": [{"frame": 11005, "writes": "0x2001b9c=0x080AEF30/4"}]}
    data.update(over)
    return sc.Scenario.model_validate(data)


def test_trace_keeps_the_base_before_from_then_the_scripted_input() -> None:
    lines = sc.trace_text(make(), BASE_TRACE).splitlines()
    assert lines[0] == "# gbarecomp-keyinput-v1"
    body = [line for line in lines if line[:1].isdigit()]
    assert body[:3] == ["0,0x3FF", "1337,0x3F7", "1342,0x3FF"]          # the base's 11010 and 11020 are replaced
    assert all(int(line.split(",")[0]) >= 11000 for line in body[3:]) and body[3].startswith("11000,")


def test_scripted_input_is_deterministic_and_seeded() -> None:
    assert sc.input_lines(make()) == sc.input_lines(make())
    assert sc.input_lines(make()) != sc.input_lines(make(inputs={"generator": "battle_random", "seed": 2, "length": 300}))


def test_poke_keeps_header_and_early_lines_and_adds_the_scenario_writes() -> None:
    base = "# needs-sav: python3 tools/verify/split_route.py sav x\n10 0x1=1/1\n11005 0x2=2/1\n"
    text = sc.poke_text(make(), base, base_has_sav=True).splitlines()
    assert text == ["# needs-sav: python3 tools/verify/split_route.py sav x",
                    "# needs-sav: ln -sfn battles1.sav tools/traces/scn_t.sav",
                    "10 0x1=1/1", "11005 0x2001b9c=0x080AEF30/4"]


def test_poke_without_a_base_poke_or_save() -> None:
    assert sc.poke_text(make(), None, base_has_sav=False) == "11005 0x2001b9c=0x080AEF30/4\n"


def test_poke_live_base_needs_landed() -> None:
    with pytest.raises(ValueError, match="landed"):
        sc.poke_text(make(), "# poke-live\n", base_has_sav=False)
    landed = make(pokes=[{"frame": 11005, "landed": 11007, "writes": "0x1=1/1"}])
    assert sc.poke_text(landed, "# poke-live\n", base_has_sav=False).splitlines()[-1] == "11005:11007 0x1=1/1"


def test_scenario_is_checked() -> None:
    with pytest.raises(ValueError, match="scn_"):
        make(name="story")
    with pytest.raises(ValueError, match="before to"):
        make(to=11000)
    with pytest.raises(ValueError, match="outside"):
        make(pokes=[{"frame": 10000, "writes": "0x1=1/1"}])


def test_routes_tsv_line_is_added_then_replaced() -> None:
    text = "# c\nname\tframes\tlong\tfrom\nstory1\t9700\t0\n"
    once = sc.routes_tsv_text(text, make())
    assert once.endswith("story1\t9700\t0\nscn_t\t13000\t0\t11000\n")
    assert sc.routes_tsv_text(once, make(to=14000)).endswith("scn_t\t14000\t0\t11000\n")
    assert sc.base_route_names(once) == ("story1",)


def test_routes_tsv_three_column_lines_still_parse() -> None:
    short, long, scenarios = parse_routes("# x\nname\tframes\tlong\tfrom\nwander\t8000\t0\nbeastsp_r1\t5\t1\nscn_t\t13000\t0\t11000\n")
    assert [(r.name, int(r.length), r.from_frame) for r in short] == [("wander", 8000, None)]
    assert [r.name for r in long] == ["beastsp_r1"]
    assert [(r.name, r.from_frame) for r in scenarios] == [("scn_t", 11000)]


def test_map_windows_start_at_from_and_skip_what_lies_before() -> None:
    assert sc.segment_windows([1, 11008, 11264, 11520], 11000, 11600) == [(11000, 11008), (11008, 11264), (11264, 11520), (11520, 11601)]
    assert sc.segment_windows([1, 10752, 11008], 11000, 11100) == [None, (11000, 11008), (11008, 11101)]


def test_build_writes_files_and_the_save_link(tmp_path: Path) -> None:
    (tmp_path / "routes.tsv").write_text("name\tframes\tlong\tfrom\nbattles1\t20111\t0\n")
    (tmp_path / "battles1.trace").write_text(BASE_TRACE)
    (tmp_path / "battles1.sav").write_bytes(b"s")
    built = sc.build_scenario(make(), tmp_path)
    assert built.sav is not None and built.sav.is_symlink() and str(built.sav.readlink()) == "battles1.sav"
    assert (tmp_path / "routes.tsv").read_text().endswith("scn_t\t13000\t0\t11000\n")
    before = built.trace.stat().st_mtime_ns
    sc.build_scenario(make(), tmp_path)                                  # again: nothing changes
    assert built.trace.stat().st_mtime_ns == before
    with pytest.raises(sc.ToolOutputError):
        sc.build_scenario(make(base="nosuch"), tmp_path)


def test_suite_command_line_for_a_from_route(tmp_path: Path) -> None:
    """suite.sh --dry-run: a whole route as before, a scenario as lockstep.sh --from FROM --to END."""
    done = subprocess.run([str(REPO / "tools/verify/suite.sh"), "--dry-run", "--routes", "story1,scn_battles1_virus", "/x/port.gba"],
                          capture_output=True, text=True, check=True, timeout=60)
    lines = {name: line for line in done.stdout.splitlines() for name in ("story1", "scn_battles1_virus")
             if f"/work/{name} " in line}
    assert " /x/port.gba " in lines["story1"] and "--from" not in lines["story1"]
    scenario_line = lines["scn_battles1_virus"]
    assert "lockstep.sh --from 11000 --to 13000 /x/port.gba " in scenario_line
    assert " scn_battles1_virus.trace 13000 > " in scenario_line.replace("/tools/traces/", " ")


def test_input_start_keeps_the_base_input_up_to_it() -> None:
    scenario = make(inputs={"generator": "battle_random", "seed": 1, "length": 300, "start": 11006})
    body = [line for line in sc.trace_text(scenario, BASE_TRACE).splitlines() if line[:1].isdigit()]
    assert body[:3] == ["0,0x3FF", "1337,0x3F7", "1342,0x3FF"]
    assert body[3].startswith("11006,")
    with pytest.raises(ValueError, match="inputs.start"):
        make(inputs={"generator": "battle_random", "seed": 1, "length": 300, "start": 10999})


def chip_use(**over: object) -> sc.Scenario:
    inputs: dict[str, object] = {"generator": "chip_use", "seed": 3, "length": 3000, "chips": [[1, 2]], "turns": [11100, 12000]}
    inputs.update(over)
    return make(inputs=inputs)


def test_chip_use_selects_on_the_turn_frame_and_never_presses_b_on_the_custom_screen() -> None:
    rows = [line.split(",") for line in sc.input_lines(chip_use())]
    frames = [int(frame) for frame, _ in rows]
    assert frames == sorted(frames) and frames[0] >= 11000
    assert any(11100 <= frame < 11200 for frame in frames)                       # the select program starts at the turn frame
    # B (bit 1) is held only between a turn's chips and the next turn frame, never within 10 frames before one
    b_frames = [int(frame) for frame, mask in rows if not int(mask, 16) & sc.BIT["B"]]
    assert all(not 11990 <= frame < 12000 for frame in b_frames)


def test_chip_use_is_deterministic_and_wiggle_changes_it() -> None:
    assert sc.input_lines(chip_use()) == sc.input_lines(chip_use())
    assert sc.input_lines(chip_use()) != sc.input_lines(chip_use(wiggle=False))


def test_chip_use_cross_turn_opens_the_cross_window_with_up_and_picks_with_a() -> None:
    plain = sc.input_lines(chip_use())
    crossed = sc.input_lines(chip_use(cross=[2, 0]))
    assert plain != crossed
    up = sc._keys("UP")
    assert any(line.startswith("11104,") and int(line.split(",")[1], 16) == up for line in crossed)       # UP right after the turn frame + settle


def test_menu_tour_is_pokeless_and_deterministic() -> None:
    scenario = sc.Scenario.model_validate({
        "name": "scn_m", "base": "battles1", "kind": "menu", "from": 11000, "to": 13000, "note": "n",
        "inputs": {"generator": "menu_tour", "seed": 1, "length": 1500, "k": 4, "items": [0, 2]}})
    assert sc.input_lines(scenario) == sc.input_lines(scenario) and sc.input_lines(scenario)
    assert sc.input_lines(scenario)[0].startswith("11010,")                                              # START 10 frames after the start


def test_enemy_hp_kind_needs_an_enemy_hp_write_and_only_approved_writes() -> None:
    hp = f"{sc.T1_OBJECTS + 2 * sc.T1_SIZE + sc.HP:#x}=0x3e7/2"               # T1 object 2's HP
    assert sc.enemy_hp_slot(sc.T1_OBJECTS + 2 * sc.T1_SIZE + sc.HP) == 2
    assert sc.enemy_hp_slot(sc.T1_OBJECTS + sc.HP) is None                     # object 0 is MegaMan
    assert sc.enemy_hp_slot(sc.T1_OBJECTS + 2 * sc.T1_SIZE + sc.MAX_HP) is None
    make(kind="enemy_hp", pokes=[{"frame": 11005, "writes": "0x2001b9c=0x080AEF30/4"},
                                 {"frame": 11100, "writes": hp + ",0x203cdb0=0xf3/2,0x2004c32=*0x20008b2^0x81/1"}])
    with pytest.raises(ValueError, match="writes an enemy's HP"):
        make(kind="enemy_hp")                                                  # the encounter pointer alone
    with pytest.raises(ValueError, match="not 0x20047da"):
        make(kind="enemy_hp", pokes=[{"frame": 11100, "writes": hp + ",0x20047da=0x10/1"}])


def test_navicust_kind_needs_a_navicust_write_and_only_approved_writes() -> None:
    board = f"{sc.NAVICUST_BOARD + 21:#x}=0x1/1"                                # command-line cell (0, 3) holds slot 0
    slot = f"{sc.NAVICUST_SLOTS:#x}=0x3000020/4,{sc.NAVICUST_SLOTS + 4:#x}=0x0/4"  # slot 0: Shield at x 0, y 3
    make(kind="navicust", pokes=[{"frame": 11005, "writes": board + "," + slot + ",0x203cdb0=0xf3/2,0x2004c32=*0x20008b2^0x81/1"}])
    assert sc.navicust_address(sc.NAVICUST_SLOTS + 49 * 8 - 1) and not sc.navicust_address(sc.NAVICUST_SLOTS + 49 * 8)
    assert not sc.navicust_address(sc.NAVICUST_BOARD + 49)
    with pytest.raises(ValueError, match="writes the NaviCust board"):
        make(kind="navicust")                                                  # the encounter pointer alone
    with pytest.raises(ValueError, match="not 0x20047da"):
        make(kind="navicust", pokes=[{"frame": 11100, "writes": board + ",0x20047da=0x10/1"}])


def test_enemy_slots_reads_live_enemy_objects_from_an_ewram_image() -> None:
    ewram = bytearray(0x40000)

    def put(address: int, value: int, size: int) -> None:
        ewram[address - 0x02000000:address - 0x02000000 + size] = value.to_bytes(size, "little")
    for slot, alliance, hp, max_hp in ((0, 0, 500, 500), (1, 1, 1200, 2000), (3, 1, 0, 0), (4, 1, 80, 80)):
        base = sc.T1_OBJECTS + slot * sc.T1_SIZE
        put(base + sc.ALLIANCE, alliance, 1)
        put(base + sc.HP, hp, 2)
        put(base + sc.MAX_HP, max_hp, 2)
        put(base + sc.NAME_ID, 0x179, 2)
    put(sc.T1_ACTIVE, (1 << 31) | (1 << 30) | (1 << 28), 4)                     # objects 0, 1, 3 live; 4 is not
    found = sc.enemy_slots(bytes(ewram), 100)
    assert [(slot.slot, slot.hp, slot.max_hp) for slot in found] == [(1, 1200, 2000)]
    assert found[0].hp_address == 0x0203AA88 + 0x24
    assert "poke 0x203aaac=0x3e7/2" in found[0].line()


def test_routes_tsv_update_keeps_every_line(tmp_path: Path) -> None:
    tsv = tmp_path / "routes.tsv"
    tsv.write_text("battles1\t20000\t0\n")
    sc._update_routes_tsv(tsv, make())
    sc._update_routes_tsv(tsv, make(name="scn_u"))
    assert tsv.read_text() == "battles1\t20000\t0\nscn_t\t13000\t0\t11000\nscn_u\t13000\t0\t11000\n"


def test_chip_use_approach_steps_before_the_turns_first_chip() -> None:
    plain = sc.input_lines(chip_use())
    assert sc.input_lines(chip_use(approach=[0])) == plain
    for lead, key in ((2, "RIGHT"), (1, "LEFT")):
        moved = sc.input_lines(chip_use(approach=[lead]))
        first = next(index for index, (a, b) in enumerate(zip(plain, moved)) if a != b)
        presses = [(int(f), int(m, 16)) for f, m in (line.split(",") for line in moved[first:first + 6])]
        # two steps APPROACH_STEP apart, then the turn's first chip (A)
        assert [mask for _, mask in presses[0:4:2]] == [sc._keys(key)] * 2
        assert presses[2][0] - presses[0][0] == sc.APPROACH_STEP
        assert presses[4] == (presses[0][0] + 2 * sc.APPROACH_STEP, sc._keys("A"))


def test_chip_use_select_presses_select_on_the_custom_screen() -> None:
    plain = sc.input_lines(chip_use())
    pressed = sc.input_lines(chip_use(select=[1]))
    assert plain != pressed
    assert any(line.startswith(f"{11100 + sc.CUSTOM_SETTLE},") and int(line.split(",")[1], 16) == sc._keys("SELECT")
               for line in pressed)
