"""tools/toolkit_pass.py on small trees."""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / d) for d in ("tools", "tools/abi", "tools/verify", "tools/convert")]
import struct_sig as ss  # noqa: E402
import toolkit_pass as tp  # noqa: E402

CALLEE = "u32 frames(Toolkit *tk, u32 n) {\n    GameState *state = tk->GameStatePtr;\n    use(tk);\n    return state->x + n;\n}\n"


def tree(**parts: str) -> ss.Tree:
    return ss.Tree(parts, {k: f"{k}.c" for k in parts})


def test_the_parameter_goes_everywhere() -> None:
    t = tree(a=CALLEE, b="u32 frames(Toolkit *tk, u32 n);\n\nNext entry(void) {\n    Toolkit *toolkit = G(Toolkit, R10);\n    R0 = frames(toolkit, 1);\n    return 0;\n}\n")
    assert tp.run(t)[0] == 1
    assert t.text["a"] == "u32 frames(u32 n) {\n    GameState *state = eToolkit.GameStatePtr;\n    use(&eToolkit);\n    return state->x + n;\n}\n"
    assert t.text["b"] == "u32 frames(u32 n);\n\nNext entry(void) {\n    R0 = frames(1);\n    return 0;\n}\n"


def test_an_only_parameter_leaves_void() -> None:
    t = tree(a="static void clear(Toolkit *toolkit) {\n    toolkit->x = 0;\n}\n\nNext entry(void) {\n    clear(G(Toolkit, R10));\n    return 0;\n}\n")
    tp.run(t)
    assert "clear(void) {\n    eToolkit.x = 0;" in t.text["a"] and "    clear();" in t.text["a"]


def test_it_stays_when_a_caller_passes_something_else() -> None:
    t = tree(a=CALLEE, b="u32 frames(Toolkit *tk, u32 n);\n\nstatic u32 other(u32 x) {\n    return frames(G(Toolkit, x), 1);\n}\n")
    n, left, _ = tp.run(t)
    assert n == 0 and dict(left) == {"a caller passes something else": 1} and t.text == t.old


def test_it_stays_when_the_body_changes_it() -> None:
    t = tree(a="void next(Toolkit *tk) {\n    tk = 0;\n}\n")
    assert tp.run(t)[0] == 0
