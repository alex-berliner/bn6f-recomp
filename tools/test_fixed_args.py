"""tools/fixed_args.py: a constant that the callee's adapter supplies has to be the same at a direct C caller."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import fixed_args  # noqa: E402

CALLEE = """enum { ICONS = 0x06007400 };
void draw(SubMenu *menu, u32 *icons) {
    menu->Timer = *icons;
}

Next owner(void) {
    draw(G(SubMenu, R5), G(u32, ICONS));
    RETURN_TO_CALLER();
}
"""
CALLER = """void draw(SubMenu *menu, u32 *icons);
enum { MY_ICONS = 0x0600A000 };
static void tick(SubMenu *menu, u32 *icons) {
    draw(menu, icons);
}

Next caller(void) {
    tick(G(SubMenu, R5), G(u32, MY_ICONS));
    RETURN_TO_CALLER();
}
"""


def test_a_wrong_constant_is_found_through_a_parameter() -> None:
    same, wrong = fixed_args.check({"owner": CALLEE, "caller": CALLER}, {"caller": {"owner"}})
    assert not same and wrong == ["caller: draw() argument 2 is 0x600a000, owner passes 0x6007400"]
    same, wrong = fixed_args.check({"owner": CALLEE, "caller": CALLER.replace("0x0600A000", "0x06007400")}, {"caller": {"owner"}})
    assert len(same) == 1 and not wrong


def test_a_caller_of_another_label_is_not_compared() -> None:
    assert fixed_args.check({"owner": CALLEE, "caller": CALLER}, {"caller": {"loc_8002774"}}) == ([], [])


def test_a_pointer_and_the_place_it_is_read_from_are_two_values(monkeypatch) -> None:
    monkeypatch.setattr(fixed_args, "symbols", lambda: {"A_list": 0x0811F0F8, "&list": 0x0811F0F8, "list": 0x0811F10C})
    callee = CALLEE.replace("G(u32, ICONS)", "G(u32, A_list)")
    good = CALLER.replace("G(u32, MY_ICONS)", "(u32 *)&list")
    assert len(fixed_args.check({"owner": callee, "caller": good}, {"caller": {"owner"}})[0]) == 1
    assert fixed_args.check({"owner": callee, "caller": good.replace("&list", "list")}, {"caller": {"owner"}})[1]
