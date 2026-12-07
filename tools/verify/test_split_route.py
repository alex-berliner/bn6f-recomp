"""Tests of the pure parts of split_route.py: key edits, cutting, frame shifting, poke shifting.

    python3 -m pytest tools/verify/test_split_route.py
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
    assert secs[1].key_repeat_phase and secs[1].seed == [(0x2001000, 4, 1)] and not secs[0].key_repeat_phase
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


def test_reset_section_starts_after_the_reset_with_the_counter_set(tmp_path):
    # a route with a reset at route frame 70000 (A+B+Select+Start = 0x3F0 held from 69998), Start presses
    # after it, a write at 70100 and a second reset at 140000
    (tmp_path / "r.trace").write_text(
        "0,0x3FF\n69998,0x3F0\n70003,0x3FF\n70020,0x3F7\n70022,0x3FF\n139999,0x3F0\n140004,0x3FF\n")
    (tmp_path / "r.poke").write_text("70100:70101 0x2001000=0x5/4\n150000:150001 0x2001000=0x6/4\n")
    (tmp_path / "r2.fix").write_text("0:0 0x20013f0=0x1234/4\n")
    spec = tmp_path / "r.toml"
    spec.write_text('''route = "r"
[[section]]
name = "r1"
cut = 70001
end = 70001
[[section]]
name = "r2"
reset = true
resume = 70000
cut = 140001
fixes = "r2.fix"
seed = ["0x020013f0+4", "0x0200a270+0x14@0"]
''')
    route, secs = sr.load_spec(str(spec))
    s = secs[1]
    # l is the route frame mod 65536, so the u16 counter reads the same in both runs
    assert (s.l, s.shift, s.end, s.first) == (70000 - 65536, 65536, 140001 - 65536, 70001)
    assert s.seed == [(0x20013f0, 4, 1), (0x200a270, 0x14, 0)]
    trace = sr.parse_trace((tmp_path / "r.trace").read_text())
    pokes = sr.parse_poke((tmp_path / "r.poke").read_text())
    assert s.last
    s.last = False  # as if a third section followed: the inputs are cut too
    t, p = sr.build_section(s, trace, pokes, 155000)
    ev = sr.parse_trace(t)
    # idle at frame 0, the route's keys of the reset frame at l, then its inputs shifted; released at the cut
    assert ev[:3] == [sr.KeyEvent(0, 0x3FF), sr.KeyEvent(4464, 0x3F0), sr.KeyEvent(70003 - 65536, 0x3FF)]
    assert sr.keys_at(ev, 70020 - 65536) == 0x3F7
    assert ev[-1] == sr.KeyEvent(140001 - 65536, 0x3FF)
    # poke-live; the counter write and the fixes land at the end of frame 0; the route's writes in the
    # section's range shifted; the one after the cut left out
    assert p.splitlines() == [sr.POKE_LIVE.strip(), "0:0 0x200a210=0x1170/2", "0:0 0x20013f0=0x1234/4",
                              f"{70100 - 65536}:{70101 - 65536} 0x2001000=0x5/4"]
    # section 1 is the route up to and including the reset frame
    t1, p1 = sr.build_section(secs[0], trace, pokes, 155000)
    assert sr.parse_trace(t1)[-2:] == [sr.KeyEvent(69998, 0x3F0), sr.KeyEvent(70001, 0x3FF)] and p1 == ""


def test_section_seed_pokes_take_each_range_from_its_dump():
    s = sr.Section(index=2, name="x", first=0, resume=100, l=100, cut=0, end=0, reset=True,
                   seed=[(0x2000000, 4, 1), (0x2000004, 4, 0)])
    dumps = {101: {"ewram": bytes([1, 0, 0, 0, 2, 0, 0, 0])}, 100: {"ewram": bytes([3, 0, 0, 0, 4, 0, 0, 0])}}
    assert sr.section_seed_pokes(s, dumps) == [sr.Poke(0, 0, "0x2000000=0x1/4"), sr.Poke(0, 0, "0x2000004=0x4/4")]
    s.reset = False
    assert sr.section_seed_pokes(s, dumps)[0] == sr.Poke(99, 100, "0x2000000=0x1/4")


def test_stale_report_counts_bytes_neither_run_wrote_since_the_start():
    # section frames 10, 20 = route frames 110, 120; byte 0 stale (both unchanged), byte 1 written by the
    # route only (a real difference), byte 2 equal
    mine = {10: {"vram": bytes([0, 5, 7])}, 20: {"vram": bytes([0, 5, 8])}}
    route = {110: {"vram": bytes([9, 5, 7])}, 120: {"vram": bytes([9, 6, 8])}}
    assert sr.stale_report(mine, route, 100, ("vram",)) == [(20, "vram", 2, 1)]


def test_needs_sav_marks_sections_that_replay_from_a_generated_save():
    import dataclasses

    a = sr.Section(index=1, name="r_s1", first=0, resume=0, l=0, cut=10, end=10)
    b = dataclasses.replace(a, index=2, name="r_s2", resume=12, l=5)
    assert not sr.needs_sav(a, [a, b], True) and sr.needs_sav(b, [a, b], False)
    r = dataclasses.replace(b, reset=True)
    assert sr.needs_sav(a, [a, r], True) and not sr.needs_sav(a, [a, r], False)
    line = sr.needs_sav_line(os.path.join(sr.ROOT, "tools", "traces", "x.toml"))
    assert line == "# needs-sav: python3 tools/verify/split_route.py sav tools/traces/x.toml\n"


def test_reset_section_edit_answers_a_prompt_at_its_end(tmp_path):
    # r2 ends at a save prompt whose answer (Right at 70050-70054) is changed to Yes; the edit is in route frames
    (tmp_path / "r.trace").write_text("0,0x3FF\n69998,0x3F0\n70003,0x3FF\n70050,0x3EF\n70054,0x3FF\n")
    (tmp_path / "r.poke").write_text("")
    spec = tmp_path / "r.toml"
    spec.write_text('''route = "r"
[[section]]
name = "r1"
cut = 70001
end = 70001
[[section]]
name = "r2"
reset = true
resume = 70000
cut = 70100
[[section.edit]]
start = 70050
stop = 70054
release = ["Right"]
[[section]]
name = "r3"
reset = true
resume = 70099
cut = 70200
''')
    route, secs = sr.load_spec(str(spec))
    assert secs[1].edits == [sr.Edit(70050, 70054, ("Right",), ())]
    trace = sr.parse_trace((tmp_path / "r.trace").read_text())
    t, _ = sr.build_section(secs[1], trace, [], 70200)
    ev = sr.parse_trace(t)
    assert sr.keys_at(ev, 70051 - 65536) == 0x3FF and sr.keys_at(ev, 70060 - 65536) == 0x3FF
    t2, _ = sr.build_section(__import__("dataclasses").replace(secs[1], edits=[]), trace, [], 70200)
    assert sr.keys_at(sr.parse_trace(t2), 70051 - 65536) == 0x3EF
