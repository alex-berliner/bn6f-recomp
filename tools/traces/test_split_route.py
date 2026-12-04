"""Tests of the pure parts of split_route.py: key edits, cutting, frame shifting, poke shifting.

    python3 -m pytest tools/traces/test_split_route.py
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import split_route as sr  # noqa: E402

TRACE = """# gbarecomp-keyinput-v1
# a comment
0,0x3FF
100,0x3EF
110,0x3FF
200,0x3FE
210,0x3FF
# end hw_frames=5 game_frame=300 ewram=0
"""


def events():
    return sr.parse_trace(TRACE)


def test_parse_trace_drops_comments_and_end():
    assert events() == [sr.KeyEvent(0, 0x3FF), sr.KeyEvent(100, 0x3EF), sr.KeyEvent(110, 0x3FF),
                        sr.KeyEvent(200, 0x3FE), sr.KeyEvent(210, 0x3FF)]


def test_keys_at_is_the_last_event_at_or_before():
    ev = events()
    assert sr.keys_at(ev, 99) == 0x3FF
    assert sr.keys_at(ev, 100) == 0x3EF
    assert sr.keys_at(ev, 109) == 0x3EF
    assert sr.keys_at(ev, 500) == 0x3FF


def test_release_a_key_in_a_window():
    # Right is bit 4: 0x3EF has it down; releasing it for [100, 105) leaves nothing pressed there
    out = sr.apply_edits(events(), [sr.Edit(100, 105, release=("Right",))], end=1000)
    assert sr.keys_at(out, 100) == 0x3FF
    assert sr.keys_at(out, 104) == 0x3FF
    assert sr.keys_at(out, 105) == 0x3EF
    assert sr.keys_at(out, 110) == 0x3FF


def test_press_a_key_in_a_window():
    out = sr.apply_edits(events(), [sr.Edit(50, 60, press=("A", "Start"))], end=1000)
    assert sr.keys_at(out, 49) == 0x3FF
    assert sr.keys_at(out, 50) == 0x3FF & ~0b1001
    assert sr.keys_at(out, 60) == 0x3FF


def test_normalize_drops_repeats_and_keeps_the_last_of_a_frame():
    ev = [sr.KeyEvent(0, 0x3FF), sr.KeyEvent(5, 0x3FF), sr.KeyEvent(7, 0x3FE), sr.KeyEvent(7, 0x3FD)]
    assert sr.normalize(ev) == [sr.KeyEvent(0, 0x3FF), sr.KeyEvent(7, 0x3FD)]


def test_cut_releases_everything_at_the_cut():
    out = sr.cut_trace(events(), 205)
    assert out[-1] == sr.KeyEvent(205, 0x3FF)
    assert sr.keys_at(out, 204) == 0x3FE


def test_shifted_trace_moves_frames_and_carries_the_held_keys():
    bringup = [sr.KeyEvent(0, 0x3FF), sr.KeyEvent(10, 0x3F7), sr.KeyEvent(12, 0x3FF)]
    # resume at route frame 105 (Right held), section frame 50: shift 55
    out = sr.shifted_trace(events(), 105, 55, bringup)
    assert out[:3] == bringup
    assert sr.keys_at(out, 49) == 0x3EF  # the key state before resume carries over to l - 1
    assert sr.keys_at(out, 50) == 0x3EF
    assert sr.keys_at(out, 55) == 0x3FF  # route frame 110
    assert sr.keys_at(out, 145) == 0x3FE  # route frame 200
    assert sr.keys_at(out, 155) == 0x3FF


def test_shifted_trace_refuses_a_bringup_that_overruns_l():
    bringup = [sr.KeyEvent(0, 0x3FF), sr.KeyEvent(60, 0x3F7)]
    try:
        sr.shifted_trace(events(), 105, 55, bringup)
    except ValueError:
        return
    raise AssertionError("no error")


def test_padded_bringup_delays_everything_after_frame_zero():
    bringup = [sr.KeyEvent(0, 0x3FF), sr.KeyEvent(400, 0x3F7)]
    assert sr.padded_bringup(bringup, 7) == [sr.KeyEvent(0, 0x3FF), sr.KeyEvent(407, 0x3F7)]


def test_poke_roundtrip_and_shift_with_landing_frames():
    text = "10300:10301 0x200434c=0x0500/2\n10923 0x20013f0=0x6959ed56/4\n20000 0x1=0x2/1\n"
    pokes = sr.parse_poke(text)
    assert pokes[0] == sr.Poke(10300, 10301, "0x200434c=0x0500/2")
    assert sr.format_poke(pokes) == text
    out = sr.section_pokes(pokes, 10500, 30000, 10000, [sr.Poke(5, None, "0x2=0x3/1")])
    assert sr.format_poke(out) == "5 0x2=0x3/1\n923 0x20013f0=0x6959ed56/4\n10000 0x1=0x2/1\n"
    # a write before the section's first frame is not taken
    assert all(p.frame != 300 for p in out)


def test_compare_digests_matches_shifted_frames_and_reports_the_first_difference():
    section = {100: ("a", "b", "c"), 120: ("a", "b", "c"), 140: ("x", "y", "z")}
    route = {1100: ("a", "b", "c"), 1120: ("a", "b", "c"), 1140: ("a", "b", "c")}
    compared, matched, bad, per_part = sr.compare_digests(section, route, 1000, 100, 140)
    assert (compared, matched, bad) == (3, 2, [140])
    assert per_part == {"pal": 1, "vram": 1, "oam": 1}
    assert sr.compare_digests(section, route, 1000, 120, 140)[0] == 2


def test_seed_pokes_carry_the_landing_frame():
    dumps = {"pal": bytes(range(16))}
    out = sr.seed_pokes(dumps, [(0x5000000, 8)], 18021, 18022, words_per_line=1)
    assert sr.format_poke(out) == "18021:18022 0x5000000=0x3020100/4\n18021:18022 0x5000004=0x7060504/4\n"
    assert sr.seed_pokes(dumps, [(0x5000000, 4)], 7)[0] == sr.Poke(7, None, "0x5000000=0x3020100/4")


def test_poke_live_marks_sections_that_start_from_a_save():
    pokes = [sr.Poke(5, 6, "0x2=0x3/1")]
    text = sr.format_poke(pokes, live=True)
    assert text.startswith("# poke-live") and text.endswith("5:6 0x2=0x3/1\n")
    assert sr.parse_poke(text) == pokes  # the marker is a comment to the parser
    try:
        sr.format_poke([sr.Poke(5, None, "0x2=0x3/1")], live=True)
    except ValueError:
        pass
    else:
        raise AssertionError("a poke-live file without a landing frame was written")


def test_key_repeat_phase_is_set_at_l_to_the_unsplit_runs(tmp_path):
    (tmp_path / "r.trace").write_text("0,0x3FF\n")
    (tmp_path / "r.poke").write_text("")
    spec = tmp_path / "r.toml"
    spec.write_text('''route = "r"
bringup = ["0,0x3FF", "10,0x3F7", "12,0x3FF"]
[[section]]
name = "r_s1"
cut = 100
end = 100
[[section]]
name = "r_s2"
resume = 153
l = 50
end = 400
seed = ["0x02001000+4"]
key_repeat_phase = true
''')
    route, secs = sr.load_spec(str(spec))
    assert secs[1].key_repeat_phase and secs[1].seed == [(0x2001000, 4)] and not secs[0].key_repeat_phase
    _, poke = sr.build_section(secs[1], [sr.KeyEvent(0, 0x3FF)], [], 400)
    # route frame 153 has phase 153 mod 5 = 3, written to land at the end of section frame 50
    assert poke.splitlines()[1:] == ["49:50 0x200a283=0x3/1"]
    _, poke1 = sr.build_section(secs[0], [sr.KeyEvent(0, 0x3FF)], [], 400)
    assert "0x200a283" not in poke1
    secs[1].key_repeat_phase = False
    assert "0x200a283" not in sr.build_section(secs[1], [sr.KeyEvent(0, 0x3FF)], [], 400)[1]


def test_soft_reset_presses_need_all_four_keys_and_a_new_press():
    # beastsp route frames 1000241-1000268: B joins A+Select+Start at 1000242, all released, then Start
    # and Select held, A and B join at 1000263; a repeat of the full combo is not a new press
    ev = sr.parse_trace("0,0x3FF\n1000241,0x3F2\n1000242,0x3F0\n1000250,0x3F0\n1000252,0x3F9\n"
                        "1000256,0x3FF\n1000262,0x3FC\n1000263,0x3F0\n1000268,0x3FF\n2000000,0x3F1\n")
    assert sr.soft_reset_presses(ev) == [1000242, 1000263]
    assert sr.rebooted(0x04, 0x10) and not sr.rebooted(0x04, 0x04) and not sr.rebooted(0x10, 0x10)
