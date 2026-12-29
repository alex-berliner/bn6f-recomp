import progress_map
import push


def test_only_route_saves_may_go_out() -> None:
    assert push.bad_files(["tools/traces/boss.sav", "tools/traces/boss.end.sav", "docs/a.md", "symbols/db/secretChip.yaml"]) == []
    assert push.bad_files(["x/boss.sav", "rom.gba", "home/.credentials.json"]) == ["x/boss.sav", "rom.gba", "home/.credentials.json"]


def test_tokens_are_found_in_added_lines_and_not_printed() -> None:
    token = "ghp_" + "a" * 36
    assert push.bad_text(f"+key = {token}\n") == ["ghp_..."]
    assert push.bad_text(f"-key = {token}\n+nothing\n") == []


def test_the_treemap_fills_its_box() -> None:
    tiles = progress_map.treemap([("a", 6), ("b", 3), ("c", 2), ("d", 1)], 0, 0, 40, 30)
    assert [t[0] for t in tiles] == ["a", "b", "c", "d"]
    assert abs(sum(w * h for *_, w, h in tiles) - 1200) < 1e-6
    assert all(x >= 0 and y >= 0 and x + w < 40.001 and y + h < 30.001 for _, x, y, w, h in tiles)
