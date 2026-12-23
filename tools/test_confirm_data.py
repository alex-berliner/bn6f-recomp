"""tools/confirm_data.py: what a name may say, how the routes' verdicts add up, and that a rule refutes another label's text."""
import dataclasses
import re
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import confirm_data as c
import data_flow as df
import data_walk as dw

pytestmark = pytest.mark.skipif(not (dw.BN6F / "bn6f.elf").exists(), reason="bn6f is not built")


def use(role: str, text: str, stem: str = "") -> dw.Use:
    a, u = next((a, u) for a, us in dw.walk().uses.items() for u in us if u.role == role)
    return dataclasses.replace(u, text=text, stem=stem)


@pytest.mark.parametrize("role, text, name, word", [
    ("track", "Track 1 of 2 of song 0x1C7: an m4a command stream.", "bgmSongTrack_81BCD24", "bgm"),       # a sound effect
    ("track", "Track 2 of 6 of song 0x1E: an m4a command stream.", "musicSongTrackTwo_81A5746", ""),
    ("track", "Track 3 of 6 of song 0x1E: an m4a command stream.", "musicSongTrackTwo_81A5746", "Two"),
    ("sprite", "Sprite 0x48 of category offset 0x18 in SpritePointersList.", "npcSpriteSpoutMan", "npc"),
    ("sprite", "Sprite 0x48 of category offset 0x18 in SpritePointersList.", "sprite_84CDF74", ""),
    ("map palette", "Background palette of map 0x04:0x00, from the map's background descriptor.", "greenTownMapPalette_8558A54", ""),
    ("map palette", "Background palette of map 0x03:0x00, from the map's background descriptor.", "greenTownMapPalette_8558A54", "greenTown"),
    ("cutscene script", "Cutscene script, a branch target.", "byte_8089EC4", ""),
])
def test_a_name_may_not_say_more_than_the_runs_show(role: str, text: str, name: str, word: str) -> None:
    assert c.name_shown(name, use(role, text), 0x08000000) == word


def test_one_route_must_show_all_of_it_and_one_refutation_is_enough() -> None:
    a, b = sorted(df.routes(), key=lambda r: df.routes()[r][0])[:2]
    assert c.settle({b: ("confirmed", "y"), a: ("confirmed", "x"), "": ("untested", "")}) == ("confirmed", "x", a)
    assert c.settle({b: ("confirmed", "y"), a: ("refuted", "x")})[0] == "refuted"
    assert c.settle({"": ("untested", "why")})[0] == "untested"


@pytest.mark.parametrize("role", ["mystery data contents", "enemy setup", "wave data"])
def test_the_text_of_another_label_is_in_the_wrong_place(role: str) -> None:
    us = [(a, u) for a, us in dw.walk().uses.items() for u in us[:1] if u.role == role and u.text.endswith((".", "…"))][:40]
    assert all(not c.wrong_place(u) for _, u in us)
    k = [bool(c.wrong_place(dataclasses.replace(u, text=v.text))) for (_, u), (_, v) in zip(us, us[1:]) if u.text != v.text]
    assert k and sum(k) >= 0.9 * len(k)


def test_plain_text_leaves_out_what_no_run_shows() -> None:
    assert c.plain("song 0x1F (SONG_BATTLE): 5 samples, 10512 Hz, not looped.") == "song 0x1F: 5 samples, 10512 Hz."


@pytest.mark.skipif(not (df.OUT / "battles1.use.gz").exists(), reason="no replay: python3 tools/data_flow.py run battles1")
def test_a_rule_refutes_another_index() -> None:
    df.SELECT[:] = ["battles1"]
    for f in (df.done, df.events, c.total, c.uses, c.judged):
        f.cache_clear()
    a, u = next((a, u) for a in df.label_list() for v, u in [c.judged(a)] if v.status == "confirmed" and u.role == "chip icon")
    other = re.sub(r"chip 0x\w+", "chip 0x001" if "chip 0x001" not in u.text else "chip 0x002", u.text)
    assert other != u.text
    assert c.RULES[u.role](a, dataclasses.replace(u, text=other)).status == "refuted"
