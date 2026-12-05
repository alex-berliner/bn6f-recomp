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
    base = "# needs-sav: python3 tools/traces/split_route.py sav x\n10 0x1=1/1\n11005 0x2=2/1\n"
    text = sc.poke_text(make(), base, base_has_sav=True).splitlines()
    assert text == ["# needs-sav: python3 tools/traces/split_route.py sav x",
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
    done = subprocess.run([str(REPO / "tools/suite.sh"), "--dry-run", "--routes", "story1,scn_battles1_virus", "/x/port.gba"],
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
