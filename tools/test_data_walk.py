"""tools/data_walk.py: one known label per format, by address (names change), and what must stay unexplained."""
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import data_walk as d

pytestmark = pytest.mark.skipif(not (d.BN6F / "bn6f.elf").exists(), reason="bn6f is not built")


@pytest.mark.parametrize("addr, role, words", [
    (0x080B35C7, "enemy setup", "random encounter list of map 0x85:0x03"),
    (0x080B45DC, "encounter list", "8 battle settings records"),
    (0x085E2E8C, "palette frame", "0x20 bytes"),
    (0x08184CC4, "wave data", "8170 samples"),
    (0x080A1160, "mystery data entries", "map 0x8C:0x02: 2 records"),
    (0x0812130C, "navi effect list", "4 pairs"),
    (0x08382928, "sprite", "Sprite 0x3B"),
    (0x0874041C, "compressed text archive", "archive 2 of map group 0x01"),
    (0x08671A74, "coordinate event data", "map 0x91:0x01"),
    (0x086E0838, "panel palette frame", "16 colours copied to BG palette 8"),
    (0x0872E494, "graphics source", "0x100 bytes"),
])
def test_known_labels(addr: int, role: str, words: str) -> None:
    assert d.verdict(addr) is None
    assert d.walk().uses[addr][0].role == role
    assert words in d.walk().uses[addr][0].text


def test_a_pointer_no_walk_follows_blocks_the_label() -> None:
    w = d.walk()
    addr = next(a for a in w.uses if len(w.uses[a]) > 1 and d.verdict(a) is None)
    lost = w.uses[addr].pop()
    try:
        assert "not followed" in str(d.verdict(addr))
    finally:
        w.uses[addr].append(lost)


def test_unreached_label() -> None:
    assert d.verdict(d.elf()["SpritePointersList"]) == "no walk reaches it"


def test_nothing_outside_points_into_the_unused_songs() -> None:
    import numpy as np
    w, s = d.walk(), d.elf()
    lo, hi = s["LibInfoText_aSramV113_0"], d.next_symbol(s["off_81CA450"])
    v = np.frombuffer(w.rom, dtype="<u4")
    tracks = {a for a, us in w.uses.items() if "unused song" in us[0].text}
    at = [d.BASE + 4 * int(i) for i in np.nonzero(np.isin(v, np.array(sorted(tracks), dtype=np.uint32)))[0]]
    assert len(tracks) > 100 and all(lo <= p < hi for p in at)
