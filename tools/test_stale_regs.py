"""tools/abi/stale_regs.py: where the statement around a token starts, wherever its lines break."""
import re
import sys
from pathlib import Path

import pytest

sys.path[:0] = [str(Path(__file__).resolve().parent / "abi")]
import stale_regs  # noqa: E402


@pytest.mark.parametrize("code, start", [
    ("{ f(); R1 = (@R1 & ~m) | x; }", "R1"),
    ("{ R3 = (R3 & ~m) | y, R1 = (@R1 & ~m) | x; }", "R1"),        # one part of a comma statement
    ("{ R0 = f(a, @R0); }", "R0"),                                  # that comma is between arguments
    ("{ if (a) { g(b, @R1); } }", "g"),
])
def test_statement_start(code, start):
    toks = re.findall(r"@?\w+|\S", code)
    at = next(i for i, t in enumerate(toks) if t.startswith("@"))
    toks[at] = toks[at][1:]
    first = stale_regs.statement_start(toks, at)
    assert toks[first] == start and (first == 0 or toks[first - 1] in ("{", ";", ","))
